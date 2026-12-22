#ifndef CARD_H
#define CARD_H

#include <stdbool.h>
#include "access.h"
#include "cJSON.h"

/*=========================================================
    Constants
=========================================================*/

#define MAX_CARDS 1024

#define CALL_ABILTIIES_LEN 128


/*=========================================================
    Card Structure
=========================================================*/

typedef enum
{
    CARD_SPELL = 0,
    CARD_CREATURE,
    CARD_ARTIFACT,
    CARD_ENVIRONMENT,
    CARD_NONE,
    CARD_TYPE_COUNT
} CardType;

extern Color CARD_TYPE_COLORS[CARD_TYPE_COUNT];
extern Color ATK_TYPE_COLORS[CARD_TYPE_COUNT];

typedef enum
{
    ATTACK_NONE = 0,
    ATTACK_PHYSICAL,
    ATTACK_MAGIC,
    ATTACK_VOID,
    ATTACK_TYPE_COUNT
} AttackType;

typedef enum
{
    STATUS_BURN,
    STATUS_POISON,
    STATUS_FREEZE,
    STATUS_FLINCH,
    STATUS_INVINCIBILITY,
    STATUS_BLIGHT,
    STATUS_REGENERATION,
    STATUS_PARRY,
    STATUS_DECAY,

    /* Add future statuses here. */

    STATUS_COUNT
} StatusEffect;

typedef enum
{
    RACE_HUMAN = 0,
    RACE_GOBLIN,
    RACE_UNDEAD,
    RACE_DEMON,
    RACE_ELF,
    RACE_SEA_CREATURE,
    RACE_DRAGON,
    RACE_MYTHICAL_CREATURE,
    RACE_SPIRIT,
    RACE_MANA_CREATURE,
    RACE_ROCK,
    RACE_COUNT
} RaceType;


/*=========================================================
    Effects (definitions; the runtime is in effects.c)
===========================================================

    A card lists up to MAX_CARD_EFFECTS effects. Each one is
    a hard-coded C effect selected by `id`, with parameters,
    fired by a `trigger`. In card_info.json:

        "effects": [
            { "id": 9, "trigger": "on_cast", "target": "chosen",
              "amount": 4, "damage_type": "magic" }
        ]

    Keys (all optional except id / trigger):
        target       self | chosen | all | random | player |
                     chosen_player (the controller picks a player)
        side         any | ally | enemy   (relative to the card's controller)
        other        true: exclude the card itself
        race         race filter (creatures) / race to summon
        amount       X; -1 = all / until full
        atk, hp      +A / +B
        status       status to inflict
        damage_type  physical | magic | void | destroyed (the
                     attack type of the creature destroyed by the
                     card's previous effect: Soul Burst)
        hp_cost      damage to a player: "you lose X HP" (a cost,
                     not damage dealt by the opponent: Blood Pact)
        max_cost     summon: highest cost (-1 = no limit)
        exclude_race skip creatures of this race
        atk_filter   only creatures with this attack type
        nullify      status rule: the status does nothing
        convert_to   status rule: inflicted as this status instead
        or_player    no creature target: hit the enemy player
        players      chosen target: players can be picked too
                     (damage; any side unless `side` says)
        mana         activated ability cost
        card         summon: card name
        ability      grant: ability name ("Vampirism", "Berserk", ...)
        value        grant: ability value (Berserk X, ...)

    The ideas file's list (IDs 1-9) is incomplete: new IDs
    are added here as cards need them, after checking with
    the author.
=========================================================*/

#define MAX_CARD_EFFECTS 8
#define EFFECT_ALL       (-1)    // amount: all / until full
#define ANY_RACE         (-1)
#define NO_COST_LIMIT    (-1)

typedef enum
{
    EFFECT_NONE = 0,
    EFFECT_NATURES_BLESSING = 1,  // caster: +1 mana per own creature, +1 HP per own empty creature slot
    EFFECT_BUFF_RACE = 2,         // +A/+B to every matching creature
    EFFECT_BUFF_PER_RACE = 3,     // the card gets +A/+B per matching creature
    EFFECT_INFLICT = 4,           // status S, X counters
    EFFECT_DRAW = 5,              // player draws X (-1: until the hand is full)
    EFFECT_DISCARD = 6,           // player discards X random cards (-1: all)
    EFFECT_SUMMON = 7,            // X creatures by name, or random of race R with cost <= M (-1: fill the side)
    EFFECT_GRANT_ABILITY = 8,     // matching creatures gain an ability
    EFFECT_DAMAGE = 9,            // X damage of type T (to a player: target "player" / "subject")

    /*
        Passive (environments / artifacts, while on the
        board; see modifiers.h). Added in Phase 6.
    */
    EFFECT_COST_MODIFIER = 10,    // cards of race R cost X more (X < 0: less)
    EFFECT_MANA_INCOME = 11,      // +X mana in each draw step
    EFFECT_NULLIFY_ABILITY = 12,  // ability A does nothing (Mana Generation, Mana Harvest)
    EFFECT_STATUS_RULE = 13,      // status S: +X per tick / nullified / converted to S2 (keeping `value`)
    EFFECT_ATTACK_LIMIT = 14,     // creatures attack at most X times per turn
    EFFECT_ABILITY_BONUS = 15,    // Berserk: +X to creatures that have it; on-hit abilities: given at X if missing
    EFFECT_STATUS_IMMUNITY = 16,  // matching creatures are immune to status S
    EFFECT_STATUS_DEATH = 17,     // X+ counters of status S destroy a creature

    /*
        The casting stack (Phase 7).
    */
    EFFECT_COUNTER = 18,          // on cast: nullify the card this spell responds to
    EFFECT_SPELL_LOCK = 19,       // passive: spells (of `side`'s players) can't be cast
    EFFECT_SPELL_REFLECT = 20,    // passive: enemy spells targeting `side` (you / your creatures) hit their caster instead (damage only)

    /*
        Phase 9 (the ideas-file cards).
    */
    EFFECT_CLEANSE = 21,          // remove status S (STATUS_COUNT: all; keep_permanent: not Decay / Blight)
    EFFECT_MULTIPLY_STATUS = 22,  // status S counters x amount (Plague Bearer: double)
    EFFECT_HEAL = 23,             // heal X (capped at max HP)
    EFFECT_RETURN_TO_HAND = 24,   // back to the owner's hand (refund: owner gains its cost as mana)
    EFFECT_TRANSFORM = 25,        // annihilate, then spawn `card` in the same slot (no card: a fresh copy)
    EFFECT_DESTROY = 26,          // destroy (annihilate: always removed); artifacts: targets artifacts
    EFFECT_TRANSFER_STATUS = 27,  // linked: move all counters from the previous effect's target to this one
    EFFECT_NECROMANCE = 28,       // summon `card` with the last fallen creature's stats and abilities
    EFFECT_SEARCH_DECK = 29,      // put `card` (or a card of `card_type`) from the deck into the hand, shuffle
    EFFECT_ADD_USAGE = 30,        // the side's artifact gets +X Usage
    EFFECT_ADD_TO_HAND = 31,      // put `card` into the hand (unique: only if not already there)
    EFFECT_SACRIFICE_FOR_ATK = 32,// destroy own creatures named `card` without their stored mana; the target gets +ATK = that mana
    EFFECT_TRIDENT = 33,          // linked: the previous target deals its ATK (x2 if `card`) if it's of race R
    EFFECT_DRAW_STEP_LIMIT = 34,  // passive: in the draw step, players with X+ cards in hand don't draw (Realm of Oblivion)
    EFFECT_GAIN_MANA = 35,        // player gains X mana (X < 0: loses it; Blood Pact)
    EFFECT_ID_COUNT
} EffectId;

typedef enum
{
    TRIGGER_NONE = 0,
    TRIGGER_ON_CAST,        // a spell resolves
    TRIGGER_ON_ENTER,       // the card enters the board (cast or summoned)
    TRIGGER_ON_DEATH,       // the creature is destroyed (not annihilated)
    TRIGGER_TURN_START,     // start of its controller's turn (Call Kin); environments: every turn
    TRIGGER_ANY_DEATH,      // any creature is destroyed (environments / artifacts; "subject" = the dead creature)
    TRIGGER_ACTIVATED,      // artifact ability: pay `mana`, once per turn
    TRIGGER_PASSIVE,        // always on while the card is on the board (see modifiers.h)

    /*
        "Whenever ..." (Phase 9): on board creatures,
        artifacts and the environment. The effect's side /
        race / other / watch_self describe the creature the
        trigger is about (the subject); a whenever-effect
        never sets off another one of the same trigger.
    */
    TRIGGER_CREATURE_ENTERS,// a creature enters the board
    TRIGGER_ON_KILL,        // this creature kills a creature (subject = the victim)
    TRIGGER_ATK_GAINED,     // a creature gains ATK (trigger amount = the gain)
    TRIGGER_HP_GAINED,      // a creature is healed or gains HP (trigger amount)
    TRIGGER_STATUS_GAINED,  // a creature gets counters of `status` (trigger amount)
    TRIGGER_CARD_DISCARDED, // a player (side) discards a card; "subject" = that player
    TRIGGER_CARD_DRAWN,     // a player (side) draws a card outside the draw step; "subject" = that player
    TRIGGER_BEFORE_DRAW,    // like turn_start, but before the draw step (the mancers' conjured spells)
    TRIGGER_COUNT
} EffectTrigger;

typedef enum
{
    EFFECT_TARGET_SELF = 0,
    EFFECT_TARGET_CHOSEN,   // the controller picks one creature
    EFFECT_TARGET_ALL,      // every matching creature
    EFFECT_TARGET_RANDOM,   // one random matching creature
    EFFECT_TARGET_PLAYER,   // a player (side: ally = controller, enemy = opponent)
    EFFECT_TARGET_SUBJECT,  // the creature that caused the trigger (any_death: in its slot / its owner)
    EFFECT_TARGET_KILLER    // on_death: the creature that killed it, if it is still alive
} EffectTargetKind;

/*
    A number measured on the board when an effect resolves,
    for `per` (the effect's numbers are multiplied by it)
    and `if` (the effect only happens if min <= it <= max).
*/
typedef enum
{
    MEASURE_NONE = 0,
    MEASURE_CREATURES,      // creatures matching side / race / other (relative to the card)
    MEASURE_COUNTERS,       // counters of `status` on all creatures
    MEASURE_ENEMY_CARDS,    // the opponent's creatures and artifact
    MEASURE_OWN_ATK,        // the card's ATK (dead creatures: their last ATK)
    MEASURE_MANA,           // the controller's mana (spend: then lose it all)
    MEASURE_TRIGGER_AMOUNT, // how much was gained (whenever-triggers)
    MEASURE_OWN_COUNTERS,   // the card's own counters, except Decay and Blight
    MEASURE_KILLED_BY,      // 1 if the card died to `status` damage
    MEASURE_DISCARDED,      // cards discarded by the card's previous effect (Brainstorm)
    MEASURE_DESTROYED_HP,   // total HP of the creatures the card's destroy effect removed (Soul Offering)
    MEASURE_DESTROYED_ATK,  // total ATK of those creatures (Soul Burst)
    MEASURE_COUNT
} MeasureKind;

typedef struct
{
    MeasureKind kind;
    int side;               // SideFilter
    int race;               // ANY_RACE or a RaceType
    bool other;
    StatusEffect status;
    bool spend;             // MEASURE_MANA: the mana is spent
    int min;                // `if` only
    int max;
} Measure;

typedef enum
{
    SIDE_ANY = 0,
    SIDE_ALLY,
    SIDE_ENEMY
} SideFilter;

typedef struct
{
    EffectId id;
    EffectTrigger trigger;

    EffectTargetKind target;
    SideFilter side;
    SideFilter watch_side;  // card_discarded / card_drawn: whose ("watch": ally / enemy; default any)
    bool other;
    int race;               // ANY_RACE or a RaceType

    int amount;
    int atk;
    int hp;
    StatusEffect status;
    AttackType damage_type;

    int max_cost;
    char card_name[48];

    char ability[24];
    int ability_value;

    /*
        Phase 6 parameters.
    */
    int exclude_race;           // ANY_RACE = none
    AttackType atk_filter;      // creatures with this attack type only (ATTACK_NONE = any)
    bool nullify;               // status rule: the status does nothing
    StatusEffect convert_to;    // status rule: inflicted as this instead (STATUS_COUNT = no)
    bool or_player;             // chosen enemy creature, or the enemy player if they have none
    bool players;               // chosen target may also be a player (Lightning Bolt)
    int mana;                   // activated: mana to pay

    /*
        Phase 9 parameters.
    */
    Measure per;                // numbers (amount / atk / hp) are multiplied by this
    Measure condition;          // the effect only happens if this is within min..max
    bool same_target;           // chosen: the previous effect's target
    bool linked;                // the previous effect's target is the other half (transfer, trident)
    bool watch_self;            // whenever-triggers: only about this card itself
    bool drain;                 // damage: the controller gains the damage dealt as HP
    int vs_race;                // damage: amount is vs_amount against this race
    int vs_amount;
    bool keep_permanent;        // cleanse: keep Decay and Blight
    bool refund;                // return to hand: the owner gains its cost as mana
    bool annihilate;            // destroy: annihilate instead
    bool only_players;          // chosen_player: players are the only targets
    bool hp_cost;               // damage to a player: paid HP, not damage (DAMAGE_HP_COST)
    bool destroyed_type;        // damage: the destroyed creature's attack type
    bool artifacts;             // targets artifacts instead of creatures
    bool unique;                // add to hand: only if not already in hand
    int card_type;              // search deck: a random card of this type (CARD_NONE: by name)
    StatusEffect min_status;    // target filter: at least status_min counters of this status
    int status_min;
    StatusEffect spawn_status;  // summon: the new creature gets status_amount counters of this
    int status_amount;
    char spawn_ability[24];     // summon: set this ability to spawn_ability_value
    int spawn_ability_value;
} Effect;


typedef struct
{
    int id;
    char name[256];
    int image_id;

    /*** Standard Params */
    int cost;
    int atk;
    int hp;

    /*** Boolean Abilities */
    bool first_strike; // Creature attacks first. If it kills the enemy creature, it will not take damage in return
    bool guardian; // Creature has priority over other allies regarding enemy attack targets
    bool healer; // Creature's attack step consists in healing allies instead
    bool vampirism; // Damage dealt to enemy creature (excluding damage that would put the target below 0 HP) is retrieved as HP gain for this creature
    bool mana_harvest; // Generates 1 extra mana when killing a creature

    /*** Parameterized Abilities */
    int multiple_attacks; // Creature can attack X times per turn (default is 1, and it's 0 for creatures not meant to attack)
    int mana_generation; // Generates X mana per turn. Generated mana is retrieved upon the creature's death
    int berserk; // Gains +X Atk after killing an enemy creature

    // [BURN, POISON, FREEZE, FLINCH, ...]
    int inflicts[STATUS_COUNT]; // Inflicts status effect(s) when attacking

    char call_kin[CALL_ABILTIIES_LEN]; // Every turn, summon a creature of a target race or name, if possible
    char army[CALL_ABILTIIES_LEN]; // When the creature enters, fill the board of copies of a creature of a target race or name (as many as possible)

    bool status_immunity[STATUS_COUNT]; // Array of statuses the creature is immunte to
    bool attack_immunity[ATTACK_TYPE_COUNT]; // Array of attack types the creature is immune to

    bool race[RACE_COUNT];

    CardType card_type;
    AttackType atk_type;

    Color palette[PALETTE_SIZE];

    /*
        Triggered effects. Army and Call Kin are turned into
        summon effects when the card is loaded.
    */
    Effect effects[MAX_CARD_EFFECTS];
    int effect_count;

    /*
        Artifacts: Usage counter ("usage" in JSON, 0 = no
        limit). usage_per_activation: it counts activations
        ("usage_type": "activations"), otherwise the owner's
        turns ("turns").
    */
    int usage;
    bool usage_per_activation;

} Card;

/*=========================================================
    Card Database
=========================================================*/

typedef struct
{
    Card cards[MAX_CARDS];

    int card_count;

} CardDatabase;

/*=========================================================
    Functions
=========================================================*/

/*
    Loads cards from a JSON file.

    Returns:

        1 = success

        0 = failure
*/

int load_cards(
    CardDatabase *db,
    const char *filename);

/*
    Case-insensitive lookup by name. NULL if not found.
*/
Card *find_card_by_name(
    CardDatabase *db,
    const char *name);

/*
    Optional helper.

    Returns NULL if the ID is invalid.
*/

Card *get_card(
    CardDatabase *db,
    int id);

void print_statistics(const CardDatabase *db);

/*
    Display names for enums (inspection, logs).
*/
const char *card_type_name(CardType type);
const char *attack_type_name(AttackType type);
const char *status_name(StatusEffect status);
const char *effect_trigger_name(
    EffectTrigger trigger);

/*
    Case-insensitive race lookup (false if unknown).
*/
bool find_race(
    const char *name,
    int *race);

const char *race_name(RaceType race);

#endif