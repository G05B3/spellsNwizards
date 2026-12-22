#ifndef RULES_H
#define RULES_H

#include "game_state.h"

/*=========================================================
    Rules
===========================================================

    Every function here only changes the GameState and
    announces what happened through events (events.h).
    None of them draw, print, sleep or read input, so they
    can be run by the AI, by tests, or (later) for a remote
    player.

    Always go through these functions instead of editing
    hp / atk / board slots directly: they enforce the rules
    (immunities, max HP, ATK >= 0, ...) and emit the events
    that the renderer and triggers depend on.
=========================================================*/


/*=========================================================
    Action Results
=========================================================*/

typedef enum
{
    ACTION_OK = 0,
    ACTION_INVALID,             // Bad arguments / nothing there
    ACTION_NOT_ENOUGH_MANA,
    ACTION_NO_CREATURE_SLOT,
    ACTION_NO_ARTIFACT_SLOT,
    ACTION_NO_ATTACKS_LEFT,
    ACTION_ILLEGAL_TARGET,
    ACTION_CANNOT_ATTACK,       // Frozen / flinched
    ACTION_NO_TARGET,           // Spell needs a target and has none
    ACTION_NO_ACTIVATION,       // No artifact with an activated ability
    ACTION_ALREADY_ACTIVATED,   // Once per turn
    ACTION_ONLY_SPELLS,         // Only spells can be cast in response
    ACTION_SPELLS_LOCKED,       // Void Staff: spells can't be cast
    ACTION_STACK_FULL,          // The stack is at its maximum depth
    ACTION_RESULT_COUNT
} ActionResult;

/*
    Short human-readable description of a result.
*/
const char *action_result_text(
    ActionResult result);


/*=========================================================
    Targets
=========================================================*/

#define MAX_TARGETS 16

/* TargetKind / Target: see board_state.h */

/*
    Target filter flags (combine with |).
    Sides are relative to the choosing player.
*/
#define TF_ALLY      0x01
#define TF_ENEMY     0x02
#define TF_CREATURE  0x04
#define TF_ARTIFACT  0x08
#define TF_PLAYER    0x10

/*
    Guardian rule: on a side that has Guardian creatures,
    only those Guardians can be chosen among its creatures.
*/
#define TF_GUARDIAN  0x20

#define TF_BOTH_SIDES (TF_ALLY | TF_ENEMY)

/*
    Fill `out` with every legal target matching `filter`,
    from `chooser`'s point of view. `exclude` (may be NULL)
    is never included (e.g. "all *other* creatures").

    Returns the number of targets found.
*/
int find_targets(
    const GameState *game,
    int chooser,
    unsigned filter,
    const Target *exclude,
    Target *out,
    int max);

int target_equals(
    const Target *a,
    const Target *b);

Target creature_target(
    int side,
    int slot);

Target player_target(
    int player);


/*=========================================================
    Board Queries
=========================================================*/

/*
    Active instance at a slot, or NULL.
*/
CardInstance *instance_at(
    GameState *game,
    SlotRef ref);

int find_free_creature_slot(
    const GameState *game,
    int side);

/*
    Number of active creatures on one side.
*/
int count_creatures(
    const GameState *game,
    int side);


/*=========================================================
    Creature Stats
=========================================================*/

/*
    Deal damage to a creature. Applies attack-type
    immunities. Does NOT remove dead creatures: call
    check_deaths() after the action is complete.

    Returns the damage that counts as "dealt" for
    Vampirism-style effects: min(amount, HP before the hit),
    or 0 if prevented.
*/
int deal_damage(
    GameState *game,
    SlotRef target,
    int amount,
    const DamageInfo *info);

/*
    Heal: raise HP, capped at max HP. Returns HP restored.
*/
int heal_creature(
    GameState *game,
    SlotRef target,
    int amount);

/*
    Gain HP: raise both HP and max HP. Returns amount.
*/
int gain_hp(
    GameState *game,
    SlotRef target,
    int amount);

/*
    Change ATK by delta. ATK never goes below 0.
    Returns the actual change.
*/
int modify_atk(
    GameState *game,
    SlotRef target,
    int delta);

/*
    Convenience constructor for DamageInfo.
    source may be {-1, NO_SLOT}.
*/
DamageInfo make_damage(
    const GameState *game,
    AttackType type,
    DamageCause cause,
    SlotRef source);


/*=========================================================
    Players
=========================================================*/

int damage_player(
    GameState *game,
    int player,
    int amount,
    const DamageInfo *info);

int heal_player(
    GameState *game,
    int player,
    int amount);

/*
    Add (or with a negative delta, remove) mana.
    Mana never goes below 0. Returns the actual change.
*/
int change_mana(
    GameState *game,
    int player,
    int delta);


/*=========================================================
    Removal
=========================================================*/

/*
    Destroy a board card (respects "cannot be destroyed"
    effects such as Invincibility, once they exist).
    Returns 1 if it was removed.
*/
int destroy_card(
    GameState *game,
    SlotRef target);

/*
    Annihilate a board card: always removed.
*/
int annihilate_card(
    GameState *game,
    SlotRef target);

/*
    Remove every creature that should be dead (HP <= 0).
    Call after every complete action. Returns the number
    of creatures removed.
*/
int check_deaths(
    GameState *game);


/*=========================================================
    Zones (deck / hand / board)
=========================================================*/

/*
    Draw up to `amount` cards. Stops if the hand is full or
    the deck is empty. Returns the number drawn.
*/
int draw_cards(
    GameState *game,
    int player,
    int amount);

int discard_card(
    GameState *game,
    int player,
    int hand_index);

/*
    Put a card into a player's hand (generated card,
    searched card...). If the hand is full the card is
    annihilated (EV_CARD_LOST). Returns the hand index, or
    -1 if it was lost.
*/
int add_card_to_hand(
    GameState *game,
    int player,
    Card *card);

/*
    Move a board card back to its owner's hand (annihilated
    if the hand is full). Returns the hand index, or -1.
*/
int return_to_hand(
    GameState *game,
    SlotRef target);

/*
    Find the first not-yet-drawn card in the player's deck
    for which `match` returns true, put it into their hand,
    then shuffle the rest of the deck.

    Returns the hand index, or -1 if no card matched or the
    hand is full (the card then stays in the deck).
*/
int search_deck(
    GameState *game,
    int player,
    bool (*match)(const Card *card, void *context),
    void *context);

/*
    Mulligan (start of the game): the player's hand goes
    back into the deck, the deck is shuffled, and they draw
    a new opening hand. Returns the number of cards drawn.
*/
int mulligan(
    GameState *game,
    int player);

/*
    Put a card from the hand on the bottom of the deck
    (London mulligan). Returns false if there was no card.
*/
bool put_on_bottom(
    GameState *game,
    int player,
    int hand_index);

/*
    Shuffle the cards that have not been drawn yet.
*/
void shuffle_remaining_deck(
    GameState *game,
    int player);

/*
    Put a creature onto a side of the board without casting
    it. Returns the slot used, or -1 if the side is full.
*/
/*
    Put a creature into a specific empty creature slot
    (Graveyard: "in its place"). Returns the slot or -1.
*/
int spawn_creature_at(
    GameState *game,
    SlotRef where,
    Card *card);

int spawn_creature(
    GameState *game,
    int side,
    Card *card);


/*=========================================================
    Casting
=========================================================*/

/*
    Can `player` cast the card at hand_index right now?
*/
ActionResult can_cast(
    const GameState *game,
    int player,
    int hand_index);

/*
    Cast a card from hand (main phase), with the casting
    stack:
        1. pay, put it on the stack, pick its spell targets;
        2. response window: the opponent may cast a spell in
           response (Controller.choose_response), then the
           caster may respond to that (MAX_STACK_DEPTH 3);
        3. resolve the stack, last in first out. Each card's
           triggered effects resolve before the next card.
    Resolving:
        creature    -> first free creature slot
        artifact    -> the player's artifact slot
        environment -> replaces the current environment
        spell       -> on_cast effects (with the targets
                       picked when cast, re-checked), graveyard
        countered   -> graveyard (GRAVE_COUNTERED)
    While the stack isn't empty, this is cast_response().
*/
ActionResult cast_card(
    GameState *game,
    int player,
    int hand_index);

/*
    Can `player` cast any spell in response right now?
*/
bool has_response(
    const GameState *game,
    int player);

/*
    Put a spell on top of a non-empty stack, without
    resolving anything (cast_card's response window and the
    AI's simulations use it).
*/
ActionResult cast_response(
    GameState *game,
    int player,
    int hand_index);

/*
    Resolve the whole stack, last in first out.
*/
/*
    Stack entry `index` if it's an attack: the attacker as
    it is now (still on the board), else as it was when it
    attacked. NULL for cards.
*/
const CardInstance *stack_attacker(
    const GameState *game,
    int index);

void resolve_stack(
    GameState *game);


/*=========================================================
    Combat
=========================================================*/

/*
    Can the creature at `attacker` attack right now?
*/
ActionResult can_attack(
    const GameState *game,
    SlotRef attacker);

/*
    Fill `out` with the legal targets for an attack by the
    creature at `attacker`. Returns the count.
*/
int find_attack_targets(
    const GameState *game,
    SlotRef attacker,
    Target *out,
    int max);

/*
    Attack with a creature.

    Targets (see find_attack_targets):
        - enemy creature (Guardian rule applies): the
          defender counter-attacks;
        - enemy player, only if they control no creatures:
          no counter-attack;
        - Healers instead target an ally creature or their
          own player and heal it by their ATK.

    Each attack uses one of attacks_remaining (reset at the
    start of the owner's turn to Multiple Attacks).

    First Strike (on one side only): that side hits first,
    and if the hit kills, the other side does not hit back.
    Vampirism: surviving creatures gain the damage they
    dealt (see deal_damage) as HP.
*/
ActionResult attack(
    GameState *game,
    SlotRef attacker,
    Target target);

/*=========================================================
    Artifacts
===========================================================

    An artifact (board slot 0) may have one activated
    ability (an effect with trigger "activated"): pay its
    `mana`, once per turn, during your main phases.

    Usage: counts down at the start of each of the owner's
    turns, or on each activation ("usage_type":
    "activations"). At 0 the artifact is destroyed.
=========================================================*/

/*
    The artifact's activated effect, or NULL.
*/
const Effect *activated_effect(
    const Card *card);

ActionResult can_activate(
    const GameState *game,
    int player);

ActionResult activate_artifact(
    GameState *game,
    int player);

/*
    Lower an artifact's Usage by `amount`; destroys it at 0.
    Does nothing for artifacts without Usage.
*/
void use_artifact(
    GameState *game,
    int player,
    int amount);

#endif
