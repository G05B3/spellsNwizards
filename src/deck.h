#ifndef DECK_H
#define DECK_H

#include "cards.h"

/*=========================================================
    Deck Rules
=========================================================*/

#define DECK_SIZE              40

#define MAX_CREATURE_COPIES     3
#define MAX_SPELL_COPIES        3
#define MAX_ARTIFACT_COPIES     1
#define MAX_ENVIRONMENT_COPIES  1

#define MAX_DECK_NAME          128
#define MAX_DECKS             256

#define DEFAULT_DECK_PATH     "decks"


/*=========================================================
    Deck
=========================================================*/

typedef struct
{
    char name[MAX_DECK_NAME];

    /*
        Front card is resolved to an actual card from
        the card database.
    */
    Card *front_card;

    /*
        Actual cards in the deck.

        The same Card pointer may occur multiple times,
        representing multiple copies.
    */
    Card *cards[DECK_SIZE];

    /*
        The file it was loaded from ("" for a new deck).
    */
    char file[256];

} Deck;


/*=========================================================
    Deck Database
=========================================================*/

typedef struct
{
    Deck decks[MAX_DECKS];

    int deck_count;

} DeckDatabase;


/*=========================================================
    Loading / Validation
=========================================================*/

/*
    Load every .json deck in a directory.

    Invalid decks are ignored.

    Returns 1 on success, 0 on failure.
*/
int load_decks(
    DeckDatabase *db,
    CardDatabase *cards,
    const char *path);


/*
    Load one deck from a JSON file.

    Returns 1 if the deck is valid.
    Returns 0 otherwise.
*/
int load_deck(
    Deck *deck,
    CardDatabase *cards,
    const char *filename);


/*
    Validate an already-loaded deck.

    Returns 1 if valid, 0 otherwise.
*/
int validate_deck(
    const Deck *deck);


/*
    Copies of a card allowed in a deck (by card type).
*/
int deck_copy_limit(
    const Card *card);

/*
    Write a deck as JSON ({"name", "front_card", "cards"}).
    Returns 1 on success.
*/
int save_deck(
    const Deck *deck,
    int card_count,
    const char *filename);


/*=========================================================
    Deck Drawing
=========================================================*/

/*
    Draw a deck.

    selected = 1:
        Draw normally using the front card's palette.

    selected = 0:
        Draw using a grayscale dummy card.
*/
void draw_deck(
    int x,
    int y,
    const Deck *deck,
    int selected);


/*=========================================================
    Deck Selector
=========================================================*/

/*
    Display the interactive deck selector.

    Left / Right arrows or A / D:
        Move selection.

    Enter:
        Select current deck.

    Escape:
        Cancel.

    Returns:
        >= 0 : selected deck index
        -1   : cancelled / no selection
*/
int deck_selector(
    const DeckDatabase *db);

/*
    Same, with a title above the decks (may be NULL) and
    the text shown for the Escape key (NULL = "ESC: cancel").
*/
int deck_selector_titled(
    const DeckDatabase *db,
    const char *title,
    const char *escape_label);


/*=========================================================
    Utilities
=========================================================*/

void free_decks(
    DeckDatabase *db);

void shuffle_deck(Deck *deck);

#endif 