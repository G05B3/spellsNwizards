#ifndef GUI_H
#define GUI_H

#include <stdbool.h>

/*=========================================================
    The game in a window (raylib)
===========================================================

    The UI code (renderer.c, board_art.c, card_artwork.c,
    selection.c...) draws by printing text with ANSI escapes
    to stdout, exactly as in the terminal. In the window,
    stdout is replaced by a parser that keeps a character
    grid (GUI_COLUMNS x GUI_ROWS cells, the board's size),
    and every frame draws that grid with a monospace font,
    scaled to fit the window. Box-drawing characters are
    drawn as lines so they always join up.

    On top of that:
        - card pictures: where card_artwork.c marks a
          picture area (mark_art), art/<card_name>.png (e.g.
          art/lightning_bolt.png) or art/<image_id>.png is
          drawn over the ASCII art if the file exists;
        - keys come from the window (arrows, WASD, Enter,
          Esc, letters) and the mouse: hovering moves the
          selection, left click selects, right click
          inspects (platform.h INPUT_MOUSE_*);
        - waits (sleep_ms) keep drawing frames, so the
          window stays responsive during the AI's turn.

    Closing the window ends the program.

    Run from the repo root (assets/fonts/, art/).
=========================================================*/

#define GUI_COLUMNS 216
#define GUI_ROWS     57

/*
    Open the window and route the UI through it
    (set_platform). False if it can't be opened.
*/
bool gui_open(void);

void gui_close(void);

/*
    --mute: no music.
*/
void gui_set_muted(
    bool muted);

#endif
