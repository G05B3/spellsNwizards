#include "effects.h"
#include "status.h"
#include "controller.h"
#include "modifiers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>


/*
    Safety net against effects that keep triggering each
    other forever.
*/
#define MAX_RESOLUTIONS_PER_ACTION 64

/*
    How many times an interactive controller is asked again
    after cancelling a target choice.
*/
#define MAX_TARGET_RETRIES 16


/*=========================================================
    Helpers
=========================================================*/

static SlotRef no_slot(void)
{
    SlotRef ref;

    ref.side = -1;
    ref.slot = NO_SLOT;

    return ref;
}


static SlotRef target_slot(
    const Target *target)
{
    SlotRef ref;

    ref.side = target->side;
    ref.slot = target->slot;

    return ref;
}


const Effect *pending_effect(
    const PendingEffect *pending)
{
    if (pending == NULL || pending->card == NULL ||
        pending->effect_index < 0 ||
        pending->effect_index >= pending->card->effect_count)
    {
        return NULL;
    }

    return &pending->card->effects[pending->effect_index];
}


/*
    The card itself, if it is still on the board (same
    creature, not a new one in the same slot).
*/
static CardInstance *source_instance(
    GameState *game,
    const PendingEffect *pending)
{
    CardInstance *instance;

    if (pending->source.slot == NO_SLOT)
        return NULL;

    instance = instance_at(game, pending->source);

    if (instance == NULL || instance->uid != pending->source_uid)
        return NULL;

    return instance;
}


/*
    The player an effect on "a player" applies to.
*/
static int effect_player(
    const PendingEffect *pending,
    const Effect *effect)
{
    return effect->side == SIDE_ENEMY
        ? 1 - pending->controller
        : pending->controller;
}


bool effect_needs_choice(
    const Effect *effect)
{
    return effect != NULL && effect->target == EFFECT_TARGET_CHOSEN;
}


/*
    Does this creature match the effect's filters?
*/
static bool matches_filter(
    const PendingEffect *pending,
    const Effect *effect,
    const CardInstance *instance,
    int side)
{
    if (!instance->active || instance->card == NULL ||
        instance->card->card_type != CARD_CREATURE)
    {
        return false;
    }

    if (effect->side == SIDE_ALLY && side != pending->controller)
        return false;

    if (effect->side == SIDE_ENEMY && side == pending->controller)
        return false;

    if (effect->race != ANY_RACE && !instance->card->race[effect->race])
        return false;

    if (effect->other &&
        pending->source.slot != NO_SLOT &&
        instance->uid == pending->source_uid)
    {
        return false;
    }

    return true;
}


int find_effect_targets(
    const GameState *game,
    const PendingEffect *pending,
    Target *out,
    int max)
{
    const Effect *effect = pending_effect(pending);
    int count = 0;

    if (game == NULL || effect == NULL)
        return 0;

    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
        {
            const CardInstance *instance = &game->board.cards[side][slot];

            if (count >= max)
                return count;

            if (matches_filter(pending, effect, instance, side))
                out[count++] = creature_target(side, slot);
        }
    }

    /*
        Players are targets too (Lightning Bolt), whatever is
        on the board.
    */
    if (effect->players && effect->target == EFFECT_TARGET_CHOSEN)
    {
        for (int side = PLAYER_COUNT - 1; side >= 0; side--)
        {
            if (count >= max)
                break;

            if ((effect->side == SIDE_ALLY && side != pending->controller) ||
                (effect->side == SIDE_ENEMY && side == pending->controller))
            {
                continue;
            }

            out[count++] = player_target(side);
        }
    }

    return count;
}


/*=========================================================
    Queue
=========================================================*/

static void push_pending(
    GameState *game,
    const PendingEffect *pending)
{
    if (game->pending_count >= MAX_PENDING_EFFECTS)
        return;

    game->pending[game->pending_count++] = *pending;
}


void queue_card_effects(
    GameState *game,
    const Card *card,
    EffectTrigger trigger,
    int controller,
    SlotRef source,
    const CardInstance *snapshot)
{
    const CardInstance *instance;

    if (game == NULL || card == NULL)
        return;

    instance = snapshot != NULL ? snapshot : instance_at(game, source);

    for (int i = 0; i < card->effect_count; i++)
    {
        PendingEffect pending;

        if (card->effects[i].trigger != trigger)
            continue;

        memset(&pending, 0, sizeof(PendingEffect));

        pending.card = card;
        pending.effect_index = i;
        pending.controller = controller;
        pending.source = source;

        if (instance != NULL)
        {
            pending.snapshot = *instance;
            pending.has_snapshot = true;
            pending.source_uid = instance->uid;
        }

        push_pending(game, &pending);
    }
}


/*
    Does a dead creature match an any_death effect's
    filters (side relative to the watcher's owner, race,
    excluded race)?
*/
static bool subject_matches(
    const Effect *effect,
    int owner,
    const CardInstance *subject)
{
    if (effect->side == SIDE_ALLY && subject->owner != owner)
        return false;

    if (effect->side == SIDE_ENEMY && subject->owner == owner)
        return false;

    if (effect->race != ANY_RACE && !subject->card->race[effect->race])
        return false;

    if (effect->exclude_race != ANY_RACE && subject->card->race[effect->exclude_race])
        return false;

    return true;
}


static void queue_watcher(
    GameState *game,
    const CardInstance *watcher,
    SlotRef where,
    SlotRef dead,
    const CardInstance *snapshot)
{
    const Card *card = watcher->card;

    for (int i = 0; i < card->effect_count; i++)
    {
        const Effect *effect = &card->effects[i];
        PendingEffect pending;

        if (effect->trigger != TRIGGER_ANY_DEATH ||
            !subject_matches(effect, watcher->owner, snapshot))
        {
            continue;
        }

        memset(&pending, 0, sizeof(PendingEffect));

        pending.card = card;
        pending.effect_index = i;
        pending.controller = watcher->owner;
        pending.source = where;
        pending.source_uid = watcher->uid;
        pending.snapshot = *watcher;
        pending.has_snapshot = true;
        pending.subject = dead;
        pending.subject_snapshot = *snapshot;
        pending.has_subject = true;

        push_pending(game, &pending);
    }
}


void queue_death_watchers(
    GameState *game,
    SlotRef dead,
    const CardInstance *snapshot)
{
    if (game == NULL || snapshot == NULL || snapshot->card == NULL)
        return;

    if (game->board.environment.active)
        queue_watcher(game, &game->board.environment, no_slot(), dead, snapshot);

    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        const CardInstance *artifact = &game->board.cards[side][ARTIFACT_SLOT];
        SlotRef where;

        where.side = side;
        where.slot = ARTIFACT_SLOT;

        if (artifact->active)
            queue_watcher(game, artifact, where, dead, snapshot);
    }
}


void queue_turn_start_effects(
    GameState *game,
    int player)
{
    SlotRef none = no_slot();

    if (game == NULL)
        return;

    /*
        "At every turn": the environment triggers on both
        players' turns.
    */
    if (game->board.environment.active)
    {
        queue_card_effects(
            game, game->board.environment.card, TRIGGER_TURN_START,
            game->board.environment.owner, none,
            &game->board.environment);
    }

    if (game->board.cards[player][ARTIFACT_SLOT].active)
    {
        SlotRef artifact;

        artifact.side = player;
        artifact.slot = ARTIFACT_SLOT;

        queue_card_effects(
            game, game->board.cards[player][ARTIFACT_SLOT].card,
            TRIGGER_TURN_START, player, artifact, NULL);
    }

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        CardInstance *instance = &game->board.cards[player][slot];
        SlotRef ref;

        if (!instance->active)
            continue;

        ref.side = player;
        ref.slot = slot;

        queue_card_effects(
            game, instance->card, TRIGGER_TURN_START,
            player, ref, NULL);
    }
}


/*=========================================================
    Effect implementations
=========================================================*/

/*
    [1] Nature's Blessing: +1 mana per creature the caster
    controls, +1 HP per empty creature slot.
*/
static void natures_blessing(
    GameState *game,
    int player)
{
    int creatures = count_creatures(game, player);
    int empty = CREATURE_SLOTS - creatures;

    if (creatures > 0)
        change_mana(game, player, creatures);

    if (empty > 0)
        heal_player(game, player, empty);
}


/*
    [2] / buff part of [3]: +A/+B. HP is gained (max HP
    rises too); a negative B is damage.
*/
static void buff_creature(
    GameState *game,
    SlotRef ref,
    int atk,
    int hp,
    const PendingEffect *pending)
{
    if (atk != 0)
        modify_atk(game, ref, atk);

    if (hp > 0)
        gain_hp(game, ref, hp);
    else if (hp < 0)
    {
        DamageInfo info = make_damage(
            game, ATTACK_NONE, DAMAGE_EFFECT, pending->source);

        info.source_card = pending->card;
        deal_damage(game, ref, -hp, &info);
    }
}


/*
    [3] The card gets +A/+B per matching creature.
*/
static void buff_per_match(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect)
{
    Target targets[MAX_TARGETS];
    int count;

    if (source_instance(game, pending) == NULL)
        return;

    count = find_effect_targets(game, pending, targets, MAX_TARGETS);

    /*
        "Per other creature": never count itself.
    */
    for (int i = 0; i < count; i++)
    {
        const CardInstance *instance =
            instance_at(game, target_slot(&targets[i]));

        if (instance != NULL && instance->uid == pending->source_uid)
            count--;
    }

    if (count > 0)
    {
        buff_creature(
            game, pending->source,
            effect->atk * count, effect->hp * count, pending);
    }
}


/*
    [5] Draw X (EFFECT_ALL: until the hand is full).
*/
static void draw_effect(
    GameState *game,
    int player,
    int amount)
{
    if (amount == EFFECT_ALL)
    {
        amount = 0;

        for (int i = 0; i < MAX_HAND_SIZE; i++)
        {
            if (game->players[player].hand[i] == NULL)
                amount++;
        }
    }

    if (amount > 0)
        draw_cards(game, player, amount);
}


/*
    [6] Discard X random cards (EFFECT_ALL: the whole hand).
*/
static void discard_effect(
    GameState *game,
    int player,
    int amount)
{
    for (int n = 0; amount == EFFECT_ALL || n < amount; n++)
    {
        int cards[MAX_HAND_SIZE];
        int count = 0;

        for (int i = 0; i < MAX_HAND_SIZE; i++)
        {
            if (game->players[player].hand[i] != NULL)
                cards[count++] = i;
        }

        if (count == 0)
            return;

        discard_card(game, player, cards[rand() % count]);
    }
}


/*
    A creature to summon: by name, or a random creature of
    the race with cost <= max_cost.
*/
static Card *pick_summon(
    GameState *game,
    const Effect *effect)
{
    CardDatabase *db = game->card_db;
    Card *matches[MAX_CARDS];
    int count = 0;

    if (db == NULL)
        return NULL;

    if (effect->card_name[0] != '\0')
        return find_card_by_name(db, effect->card_name);

    for (int i = 0; i < db->card_count; i++)
    {
        Card *card = &db->cards[i];

        if (card->card_type != CARD_CREATURE)
            continue;

        if (effect->race != ANY_RACE && !card->race[effect->race])
            continue;

        if (effect->max_cost != NO_COST_LIMIT && card->cost > effect->max_cost)
            continue;

        matches[count++] = card;
    }

    return count > 0 ? matches[rand() % count] : NULL;
}


/*
    [7] Summon X creatures (EFFECT_ALL: until the side is
    full) on the player's side. Target "subject": one, in
    the dead creature's slot.
*/
static void summon_effect(
    GameState *game,
    int side,
    const Effect *effect,
    const PendingEffect *pending)
{
    if (effect->target == EFFECT_TARGET_SUBJECT)
    {
        Card *card = pending->has_subject ? pick_summon(game, effect) : NULL;

        if (card != NULL && card->card_type == CARD_CREATURE)
            spawn_creature_at(game, pending->subject, card);

        return;
    }

    int amount = effect->amount == EFFECT_ALL ? CREATURE_SLOTS : effect->amount;

    for (int n = 0; n < amount; n++)
    {
        Card *card = pick_summon(game, effect);

        if (card == NULL || card->card_type != CARD_CREATURE)
            return;

        if (spawn_creature(game, side, card) < 0)
            return;
    }
}


/*
    [8] Grant a standard ability. Numeric abilities keep the
    higher value.
*/
static void raise_to(
    int *field,
    int value)
{
    if (value > *field)
        *field = value;
}


static bool grant_ability(
    GameState *game,
    SlotRef ref,
    const Effect *effect,
    const PendingEffect *pending)
{
    CardInstance *instance = instance_at(game, ref);
    const char *name = effect->ability;
    int value = effect->ability_value > 0 ? effect->ability_value : 1;
    GameEvent event;

    if (instance == NULL)
        return false;

    if (!strcasecmp(name, "Healer"))               instance->healer = true;
    else if (!strcasecmp(name, "Vampirism"))       instance->vampirism = true;
    else if (!strcasecmp(name, "First Strike"))    instance->first_strike = true;
    else if (!strcasecmp(name, "Guardian"))        instance->guardian = true;
    else if (!strcasecmp(name, "Mana Harvest"))    instance->mana_harvest = true;
    else if (!strcasecmp(name, "Mana Generation")) raise_to(&instance->mana_generation, value);
    else if (!strcasecmp(name, "Berserk"))         raise_to(&instance->berserk, value);
    else if (!strcasecmp(name, "Multiple Attacks"))
    {
        /*
            Extra attacks are usable this turn too.
        */
        if (value > instance->multiple_attacks)
        {
            instance->attacks_remaining += value - instance->multiple_attacks;
            instance->multiple_attacks = value;
        }
    }
    else
        return false;

    event = make_event(EV_ABILITY_GAINED);
    event.player = instance->owner;
    event.target = ref;
    event.card = instance->card;
    event.source_card = pending->card;
    event.amount = pending->effect_index;

    emit_event(game, &event);

    return true;
}


/*
    Effects applied to one creature: [2], [4], [8], [9].
*/
static void apply_to_creature(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect,
    SlotRef ref)
{
    if (instance_at(game, ref) == NULL)
        return;

    switch (effect->id)
    {
    case EFFECT_BUFF_RACE:
        buff_creature(game, ref, effect->atk, effect->hp, pending);
        break;

    case EFFECT_INFLICT:
        apply_status(game, ref, effect->status, effect->amount, pending->source);
        break;

    case EFFECT_GRANT_ABILITY:
        grant_ability(game, ref, effect, pending);
        break;

    case EFFECT_DAMAGE:
    {
        DamageInfo info = make_damage(
            game, effect->damage_type, DAMAGE_EFFECT, pending->source);

        info.source_card = pending->card;
        deal_damage(game, ref, effect->amount, &info);
        break;
    }

    default:
        break;
    }
}


static bool is_creature_effect(
    EffectId id)
{
    return id == EFFECT_BUFF_RACE ||
           id == EFFECT_INFLICT ||
           id == EFFECT_GRANT_ABILITY ||
           id == EFFECT_DAMAGE;
}


void apply_effect(
    GameState *game,
    const PendingEffect *pending,
    const Target *chosen)
{
    const Effect *effect = pending_effect(pending);

    if (game == NULL || effect == NULL)
        return;

    switch (effect->id)
    {
    case EFFECT_NATURES_BLESSING:
        natures_blessing(game, pending->controller);
        return;

    case EFFECT_BUFF_PER_RACE:
        buff_per_match(game, pending, effect);
        return;

    case EFFECT_DRAW:
        draw_effect(game, effect_player(pending, effect), effect->amount);
        return;

    case EFFECT_DISCARD:
        discard_effect(game, effect_player(pending, effect), effect->amount);
        return;

    case EFFECT_SUMMON:
        summon_effect(game, effect_player(pending, effect), effect, pending);
        return;

    case EFFECT_COUNTER:
        if (chosen != NULL && chosen->kind == TARGET_STACK &&
            chosen->slot >= 0 && chosen->slot < game->stack_count &&
            !game->stack[chosen->slot].countered)
        {
            GameEvent event = make_event(EV_CARD_COUNTERED);

            game->stack[chosen->slot].countered = true;

            event.player = game->stack[chosen->slot].caster;
            event.card = game->stack[chosen->slot].card;
            event.source_card = pending->card;
            event.amount = chosen->slot;

            emit_event(game, &event);
        }
        return;

    default:
        break;
    }

    if (!is_creature_effect(effect->id))
        return;

    /*
        Damage to a player: "player" (side), "subject" (the
        dead creature's owner: Blood Moon), or a chosen
        target that is a player (Ballista with no enemy
        creatures).
    */
    if (effect->id == EFFECT_DAMAGE &&
        (effect->target == EFFECT_TARGET_PLAYER ||
         effect->target == EFFECT_TARGET_SUBJECT ||
         (chosen != NULL && chosen->kind == TARGET_PLAYER)))
    {
        DamageInfo info = make_damage(
            game, effect->damage_type, DAMAGE_EFFECT, pending->source);
        int player;

        if (chosen != NULL && chosen->kind == TARGET_PLAYER)
            player = chosen->side;
        else if (effect->target == EFFECT_TARGET_SUBJECT)
            player = pending->has_subject ? pending->subject_snapshot.owner : -1;
        else
            player = effect_player(pending, effect);

        info.source_card = pending->card;

        if (player >= 0)
            damage_player(game, player, effect->amount, &info);
        return;
    }

    switch (effect->target)
    {
    case EFFECT_TARGET_SELF:
        if (source_instance(game, pending) != NULL)
            apply_to_creature(game, pending, effect, pending->source);
        break;

    case EFFECT_TARGET_CHOSEN:
        if (chosen != NULL && chosen->kind == TARGET_CREATURE)
            apply_to_creature(game, pending, effect, target_slot(chosen));
        break;

    case EFFECT_TARGET_RANDOM:
    case EFFECT_TARGET_ALL:
    {
        Target targets[MAX_TARGETS];
        int count = find_effect_targets(game, pending, targets, MAX_TARGETS);

        if (count == 0)
            break;

        if (effect->target == EFFECT_TARGET_RANDOM)
        {
            apply_to_creature(
                game, pending, effect,
                target_slot(&targets[rand() % count]));
            break;
        }

        /*
            Each target is re-checked: an earlier hit may
            have changed the board (it doesn't yet: deaths
            are only removed afterwards).
        */
        for (int i = 0; i < count; i++)
            apply_to_creature(game, pending, effect, target_slot(&targets[i]));

        break;
    }

    case EFFECT_TARGET_PLAYER:
    default:
        break;
    }
}


/*=========================================================
    Resolution
=========================================================*/

static void emit_effect_event(
    GameState *game,
    EventType type,
    const PendingEffect *pending)
{
    GameEvent event = make_event(type);

    event.player = pending->controller;
    event.card = pending->card;
    event.source = pending->source;
    event.amount = pending->effect_index;

    emit_event(game, &event);
}


/*
    Ask the controller for a target. Returns false if there
    is none (the effect fizzles).
*/
static bool choose_effect_target(
    GameState *game,
    const PendingEffect *pending,
    Target *chosen)
{
    Target targets[MAX_TARGETS];
    Controller *controller = game->controllers[pending->controller];
    const Effect *effect = pending_effect(pending);
    int count = find_effect_targets(game, pending, targets, MAX_TARGETS);

    /*
        Ballista: no creature to hit -> the enemy player.
    */
    if (count == 0 && effect != NULL && effect->or_player)
    {
        *chosen = player_target(1 - pending->controller);
        return true;
    }

    if (count == 0)
        return false;

    if (controller == NULL || controller->choose_target == NULL)
    {
        *chosen = targets[0];
        return true;
    }

    for (int attempt = 0; attempt < MAX_TARGET_RETRIES; attempt++)
    {
        int choice = controller->choose_target(
            controller, game, pending->controller,
            targets, count, pending);

        if (choice >= 0 && choice < count)
        {
            *chosen = targets[choice];
            return true;
        }

        if (!controller->interactive)
            break;
    }

    /*
        No valid answer: take the first target rather than
        lose the effect.
    */
    *chosen = targets[0];
    return true;
}


/*
    Is a target picked when the card was cast still legal
    (same creature, still matching; stack entry still
    there)?
*/
static bool preset_still_valid(
    GameState *game,
    const PendingEffect *pending)
{
    const Target *preset = &pending->preset;

    switch (preset->kind)
    {
    case TARGET_PLAYER:
        return preset->side >= 0 && preset->side < PLAYER_COUNT;

    case TARGET_STACK:
        return preset->slot >= 0 && preset->slot < game->stack_count &&
               game->stack[preset->slot].uid == pending->preset_uid;

    case TARGET_CREATURE:
    {
        Target targets[MAX_TARGETS];
        int count = find_effect_targets(game, pending, targets, MAX_TARGETS);
        CardInstance *instance = instance_at(game, target_slot(preset));

        if (instance == NULL || !instance->active ||
            instance->uid != pending->preset_uid)
        {
            return false;
        }

        for (int i = 0; i < count; i++)
        {
            if (target_equals(&targets[i], preset))
                return true;
        }

        return false;
    }

    default:
        return false;
    }
}


/*
    Reflecting Shield: an enemy spell aimed at a protected
    player or their creature hits its caster instead (damage
    effects) or does nothing (everything else). Returns true
    if the effect was reflected.
*/
static bool reflect_spell(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect,
    const Target *chosen)
{
    GameEvent event;
    const Card *reflector;
    int aimed_at = -1;

    if (pending->card == NULL || pending->card->card_type != CARD_SPELL ||
        effect->trigger != TRIGGER_ON_CAST)
    {
        return false;
    }

    if (chosen != NULL &&
        (chosen->kind == TARGET_CREATURE || chosen->kind == TARGET_PLAYER))
    {
        aimed_at = chosen->side;
    }
    else if (effect->target == EFFECT_TARGET_PLAYER)
    {
        aimed_at = effect_player(pending, effect);
    }

    if (aimed_at < 0 || aimed_at == pending->controller)
        return false;

    reflector = spell_reflector(game, aimed_at);

    if (reflector == NULL)
        return false;

    event = make_event(EV_SPELL_REFLECTED);
    event.player = pending->controller;
    event.card = pending->card;
    event.source_card = reflector;
    event.amount = effect->id == EFFECT_DAMAGE ? effect->amount : 0;

    emit_event(game, &event);

    if (effect->id == EFFECT_DAMAGE)
    {
        /*
            Reflected damage is Void (it hits a player, so
            the type rarely matters).
        */
        DamageInfo info = make_damage(
            game, ATTACK_VOID, DAMAGE_EFFECT, no_slot());

        info.source_card = reflector;
        damage_player(game, pending->controller, effect->amount, &info);
    }

    return true;
}


static void resolve_one(
    GameState *game,
    const PendingEffect *pending)
{
    const Effect *effect = pending_effect(pending);
    Target chosen;

    if (effect == NULL)
        return;

    /*
        Effects on "itself" need the card on the board.
    */
    if ((effect->id == EFFECT_BUFF_PER_RACE ||
         (is_creature_effect(effect->id) && effect->target == EFFECT_TARGET_SELF)) &&
        source_instance(game, pending) == NULL)
    {
        emit_effect_event(game, EV_EFFECT_FIZZLED, pending);
        return;
    }

    /*
        Target picked when cast (spells on the stack).
    */
    if (pending->has_preset)
    {
        if (!preset_still_valid(game, pending))
        {
            emit_effect_event(game, EV_EFFECT_FIZZLED, pending);
            return;
        }

        if (reflect_spell(game, pending, effect, &pending->preset))
            return;

        emit_effect_event(game, EV_EFFECT_TRIGGERED, pending);
        apply_effect(game, pending, &pending->preset);
        return;
    }

    if (effect_needs_choice(effect) && is_creature_effect(effect->id))
    {
        if (!choose_effect_target(game, pending, &chosen))
        {
            emit_effect_event(game, EV_EFFECT_FIZZLED, pending);
            return;
        }

        if (reflect_spell(game, pending, effect, &chosen))
            return;

        emit_effect_event(game, EV_EFFECT_TRIGGERED, pending);
        apply_effect(game, pending, &chosen);
        return;
    }

    /*
        A Counter without a target (cast outside a response)
        does nothing.
    */
    if (effect->id == EFFECT_COUNTER)
    {
        emit_effect_event(game, EV_EFFECT_FIZZLED, pending);
        return;
    }

    if (reflect_spell(game, pending, effect, NULL))
        return;

    emit_effect_event(game, EV_EFFECT_TRIGGERED, pending);
    apply_effect(game, pending, NULL);
}


int resolve_pending_effects(
    GameState *game)
{
    int resolved = 0;

    if (game == NULL)
        return 0;

    check_deaths(game);

    while (game->pending_count > 0)
    {
        PendingEffect pending = game->pending[0];

        if (resolved >= MAX_RESOLUTIONS_PER_ACTION)
        {
            game->pending_count = 0;
            break;
        }

        game->pending_count--;
        memmove(&game->pending[0], &game->pending[1],
                game->pending_count * sizeof(PendingEffect));

        resolve_one(game, &pending);
        check_deaths(game);

        resolved++;
    }

    return resolved;
}


bool spell_has_targets(
    const GameState *game,
    int player,
    const Card *card)
{
    Target targets[1];

    if (game == NULL || card == NULL || card->card_type != CARD_SPELL)
        return true;

    for (int i = 0; i < card->effect_count; i++)
    {
        PendingEffect pending;
        const Effect *effect = &card->effects[i];

        /*
            Counter: only as a response to a card.
        */
        if (effect->trigger == TRIGGER_ON_CAST && effect->id == EFFECT_COUNTER)
        {
            if (game->stack_count == 0)
                return false;

            continue;
        }

        if (effect->trigger != TRIGGER_ON_CAST ||
            !effect_needs_choice(effect) ||
            !is_creature_effect(effect->id) ||
            effect->or_player)
        {
            continue;
        }

        memset(&pending, 0, sizeof(PendingEffect));
        pending.card = card;
        pending.effect_index = i;
        pending.controller = player;
        pending.source = no_slot();

        if (find_effect_targets(game, &pending, targets, 1) == 0)
            return false;
    }

    return true;
}


void choose_cast_targets(
    GameState *game,
    int stack_index)
{
    StackEntry *entry;
    const Card *card;

    if (game == NULL || stack_index < 0 || stack_index >= game->stack_count)
        return;

    entry = &game->stack[stack_index];
    card = entry->card;

    if (card == NULL || card->card_type != CARD_SPELL)
        return;

    for (int i = 0; i < card->effect_count && i < MAX_CARD_EFFECTS; i++)
    {
        const Effect *effect = &card->effects[i];
        PendingEffect pending;
        Target chosen;

        if (effect->trigger != TRIGGER_ON_CAST)
            continue;

        /*
            Counter targets the card it responds to.
        */
        if (effect->id == EFFECT_COUNTER)
        {
            if (stack_index > 0)
            {
                entry->targets[i].kind = TARGET_STACK;
                entry->targets[i].side = game->stack[stack_index - 1].caster;
                entry->targets[i].slot = stack_index - 1;
                entry->target_uids[i] = game->stack[stack_index - 1].uid;
                entry->has_target[i] = true;
            }
            continue;
        }

        if (!effect_needs_choice(effect) || !is_creature_effect(effect->id))
            continue;

        memset(&pending, 0, sizeof(PendingEffect));
        pending.card = card;
        pending.effect_index = i;
        pending.controller = entry->caster;
        pending.source = no_slot();

        if (!choose_effect_target(game, &pending, &chosen))
            continue;

        /*
            The controller may have changed the stack (it
            shouldn't); re-read the entry.
        */
        entry = &game->stack[stack_index];

        entry->targets[i] = chosen;
        entry->has_target[i] = true;
        entry->target_uids[i] = -1;

        if (chosen.kind == TARGET_CREATURE)
        {
            CardInstance *instance = instance_at(game, target_slot(&chosen));

            entry->target_uids[i] = instance != NULL ? instance->uid : -1;
        }
    }
}


/*=========================================================
    Rules text
=========================================================*/

static const char *side_word(
    SideFilter side)
{
    switch (side)
    {
    case SIDE_ALLY:  return "ally ";
    case SIDE_ENEMY: return "enemy ";
    default:         return "";
    }
}


/*
    "target ally creature", "all other ally Human creatures",
    "itself", ...
*/
static void describe_targets(
    const Effect *effect,
    char *out,
    size_t size)
{
    char race[64] = "";

    if (effect->race != ANY_RACE)
        snprintf(race, sizeof(race), "%s ", race_name(effect->race));

    switch (effect->target)
    {
    case EFFECT_TARGET_SELF:
        snprintf(out, size, "itself");
        break;

    case EFFECT_TARGET_SUBJECT:
        snprintf(out, size, "it");
        break;

    case EFFECT_TARGET_PLAYER:
        snprintf(out, size, "%s", effect->side == SIDE_ENEMY ? "the enemy player" : "you");
        break;

    case EFFECT_TARGET_CHOSEN:
        snprintf(out, size, "target %s%s%screature%s",
                 effect->other ? "other " : "",
                 side_word(effect->side), race,
                 effect->players ? " or player" : "");
        break;

    case EFFECT_TARGET_RANDOM:
        snprintf(out, size, "a random %s%s%screature",
                 effect->other ? "other " : "",
                 side_word(effect->side), race);
        break;

    case EFFECT_TARGET_ALL:
    default:
        snprintf(out, size, "all %s%s%screatures",
                 effect->other ? "other " : "",
                 side_word(effect->side), race);
        break;
    }
}


static const char *player_word(
    const Effect *effect)
{
    return effect->side == SIDE_ENEMY ? "the opponent" : "you";
}


/*
    "+1/+3", or "+2 ATK" / "+3 HP" when one of them is 0.
*/
static void stat_text(
    int atk,
    int hp,
    char *out,
    size_t size)
{
    if (hp == 0)
        snprintf(out, size, "%+d ATK", atk);
    else if (atk == 0)
        snprintf(out, size, "%+d HP", hp);
    else
        snprintf(out, size, "%+d/%+d", atk, hp);
}


static const char *trigger_label(
    EffectTrigger trigger)
{
    switch (trigger)
    {
    case TRIGGER_ON_CAST:    return "On cast";
    case TRIGGER_ON_ENTER:   return "On enter";
    case TRIGGER_ON_DEATH:   return "On death";
    case TRIGGER_TURN_START: return "Each turn";
    case TRIGGER_ANY_DEATH:  return "When a creature dies";
    case TRIGGER_ACTIVATED:  return "Activate";
    case TRIGGER_PASSIVE:    return "While active";
    default:                 return "";
    }
}


void describe_effect(
    const Effect *effect,
    char *out,
    size_t size)
{
    char targets[128];
    char what[192];
    char amount[32];

    if (out == NULL || size == 0)
        return;

    if (effect == NULL)
    {
        out[0] = '\0';
        return;
    }

    describe_targets(effect, targets, sizeof(targets));

    if (effect->amount == EFFECT_ALL)
        snprintf(amount, sizeof(amount), "all");
    else
        snprintf(amount, sizeof(amount), "%d", effect->amount);

    switch (effect->id)
    {
    case EFFECT_NATURES_BLESSING:
        snprintf(what, sizeof(what),
                 "+1 mana per creature you control, +1 HP per empty creature slot");
        break;

    case EFFECT_BUFF_RACE:
        stat_text(effect->atk, effect->hp, amount, sizeof(amount));
        snprintf(what, sizeof(what), "%s to %s", amount, targets);
        break;

    case EFFECT_BUFF_PER_RACE:
        stat_text(effect->atk, effect->hp, amount, sizeof(amount));
        snprintf(what, sizeof(what), "gets %s per %s%s%screature",
                 amount,
                 effect->side == SIDE_ENEMY ? "" : "other ",
                 side_word(effect->side),
                 effect->race != ANY_RACE ? race_name(effect->race) : "");

        /*
            "enemy Dragon creature" -> "enemy Dragon"
        */
        if (effect->race != ANY_RACE)
            what[strlen(what) - strlen("creature")] = '\0';
        break;

    case EFFECT_INFLICT:
        if (effect->target == EFFECT_TARGET_SELF)
        {
            snprintf(what, sizeof(what), "gets %s %d",
                     status_name(effect->status), effect->amount);
        }
        else
        {
            snprintf(what, sizeof(what), "%s %d to %s",
                     status_name(effect->status), effect->amount, targets);
        }
        break;

    case EFFECT_DRAW:
        if (effect->amount == EFFECT_ALL)
            snprintf(what, sizeof(what), "%s draw%s until the hand is full",
                     player_word(effect), effect->side == SIDE_ENEMY ? "s" : "");
        else
            snprintf(what, sizeof(what), "%s draw%s %d card%s",
                     player_word(effect), effect->side == SIDE_ENEMY ? "s" : "",
                     effect->amount, effect->amount == 1 ? "" : "s");
        break;

    case EFFECT_DISCARD:
        if (effect->amount == EFFECT_ALL)
            snprintf(what, sizeof(what), "%s discard%s the whole hand",
                     player_word(effect), effect->side == SIDE_ENEMY ? "s" : "");
        else
            snprintf(what, sizeof(what), "%s discard%s %d random card%s",
                     player_word(effect), effect->side == SIDE_ENEMY ? "s" : "",
                     effect->amount, effect->amount == 1 ? "" : "s");
        break;

    case EFFECT_SUMMON:
    {
        char creature[96];

        if (effect->target == EFFECT_TARGET_SUBJECT)
        {
            snprintf(what, sizeof(what), "a %s takes its place%s%s",
                     effect->card_name[0] != '\0' ? effect->card_name : "creature",
                     effect->exclude_race != ANY_RACE ? " (not for " : "",
                     effect->exclude_race != ANY_RACE ? race_name(effect->exclude_race) : "");

            if (effect->exclude_race != ANY_RACE)
                strncat(what, ")", sizeof(what) - strlen(what) - 1);
            break;
        }

        if (effect->card_name[0] != '\0')
            snprintf(creature, sizeof(creature), "%s", effect->card_name);
        else if (effect->max_cost != NO_COST_LIMIT)
            snprintf(creature, sizeof(creature), "random %s (cost <= %d)",
                     effect->race != ANY_RACE ? race_name(effect->race) : "creature",
                     effect->max_cost);
        else
            snprintf(creature, sizeof(creature), "random %s",
                     effect->race != ANY_RACE ? race_name(effect->race) : "creature");

        if (effect->amount == EFFECT_ALL)
            snprintf(what, sizeof(what), "summon %s until %s side is full",
                     creature, effect->side == SIDE_ENEMY ? "the enemy" : "your");
        else
            snprintf(what, sizeof(what), "summon %d %s", effect->amount, creature);
        break;
    }

    case EFFECT_GRANT_ABILITY:
        if (effect->ability_value > 0)
            snprintf(what, sizeof(what), "%s gain%s %s %d", targets,
                     effect->target == EFFECT_TARGET_ALL ? "" : "s",
                     effect->ability, effect->ability_value);
        else
            snprintf(what, sizeof(what), "%s gain%s %s", targets,
                     effect->target == EFFECT_TARGET_ALL ? "" : "s",
                     effect->ability);
        break;

    case EFFECT_DAMAGE:
        snprintf(what, sizeof(what), "%d %s%sdamage to %s%s",
                 effect->amount,
                 effect->damage_type != ATTACK_NONE ? attack_type_name(effect->damage_type) : "",
                 effect->damage_type != ATTACK_NONE ? " " : "",
                 effect->target == EFFECT_TARGET_SUBJECT ? "its owner" : targets,
                 effect->or_player ? " (the enemy player if there is none)" : "");
        break;

    case EFFECT_COST_MODIFIER:
        snprintf(what, sizeof(what), "%s%s cards cost %d %s",
                 side_word(effect->side),
                 effect->race != ANY_RACE ? race_name(effect->race) : "All",
                 effect->amount < 0 ? -effect->amount : effect->amount,
                 effect->amount < 0 ? "less" : "more");
        break;

    case EFFECT_MANA_INCOME:
        snprintf(what, sizeof(what), "%+d mana per turn%s", effect->amount,
                 effect->side == SIDE_ALLY ? " for you" : "");
        break;

    case EFFECT_NULLIFY_ABILITY:
        snprintf(what, sizeof(what), "%s does nothing", effect->ability);
        break;

    case EFFECT_STATUS_RULE:
        if (effect->nullify)
            snprintf(what, sizeof(what), "%s does nothing", status_name(effect->status));
        else if (effect->convert_to != STATUS_COUNT)
            snprintf(what, sizeof(what), "%s X is inflicted as %s X + %s %d",
                     status_name(effect->status), status_name(effect->convert_to),
                     status_name(effect->status), effect->ability_value);
        else
            snprintf(what, sizeof(what), "%s deals %+d damage per tick",
                     status_name(effect->status), effect->amount);
        break;

    case EFFECT_ATTACK_LIMIT:
        snprintf(what, sizeof(what), "creatures attack at most %d time%s per turn",
                 effect->amount, effect->amount == 1 ? "" : "s");
        break;

    case EFFECT_ABILITY_BONUS:
        if (!strcasecmp(effect->ability, "Berserk"))
            snprintf(what, sizeof(what), "creatures with Berserk get +%d Berserk",
                     effect->ability_value);
        else
            snprintf(what, sizeof(what), "%s%s%s%screatures without it gain %s %d",
                     effect->atk_filter != ATTACK_NONE ? attack_type_name(effect->atk_filter) : "",
                     effect->atk_filter != ATTACK_NONE ? " " : "",
                     effect->race != ANY_RACE ? race_name(effect->race) : "",
                     effect->race != ANY_RACE ? " " : "",
                     effect->ability, effect->ability_value);
        break;

    case EFFECT_STATUS_IMMUNITY:
        snprintf(what, sizeof(what), "%s creatures are immune to %s",
                 effect->race != ANY_RACE ? race_name(effect->race) : "All",
                 status_name(effect->status));
        break;

    case EFFECT_STATUS_DEATH:
        snprintf(what, sizeof(what), "creatures with %d+ %s counters die",
                 effect->amount, status_name(effect->status));
        break;

    case EFFECT_COUNTER:
        snprintf(what, sizeof(what), "nullify the card this responds to");
        break;

    case EFFECT_SPELL_LOCK:
        snprintf(what, sizeof(what), "%s",
                 effect->side == SIDE_ENEMY ? "your opponent can't cast spells" :
                 effect->side == SIDE_ALLY ? "you can't cast spells" :
                 "spells can't be cast");
        break;

    case EFFECT_SPELL_REFLECT:
        snprintf(what, sizeof(what),
                 "enemy spells targeting you or your creatures hit their caster instead "
                 "(damage only, other effects are nullified)");
        break;

    default:
        snprintf(what, sizeof(what), "effect %d", effect->id);
        break;
    }

    if (effect->trigger == TRIGGER_ACTIVATED)
        snprintf(out, size, "Pay %d mana (once per turn): %s", effect->mana, what);
    else
        snprintf(out, size, "%s: %s", trigger_label(effect->trigger), what);
}
