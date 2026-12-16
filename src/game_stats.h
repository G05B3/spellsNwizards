#ifndef GAME_STATS_H
#define GAME_STATS_H

#include "cards.h"
#include "events.h"
#include "game_state.h"

/*=========================================================
    Game statistics
===========================================================

    Numbers for the end screen, collected by an event
    listener (like the renderer): the rules don't know about
    them. AI simulations copy the GameState without its
    listeners, so simulated moves are never counted.

    Damage is credited to the side opposite the one that
    took it (Blood Moon, reflected spells and the like
    included).
=========================================================*/

#define STATS_MAX_CARDS 64

typedef struct
{
    const Card *card;
    int damage;
} CardDamage;

typedef struct
{
    int damage_to_player;       // dealt to the opponent
    int damage_to_creatures;    // dealt to enemy creatures
    int creatures_destroyed;    // enemy creatures that left the board (died / destroyed / annihilated)
    int cards_cast;             // including responses
    int hp_healed;              // healing and HP gained by the player

    int biggest_hit;            // largest single damage dealt
    const Card *biggest_hit_card;

    /*
        Damage per card, for the "best card".
    */
    CardDamage cards[STATS_MAX_CARDS];
    int card_count;
} PlayerStats;

typedef struct
{
    PlayerStats players[PLAYER_COUNT];

    bool godhood;               // the game was won by reaching GOD_HP
} GameStats;


/*
    Clear `stats` and start collecting from `game`'s events.
*/
void game_stats_attach(
    GameState *game,
    GameStats *stats);

/*
    The card of `player` that dealt the most damage, or
    NULL. `damage` (may be NULL) receives its total.
*/
const Card *best_card(
    const PlayerStats *stats,
    int *damage);

#endif
