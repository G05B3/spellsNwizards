#include "board_art.h"

#include <stdio.h>
#include <string.h>

#include "access.h"

/*=========================================================*
    Configuration
=========================================================*/

BoardPosition board_slots[2][BOARD_SLOTS];
BoardPosition hand_slots[HAND_SLOTS];
BoardPosition stack_slots[STACK_SLOTS];
BoardPosition environment_slot;
BoardPosition player_info_slots[2];
BoardPosition inspection_slot;

/*
    Which game side is drawn at the bottom (the viewer's).
    Everything is positioned through board_slots[side] /
    player_info_slots[side], so swapping their coordinates
    flips the whole board.
*/
static int bottom_side = PLAYER_SIDE;

void set_board_view(
    int side)
{
    bottom_side = side == OPPONENT_SIDE ? OPPONENT_SIDE : PLAYER_SIDE;
}

int board_bottom_side(void)
{
    return bottom_side;
}

static int round_box_x;
static int round_box_y;
#define ROUND_BOX_WIDTH 20

static int event_x;
static int event_y;

/*=========================================================*
    Generic Box
=========================================================*/

static void draw_box(
    int x,
    int y,
    int width,
    int height,
    Color color)
{
    int i;

    set_color(color);

    /*
        Top.
    */
    gotoxy(x, y);

    printf("%s", LTL);

    for (i = 0; i < width; i++)
        printf("%s", LHZ);

    printf("%s", LTR);

    /*
        Sides.
    */
    for (i = 1; i <= height; i++)
    {
        gotoxy(x, y + i);
        printf("%s", LVL);

        gotoxy(x + width + 1, y + i);
        printf("%s", LVL);
    }

    /*
        Bottom.
    */
    gotoxy(x, y + height + 1);

    printf("%s", LBL);

    for (i = 0; i < width; i++)
        printf("%s", LHZ);

    printf("%s", LBR);

    reset_color();
}

static void draw_box_double(
    int x,
    int y,
    int width,
    int height,
    Color color)
{
    int i;

    set_color(color);

    /*
        Top.
    */
    gotoxy(x, y);

    printf("%s", TL);

    for (i = 0; i < width; i++)
        printf("%s", HZ);

    printf("%s", TR);

    /*
        Sides.
    */
    for (i = 1; i <= height; i++)
    {
        gotoxy(x, y + i);
        printf("%s", VL);

        gotoxy(x + width + 1, y + i);
        printf("%s", VL);
    }

    /*
        Bottom.
    */
    gotoxy(x, y + height + 1);

    printf("%s", BL);

    for (i = 0; i < width; i++)
        printf("%s", HZ);

    printf("%s", BR);

    reset_color();
}

/*=========================================================*
    Centered Label
=========================================================*/

static void draw_label(
    int x,
    int y,
    int width,
    const char *text,
    Color color)
{
    int len = 0;

    while (text[len] != '\0')
        len++;

    set_color(color);

    gotoxy(
        x + width / 2 - len / 2,
        y);

    printf("%s", text);

    reset_color();
}

/*=========================================================*
    Main Board
*=========================================================*/

/*
    Draws the complete 2 x 5 board:

        ┌─────┬─────┬─────┬─────┬─────┐
        │     │     │     │     │     │
        │     │     │     │     │     │
        ├─────┼─────┼─────┼─────┼─────┤
        │     │     │     │     │     │
        │     │     │     │     │     │
        └─────┴─────┴─────┴─────┴─────┘

    The first column is the artifact slot.
    The remaining four columns are creature slots.

    The middle separator is shared between the
    opponent and player sides.
*/

static void draw_board_grid(
    int x,
    int y,
    Color opponent_color,
    Color player_color)
{
    int i;
    int j;

    /*
        ---------------------------------------------------
        Top border
        ---------------------------------------------------
    */

    set_color(opponent_color);

    gotoxy(x, y);
    printf("%s", LTL);

    for (i = 0; i < BOARD_SLOTS; i++)
    {
        for (j = 0; j < SLOT_WIDTH - 1; j++)
            printf("%s", LHZ);

        if (i < BOARD_SLOTS - 1)
            printf("%s", LC1);
    }

    printf("%s", LTR);

    /*
        ---------------------------------------------------
        Vertical separators — upper half
        ---------------------------------------------------
    */

    for (i = 1; i <= SLOT_HEIGHT; i++)
    {
        gotoxy(x, y + i);
        printf("%s", LVL);

        for (j = 1; j < BOARD_SLOTS; j++)
        {
            gotoxy(
                x + SLOT_WIDTH * j,
                y + i);

            printf("%s", LVL);
        }

        gotoxy(
            x + BOARD_WIDTH + 1,
            y + i);

        printf("%s", LVL);
    }

    /*
        ---------------------------------------------------
        Middle separator
        ---------------------------------------------------
    */

    set_color(player_color);

    gotoxy(
        x,
        y + SLOT_HEIGHT + 1);

    printf("%s", LD1);

    for (i = 0; i < BOARD_SLOTS; i++)
    {
        for (j = 0; j < SLOT_WIDTH - 1; j++)
            printf("%s", LHZ);

        if (i < BOARD_SLOTS - 1)
            printf("%s", LCR);
    }

    printf("%s", LD2);

    /*
        ---------------------------------------------------
        Vertical separators — lower half
        ---------------------------------------------------
    */

    for (i = SLOT_HEIGHT + 2;
         i < SLOT_HEIGHT * 2 + 2;
         i++)
    {
        gotoxy(x, y + i);
        printf("%s", LVL);

        for (j = 1; j < BOARD_SLOTS; j++)
        {
            gotoxy(
                x + SLOT_WIDTH * j,
                y + i);

            printf("%s", LVL);
        }

        gotoxy(
            x + BOARD_WIDTH + 1,
            y + i);

        printf("%s", LVL);
    }

    /*
        ---------------------------------------------------
        Bottom border
        ---------------------------------------------------
    */

    gotoxy(
        x,
        y + SLOT_HEIGHT * 2 + 2);

    printf("%s", LBL);

    for (i = 0; i < BOARD_SLOTS; i++)
    {
        for (j = 0; j < SLOT_WIDTH - 1; j++)
            printf("%s", LHZ);

        if (i < BOARD_SLOTS - 1)
            printf("%s", LC2);
    }

    printf("%s", LBR);

    reset_color();
}

/*=========================================================*
    Player Hand
=========================================================*/

static void draw_hand(
    int x,
    int y)
{
    int i;
    int j;
    int width;

    width =
        HAND_SLOTS * SLOT_WIDTH - 1;

    set_color(CYAN);

    /*
        Top.
    */
    gotoxy(x, y);

    printf("%s", LTL);

    for (i = 0; i < width; i++)
        printf("%s", LHZ);

    printf("%s", LTR);

    /*
        Sides.
    */
    for (i = 1; i <= SLOT_HEIGHT; i++)
    {
        gotoxy(x, y + i);
        printf("%s", LVL);

        gotoxy(
            x + width + 1,
            y + i);

        printf("%s", LVL);
    }

    /*
        Internal separators.
    */
    for (i = 1; i < HAND_SLOTS; i++)
    {
        gotoxy(
            x + SLOT_WIDTH * i,
            y);

        printf("%s", LC1);

        gotoxy(
            x + SLOT_WIDTH * i,
            y + CHEIGHT + 2);

        printf("%s", LC2);

        for (j = 1; j <= SLOT_HEIGHT; j++)
        {
            gotoxy(
                x + SLOT_WIDTH * i,
                y + j);

            printf("%s", LVL);
        }
    }

    /*
        Bottom.
    */
    gotoxy(
        x,
        y + SLOT_HEIGHT + 1);

    printf("%s", LBL);

    for (i = 0; i < width; i++){
        if ((i+1) % SLOT_WIDTH == 0)
            printf("%s", LC2);
        else
            printf("%s", LHZ);
    }

    printf("%s", LBR);

    reset_color();
}

/*=========================================================*
    Environment Slot
=========================================================*/

static void draw_environment_slot(
    int x,
    int y)
{
    /*
        Name box
        -------------------------------------------------
        ╔════════════════════╗
        ║    ENVIRONMENT     ║
        ╚════════════════════╝
    */

    draw_box_double(
        x,
        y - 3,
        SLOT_WIDTH - 1,
        1,
        GREEN);

    draw_label(
        x + 1,
        y - 2,
        SLOT_WIDTH - 1,
        "ENVIRONMENT",
        GREEN);


    /*
        Card slot
        -------------------------------------------------
        ┌────────────────────┐
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        │                    │
        └────────────────────┘
    */

    draw_box(
        x,
        y,
        SLOT_WIDTH - 1,
        SLOT_HEIGHT,
        WHITE);
}

/*=========================================================*
    Reaction Stack
=========================================================*/

static void draw_stack(
    int x,
    int y)
{
    int i;

    draw_box_double(x, y - 3, STACK_WIDTH, 1, MAGENTA);

    /*
        Label.
    */
    draw_label(
        x + 2,
        y - 2,
        STACK_WIDTH,
        "REACTION STACK",
        MAGENTA);

    /*
        Three card-sized slots.
    */
    for (i = 0; i < STACK_SLOTS; i++)
    {
        draw_box(
            x,
            y + i * SLOT_HEIGHT + i,
            STACK_WIDTH,
            SLOT_HEIGHT,
            MAGENTA);

        if (i > 0)
        {
            set_color(MAGENTA);
            gotoxy(x, y + i * SLOT_HEIGHT + i);
            printf("%s", LD1);
            gotoxy(x + STACK_WIDTH + 1, y + i * SLOT_HEIGHT + i);
            printf("%s", LD2);
        }
    }
    reset_color();
}

void format_player_info(
    char *buffer,
    int size,
    const char *name,
    int hp,
    int mana)
{
    char stats[32];
    int width = PLAYER_INFO_WIDTH < size - 1 ? PLAYER_INFO_WIDTH : size - 1;
    int name_width;

    /*
        "Name       HP:20 Mana:3": the stats are always shown
        in full on the right; a long name is cut. Padded to
        the box width so that shorter values overwrite
        longer old ones.
    */
    snprintf(stats, sizeof(stats), "HP:%d Mana:%d", hp, mana);

    name_width = width - (int)strlen(stats) - 1;

    if (name_width < 0)
        name_width = 0;

    snprintf(
        buffer,
        size,
        "%-*.*s %*s",
        name_width,
        name_width,
        name,
        width - name_width - 1,
        stats);
}


void draw_players_info(
    const char *player_one_name,
    int player_one_hp,
    int player_one_mana,
    const char *player_two_name,
    int player_two_hp,
    int player_two_mana)
{
    char line[PLAYER_INFO_WIDTH + 1];
    int x = 2;
    int y = 4 * SLOT_HEIGHT - 4;

    /*
        The bottom side's player is listed first.
    */
    player_info_slots[bottom_side].x = x + 2;
    player_info_slots[bottom_side].y = y + 1;

    player_info_slots[1 - bottom_side].x = x + 2;
    player_info_slots[1 - bottom_side].y = y + 3;

    draw_box_double(
        x,
        y,
        SLOT_WIDTH,
        3,
        LIGHT_YELLOW);

    if (player_one_name == NULL || player_two_name == NULL)
        return;

    format_player_info(
        line, sizeof(line),
        player_one_name, player_one_hp, player_one_mana);

    draw_text(
        player_info_slots[PLAYER_SIDE].x,
        player_info_slots[PLAYER_SIDE].y,
        WHITE,
        "%s",
        line);

    format_player_info(
        line, sizeof(line),
        player_two_name, player_two_hp, player_two_mana);

    draw_text(
        player_info_slots[OPPONENT_SIDE].x,
        player_info_slots[OPPONENT_SIDE].y,
        WHITE,
        "%s",
        line);
}

/*=========================================================*
    Pass button (window version)
=========================================================*/

static bool pass_button_shown = false;

static int pass_button_x(void)
{
    return 2 + SLOT_WIDTH + 4;
}

static int pass_button_y(void)
{
    return 4 * SLOT_HEIGHT - 4;
}

void draw_pass_button(
    Color color)
{
    int x = pass_button_x();
    int y = pass_button_y();

    pass_button_shown = true;

    draw_box_double(x, y, PASS_BUTTON_WIDTH, PASS_BUTTON_HEIGHT, color);

    draw_text(x + 1, y + 1, color, "%*s", PASS_BUTTON_WIDTH, "");
    draw_text(x + 1 + (PASS_BUTTON_WIDTH - 4) / 2, y + 2, color, "PASS");
    draw_text(x + 1 + (PASS_BUTTON_WIDTH - 3) / 2, y + 3, GRAY, "(P)");

    reset_color();
}

BoardPosition draw_popup(
    int width,
    int height,
    const char *title,
    Color color)
{
    BoardPosition inner;
    int left = board_slots[1 - bottom_side][0].x;
    int right = board_slots[1 - bottom_side][BOARD_SLOTS - 1].x + SLOT_WIDTH;
    int top = board_slots[1 - bottom_side][0].y;
    int bottom = board_slots[bottom_side][0].y + SLOT_HEIGHT;
    int x = (left + right) / 2 - (width + 2) / 2;
    int y = (top + bottom) / 2 - (height + 2) / 2;

    draw_box_double(x, y, width, height, color);

    for (int row = 1; row <= height; row++)
        draw_text(x + 1, y + row, WHITE, "%*s", width, "");

    if (title != NULL && title[0] != '\0')
    {
        draw_text(x + 1 + (width - (int)strlen(title) - 2) / 2, y,
                  color, " %s ", title);
    }

    reset_color();

    inner.x = x + 1;
    inner.y = y + 1;

    return inner;
}


void draw_frame(
    int x,
    int y,
    int width,
    int height,
    Color color)
{
    draw_box_double(x, y, width, height, color);
    reset_color();
}

void hide_pass_button(void)
{
    pass_button_shown = false;
}

bool pass_button_visible(void)
{
    return pass_button_shown;
}

static bool pass_all_shown = false;

static int pass_all_button_x(void)
{
    return pass_button_x() + PASS_BUTTON_WIDTH + 4;
}

void draw_pass_all_button(
    Color color)
{
    int x = pass_all_button_x();
    int y = pass_button_y();

    pass_all_shown = true;

    draw_box_double(x, y, PASS_BUTTON_WIDTH, PASS_BUTTON_HEIGHT, color);

    draw_text(x + 1, y + 1, color, "%*s", PASS_BUTTON_WIDTH, "");
    draw_text(x + 1 + (PASS_BUTTON_WIDTH - 8) / 2, y + 2, color, "PASS ALL");
    draw_text(x + 1 + (PASS_BUTTON_WIDTH - 3) / 2, y + 3, GRAY, "(O)");

    reset_color();
}

void hide_pass_all_button(void)
{
    int x = pass_all_button_x();
    int y = pass_button_y();

    if (!pass_all_shown)
        return;

    pass_all_shown = false;

    for (int row = 0; row < PASS_BUTTON_HEIGHT + 2; row++)
        draw_text(x, y + row, WHITE, "%*s", PASS_BUTTON_WIDTH + 2, "");

    reset_color();
}

bool pass_all_button_visible(void)
{
    return pass_all_shown;
}

bool pass_all_button_hit(
    int x,
    int y)
{
    int left = pass_all_button_x();
    int top = pass_button_y();

    return pass_all_shown &&
           x >= left && x <= left + PASS_BUTTON_WIDTH + 1 &&
           y >= top && y <= top + PASS_BUTTON_HEIGHT + 1;
}

static bool concede_shown = false;

static int concede_button_x(void)
{
    return pass_all_button_x() + PASS_BUTTON_WIDTH + 4;
}

void draw_concede_button(
    Color color)
{
    int x = concede_button_x();
    int y = pass_button_y();

    concede_shown = true;

    draw_box_double(x, y, PASS_BUTTON_WIDTH, PASS_BUTTON_HEIGHT, color);

    draw_text(x + 1, y + 1, color, "%*s", PASS_BUTTON_WIDTH, "");
    draw_text(x + 1 + (PASS_BUTTON_WIDTH - 7) / 2, y + 2, color, "CONCEDE");
    draw_text(x + 1 + (PASS_BUTTON_WIDTH - 3) / 2, y + 3, GRAY, "(Q)");

    reset_color();
}

void hide_concede_button(void)
{
    concede_shown = false;
}

bool concede_button_visible(void)
{
    return concede_shown;
}

bool concede_button_hit(
    int x,
    int y)
{
    int left = concede_button_x();
    int top = pass_button_y();

    return concede_shown &&
           x >= left && x <= left + PASS_BUTTON_WIDTH + 1 &&
           y >= top && y <= top + PASS_BUTTON_HEIGHT + 1;
}

bool pass_button_hit(
    int x,
    int y)
{
    int left = pass_button_x();
    int top = pass_button_y();

    return pass_button_shown &&
           x >= left && x <= left + PASS_BUTTON_WIDTH + 1 &&
           y >= top && y <= top + PASS_BUTTON_HEIGHT + 1;
}

/*=========================================================*
    Event / Message Box
*=========================================================*/

/*
    Small double-line box beside the reaction-stack header.

    It spans the width of the complete 5-slot board and is
    intended for temporary game messages later.

        ╔══════════════════════════════════════════════════╗
        ║                                                  ║
        ╚══════════════════════════════════════════════════╝
*/

static void draw_event_box(
    int x,
    int y, Color* c)
{
    if (c == NULL)
        draw_box_double(x, y, BOARD_WIDTH, 1, LIGHT_YELLOW);
    else
        draw_box_double(x, y, BOARD_WIDTH, 1, *c);
}

void write_event(
    const char *text)
{
    char buffer[BOARD_WIDTH + 1];
    int text_length;
    int x;

    if (text == NULL)
        return;

    memset(
        buffer,
        ' ',
        BOARD_WIDTH);

    buffer[BOARD_WIDTH] = '\0';

    /*
        Clear event-box contents.
    */
    draw_line(
        event_x + 1,
        event_y + 1,
        LIGHT_YELLOW,
        buffer);

    text_length = strlen(text);

    if (text_length > BOARD_WIDTH)
        text_length = BOARD_WIDTH;

    x = event_x + 1 +
        (BOARD_WIDTH - text_length) / 2;

    /*
        Draw centered event.
    */
    draw_line(
        x,
        event_y + 1,
        LIGHT_YELLOW,
        text);
}

/*=========================================================*
    Round Box
=========================================================*/

static void draw_round_box(
    int x,
    int y,
    int width,
    int height)
{
    set_color(GRAY);
    for (int i = 0; i < y; i++)
    {
        gotoxy(x + 2, i);
        if (i % 2 == 0)
            printf("%s", VL);
        else
            printf("%s", LVL);

        gotoxy(x + width - 1, i);
        if (i % 2 == 0)
            printf("%s", VL);
        else
            printf("%s", LVL);
    }
    draw_box(
        x,
        y,
        width,
        height,
        ORANGE);

    set_color(ORANGE);
    gotoxy(x + 2, y);
    printf("%s", LC2);
    gotoxy(x + width - 1, y);
    printf("%s", LC2);

    draw_label(
        x,
        y + 1,
        width,
        "ROUND",
        ORANGE);

    round_box_x = x;
    round_box_y = y;

    draw_round_number(1);
}


void draw_round_number(
    int round)
{
    char text[32];

    snprintf(text, sizeof(text), "NO. %d", round);

    draw_label(
        round_box_x,
        round_box_y + 2,
        ROUND_BOX_WIDTH,
        "          ",
        WHITE);

    draw_label(
        round_box_x,
        round_box_y + 2,
        ROUND_BOX_WIDTH,
        text,
        WHITE);
}

/*=========================================================*
    Card Inspection
=========================================================*/

static void draw_inspection_box(
    int x,
    int y,
    int width,
    int height)
{
    inspection_slot.x = x;
    inspection_slot.y = y;

    draw_box(
        x,
        y,
        width,
        height,
        BLUE);

    draw_label(
        x,
        y - 1,
        width,
        "CARD INSPECTION",
        BLUE);

    /*
        Filled in by inspection.c when the player presses I
        on a card.
    */
    draw_label(
        x,
        y + height / 2,
        width,
        "Press I on a card to inspect it",
        GRAY);

    reset_color();
}

/*=========================================================*
    Main Board
=========================================================*/

void draw_board(Color* c)
{
    int stack_x;
    int board_x;
    int info_x;

    int opponent_y;
    int player_y;
    int hand_y;

    int round_y;

    /*
        ---------------------------------------------------
        Horizontal layout

        STACK | MAIN BOARD | INFORMATION
        ---------------------------------------------------
    */

    stack_x = 2;

    board_x =
        stack_x +
        STACK_WIDTH +
        REGION_SPACING +
        1;

    info_x =
        board_x +
        BOARD_WIDTH +
        REGION_SPACING - 1;

    /*
        ---------------------------------------------------
        Vertical layout
        ---------------------------------------------------
    */

    opponent_y = 5;

    player_y =
        opponent_y +
        SLOT_HEIGHT +
        4;

    hand_y =
        player_y +
        SLOT_HEIGHT +
        3;

    /*
        ---------------------------------------------------
        Reaction stack
        ---------------------------------------------------
    */

    draw_stack(
        stack_x,
        opponent_y);

    draw_event_box(
        board_x - 1,
        opponent_y - 3, c);

    if (c == NULL)
        draw_board_grid(board_x - 1, opponent_y, WHITE, WHITE);
    else
        draw_board_grid(board_x - 1, opponent_y, *c, *c);

    /*
        ---------------------------------------------------
        Hand

        Notice that it starts one slot to the right.
        The empty space corresponds to the artifact /
        board-side alignment and keeps the visual layout
        consistent with the intended design.
        ---------------------------------------------------
    */

    draw_hand(
        board_x + SLOT_WIDTH - SLOT_WIDTH - 1,
        hand_y - 4);

    /*
        ---------------------------------------------------
        Artifact / creature labels
        ---------------------------------------------------
    */

    draw_label(
        board_x,
        opponent_y + CHEIGHT + 6,
        SLOT_WIDTH - 1,
        "ARTIFACT",
        ORANGE);

    for (int i = 0;
         i < CREATURE_SLOTS;
         i++)
    {
        draw_label(
            board_x + SLOT_WIDTH * (i + 1),
            opponent_y + CHEIGHT + 6,
            SLOT_WIDTH - 1,
            "CREATURE",
            CYAN);
    }

    /*
        ---------------------------------------------------
        Right-side information
        ---------------------------------------------------
    */

    round_y = player_y - 8;

    draw_round_box(
        info_x,
        round_y,
        ROUND_BOX_WIDTH,
        2);

    gotoxy(info_x, player_y - 3);
    printf("Opponent's Side");
    gotoxy(info_x, player_y - 2);
    set_color(RED);
    for (int i = 0; i < 22; i++)
        printf("-");
    reset_color();
    gotoxy(info_x, player_y - 1);
    printf("Your Side");

    draw_inspection_box(
        info_x,
        player_y,
        INSPECTION_WIDTH,
        INSPECTION_HEIGHT);



        draw_environment_slot(
    info_x + 22,
    opponent_y);

    reset_color();

    /*
        ---------------------------------------------------
        Store board slot coordinates
        ---------------------------------------------------
    */

    /* Opponent board (top) */
    for (int i = 0; i < BOARD_SLOTS; i++)
    {
        board_slots[1 - bottom_side][i].x =
            board_x + SLOT_WIDTH * i;

        board_slots[1 - bottom_side][i].y =
            opponent_y + 1;
    }

    /* Player board (bottom: the viewer's side) */
    for (int i = 0; i < BOARD_SLOTS; i++)
    {
        board_slots[bottom_side][i].x =
            board_x + SLOT_WIDTH * i;

        board_slots[bottom_side][i].y =
            player_y - 2;
    }

    /* Player hand */
    for (int i = 0; i < HAND_SLOTS; i++)
    {
        hand_slots[i].x =
            board_x + SLOT_WIDTH
            + SLOT_WIDTH * (i-1);

        hand_slots[i].y =
            hand_y - 3;
    }

    /* Reaction stack */
    for (int i = 0; i < STACK_SLOTS; i++)
    {
        stack_slots[i].x =
            stack_x + 1;

        stack_slots[i].y =
            opponent_y
            + i * SLOT_HEIGHT + i + 1;
    }

    /*
        Environment

        The environment is positioned to the right
        of the round counter, using the same x/y
        coordinates as the actual environment slot.
    */

    environment_slot.x =
        info_x + 23;

    environment_slot.y =
        opponent_y + 1;

    event_x = board_x - 1;
    event_y = opponent_y - 3;

    draw_players_info(NULL, 0, 0, NULL, 0, 0);
}
