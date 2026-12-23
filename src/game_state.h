#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "player.h"
#include "board_state.h"
#include "events.h"

#include <stdint.h>

/*=========================================================
    Constants
=========================================================*/

#define PLAYER_COUNT 2

#define PLAYER_ONE 0
#define PLAYER_TWO 1

/*
    How a game ended (GameState.end_cause, and the amount of
    EV_GAME_OVER).
*/
typedef enum
{
    GAME_END_RULES = 0,         // HP 0, decked out (check_game_over)
    GAME_END_GODHOOD,           // GOD_HP at the end of the winner's turn
    GAME_END_FORFEIT,           // the loser left (online: disconnected)
    GAME_END_CONCEDE,           // the loser conceded (CHOICE_CONCEDE)
    GAME_END_DESYNC             // online: the two games differ (no winner)
} GameEndCause;

/*
    Player index == board side:
        PLAYER_ONE == PLAYER_SIDE   (bottom, hand shown)
        PLAYER_TWO == OPPONENT_SIDE (top)
*/


/*=========================================================
    Turn Phases
=========================================================*/

/*
    A turn: DRAW (+1 mana, draw 1) -> MAIN_1 -> ATTACK ->
    MAIN_2 -> END. A round is one turn of each player.

    "After the draw step" triggers = start of PHASE_MAIN_1.
*/
typedef enum
{
    PHASE_NONE = 0,
    PHASE_DRAW,
    PHASE_MAIN_1,
    PHASE_ATTACK,
    PHASE_MAIN_2,
    PHASE_END,
    PHASE_COUNT
} GamePhase;


/*=========================================================
    Game State
=========================================================*/

struct Controller;

/*
    A triggered effect waiting to resolve.
*/
#define MAX_PENDING_EFFECTS 64

typedef struct PendingEffect
{
    const Card *card;          // whose effect
    int effect_index;          // into card->effects[]
    int controller;            // the player it belongs to

    /*
        Where the card was when it triggered, and which
        creature it was (uid). NO_SLOT for spells.
    */
    SlotRef source;
    int source_uid;

    /*
        The card as it was when it triggered (dead
        creatures: their last state).
    */
    CardInstance snapshot;
    bool has_snapshot;

    /*
        any_death: the creature that died (its slot and last
        state).
    */
    SlotRef subject;
    CardInstance subject_snapshot;
    bool has_subject;

    /*
        Spells: the target picked when the card was cast
        (re-checked on resolution; `preset_uid` is the
        creature's / stack entry's uid, so a different card
        in the same place doesn't count).
    */
    Target preset;
    int preset_uid;
    bool has_preset;

    /*
        Whenever-triggers: how much was gained (ATK, HP,
        status counters).
    */
    int trigger_amount;
} PendingEffect;


/*
    The casting stack (Phase 7). A cast card waits here while
    the players respond: the opponent may respond with a
    spell, and the caster may respond to that. Entries
    resolve last in, first out.
*/
#define MAX_STACK_DEPTH 3

typedef struct StackEntry
{
    Card *card;
    int caster;
    int uid;            // tells Counter it still has the same card
    bool countered;     // nullified: goes to the graveyard instead of resolving

    /*
        Targets chosen when cast, per effect (spells).
    */
    Target targets[MAX_CARD_EFFECTS];
    int target_uids[MAX_CARD_EFFECTS];
    bool has_target[MAX_CARD_EFFECTS];

    /*
        An attack on the stack (responses to attacks):
        `card` is the attacker's card, `caster` its
        controller. The attacker is re-checked by uid when
        the attack resolves (`attacker_snapshot.uid`), the
        target too (`attack_target_uid`, -1 for a player).
        The snapshot is also what's drawn if the attacker is
        gone.
    */
    bool is_attack;
    SlotRef attacker;
    CardInstance attacker_snapshot;
    Target attack_target;
    int attack_target_uid;
} StackEntry;


typedef struct GameState
{
    Player players[PLAYER_COUNT];

    /*
        Shared battlefield and graveyard.
    */
    BoardState board;

    /*
        Card database (needed to spawn creatures by name /
        race). Not owned.
    */
    CardDatabase *card_db;

    /*
        Who makes each player's decisions (human UI, AI...).
        Not owned. See controller.h.
    */
    struct Controller *controllers[PLAYER_COUNT];

    /*
        Event listeners (renderer, trigger dispatcher...).
        See events.h.
    */
    EventListener listeners[MAX_EVENT_LISTENERS];
    void *listener_contexts[MAX_EVENT_LISTENERS];
    int listener_count;

    /*
        Turn tracking (see turn.h).
    */
    int first_player;
    int current_player;
    GamePhase phase;

    int round;                        // 1-based; 0 = not started
    int last_progress_round;          // last round a player took damage or a creature left the board (AI stall breaker)
    int turns_taken[PLAYER_COUNT];    // Completed + current turns
    int mulligans_taken[PLAYER_COUNT];

    /*
        Set by check_game_over(). winner == -1 with
        game_over set means a draw.
    */
    bool game_over;
    int winner;
    int end_cause;              // GameEndCause

    /*
        Triggered effects waiting to resolve, in order (see
        effects.h). They resolve once the action that
        triggered them has finished.
    */
    PendingEffect pending[MAX_PENDING_EFFECTS];
    int pending_count;

    /*
        Effect resolution bookkeeping (effects.c): the
        trigger of the effect being resolved (a
        whenever-effect can't set off another one of the
        same trigger), and the last target picked, for
        same_target / linked effects of the same card.
    */
    EffectTrigger resolving_trigger;

    /*
        Cards discarded by the last discard effect (Brainstorm:
        "then draw that many"), and whether the draw step's
        draw is happening (card_drawn triggers ignore it).
    */
    /*
        Creatures removed by the last destroy effect (Soul
        Offering, Soul Burst): reset when a destroy effect or
        a spell starts resolving.
    */
    int last_destroyed_hp;
    int last_destroyed_atk;
    AttackType last_destroyed_type;
    int last_discarded;
    bool in_draw_step;
    int resolve_serial;
    Target last_target;
    int last_target_uid;
    const Card *last_target_card;
    int last_target_index;
    int last_target_serial;

    /*
        Cards cast and waiting to resolve; stack[0] is the
        bottom (the card that was cast in the main phase).
    */
    StackEntry stack[MAX_STACK_DEPTH];
    int stack_count;

    /*
        The game's own random numbers (deck shuffles, random
        discards, summons and targets): the same seed and the
        same decisions always give the same game, on any
        machine (replays, multiplayer). Never use rand() in
        rules code. `seed` is kept to reproduce a game.
    */
    uint64_t seed;
    uint64_t rng;

} GameState;


/*=========================================================
    Initialization
=========================================================*/

/*
    Initialize a new game state.

    Both players are initialized with empty decks/hands.
    The board and graveyard are empty. No listeners or
    controllers are attached.
*/
void init_game_state(
    GameState *game);


/*
    Initialize a game state with player names.
*/
void init_game_state_with_players(
    GameState *game,
    const char *player_one_name,
    const char *player_two_name);


/*
    Random numbers (see GameState.rng). init_game_state
    seeds with 1; a real game seeds once, before shuffling.
*/
void seed_game_random(
    GameState *game,
    uint64_t seed);

/*
    0 .. n - 1 (0 if n <= 0).
*/
int game_random(
    GameState *game,
    int n);

/*
    For a copy of the game (AI simulations): give it a
    different random stream, so simulated random effects
    don't foresee the real ones. Depends only on the
    state, so it's deterministic too.
*/
void fork_game_random(
    GameState *copy);

/*
    A hash of everything that matters in the game state
    (players, hands, decks, board, graveyard, stack, turn,
    random state). Two machines playing the same game get
    the same value (multiplayer desync check, replay tests).
    Built from values and card names, never raw memory.
*/
uint32_t game_checksum(
    const GameState *game);

/*
    Add/copy a player into the specified player slot.
*/
void add_player_to_game(
    GameState *game,
    int player_index,
    const Player *player);


/*=========================================================
    Phases
=========================================================*/

/*
    Run a whole game: opening hands, mulligans, then turns
    until check_game_over() ends it. Controllers must be
    set.
*/
void play_game(
    GameState *game);

/*
    After start_game(): each player, the first player first,
    may mulligan up to MAX_MULLIGANS times (asking their
    controller's choose_mulligan), then puts one card per
    mulligan taken on the bottom of the deck
    (choose_bottom_card).
*/
void mulligan_phase(
    GameState *game);

/*
    One full turn for game->current_player.
*/
void play_turn(
    GameState *game);

/*
    Main phase: ask the player's controller which card to
    cast, cast it, repeat until the controller passes.
*/
void main_phase(
    GameState *game,
    int player_index);


/*
    Attack phase: ask the player's controller for attacks
    until it passes.
*/
void attack_phase(
    GameState *game,
    int player_index);

#endif
