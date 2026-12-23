#ifndef TURN_H
#define TURN_H

#include "rules.h"

/*=========================================================
    Turns
===========================================================

    Turn structure (rules only, no UI):

        begin_turn   -> EV_TURN_START
                        status ticks (status.h), deaths
                        reset attacks of the player's creatures
                        Mana Generation stores mana
        draw step    -> +1 mana (not on the player's first turn),
                        draw 1 (skipped if the hand is full or
                        the deck is empty)
                     -> turn_start effects (effects.h)
        set_phase(MAIN_1 / ATTACK / MAIN_2)
        end_turn     -> PHASE_END, Freeze / Flinch count down,
                        next player

    The decision loops for the phases are in game_state.c.
=========================================================*/

const char *phase_name(
    GamePhase phase);

/*
    Draw opening hands and set up the first turn.
*/
void start_game(
    GameState *game,
    int first_player);

/*
    Start game->current_player's turn and run the draw step.
    Leaves the game in PHASE_DRAW (call set_phase next).
*/
void begin_turn(
    GameState *game);

void set_phase(
    GameState *game,
    GamePhase phase);

/*
    End the current turn and pass it to the other player.
*/
void end_turn(
    GameState *game);

/*
    Check the win/lose conditions:
        - a player at 0 HP or less loses;
        - a player who is decked out with no cards in hand
          and none on their side of the board loses.
    If both lose at once, it is a draw (winner = -1).

    Emits EV_GAME_OVER once. Returns true if the game is
    over.
*/
/*
    The game ends now, outside the rules: a player left
    (GAME_END_FORFEIT, `winner` = the other player) or an
    online game went out of sync (GAME_END_DESYNC, winner
    -1). Emits EV_GAME_OVER; does nothing if the game is
    already over.
*/
void end_game_early(
    GameState *game,
    int winner,
    int cause);

/*
    `player` concedes: the other player wins now
    (GAME_END_CONCEDE). A controller asks for it with
    CHOICE_CONCEDE.
*/
void concede_game(
    GameState *game,
    int player);

bool check_game_over(
    GameState *game);

#endif
