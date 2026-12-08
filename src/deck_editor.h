#ifndef DECK_EDITOR_H
#define DECK_EDITOR_H

#include "cards.h"
#include "deck.h"

/*=========================================================
    Deck builder (in game)
===========================================================

    Title menu -> "Deck builder": pick a deck to edit (or a
    new one), then choose how many copies of each card it
    holds. The copy limits (deck.h) are enforced while
    editing; a deck is saved (decks/<name>.json, or back to
    the file it came from) only when it has DECK_SIZE cards.

    Keyboard: W/S move, D or + add a copy, A or - remove
    one, T filter, F front card, N rename, Enter save,
    Esc back. Mouse: hover / click rows, [-] and [+], the
    buttons; wheel scrolls.

    Returns to the deck list after editing (the deck
    database is reloaded after a save); Esc there goes back.
=========================================================*/

void deck_builder_menu(
    CardDatabase *cards,
    DeckDatabase *decks);

#endif
