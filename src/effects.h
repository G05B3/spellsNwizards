#ifndef EFFECTS_H
#define EFFECTS_H

#include <stddef.h>

#include "rules.h"

/*=========================================================
    Effects & triggers (rules only, no UI)
===========================================================

    Card effects are defined in cards.h (Effect: an ID, a
    trigger and parameters) and loaded from card_info.json.

    When a trigger happens, rules.c / turn.c queue the
    matching effects (queue_card_effects). The queue is
    resolved, first in first out, when the action that
    triggered them has finished (resolve_pending_effects,
    called by cast_card, attack, begin_turn and end_turn).
    Effects queued while resolving (a summoned creature's
    own on_enter, an on_death...) are resolved in the same
    pass.

    Triggers:
        on_cast      a spell resolves
        on_enter     a creature enters (cast or summoned)
        on_death     a creature is destroyed (annihilated
                     creatures don't trigger it)
        turn_start   start of the card's controller's turn
                     (environments: every turn)
        any_death    environments / artifacts: any creature
                     is destroyed (the "subject")
        activated    artifacts: activate_artifact()
        passive      environments / artifacts: see
                     modifiers.h (never queued)

    Targets: an effect that needs a chosen target asks its
    controller (Controller.choose_target). With no legal
    target, or when its card has left the board for an
    effect on "itself", the effect fizzles. A spell whose
    effect needs a target can't be cast without one.
=========================================================*/

/*
    Queue every effect of `card` that has this trigger.

    source:   where the card is (NO_SLOT for spells).
    snapshot: the card's state (may be NULL), used when it
              has already left the board (on_death).
*/
void queue_card_effects(
    GameState *game,
    const Card *card,
    EffectTrigger trigger,
    int controller,
    SlotRef source,
    const CardInstance *snapshot);

/*
    Queue the turn_start effects of the player's creatures
    and artifact, and of the environment (every turn).
*/
void queue_turn_start_effects(
    GameState *game,
    int player);

/*
    The same for before_draw effects (start of the turn,
    before the draw step: the mancers' conjured spells).
*/
void queue_before_draw_effects(
    GameState *game,
    int player);

/*
    A creature died: queue the any_death effects of the
    environment and the artifacts (Graveyard, Blood Moon).
    Effects whose race / side filters don't match the dead
    creature are not queued.
*/
void queue_death_watchers(
    GameState *game,
    SlotRef dead,
    const CardInstance *snapshot);

/*
    Resolve every queued effect (checking deaths after each
    one). Returns the number resolved.
*/
int resolve_pending_effects(
    GameState *game);

const Effect *pending_effect(
    const PendingEffect *pending);

/*
    Whether the controller must pick a target.
*/
bool effect_needs_choice(
    const Effect *effect);

/*
    The creatures an effect can target (chosen / random /
    all). Returns the count.
*/
int find_effect_targets(
    const GameState *game,
    const PendingEffect *pending,
    Target *out,
    int max);

/*
    Apply an effect. `chosen` is the picked target for
    effects that need one (NULL otherwise). Does not check
    deaths.
*/
void apply_effect(
    GameState *game,
    const PendingEffect *pending,
    const Target *chosen);

/*
    False if `card` is a spell with an on_cast effect that
    needs a target and none exists.
*/
bool spell_has_targets(
    const GameState *game,
    int player,
    const Card *card);

/*
    A card was just put on the stack at `stack_index`: pick
    the targets of its on_cast effects now (Counter: the
    card below it). They are re-checked when it resolves.
*/
void choose_cast_targets(
    GameState *game,
    int stack_index);

/*
    Rules text, e.g. "On cast: 4 Magic damage to target
    creature".
*/
void describe_effect(
    const Effect *effect,
    char *out,
    size_t size);

/*
    "Whenever ..." triggers (creature_enters, atk_gained,
    hp_gained, status_gained): called by emit_event for
    every event, before the listeners, so it also works in
    AI simulations. Queues the matching effects of every
    card on the board.
*/
void queue_event_watchers(
    GameState *game,
    const GameEvent *event);

#endif
