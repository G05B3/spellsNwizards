#ifndef MODIFIERS_H
#define MODIFIERS_H

#include "game_state.h"

/*=========================================================
    Passive modifiers (environments & artifacts)
===========================================================

    Environments and artifacts change the rules while they
    are on the board through "passive" effects (trigger
    TRIGGER_PASSIVE, IDs 10-17 in cards.h). Nothing is
    stored on the creatures: the rules ask these functions
    every time, so a modifier stops as soon as its card
    leaves the board (an environment is replaced, an
    artifact's usage runs out...).

    Side filters on a passive effect are relative to the
    card's owner.
=========================================================*/

/*
    What `player` pays to cast `card` (never below 0).
*/
int effective_cost(
    const GameState *game,
    int player,
    const Card *card);

/*
    Extra mana `player` gets in each draw step.
*/
int extra_mana_income(
    const GameState *game,
    int player);

/*
    Realm of Oblivion: `player` skips the draw step's draw
    (they hold at least the effect's amount of cards).
*/
bool draw_step_skipped(
    const GameState *game,
    int player);

/*
    Mana Generation / Mana Harvest, unless nullified.
*/
int effective_mana_generation(
    const GameState *game,
    const CardInstance *instance);

bool effective_mana_harvest(
    const GameState *game,
    const CardInstance *instance);

int effective_berserk(
    const GameState *game,
    const CardInstance *instance);

/*
    Counters of `status` a creature inflicts on hit
    (printed + passive bonuses such as Swamp's Poison Tip).
*/
int effective_inflict(
    const GameState *game,
    const CardInstance *instance,
    StatusEffect status);

/*
    Attacks per turn (Multiple Attacks, capped by attack
    limits such as Snowstorm's).
*/
int effective_attacks(
    const GameState *game,
    const CardInstance *instance);

/*
    Void Staff: can `player` not cast spells?
*/
bool spells_locked(
    const GameState *game,
    int player);

/*
    Reflecting Shield: the card that reflects enemy spells
    aimed at `player` or their creatures (NULL if none).
*/
const Card *spell_reflector(
    const GameState *game,
    int player);

/*
    True if `status` can't affect this creature: it is
    nullified on the board (Scorched Lands: Freeze) or the
    creature is immune (printed or passive immunity).
*/
bool status_blocked(
    const GameState *game,
    const CardInstance *instance,
    StatusEffect status);

/*
    Whether existing counters of `status` do anything
    (false while the status is nullified / blocked).
*/
bool status_active(
    const GameState *game,
    const CardInstance *instance,
    StatusEffect status);

/*
    Extra damage per tick (Scorched Lands: Burn +1).
*/
int status_tick_bonus(
    const GameState *game,
    StatusEffect status);

/*
    Status conversion (Snowstorm: Freeze X -> Blight X +
    Freeze `keep`). Returns false if none.
*/
bool status_conversion(
    const GameState *game,
    StatusEffect status,
    StatusEffect *convert_to,
    int *keep);

/*
    Counters of `status` that destroy a creature (Swamp:
    Poison 5). 0 = none.
*/
int status_death_threshold(
    const GameState *game,
    StatusEffect status);

#endif
