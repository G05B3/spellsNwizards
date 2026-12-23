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


/*
    The player an effect is about: the one picked for a
    "chosen_player" effect (Amnesia), else by `side`.
*/
static int target_player(
    const PendingEffect *pending,
    const Effect *effect,
    const Target *chosen)
{
    if (chosen != NULL && chosen->kind == TARGET_PLAYER)
        return chosen->side;

    return effect_player(pending, effect);
}


/*
    The card's live instance if it's still on the board,
    else its snapshot (dead creatures), else NULL.
*/
static const CardInstance *source_state(
    GameState *game,
    const PendingEffect *pending)
{
    const CardInstance *instance = source_instance(game, pending);

    if (instance != NULL)
        return instance;

    return pending->has_snapshot ? &pending->snapshot : NULL;
}


static bool side_matches(
    int filter,
    int side,
    int controller)
{
    if (filter == SIDE_ALLY)
        return side == controller;

    if (filter == SIDE_ENEMY)
        return side != controller;

    return true;
}


/*
    `per` / `if`: a number measured on the board now.
*/
static int measure_value(
    GameState *game,
    const PendingEffect *pending,
    const Measure *measure)
{
    const CardInstance *self;
    int total = 0;

    switch (measure->kind)
    {
    case MEASURE_CREATURES:
        for (int side = 0; side < PLAYER_COUNT; side++)
        {
            for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
            {
                const CardInstance *instance = &game->board.cards[side][slot];

                if (!instance->active || instance->card == NULL ||
                    instance->card->card_type != CARD_CREATURE ||
                    !side_matches(measure->side, side, pending->controller))
                {
                    continue;
                }

                if (measure->race != ANY_RACE && !instance->card->race[measure->race])
                    continue;

                if (measure->other && pending->source.slot != NO_SLOT &&
                    instance->uid == pending->source_uid)
                {
                    continue;
                }

                total++;
            }
        }
        return total;

    case MEASURE_COUNTERS:
        return count_status_on_board(game, measure->status);

    case MEASURE_ENEMY_CARDS:
        for (int slot = 0; slot < BOARD_SLOTS; slot++)
        {
            if (game->board.cards[1 - pending->controller][slot].active)
                total++;
        }
        return total;

    case MEASURE_OWN_ATK:
        self = source_state(game, pending);
        return self != NULL ? self->atk : 0;

    case MEASURE_MANA:
        return game->players[pending->controller].mana;

    case MEASURE_TRIGGER_AMOUNT:
        return pending->trigger_amount;

    case MEASURE_DISCARDED:
        return game->last_discarded;

    case MEASURE_DESTROYED_HP:
        return game->last_destroyed_hp;

    case MEASURE_DESTROYED_ATK:
        return game->last_destroyed_atk;

    case MEASURE_OWN_COUNTERS:
        self = source_state(game, pending);

        if (self == NULL)
            return 0;

        for (int s = 0; s < STATUS_COUNT; s++)
        {
            if (is_duration_status(s))
                total += self->current_status[s];
        }
        return total;

    case MEASURE_KILLED_BY:
        self = pending->has_snapshot ? &pending->snapshot : NULL;

        return self != NULL && self->has_taken_damage &&
               self->last_damage.cause == DAMAGE_STATUS &&
               self->last_damage.status == measure->status;

    default:
        return 1;
    }
}


/*
    The multiplier from `per` (1 without one).
*/
static int effect_scale(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect)
{
    if (effect->per.kind == MEASURE_NONE)
        return 1;

    return measure_value(game, pending, &effect->per);
}


static bool condition_holds(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect)
{
    int value;

    if (effect->condition.kind == MEASURE_NONE)
        return true;

    value = measure_value(game, pending, &effect->condition);

    return value >= effect->condition.min && value <= effect->condition.max;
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
    if (!instance->active || instance->card == NULL)
        return false;

    if (instance->card->card_type != (effect->artifacts ? CARD_ARTIFACT : CARD_CREATURE))
        return false;

    if (effect->id != EFFECT_SUMMON && effect->max_cost != NO_COST_LIMIT &&
        instance->card->cost > effect->max_cost)
    {
        return false;
    }

    if (effect->min_status != STATUS_COUNT &&
        instance->current_status[effect->min_status] < effect->status_min)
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

    for (int side = 0; side < PLAYER_COUNT && !effect->only_players; side++)
    {
        for (int slot = effect->artifacts ? ARTIFACT_SLOT : FIRST_CREATURE_SLOT;
             slot < (effect->artifacts ? ARTIFACT_SLOT + 1 : BOARD_SLOTS);
             slot++)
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


/*
    One whenever-effect of a watcher about a subject
    creature.
*/
static void queue_whenever(
    GameState *game,
    const CardInstance *watcher,
    SlotRef where,
    int effect_index,
    SlotRef subject,
    const CardInstance *subject_state,
    int amount)
{
    PendingEffect pending;

    memset(&pending, 0, sizeof(PendingEffect));

    pending.card = watcher->card;
    pending.effect_index = effect_index;
    pending.controller = watcher->owner;
    pending.source = where;
    pending.source_uid = watcher->uid;
    pending.snapshot = *watcher;
    pending.has_snapshot = true;
    pending.subject = subject;
    pending.subject_snapshot = *subject_state;
    pending.has_subject = true;
    pending.trigger_amount = amount;

    push_pending(game, &pending);
}


/*
    Does a whenever-effect care about this subject (side
    relative to the watcher's owner, race, other / self,
    status)?
*/
static bool watcher_cares(
    const Effect *effect,
    const CardInstance *watcher,
    const CardInstance *subject,
    StatusEffect status)
{
    if (!subject_matches(effect, watcher->owner, subject))
        return false;

    if (effect->other && subject->uid == watcher->uid)
        return false;

    if (effect->watch_self && subject->uid != watcher->uid)
        return false;

    if (effect->trigger == TRIGGER_STATUS_GAINED &&
        effect->status != STATUS_COUNT && effect->status != status)
    {
        return false;
    }

    return true;
}


/*
    Every card on the board that could watch: the
    environment, both artifacts, every creature.
*/
static int collect_watchers(
    GameState *game,
    CardInstance **watchers,
    SlotRef *where)
{
    int count = 0;

    if (game->board.environment.active)
    {
        watchers[count] = &game->board.environment;
        where[count] = no_slot();
        count++;
    }

    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        for (int slot = 0; slot < BOARD_SLOTS; slot++)
        {
            if (!game->board.cards[side][slot].active)
                continue;

            watchers[count] = &game->board.cards[side][slot];
            where[count].side = side;
            where[count].slot = slot;
            count++;
        }
    }

    return count;
}


/*
    "Whenever you discard a card" (Thought Reaper), "whenever
    a player draws a card outside the draw step" (Realm of
    Oblivion). `side` is relative to the watcher's owner;
    the "subject" is the player who discarded / drew.
*/
static void queue_player_watchers(
    GameState *game,
    const GameEvent *event)
{
    CardInstance *watchers[1 + PLAYER_COUNT * BOARD_SLOTS];
    SlotRef where[1 + PLAYER_COUNT * BOARD_SLOTS];
    CardInstance subject;
    EffectTrigger trigger;
    int count;

    if (event->type == EV_CARD_DRAWN)
    {
        if (game->in_draw_step)
            return;
        trigger = TRIGGER_CARD_DRAWN;
    }
    else
        trigger = TRIGGER_CARD_DISCARDED;

    if (game->resolving_trigger == trigger || event->player < 0 || event->player >= PLAYER_COUNT)
        return;

    memset(&subject, 0, sizeof(subject));
    subject.owner = event->player;

    count = collect_watchers(game, watchers, where);

    for (int w = 0; w < count; w++)
    {
        const Card *card = watchers[w]->card;

        for (int i = 0; i < card->effect_count; i++)
        {
            const Effect *effect = &card->effects[i];

            if (effect->trigger != trigger)
                continue;

            if ((effect->watch_side == SIDE_ALLY && event->player != watchers[w]->owner) ||
                (effect->watch_side == SIDE_ENEMY && event->player == watchers[w]->owner))
            {
                continue;
            }

            queue_whenever(game, watchers[w], where[w], i, no_slot(), &subject, 1);
        }
    }
}


void queue_event_watchers(
    GameState *game,
    const GameEvent *event)
{
    CardInstance *watchers[1 + PLAYER_COUNT * BOARD_SLOTS];
    SlotRef where[1 + PLAYER_COUNT * BOARD_SLOTS];
    EffectTrigger trigger;
    const CardInstance *subject;
    int amount = event->amount;
    int count;

    if (game == NULL || event == NULL)
        return;

    if (event->type == EV_CARD_DISCARDED || event->type == EV_CARD_DRAWN)
    {
        queue_player_watchers(game, event);
        return;
    }

    switch (event->type)
    {
    case EV_CARD_ENTERED:   trigger = TRIGGER_CREATURE_ENTERS; amount = 0; break;
    case EV_ATK_CHANGED:    trigger = TRIGGER_ATK_GAINED;      break;
    case EV_HEALED:
    case EV_HP_GAINED:      trigger = TRIGGER_HP_GAINED;       break;
    case EV_STATUS_APPLIED: trigger = TRIGGER_STATUS_GAINED;   break;
    default:                return;
    }

    if (trigger != TRIGGER_CREATURE_ENTERS && amount <= 0)
        return;

    /*
        A whenever-effect never sets off another one of the
        same kind (two Remoras would buff each other
        forever).
    */
    if (game->resolving_trigger == trigger)
        return;

    subject = instance_at(game, event->target);

    if (subject == NULL || !subject->active || subject->card == NULL ||
        subject->card->card_type != CARD_CREATURE)
    {
        return;
    }

    count = collect_watchers(game, watchers, where);

    for (int w = 0; w < count; w++)
    {
        const Card *card = watchers[w]->card;

        for (int i = 0; i < card->effect_count; i++)
        {
            const Effect *effect = &card->effects[i];

            if (effect->trigger != trigger ||
                !watcher_cares(effect, watchers[w], subject, event->status))
            {
                continue;
            }

            queue_whenever(game, watchers[w], where[w], i,
                           event->target, subject, amount);
        }
    }
}


void queue_death_watchers(
    GameState *game,
    SlotRef dead,
    const CardInstance *snapshot)
{
    if (game == NULL || snapshot == NULL || snapshot->card == NULL)
        return;

    /*
        Creatures: "whenever another creature dies"
        (any_death) and "whenever it kills a creature"
        (on_kill: the creature that dealt the last damage).
    */
    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
        {
            CardInstance *watcher = &game->board.cards[side][slot];
            SlotRef where;
            bool killer;

            if (!watcher->active || watcher->card == NULL)
                continue;

            where.side = side;
            where.slot = slot;

            killer = snapshot->has_taken_damage &&
                     snapshot->last_damage.source.side == side &&
                     snapshot->last_damage.source.slot == slot &&
                     snapshot->last_damage.source_card == watcher->card &&
                     watcher->hp > 0;

            for (int i = 0; i < watcher->card->effect_count; i++)
            {
                const Effect *effect = &watcher->card->effects[i];

                if ((effect->trigger == TRIGGER_ANY_DEATH &&
                     subject_matches(effect, watcher->owner, snapshot)) ||
                    (effect->trigger == TRIGGER_ON_KILL && killer))
                {
                    queue_whenever(game, watcher, where, i, dead, snapshot, 0);
                }
            }
        }
    }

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


static void queue_each_turn(
    GameState *game,
    int player,
    EffectTrigger trigger)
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
            game, game->board.environment.card, trigger,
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
            trigger, player, artifact, NULL);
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
            game, instance->card, trigger,
            player, ref, NULL);
    }
}


void queue_turn_start_effects(
    GameState *game,
    int player)
{
    queue_each_turn(game, player, TRIGGER_TURN_START);
}


void queue_before_draw_effects(
    GameState *game,
    int player)
{
    queue_each_turn(game, player, TRIGGER_BEFORE_DRAW);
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
    game->last_discarded = 0;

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

        game->last_discarded += discard_card(game, player, cards[game_random(game, count)]);
    }
}


/*
    A creature to summon: by name, or a random creature of
    the race with cost <= max_cost. A random pick is never
    the summoning card itself (a Dragon Egg hatches into a
    real dragon).
*/
static Card *pick_summon(
    GameState *game,
    const Effect *effect,
    const Card *summoner)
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

        if (card == summoner)
            continue;

        matches[count++] = card;
    }

    return count > 0 ? matches[game_random(game, count)] : NULL;
}


/*
    [7] Summon X creatures (EFFECT_ALL: until the side is
    full) on the player's side. Target "subject": one, in
    the dead creature's slot.
*/
/*
    Ancient Hydra: the new creature gets a status and / or
    a set ability value.
*/
static void finish_spawn(
    GameState *game,
    const Effect *effect,
    SlotRef where)
{
    CardInstance *instance = instance_at(game, where);

    if (instance == NULL)
        return;

    if (effect->spawn_ability[0] != '\0' &&
        !strcasecmp(effect->spawn_ability, "Multiple Attacks"))
    {
        instance->multiple_attacks = effect->spawn_ability_value;
        instance->attacks_remaining = effect->spawn_ability_value;
    }

    if (effect->spawn_status != STATUS_COUNT && effect->status_amount > 0)
        apply_status(game, where, effect->spawn_status, effect->status_amount, no_slot());
}


static void summon_effect(
    GameState *game,
    int side,
    const Effect *effect,
    const PendingEffect *pending)
{
    if (effect->target == EFFECT_TARGET_SUBJECT)
    {
        Card *card = pending->has_subject ? pick_summon(game, effect, pending->card) : NULL;

        if (card != NULL && card->card_type == CARD_CREATURE &&
            spawn_creature_at(game, pending->subject, card) >= 0)
        {
            finish_spawn(game, effect, pending->subject);
        }

        return;
    }

    int amount = effect->amount == EFFECT_ALL ? CREATURE_SLOTS : effect->amount;

    for (int n = 0; n < amount; n++)
    {
        Card *card = pick_summon(game, effect, pending->card);
        SlotRef where;

        if (card == NULL || card->card_type != CARD_CREATURE)
            return;

        where.side = side;
        where.slot = spawn_creature(game, side, card);

        if (where.slot < 0)
            return;

        finish_spawn(game, effect, where);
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
    The previous effect's target (same_target / linked),
    if it was picked for this card just before and the
    creature is still there.
*/
static bool previous_target(
    GameState *game,
    const PendingEffect *pending,
    Target *out)
{
    if (game->last_target_card != pending->card ||
        game->last_target_index != pending->effect_index - 1 ||
        game->last_target_serial != game->resolve_serial - 1)
    {
        return false;
    }

    if (game->last_target.kind == TARGET_CREATURE)
    {
        CardInstance *instance = instance_at(game, target_slot(&game->last_target));

        if (instance == NULL || !instance->active ||
            instance->uid != game->last_target_uid)
        {
            return false;
        }
    }

    *out = game->last_target;
    return true;
}


static void remember_target(
    GameState *game,
    const PendingEffect *pending,
    const Target *target)
{
    game->last_target = *target;
    game->last_target_card = pending->card;
    game->last_target_index = pending->effect_index;
    game->last_target_serial = game->resolve_serial;
    game->last_target_uid = -1;

    if (target->kind == TARGET_CREATURE)
    {
        CardInstance *instance = instance_at(game, target_slot(target));

        game->last_target_uid = instance != NULL ? instance->uid : -1;
    }
}


static DamageInfo effect_damage(
    GameState *game,
    const PendingEffect *pending,
    AttackType type)
{
    DamageInfo info = make_damage(game, type, DAMAGE_EFFECT, pending->source);

    info.source_card = pending->card;
    return info;
}


/*
    [9] damage to one creature (vs_race, drain, per).
*/
static void damage_creature(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect,
    SlotRef ref,
    int scale)
{
    CardInstance *instance = instance_at(game, ref);
    DamageInfo info = effect_damage(
        game, pending, effect->destroyed_type ? game->last_destroyed_type : effect->damage_type);
    int amount = effect->amount;
    int dealt;

    if (instance == NULL)
        return;

    if (effect->vs_race != ANY_RACE && instance->card->race[effect->vs_race])
        amount = effect->vs_amount;

    dealt = deal_damage(game, ref, amount * scale, &info);

    if (effect->drain && dealt > 0)
        heal_player(game, pending->controller, dealt);
}


/*
    [25] Transform: annihilate, then spawn `card` (or a
    fresh copy of the same card) in the same slot.
*/
static void transform_creature(
    GameState *game,
    const Effect *effect,
    SlotRef ref)
{
    CardInstance *instance = instance_at(game, ref);
    Card *card;

    if (instance == NULL || instance->card == NULL)
        return;

    card = effect->card_name[0] != '\0'
         ? find_card_by_name(game->card_db, effect->card_name)
         : instance->card;

    if (card == NULL || card->card_type != CARD_CREATURE)
        return;

    annihilate_card(game, ref);
    spawn_creature_at(game, ref, card);
}


/*
    [32] Harvester Crab: destroy your creatures named
    `card` without paying out their stored mana; the target
    gets +ATK equal to that mana.
*/
static void sacrifice_for_atk(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect,
    SlotRef ref)
{
    int mana = 0;
    int target_uid;
    CardInstance *target = instance_at(game, ref);

    if (target == NULL)
        return;

    target_uid = target->uid;

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        CardInstance *instance = &game->board.cards[pending->controller][slot];
        SlotRef where;

        if (!instance->active || instance->card == NULL ||
            strcasecmp(instance->card->name, effect->card_name) != 0)
        {
            continue;
        }

        mana += instance->stored_mana;
        instance->stored_mana = 0;

        where.side = pending->controller;
        where.slot = slot;
        destroy_card(game, where);
    }

    target = instance_at(game, ref);

    if (mana > 0 && target != NULL && target->active && target->uid == target_uid)
        modify_atk(game, ref, mana);
}


/*
    Effects applied to one creature (or artifact).
*/
static void apply_to_creature(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect,
    SlotRef ref)
{
    int scale;

    if (instance_at(game, ref) == NULL)
        return;

    scale = effect_scale(game, pending, effect);

    switch (effect->id)
    {
    case EFFECT_BUFF_RACE:
        buff_creature(game, ref, effect->atk * scale, effect->hp * scale, pending);
        break;

    case EFFECT_INFLICT:
        apply_status(game, ref, effect->status, effect->amount * scale, pending->source);
        break;

    case EFFECT_GRANT_ABILITY:
        grant_ability(game, ref, effect, pending);
        break;

    case EFFECT_DAMAGE:
        damage_creature(game, pending, effect, ref, scale);
        break;

    case EFFECT_CLEANSE:
        if (effect->status == STATUS_COUNT)
            clear_statuses(game, ref, effect->keep_permanent);
        else
            remove_status(game, ref, effect->status, -1);
        break;

    case EFFECT_MULTIPLY_STATUS:
    {
        CardInstance *instance = instance_at(game, ref);
        int counters = instance->current_status[effect->status];

        if (counters > 0 && effect->amount > 1)
            apply_status(game, ref, effect->status,
                         counters * (effect->amount - 1), pending->source);
        break;
    }

    case EFFECT_HEAL:
        heal_creature(game, ref, effect->amount * scale);
        break;

    case EFFECT_RETURN_TO_HAND:
    {
        CardInstance *instance = instance_at(game, ref);
        int owner = instance->owner;
        int cost = instance->card->cost;

        return_to_hand(game, ref);

        if (effect->refund && cost > 0)
            change_mana(game, owner, cost);
        break;
    }

    case EFFECT_TRANSFORM:
        transform_creature(game, effect, ref);
        break;

    case EFFECT_DESTROY:
    {
        CardInstance *instance = instance_at(game, ref);
        int hp = instance->hp;
        int atk = instance->atk;
        AttackType type = instance->card->atk_type;
        int removed = effect->annihilate ? annihilate_card(game, ref) : destroy_card(game, ref);

        /*
            Soul Offering / Soul Burst use what was removed.
        */
        if (removed)
        {
            game->last_destroyed_hp += hp > 0 ? hp : 0;
            game->last_destroyed_atk += atk;
            game->last_destroyed_type = type;
        }
        break;
    }

    case EFFECT_TRANSFER_STATUS:
    {
        Target from;

        if (effect->linked && previous_target(game, pending, &from) &&
            from.kind == TARGET_CREATURE &&
            !(from.side == ref.side && from.slot == ref.slot))
        {
            transfer_statuses(game, target_slot(&from), ref);
        }
        break;
    }

    case EFFECT_SACRIFICE_FOR_ATK:
        sacrifice_for_atk(game, pending, effect, ref);
        break;

    default:
        break;
    }
}


/*
    [33] Sea King's Trident: the previous target (an ally
    creature) deals its ATK to this target if it's of race
    R; twice its ATK if it's `card`.
*/
static void trident_strike(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect,
    const Target *chosen)
{
    Target from;
    CardInstance *striker;
    DamageInfo info;
    int damage;

    if (chosen == NULL || !previous_target(game, pending, &from) ||
        from.kind != TARGET_CREATURE)
    {
        return;
    }

    striker = instance_at(game, target_slot(&from));

    if (striker == NULL ||
        (effect->vs_race != ANY_RACE && !striker->card->race[effect->vs_race]))
    {
        return;
    }

    damage = striker->atk;

    if (effect->card_name[0] != '\0' &&
        !strcasecmp(striker->card->name, effect->card_name))
    {
        damage *= 2;
    }

    info = make_damage(game, striker->atk_type, DAMAGE_EFFECT, target_slot(&from));
    info.source_card = striker->card;

    if (chosen->kind == TARGET_PLAYER)
        damage_player(game, chosen->side, damage, &info);
    else if (chosen->kind == TARGET_CREATURE)
        deal_damage(game, target_slot(chosen), damage, &info);
}


/*
    [28] Necromance: summon `card` (a Skeleton), then give
    it the stats and standard abilities of the last creature
    that fell (not its effects). It keeps its own on-enter
    effects (the Skeleton's Decay 1).
*/
static void necromance(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect)
{
    const GraveyardEntry *fallen = last_fallen_creature(&game->board);
    Card *card = find_card_by_name(game->card_db, effect->card_name);
    CardInstance *spawned;
    CardInstance copy;
    int slot;

    if (fallen == NULL || fallen->card == NULL || card == NULL)
        return;

    slot = spawn_creature(game, pending->controller, card);

    if (slot < 0)
        return;

    spawned = &game->board.cards[pending->controller][slot];

    /*
        The fallen creature's printed stats and abilities.
    */
    init_card_instance(&copy, (Card *)fallen->card, pending->controller);

    spawned->atk = copy.atk;
    spawned->hp = copy.hp;
    spawned->max_hp = copy.max_hp;
    spawned->atk_type = copy.atk_type;
    spawned->first_strike = copy.first_strike;
    spawned->guardian = copy.guardian;
    spawned->healer = copy.healer;
    spawned->vampirism = copy.vampirism;
    spawned->mana_harvest = copy.mana_harvest;
    spawned->mana_generation = copy.mana_generation;
    spawned->berserk = copy.berserk;
    spawned->multiple_attacks = copy.multiple_attacks;
    spawned->attacks_remaining = copy.multiple_attacks;

    memcpy(spawned->attack_immunity, copy.attack_immunity, sizeof(copy.attack_immunity));
    memcpy(spawned->status_immunity, copy.status_immunity, sizeof(copy.status_immunity));

    /*
        The Skeleton still decays.
    */
    spawned->status_immunity[STATUS_DECAY] = false;
}


/*
    Does the card name / type match a search?
*/
typedef struct
{
    const char *name;
    int card_type;
} CardQuery;

static bool card_matches_query(
    const Card *card,
    void *context)
{
    const CardQuery *query = context;

    if (query->name != NULL && query->name[0] != '\0')
        return !strcasecmp(card->name, query->name);

    return query->card_type == CARD_NONE || (int)card->card_type == query->card_type;
}


static void add_to_hand_effect(
    GameState *game,
    int player,
    const Effect *effect)
{
    Card *card = find_card_by_name(game->card_db, effect->card_name);

    if (card == NULL)
        return;

    if (effect->unique)
    {
        for (int i = 0; i < MAX_HAND_SIZE; i++)
        {
            if (game->players[player].hand[i] == card)
                return;
        }
    }

    for (int n = 0; n < (effect->amount > 0 ? effect->amount : 1); n++)
        add_card_to_hand(game, player, card);
}


static bool is_creature_effect(
    EffectId id)
{
    return id == EFFECT_BUFF_RACE ||
           id == EFFECT_INFLICT ||
           id == EFFECT_GRANT_ABILITY ||
           id == EFFECT_DAMAGE ||
           id == EFFECT_CLEANSE ||
           id == EFFECT_MULTIPLY_STATUS ||
           id == EFFECT_HEAL ||
           id == EFFECT_RETURN_TO_HAND ||
           id == EFFECT_TRANSFORM ||
           id == EFFECT_DESTROY ||
           id == EFFECT_TRANSFER_STATUS ||
           id == EFFECT_SACRIFICE_FOR_ATK ||
           id == EFFECT_TRIDENT;
}


/*
    Effects whose target is picked: creature effects with
    "chosen", and "chosen_player" effects (Amnesia).
*/
static bool picks_target(
    const Effect *effect)
{
    return effect_needs_choice(effect) &&
           (is_creature_effect(effect->id) || effect->only_players);
}


/*
    The creature the trigger is about (if it is still that
    creature).
*/
static bool subject_ref(
    GameState *game,
    const PendingEffect *pending,
    SlotRef *out)
{
    CardInstance *instance;

    if (!pending->has_subject)
        return false;

    instance = instance_at(game, pending->subject);

    if (instance == NULL || !instance->active ||
        instance->uid != pending->subject_snapshot.uid)
    {
        return false;
    }

    *out = pending->subject;
    return true;
}


/*
    On death: the creature that killed it, if it is still
    on the board.
*/
static bool killer_ref(
    GameState *game,
    const PendingEffect *pending,
    SlotRef *out)
{
    const CardInstance *dead = pending->has_snapshot ? &pending->snapshot : NULL;
    CardInstance *killer;

    if (dead == NULL || !dead->has_taken_damage ||
        dead->last_damage.source.slot == NO_SLOT)
    {
        return false;
    }

    killer = instance_at(game, dead->last_damage.source);

    if (killer == NULL || !killer->active ||
        killer->card != dead->last_damage.source_card ||
        killer->card->card_type != CARD_CREATURE)
    {
        return false;
    }

    *out = dead->last_damage.source;
    return true;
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
        draw_effect(game, target_player(pending, effect, chosen),
                    effect->amount == EFFECT_ALL ? EFFECT_ALL
                                                 : effect->amount * effect_scale(game, pending, effect));
        return;

    case EFFECT_DISCARD:
        discard_effect(game, target_player(pending, effect, chosen), effect->amount);
        return;

    case EFFECT_SUMMON:
        summon_effect(game, target_player(pending, effect, chosen), effect, pending);
        return;

    case EFFECT_NECROMANCE:
        necromance(game, pending, effect);
        return;

    case EFFECT_SEARCH_DECK:
    {
        CardQuery query;

        query.name = effect->card_name;
        query.card_type = effect->card_type;

        search_deck(game, target_player(pending, effect, chosen), card_matches_query, &query);
        return;
    }

    case EFFECT_ADD_TO_HAND:
        add_to_hand_effect(game, target_player(pending, effect, chosen), effect);
        return;

    case EFFECT_ADD_USAGE:
    {
        int side = target_player(pending, effect, chosen);
        CardInstance *artifact = &game->board.cards[side][ARTIFACT_SLOT];

        if (artifact->active && artifact->card->usage > 0 && effect->amount > 0)
        {
            GameEvent event = make_event(EV_USAGE_CHANGED);

            artifact->usage += effect->amount;

            event.player = side;
            event.target.side = side;
            event.target.slot = ARTIFACT_SLOT;
            event.card = artifact->card;
            event.amount = artifact->usage;

            emit_event(game, &event);
        }
        return;
    }

    case EFFECT_TRIDENT:
        trident_strike(game, pending, effect, chosen);
        return;

    case EFFECT_GAIN_MANA:
        change_mana(game, target_player(pending, effect, chosen),
                    effect->amount * effect_scale(game, pending, effect));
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

    if (effect->id == EFFECT_DESTROY)
    {
        game->last_destroyed_hp = 0;
        game->last_destroyed_atk = 0;
        game->last_destroyed_type = ATTACK_NONE;
    }

    /*
        Healing a player: "You gain 4 HP" (Guardian Angel,
        Soul Offering).
    */
    if (effect->id == EFFECT_HEAL &&
        (effect->target == EFFECT_TARGET_PLAYER ||
         (chosen != NULL && chosen->kind == TARGET_PLAYER)))
    {
        heal_player(game, target_player(pending, effect, chosen),
                    effect->amount * effect_scale(game, pending, effect));
        return;
    }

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
            game, effect->destroyed_type ? game->last_destroyed_type : effect->damage_type,
            effect->hp_cost ? DAMAGE_HP_COST : DAMAGE_EFFECT, pending->source);
        int player;

        if (chosen != NULL && chosen->kind == TARGET_PLAYER)
            player = chosen->side;
        else if (effect->target == EFFECT_TARGET_SUBJECT)
            player = pending->has_subject ? pending->subject_snapshot.owner : -1;
        else
            player = effect_player(pending, effect);

        info.source_card = pending->card;

        if (player >= 0)
        {
            int dealt = damage_player(game, player,
                                      effect->amount * effect_scale(game, pending, effect),
                                      &info);

            if (effect->drain && dealt > 0)
                heal_player(game, pending->controller, dealt);
        }
        return;
    }

    switch (effect->target)
    {
    case EFFECT_TARGET_SELF:
        if (source_instance(game, pending) != NULL)
            apply_to_creature(game, pending, effect, pending->source);
        break;

    case EFFECT_TARGET_SUBJECT:
    {
        SlotRef ref;

        if (subject_ref(game, pending, &ref))
            apply_to_creature(game, pending, effect, ref);
        break;
    }

    case EFFECT_TARGET_KILLER:
    {
        SlotRef ref;

        if (killer_ref(game, pending, &ref))
            apply_to_creature(game, pending, effect, ref);
        break;
    }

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
                target_slot(&targets[game_random(game, count)]));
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
    event.amount = effect->id == EFFECT_DAMAGE
                 ? effect->amount * effect_scale(game, pending, effect) : 0;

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
        damage_player(game, pending->controller, event.amount, &info);
    }

    return true;
}


/*
    Apply with a target, remembering it for a following
    same_target / linked effect of the same card.
*/
static void apply_targeted(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect,
    const Target *chosen)
{
    if (reflect_spell(game, pending, effect, chosen))
        return;

    Target target = *chosen;
    int uid = -1;

    /*
        Remembered after applying (a linked effect needs the
        previous target, not its own), with the uid it had
        when picked.
    */
    if (target.kind == TARGET_CREATURE)
    {
        CardInstance *instance = instance_at(game, target_slot(&target));

        uid = instance != NULL ? instance->uid : -1;
    }

    emit_effect_event(game, EV_EFFECT_TRIGGERED, pending);
    apply_effect(game, pending, chosen);

    remember_target(game, pending, &target);
    game->last_target_uid = uid;
}


static void resolve_effect(
    GameState *game,
    const PendingEffect *pending,
    const Effect *effect)
{
    Target chosen;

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
        "If ...": nothing happens otherwise (not a fizzle).
    */
    if (!condition_holds(game, pending, effect))
        return;

    /*
        The same target as the card's previous effect.
    */
    if (effect->same_target)
    {
        if (!previous_target(game, pending, &chosen))
        {
            emit_effect_event(game, EV_EFFECT_FIZZLED, pending);
            return;
        }

        /*
            The previous effect hit a player: only damage and
            healing apply to players (Fireball's burn is for
            creatures).
        */
        if (chosen.kind == TARGET_PLAYER &&
            effect->id != EFFECT_DAMAGE && effect->id != EFFECT_HEAL)
        {
            return;
        }

        apply_targeted(game, pending, effect, &chosen);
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

        apply_targeted(game, pending, effect, &pending->preset);
        return;
    }

    if (picks_target(effect))
    {
        if (!choose_effect_target(game, pending, &chosen))
        {
            emit_effect_event(game, EV_EFFECT_FIZZLED, pending);
            return;
        }

        apply_targeted(game, pending, effect, &chosen);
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


static void resolve_one(
    GameState *game,
    const PendingEffect *pending)
{
    const Effect *effect = pending_effect(pending);
    EffectTrigger previous;
    int mana_spent = 0;

    if (effect == NULL)
        return;

    game->resolve_serial++;

    /*
        Mana Burst: "lose all your mana" - measured before,
        spent after.
    */
    if (effect->per.kind == MEASURE_MANA && effect->per.spend)
        mana_spent = game->players[pending->controller].mana;

    previous = game->resolving_trigger;
    game->resolving_trigger = effect->trigger;

    resolve_effect(game, pending, effect);

    game->resolving_trigger = previous;

    if (mana_spent > 0)
        change_mana(game, pending->controller, -mana_spent);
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
            /*
                ...and only to a card: attacks can't be
                countered.
            */
            if (game->stack_count == 0 || game->stack[game->stack_count - 1].is_attack)
                return false;

            continue;
        }

        if (effect->trigger != TRIGGER_ON_CAST ||
            !picks_target(effect) ||
            effect->or_player || effect->same_target)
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
            if (stack_index > 0 && !game->stack[stack_index - 1].is_attack)
            {
                entry->targets[i].kind = TARGET_STACK;
                entry->targets[i].side = game->stack[stack_index - 1].caster;
                entry->targets[i].slot = stack_index - 1;
                entry->target_uids[i] = game->stack[stack_index - 1].uid;
                entry->has_target[i] = true;
            }
            continue;
        }

        if (!picks_target(effect) ||
            effect->same_target)
        {
            continue;
        }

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
    const char *noun = effect->artifacts ? "artifact" : "creature";
    char filter[64] = "";

    if (effect->race != ANY_RACE)
        snprintf(race, sizeof(race), "%s ", race_name(effect->race));

    /*
        Only damage and healing reach a player hit by the
        previous effect (Fireball's burn).
    */
    if (effect->same_target)
    {
        snprintf(out, size, effect->id == EFFECT_DAMAGE || effect->id == EFFECT_HEAL
                                ? "the same target" : "the same creature");
        return;
    }

    if (effect->id != EFFECT_SUMMON && effect->max_cost != NO_COST_LIMIT)
        snprintf(filter, sizeof(filter), " costing %d or less", effect->max_cost);
    else if (effect->min_status != STATUS_COUNT)
        snprintf(filter, sizeof(filter), " with %d+ %s", effect->status_min,
                 status_name(effect->min_status));

    switch (effect->target)
    {
    case EFFECT_TARGET_SELF:
        snprintf(out, size, "itself");
        break;

    case EFFECT_TARGET_KILLER:
        snprintf(out, size, "the creature that killed it");
        break;

    case EFFECT_TARGET_SUBJECT:
        snprintf(out, size, "it");
        break;

    case EFFECT_TARGET_PLAYER:
        snprintf(out, size, "%s", effect->side == SIDE_ENEMY ? "the enemy player" : "you");
        break;

    case EFFECT_TARGET_CHOSEN:
        if (effect->only_players)
        {
            snprintf(out, size, "target player");
            break;
        }

        snprintf(out, size, "target %s%s%s%s%s%s",
                 effect->other ? "other " : "",
                 side_word(effect->side), race, noun,
                 effect->players ? " or player" : "", filter);
        break;

    case EFFECT_TARGET_RANDOM:
        snprintf(out, size, "a random %s%s%s%s%s",
                 effect->other ? "other " : "",
                 side_word(effect->side), race, noun, filter);
        break;

    case EFFECT_TARGET_ALL:
    default:
        snprintf(out, size, "all %s%s%s%ss%s",
                 effect->other ? "other " : "",
                 side_word(effect->side), race, noun, filter);
        break;
    }
}


static const char *player_word(
    const Effect *effect)
{
    if (effect->only_players)
        return "target player";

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
    case TRIGGER_BEFORE_DRAW: return "Each turn, before your draw";
    case TRIGGER_ANY_DEATH:  return "When a creature dies";
    case TRIGGER_ACTIVATED:  return "Activate";
    case TRIGGER_PASSIVE:    return "While active";
    case TRIGGER_ON_KILL:    return "When it kills a creature";
    default:                 return "";
    }
}


/*
    "another ally Elf", "a creature", "it" (whenever-
    triggers: who the trigger is about).
*/
static void describe_subject(
    const Effect *effect,
    char *out,
    size_t size)
{
    if (effect->watch_self)
    {
        snprintf(out, size, "it");
        return;
    }

    snprintf(out, size, "%s%s%s",
             effect->other ? "another " :
             effect->side != SIDE_ANY ? "an " : "a ",
             side_word(effect->side),
             effect->race != ANY_RACE ? race_name(effect->race) : "creature");
}


static void whenever_label(
    const Effect *effect,
    char *out,
    size_t size)
{
    char subject[96];

    describe_subject(effect, subject, sizeof(subject));

    switch (effect->trigger)
    {
    case TRIGGER_CREATURE_ENTERS:
        snprintf(out, size, "Whenever %s enters", subject);
        break;
    case TRIGGER_ATK_GAINED:
        snprintf(out, size, "Whenever %s gains ATK", subject);
        break;
    case TRIGGER_HP_GAINED:
        snprintf(out, size, "Whenever %s gains HP", subject);
        break;
    case TRIGGER_STATUS_GAINED:
        snprintf(out, size, "Whenever %s gets %s", subject,
                 effect->status != STATUS_COUNT ? status_name(effect->status) : "a status");
        break;
    case TRIGGER_CARD_DISCARDED:
        snprintf(out, size, "Whenever %s a card",
                 effect->watch_side == SIDE_ALLY ? "you discard" :
                 effect->watch_side == SIDE_ENEMY ? "the enemy discards" : "a player discards");
        break;
    case TRIGGER_CARD_DRAWN:
        snprintf(out, size, "Whenever %s a card (not in the draw step)",
                 effect->watch_side == SIDE_ALLY ? "you draw" :
                 effect->watch_side == SIDE_ENEMY ? "the enemy draws" : "a player draws");
        break;
    case TRIGGER_ANY_DEATH:
        if (effect->side != SIDE_ANY || effect->race != ANY_RACE || effect->other)
        {
            snprintf(out, size, "Whenever %s dies", subject);
            break;
        }
        /* fall through */
    default:
        snprintf(out, size, "%s", trigger_label(effect->trigger));
        break;
    }
}


/*
    "per burn counter on the board", "if there are 4+ burn
    counters", ...
*/
static void measure_text(
    const Measure *measure,
    char *out,
    size_t size)
{
    char race[64] = "creature";

    if (measure->race != ANY_RACE)
        snprintf(race, sizeof(race), "%s", race_name(measure->race));

    switch (measure->kind)
    {
    case MEASURE_CREATURES:
        snprintf(out, size, "%s%s%s on the board",
                 measure->other ? "other " : "", side_word(measure->side), race);
        break;
    case MEASURE_COUNTERS:
        snprintf(out, size, "%s counter on the board", status_name(measure->status));
        break;
    case MEASURE_ENEMY_CARDS:
        snprintf(out, size, "enemy card on the board");
        break;
    case MEASURE_OWN_ATK:
        snprintf(out, size, "point of its ATK");
        break;
    case MEASURE_MANA:
        snprintf(out, size, "mana you have%s", measure->spend ? " (you lose it all)" : "");
        break;
    case MEASURE_TRIGGER_AMOUNT:
        snprintf(out, size, "point gained");
        break;
    case MEASURE_OWN_COUNTERS:
        snprintf(out, size, "counter on it (not Decay / Blight)");
        break;
    case MEASURE_KILLED_BY:
        snprintf(out, size, "%s", status_name(measure->status));
        break;
    case MEASURE_DISCARDED:
        snprintf(out, size, "card discarded");
        break;
    case MEASURE_DESTROYED_HP:
        snprintf(out, size, "HP the destroyed creatures had");
        break;
    case MEASURE_DESTROYED_ATK:
        snprintf(out, size, "point of the destroyed creature's ATK");
        break;
    default:
        out[0] = '\0';
        break;
    }
}


static void condition_text(
    const Measure *measure,
    char *out,
    size_t size)
{
    char what[96];

    if (measure->kind == MEASURE_KILLED_BY)
    {
        snprintf(out, size, "If it died to %s: ", status_name(measure->status));
        return;
    }

    if (measure->kind == MEASURE_OWN_ATK)
    {
        snprintf(out, size, "If it has %d+ ATK: ", measure->min);
        return;
    }

    if (measure->kind == MEASURE_OWN_COUNTERS)
    {
        snprintf(out, size, "If it had counters (not Decay / Blight): ");
        return;
    }

    measure_text(measure, what, sizeof(what));

    /*
        "burn counter on the board" -> "burn counters"
    */
    if (measure->min > -1000000 && measure->max < 1000000)
        snprintf(out, size, "If there are %d-%d (%s): ", measure->min, measure->max, what);
    else if (measure->min > -1000000)
        snprintf(out, size, "If there are %d+ (%s): ", measure->min, what);
    else if (measure->max == 0)
        snprintf(out, size, "If there is no %s: ", what);
    else
        snprintf(out, size, "If there are at most %d (%s): ", measure->max, what);
}


void describe_effect(
    const Effect *effect,
    char *out,
    size_t size)
{
    char targets[128];
    char what[512];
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
                     player_word(effect), effect->side == SIDE_ENEMY || effect->only_players ? "s" : "");
        else
            snprintf(what, sizeof(what), "%s draw%s %d card%s",
                     player_word(effect), effect->side == SIDE_ENEMY || effect->only_players ? "s" : "",
                     effect->amount, effect->amount == 1 ? "" : "s");
        break;

    case EFFECT_DISCARD:
        if (effect->amount == EFFECT_ALL)
            snprintf(what, sizeof(what), "%s discard%s the whole hand",
                     player_word(effect), effect->side == SIDE_ENEMY || effect->only_players ? "s" : "");
        else
            snprintf(what, sizeof(what), "%s discard%s %d random card%s",
                     player_word(effect), effect->side == SIDE_ENEMY || effect->only_players ? "s" : "",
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
        if (effect->hp_cost)
        {
            snprintf(what, sizeof(what), "%s lose%s %d HP", player_word(effect),
                     effect->side == SIDE_ENEMY ? "s" : "", effect->amount);
            break;
        }

        if (effect->destroyed_type)
        {
            snprintf(what, sizeof(what), "%d damage of its attack type to %s",
                     effect->amount, targets);
            break;
        }

        snprintf(what, sizeof(what), "%d %s%sdamage to %s%s",
                 effect->amount,
                 effect->damage_type != ATTACK_NONE ? attack_type_name(effect->damage_type) : "",
                 effect->damage_type != ATTACK_NONE ? " " : "",
                 effect->target == EFFECT_TARGET_SUBJECT ? (effect->trigger == TRIGGER_CARD_DRAWN || effect->trigger == TRIGGER_CARD_DISCARDED ? "that player" : "its owner") : targets,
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

    case EFFECT_DRAW_STEP_LIMIT:
        snprintf(what, sizeof(what), "players with %d+ cards in hand don't draw in the draw step",
                 effect->amount);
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
        snprintf(what, sizeof(what), "%s%s%screatures attack at most %d time%s per turn",
                 effect->exclude_race != ANY_RACE ? "non-" : "",
                 effect->exclude_race != ANY_RACE ? race_name(effect->exclude_race) : "",
                 effect->exclude_race != ANY_RACE ? " " : "",
                 effect->amount, effect->amount == 1 ? "" : "s");
        break;

    case EFFECT_ABILITY_BONUS:
        if (!strcasecmp(effect->ability, "Berserk"))
            snprintf(what, sizeof(what), "creatures with Berserk get +%d Berserk",
                     effect->ability_value);
        else if (!strcasecmp(effect->ability, "Multiple Attacks"))
            snprintf(what, sizeof(what), "%s creatures get +%d Multiple Attacks",
                     effect->race != ANY_RACE ? race_name(effect->race) : "All",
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

    case EFFECT_CLEANSE:
        if (effect->status == STATUS_COUNT)
            snprintf(what, sizeof(what), "remove all counters%s from %s",
                     effect->keep_permanent ? " (except Decay and Blight)" : "", targets);
        else
            snprintf(what, sizeof(what), "remove all %s from %s",
                     status_name(effect->status), targets);
        break;

    case EFFECT_MULTIPLY_STATUS:
        snprintf(what, sizeof(what), "%s counters on %s are multiplied by %d",
                 status_name(effect->status), targets, effect->amount);
        break;

    case EFFECT_HEAL:
        if (effect->target == EFFECT_TARGET_PLAYER)
            snprintf(what, sizeof(what), "%s gain%s %d HP", player_word(effect),
                     effect->side == SIDE_ENEMY ? "s" : "", effect->amount);
        else
            snprintf(what, sizeof(what), "heal %s by %d", targets, effect->amount);
        break;

    case EFFECT_GAIN_MANA:
        snprintf(what, sizeof(what), "%s %s %d mana", player_word(effect),
                 effect->amount < 0 ? (effect->side == SIDE_ENEMY ? "loses" : "lose")
                                    : (effect->side == SIDE_ENEMY ? "gains" : "gain"),
                 effect->amount < 0 ? -effect->amount : effect->amount);
        break;

    case EFFECT_RETURN_TO_HAND:
        snprintf(what, sizeof(what), "return %s to %s hand%s", targets,
                 effect->target == EFFECT_TARGET_ALL ? "their owners'" : "its owner's",
                 effect->refund ? "; its owner gains mana equal to its cost" : "");
        break;

    case EFFECT_TRANSFORM:
        if (effect->card_name[0] != '\0')
            snprintf(what, sizeof(what), "%s becomes a %s", targets, effect->card_name);
        else
            snprintf(what, sizeof(what), "annihilate %s, then a fresh copy of it enters", targets);
        break;

    case EFFECT_DESTROY:
        snprintf(what, sizeof(what), "%s %s", effect->annihilate ? "annihilate" : "destroy",
                 targets);
        break;

    case EFFECT_TRANSFER_STATUS:
        if (effect->linked)
            snprintf(what, sizeof(what), "move all its counters to %s", targets);
        else
            snprintf(what, sizeof(what), "choose %s", targets);
        break;

    case EFFECT_NECROMANCE:
        snprintf(what, sizeof(what),
                 "summon a %s with the stats and abilities of the last creature that fell",
                 effect->card_name);
        break;

    case EFFECT_SEARCH_DECK:
        if (effect->card_name[0] != '\0')
            snprintf(what, sizeof(what), "put %s from your deck into your hand",
                     effect->card_name);
        else
            snprintf(what, sizeof(what), "put a random %s from your deck into your hand",
                     card_type_name(effect->card_type));
        break;

    case EFFECT_ADD_USAGE:
        snprintf(what, sizeof(what), "your artifact gets %+d Usage", effect->amount);
        break;

    case EFFECT_ADD_TO_HAND:
        snprintf(what, sizeof(what), "get %s %s card%s",
                 strchr("AEIOUaeiou", effect->card_name[0]) != NULL &&
                 effect->card_name[0] != '\0' ? "an" : "a",
                 effect->card_name,
                 effect->unique ? " (if you don't have one)" : "");
        break;

    case EFFECT_SACRIFICE_FOR_ATK:
        snprintf(what, sizeof(what),
                 "destroy your %ss (without their stored mana); %s gets +1 ATK per mana they stored",
                 effect->card_name, targets);
        break;

    case EFFECT_TRIDENT:
        snprintf(what, sizeof(what),
                 "if it's a %s, it deals its ATK%s%s%s to %s",
                 effect->vs_race != ANY_RACE ? race_name(effect->vs_race) : "creature",
                 effect->card_name[0] != '\0' ? " (twice, if it's " : "",
                 effect->card_name,
                 effect->card_name[0] != '\0' ? ")" : "",
                 targets);
        break;

    default:
        snprintf(what, sizeof(what), "effect %d", effect->id);
        break;
    }

    /*
        "... per Burn counter on the board", "If ...: ".
    */
    /*
        "Equal to" what a destroy effect removed (Soul
        Offering, Soul Burst).
    */
    if (effect->amount == 1 && effect->id == EFFECT_HEAL &&
        effect->per.kind == MEASURE_DESTROYED_HP)
    {
        snprintf(what, sizeof(what), "%s gain%s HP equal to the destroyed creatures' total HP",
                 player_word(effect), effect->side == SIDE_ENEMY ? "s" : "");
    }
    else if (effect->amount == 1 && effect->id == EFFECT_DAMAGE && !effect->hp_cost &&
             (effect->per.kind == MEASURE_DESTROYED_ATK || effect->per.kind == MEASURE_OWN_ATK))
    {
        /*
            "Magic damage equal to its ATK to the enemy
            player" (Thought Reaper), not "1 ... per point".
        */
        char type[32] = "";

        if (effect->destroyed_type)
            snprintf(type, sizeof(type), ", of its attack type,");
        else if (effect->damage_type != ATTACK_NONE)
            snprintf(type, sizeof(type), " (%s)", attack_type_name(effect->damage_type));

        snprintf(what, sizeof(what), "damage equal to its ATK%s to %s", type,
                 effect->target == EFFECT_TARGET_SUBJECT ? "that player" : targets);
    }
    else if (effect->per.kind != MEASURE_NONE)
    {
        char per[96];

        measure_text(&effect->per, per, sizeof(per));
        strncat(what, " per ", sizeof(what) - strlen(what) - 1);
        strncat(what, per, sizeof(what) - strlen(what) - 1);
    }

    if (effect->drain)
        strncat(what, "; you gain the damage dealt as HP", sizeof(what) - strlen(what) - 1);

    if (effect->vs_race != ANY_RACE && effect->id == EFFECT_DAMAGE)
    {
        char extra[64];

        snprintf(extra, sizeof(extra), " (%d to a %s)", effect->vs_amount,
                 race_name(effect->vs_race));
        strncat(what, extra, sizeof(what) - strlen(what) - 1);
    }

    if (effect->id == EFFECT_SUMMON && effect->spawn_status != STATUS_COUNT)
    {
        char extra[96];

        snprintf(extra, sizeof(extra), ", with %s %d", status_name(effect->spawn_status),
                 effect->status_amount);
        strncat(what, extra, sizeof(what) - strlen(what) - 1);
    }

    if (effect->id == EFFECT_SUMMON && effect->spawn_ability[0] != '\0')
    {
        char extra[64];

        snprintf(extra, sizeof(extra), " and %s %d", effect->spawn_ability,
                 effect->spawn_ability_value);
        strncat(what, extra, sizeof(what) - strlen(what) - 1);
    }

    if (effect->condition.kind != MEASURE_NONE)
    {
        char condition[160];
        char full[sizeof(what) + 160];

        condition_text(&effect->condition, condition, sizeof(condition));
        snprintf(full, sizeof(full), "%s%s", condition, what);
        snprintf(what, sizeof(what), "%.*s", (int)sizeof(what) - 1, full);
    }

    if (effect->trigger == TRIGGER_ACTIVATED)
    {
        snprintf(out, size, "Pay %d mana (once per turn): %s", effect->mana, what);
    }
    else if (effect->trigger >= TRIGGER_CREATURE_ENTERS ||
             effect->trigger == TRIGGER_ANY_DEATH)
    {
        char label[128];

        whenever_label(effect, label, sizeof(label));
        snprintf(out, size, "%s: %s", label, what);
    }
    else
    {
        snprintf(out, size, "%s: %s", trigger_label(effect->trigger), what);
    }
}
