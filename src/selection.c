#define _DEFAULT_SOURCE

#include "selection.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

#include "access.h"
#include "card_artwork.h"
#include "inspection.h"
#include "platform.h"

/*=========================================================
    Input
=========================================================*/

/*
    read_key() with arrow keys as w / a / s / d.
*/
static bool pass_hovered = false;
static bool pass_all_hovered = false;
static bool pass_all_allowed = false;
static bool concede_hovered = false;
static bool concede_allowed = false;

void allow_pass_all(
    bool on)
{
    pass_all_allowed = on;
}

void allow_concede(
    bool on)
{
    concede_allowed = on;
}

static int next_key(void)
{
    int key = read_key();

    /*
        The PASS button (window version): hover lights it
        up, a click is P.
    */
    if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
    {
        bool over = pass_button_hit(mouse_cell_x, mouse_cell_y);

        if (over != pass_hovered && pass_button_visible())
        {
            pass_hovered = over;
            draw_pass_button(over ? HOVER_COLOR : WHITE);
            fflush(stdout);
        }

        if (over && key == INPUT_MOUSE_CLICK)
            return 'p';

        over = pass_all_button_hit(mouse_cell_x, mouse_cell_y);

        if (over != pass_all_hovered && pass_all_button_visible())
        {
            pass_all_hovered = over;
            draw_pass_all_button(over ? HOVER_COLOR : WHITE);
            fflush(stdout);
        }

        if (over && key == INPUT_MOUSE_CLICK)
            return 'o';

        over = concede_button_hit(mouse_cell_x, mouse_cell_y);

        if (over != concede_hovered && concede_button_visible())
        {
            concede_hovered = over;
            draw_concede_button(over ? HOVER_COLOR : CONCEDE_BUTTON_COLOR);
            fflush(stdout);
        }

        if (over && key == INPUT_MOUSE_CLICK)
            return 'q';
    }

    switch (key)
    {
    case INPUT_UP:    return 'w';
    case INPUT_DOWN:  return 's';
    case INPUT_LEFT:  return 'a';
    case INPUT_RIGHT: return 'd';
    default:          return key;
    }
}


/*
    The option drawn under a cell (cards: their frame and
    side boxes; players: their label). -1 if none.
*/
static int option_at(
    const SelectionOption *options,
    int count,
    int x,
    int y)
{
    for (int i = 0; i < count; i++)
    {
        BoardPosition p = options[i].position;
        int width = options[i].label != NULL
            ? (int)strlen(options[i].label)
            : CLENGTH + 6;
        int height = options[i].label != NULL ? 1 : CHEIGHT + 2;

        if (x >= p.x && x < p.x + width && y >= p.y && y < p.y + height)
            return i;
    }

    return -1;
}


/*=========================================================
    Option Highlight
=========================================================*/

/*
    Card options get a coloured outline. Options with a
    label (e.g. a player) are highlighted by redrawing the
    label in the given colour.
*/
/*
    Where the cursor goes from `current`:

        w / s   the nearest option on the closest row above /
                below (rows = different y positions)
        a / d   the nearest option to the left / right on the
                same row; at the end of a row, the nearest
                option further left / right on another row;
                failing that, the previous / next option in
                the list
*/
static int neighbour(
    const SelectionOption *options,
    int count,
    int current,
    int key)
{
    BoardPosition here = options[current].position;
    int best = current;
    int best_dy = 0;
    int best_dx = 0;

    for (int i = 0; i < count; i++)
    {
        BoardPosition there = options[i].position;
        int dy = there.y - here.y;
        int dx = there.x - here.x;
        int ady = dy < 0 ? -dy : dy;
        int adx = dx < 0 ? -dx : dx;

        if (i == current)
            continue;

        if ((key == 'w' && dy < 0) || (key == 's' && dy > 0))
        {
            if (best == current || ady < best_dy ||
                (ady == best_dy && adx < best_dx))
            {
                best = i;
                best_dy = ady;
                best_dx = adx;
            }
        }
        else if (dy == 0 && ((key == 'a' && dx < 0) || (key == 'd' && dx > 0)))
        {
            if (best == current || adx < best_dx)
            {
                best = i;
                best_dx = adx;
            }
        }
    }

    /*
        Nothing left / right on this row: the nearest option
        in that direction on any other row (closest in x,
        then in y). From the hand, a goes to the stack (left
        of the board) and d comes back.
    */
    if (best == current && (key == 'a' || key == 'd'))
    {
        for (int i = 0; i < count; i++)
        {
            BoardPosition there = options[i].position;
            int dy = there.y - here.y;
            int dx = there.x - here.x;
            int ady = dy < 0 ? -dy : dy;
            int adx = dx < 0 ? -dx : dx;

            if (i == current ||
                !((key == 'a' && dx < 0) || (key == 'd' && dx > 0)))
                continue;

            if (best == current || adx < best_dx ||
                (adx == best_dx && ady < best_dy))
            {
                best = i;
                best_dx = adx;
                best_dy = ady;
            }
        }
    }

    if (best == current && key == 'a' && current > 0)
        best = current - 1;

    if (best == current && key == 'd' && current < count - 1)
        best = current + 1;

    return best;
}


static void draw_option(
    const SelectionOption *option,
    Color color)
{
    if (option->label != NULL)
    {
        draw_text(
            option->position.x,
            option->position.y,
            color,
            "%s",
            option->label);

        reset_color();
        return;
    }

    draw_outline(
        option->position.x,
        option->position.y,
        color);
}


/*=========================================================
    Inspection mode
=========================================================*/

static InspectionMode inspection_mode;
static bool has_inspection_mode = false;

void set_inspection_mode(
    const InspectionMode *mode)
{
    has_inspection_mode = mode != NULL;

    if (mode != NULL)
        inspection_mode = *mode;
}


/*
    The nested cursor. Starts on the card at `start` if it
    is inspectable.
*/
static void run_inspection_mode(
    BoardPosition start)
{
    SelectionOption options[MAX_INSPECTABLE];
    int count;
    int current = 0;

    count = inspection_mode.collect(
        inspection_mode.context, options, MAX_INSPECTABLE);

    if (inspection_mode.on_enter != NULL)
        inspection_mode.on_enter(inspection_mode.context);

    for (int i = 0; i < count; i++)
    {
        if (options[i].position.x == start.x && options[i].position.y == start.y)
        {
            current = i;
            break;
        }
    }

    if (count > 0)
        draw_option(&options[current], HOVER_COLOR);

    while (1)
    {
        int key = next_key();

        if (key == 'i' || key == 'I' || key == 27)
            break;

        if (count == 0)
            continue;

        /*
            Mouse: hover moves the cursor, a click inspects.
        */
        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK ||
            key == INPUT_MOUSE_RIGHT)
        {
            int hit = option_at(options, count, mouse_cell_x, mouse_cell_y);

            if (hit >= 0 && hit != current)
            {
                draw_option(&options[current], options[current].normal_color);
                current = hit;
                draw_option(&options[current], HOVER_COLOR);
            }

            if (hit >= 0 && key != INPUT_MOUSE_MOVE && options[hit].card != NULL)
                inspect_card(options[hit].card, options[hit].instance);

            continue;
        }

        if (key == 'a' || key == 'A' || key == 'd' || key == 'D' ||
            key == 'w' || key == 'W' || key == 's' || key == 'S')
        {
            int next = neighbour(options, count, current, key | 0x20);

            if (next != current)
            {
                draw_option(&options[current], options[current].normal_color);
                current = next;
                draw_option(&options[current], HOVER_COLOR);
            }
        }
        else if ((key == '\n' || key == '\r') && options[current].card != NULL)
        {
            inspect_card(options[current].card, options[current].instance);
        }
    }

    if (count > 0)
        draw_option(&options[current], options[current].normal_color);

    if (inspection_mode.on_leave != NULL)
        inspection_mode.on_leave(inspection_mode.context);
}


/*
    Right click: inspect the card under the mouse (any card
    when inspection mode is set up, else the options).
*/
static void inspect_at_mouse(
    const SelectionOption *options,
    int option_count)
{
    int hit;

    if (has_inspection_mode)
    {
        SelectionOption all[MAX_INSPECTABLE];
        int count = inspection_mode.collect(
            inspection_mode.context, all, MAX_INSPECTABLE);

        hit = option_at(all, count, mouse_cell_x, mouse_cell_y);

        if (hit >= 0 && all[hit].card != NULL)
            inspect_card(all[hit].card, all[hit].instance);

        return;
    }

    hit = option_at(options, option_count, mouse_cell_x, mouse_cell_y);

    if (hit >= 0 && options[hit].card != NULL)
        inspect_card(options[hit].card, options[hit].instance);
}


/*=========================================================
    Selection
=========================================================*/

int select_target(
    const SelectionOption *options,
    int option_count)
{
    int current = 0;
    int key;

    if (options == NULL && option_count > 0)
        return SELECT_CANCEL;

    /*
        Initial hover.
    */
    if (option_count > 0)
    {
        draw_option(&options[current], HOVER_COLOR);
    }

    while (1)
    {
        key = next_key();

        /*
            ------------------------------------------------
            Pass phase
            ------------------------------------------------
        */

        if (key == 'p' || key == 'P')
        {
            if (option_count > 0)
            {
                draw_option(&options[current], options[current].normal_color);
            }

            return SELECT_PASS;
        }

        if ((key == 'o' || key == 'O') && pass_all_allowed)
        {
            if (option_count > 0)
            {
                draw_option(&options[current], options[current].normal_color);
            }

            return SELECT_PASS_ALL;
        }

        if ((key == 'q' || key == 'Q') && concede_allowed)
        {
            if (option_count > 0)
            {
                draw_option(&options[current], options[current].normal_color);
            }

            return SELECT_CONCEDE;
        }

        /*
            ------------------------------------------------
            Cancel
            ------------------------------------------------
        */

        if (key == 27)
        {
            if (option_count > 0)
            {
                draw_option(&options[current], options[current].normal_color);
            }

            return SELECT_CANCEL;
        }

        if (key == INPUT_MOUSE_RIGHT)
        {
            inspect_at_mouse(options, option_count);
            continue;
        }

        /*
            ------------------------------------------------
            Inspect
            ------------------------------------------------
        */
        if ((key == 'i' || key == 'I') && has_inspection_mode)
        {
            BoardPosition start = { -1, -1 };

            if (option_count > 0)
            {
                start = options[current].position;
                draw_option(&options[current], options[current].normal_color);
            }

            run_inspection_mode(start);

            if (option_count > 0)
                draw_option(&options[current], HOVER_COLOR);

            continue;
        }

        /*
            ------------------------------------------------
            No selectable options
            ------------------------------------------------

            There is nothing else to do. Keep waiting for
            an interrupt such as P.
            ------------------------------------------------
        */

        if (option_count == 0)
            continue;

        /*
            ------------------------------------------------
            Inspect
            ------------------------------------------------
        */
        if (key == 'i' || key == 'I')
        {
            if (options[current].card != NULL)
            {
                inspect_card(
                    options[current].card,
                    options[current].instance);
            }

            continue;
        }

        /*
            ------------------------------------------------
            Mouse: hovering moves the cursor, a click
            selects.
            ------------------------------------------------
        */
        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
        {
            int hit = option_at(options, option_count, mouse_cell_x, mouse_cell_y);

            if (hit >= 0 && hit != current)
            {
                draw_option(&options[current], options[current].normal_color);
                current = hit;
                draw_option(&options[current], HOVER_COLOR);
            }

            if (key == INPUT_MOUSE_MOVE || hit < 0)
                continue;

            key = '\n';
        }

        /*
            ------------------------------------------------
            Normal selection
            ------------------------------------------------
        */

        if (key == 'a' || key == 'A' || key == 'd' || key == 'D' ||
            key == 'w' || key == 'W' || key == 's' || key == 'S')
        {
            int next = neighbour(options, option_count, current, key | 0x20);

            if (next != current)
            {
                draw_option(&options[current], options[current].normal_color);

                current = next;

                draw_option(&options[current], HOVER_COLOR);
            }
        }

        else if (key == '\n' ||
                 key == '\r')
        {
            draw_option(&options[current], SELECTION_COLOR);

            sleep_ms(500);

            draw_option(&options[current], options[current].normal_color);

            return current;
        }
    }
}