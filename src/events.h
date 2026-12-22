#ifndef EVENTS_H
#define EVENTS_H

#include "board_state.h"

/*=========================================================
    Game Events
=========================================================*/

/*
    Every change the rules make to the game state is
    announced as a GameEvent. Rule code never draws or
    prints: listeners do.

    Current listeners:
        - renderer.c (draws the board, writes the event log)
        - game_stats.c (numbers for the end screen)
    Planned:
        - trigger dispatcher (Phase 5): "whenever X happens"
          effects listen for the events they care about.

    Events are emitted *after* the change has been applied,
    so a listener sees the new state.
*/

#define MAX_EVENT_LISTENERS 8

typedef enum
{
    /*---- Hand / deck ----*/
    EV_CARD_DRAWN = 0,      // player, hand_index, card
    EV_CARD_DISCARDED,      // player, hand_index, card
    EV_CARD_ADDED_TO_HAND,  // player, hand_index, card (generated, searched, returned)
    EV_CARD_LOST,           // player, card: would go to a full hand -> annihilated
    EV_DECK_SHUFFLED,       // player
    EV_MULLIGAN,            // player, amount = mulligans taken so far (the hand went back into the deck)
    EV_CARD_TO_BOTTOM,      // player, hand_index, card: put on the bottom of the deck (after a mulligan)

    /*---- Casting ----*/
    EV_CARD_CAST,           // player, hand_index, card, amount = stack index (0 = cast, 1+ = response)
    EV_CARD_RESOLVED,       // player, card, amount = stack index (finished resolving, or countered)
    EV_CARD_COUNTERED,      // player = its caster, card, amount = stack index, source_card = the Counter
    EV_SPELL_REFLECTED,     // player = the spell's caster (who takes the damage), card = the spell, source_card = the reflecting card, amount = damage (0: nullified)
    EV_ACTION_FAILED,       // player, amount = ActionResult

    /*---- Board ----*/
    EV_CARD_ENTERED,        // target, card, amount = EnterReason
    EV_ENVIRONMENT_CHANGED, // player, card (new), source_card (old, may be NULL)
    EV_CARD_LEFT_BOARD,     // target, card, amount = GraveReason (died / destroyed / annihilated)
    EV_RETURNED_TO_HAND,    // target, card (left the board towards its owner's hand)

    /*---- Combat ----*/
    EV_ATTACK_DECLARED,     // source = attacker, target = defender (card NULL: player = the attacked player), amount = stack index (the attack is on the stack)
    EV_ATTACK_FIZZLED,      // source = attacker, source_card: the attack was stopped (attacker or target gone, frozen...)
    EV_ATTACK_RESOLVED,     // source = attacker, target / card / player as declared, amount = stack index (it left the stack)

    /*---- Creature stats ----*/
    EV_DAMAGED,             // target, amount, damage
    EV_DAMAGE_PREVENTED,    // target, damage (immunity / invincibility)
    EV_HEALED,              // target, amount
    EV_HP_GAINED,           // target, amount (HP and max HP)
    EV_ATK_CHANGED,         // target, amount (signed, actual change)

    /*---- Statuses ----*/
    EV_STATUS_APPLIED,      // target, status, amount (counters added), source
    EV_STATUS_REMOVED,      // target, status, amount (counters removed: expired / cleansed)
    EV_STATUS_RESISTED,     // target, status, amount (status immunity)
    EV_PARRIED,             // target = parrying creature, source = attacker, amount

    /*---- Effects ----*/
    EV_EFFECT_TRIGGERED,    // player = controller, card, source, amount = effect index
    EV_EFFECT_FIZZLED,      // same fields: no legal target / source gone
    EV_ABILITY_GAINED,      // target, card, source_card = effect's card, amount = effect index

    /*---- Artifacts ----*/
    EV_ARTIFACT_ACTIVATED,  // player, target = artifact slot, card, amount = mana paid
    EV_USAGE_CHANGED,       // player, target = artifact slot, card, amount = usage left

    /*---- Players ----*/
    EV_PLAYER_DAMAGED,      // player, amount, damage
    EV_PLAYER_HEALED,       // player, amount
    EV_MANA_CHANGED,        // player, amount (signed)
    EV_MANA_STORED,         // target, amount (Mana Generation)

    /*---- Turns ----*/
    EV_TURN_START,          // player, amount = round
    EV_PHASE_START,         // player, amount = GamePhase
    EV_GAME_OVER,           // player = winner (-1 = draw), amount = 1: won by reaching GOD_HP

    EV_TYPE_COUNT
} EventType;


/*
    Why a card entered the board.
*/
typedef enum
{
    ENTER_CAST = 0,  // Cast from hand (triggers "on cast")
    ENTER_SPAWNED    // Summoned / created by an effect
} EnterReason;


typedef struct
{
    EventType type;

    /*
        Player the event is about (owner of the card, the
        caster, the damaged player...).
    */
    int player;

    /*
        Board card the event is about. slot == NO_SLOT if
        the event is not about a board card.
    */
    SlotRef target;

    /*
        Board card that caused the event (attacker, damage
        source...). slot == NO_SLOT if none.
    */
    SlotRef source;

    /*
        Card definitions involved. These stay valid even
        after the instance has left the board.
    */
    const Card *card;
    const Card *source_card;

    int hand_index;

    /*
        Status involved (EV_STATUS_*). STATUS_COUNT if none.
    */
    StatusEffect status;

    /*
        Generic number: damage dealt, HP healed, ATK delta,
        mana delta, reason codes... (see EventType).
    */
    int amount;

    DamageInfo damage;

} GameEvent;


/*=========================================================
    Listeners
=========================================================*/

struct GameState;

typedef void (*EventListener)(
    struct GameState *game,
    const GameEvent *event,
    void *context);


/*
    Returns a GameEvent of the given type with every
    reference set to "none".
*/
GameEvent make_event(
    EventType type);

/*
    Register a listener. Returns 1 on success.
*/
int add_event_listener(
    struct GameState *game,
    EventListener listener,
    void *context);

void remove_event_listener(
    struct GameState *game,
    EventListener listener);

/*
    Deliver an event to every listener, in registration
    order.
*/
void emit_event(
    struct GameState *game,
    const GameEvent *event);

#endif
