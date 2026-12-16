#ifndef MENU_H
#define MENU_H

#include "cards.h"
#include "game_state.h"
#include "game_stats.h"

/*=========================================================
    Title screen and menus
===========================================================

    Full-screen UI outside a game: the title menu, the
    rules pages (assets/rules.txt) and the card browser.
    Keyboard (W/S or arrows, A/D, Enter, Esc) and mouse
    (hover, left click). Like the rest of the UI, these
    draw to stdout and read keys through platform.h, so they
    work in the terminal and in the window.
=========================================================*/

#define RULES_FILE "assets/rules.txt"

/*
    The title screen: logo, `subtitle` (may be NULL) and a
    vertical menu. Returns the chosen item's index, or -1
    for Esc.
*/
int title_menu(
    const char *subtitle,
    const char *const *items,
    int item_count);

/*
    The rules, one page at a time (A/D or arrows, Esc to
    go back). Pages come from RULES_FILE: a line starting
    with "# " begins a page and is its title; paragraphs are
    wrapped to fit, long pages continue on the next page.
*/
void show_rules(void);

/*
    Browse every card in the database with its full rules
    text (A/D or arrows, Esc to go back).
*/
void card_browser(
    const CardDatabase *db);

/*
    Change the player's name (settings.h): a text field,
    Enter saves, Esc cancels.
*/
void edit_player_name(void);

/*
    After a game: VICTORY / DEFEAT / DRAW for `viewer`, how
    the game ended, both players' stats, and what to do
    next (A/D or arrows + Enter, or a click; Esc = title).
*/
typedef enum
{
    END_PLAY_AGAIN = 0,     // same decks
    END_NEW_DECKS,          // back to deck selection
    END_TITLE
} EndChoice;

EndChoice end_screen(
    const GameState *game,
    const GameStats *stats,
    int viewer);

#endif
