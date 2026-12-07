#include "controller.h"
#include "turn.h"

#include <string.h>

/*=========================================================
    AI Controller (v1: greedy, one move ahead)
===========================================================

    For every legal move, the AI plays it on a copy of the
    GameState (with no listeners, so nothing is drawn),
    scores the result with ai_evaluate(), and picks the
    move that improves the score the most. If no move
    improves on doing nothing, it passes.

    Because moves are simulated with the real rules, new
    mechanics (statuses, effects...) are taken into account
    automatically, as long as ai_evaluate() values their
    results.

    The AI must never call UI code.
=========================================================*/


/*
    Minimum improvement for a move to be worth making.
    Keeps the AI from making even trades / pointless moves.
*/
#define AI_MIN_GAIN 0.25

/*
    Scoring weights.
*/
#define AI_WIN_SCORE        10000.0
#define AI_PLAYER_HP_WEIGHT     1.0
#define AI_MANA_WEIGHT          0.5
#define AI_ATK_WEIGHT           1.5
#define AI_HP_WEIGHT            1.0
#define AI_ABILITY_WEIGHT       1.0

/*
    The enemy's losses count a bit more than the AI's own:
    an even trade (both sides lose the same value) is then a
    small gain, so the AI keeps attacking instead of
    stalling. Bad trades are still avoided.
*/
#define AI_AGGRESSION           1.2

/*
    Simulation buffer. GameState is large (graveyard), so it
    is static rather than on the stack.

    Phase 5: effects that ask a controller for a target
    during a simulated cast must not start another
    simulation in this same buffer (use a stack of buffers,
    or a depth limit).
*/
static GameState simulation;


/*=========================================================
    Evaluation
=========================================================*/

/*
    Rough worth of a creature's status counters (negative
    for harmful ones), estimated over the next few turns.
*/
static double status_value(
    const CardInstance *instance)
{
    const int *s = instance->current_status;
    double value = 0.0;

    /* Harmful */
    value -= (AI_ATK_WEIGHT + AI_HP_WEIGHT) * s[STATUS_POISON];
    value -= AI_HP_WEIGHT * s[STATUS_BURN];
    value -= AI_HP_WEIGHT * 4.0 * s[STATUS_DECAY];   /* ticks on both turns */

    if (s[STATUS_FREEZE] > 0)
        value -= AI_ATK_WEIGHT * instance->atk;      /* skips its next attacks */

    if (s[STATUS_FLINCH] > 0)
        value -= AI_ATK_WEIGHT * instance->atk * 0.7;

    /*
        Blight: 3 counters destroy it, so 2 is very bad.
    */
    if (s[STATUS_BLIGHT] >= 2)
        value -= AI_HP_WEIGHT * instance->hp + AI_ATK_WEIGHT * instance->atk;
    else if (s[STATUS_BLIGHT] == 1)
        value -= 2.0;

    /* Helpful */
    value += AI_HP_WEIGHT * 0.8 * s[STATUS_REGENERATION];

    if (s[STATUS_INVINCIBILITY] > 0)
        value += 2.0 + AI_HP_WEIGHT * 0.5 * instance->hp;

    value += 2.0 * s[STATUS_PARRY];

    return value;
}


static double creature_value(
    const CardInstance *instance)
{
    double value = 0.0;
    int extra_attacks;

    value += AI_ATK_WEIGHT * instance->atk;
    value += AI_HP_WEIGHT * instance->hp;

    /*
        Each extra attack per round is worth roughly another
        copy of its ATK.
    */
    extra_attacks = instance->multiple_attacks - 1;

    if (extra_attacks > 0)
        value += AI_ATK_WEIGHT * instance->atk * extra_attacks * 0.5;

    if (instance->first_strike) value += AI_ABILITY_WEIGHT;
    if (instance->guardian)     value += AI_ABILITY_WEIGHT;
    if (instance->healer)       value += AI_ABILITY_WEIGHT;
    if (instance->vampirism)    value += AI_ABILITY_WEIGHT;
    if (instance->mana_harvest) value += AI_ABILITY_WEIGHT;

    value += AI_ABILITY_WEIGHT * instance->berserk;
    value += 2.0 * AI_ABILITY_WEIGHT * instance->mana_generation;
    value += AI_MANA_WEIGHT * instance->stored_mana;

    for (int i = ATTACK_NONE + 1; i < ATTACK_TYPE_COUNT; i++)
    {
        if (instance->attack_immunity[i])
            value += 1.5 * AI_ABILITY_WEIGHT;
    }

    value += status_value(instance);

    /*
        A creature is never worth less than nothing.
    */
    return value > 0.0 ? value : 0.0;
}


static double side_value(
    const GameState *game,
    int side)
{
    double value = 0.0;
    const Player *p = &game->players[side];

    value += AI_PLAYER_HP_WEIGHT * p->hp;
    value += AI_MANA_WEIGHT * p->mana;

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        const CardInstance *instance = &game->board.cards[side][slot];

        if (instance->active)
            value += creature_value(instance);
    }

    /*
        Phase 6: value artifacts (and the environment) by
        their effects.
    */

    return value;
}


double ai_evaluate(
    const GameState *game,
    int player)
{
    int enemy = 1 - player;

    if (game->game_over)
    {
        if (game->winner == player)
            return AI_WIN_SCORE;

        if (game->winner == enemy)
            return -AI_WIN_SCORE;

        return 0.0;
    }

    return side_value(game, player) -
           AI_AGGRESSION * side_value(game, enemy);
}


/*
    Copy the game for a "what if" move: no listeners, so
    nothing is drawn and no triggers fire twice.
*/
static GameState *begin_simulation(
    const GameState *game)
{
    memcpy(&simulation, game, sizeof(GameState));

    simulation.listener_count = 0;

    return &simulation;
}


/*=========================================================
    Main Phase
=========================================================*/

static int ai_choose_card_to_cast(
    Controller *self,
    GameState *game,
    int player)
{
    double base = ai_evaluate(game, player);
    double best_gain = AI_MIN_GAIN;
    int best = CHOICE_PASS;

    (void)self;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        GameState *sim;
        double gain;

        if (can_cast(game, player, i) != ACTION_OK)
            continue;

        sim = begin_simulation(game);

        if (cast_card(sim, player, i) != ACTION_OK)
            continue;

        check_game_over(sim);

        gain = ai_evaluate(sim, player) - base;

        /*
            Ties go to the more expensive card.
        */
        if (gain > best_gain ||
            (best >= 0 && gain == best_gain &&
             game->players[player].hand[i]->cost >
             game->players[player].hand[best]->cost))
        {
            best_gain = gain;
            best = i;
        }
    }

    return best;
}


/*=========================================================
    Attack Phase
=========================================================*/

static int ai_choose_attack(
    Controller *self,
    GameState *game,
    int player,
    SlotRef *attacker,
    Target *target)
{
    double base = ai_evaluate(game, player);
    double best_gain = AI_MIN_GAIN;
    int found = 0;

    (void)self;

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        SlotRef from;
        Target targets[MAX_TARGETS];
        int count;

        from.side = player;
        from.slot = slot;

        count = find_attack_targets(game, from, targets, MAX_TARGETS);

        for (int t = 0; t < count; t++)
        {
            GameState *sim = begin_simulation(game);
            double gain;

            if (attack(sim, from, targets[t]) != ACTION_OK)
                continue;

            check_game_over(sim);

            gain = ai_evaluate(sim, player) - base;

            if (gain > best_gain)
            {
                best_gain = gain;
                *attacker = from;
                *target = targets[t];
                found = 1;
            }
        }
    }

    return found ? 1 : CHOICE_PASS;
}


/*=========================================================
    Targets
=========================================================*/

static int ai_choose_target(
    Controller *self,
    GameState *game,
    int player,
    const Target *options,
    int count)
{
    (void)self;
    (void)game;
    (void)player;
    (void)options;

    /*
        Phase 5: simulate each target with the effect being
        resolved, like attacks.
    */
    return count > 0 ? 0 : CHOICE_CANCEL;
}


Controller ai_controller(void)
{
    Controller controller;

    controller.name = "AI";
    controller.interactive = false;
    controller.choose_card_to_cast = ai_choose_card_to_cast;
    controller.choose_attack = ai_choose_attack;
    controller.choose_target = ai_choose_target;
    controller.data = NULL;

    return controller;
}
