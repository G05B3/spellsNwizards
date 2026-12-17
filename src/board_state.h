#ifndef BOARD_STATE_H
#define BOARD_STATE_H

#include <stdbool.h>

#include "cards.h"
#include "board_art.h"

/*=========================================================
    Constants
=========================================================*/

#define MAX_GRAVEYARD_SIZE 1024

#define NO_SLOT (-1)


/*=========================================================
    Slot Reference
=========================================================*/

/*
    Identifies a board slot: side = player index
    (PLAYER_SIDE / OPPONENT_SIDE), slot = 0..BOARD_SLOTS-1.

    slot == NO_SLOT means "no board card" (e.g. the source of
    damage was a player or a status, not a creature).
*/
typedef struct
{
    int side;
    int slot;

} SlotRef;


/*
    Something that can be chosen as a target.
*/
typedef enum
{
    TARGET_NONE = 0,
    TARGET_CREATURE,
    TARGET_ARTIFACT,
    TARGET_PLAYER,
    TARGET_STACK        // a card on the casting stack: slot = stack index
} TargetKind;

/*
    Something that can be chosen as a target.
    For TARGET_PLAYER, side is the player index and slot is
    NO_SLOT.
*/
typedef struct
{
    TargetKind kind;

    int side;
    int slot;

} Target;


/*=========================================================
    Damage Information
=========================================================*/

/*
    Why a creature took damage. Kept on the instance as
    `last_damage` so that death triggers can ask "how did
    this creature die, and who killed it?" (Zombie,
    Dragon Egg, Ancient Hydra, Mana Harvest, Berserk...).
*/
typedef enum
{
    DAMAGE_COMBAT = 0,   // Hit by an attacking creature
    DAMAGE_COUNTER,      // Hit by the defender's counter-attack
    DAMAGE_EFFECT,       // Spell / triggered effect
    DAMAGE_STATUS,       // Burn, poison, decay, ... (see `status`)
    DAMAGE_REFLECTED,    // Combat damage sent back by Parry
    DAMAGE_HP_COST,      // HP a player pays for their own card ("you lose X HP": Blood Pact)
    DAMAGE_CAUSE_COUNT
} DamageCause;

typedef struct
{
    AttackType type;

    DamageCause cause;

    /*
        Only meaningful when cause == DAMAGE_STATUS.
    */
    StatusEffect status;

    /*
        Creature (or other board card) that dealt the
        damage. source.slot == NO_SLOT if none.

        The slot may be reused after the source dies, so
        source_card is kept as well.
    */
    SlotRef source;

    const Card *source_card;

} DamageInfo;


/*=========================================================
    Card Instance
=========================================================*/

/*
    A Card describes the immutable definition of a card.

    A CardInstance describes a card that currently exists
    in the game and therefore needs mutable runtime state.
*/
typedef struct
{
    /*
        Original card definition.

        This points into the CardDatabase and is never owned
        by the instance.
    */
    Card *card;

    /*
        Player who controls this instance.
    */
    int owner;


    /*-----------------------------------------------------*
        Combat state
    *-----------------------------------------------------*/

    int atk;
    int hp;
    int max_hp; // Heal is capped at max_hp; "gain HP" raises both
    int attacks_remaining;

    AttackType atk_type;

    /*-----------------------------------------------------*
        Runtime boolean abilities
        -----------------------------------------------------

        These begin as copies of the Card's abilities, but
        can subsequently be changed by effects.
    *-----------------------------------------------------*/

    bool first_strike;
    bool guardian;
    bool healer;
    bool vampirism;
    bool mana_harvest;


    /*-----------------------------------------------------*
        Runtime parameterized abilities
    *-----------------------------------------------------*/

    int multiple_attacks;
    int mana_generation;
    int berserk;

    /*
        Mana stored by Mana Generation, given to the owner
        when the creature dies.
    */
    int stored_mana;


    /*-----------------------------------------------------*
        Runtime status / attack effects
    *-----------------------------------------------------*/

    /*
        Current status counters.

        Example:

            current_status[STATUS_POISON] = 3

        means the creature currently has 3 poison counters.
    */
    int current_status[STATUS_COUNT];


    /*
        Runtime status immunities.

        These are copied from the Card definition and may
        subsequently be modified by effects.
    */
    bool status_immunity[STATUS_COUNT];


    /*
        Runtime attack-type immunities.
    */
    bool attack_immunity[ATTACK_TYPE_COUNT];


    /*
        Whether this instance currently occupies a board slot.
    */
    bool active;

    /*
        Most recent damage taken (see DamageInfo).
    */
    DamageInfo last_damage;

    bool has_taken_damage;

    /*
        Unique per creature that enters the board (0 = none).
        Lets a waiting effect check that "itself" is still
        the same creature, not a new one in the same slot.
    */
    int uid;

    /*
        Artifacts: Usage left (0 with card->usage == 0 means
        unlimited), and whether the activated ability was
        used this turn.
    */
    int usage;
    bool activated_this_turn;

} CardInstance;


/*=========================================================
    Graveyard
=========================================================*/

/*
    How a card ended up in the graveyard.
*/
typedef enum
{
    GRAVE_CAST = 0,     // Spell that resolved
    GRAVE_DESTROYED,    // Died / destroyed
    GRAVE_ANNIHILATED,  // Annihilated (ignores invincibility, etc.)
    GRAVE_DISCARDED,    // Discarded from hand
    GRAVE_REPLACED,     // Environment replaced by a new one
    GRAVE_COUNTERED     // Nullified on the stack (Counter)
} GraveReason;

typedef struct
{
    Card *card;

    int owner;

    GraveReason reason;

    /*
        Snapshot of the instance as it was when it left the
        board (stats, statuses, last damage...). Only valid
        when has_instance is true (not for spells/discards).

        Needed by e.g. Necromance ("stats of the last
        creature that has fallen").
    */
    CardInstance instance;

    bool has_instance;

} GraveyardEntry;

/*
    The graveyard is shared by both players.

    It behaves as a stack: the most recently added card is
    the top card.
*/
typedef struct
{
    GraveyardEntry entries[MAX_GRAVEYARD_SIZE];

    int count;

} Graveyard;


/*=========================================================
    Board State
=========================================================*/

typedef struct
{
    /*
        Battlefield.

        Each player has:

            slot 0 = artifact
            slots 1-4 = creatures

        A slot may be inactive.
    */
    CardInstance cards[2][BOARD_SLOTS];

    CardInstance environment;


    /*
        Shared graveyard.
    */
    Graveyard graveyard;

    /*
        Last CardInstance.uid handed out.
    */
    int last_uid;

} BoardState;


/*=========================================================
    Card Instance
=========================================================*/

/*
    Initialize a CardInstance from a Card definition.

    Runtime values are initialized from the card's printed
    values.
*/
void init_card_instance(
    CardInstance *instance,
    Card *card,
    int owner);


/*
    Clear a CardInstance so that its board slot becomes empty.
*/
void clear_card_instance(
    CardInstance *instance);


CardInstance *get_environment(
    BoardState *board);

/*=========================================================
    Board State
=========================================================*/

/*
    Initialize an empty board.
*/
void init_board_state(
    BoardState *board);


/*
    Returns a pointer to the CardInstance occupying a slot.

    Returns NULL if the slot is empty or invalid.
*/
CardInstance *get_board_instance(
    BoardState *board,
    int side,
    int slot);


/*
    Place a CardInstance into a board slot.

    The instance is copied into the board state.

    Returns:
        1 = success
        0 = failure
*/
int place_card_instance(
    BoardState *board,
    int side,
    int slot,
    const CardInstance *instance);


/*
    Remove a card from a board slot.

    The instance is copied into `out_instance` if it is
    non-NULL.

    Returns:
        1 = success
        0 = slot was empty / invalid
*/
int remove_card_instance(
    BoardState *board,
    int side,
    int slot,
    CardInstance *out_instance);


/*=========================================================
    Graveyard
=========================================================*/

/*
    Add a card to the top of the shared graveyard.

    Returns:
        1 = success
        0 = graveyard full
*/
int add_to_graveyard(
    BoardState *board,
    Card *card,
    int owner,
    GraveReason reason,
    const CardInstance *instance);


/*
    Most recent creature that died / was destroyed or
    annihilated. Returns NULL if none.
*/
const GraveyardEntry *last_fallen_creature(
    const BoardState *board);


/*
    Remove and return the top card of the graveyard.

    Returns:
        Card * = card removed
        NULL  = graveyard empty
*/
Card *pop_graveyard(
    BoardState *board);


/*
    Peek at the top card without removing it.

    Returns NULL if empty.
*/
Card *peek_graveyard(
    const BoardState *board);

void draw_cardInstance(
    int x,
    int y,
    const CardInstance *instance);

/*
    The same with `title` instead of the card's name (NULL:
    the name; a title also hides the cost box) and an
    outline colour (-1: by card type). Attacks on the stack.
*/
void draw_cardInstance_as(
    int x,
    int y,
    const CardInstance *instance,
    const char *title,
    int outline);

/*
    The colour a status is shown in (its counters on the
    card face, the rules screen).
*/
Color status_color(
    StatusEffect status);

#endif