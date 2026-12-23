#define _DEFAULT_SOURCE
#include "renderer.h"
#include "rules.h"
#include "card_artwork.h"
#include "board_art.h"
#include "access.h"
#include "turn.h"
#include "effects.h"
#include "platform.h"

#include <stdio.h>
#include <unistd.h>


typedef struct
{
    int viewer;

} RendererState;

static RendererState renderer_state;


/*=========================================================
    Helpers
=========================================================*/

static void pause_ms(
    int ms)
{
    sleep_ms(ms);
}


static void log_line(
    const char *format,
    const char *a,
    const char *b,
    int n)
{
    char message[512];

    /*
        Formats used here take up to two strings and one
        number, in that order.
    */
    if (b != NULL)
        snprintf(message, sizeof(message), format, a, b, n);
    else
        snprintf(message, sizeof(message), format, a, n);

    write_event(message);
}


static void draw_slot(
    GameState *game,
    int side,
    int slot)
{
    const CardInstance *instance =
        &game->board.cards[side][slot];

    if (instance->active)
    {
        draw_cardInstance(
            board_slots[side][slot].x,
            board_slots[side][slot].y,
            instance);
    }
    else
    {
        delete_card(
            board_slots[side][slot].x,
            board_slots[side][slot].y);
    }
}


/*
    The attacker's outline in ATTACK_HIGHLIGHT_COLOR and the
    target's (a creature's outline, or the player's line in
    the info box) in TARGET_HIGHLIGHT_COLOR; on = false puts
    them back.
*/
static void draw_info(GameState *game);

#define ATTACK_HIGHLIGHT_COLOR ORANGE
#define TARGET_HIGHLIGHT_COLOR RED

static void highlight_attack(
    GameState *game,
    const GameEvent *event,
    bool on)
{
    int side = event->source.side;
    int slot = event->source.slot;

    if (side >= 0 && side < PLAYER_COUNT && slot >= 0 && slot < BOARD_SLOTS &&
        game->board.cards[side][slot].active)
    {
        if (on)
            draw_outline(board_slots[side][slot].x, board_slots[side][slot].y,
                         ATTACK_HIGHLIGHT_COLOR);
        else
            draw_slot(game, side, slot);
    }

    if (event->card == NULL)
    {
        int player = event->player;

        if (player < 0 || player >= PLAYER_COUNT)
            return;

        if (on)
        {
            char line[PLAYER_INFO_WIDTH + 1];

            format_player_info(line, sizeof(line), game->players[player].name,
                               game->players[player].hp, game->players[player].mana);
            draw_text(player_info_slots[player].x, player_info_slots[player].y,
                      TARGET_HIGHLIGHT_COLOR, "%s", line);
            reset_color();
        }
        else
        {
            draw_info(game);
        }
    }
    else
    {
        int target_side = event->target.side;
        int target_slot = event->target.slot;

        if (target_side < 0 || target_side >= PLAYER_COUNT ||
            target_slot < 0 || target_slot >= BOARD_SLOTS ||
            !game->board.cards[target_side][target_slot].active)
        {
            return;
        }

        if (on)
            draw_outline(board_slots[target_side][target_slot].x,
                         board_slots[target_side][target_slot].y,
                         TARGET_HIGHLIGHT_COLOR);
        else
            draw_slot(game, target_side, target_slot);
    }

    fflush(stdout);
}


static void draw_hand_slot(
    GameState *game,
    int player,
    int hand_index)
{
    const Card *card;

    if (player != renderer_state.viewer ||
        hand_index < 0 || hand_index >= HAND_SLOTS)
    {
        return;
    }

    card = game->players[player].hand[hand_index];

    if (card != NULL)
    {
        draw_card(
            hand_slots[hand_index].x,
            hand_slots[hand_index].y,
            card);
    }
    else
    {
        delete_card(
            hand_slots[hand_index].x,
            hand_slots[hand_index].y);
    }
}


/*
    Stack entry `index` (0 = bottom) is drawn in the lowest
    stack slot, responses above it. Empty entries are
    cleared.
*/
static void draw_stack_slot(
    GameState *game,
    int index)
{
    int slot = STACK_SLOTS - 1 - index;

    if (index < 0 || index >= STACK_SLOTS)
        return;

    if (index < game->stack_count && game->stack[index].is_attack)
        draw_cardInstance_as(stack_slots[slot].x, stack_slots[slot].y,
                             stack_attacker(game, index), "Attack", ATTACK_HIGHLIGHT_COLOR);
    else if (index < game->stack_count)
        draw_card(stack_slots[slot].x, stack_slots[slot].y, game->stack[index].card);
    else
        delete_card(stack_slots[slot].x, stack_slots[slot].y);
}


static void draw_info(
    GameState *game)
{
    draw_players_info(
        game->players[PLAYER_ONE].name,
        game->players[PLAYER_ONE].hp,
        game->players[PLAYER_ONE].mana,
        game->players[PLAYER_TWO].name,
        game->players[PLAYER_TWO].hp,
        game->players[PLAYER_TWO].mana);
}


static const char *player_name(
    GameState *game,
    int player)
{
    if (player < 0 || player >= PLAYER_COUNT)
        return "?";

    return game->players[player].name;
}


/*=========================================================
    Event Listener
=========================================================*/

static void on_event(
    GameState *game,
    const GameEvent *event,
    void *context)
{
    const char *name =
        event->card != NULL ? event->card->name : "?";

    const char *source =
        event->source_card != NULL ? event->source_card->name : "?";

    (void)context;

    switch (event->type)
    {
    case EV_CARD_DRAWN:
    case EV_CARD_ADDED_TO_HAND:
    case EV_CARD_DISCARDED:
        draw_hand_slot(game, event->player, event->hand_index);
        break;

    case EV_CARD_LOST:
        log_line("%s's hand is full: %s is annihilated",
                 player_name(game, event->player), name, 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_DECK_SHUFFLED:
        break;

    case EV_MULLIGAN:
        for (int i = 0; i < HAND_SLOTS; i++)
            draw_hand_slot(game, event->player, i);

        log_line("%s takes a mulligan (%d)",
                 player_name(game, event->player), NULL, event->amount);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_CARD_TO_BOTTOM:
        draw_hand_slot(game, event->player, event->hand_index);

        if (event->player == renderer_state.viewer)
            log_line("%s puts %s on the bottom of the deck",
                     player_name(game, event->player), name, 0);
        else
            log_line("%s puts a card on the bottom of the deck",
                     player_name(game, event->player), NULL, 0);

        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_CARD_CAST:
        draw_hand_slot(game, event->player, event->hand_index);
        draw_stack_slot(game, event->amount);

        if (event->amount > 0)
            log_line("%s responds with %s",
                     player_name(game, event->player), name, 0);
        else
            log_line("%s casts %s",
                     player_name(game, event->player), name, 0);

        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_CARD_RESOLVED:
        draw_stack_slot(game, event->amount);
        break;

    case EV_CARD_COUNTERED:
        log_line("%s counters %s", source, name, 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_SPELL_REFLECTED:
        if (event->amount > 0)
            log_line("%s reflects %s back at its caster", source, name, 0);
        else
            log_line("%s nullifies %s", source, name, 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_ACTION_FAILED:
        if (event->player == renderer_state.viewer)
        {
            write_event(action_result_text(event->amount));
            pause_ms(RENDER_EVENT_DELAY_MS);
        }
        break;

    case EV_CARD_ENTERED:
        draw_slot(game, event->target.side, event->target.slot);

        if (event->amount == ENTER_SPAWNED)
        {
            log_line("%s appears", name, NULL, 0);
            pause_ms(RENDER_EVENT_DELAY_MS / 2);
        }
        break;

    case EV_ENVIRONMENT_CHANGED:
        /*
            The board outline takes the environment's colour.
        */
        render_full(game);

        /*
            The environment's theme (assets/audio/<card
            name>), or the battle theme if it has none.
        */
        if (event->card == NULL || !play_music(event->card->name))
            play_music(MUSIC_BATTLE);

        log_line("The environment is now %s", name, NULL, 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_ARTIFACT_ACTIVATED:
        draw_slot(game, event->target.side, event->target.slot);
        log_line("%s activates %s", game->players[event->player].name, name, 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_USAGE_CHANGED:
        draw_slot(game, event->target.side, event->target.slot);

        if (event->amount == 0)
        {
            log_line("%s has no Usage left", name, NULL, 0);
            pause_ms(RENDER_EVENT_DELAY_MS);
        }
        break;

    case EV_CARD_LEFT_BOARD:
        draw_slot(game, event->target.side, event->target.slot);

        if (event->amount == GRAVE_ANNIHILATED)
            log_line("%s is annihilated", name, NULL, 0);
        else
            log_line("%s dies", name, NULL, 0);

        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_RETURNED_TO_HAND:
        draw_slot(game, event->target.side, event->target.slot);
        log_line("%s returns to %s's hand",
                 name, player_name(game, event->player), 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_ATTACK_DECLARED:
        /*
            card == NULL: the target is a player.
        */
        if (event->card == NULL)
        {
            log_line("%s attacks %s", source,
                     player_name(game, event->player), 0);
        }
        else
        {
            log_line("%s attacks %s", source, name, 0);
        }

        /*
            The attack goes on the stack. The attacker and its
            target (outline / player line) stay highlighted
            until it resolves, for both players.
        */
        draw_stack_slot(game, event->amount);
        highlight_attack(game, event, true);
        pause_ms(RENDER_ATTACK_DELAY_MS);
        break;

    case EV_ATTACK_FIZZLED:
        log_line("%s's attack is stopped", source, NULL, 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_ATTACK_RESOLVED:
        highlight_attack(game, event, false);
        draw_stack_slot(game, event->amount);
        break;

    case EV_DAMAGED:
        draw_slot(game, event->target.side, event->target.slot);

        if (event->damage.cause == DAMAGE_STATUS)
        {
            {
                char message[512];

                snprintf(message, sizeof(message),
                         "%s takes %d damage (%s)", name,
                         event->amount, status_name(event->damage.status));

                write_event(message);
            }
        }
        else if (event->damage.cause == DAMAGE_REFLECTED)
        {
            log_line("%s takes %d reflected damage", name, NULL, event->amount);
        }
        else
        {
            log_line("%s takes %d damage", name, NULL, event->amount);
        }

        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_DAMAGE_PREVENTED:
        if (game->board.cards[event->target.side][event->target.slot]
                .current_status[STATUS_INVINCIBILITY] > 0)
        {
            log_line("%s is invincible!", name, NULL, 0);
        }
        else
        {
            log_line("%s is immune!", name, NULL, 0);
        }

        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_STATUS_APPLIED:
        draw_slot(game, event->target.side, event->target.slot);
        log_line("%s gets %s %d", name, status_name(event->status), event->amount);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_STATUS_REMOVED:
        /*
            Counters ticking down are only redrawn; a status
            ending gets a log line.
        */
        draw_slot(game, event->target.side, event->target.slot);

        if (game->board.cards[event->target.side][event->target.slot]
                .current_status[event->status] == 0)
        {
            log_line("%s is no longer affected by %s", name,
                     status_name(event->status), 0);
            pause_ms(RENDER_EVENT_DELAY_MS / 2);
        }
        break;

    case EV_STATUS_RESISTED:
        log_line("%s resists %s", name, status_name(event->status), 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_PARRIED:
        log_line("%s parries %s's attack!", name, source, 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_EFFECT_TRIGGERED:
    case EV_EFFECT_FIZZLED:
    {
        char rules[256];
        char message[512];
        const Effect *effect =
            event->card != NULL &&
            event->amount >= 0 &&
            event->amount < event->card->effect_count
                ? &event->card->effects[event->amount]
                : NULL;

        describe_effect(effect, rules, sizeof(rules));

        snprintf(message, sizeof(message),
                 event->type == EV_EFFECT_FIZZLED ? "%s - %s (no effect)" : "%s - %s",
                 name, rules);

        write_event(message);
        pause_ms(RENDER_EVENT_DELAY_MS * 3 / 2);
        break;
    }

    case EV_ABILITY_GAINED:
        draw_slot(game, event->target.side, event->target.slot);
        log_line("%s gains a new ability from %s", name,
                 event->source_card != NULL ? event->source_card->name : "an effect", 0);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_HEALED:
        draw_slot(game, event->target.side, event->target.slot);
        log_line("%s heals %d HP", name, NULL, event->amount);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_HP_GAINED:
        draw_slot(game, event->target.side, event->target.slot);
        log_line("%s gains %d HP", name, NULL, event->amount);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_ATK_CHANGED:
        draw_slot(game, event->target.side, event->target.slot);
        log_line("%s's ATK changes by %+d", name, NULL, event->amount);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_PLAYER_DAMAGED:
        draw_info(game);
        log_line(event->damage.cause == DAMAGE_HP_COST ? "%s pays %d HP" : "%s takes %d damage",
                 player_name(game, event->player), NULL, event->amount);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_PLAYER_HEALED:
        draw_info(game);
        log_line("%s heals %d HP",
                 player_name(game, event->player), NULL, event->amount);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;

    case EV_MANA_CHANGED:
        draw_info(game);
        break;

    case EV_TURN_START:
    {
        char message[MAX_PLAYER_NAME + 64];

        draw_round_number(event->amount);

        snprintf(message, sizeof(message), "Round %d: %s's turn",
                 event->amount, player_name(game, event->player));

        write_event(message);
        pause_ms(RENDER_EVENT_DELAY_MS);
        break;
    }

    case EV_PHASE_START:
        /*
            The human's prompts already name the phase; for
            the other player, show it briefly.
        */
        if (event->player != renderer_state.viewer &&
            event->amount != PHASE_DRAW &&
            event->amount != PHASE_END)
        {
            char message[MAX_PLAYER_NAME + 64];

            snprintf(message, sizeof(message), "%s - %s",
                     player_name(game, event->player),
                     phase_name(event->amount));

            write_event(message);
            pause_ms(RENDER_EVENT_DELAY_MS);
        }
        break;

    case EV_GAME_OVER:
        if (event->player == renderer_state.viewer)
            play_music(MUSIC_VICTORY);
        else
            play_music(NULL);

        if (event->amount == GAME_END_DESYNC)
            write_event("GAME OVER - the two games went out of sync. (press any key)");
        else if (event->amount == GAME_END_CONCEDE)
            log_line("GAME OVER - %s concedes. (press any key for the results)",
                     player_name(game, 1 - event->player), NULL, 0);
        else if (event->amount == GAME_END_FORFEIT)
            log_line("GAME OVER - %s left the game. (press any key for the results)",
                     player_name(game, 1 - event->player), NULL, 0);
        else if (event->player < 0)
            write_event("GAME OVER - It's a draw! (press any key for the results)");
        else if (event->amount == GAME_END_GODHOOD)
            log_line("GAME OVER - %s ascends to godhood with 100+ HP and wins! (press any key for the results)",
                     player_name(game, event->player), NULL, 0);
        else
            log_line("GAME OVER - %s wins! (press any key for the results)",
                     player_name(game, event->player), NULL, 0);

        pause_ms(RENDER_EVENT_DELAY_MS * 2);
        break;

    default:
        break;
    }

    /*
        An attacker on the stack whose stats just changed
        (a response): redraw its stack card too.
    */
    for (int i = 0; i < game->stack_count; i++)
    {
        const StackEntry *entry = &game->stack[i];

        if (entry->is_attack &&
            event->target.side == entry->attacker.side &&
            event->target.slot == entry->attacker.slot &&
            event->type != EV_ATTACK_DECLARED)
        {
            draw_stack_slot(game, i);
        }
    }

    fflush(stdout);
}


/*=========================================================
    Public
=========================================================*/

void renderer_attach(
    GameState *game,
    int viewer)
{
    renderer_state.viewer = viewer;

    /*
        The viewer's side is drawn at the bottom.
    */
    set_board_view(viewer);

    add_event_listener(game, on_event, &renderer_state);
}


void renderer_detach(
    GameState *game)
{
    remove_event_listener(game, on_event);
}


void render_full(
    GameState *game)
{
    CardInstance *environment;

    clear_screen();

    environment = get_environment(&game->board);

    draw_board(environment != NULL ? &environment->card->palette[0] : NULL);

    if (game->round > 0)
        draw_round_number(game->round);

    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        for (int slot = 0; slot < BOARD_SLOTS; slot++)
        {
            if (game->board.cards[side][slot].active)
                draw_slot(game, side, slot);
        }
    }

    if (environment != NULL)
    {
        draw_card(
            environment_slot.x,
            environment_slot.y,
            environment->card);
    }

    for (int i = 0; i < HAND_SLOTS; i++)
        draw_hand_slot(game, renderer_state.viewer, i);

    for (int i = 0; i < game->stack_count; i++)
        draw_stack_slot(game, i);

    draw_info(game);

    if (platform_is_graphical())
    {
        draw_pass_button(WHITE);
        draw_concede_button(CONCEDE_BUTTON_COLOR);
    }

    fflush(stdout);
}
