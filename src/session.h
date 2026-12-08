#ifndef SESSION_H
#define SESSION_H

/*
    Play one game: pick your deck and the AI's, then play
    human (bottom) vs AI (top) until someone wins. Draws to
    stdout and reads keys through platform.h, so it runs in
    the terminal or in the window. Returns the exit code.
*/
int run_game_session(void);

#endif
