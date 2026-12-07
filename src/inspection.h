#ifndef INSPECTION_H
#define INSPECTION_H

#include "board_state.h"

/*=========================================================
    Card Inspection
===========================================================

    Fills the CARD INSPECTION box (board_art.c) with a card
    and its details. Triggered by pressing I during a
    selection (selection.c).

    instance == NULL: a card in hand (printed values).
    Otherwise: a card on the board, with its current values
    (ATK/HP vs printed, attacks left, statuses...).
=========================================================*/

void inspect_card(
    const Card *card,
    const CardInstance *instance);

/*
    Back to the empty box with its hint.
*/
void clear_inspection(void);

#endif
