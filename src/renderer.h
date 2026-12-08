#ifndef RENDERER_H
#define RENDERER_H

#include "game_state.h"

/*=========================================================
    Renderer
===========================================================

    Draws the game by listening to events (events.h): the
    rules never draw anything themselves.

    `viewer` is the player whose hand is shown (the human,
    at the bottom of the board).
=========================================================*/

/*
    Pause after important log lines (attacks, damage,
    deaths, casts), in milliseconds.
*/
#define RENDER_EVENT_DELAY_MS 700
#define RENDER_ATTACK_DELAY_MS 1100   // attacker / target highlighted

void renderer_attach(
    GameState *game,
    int viewer);

void renderer_detach(
    GameState *game);

/*
    Redraw everything: board, cards, viewer's hand, player
    info.
*/
void render_full(
    GameState *game);

#endif
