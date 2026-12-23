#ifndef ONLINE_H
#define ONLINE_H

#include "cards.h"
#include "deck.h"

/*=========================================================
    Online play: the menus
===========================================================

    Title menu -> "Play online": host a game (wait for the
    other player on NET_DEFAULT_PORT, showing this machine's
    addresses) or join one (type the host's address; the
    last one is remembered in settings.json). Then, until
    someone leaves: each player picks a deck, games are
    played (netplay.h), and the end screen's choice is
    agreed: both "Play again" = same decks, either "New
    decks" = deck selection, "Title screen" = leave.

    The host is PLAYER_ONE, the joiner PLAYER_TWO; each sees
    their own side at the bottom. Who goes first: random in
    the first game, then it alternates.
=========================================================*/

void play_online(
    CardDatabase *cards,
    DeckDatabase *decks);

#endif
