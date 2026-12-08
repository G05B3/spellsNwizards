#define _DEFAULT_SOURCE

#include "selection.h"

#include <stdio.h>
#include <unistd.h>
#include <termios.h>

#include "access.h"
#include "card_artwork.h"
#include "inspection.h"

/*=========================================================
    Terminal Input
=========================================================*/

static int read_key(void)
{
    struct termios old_termios;
    struct termios new_termios;

    int c;

    tcgetattr(STDIN_FILENO, &old_termios);

    new_termios = old_termios;

    new_termios.c_lflag &=
        ~(ICANON | ECHO);

    tcsetattr(
        STDIN_FILENO,
        TCSANOW,
        &new_termios);

    c = getchar();

    /*
        Arrow keys begin with ESC.
    */
    if (c == 27)
    {
        int c2 = getchar();

        if (c2 == '[')
        {
            int c3 = getchar();

            switch (c3)
            {
            case 'A':
                c = 'w';
                break;

            case 'B':
                c = 's';
                break;

            case 'C':
                c = 'd';
                break;

            case 'D':
                c = 'a';
                break;

            default:
                c = 27;
                break;
            }
        }
    }

    tcsetattr(
        STDIN_FILENO,
        TCSANOW,
        &old_termios);

    return c;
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
                same row; at the end of a row, the previous /
                next option in the list (so every option can
                be reached with a / d alone)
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
        int key = read_key();

        if (key == 'i' || key == 'I' || key == 27)
            break;

        if (count == 0)
            continue;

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
        key = read_key();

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

            usleep(500000);

            draw_option(&options[current], options[current].normal_color);

            return current;
        }
    }
}