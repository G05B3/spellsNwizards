#ifndef PLAYER_H
#define PLAYER_H

#include "deck.h"
#include "board_art.h"

/*=========================================================
    Constants
=========================================================*/

#define MAX_PLAYER_NAME 256
#define MAX_HAND_SIZE  HAND_SLOTS

#define PLAYER_STARTING_HP    20

/*
    A player with this much HP at the end of their own turn
    ascends to godhood and wins (ends stalemates).
*/
#define GOD_HP                100
#define PLAYER_STARTING_MANA   1
#define OPENING_HAND_SIZE      5

/*
    Mulligans each player may take at the start of the game
    (London: after the last one, put one card per mulligan
    on the bottom of the deck).
*/
#define MAX_MULLIGANS          2


/*=========================================================
    Player
=========================================================*/

typedef struct
{
    char name[MAX_PLAYER_NAME];

    int hp;
    int mana;

    Deck deck;

    Card *hand[MAX_HAND_SIZE];

    /*
        Index of the next card to draw from the deck.
    */
    int deck_position;

} Player;


/*=========================================================
    Initialization
=========================================================*/

void init_player(
    Player *player,
    const char *name);


/*=========================================================
    Deck
=========================================================*/

void add_deck_to_player(
    Player *player,
    const Deck *deck);


/*=========================================================
    Drawing
=========================================================*/

/*
    Draws one card from the player's deck into their hand.

    Does not emit events or draw anything: game code
    should use draw_cards() from rules.h instead.

    Returns:
        hand index the card went to
        -1 = hand full or deck empty
*/
int draw_card_to_hand(
    Player *player);


/*
    Draws multiple cards.

    Returns the number of cards successfully drawn.
*/
int draw_cards_to_hand(
    Player *player,
    int amount);

#endif