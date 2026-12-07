#ifndef STATUS_H
#define STATUS_H

#include "rules.h"

/*=========================================================
    Statuses
===========================================================

    Statuses are counters in CardInstance.current_status[].
    Inflicting a status the creature already has adds
    counters. Status immunities prevent infliction.

    What they do (see also CLAUDE.md "Game rules"):

        Poison X        start of controller's turn: -1 ATK, -1 HP; -1 counter
        Burn X          start of controller's turn: 1 damage;      -1 counter
        Regeneration X  start of controller's turn: heal 1;        -1 counter
        Invincibility X no damage from anything, cannot be destroyed
                        (only annihilated);   -1 counter at start of controller's turn
        Parry X         combat damage it would take is dealt back to the
                        attacker instead;     -1 counter at start of controller's turn
        Freeze X        cannot attack or counter-attack; inflicting Burn
                        removes all Freeze;   -1 counter at END of controller's turn
        Flinch X        cannot attack (can counter-attack);
                                              -1 counter at END of controller's turn
        Blight X        permanent: -X ATK / -X HP when inflicted;
                        3+ counters -> destroyed
        Decay X         permanent: X damage at the start of EVERY turn

    Defensive statuses count down at the start of their
    controller's turn (so X = protected through X enemy
    turns); restrictive ones at the end (so X = X of its own
    turns are affected).

    HP lost to statuses is damage (cause DAMAGE_STATUS), so
    Invincibility prevents it. ATK loss is not prevented.
=========================================================*/

/*
    False for permanent statuses (Blight, Decay).
*/
bool is_duration_status(
    StatusEffect status);

int has_status(
    const CardInstance *instance,
    StatusEffect status);

/*
    Inflict `amount` counters. Returns the counters added
    (0 if immune / invalid). Does not remove dead creatures:
    call check_deaths() after the action.

    source: the creature that inflicted it (may be
    {-1, NO_SLOT}).
*/
int apply_status(
    GameState *game,
    SlotRef target,
    StatusEffect status,
    int amount,
    SlotRef source);

/*
    Remove up to `amount` counters (amount < 0: all).
    Returns the counters removed. Permanent stat losses
    (Blight's -X/-X) are not undone.
*/
int remove_status(
    GameState *game,
    SlotRef target,
    StatusEffect status,
    int amount);

/*
    Remove every counter, optionally keeping the permanent
    ones (Nullify keeps Decay and Blight; Void Zone doesn't).
    Returns the counters removed.
*/
int clear_statuses(
    GameState *game,
    SlotRef target,
    bool keep_permanent);

/*
    Move every counter from one creature to another
    (Curse Transfer). The target's immunities apply.
    Returns the counters moved.
*/
int transfer_statuses(
    GameState *game,
    SlotRef from,
    SlotRef to);

/*
    Total counters of a status on the whole board
    ("per poison counter on the board").
*/
int count_status_on_board(
    const GameState *game,
    StatusEffect status);

/*
    Inflict the statuses a creature inflicts on hit
    (Poison Tip, Flammable, Cold Touch, ...) on a target.
    Freeze is applied before Burn, so a hit that inflicts
    both leaves the target thawed.
*/
void inflict_on_hit(
    GameState *game,
    SlotRef attacker,
    SlotRef target);

/*
    Called by turn.c.
*/
void tick_statuses_turn_start(
    GameState *game,
    int player);

void tick_statuses_turn_end(
    GameState *game,
    int player);

#endif
