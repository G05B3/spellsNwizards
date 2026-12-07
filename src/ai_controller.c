#include "controller.h"

/*=========================================================
    AI Controller
===========================================================

    Placeholder until Phase 3 (simple greedy AI).

    Right now it:
        - casts the most expensive card it can afford,
          until nothing is castable;
        - never attacks;
        - picks the first target offered.

    The AI must never call UI code: it only reads the
    GameState and the rules.h query functions.
=========================================================*/


static int ai_choose_card_to_cast(
    Controller *self,
    GameState *game,
    int player)
{
    int best = CHOICE_PASS;
    int best_cost = -1;

    (void)self;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        const Card *card = game->players[player].hand[i];

        if (card == NULL)
            continue;

        if (can_cast(game, player, i) != ACTION_OK)
            continue;

        if (card->cost > best_cost)
        {
            best = i;
            best_cost = card->cost;
        }
    }

    return best;
}


static int ai_choose_attack(
    Controller *self,
    GameState *game,
    int player,
    SlotRef *attacker,
    Target *target)
{
    (void)self;
    (void)game;
    (void)player;
    (void)attacker;
    (void)target;

    return CHOICE_PASS;
}


static int ai_choose_target(
    Controller *self,
    GameState *game,
    int player,
    const Target *options,
    int count)
{
    (void)self;
    (void)game;
    (void)player;
    (void)options;

    return count > 0 ? 0 : CHOICE_CANCEL;
}


Controller ai_controller(void)
{
    Controller controller;

    controller.name = "AI";
    controller.interactive = false;
    controller.choose_card_to_cast = ai_choose_card_to_cast;
    controller.choose_attack = ai_choose_attack;
    controller.choose_target = ai_choose_target;
    controller.data = NULL;

    return controller;
}
