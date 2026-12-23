#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "rules.h"

/*=========================================================
    Controllers
===========================================================

    A Controller makes the decisions for one player. The
    game loop asks it what to do, then performs the action
    through rules.h, which checks that it is legal.

        human_controller()  - keyboard + selection cursor
        ai_controller()     - computer player (ai_controller.c)

    Online games wrap / replace these (netplay.h): a new
    function here needs a new message there.

    New kinds of decisions get a new function pointer here.
=========================================================*/

#define CHOICE_CANCEL   (-1)
#define CHOICE_PASS     (-2)
#define CHOICE_ACTIVATE (-3)   // main phase: activate your artifact
#define CHOICE_CONCEDE  (-4)   // give up the game (cast, attack, response)

typedef struct Controller
{
    const char *name;

    /*
        True if a human is deciding (actions may be retried
        after a failure without limit).
    */
    bool interactive;

    /*
        Main phase: which card to cast.
        Returns a hand index, CHOICE_ACTIVATE (activate the
        player's artifact), CHOICE_CANCEL (ask again),
        CHOICE_PASS (end the main phase) or CHOICE_CONCEDE
        (lose the game now; also allowed from choose_attack
        and choose_response).
    */
    int (*choose_card_to_cast)(
        struct Controller *self,
        GameState *game,
        int player);

    /*
        Attack phase: which creature attacks what.
        Returns 1 and fills attacker/target, CHOICE_CANCEL
        (ask again) or CHOICE_PASS (end the attack phase).
    */
    int (*choose_attack)(
        struct Controller *self,
        GameState *game,
        int player,
        SlotRef *attacker,
        Target *target);

    /*
        Pick one of `count` targets for an effect that is
        resolving (`effect`: which card / effect, see
        effects.h). Returns an index into options, or
        CHOICE_CANCEL.
    */
    int (*choose_target)(
        struct Controller *self,
        GameState *game,
        int player,
        const Target *options,
        int count,
        const PendingEffect *effect);

    /*
        A card was cast (the top of game->stack): respond
        with a spell? Returns a hand index or CHOICE_PASS.
        Only asked when the player has a spell they can cast
        in response. NULL = always pass.
    */
    int (*choose_response)(
        struct Controller *self,
        GameState *game,
        int player);

    /*
        Start of the game: mulligan this opening hand (1) or
        keep it (0)? `taken` = mulligans taken so far (the
        player will put that many cards on the bottom of the
        deck once they keep). NULL = always keep.
    */
    int (*choose_mulligan)(
        struct Controller *self,
        GameState *game,
        int player,
        int taken);

    /*
        After the mulligans: which hand card goes on the
        bottom of the deck (`left` = cards still to put
        there, this one included). Returns a hand index.
        NULL = the dearest card.
    */
    int (*choose_bottom_card)(
        struct Controller *self,
        GameState *game,
        int player,
        int left);

    /*
        Controller-specific data.
    */
    void *data;

} Controller;


Controller human_controller(void);

Controller ai_controller(void);

/*
    The AI's score for `player` in this state (higher is
    better). Exposed for tests and tuning.
*/
double ai_evaluate(
    const GameState *game,
    int player);

#endif
