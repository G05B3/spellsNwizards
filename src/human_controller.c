#define _DEFAULT_SOURCE
#include "controller.h"
#include "effects.h"
#include "selection.h"
#include "card_artwork.h"
#include "board_art.h"
#include "turn.h"
#include "platform.h"
#include "renderer.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

/*
    Pause after an automatic pass, so the message can be
    read.
*/
#define AUTO_PASS_DELAY_MS 900

/*
    Text for player options (highlighted in the info box).
*/
static char player_labels[PLAYER_COUNT][PLAYER_INFO_WIDTH + 1];

/*=========================================================
    Human Controller
===========================================================

    Turns the selection cursor (selection.c) into decisions.
    The rules are checked afterwards by rules.c; this file
    only offers the options that make sense.
=========================================================*/


static Color normal_outline(
    const Card *card)
{
    if (card->card_type == CARD_ENVIRONMENT ||
        card->card_type == CARD_NONE)
    {
        return card->palette[0];
    }

    return CARD_TYPE_COLORS[card->card_type];
}


/*=========================================================
    Inspection mode (I during any selection)
=========================================================*/

/*
    What the human was asked last (restored when inspection
    mode closes) and whose view it is.
*/
static char last_prompt[MAX_PLAYER_NAME + 640];

static bool confirm_concede(
    GameState *game,
    int player);

/*
    select_target in a prompt where the player may concede
    (Q / CONCEDE). Returns the selection, or SELECT_CONCEDE
    only once the player confirmed it (a refusal asks
    again).
*/
static int select_or_concede(
    GameState *game,
    int player,
    const SelectionOption *options,
    int option_count)
{
    for (;;)
    {
        int selected;

        allow_concede(true);
        selected = select_target(options, option_count);
        allow_concede(false);

        if (selected != SELECT_CONCEDE)
            return selected;

        if (confirm_concede(game, player))
            return SELECT_CONCEDE;

        /* the pop-up is gone: back to the prompt */
        if (pass_all_button_visible())
            draw_pass_all_button(WHITE);

        write_event(last_prompt);
        fflush(stdout);
    }
}
static GameState *inspect_game;
static int inspect_player;

static void add_inspectable(
    SelectionOption *out,
    int *count,
    int max,
    BoardPosition position,
    Color color,
    const Card *card,
    const CardInstance *instance)
{
    if (*count >= max || card == NULL)
        return;

    out[*count].position = position;
    out[*count].normal_color = color;
    out[*count].label = NULL;
    out[*count].card = card;
    out[*count].instance = instance;
    out[*count].index = *count;
    (*count)++;
}


/*
    Every card on the board (both sides, artifacts), the
    environment, the stack and the human's hand.
*/
static int collect_inspectable(
    void *context,
    SelectionOption *out,
    int max)
{
    GameState *game = inspect_game;
    int count = 0;

    (void)context;

    if (game == NULL)
        return 0;

    for (int side = PLAYER_COUNT - 1; side >= 0; side--)
    {
        for (int slot = 0; slot < BOARD_SLOTS; slot++)
        {
            const CardInstance *instance = &game->board.cards[side][slot];

            if (instance->active)
                add_inspectable(out, &count, max, board_slots[side][slot],
                                normal_outline(instance->card),
                                instance->card, instance);
        }
    }

    if (game->board.environment.active && game->board.environment.card != NULL)
        add_inspectable(out, &count, max, environment_slot,
                        game->board.environment.card->palette[0],
                        game->board.environment.card, &game->board.environment);

    for (int i = 0; i < game->stack_count; i++)
        add_inspectable(out, &count, max, stack_slots[STACK_SLOTS - 1 - i],
                        MAGENTA, game->stack[i].card, stack_attacker(game, i));

    for (int i = 0; i < MAX_HAND_SIZE && i < HAND_SLOTS; i++)
    {
        const Card *card = game->players[inspect_player].hand[i];

        if (card != NULL)
            add_inspectable(out, &count, max, hand_slots[i],
                            normal_outline(card), card, NULL);
    }

    return count;
}


static void inspection_enter(
    void *context)
{
    (void)context;

    write_event("INSPECTION MODE - move to any card, Enter: inspect it, I / Esc: back");
}


static void inspection_leave(
    void *context)
{
    (void)context;

    write_event(last_prompt);
}


/*
    "Name - Main phase 1: <text>"
*/
static void prompt(
    GameState *game,
    int player,
    const char *text)
{
    InspectionMode mode;

    snprintf(
        last_prompt,
        sizeof(last_prompt),
        "%s - %s: %s",
        game->players[player].name,
        game->phase == PHASE_NONE ? "Opening hand" : phase_name(game->phase),
        text);

    write_event(last_prompt);

    /*
        Any selection that follows can open inspection mode.
    */
    inspect_game = game;
    inspect_player = player;

    mode.collect = collect_inspectable;
    mode.on_enter = inspection_enter;
    mode.on_leave = inspection_leave;
    mode.context = NULL;

    set_inspection_mode(&mode);
}


/*
    Build selection options for targets. Creatures and
    artifacts are outlined on the board; players are
    highlighted in the player info box. `map` receives the
    index in `targets` for each option.
*/
static int target_options(
    GameState *game,
    const Target *targets,
    int count,
    SelectionOption *options,
    int *map)
{
    int option_count = 0;

    for (int i = 0; i < count; i++)
    {
        const CardInstance *instance;

        if (targets[i].kind == TARGET_PLAYER)
        {
            const Player *p = &game->players[targets[i].side];

            format_player_info(
                player_labels[targets[i].side],
                sizeof(player_labels[targets[i].side]),
                p->name, p->hp, p->mana);

            options[option_count].position =
                player_info_slots[targets[i].side];
            options[option_count].normal_color = WHITE;
            options[option_count].label = player_labels[targets[i].side];
            options[option_count].card = NULL;
            options[option_count].instance = NULL;
            options[option_count].index = i;

            map[option_count] = i;
            option_count++;
            continue;
        }

        if (targets[i].kind != TARGET_CREATURE &&
            targets[i].kind != TARGET_ARTIFACT)
        {
            continue;
        }

        instance =
            &game->board.cards[targets[i].side][targets[i].slot];

        options[option_count].position =
            board_slots[targets[i].side][targets[i].slot];

        options[option_count].normal_color =
            normal_outline(instance->card);

        options[option_count].label = NULL;
        options[option_count].card = instance->card;
        options[option_count].instance = instance;
        options[option_count].index = i;

        map[option_count] = i;

        option_count++;
    }

    return option_count;
}


/*=========================================================
    Main Phase
=========================================================*/

static int human_choose_card_to_cast(
    Controller *self,
    GameState *game,
    int player)
{
    Player *p = &game->players[player];
    SelectionOption options[MAX_HAND_SIZE + 1];
    int option_count = 0;
    int selected;
    bool can_use_artifact = can_activate(game, player) == ACTION_OK;

    (void)self;

    flush_pending_input();

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (p->hand[i] == NULL)
            continue;

        options[option_count].position = hand_slots[i];
        options[option_count].normal_color = normal_outline(p->hand[i]);
        options[option_count].label = NULL;
        options[option_count].card = p->hand[i];
        options[option_count].instance = NULL;
        options[option_count].index = i;

        option_count++;
    }

    /*
        The artifact, if its ability can be used now.
    */
    if (can_use_artifact)
    {
        CardInstance *artifact = &game->board.cards[player][ARTIFACT_SLOT];

        options[option_count].position = board_slots[player][ARTIFACT_SLOT];
        options[option_count].normal_color = normal_outline(artifact->card);
        options[option_count].label = NULL;
        options[option_count].card = artifact->card;
        options[option_count].instance = artifact;
        options[option_count].index = CHOICE_ACTIVATE;

        option_count++;
    }

    prompt(game, player,
           can_use_artifact
               ? "choose a card to cast, or your artifact to activate it (I: inspect, P: pass, Q: concede)"
               : "choose a card to cast (I: inspect, P: pass, Q: concede)");

    selected = select_or_concede(game, player, options, option_count);

    if (selected == SELECT_CONCEDE)
        return CHOICE_CONCEDE;

    if (selected == SELECT_PASS)
        return CHOICE_PASS;

    if (selected < 0)
        return CHOICE_CANCEL;

    return options[selected].index;
}


/*=========================================================
    Attack Phase
=========================================================*/

static int human_choose_attack(
    Controller *self,
    GameState *game,
    int player,
    SlotRef *attacker,
    Target *target)
{
    SelectionOption options[BOARD_SLOTS];
    int option_count = 0;
    int selected;

    Target targets[MAX_TARGETS];
    SelectionOption target_opts[MAX_TARGETS];
    int map[MAX_TARGETS];
    int target_count;
    int target_option_count;

    (void)self;

    flush_pending_input();

    /*
        1. Attacker.
    */
    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        SlotRef ref;

        ref.side = player;
        ref.slot = slot;

        if (can_attack(game, ref) != ACTION_OK)
            continue;

        options[option_count].position = board_slots[player][slot];
        options[option_count].normal_color =
            normal_outline(game->board.cards[player][slot].card);
        options[option_count].label = NULL;
        options[option_count].card = game->board.cards[player][slot].card;
        options[option_count].instance = &game->board.cards[player][slot];
        options[option_count].index = slot;

        option_count++;
    }

    if (option_count == 0)
    {
        prompt(game, player, "no creature can attack");
        sleep_ms(AUTO_PASS_DELAY_MS);

        return CHOICE_PASS;
    }

    prompt(game, player, "choose an attacker (I: inspect, P: pass, Q: concede)");

    selected = select_or_concede(game, player, options, option_count);

    if (selected == SELECT_CONCEDE)
        return CHOICE_CONCEDE;

    if (selected == SELECT_PASS)
        return CHOICE_PASS;

    if (selected < 0)
        return CHOICE_CANCEL;

    attacker->side = player;
    attacker->slot = options[selected].index;

    /*
        2. Target.
    */
    target_count = find_attack_targets(
        game, *attacker, targets, MAX_TARGETS);

    target_option_count = target_options(
        game, targets, target_count, target_opts, map);

    if (target_option_count == 0)
    {
        prompt(game, player, "nothing to attack");
        return CHOICE_CANCEL;
    }

    prompt(game, player,
           game->board.cards[player][attacker->slot].healer ?
           "choose who to heal (I: inspect, Esc: back)" :
           "choose a target (I: inspect, Esc: back)");

    selected = select_target(target_opts, target_option_count);

    if (selected < 0)
        return CHOICE_CANCEL;

    *target = targets[map[selected]];

    return 1;
}


/*=========================================================
    Targets
=========================================================*/

static int human_choose_target(
    Controller *self,
    GameState *game,
    int player,
    const Target *targets,
    int count,
    const PendingEffect *effect)
{
    SelectionOption options[MAX_TARGETS];
    int map[MAX_TARGETS];
    char text[512];
    char rules[192];
    int option_count;
    int selected;

    (void)self;

    flush_pending_input();

    if (count > MAX_TARGETS)
        count = MAX_TARGETS;

    option_count = target_options(
        game, targets, count, options, map);

    describe_effect(pending_effect(effect), rules, sizeof(rules));

    snprintf(text, sizeof(text), "%s - %s. Choose a target (I: inspect)",
             effect != NULL && effect->card != NULL ? effect->card->name : "Effect",
             rules);

    prompt(game, player, text);

    /*
        The card has already been paid for: no cancelling.
    */
    do
    {
        selected = select_target(options, option_count);
    }
    while (selected < 0);

    return map[selected];
}


/*=========================================================
    Responses
=========================================================*/

/*
    O / PASS ALL: no more response prompts until the end of
    this turn (round + current player). Reset for each game
    (human_controller()).
*/
static struct
{
    bool active;
    const GameState *game;
    int round;
    int player;
} pass_all;


/*
    Offer the spells that can be cast in response, plus the
    cards on the stack (to inspect them; picking one does
    nothing).
*/
static int human_choose_response(
    Controller *self,
    GameState *game,
    int player)
{
    Player *p = &game->players[player];
    SelectionOption options[MAX_HAND_SIZE + MAX_STACK_DEPTH];
    const StackEntry *top = &game->stack[game->stack_count - 1];
    int option_count = 0;
    int spell_count = 0;
    char text[1024];

    (void)self;

    if (pass_all.active && pass_all.game == game &&
        pass_all.round == game->round && pass_all.player == game->current_player)
    {
        return CHOICE_PASS;
    }

    flush_pending_input();

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (can_cast(game, player, i) != ACTION_OK)
            continue;

        options[option_count].position = hand_slots[i];
        options[option_count].normal_color = normal_outline(p->hand[i]);
        options[option_count].label = NULL;
        options[option_count].card = p->hand[i];
        options[option_count].instance = NULL;
        options[option_count].index = i;
        option_count++;
        spell_count++;
    }

    if (spell_count == 0)
        return CHOICE_PASS;

    for (int i = game->stack_count - 1; i >= 0; i--)
    {
        options[option_count].position = stack_slots[STACK_SLOTS - 1 - i];
        options[option_count].normal_color = MAGENTA;
        options[option_count].label = NULL;
        options[option_count].card = game->stack[i].card;
        options[option_count].instance = stack_attacker(game, i);
        options[option_count].index = CHOICE_CANCEL;
        option_count++;
    }

    if (top->is_attack)
    {
        const char *target_name = top->attack_target.kind == TARGET_PLAYER
            ? game->players[top->attack_target.side].name
            : game->board.cards[top->attack_target.side][top->attack_target.slot].card->name;

        snprintf(text, sizeof(text),
                 "%s attacks %s. Respond with a spell? (I: inspect, P/Esc: pass, O: pass all this turn)",
                 top->card->name, target_name);
    }
    else
    {
        snprintf(text, sizeof(text),
                 "%s casts %s. Respond with a spell? (I: inspect, P/Esc: pass, O: pass all this turn)",
                 game->players[top->caster].name, top->card->name);
    }

    if (platform_is_graphical())
        draw_pass_all_button(WHITE);

    allow_pass_all(true);

    for (;;)
    {
        int selected;

        prompt(game, player, text);
        selected = select_or_concede(game, player, options, option_count);

        if (selected == SELECT_CONCEDE)
        {
            allow_pass_all(false);
            hide_pass_all_button();
            fflush(stdout);
            return CHOICE_CONCEDE;
        }

        if (selected == SELECT_PASS_ALL)
        {
            pass_all.active = true;
            pass_all.game = game;
            pass_all.round = game->round;
            pass_all.player = game->current_player;
        }

        if (selected < 0)
        {
            allow_pass_all(false);
            hide_pass_all_button();
            fflush(stdout);
            return CHOICE_PASS;
        }

        if (options[selected].index >= 0)
        {
            allow_pass_all(false);
            hide_pass_all_button();
            fflush(stdout);
            return options[selected].index;
        }
    }
}


/*=========================================================
    Mulligan
=========================================================*/

/*
    The hand cards as options (to inspect them; picking one
    returns CHOICE_CANCEL unless `pickable`).
*/
static int hand_options(
    GameState *game,
    int player,
    SelectionOption *options,
    bool pickable)
{
    Player *p = &game->players[player];
    int count = 0;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (p->hand[i] == NULL)
            continue;

        options[count].position = hand_slots[i];
        options[count].normal_color = normal_outline(p->hand[i]);
        options[count].label = NULL;
        options[count].card = p->hand[i];
        options[count].instance = NULL;
        options[count].index = pickable ? i : CHOICE_CANCEL;
        count++;
    }

    return count;
}


/*
    A pop-up box in the middle of the (still empty) board
    explains the choice, with KEEP HAND / MULLIGAN buttons;
    the hand below can still be inspected. P also keeps.
    The box is removed by redrawing the screen.
*/
#define MULLIGAN_BOX_WIDTH  64
#define MULLIGAN_BOX_HEIGHT 9

static void popup_line(
    BoardPosition inner,
    int row,
    Color color,
    const char *text)
{
    draw_text(inner.x + (MULLIGAN_BOX_WIDTH - (int)strlen(text)) / 2,
              inner.y + row, color, "%s", text);
}

/*
    "Concede this game?" in a pop-up: CONCEDE or KEEP
    PLAYING (P / Esc keep playing too). The board is
    redrawn afterwards.
*/
static bool confirm_concede(
    GameState *game,
    int player)
{
    static const char *labels[2] = { "[ KEEP PLAYING ]", "[ CONCEDE ]" };
    SelectionOption options[2];
    BoardPosition inner;
    char line[MAX_PLAYER_NAME + 32];
    bool concede = false;

    flush_pending_input();

    inner = draw_popup(MULLIGAN_BOX_WIDTH, 7, "CONCEDE", CONCEDE_BUTTON_COLOR);

    popup_line(inner, 1, WHITE, "Concede this game?");
    snprintf(line, sizeof(line), "%s wins.", game->players[1 - player].name);
    popup_line(inner, 3, GRAY, line);

    for (int i = 0; i < 2; i++)
    {
        options[i].position.x = inner.x + MULLIGAN_BOX_WIDTH / 4 * (1 + 2 * i) -
                                (int)strlen(labels[i]) / 2;
        options[i].position.y = inner.y + 5;
        options[i].normal_color = i == 1 ? CONCEDE_BUTTON_COLOR : WHITE;
        options[i].label = labels[i];
        options[i].card = NULL;
        options[i].instance = NULL;
        options[i].index = i;

        draw_text(options[i].position.x, options[i].position.y,
                  options[i].normal_color, "%s", labels[i]);
    }

    reset_color();

    write_event("Concede? (A/D: choose, Enter: confirm, P/Esc: keep playing)");

    concede = select_target(options, 2) == 1;

    render_full(game);

    return concede;
}


static int human_choose_mulligan(
    Controller *self,
    GameState *game,
    int player,
    int taken)
{
    static const char *labels[2] = { "[ KEEP HAND ]", "[ MULLIGAN ]" };
    SelectionOption options[2 + MAX_HAND_SIZE];
    BoardPosition inner;
    char line[96];
    int left = MAX_MULLIGANS - taken;
    int choice = 0;

    (void)self;

    flush_pending_input();

    inner = draw_popup(MULLIGAN_BOX_WIDTH, MULLIGAN_BOX_HEIGHT,
                       taken == 0 ? "OPENING HAND" : "NEW HAND", LIGHT_YELLOW);

    popup_line(inner, 1, WHITE, taken == 0
               ? "Keep your opening hand, or take a mulligan?"
               : "Keep this hand, or take another mulligan?");

    if (taken == 0)
        snprintf(line, sizeof(line), "KEEP HAND: start the game with these %d cards.",
                 OPENING_HAND_SIZE);
    else
        snprintf(line, sizeof(line), "KEEP HAND: then put %d card%s on the bottom of your deck.",
                 taken, taken == 1 ? "" : "s");

    popup_line(inner, 3, GRAY, line);

    snprintf(line, sizeof(line), "MULLIGAN: shuffle them back, draw %d, keep %d.",
             OPENING_HAND_SIZE, OPENING_HAND_SIZE - taken - 1);
    popup_line(inner, 4, GRAY, line);

    snprintf(line, sizeof(line), "Mulligans left: %d", left);
    popup_line(inner, 5, GRAY, line);

    for (int i = 0; i < 2; i++)
    {
        options[i].position.x = inner.x + MULLIGAN_BOX_WIDTH / 4 * (1 + 2 * i) -
                                (int)strlen(labels[i]) / 2;
        options[i].position.y = inner.y + 7;
        options[i].normal_color = WHITE;
        options[i].label = labels[i];
        options[i].card = NULL;
        options[i].instance = NULL;
        options[i].index = i;

        draw_text(options[i].position.x, options[i].position.y,
                  WHITE, "%s", labels[i]);
    }

    reset_color();

    for (;;)
    {
        int selected;
        int count = 2 + hand_options(game, player, options + 2, false);

        prompt(game, player, "keep this hand or take a mulligan? (A/D: choose, I: inspect, P: keep)");
        selected = select_target(options, count);

        if (selected == SELECT_PASS)
            break;

        if (selected >= 0 && options[selected].index >= 0)
        {
            choice = options[selected].index;
            break;
        }
    }

    /*
        Remove the box: the board is redrawn from the game
        state.
    */
    render_full(game);

    return choice;
}


static int human_choose_bottom_card(
    Controller *self,
    GameState *game,
    int player,
    int left)
{
    SelectionOption options[MAX_HAND_SIZE];
    char text[160];
    int count;

    (void)self;

    flush_pending_input();

    count = hand_options(game, player, options, true);

    snprintf(text, sizeof(text),
             "choose a card to put on the bottom of your deck (%d left; I: inspect)", left);

    for (;;)
    {
        int selected;

        prompt(game, player, text);
        selected = select_target(options, count);

        if (selected >= 0)
            return options[selected].index;
    }
}


Controller human_controller(void)
{
    Controller controller;

    controller.name = "Human";
    controller.interactive = true;
    controller.choose_card_to_cast = human_choose_card_to_cast;
    controller.choose_attack = human_choose_attack;
    controller.choose_target = human_choose_target;
    controller.choose_response = human_choose_response;
    controller.choose_mulligan = human_choose_mulligan;
    controller.choose_bottom_card = human_choose_bottom_card;

    pass_all.active = false;
    controller.data = NULL;

    return controller;
}
