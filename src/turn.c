#include "turn.h"
#include "player.h"
#include "status.h"
#include "effects.h"
#include "modifiers.h"


const char *phase_name(
    GamePhase phase)
{
    switch (phase)
    {
    case PHASE_DRAW:   return "Draw";
    case PHASE_MAIN_1: return "Main phase 1";
    case PHASE_ATTACK: return "Attack phase";
    case PHASE_MAIN_2: return "Main phase 2";
    case PHASE_END:    return "End of turn";
    default:           return "";
    }
}


void start_game(
    GameState *game,
    int first_player)
{
    if (game == NULL)
        return;

    game->first_player = first_player;
    game->current_player = first_player;
    game->phase = PHASE_NONE;
    game->round = 0;
    game->game_over = false;
    game->winner = -1;
    game->end_cause = GAME_END_RULES;

    for (int p = 0; p < PLAYER_COUNT; p++)
    {
        game->turns_taken[p] = 0;
        game->mulligans_taken[p] = 0;
        draw_cards(game, p, OPENING_HAND_SIZE);
    }
}


void set_phase(
    GameState *game,
    GamePhase phase)
{
    GameEvent event;

    if (game == NULL)
        return;

    game->phase = phase;

    event = make_event(EV_PHASE_START);
    event.player = game->current_player;
    event.amount = phase;

    emit_event(game, &event);
}


void begin_turn(
    GameState *game)
{
    GameEvent event;
    int player;

    if (game == NULL)
        return;

    player = game->current_player;

    if (player == game->first_player)
        game->round++;

    game->turns_taken[player]++;

    event = make_event(EV_TURN_START);
    event.player = player;
    event.amount = game->round;

    emit_event(game, &event);

    /*
        Statuses: Decay (every creature), then the current
        player's Poison / Burn / Regeneration, and their
        Invincibility / Parry counting down.
    */
    tick_statuses_turn_start(game, player);

    check_deaths(game);
    resolve_pending_effects(game);

    /*
        The player's artifact: its ability is usable again,
        and Usage counted in turns goes down (at 0 it is
        destroyed).
    */
    if (game->board.cards[player][ARTIFACT_SLOT].active)
    {
        CardInstance *artifact = &game->board.cards[player][ARTIFACT_SLOT];

        artifact->activated_this_turn = false;

        if (!artifact->card->usage_per_activation)
            use_artifact(game, player, 1);
    }

    /*
        The player's creatures can attack again: Multiple
        Attacks X = X attacks per round, on their own turn.

        Mana Generation stores mana for each of the owner's
        turns.
    */
    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        CardInstance *instance = &game->board.cards[player][slot];

        if (!instance->active)
            continue;

        instance->attacks_remaining = effective_attacks(game, instance);

        if (effective_mana_generation(game, instance) > 0)
        {
            instance->stored_mana += effective_mana_generation(game, instance);

            event = make_event(EV_MANA_STORED);
            event.player = player;
            event.target.side = player;
            event.target.slot = slot;
            event.card = instance->card;
            event.amount = effective_mana_generation(game, instance);

            emit_event(game, &event);
        }
    }

    check_deaths(game);
    resolve_pending_effects(game);

    /*
        "Each turn, before your draw" effects (the mancers
        conjure their spell, so a hand of 4 still gets it).
    */
    queue_before_draw_effects(game, player);
    resolve_pending_effects(game);

    /*
        Draw step. The player starts the game with
        PLAYER_STARTING_MANA, so the first turn gives no
        extra mana.
    */
    set_phase(game, PHASE_DRAW);

    if (game->turns_taken[player] > 1)
        change_mana(game, player, 1 + extra_mana_income(game, player));

    if (!draw_step_skipped(game, player))
    {
        game->in_draw_step = true;
        draw_cards(game, player, 1);
        game->in_draw_step = false;
    }

    /*
        "Each turn" effects (Call Kin, environments,
        Pyromancer, Leviathan Egg...) come after the draw
        step.
    */
    queue_turn_start_effects(game, player);
    resolve_pending_effects(game);

    check_game_over(game);
}


void end_turn(
    GameState *game)
{
    if (game == NULL)
        return;

    set_phase(game, PHASE_END);

    /*
        Freeze / Flinch count down at the end of their
        controller's turn.
    */
    tick_statuses_turn_end(game, game->current_player);

    check_deaths(game);
    resolve_pending_effects(game);
    check_game_over(game);

    /*
        GOD_HP or more at the end of your own turn: you win.
    */
    if (!game->game_over && game->players[game->current_player].hp >= GOD_HP)
    {
        GameEvent event;

        game->game_over = true;
        game->winner = game->current_player;

        event = make_event(EV_GAME_OVER);
        event.player = game->winner;
        event.amount = GAME_END_GODHOOD;
        game->end_cause = GAME_END_GODHOOD;

        emit_event(game, &event);
    }

    game->current_player = 1 - game->current_player;
    game->phase = PHASE_NONE;
}


static bool has_lost(
    const GameState *game,
    int player)
{
    const Player *p = &game->players[player];

    if (p->hp <= 0)
        return true;

    /*
        Decked out, empty hand, nothing on the board.
    */
    if (p->deck_position < DECK_SIZE &&
        p->deck.cards[p->deck_position] != NULL)
    {
        return false;
    }

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (p->hand[i] != NULL)
            return false;
    }

    for (int slot = 0; slot < BOARD_SLOTS; slot++)
    {
        if (game->board.cards[player][slot].active)
            return false;
    }

    return true;
}


bool check_game_over(
    GameState *game)
{
    bool lost[PLAYER_COUNT];
    GameEvent event;

    if (game == NULL)
        return false;

    if (game->game_over)
        return true;

    for (int p = 0; p < PLAYER_COUNT; p++)
        lost[p] = has_lost(game, p);

    if (!lost[PLAYER_ONE] && !lost[PLAYER_TWO])
        return false;

    game->game_over = true;

    if (lost[PLAYER_ONE] && lost[PLAYER_TWO])
        game->winner = -1;
    else
        game->winner = lost[PLAYER_ONE] ? PLAYER_TWO : PLAYER_ONE;

    game->end_cause = GAME_END_RULES;

    event = make_event(EV_GAME_OVER);
    event.player = game->winner;
    event.amount = GAME_END_RULES;

    emit_event(game, &event);

    return true;
}


void concede_game(
    GameState *game,
    int player)
{
    if (game == NULL || player < 0 || player >= PLAYER_COUNT)
        return;

    end_game_early(game, 1 - player, GAME_END_CONCEDE);
}


void end_game_early(
    GameState *game,
    int winner,
    int cause)
{
    GameEvent event;

    if (game == NULL || game->game_over)
        return;

    game->game_over = true;
    game->winner = winner;
    game->end_cause = cause;

    event = make_event(EV_GAME_OVER);
    event.player = winner;
    event.amount = cause;

    emit_event(game, &event);
}
