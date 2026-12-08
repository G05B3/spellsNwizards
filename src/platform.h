#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdbool.h>

/*=========================================================
    Platform (terminal or window)
===========================================================

    All drawing goes to stdout as text with ANSI escapes
    (access.c, board_art.c, card_artwork.c...). Input,
    sleeping and the screen size go through this header,
    so the same UI code runs:

        - in a terminal (the default: raw stdin, usleep,
          ioctl for the size);
        - in a window (src/gui/: stdout is parsed into a
          character grid and drawn with a font, keys and the
          mouse come from the window). See gui.h.

    This header must not include access.h: the window code
    uses raylib, whose `Color` clashes with access.h's.
=========================================================*/

/*
    Logical keys returned by read_key(), besides plain
    characters ('w', 'i', 'p'...), '\n' (Enter) and 27 (Esc).
*/
#define INPUT_UP          1000
#define INPUT_DOWN        1001
#define INPUT_LEFT        1002
#define INPUT_RIGHT       1003
#define INPUT_MOUSE_MOVE  1010   // the mouse moved to another cell
#define INPUT_MOUSE_CLICK 1011   // left click
#define INPUT_MOUSE_RIGHT 1012   // right click

/*
    Cell under the mouse for the INPUT_MOUSE_* keys, in the
    same 1-based coordinates as gotoxy().
*/
extern int mouse_cell_x;
extern int mouse_cell_y;

typedef struct
{
    int  (*read_key)(void);          // blocking
    void (*sleep_ms)(int ms);
    void (*flush_input)(void);       // drop keys pressed so far
    void (*get_size)(int *columns, int *rows);

    /*
        True for the window: card art markers are sent (see
        mark_art), so pictures can be drawn over the ASCII
        art.
    */
    bool graphical;
} Platform;

/*
    NULL: back to the terminal.
*/
void set_platform(
    const Platform *platform);

bool platform_is_graphical(void);

/*
    Next key (see INPUT_*), waiting for one.
*/
int read_key(void);

void sleep_ms(
    int ms);

/*
    A card's picture area: `columns` x `rows` cells at (x, y)
    show the art of image_id / card name. The window draws
    art/<card name>.png or art/<image_id>.png there if it
    exists; the terminal ignores this. Writing over the
    first cell removes the marker.
*/
void mark_art(
    int x,
    int y,
    int columns,
    int rows,
    int image_id,
    const char *card_name);

#endif
