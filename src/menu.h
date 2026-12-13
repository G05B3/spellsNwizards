#ifndef MENU_H
#define MENU_H

#include "cards.h"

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

#endif
