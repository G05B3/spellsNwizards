#include "controller.h"
#include "turn.h"
#include "effects.h"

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
    Stall breaker: after this many rounds in which no player
    took damage and no creature left the board, the AI takes
    its best attack even if it is a losing trade.
*/
#define AI_STALL_ROUNDS         6

#define AI_HAND_WEIGHT          0.8

/*
    Mana is worth AI_MANA_WEIGHT a point only up to this
    much: more than any card costs is never spent, so a big
    bank shouldn't stop the AI from casting.
*/
#define AI_MANA_VALUE_CAP      10

/*
    An on-death effect (a hatching egg, a summon) is worth
    something even while its creature is dying.
*/
#define AI_DEATH_EFFECT_WEIGHT  1.5
#define AI_ARTIFACT_WEIGHT      1.0

/*
    Simulation buffers. GameState is large (graveyard), so
    they are static rather than on the stack.

    Simulations nest: a simulated cast may resolve an effect
    that asks for a target, and the AI picks it by
    simulating each target (depth 1). Deeper than
    AI_SIM_DEPTH, targets are picked by a simple rule.
*/
#define AI_SIM_DEPTH 3

static GameState simulations[AI_SIM_DEPTH];
static int sim_depth = 0;

/*
    Inside a simulation, both players are played by the AI
    (so the human is never asked anything).
*/
static Controller sim_controller;
static bool sim_controller_ready = false;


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

    if (instance->card != NULL)
    {
        for (int i = 0; i < instance->card->effect_count; i++)
        {
            if (instance->card->effects[i].trigger == TRIGGER_ON_DEATH)
                value += AI_DEATH_EFFECT_WEIGHT;
        }
    }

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
    value += AI_MANA_WEIGHT * (p->mana < AI_MANA_VALUE_CAP ? p->mana : AI_MANA_VALUE_CAP);

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (p->hand[i] != NULL)
            value += AI_HAND_WEIGHT;
    }

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        const CardInstance *instance = &game->board.cards[side][slot];

        if (instance->active)
            value += creature_value(instance);
    }

    /*
        Artifacts: a rough value for their effects (passive
        effects don't show up in a one-move simulation),
        more with more Usage left. Environments affect both
        sides, so they are only valued by what they do.
    */
    if (game->board.cards[side][ARTIFACT_SLOT].active)
    {
        const CardInstance *artifact = &game->board.cards[side][ARTIFACT_SLOT];
        int usage = artifact->card->usage > 0 ? artifact->usage : 6;

        value += AI_ARTIFACT_WEIGHT * (1.0 + 0.5 * (usage < 6 ? usage : 6));
    }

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
    nothing is drawn, and the AI decides for both players.
    Every begin_simulation() must be paired with
    end_simulation(). NULL when nested too deep.
*/
static GameState *begin_simulation(
    const GameState *game)
{
    GameState *sim;

    if (sim_depth >= AI_SIM_DEPTH)
        return NULL;

    if (!sim_controller_ready)
    {
        sim_controller = ai_controller();
        sim_controller_ready = true;
    }

    sim = &simulations[sim_depth++];

    memcpy(sim, game, sizeof(GameState));

    sim->listener_count = 0;
    sim->controllers[PLAYER_ONE] = &sim_controller;
    sim->controllers[PLAYER_TWO] = &sim_controller;

    return sim;
}


static void end_simulation(void)
{
    if (sim_depth > 0)
        sim_depth--;
}


/*=========================================================
    Main Phase
=========================================================*/

/*
    Play a simulated game forward to the start of the
    player's next turn (the turn starts have no decisions:
    status ticks, income, turn effects), then score it.
    Environments and artifacts work over time, so a cast is
    judged by this rather than by the board right after it.
*/
static double score_next_turn(
    GameState *sim,
    int player)
{
    for (int i = 0; i < 2 && !sim->game_over; i++)
    {
        end_turn(sim);

        if (!check_game_over(sim))
            begin_turn(sim);
    }

    check_game_over(sim);

    return ai_evaluate(sim, player);
}


static bool works_over_time(
    const Card *card)
{
    return card->card_type == CARD_ENVIRONMENT ||
           card->card_type == CARD_ARTIFACT;
}

static int ai_choose_card_to_cast(
    Controller *self,
    GameState *game,
    int player)
{
    double base = ai_evaluate(game, player);
    double base_next_turn = 0.0;
    bool have_base_next_turn = false;
    double best_gain = AI_MIN_GAIN;
    int best = CHOICE_PASS;

    (void)self;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        GameState *sim;
        double gain;

        if (can_cast(game, player, i) != ACTION_OK)
            continue;

        if (works_over_time(game->players[player].hand[i]))
        {
            /*
                Compare next turn with and without it.
            */
            if (!have_base_next_turn)
            {
                if ((sim = begin_simulation(game)) == NULL)
                    continue;

                base_next_turn = score_next_turn(sim, player);
                have_base_next_turn = true;
                end_simulation();
            }

            if ((sim = begin_simulation(game)) == NULL)
                continue;

            if (cast_card(sim, player, i) != ACTION_OK)
            {
                end_simulation();
                continue;
            }

            gain = score_next_turn(sim, player) - base_next_turn;
            end_simulation();

            if (gain > best_gain)
            {
                best_gain = gain;
                best = i;
            }

            continue;
        }

        if ((sim = begin_simulation(game)) == NULL)
            return CHOICE_PASS;

        if (cast_card(sim, player, i) != ACTION_OK)
        {
            end_simulation();
            continue;
        }

        check_game_over(sim);

        gain = ai_evaluate(sim, player) - base;

        end_simulation();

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

    /*
        Activating the artifact is one more possible move.
    */
    if (can_activate(game, player) == ACTION_OK)
    {
        GameState *sim = begin_simulation(game);

        if (sim != NULL)
        {
            double gain;

            activate_artifact(sim, player);
            check_game_over(sim);

            gain = ai_evaluate(sim, player) - base;

            end_simulation();

            if (gain > best_gain)
                best = CHOICE_ACTIVATE;
        }
    }

    return best;
}


/*=========================================================
    Responses (the casting stack)
=========================================================*/

/*
    Compare resolving the stack as it is with resolving it
    after each possible response, and respond if one is
    clearly better. Only in the real game: inside a
    simulation the AI never responds (keeps simulations
    cheap; the AI doesn't predict responses to its casts).
*/
static int ai_choose_response(
    Controller *self,
    GameState *game,
    int player)
{
    GameState *sim;
    double base;
    double best_gain = AI_MIN_GAIN;
    int best = CHOICE_PASS;

    (void)self;

    if (sim_depth > 0)
        return CHOICE_PASS;

    if ((sim = begin_simulation(game)) == NULL)
        return CHOICE_PASS;

    resolve_stack(sim);
    check_game_over(sim);
    base = ai_evaluate(sim, player);
    end_simulation();

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        double gain;

        if (can_cast(game, player, i) != ACTION_OK)
            continue;

        if ((sim = begin_simulation(game)) == NULL)
            break;

        if (cast_response(sim, player, i) != ACTION_OK)
        {
            end_simulation();
            continue;
        }

        resolve_stack(sim);
        check_game_over(sim);

        gain = ai_evaluate(sim, player) - base;

        end_simulation();

        if (gain > best_gain)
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
    bool stalled = game->round - game->last_progress_round >= AI_STALL_ROUNDS;
    double best_gain = stalled ? -1e9 : AI_MIN_GAIN;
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

            if (sim == NULL)
                return CHOICE_PASS;

            if (attack(sim, from, targets[t]) != ACTION_OK)
            {
                end_simulation();
                continue;
            }

            check_game_over(sim);

            gain = ai_evaluate(sim, player) - base;

            end_simulation();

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

/*
    Without simulating: harmful effects go to an enemy
    creature, helpful ones to an ally.
*/
static int quick_target(
    int player,
    const Target *options,
    int count,
    const PendingEffect *pending)
{
    const Effect *effect = pending_effect(pending);
    bool harmful = false;

    if (effect != NULL)
    {
        harmful = effect->id == EFFECT_DAMAGE ||
                  (effect->id == EFFECT_INFLICT &&
                   effect->status != STATUS_INVINCIBILITY &&
                   effect->status != STATUS_PARRY &&
                   effect->status != STATUS_REGENERATION) ||
                  (effect->id == EFFECT_BUFF_RACE &&
                   effect->atk + effect->hp < 0);
    }

    for (int i = 0; i < count; i++)
    {
        if ((options[i].side != player) == harmful)
            return i;
    }

    return 0;
}


/*
    Try every target on a copy of the game and keep the best
    result (there is always a pick, even if all are bad).
*/
static int ai_choose_target(
    Controller *self,
    GameState *game,
    int player,
    const Target *options,
    int count,
    const PendingEffect *pending)
{
    double best_score = 0.0;
    int best = -1;

    (void)self;

    if (count <= 0)
        return CHOICE_CANCEL;

    for (int t = 0; t < count; t++)
    {
        GameState *sim = begin_simulation(game);
        double score;

        if (sim == NULL)
            return quick_target(player, options, count, pending);

        apply_effect(sim, pending, &options[t]);
        resolve_pending_effects(sim);
        check_game_over(sim);

        score = ai_evaluate(sim, player);

        end_simulation();

        if (best < 0 || score > best_score)
        {
            best_score = score;
            best = t;
        }
    }

    return best;
}


Controller ai_controller(void)
{
    Controller controller;

    controller.name = "AI";
    controller.interactive = false;
    controller.choose_card_to_cast = ai_choose_card_to_cast;
    controller.choose_attack = ai_choose_attack;
    controller.choose_target = ai_choose_target;
    controller.choose_response = ai_choose_response;
    controller.data = NULL;

    return controller;
}
