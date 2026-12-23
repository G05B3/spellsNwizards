#ifndef SELECTION_H
#define SELECTION_H

#include <unistd.h>
#include "access.h"
#include "board_art.h"
#include "board_state.h"

/*=========================================================
    Selection Colors
=========================================================*/

#define HOVER_COLOR      GREEN
#define SELECTION_COLOR  RED

#define SELECT_CANCEL  (-1)
#define SELECT_PASS    (-2)
#define SELECT_PASS_ALL (-3)   // O / PASS ALL, only when allow_pass_all(true)
#define SELECT_CONCEDE  (-4)   // Q / CONCEDE, only when allow_concede(true)

/*
    Response prompts: O (or the PASS ALL button) returns
    SELECT_PASS_ALL from select_target.
*/
void allow_pass_all(
    bool on);

/*
    Cast / attack / response prompts: Q (or the CONCEDE
    button) returns SELECT_CONCEDE from select_target.
*/
void allow_concede(
    bool on);

/*=========================================================
    Selection Option
=========================================================*/

typedef struct
{
    BoardPosition position;

    /*
        Normal outline color of the object at this position.
        Used to restore the outline when the cursor moves.
    */
    Color normal_color;

    // Actual slot represent by this option
    int index;

    /*
        NULL for cards (highlighted with an outline).
        Otherwise the text drawn at `position`, which is
        highlighted by redrawing it in another colour
        (used for players).
    */
    const char *label;

    /*
        Card shown when the player presses I on this option
        (NULL = nothing to inspect). instance is the board
        instance for cards on the board, NULL for cards in
        hand.
    */
    const Card *card;
    const CardInstance *instance;

} SelectionOption;


/*=========================================================
    Selection
=========================================================*/

/*
    Displays a virtual cursor over a collection of positions.

    Controls:
        W / A / S / D
        Arrow keys

        Enter:
            Select current option.

        Escape:
            Cancel.

        I:
            Inspection mode (see InspectionMode below), or,
            without one, inspect the hovered card.

    Returns:
        >= 0 : index of selected option
        -1   : cancelled
*/
int select_target(
    const SelectionOption *options,
    int option_count);


/*=========================================================
    Inspection mode
===========================================================

    Pressing I during any selection opens inspection mode:
    a second cursor over every card that can be inspected
    (filled in by `collect`). Enter shows the hovered card
    in the CARD INSPECTION box; I or Esc goes back to the
    selection that was in progress, exactly where it was.
=========================================================*/

#define MAX_INSPECTABLE 32

typedef struct
{
    /*
        Fill `out` with the inspectable cards. Returns the
        count.
    */
    int (*collect)(void *context, SelectionOption *out, int max);

    /*
        Called when the mode opens / closes (e.g. to show a
        hint, then restore the previous prompt). May be NULL.
    */
    void (*on_enter)(void *context);
    void (*on_leave)(void *context);

    void *context;
} InspectionMode;

/*
    NULL: I only inspects the hovered option.
*/
void set_inspection_mode(
    const InspectionMode *mode);

#endif