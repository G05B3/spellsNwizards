#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "gui.h"
#include "session.h"

/*
    ./spellsnwizards              the game in a window
    ./spellsnwizards --terminal   the game in this terminal
                                  (same as ./initialstate)
*/
int main(int argc, char **argv)
{
    int result;
    bool muted = false;

    for (int i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "--terminal") || !strcmp(argv[i], "-t"))
            return run_game_session();

        if (!strcmp(argv[i], "--mute") || !strcmp(argv[i], "-m"))
            muted = true;

        if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h"))
        {
            printf("Usage: %s [--terminal] [--mute]\n"
                   "  (no option)   play in a window, with music\n"
                   "  --mute        play in a window, without music\n"
                   "  --terminal    play in this terminal\n",
                   argv[0]);
            return 0;
        }
    }

    if (!gui_open())
    {
        fprintf(stderr, "Could not open a window. Try: %s --terminal\n", argv[0]);
        return 1;
    }

    gui_set_muted(muted);

    result = run_game_session();

    gui_close();

    return result;
}
