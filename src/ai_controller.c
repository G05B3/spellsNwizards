#include "controller.h"
#include "turn.h"
#include "effects.h"
#include "modifiers.h"

#include <string.h>

/*=========================================================
    AI Controller (v2: greedy, with a turn plan)
===========================================================

    For every legal move, the AI plays it on a copy of the
    GameState (with no listeners, so nothing is drawn),
    scores the result with ai_evaluate(), and picks the
    move that improves the score the most. If no move
    improves on doing nothing, it passes.

    A cast in the main phase is judged together with the
    casts it makes possible in the same phase (turn plan:
    Blood Pact, then the creature it pays for), and in
    Main 1 the AI waits for Main 2 when casting after the
    attacks is clearly better.

    Tuning: the AI-vs-AI balance tool (make balance) shows
    the effect of changes; compare a change against the
    previous AI by playing the two against each other.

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
    An effect that keeps working while the creature is on
    the board (each turn, "whenever X"...) is worth this
    much, plus AI_OWN_ATK_SHARE of its ATK if it scales with
    its ATK (Thought Reaper).
*/
#define AI_ONGOING_WEIGHT       1.5
#define AI_OWN_ATK_SHARE        0.5

/*
    ATK of a creature that never attacks only matters when
    it counter-attacks.
*/
#define AI_NO_ATTACK_ATK_SHARE  0.4

/*
    A creature that becomes a better one once its ATK is
    high enough (Leviathan Egg): this share of the better
    creature's worth, times (progress)^2.
*/
#define AI_TRANSFORM_SHARE      0.8

/*
    Hand: a card that can't be played now (a spell with no
    target) is worth this share of a playable one. A full
    hand loses its next draw, worth AI_FULL_HAND_PENALTY of
    a card.
*/
#define AI_DEAD_CARD_SHARE      0.5
#define AI_FULL_HAND_PENALTY    0.6

/*
    Turn plan: a cast is judged by the board after it and
    after the best casts it allows in the same phase (e.g.
    Blood Pact, then the creature it pays for), up to this
    many more casts.
*/
#define AI_PLAN_STEPS           4

/*
    Invincibility on a creature the enemy could kill next
    turn: this share of the creature's worth.
*/
#define AI_INVINCIBLE_SHARE     0.6

/*
    Mana kept towards a card in hand that costs more than
    the AI has: worth this much more per point (on top of
    AI_MANA_WEIGHT). Tuned with AI-vs-AI games and the
    number of turns it passes with a creature it could cast.
*/
#define AI_SAVING_WEIGHT        1.0

/*
    ...but only while the player's HP is more than this
    many times the enemy's possible damage next turn.
*/
#define AI_SAVING_SAFETY        2

/*
    A player with no creatures takes the enemy's attacks
    directly: this share of that damage counts against them
    already. Without it, an empty board looked harmless and
    the AI would pass turns instead of casting creatures.
*/
#define AI_EXPOSED_SHARE        1.0

/*
    The AI's own HP (not the enemy's): each point under
    AI_LOW_HP is worth AI_LOW_HP_WEIGHT more, each point
    above it only AI_HIGH_HP_SHARE. With plenty of HP it
    pays life for tempo (Blood Pact into Lightning Bolt and
    Fireball on turn 1); near death it doesn't. Measured:
    Blood Pacts leaving the AI at 6 HP or less down by a
    third, win rates unchanged. Making the enemy's low HP
    worth more too changed nothing.
*/
#define AI_LOW_HP              10
#define AI_LOW_HP_WEIGHT        1.0
#define AI_HIGH_HP_SHARE        0.8

/*
    Simulation buffers. GameState is large (graveyard), so
    they are static rather than on the stack.

    Simulations nest: a simulated cast may resolve an effect
    that asks for a target, and the AI picks it by
    simulating each target (depth 1). Deeper than
    AI_SIM_DEPTH, targets are picked by a simple rule.
*/
#define AI_SIM_DEPTH 4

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
    How much damage the enemy's creatures could deal on
    their next turn (each attack at full ATK; frozen /
    flinched ones and those that never attack excluded).
*/
static int enemy_threat(
    const GameState *game,
    int side)
{
    int threat = 0;

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        const CardInstance *enemy = &game->board.cards[1 - side][slot];

        if (!enemy->active || enemy->healer ||
            enemy->current_status[STATUS_FREEZE] > 0 ||
            enemy->current_status[STATUS_FLINCH] > 0)
        {
            continue;
        }

        threat += enemy->atk * effective_attacks(game, enemy);
    }

    return threat;
}


static bool has_creatures(
    const GameState *game,
    int side)
{
    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        if (game->board.cards[side][slot].active)
            return true;
    }

    return false;
}


/*
    Rough worth of a creature's status counters (negative
    for harmful ones), estimated over the next few turns.
*/
static double status_value(
    const GameState *game,
    const CardInstance *instance,
    double worth)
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

    /*
        Invincibility is worth most on a creature the enemy
        could kill on their turn.
    */
    if (s[STATUS_INVINCIBILITY] > 0)
    {
        if (game != NULL && enemy_threat(game, instance->owner) >= instance->hp)
            value += 1.0 + AI_INVINCIBLE_SHARE * worth;
        else
            value += 1.0 + AI_HP_WEIGHT * 0.25 * instance->hp;
    }

    value += 2.0 * s[STATUS_PARRY];

    return value;
}


static bool ongoing_trigger(
    EffectTrigger trigger)
{
    switch (trigger)
    {
    case TRIGGER_TURN_START:
    case TRIGGER_ANY_DEATH:
    case TRIGGER_CREATURE_ENTERS:
    case TRIGGER_ON_KILL:
    case TRIGGER_ATK_GAINED:
    case TRIGGER_HP_GAINED:
    case TRIGGER_STATUS_GAINED:
    case TRIGGER_CARD_DISCARDED:
    case TRIGGER_CARD_DRAWN:
    case TRIGGER_BEFORE_DRAW:
        return true;

    default:
        return false;
    }
}


/*
    Worth of a creature card as it would enter (Leviathan
    Egg's Leviathan): stats and abilities only.
*/
static double card_value(
    const Card *card)
{
    double value = AI_ATK_WEIGHT * card->atk + AI_HP_WEIGHT * card->hp;

    if (card->multiple_attacks > 1)
        value += AI_ATK_WEIGHT * card->atk * (card->multiple_attacks - 1) * 0.5;

    return value;
}


/*
    "Itself becomes X if its ATK is N+" (each turn): part of
    X's worth, growing with the ATK it has towards N.
*/
static double transform_value(
    const GameState *game,
    const CardInstance *instance,
    const Effect *effect)
{
    const Card *into;
    double progress;

    if (game == NULL || game->card_db == NULL ||
        effect->condition.kind != MEASURE_OWN_ATK ||
        effect->condition.min <= 0 || effect->card_name[0] == '\0')
    {
        return 0.0;
    }

    into = find_card_by_name(game->card_db, effect->card_name);

    if (into == NULL)
        return 0.0;

    progress = (double)instance->atk / effect->condition.min;

    if (progress > 1.0)
        progress = 1.0;

    return AI_TRANSFORM_SHARE * progress * progress * card_value(into);
}


static double creature_value(
    const GameState *game,
    const CardInstance *instance)
{
    double value = 0.0;
    int extra_attacks;

    if (instance->multiple_attacks > 0)
        value += AI_ATK_WEIGHT * instance->atk;
    else
        value += AI_NO_ATTACK_ATK_SHARE * AI_ATK_WEIGHT * instance->atk;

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

    value += status_value(game, instance, value);

    if (instance->card != NULL)
    {
        for (int i = 0; i < instance->card->effect_count; i++)
        {
            const Effect *effect = &instance->card->effects[i];

            if (effect->trigger == TRIGGER_ON_DEATH)
                value += AI_DEATH_EFFECT_WEIGHT;
            else if (effect->trigger == TRIGGER_TURN_START &&
                     effect->id == EFFECT_TRANSFORM &&
                     effect->condition.kind == MEASURE_OWN_ATK)
                value += transform_value(game, instance, effect);
            else if (ongoing_trigger(effect->trigger))
            {
                value += AI_ONGOING_WEIGHT;

                if (effect->per.kind == MEASURE_OWN_ATK)
                    value += AI_OWN_ATK_SHARE * AI_ATK_WEIGHT * instance->atk;
            }
        }
    }

    /*
        A creature is never worth less than nothing.
    */
    return value > 0.0 ? value : 0.0;
}


/*
    Can the card do anything if it were cast now (mana
    aside)? Spells with no legal target can't. Counter is
    a response card, so it always counts as playable.
*/
static bool playable_card(
    const GameState *game,
    int side,
    const Card *card)
{
    if (card->card_type != CARD_SPELL)
        return true;

    for (int i = 0; i < card->effect_count; i++)
    {
        if (card->effects[i].id == EFFECT_COUNTER)
            return true;
    }

    return spell_has_targets(game, side, card);
}


static double hand_value(
    const GameState *game,
    int side)
{
    const Player *p = &game->players[side];
    double value = 0.0;
    int count = 0;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (p->hand[i] == NULL)
            continue;

        count++;

        if (playable_card(game, side, p->hand[i]))
            value += AI_HAND_WEIGHT;
        else
            value += AI_HAND_WEIGHT * AI_DEAD_CARD_SHARE;
    }

    if (count >= MAX_HAND_SIZE)
        value -= AI_HAND_WEIGHT * AI_FULL_HAND_PENALTY;

    return value;
}


/*
    Saving up: mana towards the dearest playable card in
    hand that can't be paid for yet is worth more, so the AI doesn't
    spend every point on small cards and never reach its
    big ones (Kraken, Sea King).
*/
static double saving_value(
    const GameState *game,
    int side)
{
    const Player *p = &game->players[side];
    int goal = 0;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        int cost;

        if (p->hand[i] == NULL || !playable_card(game, side, p->hand[i]))
            continue;

        cost = effective_cost(game, side, p->hand[i]);

        if (cost > p->mana && cost > goal)
            goal = cost;
    }

    if (goal == 0)
        return 0.0;

    /*
        Only when it's safe: with creatures on the board
        and no real threat to the player's HP. Otherwise
        the AI would sit on its mana while being beaten.
    */
    if (!has_creatures(game, side) ||
        AI_SAVING_SAFETY * enemy_threat(game, side) >= p->hp)
    {
        return 0.0;
    }

    return AI_SAVING_WEIGHT * (p->mana < goal ? p->mana : goal);
}


static double side_value(
    const GameState *game,
    int side,
    bool own)
{
    double value = 0.0;
    const Player *p = &game->players[side];

    if (!own)
        value += AI_PLAYER_HP_WEIGHT * p->hp;
    else if (p->hp > AI_LOW_HP)
        value += AI_PLAYER_HP_WEIGHT * (AI_LOW_HP + AI_HIGH_HP_SHARE * (p->hp - AI_LOW_HP));
    else
        value += AI_PLAYER_HP_WEIGHT * p->hp - AI_LOW_HP_WEIGHT * (AI_LOW_HP - p->hp);
    value += AI_MANA_WEIGHT * (p->mana < AI_MANA_VALUE_CAP ? p->mana : AI_MANA_VALUE_CAP);
    value += hand_value(game, side);

    value += saving_value(game, side);

    /*
        No creatures: the enemy's attacks hit the player
        directly next turn.
    */
    if (!has_creatures(game, side))
        value -= AI_EXPOSED_SHARE * AI_PLAYER_HP_WEIGHT * enemy_threat(game, side);

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        const CardInstance *instance = &game->board.cards[side][slot];

        if (instance->active)
            value += creature_value(game, instance);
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

    return side_value(game, player, true) -
           AI_AGGRESSION * side_value(game, enemy, false);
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

    /*
        Its own random numbers: a simulated random discard or
        summon must not show the AI the real outcome.
    */
    fork_game_random(sim);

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


/*
    Turn plan: on a simulated game where a card was just
    cast, keep casting whichever card helps most (one step
    ahead each time) until none does, and score the result.
    Environments and artifacts are left out (they are judged
    over a turn, see score_next_turn).
*/
static double plan_rest_of_phase(
    GameState *plan,
    int player)
{
    for (int step = 0; step < AI_PLAN_STEPS && !plan->game_over; step++)
    {
        double base = ai_evaluate(plan, player);
        double best_gain = AI_MIN_GAIN;
        int best = -1;

        for (int i = 0; i < MAX_HAND_SIZE; i++)
        {
            GameState *sim;
            double gain;

            if (can_cast(plan, player, i) != ACTION_OK ||
                works_over_time(plan->players[player].hand[i]))
            {
                continue;
            }

            if ((sim = begin_simulation(plan)) == NULL)
                break;

            if (cast_card(sim, player, i) == ACTION_OK)
            {
                check_game_over(sim);
                gain = ai_evaluate(sim, player) - base;

                if (gain > best_gain)
                {
                    best_gain = gain;
                    best = i;
                }
            }

            end_simulation();
        }

        if (best < 0 || cast_card(plan, player, best) != ACTION_OK)
            break;

        check_game_over(plan);
    }

    return ai_evaluate(plan, player);
}

/*
    Main 1 vs Main 2: compare casting the planned cards now
    and then attacking, with attacking first and casting
    them in Main 2. True if waiting is clearly better
    (sacrifice spells after the creatures have attacked,
    removal once combat has weakened a target...).
*/
static bool better_after_attacks(
    GameState *game,
    int player)
{
    GameState *sim;
    double now, later;

    if ((sim = begin_simulation(game)) == NULL)
        return false;

    plan_rest_of_phase(sim, player);

    if (!sim->game_over)
    {
        set_phase(sim, PHASE_ATTACK);
        attack_phase(sim, player);
        check_game_over(sim);
    }

    now = ai_evaluate(sim, player);
    end_simulation();

    if ((sim = begin_simulation(game)) == NULL)
        return false;

    set_phase(sim, PHASE_ATTACK);
    attack_phase(sim, player);
    check_game_over(sim);

    if (!sim->game_over)
    {
        set_phase(sim, PHASE_MAIN_2);
        plan_rest_of_phase(sim, player);
    }

    later = ai_evaluate(sim, player);
    end_simulation();

    return later > now + AI_MIN_GAIN;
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

        /*
            Only for the real decision: plans inside a
            simulation would multiply the work.
        */
        if (sim_depth == 1)
            gain = plan_rest_of_phase(sim, player) - base;
        else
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

    if (best >= 0 && sim_depth == 0 && game->phase == PHASE_MAIN_1 &&
        better_after_attacks(game, player))
    {
        return CHOICE_PASS;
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


/*=========================================================
    Mulligan
=========================================================*/

/*
    A hand is kept when it has a creature the AI can cast
    by its second turn (cost <= 2); after a mulligan, any
    creature costing up to 3 will do (a third hand would be
    smaller still).
*/
#define AI_MULLIGAN_CHEAP_COST 2

static int ai_choose_mulligan(
    Controller *self,
    GameState *game,
    int player,
    int taken)
{
    const Player *p = &game->players[player];
    int limit = AI_MULLIGAN_CHEAP_COST + taken;

    (void)self;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (p->hand[i] != NULL && p->hand[i]->card_type == CARD_CREATURE &&
            effective_cost(game, player, p->hand[i]) <= limit)
        {
            return 0;
        }
    }

    return 1;
}


/*
    The dearest card goes to the bottom; at equal cost, a
    card other than a creature.
*/
static int ai_choose_bottom_card(
    Controller *self,
    GameState *game,
    int player,
    int left)
{
    const Player *p = &game->players[player];
    int best = -1;
    int best_score = 0;

    (void)self;
    (void)left;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        int score;

        if (p->hand[i] == NULL)
            continue;

        score = 2 * effective_cost(game, player, p->hand[i]) +
                (p->hand[i]->card_type != CARD_CREATURE);

        if (best < 0 || score > best_score)
        {
            best = i;
            best_score = score;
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
    controller.choose_mulligan = ai_choose_mulligan;
    controller.choose_bottom_card = ai_choose_bottom_card;
    controller.data = NULL;

    return controller;
}
