#include "rules.h"
#include "turn.h"
#include "status.h"
#include "effects.h"
#include "modifiers.h"
#include "controller.h"

#include <stdlib.h>
#include <string.h>

/*
    A human may pick an illegal response; ask again this
    many times.
*/
#define MAX_RESPONSE_RETRIES 16


/*=========================================================
    Action Results
=========================================================*/

const char *action_result_text(
    ActionResult result)
{
    switch (result)
    {
    case ACTION_OK:               return "OK";
    case ACTION_INVALID:          return "That is not possible";
    case ACTION_NOT_ENOUGH_MANA:  return "Not enough mana";
    case ACTION_NO_CREATURE_SLOT: return "No creature slot available";
    case ACTION_NO_ARTIFACT_SLOT: return "No artifact slot available";
    case ACTION_NO_ATTACKS_LEFT:  return "That creature cannot attack anymore";
    case ACTION_ILLEGAL_TARGET:   return "Illegal target";
    case ACTION_CANNOT_ATTACK:    return "That creature cannot attack right now";
    case ACTION_NO_TARGET:        return "No legal target for that spell";
    case ACTION_NO_ACTIVATION:    return "No artifact ability to activate";
    case ACTION_ALREADY_ACTIVATED:return "The artifact was already used this turn";
    case ACTION_ONLY_SPELLS:      return "Only spells can be cast in response";
    case ACTION_SPELLS_LOCKED:    return "Spells cannot be cast right now";
    case ACTION_STACK_FULL:       return "The stack is full";
    default:                      return "Unknown result";
    }
}


static void emit_failure(
    GameState *game,
    int player,
    ActionResult result)
{
    GameEvent event = make_event(EV_ACTION_FAILED);

    event.player = player;
    event.amount = result;

    emit_event(game, &event);
}


/*=========================================================
    Helpers
=========================================================*/

static int valid_player(
    int player)
{
    return player >= 0 && player < PLAYER_COUNT;
}


static SlotRef slot_ref(
    int side,
    int slot)
{
    SlotRef ref;

    ref.side = side;
    ref.slot = slot;

    return ref;
}


static const CardInstance *instance_at_const(
    const GameState *game,
    SlotRef ref)
{
    if (game == NULL ||
        ref.side < 0 || ref.side >= PLAYER_COUNT ||
        ref.slot < 0 || ref.slot >= BOARD_SLOTS)
    {
        return NULL;
    }

    if (!game->board.cards[ref.side][ref.slot].active)
        return NULL;

    return &game->board.cards[ref.side][ref.slot];
}


CardInstance *instance_at(
    GameState *game,
    SlotRef ref)
{
    return (CardInstance *)instance_at_const(game, ref);
}


static int is_creature(
    const CardInstance *instance)
{
    return instance != NULL &&
           instance->card != NULL &&
           instance->card->card_type == CARD_CREATURE;
}


int find_free_creature_slot(
    const GameState *game,
    int side)
{
    if (game == NULL || !valid_player(side))
        return -1;

    for (int i = FIRST_CREATURE_SLOT; i < BOARD_SLOTS; i++)
    {
        if (!game->board.cards[side][i].active)
            return i;
    }

    return -1;
}


int count_creatures(
    const GameState *game,
    int side)
{
    int count = 0;

    if (game == NULL || !valid_player(side))
        return 0;

    for (int i = FIRST_CREATURE_SLOT; i < BOARD_SLOTS; i++)
    {
        if (is_creature(&game->board.cards[side][i]) &&
            game->board.cards[side][i].active)
        {
            count++;
        }
    }

    return count;
}


static int free_hand_slot(
    const Player *player)
{
    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (player->hand[i] == NULL)
            return i;
    }

    return -1;
}


/*=========================================================
    Targets
=========================================================*/

Target creature_target(
    int side,
    int slot)
{
    Target target;

    target.kind = TARGET_CREATURE;
    target.side = side;
    target.slot = slot;

    return target;
}


Target player_target(
    int player)
{
    Target target;

    target.kind = TARGET_PLAYER;
    target.side = player;
    target.slot = NO_SLOT;

    return target;
}


int target_equals(
    const Target *a,
    const Target *b)
{
    if (a == NULL || b == NULL)
        return 0;

    return a->kind == b->kind &&
           a->side == b->side &&
           a->slot == b->slot;
}


static int side_has_guardian(
    const GameState *game,
    int side)
{
    for (int i = FIRST_CREATURE_SLOT; i < BOARD_SLOTS; i++)
    {
        const CardInstance *instance =
            &game->board.cards[side][i];

        if (instance->active &&
            is_creature(instance) &&
            instance->guardian)
        {
            return 1;
        }
    }

    return 0;
}


static int push_target(
    Target candidate,
    const Target *exclude,
    Target *out,
    int count,
    int max)
{
    if (exclude != NULL && target_equals(&candidate, exclude))
        return count;

    if (count >= max)
        return count;

    out[count] = candidate;

    return count + 1;
}


int find_targets(
    const GameState *game,
    int chooser,
    unsigned filter,
    const Target *exclude,
    Target *out,
    int max)
{
    int count = 0;

    if (game == NULL || out == NULL || !valid_player(chooser))
        return 0;

    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        unsigned relation =
            side == chooser ? TF_ALLY : TF_ENEMY;

        if (!(filter & relation))
            continue;

        /*
            Creatures.
        */
        if (filter & TF_CREATURE)
        {
            int guardians_only =
                (filter & TF_GUARDIAN) &&
                side_has_guardian(game, side);

            for (int slot = FIRST_CREATURE_SLOT;
                 slot < BOARD_SLOTS;
                 slot++)
            {
                const CardInstance *instance =
                    &game->board.cards[side][slot];

                if (!instance->active || !is_creature(instance))
                    continue;

                if (guardians_only && !instance->guardian)
                    continue;

                count = push_target(
                    creature_target(side, slot),
                    exclude, out, count, max);
            }
        }

        /*
            Artifact.
        */
        if ((filter & TF_ARTIFACT) &&
            game->board.cards[side][ARTIFACT_SLOT].active)
        {
            Target target;

            target.kind = TARGET_ARTIFACT;
            target.side = side;
            target.slot = ARTIFACT_SLOT;

            count = push_target(
                target, exclude, out, count, max);
        }

        /*
            Player.
        */
        if (filter & TF_PLAYER)
        {
            count = push_target(
                player_target(side),
                exclude, out, count, max);
        }
    }

    return count;
}


/*=========================================================
    Creature Stats
=========================================================*/

/*
    Would this damage be prevented entirely?
*/
static int damage_prevented(
    const CardInstance *instance,
    const DamageInfo *info)
{
    if (instance->current_status[STATUS_INVINCIBILITY] > 0)
        return 1;

    return info->type > ATTACK_NONE &&
           info->type < ATTACK_TYPE_COUNT &&
           instance->attack_immunity[info->type];
}


DamageInfo make_damage(
    const GameState *game,
    AttackType type,
    DamageCause cause,
    SlotRef source)
{
    DamageInfo info;
    const CardInstance *instance;

    memset(&info, 0, sizeof(DamageInfo));

    info.type = type;
    info.cause = cause;
    info.status = STATUS_COUNT;
    info.source = source;

    instance = instance_at_const(game, source);

    info.source_card =
        instance != NULL ? instance->card : NULL;

    return info;
}


static GameEvent creature_event(
    EventType type,
    const CardInstance *instance,
    SlotRef ref,
    int amount)
{
    GameEvent event = make_event(type);

    event.player = instance->owner;
    event.target = ref;
    event.card = instance->card;
    event.amount = amount;

    return event;
}


int deal_damage(
    GameState *game,
    SlotRef target,
    int amount,
    const DamageInfo *info)
{
    CardInstance *instance = instance_at(game, target);
    GameEvent event;
    int hp_before;
    int dealt;

    if (instance == NULL || info == NULL || amount <= 0)
        return 0;

    /*
        Immunity to the damage type, or Invincibility (no
        damage from anything).
    */
    if (damage_prevented(instance, info))
    {
        event = creature_event(
            EV_DAMAGE_PREVENTED, instance, target, amount);

        event.damage = *info;
        event.source = info->source;
        event.source_card = info->source_card;

        emit_event(game, &event);

        return 0;
    }

    hp_before = instance->hp;

    instance->hp -= amount;
    instance->last_damage = *info;
    instance->has_taken_damage = true;

    dealt = amount < hp_before ? amount : hp_before;

    if (dealt < 0)
        dealt = 0;

    event = creature_event(
        EV_DAMAGED, instance, target, amount);

    event.damage = *info;
    event.source = info->source;
    event.source_card = info->source_card;

    emit_event(game, &event);

    return dealt;
}


int heal_creature(
    GameState *game,
    SlotRef target,
    int amount)
{
    CardInstance *instance = instance_at(game, target);
    GameEvent event;
    int healed;

    if (instance == NULL || amount <= 0)
        return 0;

    healed = instance->max_hp - instance->hp;

    if (healed > amount)
        healed = amount;

    if (healed <= 0)
        return 0;

    instance->hp += healed;

    event = creature_event(
        EV_HEALED, instance, target, healed);

    emit_event(game, &event);

    return healed;
}


int gain_hp(
    GameState *game,
    SlotRef target,
    int amount)
{
    CardInstance *instance = instance_at(game, target);
    GameEvent event;

    if (instance == NULL || amount <= 0)
        return 0;

    instance->hp += amount;
    instance->max_hp += amount;

    event = creature_event(
        EV_HP_GAINED, instance, target, amount);

    emit_event(game, &event);

    return amount;
}


int modify_atk(
    GameState *game,
    SlotRef target,
    int delta)
{
    CardInstance *instance = instance_at(game, target);
    GameEvent event;
    int before;

    if (instance == NULL || delta == 0)
        return 0;

    before = instance->atk;

    instance->atk += delta;

    if (instance->atk < 0)
        instance->atk = 0;

    if (instance->atk == before)
        return 0;

    event = creature_event(
        EV_ATK_CHANGED, instance, target,
        instance->atk - before);

    emit_event(game, &event);

    return instance->atk - before;
}


/*=========================================================
    Players
=========================================================*/

int damage_player(
    GameState *game,
    int player,
    int amount,
    const DamageInfo *info)
{
    GameEvent event;

    if (game == NULL || !valid_player(player) || amount <= 0)
        return 0;

    game->players[player].hp -= amount;

    event = make_event(EV_PLAYER_DAMAGED);
    event.player = player;
    event.amount = amount;

    if (info != NULL)
    {
        event.damage = *info;
        event.source = info->source;
        event.source_card = info->source_card;
    }

    emit_event(game, &event);

    return amount;
}


int heal_player(
    GameState *game,
    int player,
    int amount)
{
    GameEvent event;

    if (game == NULL || !valid_player(player) || amount <= 0)
        return 0;

    game->players[player].hp += amount;

    event = make_event(EV_PLAYER_HEALED);
    event.player = player;
    event.amount = amount;

    emit_event(game, &event);

    return amount;
}


int change_mana(
    GameState *game,
    int player,
    int delta)
{
    Player *p;
    GameEvent event;
    int before;

    if (game == NULL || !valid_player(player) || delta == 0)
        return 0;

    p = &game->players[player];

    before = p->mana;

    p->mana += delta;

    if (p->mana < 0)
        p->mana = 0;

    if (p->mana == before)
        return 0;

    event = make_event(EV_MANA_CHANGED);
    event.player = player;
    event.amount = p->mana - before;

    emit_event(game, &event);

    return p->mana - before;
}


/*=========================================================
    Removal
=========================================================*/

static int remove_from_board(
    GameState *game,
    SlotRef target,
    GraveReason reason)
{
    CardInstance *instance = instance_at(game, target);
    CardInstance snapshot;
    GameEvent event;

    if (instance == NULL)
        return 0;

    snapshot = *instance;

    clear_card_instance(instance);

    /*
        Mana Generation: the stored mana goes to the owner
        when the creature dies (destroyed or annihilated).
    */
    if (snapshot.stored_mana > 0)
        change_mana(game, snapshot.owner, snapshot.stored_mana);

    add_to_graveyard(
        &game->board,
        snapshot.card,
        snapshot.owner,
        reason,
        &snapshot);

    event = creature_event(
        EV_CARD_LEFT_BOARD, &snapshot, target, reason);

    if (snapshot.has_taken_damage)
    {
        event.damage = snapshot.last_damage;
        event.source = snapshot.last_damage.source;
        event.source_card = snapshot.last_damage.source_card;
    }

    emit_event(game, &event);

    /*
        Dying (not annihilation) triggers on_death.
    */
    if (reason == GRAVE_DESTROYED)
    {
        queue_card_effects(
            game, snapshot.card, TRIGGER_ON_DEATH,
            snapshot.owner, target, &snapshot);

        if (snapshot.card->card_type == CARD_CREATURE)
            queue_death_watchers(game, target, &snapshot);
    }

    return 1;
}


int destroy_card(
    GameState *game,
    SlotRef target)
{
    CardInstance *instance = instance_at(game, target);

    /*
        Invincible creatures cannot be destroyed (only
        annihilated).
    */
    if (instance != NULL &&
        instance->current_status[STATUS_INVINCIBILITY] > 0)
    {
        return 0;
    }

    return remove_from_board(game, target, GRAVE_DESTROYED);
}


int annihilate_card(
    GameState *game,
    SlotRef target)
{
    return remove_from_board(game, target, GRAVE_ANNIHILATED);
}


/*
    The creature that killed `victim` (its last damage
    source), if that creature is still on the board and
    alive, and is an enemy of the victim. Otherwise NULL.
*/
static CardInstance *surviving_killer(
    GameState *game,
    const CardInstance *victim)
{
    CardInstance *killer;

    if (!victim->has_taken_damage ||
        victim->last_damage.source.slot == NO_SLOT)
    {
        return NULL;
    }

    killer = instance_at(game, victim->last_damage.source);

    if (killer == NULL ||
        killer->card != victim->last_damage.source_card ||
        killer->owner == victim->owner ||
        killer->hp <= 0)
    {
        return NULL;
    }

    return killer;
}


/*
    Kill rewards: Berserk (+X ATK) and Mana Harvest (+1
    mana to the killer's owner).

    A killer that is dying in the same exchange gets
    nothing (its HP is already <= 0).
*/
static void award_kill(
    GameState *game,
    const CardInstance *victim)
{
    CardInstance *killer = surviving_killer(game, victim);
    SlotRef killer_ref;

    if (killer == NULL)
        return;

    killer_ref = victim->last_damage.source;

    if (effective_berserk(game, killer) > 0)
        modify_atk(game, killer_ref, effective_berserk(game, killer));

    if (effective_mana_harvest(game, killer))
        change_mana(game, killer->owner, 1);
}


/*
    Swamp: 5+ Poison counters destroy a creature.
*/
static bool dies_to_status(
    const GameState *game,
    const CardInstance *instance)
{
    for (int s = 0; s < STATUS_COUNT; s++)
    {
        int threshold = status_death_threshold(game, s);

        if (threshold > 0 && instance->current_status[s] >= threshold)
            return true;
    }

    return false;
}


int check_deaths(
    GameState *game)
{
    int total = 0;
    int removed;

    if (game == NULL)
        return 0;

    /*
        Repeat until stable: removing a creature may (later,
        through triggers) cause further deaths.
    */
    do
    {
        removed = 0;

        for (int side = 0; side < PLAYER_COUNT; side++)
        {
            for (int slot = FIRST_CREATURE_SLOT;
                 slot < BOARD_SLOTS;
                 slot++)
            {
                CardInstance *instance =
                    &game->board.cards[side][slot];

                if (!instance->active || !is_creature(instance))
                    continue;

                /*
                    Dead: no HP left, 3+ Blight counters, or a
                    status death threshold (Swamp: 5+ Poison).
                */
                if (instance->hp > 0 &&
                    instance->current_status[STATUS_BLIGHT] < 3 &&
                    !dies_to_status(game, instance))
                {
                    continue;
                }

                /*
                    Invincible: survives until it wears off.
                */
                if (instance->current_status[STATUS_INVINCIBILITY] > 0)
                    continue;

                if (instance->hp <= 0)
                    award_kill(game, instance);

                removed += destroy_card(
                    game, slot_ref(side, slot));
            }
        }

        total += removed;
    }
    while (removed > 0);

    return total;
}


/*=========================================================
    Zones
=========================================================*/

int draw_cards(
    GameState *game,
    int player,
    int amount)
{
    int drawn = 0;

    if (game == NULL || !valid_player(player))
        return 0;

    for (int i = 0; i < amount; i++)
    {
        Player *p = &game->players[player];
        GameEvent event;

        int hand_index = draw_card_to_hand(p);

        if (hand_index < 0)
            break;

        event = make_event(EV_CARD_DRAWN);
        event.player = player;
        event.hand_index = hand_index;
        event.card = p->hand[hand_index];

        emit_event(game, &event);

        drawn++;
    }

    return drawn;
}


int discard_card(
    GameState *game,
    int player,
    int hand_index)
{
    Player *p;
    Card *card;
    GameEvent event;

    if (game == NULL || !valid_player(player) ||
        hand_index < 0 || hand_index >= MAX_HAND_SIZE)
    {
        return 0;
    }

    p = &game->players[player];
    card = p->hand[hand_index];

    if (card == NULL)
        return 0;

    p->hand[hand_index] = NULL;

    add_to_graveyard(
        &game->board, card, player, GRAVE_DISCARDED, NULL);

    event = make_event(EV_CARD_DISCARDED);
    event.player = player;
    event.hand_index = hand_index;
    event.card = card;

    emit_event(game, &event);

    return 1;
}


int add_card_to_hand(
    GameState *game,
    int player,
    Card *card)
{
    Player *p;
    GameEvent event;
    int hand_index;

    if (game == NULL || !valid_player(player) || card == NULL)
        return -1;

    p = &game->players[player];

    hand_index = free_hand_slot(p);

    /*
        Full hand: the card is annihilated.
    */
    if (hand_index < 0)
    {
        add_to_graveyard(
            &game->board, card, player, GRAVE_ANNIHILATED, NULL);

        event = make_event(EV_CARD_LOST);
        event.player = player;
        event.card = card;

        emit_event(game, &event);

        return -1;
    }

    p->hand[hand_index] = card;

    event = make_event(EV_CARD_ADDED_TO_HAND);
    event.player = player;
    event.hand_index = hand_index;
    event.card = card;

    emit_event(game, &event);

    return hand_index;
}


int return_to_hand(
    GameState *game,
    SlotRef target)
{
    CardInstance *instance = instance_at(game, target);
    GameEvent event;
    Card *card;
    int owner;

    if (instance == NULL)
        return -1;

    card = instance->card;
    owner = instance->owner;

    event = creature_event(
        EV_RETURNED_TO_HAND, instance, target, 0);

    clear_card_instance(instance);

    emit_event(game, &event);

    return add_card_to_hand(game, owner, card);
}


int mulligan(
    GameState *game,
    int player)
{
    Player *p;
    GameEvent event;

    if (game == NULL || !valid_player(player))
        return 0;

    p = &game->players[player];

    /*
        The hand goes back on top of the undrawn cards (the
        cards came from there), then everything is shuffled.
    */
    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (p->hand[i] == NULL || p->deck_position <= 0)
            continue;

        p->deck_position--;
        p->deck.cards[p->deck_position] = p->hand[i];
        p->hand[i] = NULL;
    }

    game->mulligans_taken[player]++;

    event = make_event(EV_MULLIGAN);
    event.player = player;
    event.amount = game->mulligans_taken[player];

    emit_event(game, &event);

    shuffle_remaining_deck(game, player);

    return draw_cards(game, player, OPENING_HAND_SIZE);
}


bool put_on_bottom(
    GameState *game,
    int player,
    int hand_index)
{
    Player *p;
    Card *card;
    GameEvent event;
    int end;

    if (game == NULL || !valid_player(player) ||
        hand_index < 0 || hand_index >= MAX_HAND_SIZE)
    {
        return false;
    }

    p = &game->players[player];
    card = p->hand[hand_index];

    if (card == NULL || p->deck_position <= 0)
        return false;

    /*
        The undrawn cards move up one place and the card
        goes after the last of them.
    */
    end = p->deck_position;

    while (end < DECK_SIZE && p->deck.cards[end] != NULL)
        end++;

    p->deck_position--;

    for (int i = p->deck_position; i < end - 1; i++)
        p->deck.cards[i] = p->deck.cards[i + 1];

    p->deck.cards[end - 1] = card;
    p->hand[hand_index] = NULL;

    event = make_event(EV_CARD_TO_BOTTOM);
    event.player = player;
    event.hand_index = hand_index;
    event.card = card;

    emit_event(game, &event);

    return true;
}


void shuffle_remaining_deck(
    GameState *game,
    int player)
{
    Player *p;
    GameEvent event;

    if (game == NULL || !valid_player(player))
        return;

    p = &game->players[player];

    /*
        Fisher-Yates over the undrawn part of the deck
        (before the first draw: the whole deck), with the
        game's own random numbers.
    */
    for (int i = DECK_SIZE - 1; i > p->deck_position; i--)
    {
        int j = p->deck_position +
                game_random(game, i - p->deck_position + 1);

        Card *tmp = p->deck.cards[i];
        p->deck.cards[i] = p->deck.cards[j];
        p->deck.cards[j] = tmp;
    }

    event = make_event(EV_DECK_SHUFFLED);
    event.player = player;

    emit_event(game, &event);
}


int search_deck(
    GameState *game,
    int player,
    bool (*match)(const Card *card, void *context),
    void *context)
{
    Player *p;
    Card *found;
    GameEvent event;
    int hand_index;

    if (game == NULL || !valid_player(player) || match == NULL)
        return -1;

    p = &game->players[player];

    hand_index = free_hand_slot(p);

    if (hand_index < 0)
        return -1;

    for (int i = p->deck_position; i < DECK_SIZE; i++)
    {
        if (p->deck.cards[i] == NULL ||
            !match(p->deck.cards[i], context))
        {
            continue;
        }

        /*
            Move the found card to the draw position, then
            take it.
        */
        found = p->deck.cards[i];
        p->deck.cards[i] = p->deck.cards[p->deck_position];
        p->deck.cards[p->deck_position] = found;
        p->deck_position++;

        p->hand[hand_index] = found;

        event = make_event(EV_CARD_ADDED_TO_HAND);
        event.player = player;
        event.hand_index = hand_index;
        event.card = found;

        emit_event(game, &event);

        shuffle_remaining_deck(game, player);

        return hand_index;
    }

    return -1;
}


static void enter_board(
    GameState *game,
    int side,
    int slot,
    Card *card,
    EnterReason reason)
{
    GameEvent event;
    CardInstance *instance =
        &game->board.cards[side][slot];

    init_card_instance(instance, card, side);

    instance->uid = ++game->board.last_uid;

    event = creature_event(
        EV_CARD_ENTERED, instance, slot_ref(side, slot), reason);

    emit_event(game, &event);

    queue_card_effects(
        game, card, TRIGGER_ON_ENTER, side,
        slot_ref(side, slot), NULL);
}


int spawn_creature_at(
    GameState *game,
    SlotRef where,
    Card *card)
{
    if (game == NULL || card == NULL || !valid_player(where.side) ||
        where.slot < FIRST_CREATURE_SLOT || where.slot >= BOARD_SLOTS ||
        game->board.cards[where.side][where.slot].active)
    {
        return -1;
    }

    enter_board(game, where.side, where.slot, card, ENTER_SPAWNED);

    return where.slot;
}


int spawn_creature(
    GameState *game,
    int side,
    Card *card)
{
    int slot;

    if (game == NULL || card == NULL || !valid_player(side))
        return -1;

    slot = find_free_creature_slot(game, side);

    if (slot < 0)
        return -1;

    enter_board(game, side, slot, card, ENTER_SPAWNED);

    return slot;
}


/*=========================================================
    Casting
=========================================================*/

/*
    Put a card from the stack into play.
*/
static void resolve_card(
    GameState *game,
    const StackEntry *entry)
{
    GameEvent event;
    Card *card = entry->card;
    int player = entry->caster;

    switch (card->card_type)
    {
    case CARD_CREATURE:
    {
        int slot = find_free_creature_slot(game, player);

        /*
            The slot may have been filled while the card
            was waiting to resolve.
        */
        if (slot < 0)
        {
            add_to_graveyard(
                &game->board, card, player, GRAVE_ANNIHILATED, NULL);
            break;
        }

        enter_board(game, player, slot, card, ENTER_CAST);
        break;
    }

    case CARD_ARTIFACT:
        if (game->board.cards[player][ARTIFACT_SLOT].active)
        {
            add_to_graveyard(
                &game->board, card, player, GRAVE_ANNIHILATED, NULL);
            break;
        }

        enter_board(game, player, ARTIFACT_SLOT, card, ENTER_CAST);
        break;

    case CARD_ENVIRONMENT:
    {
        CardInstance *old = get_environment(&game->board);
        const Card *old_card = NULL;

        /*
            A new environment always replaces the old one.
        */
        if (old != NULL)
        {
            old_card = old->card;

            add_to_graveyard(
                &game->board, old->card, old->owner,
                GRAVE_REPLACED, old);
        }

        init_card_instance(
            &game->board.environment, card, player);

        game->board.environment.uid = ++game->board.last_uid;

        event = make_event(EV_ENVIRONMENT_CHANGED);
        event.player = player;
        event.card = card;
        event.source_card = old_card;

        emit_event(game, &event);

        /*
            Attack limits (Snowstorm) apply right away.
        */
        for (int side = 0; side < PLAYER_COUNT; side++)
        {
            for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
            {
                CardInstance *instance = &game->board.cards[side][slot];
                int limit = effective_attacks(game, instance);

                if (instance->active && instance->attacks_remaining > limit)
                    instance->attacks_remaining = limit;
            }
        }

        queue_card_effects(
            game, card, TRIGGER_ON_ENTER, player,
            slot_ref(-1, NO_SLOT), &game->board.environment);
        break;
    }

    case CARD_SPELL:
    default:
    {
        int first = game->pending_count;

        /*
            Nothing destroyed yet by this spell (Soul Burst).
        */
        game->last_destroyed_hp = 0;
        game->last_destroyed_atk = 0;
        game->last_destroyed_type = ATTACK_NONE;

        queue_card_effects(
            game, card, TRIGGER_ON_CAST, player,
            slot_ref(-1, NO_SLOT), NULL);

        /*
            The targets picked when it was cast.
        */
        for (int i = first; i < game->pending_count; i++)
        {
            PendingEffect *pending = &game->pending[i];
            int e = pending->effect_index;

            if (e >= 0 && e < MAX_CARD_EFFECTS && entry->has_target[e])
            {
                pending->preset = entry->targets[e];
                pending->preset_uid = entry->target_uids[e];
                pending->has_preset = true;
            }
        }

        add_to_graveyard(
            &game->board, card, player, GRAVE_CAST, NULL);
        break;
    }
    }
}


/*
    Pay for a card, take it out of the hand and put it on
    top of the stack. Its spell targets are picked now.
    The card must have passed can_cast().
*/
static void push_cast(
    GameState *game,
    int player,
    int hand_index)
{
    GameEvent event;
    StackEntry *entry;
    Card *card = game->players[player].hand[hand_index];
    int index = game->stack_count;

    change_mana(game, player, -effective_cost(game, player, card));

    game->players[player].hand[hand_index] = NULL;

    entry = &game->stack[index];
    memset(entry, 0, sizeof(StackEntry));

    entry->card = card;
    entry->caster = player;
    entry->uid = ++game->board.last_uid;

    game->stack_count++;

    event = make_event(EV_CARD_CAST);
    event.player = player;
    event.hand_index = hand_index;
    event.card = card;
    event.amount = index;

    emit_event(game, &event);

    choose_cast_targets(game, index);
}


ActionResult can_cast(
    const GameState *game,
    int player,
    int hand_index)
{
    const Player *p;
    const Card *card;

    if (game == NULL || !valid_player(player) ||
        hand_index < 0 || hand_index >= MAX_HAND_SIZE)
    {
        return ACTION_INVALID;
    }

    p = &game->players[player];
    card = p->hand[hand_index];

    if (card == NULL)
        return ACTION_INVALID;

    if (game->stack_count >= MAX_STACK_DEPTH)
        return ACTION_STACK_FULL;

    /*
        Responding: spells only.
    */
    if (game->stack_count > 0 && card->card_type != CARD_SPELL)
        return ACTION_ONLY_SPELLS;

    if (card->card_type == CARD_SPELL && spells_locked(game, player))
        return ACTION_SPELLS_LOCKED;

    if (p->mana < effective_cost(game, player, card))
        return ACTION_NOT_ENOUGH_MANA;

    if (card->card_type == CARD_CREATURE &&
        find_free_creature_slot(game, player) < 0)
    {
        return ACTION_NO_CREATURE_SLOT;
    }

    if (card->card_type == CARD_ARTIFACT &&
        game->board.cards[player][ARTIFACT_SLOT].active)
    {
        return ACTION_NO_ARTIFACT_SLOT;
    }

    if (!spell_has_targets(game, player, card))
        return ACTION_NO_TARGET;

    return ACTION_OK;
}


bool has_response(
    const GameState *game,
    int player)
{
    if (game == NULL || !valid_player(player) || game->stack_count == 0)
        return false;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (can_cast(game, player, i) == ACTION_OK)
            return true;
    }

    return false;
}


ActionResult cast_response(
    GameState *game,
    int player,
    int hand_index)
{
    ActionResult result;

    if (game == NULL || game->stack_count == 0)
        return ACTION_INVALID;

    result = can_cast(game, player, hand_index);

    if (result != ACTION_OK)
    {
        emit_failure(game, player, result);
        return result;
    }

    push_cast(game, player, hand_index);

    return ACTION_OK;
}


/*
    Response window: the player who didn't cast the top
    card may respond, then the other, until someone passes
    or the stack is full.
*/
static void run_responses(
    GameState *game)
{
    while (game->stack_count > 0 && game->stack_count < MAX_STACK_DEPTH)
    {
        int responder = 1 - game->stack[game->stack_count - 1].caster;
        Controller *controller = game->controllers[responder];
        bool responded = false;

        if (controller == NULL || controller->choose_response == NULL ||
            !has_response(game, responder))
        {
            return;
        }

        for (int attempt = 0; attempt < MAX_RESPONSE_RETRIES; attempt++)
        {
            int choice = controller->choose_response(controller, game, responder);

            if (choice == CHOICE_CONCEDE)
            {
                concede_game(game, responder);
                return;
            }

            if (choice < 0)
                break;

            if (cast_response(game, responder, choice) == ACTION_OK)
            {
                responded = true;
                break;
            }

            if (!controller->interactive)
                break;
        }

        if (!responded)
            return;
    }
}


static void resolve_attack(
    GameState *game,
    const StackEntry *entry);


const CardInstance *stack_attacker(
    const GameState *game,
    int index)
{
    const StackEntry *entry;
    const CardInstance *live;

    if (game == NULL || index < 0 || index >= game->stack_count ||
        !game->stack[index].is_attack)
    {
        return NULL;
    }

    entry = &game->stack[index];
    live = instance_at_const(game, entry->attacker);

    if (live != NULL && live->active && live->uid == entry->attacker_snapshot.uid)
        return live;

    return &entry->attacker_snapshot;
}


void resolve_stack(
    GameState *game)
{
    if (game == NULL)
        return;

    /*
        A game ended outside the rules (a concession in a
        response window, a disconnect): nothing resolves.
    */
    if (game->game_over && game->end_cause != GAME_END_RULES &&
        game->end_cause != GAME_END_GODHOOD)
    {
        game->stack_count = 0;
        return;
    }

    while (game->stack_count > 0)
    {
        GameEvent event;
        int index = --game->stack_count;
        StackEntry entry = game->stack[index];

        if (entry.is_attack)
        {
            resolve_attack(game, &entry);

            event = make_event(EV_ATTACK_RESOLVED);
            event.player = entry.attack_target.kind == TARGET_PLAYER
                         ? entry.attack_target.side : entry.caster;
            event.source = entry.attacker;
            event.source_card = entry.card;
            event.target = slot_ref(entry.attack_target.side, entry.attack_target.slot);
            event.card = entry.attack_target.kind == TARGET_PLAYER ? NULL : entry.card;
            event.amount = index;

            emit_event(game, &event);

            check_deaths(game);
            resolve_pending_effects(game);
            continue;
        }

        if (entry.countered)
        {
            add_to_graveyard(
                &game->board, entry.card, entry.caster,
                GRAVE_COUNTERED, NULL);
        }
        else
        {
            resolve_card(game, &entry);
        }

        event = make_event(EV_CARD_RESOLVED);
        event.player = entry.caster;
        event.card = entry.card;
        event.amount = index;

        emit_event(game, &event);

        check_deaths(game);
        resolve_pending_effects(game);
    }
}


ActionResult cast_card(
    GameState *game,
    int player,
    int hand_index)
{
    ActionResult result;

    if (game != NULL && game->stack_count > 0)
        return cast_response(game, player, hand_index);

    result = can_cast(game, player, hand_index);

    if (result != ACTION_OK)
    {
        emit_failure(game, player, result);
        return result;
    }

    push_cast(game, player, hand_index);
    run_responses(game);
    resolve_stack(game);

    return ACTION_OK;
}


/*=========================================================
    Artifacts
=========================================================*/

const Effect *activated_effect(
    const Card *card)
{
    if (card == NULL)
        return NULL;

    for (int i = 0; i < card->effect_count; i++)
    {
        if (card->effects[i].trigger == TRIGGER_ACTIVATED)
            return &card->effects[i];
    }

    return NULL;
}


ActionResult can_activate(
    const GameState *game,
    int player)
{
    const CardInstance *artifact;
    const Effect *effect;

    if (game == NULL || !valid_player(player))
        return ACTION_INVALID;

    artifact = &game->board.cards[player][ARTIFACT_SLOT];

    if (!artifact->active ||
        (effect = activated_effect(artifact->card)) == NULL)
    {
        return ACTION_NO_ACTIVATION;
    }

    if (artifact->activated_this_turn)
        return ACTION_ALREADY_ACTIVATED;

    if (game->players[player].mana < effect->mana)
        return ACTION_NOT_ENOUGH_MANA;

    /*
        Targeted abilities need a target (or_player always
        has one).
    */
    if (effect_needs_choice(effect) && !effect->or_player)
    {
        PendingEffect pending;
        Target targets[1];

        memset(&pending, 0, sizeof(PendingEffect));
        pending.card = artifact->card;
        pending.effect_index = (int)(effect - artifact->card->effects);
        pending.controller = player;
        pending.source = slot_ref(player, ARTIFACT_SLOT);
        pending.source_uid = artifact->uid;

        if (find_effect_targets(game, &pending, targets, 1) == 0)
            return ACTION_NO_TARGET;
    }

    return ACTION_OK;
}


void use_artifact(
    GameState *game,
    int player,
    int amount)
{
    CardInstance *artifact;
    GameEvent event;

    if (game == NULL || !valid_player(player))
        return;

    artifact = &game->board.cards[player][ARTIFACT_SLOT];

    if (!artifact->active || artifact->card->usage <= 0 || amount <= 0)
        return;

    artifact->usage -= amount;

    if (artifact->usage < 0)
        artifact->usage = 0;

    event = creature_event(
        EV_USAGE_CHANGED, artifact,
        slot_ref(player, ARTIFACT_SLOT), artifact->usage);

    emit_event(game, &event);

    if (artifact->usage == 0)
        remove_from_board(game, slot_ref(player, ARTIFACT_SLOT), GRAVE_DESTROYED);
}


ActionResult activate_artifact(
    GameState *game,
    int player)
{
    ActionResult result = can_activate(game, player);
    CardInstance *artifact;
    const Effect *effect;
    GameEvent event;

    if (result != ACTION_OK)
    {
        emit_failure(game, player, result);
        return result;
    }

    artifact = &game->board.cards[player][ARTIFACT_SLOT];
    effect = activated_effect(artifact->card);

    change_mana(game, player, -effect->mana);
    artifact->activated_this_turn = true;

    event = creature_event(
        EV_ARTIFACT_ACTIVATED, artifact,
        slot_ref(player, ARTIFACT_SLOT), effect->mana);

    emit_event(game, &event);

    queue_card_effects(
        game, artifact->card, TRIGGER_ACTIVATED, player,
        slot_ref(player, ARTIFACT_SLOT), NULL);

    resolve_pending_effects(game);

    if (artifact->active && artifact->card->usage_per_activation)
        use_artifact(game, player, 1);

    check_deaths(game);
    resolve_pending_effects(game);

    return ACTION_OK;
}


/*=========================================================
    Combat
=========================================================*/

ActionResult can_attack(
    const GameState *game,
    SlotRef attacker)
{
    const CardInstance *instance =
        instance_at_const(game, attacker);

    if (instance == NULL || !is_creature(instance) ||
        attacker.slot < FIRST_CREATURE_SLOT)
    {
        return ACTION_INVALID;
    }

    if (status_active(game, instance, STATUS_FREEZE) ||
        status_active(game, instance, STATUS_FLINCH))
    {
        return ACTION_CANNOT_ATTACK;
    }

    if (instance->attacks_remaining <= 0)
        return ACTION_NO_ATTACKS_LEFT;

    return ACTION_OK;
}


int find_attack_targets(
    const GameState *game,
    SlotRef attacker,
    Target *out,
    int max)
{
    const CardInstance *instance;
    unsigned filter;

    if (can_attack(game, attacker) != ACTION_OK)
        return 0;

    instance = instance_at_const(game, attacker);

    /*
        Healers "attack" their own side: any ally creature
        (itself included) or their own player.
    */
    if (instance->healer)
    {
        filter = TF_ALLY | TF_CREATURE | TF_PLAYER;
    }
    else
    {
        filter = TF_ENEMY | TF_CREATURE | TF_GUARDIAN;

        /*
            The opponent can only be attacked directly when
            they control no creatures.
        */
        if (count_creatures(game, 1 - attacker.side) == 0)
            filter |= TF_PLAYER;
    }

    return find_targets(
        game,
        attacker.side,
        filter,
        NULL,
        out,
        max);
}


static int is_legal_attack_target(
    const GameState *game,
    SlotRef attacker,
    const Target *target)
{
    Target targets[MAX_TARGETS];

    int count = find_attack_targets(
        game, attacker, targets, MAX_TARGETS);

    for (int i = 0; i < count; i++)
    {
        if (target_equals(&targets[i], target))
            return 1;
    }

    return 0;
}


/*
    One creature hitting another in combat.

    - Parry: the target takes nothing, and the damage is
      dealt back to the hitter (as DAMAGE_REFLECTED, which
      cannot be parried again).
    - Otherwise the damage is dealt normally; if the hit
      landed (not prevented by immunity / invincibility),
      the hitter's on-hit statuses are inflicted.

    Returns the damage dealt (for Vampirism).
*/
static int combat_hit(
    GameState *game,
    SlotRef from,
    SlotRef to,
    int amount,
    const DamageInfo *info)
{
    CardInstance *target = instance_at(game, to);
    int dealt;

    if (target == NULL)
        return 0;

    if (target->current_status[STATUS_PARRY] > 0)
    {
        GameEvent event = creature_event(
            EV_PARRIED, target, to, amount);

        event.source = from;
        event.source_card = info->source_card;

        emit_event(game, &event);

        if (amount > 0)
        {
            DamageInfo reflected = make_damage(
                game, info->type, DAMAGE_REFLECTED, to);

            deal_damage(game, from, amount, &reflected);
        }

        return 0;
    }

    if (damage_prevented(target, info))
    {
        deal_damage(game, to, amount, info);  /* emits the "prevented" event */
        return 0;
    }

    dealt = deal_damage(game, to, amount, info);

    inflict_on_hit(game, from, to);

    return dealt;
}


/*
    The exchange itself, once the attack resolves (it has
    been re-checked).
*/
static void resolve_combat(
    GameState *game,
    SlotRef attacker_ref,
    Target target)
{
    CardInstance *attacker;
    CardInstance *defender;
    SlotRef defender_ref;

    DamageInfo attacker_hit;
    DamageInfo defender_hit;

    int attacker_atk;
    int defender_atk;
    int attacker_dealt = 0;
    int defender_dealt = 0;

    int attacker_strikes_first;
    int defender_strikes_first;
    int defender_counters;

    attacker = instance_at(game, attacker_ref);

    /*
        Attacks on players: Healers heal their own player,
        others damage the enemy player. No counter-attack.
    */
    if (target.kind == TARGET_PLAYER)
    {
        if (attacker->healer)
        {
            heal_player(game, target.side, attacker->atk);
        }
        else
        {
            attacker_hit = make_damage(
                game, attacker->atk_type, DAMAGE_COMBAT, attacker_ref);

            damage_player(
                game, target.side, attacker->atk, &attacker_hit);
        }

        attacker->attacks_remaining--;

        check_deaths(game);
        resolve_pending_effects(game);

        return;
    }

    defender_ref = slot_ref(target.side, target.slot);
    defender = instance_at(game, defender_ref);

    /*
        Healers heal an ally creature by their ATK (capped
        at max HP). No counter-attack.
    */
    if (attacker->healer)
    {
        heal_creature(game, defender_ref, attacker->atk);

        /*
            Healers that inflict (e.g. Regeneration) do it
            on the creature they heal.
        */
        inflict_on_hit(game, attacker_ref, defender_ref);

        attacker->attacks_remaining--;

        check_deaths(game);
        resolve_pending_effects(game);

        return;
    }

    /*
        Both hits use the ATK values from before the
        exchange.
    */
    attacker_atk = attacker->atk;
    defender_atk = defender->atk;

    attacker_hit = make_damage(
        game, attacker->atk_type, DAMAGE_COMBAT, attacker_ref);

    defender_hit = make_damage(
        game, defender->atk_type, DAMAGE_COUNTER, defender_ref);

    /*
        A frozen defender cannot counter-attack.
    */
    defender_counters =
        !status_active(game, defender, STATUS_FREEZE);

    attacker_strikes_first =
        attacker->first_strike && !defender->first_strike;

    defender_strikes_first =
        defender_counters &&
        defender->first_strike && !attacker->first_strike;

    if (attacker_strikes_first)
    {
        attacker_dealt = combat_hit(
            game, attacker_ref, defender_ref, attacker_atk, &attacker_hit);

        if (defender_counters && defender->hp > 0)
        {
            defender_dealt = combat_hit(
                game, defender_ref, attacker_ref, defender_atk, &defender_hit);
        }
    }
    else if (defender_strikes_first)
    {
        defender_dealt = combat_hit(
            game, defender_ref, attacker_ref, defender_atk, &defender_hit);

        if (attacker->hp > 0)
        {
            attacker_dealt = combat_hit(
                game, attacker_ref, defender_ref, attacker_atk, &attacker_hit);
        }
    }
    else
    {
        attacker_dealt = combat_hit(
            game, attacker_ref, defender_ref, attacker_atk, &attacker_hit);

        if (defender_counters)
        {
            defender_dealt = combat_hit(
                game, defender_ref, attacker_ref, defender_atk, &defender_hit);
        }
    }

    attacker->attacks_remaining--;

    /*
        Vampirism: only creatures that survived the exchange
        gain the damage they dealt.
    */
    if (attacker->vampirism && attacker->hp > 0)
        gain_hp(game, attacker_ref, attacker_dealt);

    if (defender->vampirism && defender->hp > 0)
        gain_hp(game, defender_ref, defender_dealt);

    check_deaths(game);
    resolve_pending_effects(game);

    return;
}


/*
    Declaring an attack puts it on the stack: the defender,
    then the attacker, may respond with spells; then the
    stack resolves, the attack last (resolve_attack).
*/
static void push_attack(
    GameState *game,
    SlotRef attacker_ref,
    Target target)
{
    CardInstance *attacker = instance_at(game, attacker_ref);
    int index = game->stack_count;
    StackEntry *entry = &game->stack[index];
    GameEvent event;

    memset(entry, 0, sizeof(StackEntry));

    entry->card = attacker->card;
    entry->caster = attacker_ref.side;
    entry->uid = ++game->board.last_uid;
    entry->is_attack = true;
    entry->attacker = attacker_ref;
    entry->attacker_snapshot = *attacker;
    entry->attack_target = target;
    entry->attack_target_uid = -1;

    game->stack_count++;

    if (target.kind == TARGET_PLAYER)
    {
        event = make_event(EV_ATTACK_DECLARED);
        event.player = target.side;
    }
    else
    {
        SlotRef defender_ref = slot_ref(target.side, target.slot);
        CardInstance *defender = instance_at(game, defender_ref);

        entry->attack_target_uid = defender->uid;
        event = creature_event(EV_ATTACK_DECLARED, defender, defender_ref, 0);
    }

    event.source = attacker_ref;
    event.source_card = attacker->card;
    event.amount = index;

    emit_event(game, &event);
}


/*
    An attack leaving the stack: it happens only if the
    attacker is still there and able to attack (not frozen
    or flinched by a response) and its target is still there
    and legal. A stopped attack still uses up the attack.
*/
static void resolve_attack(
    GameState *game,
    const StackEntry *entry)
{
    CardInstance *attacker = instance_at(game, entry->attacker);
    bool same_attacker = attacker != NULL && attacker->active &&
                         attacker->uid == entry->attacker_snapshot.uid;
    bool legal = same_attacker &&
                 can_attack(game, entry->attacker) == ACTION_OK &&
                 is_legal_attack_target(game, entry->attacker, &entry->attack_target);

    if (legal && entry->attack_target.kind == TARGET_CREATURE)
    {
        CardInstance *defender = instance_at(
            game, slot_ref(entry->attack_target.side, entry->attack_target.slot));

        legal = defender != NULL && defender->active &&
                defender->uid == entry->attack_target_uid;
    }

    if (!legal)
    {
        GameEvent event = make_event(EV_ATTACK_FIZZLED);

        if (same_attacker && attacker->attacks_remaining > 0)
            attacker->attacks_remaining--;

        event.player = entry->caster;
        event.source = entry->attacker;
        event.source_card = entry->card;

        emit_event(game, &event);
        return;
    }

    resolve_combat(game, entry->attacker, entry->attack_target);
}


ActionResult attack(
    GameState *game,
    SlotRef attacker_ref,
    Target target)
{
    ActionResult result = can_attack(game, attacker_ref);

    if (result == ACTION_OK &&
        !is_legal_attack_target(game, attacker_ref, &target))
    {
        result = ACTION_ILLEGAL_TARGET;
    }

    if (result == ACTION_OK && game->stack_count >= MAX_STACK_DEPTH)
        result = ACTION_STACK_FULL;

    if (result != ACTION_OK)
    {
        if (game != NULL)
            emit_failure(game, attacker_ref.side, result);

        return result;
    }

    push_attack(game, attacker_ref, target);
    run_responses(game);
    resolve_stack(game);

    return ACTION_OK;
}
