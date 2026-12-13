#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>

/*=========================================================
    Settings
===========================================================
    The player's own choices, kept between runs in
    SETTINGS_FILE (in the repo root, not in git). For now:
    the player's name, changed from the title menu. A
    missing or broken file means the defaults.
=========================================================*/

#define SETTINGS_FILE       "settings.json"
#define DEFAULT_PLAYER_NAME "Player"
#define PLAYER_NAME_LIMIT   16

/*
    The player's name (DEFAULT_PLAYER_NAME until one is set).
*/
const char *player_name(void);

/*
    Set the player's name and save it. Spaces at either end
    are trimmed; an empty name means the default. Returns
    false if the file couldn't be written (the name still
    changes for this run).
*/
bool set_player_name(
    const char *name);

#endif
