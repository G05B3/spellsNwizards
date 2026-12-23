#ifndef BOARD_ART_H
#define BOARD_ART_H

#include <stdbool.h>
#include "access.h"

/*=========================================================
    Board Sides
=========================================================*/

#define OPPONENT_SIDE 1
#define PLAYER_SIDE   0

#define ARTIFACT_SLOT       0
#define FIRST_CREATURE_SLOT 1


#define CREATURE_SLOTS 4
#define HAND_SLOTS 5
#define STACK_SLOTS 3

#define REGION_SPACING 2

/*
    Width of one card slot.

    This follows the spacing convention already used
    by the card viewer / old board.
*/
#define SLOT_WIDTH (CLENGTH + 7)

/*
    Height of one card slot.
*/
#define SLOT_HEIGHT (CHEIGHT + 2)

/*
    Main board has:

        [ ARTIFACT ][ CREATURE ][ CREATURE ][ CREATURE ][ CREATURE ]
*/
#define BOARD_SLOTS (CREATURE_SLOTS + 1)

#define BOARD_WIDTH (SLOT_WIDTH * BOARD_SLOTS - 1)

#define STACK_WIDTH SLOT_WIDTH - 1

/*
    Two creature rows + one hand row.
*/
#define BOARD_HEIGHT (SLOT_HEIGHT * 3 - 1)


/*=========================================================
    Board Position
=========================================================*/

typedef struct
{
    int x;
    int y;
} BoardPosition;


/*=========================================================
    Board Positions
=========================================================*/

/*
    Main board:

        [ A ][ C ][ C ][ C ][ C ]  <- opponent
        [ A ][ C ][ C ][ C ][ C ]  <- player
*/

extern BoardPosition board_slots[2][BOARD_SLOTS];


/*
    Player hand:

        [ C ][ C ][ C ][ C ]
*/

extern BoardPosition hand_slots[HAND_SLOTS];


/*
    Reaction stack:

        [ S ]  <- opponent
        [ S ]  <- player
        [ S ]  <- hand-side
*/

extern BoardPosition stack_slots[STACK_SLOTS];

extern BoardPosition environment_slot;

/*
    Where each player's "Name  HP: x  Mana: y" line is drawn
    in the player info box (set by draw_players_info).
    Indexed by side.
*/
extern BoardPosition player_info_slots[2];

#define PLAYER_INFO_WIDTH (SLOT_WIDTH - 3)

/*
    Top-left corner of the CARD INSPECTION box (set by
    draw_board). See inspection.c.
*/
extern BoardPosition inspection_slot;

#define INSPECTION_WIDTH  48
#define INSPECTION_HEIGHT 27

/*=========================================================
    Board Drawing
=========================================================*/

void draw_board(Color* c);

/*
    Which game side is drawn at the bottom of the board,
    next to the hand: PLAYER_SIDE (default) or
    OPPONENT_SIDE (the joining player of an online game).
    Takes effect at the next draw_board.
*/
void set_board_view(
    int side);

int board_bottom_side(void);
void write_event(
    const char *text);

/*
    The text of one player's info line, padded to
    PLAYER_INFO_WIDTH.
*/
void format_player_info(
    char *buffer,
    int size,
    const char *name,
    int hp,
    int mana);

void draw_round_number(
    int round);

/*
    The clickable PASS button (window version), right of the
    player info box. Clicking it is the same as pressing P
    (selection.c). draw_pass_button() shows it, in `color`;
    hide_pass_button() turns clicks on it off again (e.g.
    when leaving the board).
*/
#define PASS_BUTTON_WIDTH  12
#define PASS_BUTTON_HEIGHT 3

void draw_pass_button(
    Color color);

void hide_pass_button(void);

/*
    A double-line box: `width` x `height` interior cells,
    top-left corner at (x, y).
*/
void draw_frame(
    int x,
    int y,
    int width,
    int height,
    Color color);

bool pass_button_visible(void);

/*
    A pop-up box centred on the board (call draw_board
    first): a double-line frame of `width` x `height`
    interior cells with `title` in its top edge, inside
    cleared. Returns the top-left interior cell. Nothing
    underneath is saved: remove it by redrawing the screen
    (render_full).
*/
BoardPosition draw_popup(
    int width,
    int height,
    const char *title,
    Color color);

/*
    PASS ALL (window version), right of PASS: shown only
    while a response prompt is open. Clicking it is the same
    as pressing O (pass every response window this turn).
    hide_pass_all_button() erases it.
*/
void draw_pass_all_button(
    Color color);

void hide_pass_all_button(void);

bool pass_all_button_visible(void);

bool pass_all_button_hit(
    int x,
    int y);

bool pass_button_hit(
    int x,
    int y);

/*
    CONCEDE (window version), right of PASS ALL: drawn by
    render_full during a game. Clicking it is the same as
    pressing Q (asks for confirmation first).
    hide_concede_button() forgets it (after a game).
*/
#define CONCEDE_BUTTON_COLOR RED

void draw_concede_button(
    Color color);

void hide_concede_button(void);

bool concede_button_visible(void);

bool concede_button_hit(
    int x,
    int y);

void draw_players_info(
    const char *player_one_name,
    int player_one_hp,
    int player_one_mana,
    const char *player_two_name,
    int player_two_hp,
    int player_two_mana);

#endif