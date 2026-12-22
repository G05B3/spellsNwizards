#include "game_state.h"
#include "controller.h"
#include "rules.h"
#include "turn.h"

#include <string.h>


/*
    A non-interactive controller (AI) that keeps choosing
    illegal actions is stopped after this many failures, so
    a buggy AI cannot hang the game.
*/
#define MAX_FAILED_ACTIONS 16


/*=========================================================
    Initialization
=========================================================*/

void init_game_state(
    GameState *game)
{
    init_game_state_with_players(game, "", "");
}


void init_game_state_with_players(
    GameState *game,
    const char *player_one_name,
    const char *player_two_name)
{
    if (game == NULL)
        return;

    memset(
        game,
        0,
        sizeof(GameState));

    init_player(
        &game->players[PLAYER_ONE],
        player_one_name);

    init_player(
        &game->players[PLAYER_TWO],
        player_two_name);

    init_board_state(
        &game->board);

    game->winner = -1;
}


void add_player_to_game(
    GameState *game,
    int player_index,
    const Player *player)
{
    if (game == NULL ||
        player == NULL ||
        player_index < 0 ||
        player_index >= PLAYER_COUNT)
    {
        return;
    }

    game->players[player_index] = *player;
}


/*=========================================================
    Phases
=========================================================*/

static int too_many_failures(
    const Controller *controller,
    int failures)
{
    return !controller->interactive &&
           failures >= MAX_FAILED_ACTIONS;
}


void main_phase(
    GameState *game,
    int player_index)
{
    Controller *controller;
    int failures = 0;

    if (game == NULL ||
        player_index < 0 ||
        player_index >= PLAYER_COUNT)
    {
        return;
    }

    controller = game->controllers[player_index];

    if (controller == NULL)
        return;

    while (!game->game_over &&
           !too_many_failures(controller, failures))
    {
        int choice = controller->choose_card_to_cast(
            controller, game, player_index);

        if (choice == CHOICE_PASS)
            break;

        if (choice == CHOICE_ACTIVATE)
        {
            if (activate_artifact(game, player_index) != ACTION_OK)
                failures++;

            check_game_over(game);
            continue;
        }

        if (choice < 0)
        {
            failures++;
            continue;
        }

        if (cast_card(game, player_index, choice) != ACTION_OK)
            failures++;

        check_game_over(game);
    }
}


void attack_phase(
    GameState *game,
    int player_index)
{
    Controller *controller;
    int failures = 0;

    if (game == NULL ||
        player_index < 0 ||
        player_index >= PLAYER_COUNT)
    {
        return;
    }

    controller = game->controllers[player_index];

    if (controller == NULL)
        return;

    while (!game->game_over &&
           !too_many_failures(controller, failures))
    {
        SlotRef attacker;
        Target target;

        int choice = controller->choose_attack(
            controller, game, player_index, &attacker, &target);

        if (choice == CHOICE_PASS)
            break;

        if (choice < 0)
        {
            failures++;
            continue;
        }

        if (attack(game, attacker, target) != ACTION_OK)
            failures++;

        check_game_over(game);
    }
}


void play_turn(
    GameState *game)
{
    int player;

    if (game == NULL || game->game_over)
        return;

    player = game->current_player;

    begin_turn(game);

    if (!game->game_over)
    {
        set_phase(game, PHASE_MAIN_1);
        main_phase(game, player);
    }

    if (!game->game_over)
    {
        set_phase(game, PHASE_ATTACK);
        attack_phase(game, player);
    }

    if (!game->game_over)
    {
        set_phase(game, PHASE_MAIN_2);
        main_phase(game, player);
    }

    if (!game->game_over)
        end_turn(game);
}


/*
    No choose_bottom_card: the dearest card goes.
*/
static int dearest_card(
    const GameState *game,
    int player)
{
    int best = -1;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        const Card *card = game->players[player].hand[i];

        if (card != NULL &&
            (best < 0 || card->cost > game->players[player].hand[best]->cost))
        {
            best = i;
        }
    }

    return best;
}


void mulligan_phase(
    GameState *game)
{
    if (game == NULL)
        return;

    for (int n = 0; n < PLAYER_COUNT; n++)
    {
        int player = (game->first_player + n) % PLAYER_COUNT;
        Controller *controller = game->controllers[player];

        if (controller == NULL || controller->choose_mulligan == NULL)
            continue;

        while (game->mulligans_taken[player] < MAX_MULLIGANS &&
               controller->choose_mulligan(
                   controller, game, player, game->mulligans_taken[player]))
        {
            mulligan(game, player);
        }

        for (int left = game->mulligans_taken[player]; left > 0; left--)
        {
            int index = controller->choose_bottom_card != NULL
                ? controller->choose_bottom_card(controller, game, player, left)
                : -1;

            if (index < 0 || index >= MAX_HAND_SIZE ||
                game->players[player].hand[index] == NULL)
            {
                index = dearest_card(game, player);
            }

            if (!put_on_bottom(game, player, index))
                break;
        }
    }
}


void play_game(
    GameState *game)
{
    if (game == NULL)
        return;

    /*
        Open question: who goes first. For now player one.
    */
    start_game(game, PLAYER_ONE);
    mulligan_phase(game);

    while (!game->game_over)
        play_turn(game);
}
