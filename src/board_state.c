#include "card_artwork.h"
#include "board_state.h"

#include <stdio.h>
#include <string.h>


/*=========================================================*
    Card Instance
=========================================================*/

void init_card_instance(
    CardInstance *instance,
    Card *card,
    int owner)
{
    if (instance == NULL)
        return;

    /*
        Start from a completely clean instance.
    */
    memset(instance, 0, sizeof(CardInstance));

    instance->card = card;
    instance->owner = owner;

    if (card == NULL)
        return;


    /*-----------------------------------------------------*
        Combat state
    *-----------------------------------------------------*/

    instance->atk = card->atk;
    instance->hp  = card->hp;
    instance->max_hp = card->hp;
    instance->attacks_remaining = card->multiple_attacks;

    instance->atk_type = card->atk_type;


    /*-----------------------------------------------------*
        Boolean abilities
    *-----------------------------------------------------*/

    instance->first_strike = card->first_strike;
    instance->guardian     = card->guardian;
    instance->healer       = card->healer;
    instance->vampirism    = card->vampirism;
    instance->mana_harvest = card->mana_harvest;


    /*-----------------------------------------------------*
        Parameterized abilities
    *-----------------------------------------------------*/

    instance->multiple_attacks = card->multiple_attacks;
    instance->mana_generation  = card->mana_generation;
    instance->berserk          = card->berserk;


    /*-----------------------------------------------------*
        Status / attack immunities
    *-----------------------------------------------------*/

    for (int i = 0; i < STATUS_COUNT; i++)
    {
        instance->current_status[i] =
            0;

        instance->status_immunity[i] =
            card->status_immunity[i];
    }

    for (int i = 0; i < ATTACK_TYPE_COUNT; i++)
    {
        instance->attack_immunity[i] =
            card->attack_immunity[i];
    }

    instance->usage = card->usage;


    instance->active = true;
}


/*=========================================================*
    Clear Instance
=========================================================*/

void clear_card_instance(
    CardInstance *instance)
{
    if (instance == NULL)
        return;

    memset(
        instance,
        0,
        sizeof(CardInstance));
}


/*=========================================================*
    Board State
=========================================================*/

void init_board_state(
    BoardState *board)
{
    if (board == NULL)
        return;

    memset(
        board,
        0,
        sizeof(BoardState));
}


/*=========================================================*
    Get Instance
=========================================================*/

CardInstance *get_board_instance(
    BoardState *board,
    int side,
    int slot)
{
    if (board == NULL)
        return NULL;

    if (side < 0 || side >= 2)
        return NULL;

    if (slot < 0 || slot >= BOARD_SLOTS)
        return NULL;

    if (!board->cards[side][slot].active)
        return NULL;

    return &board->cards[side][slot];
}


/*=========================================================*
    Place Instance
=========================================================*/

int place_card_instance(
    BoardState *board,
    int side,
    int slot,
    const CardInstance *instance)
{
    if (board == NULL || instance == NULL)
        return 0;

    if (side < 0 || side >= 2)
        return 0;

    if (slot < 0 || slot >= BOARD_SLOTS)
        return 0;

    /*
        Do not overwrite an occupied slot.
    */
    if (board->cards[side][slot].active)
        return 0;

    board->cards[side][slot] = *instance;

    board->cards[side][slot].active = true;

    return 1;
}


/*=========================================================*
    Remove Instance
=========================================================*/

int remove_card_instance(
    BoardState *board,
    int side,
    int slot,
    CardInstance *out_instance)
{
    if (board == NULL)
        return 0;

    if (side < 0 || side >= 2)
        return 0;

    if (slot < 0 || slot >= BOARD_SLOTS)
        return 0;

    if (!board->cards[side][slot].active)
        return 0;

    if (out_instance != NULL)
    {
        *out_instance =
            board->cards[side][slot];
    }

    clear_card_instance(
        &board->cards[side][slot]);

    return 1;
}

CardInstance *get_environment(
    BoardState *board)
{
    if (board == NULL)
        return NULL;

    if (!board->environment.active)
        return NULL;

    return &board->environment;
}

/*=========================================================*
    Graveyard
=========================================================*/

int add_to_graveyard(
    BoardState *board,
    Card *card,
    int owner,
    GraveReason reason,
    const CardInstance *instance)
{
    GraveyardEntry *entry;

    if (board == NULL || card == NULL)
        return 0;

    if (board->graveyard.count >= MAX_GRAVEYARD_SIZE)
        return 0;

    entry =
        &board->graveyard.entries[
            board->graveyard.count
        ];

    memset(entry, 0, sizeof(GraveyardEntry));

    entry->card = card;
    entry->owner = owner;
    entry->reason = reason;

    if (instance != NULL)
    {
        entry->instance = *instance;
        entry->has_instance = true;
    }

    board->graveyard.count++;

    return 1;
}


Card *pop_graveyard(
    BoardState *board)
{
    if (board == NULL)
        return NULL;

    if (board->graveyard.count <= 0)
        return NULL;

    board->graveyard.count--;

    return board->graveyard.entries[
        board->graveyard.count
    ].card;
}


Card *peek_graveyard(
    const BoardState *board)
{
    if (board == NULL)
        return NULL;

    if (board->graveyard.count <= 0)
        return NULL;

    return board->graveyard.entries[
        board->graveyard.count - 1
    ].card;
}


const GraveyardEntry *last_fallen_creature(
    const BoardState *board)
{
    if (board == NULL)
        return NULL;

    for (int i = board->graveyard.count - 1; i >= 0; i--)
    {
        const GraveyardEntry *entry =
            &board->graveyard.entries[i];

        if (entry->has_instance &&
            entry->card->card_type == CARD_CREATURE &&
            (entry->reason == GRAVE_DESTROYED ||
             entry->reason == GRAVE_ANNIHILATED))
        {
            return entry;
        }
    }

    return NULL;
}


/*
    Status counters, drawn in the free column between the
    cost box and the ATK box (rows +3 .. +CHEIGHT-5):

        Po2   Poison 2
        Bu1   Burn 1      ...

    At most STATUS_ROWS are shown; "+n" marks more.
*/
#define STATUS_COLUMN_X  (CLENGTH + 2)
#define STATUS_FIRST_ROW 3
#define STATUS_ROWS      (CHEIGHT - 4 - STATUS_FIRST_ROW)

static const char *STATUS_CODES[STATUS_COUNT] =
{
    [STATUS_BURN]          = "Bu",
    [STATUS_POISON]        = "Po",
    [STATUS_FREEZE]        = "Fr",
    [STATUS_FLINCH]        = "Fl",
    [STATUS_INVINCIBILITY] = "In",
    [STATUS_BLIGHT]        = "Bl",
    [STATUS_REGENERATION]  = "Re",
    [STATUS_PARRY]         = "Pa",
    [STATUS_DECAY]         = "De"
};

static const Color STATUS_COLORS[STATUS_COUNT] =
{
    [STATUS_BURN]          = ORANGE,
    [STATUS_POISON]        = LIME,
    [STATUS_FREEZE]        = LIGHT_CYAN,
    [STATUS_FLINCH]        = YELLOW,
    [STATUS_INVINCIBILITY] = WHITE,
    [STATUS_BLIGHT]        = PURPLE,
    [STATUS_REGENERATION]  = GREEN,
    [STATUS_PARRY]         = LIGHT_BLUE,
    [STATUS_DECAY]         = BROWN
};

Color status_color(
    StatusEffect status)
{
    if (status < 0 || status >= STATUS_COUNT)
        return WHITE;

    return STATUS_COLORS[status];
}

static void draw_status_column(
    int x,
    int y,
    const CardInstance *instance)
{
    int active[STATUS_COUNT];
    int count = 0;
    int shown;
    int row;

    for (int s = 0; s < STATUS_COUNT; s++)
    {
        if (instance->current_status[s] > 0)
            active[count++] = s;
    }

    /*
        Too many to fit: keep the last row for "+n".
    */
    shown = count <= STATUS_ROWS ? count : STATUS_ROWS - 1;

    for (row = 0; row < shown; row++)
    {
        int s = active[row];
        int n = instance->current_status[s];

        draw_text(
            x + STATUS_COLUMN_X,
            y + STATUS_FIRST_ROW + row,
            STATUS_COLORS[s],
            "%s%-2d",
            STATUS_CODES[s],
            n > 99 ? 99 : n);
    }

    if (shown < count)
    {
        draw_text(
            x + STATUS_COLUMN_X,
            y + STATUS_FIRST_ROW + row,
            GRAY,
            "+%-3d",
            count - shown);

        row++;
    }

    /*
        Clear the rest of the column (statuses that ended).
    */
    for (; row < STATUS_ROWS; row++)
    {
        gotoxy(x + STATUS_COLUMN_X, y + STATUS_FIRST_ROW + row);
        printf("    ");
    }

    reset_color();
}


void draw_cardInstance(
    int x,
    int y,
    const CardInstance *instance)
{
    draw_cardInstance_as(x, y, instance, NULL, -1);
}


void draw_cardInstance_as(
    int x,
    int y,
    const CardInstance *instance,
    const char *title,
    int outline)
{
    const Card *card;
    const char *name;
    int len;
    Color outline_color;

    if (instance == NULL ||
        instance->card == NULL)
    {
        return;
    }

    card = instance->card;

    /*
        Determine outline color exactly as draw_card().
    */
    if (card->card_type == CARD_ENVIRONMENT ||
        card->card_type == CARD_NONE)
    {
        outline_color = card->palette[0];
    }
    else
    {
        outline_color =
            CARD_TYPE_COLORS[card->card_type];
    }

    if (outline >= 0)
        outline_color = (Color)outline;

    name = title != NULL ? title : card->name;

    draw_outline(
        x,
        y,
        outline_color);

    /*
        Card name
    */
    len = strlen(name);

    draw_text(
        x + CLENGTH / 2 - len / 2 + 1,
        y + 1,
        WHITE,
        "%s",
        name);

    /*
        Cost
    */
    if (card->card_type != CARD_NONE)
    {
        /*
            No cost box with a title (an attack on the
            stack costs nothing).
        */
        if (title == NULL)
        {
            set_color(outline_color);

            gotoxy(x + CLENGTH + 2, y);
            printf(TL HZ HZ TR);

            gotoxy(x + CLENGTH + 2, y + 1);
            printf(VL "  " VL);

            gotoxy(x + CLENGTH + 2, y + 2);
            printf(BL HZ HZ BR);

            draw_text(x + CLENGTH + 3, y + 1, CYAN, "%2d", card->cost);

            reset_color();
        }
        else
        {
            for (int row = 0; row < 3; row++)
            {
                gotoxy(x + CLENGTH + 2, y + row);
                printf("    ");
            }
        }

        /*
            Creature stats.

            IMPORTANT:
            Use the runtime instance's ATK/HP rather
            than the base card's values.
        */
        if (card->card_type == CARD_CREATURE)
        {
            /*
                Attack
            */
            set_color(outline_color);

            gotoxy(
                x + CLENGTH + 2,
                y + CHEIGHT - 4);

            printf(
                TL HZ HZ TR);

            gotoxy(
                x + CLENGTH + 2,
                y + CHEIGHT - 3);

            printf(
                VL "  " VL);

            gotoxy(
                x + CLENGTH + 2,
                y + CHEIGHT - 2);

            printf(
                BL HZ HZ BR);

            draw_text(
                x + CLENGTH + 3,
                y + CHEIGHT - 3,
                ATK_TYPE_COLORS[card->atk_type],
                "%2d",
                instance->atk);

            /*
                HP
            */
            set_color(outline_color);

            gotoxy(
                x + CLENGTH + 2,
                y + CHEIGHT - 1);

            printf(
                TL HZ HZ TR);

            gotoxy(
                x + CLENGTH + 2,
                y + CHEIGHT);

            printf(
                VL "  " VL);

            gotoxy(
                x + CLENGTH + 2,
                y + CHEIGHT + 1);

            printf(
                BL HZ HZ BR);

            draw_text(
                x + CLENGTH + 3,
                y + CHEIGHT,
                GREEN,
                "%2d",
                instance->hp);

            reset_color();
        }
    }

    /*
        Artwork is still taken from the base Card.
    */
    draw_image(
        x,
        y,
        card);

    if (card->card_type == CARD_CREATURE)
        draw_status_column(x, y, instance);

    /*
        Artifacts: Usage left.
    */
    if (card->card_type == CARD_ARTIFACT && card->usage > 0)
    {
        draw_text(
            x + STATUS_COLUMN_X,
            y + STATUS_FIRST_ROW,
            LIGHT_GREEN,
            "U%-3d",
            instance->usage);
    }

    reset_color();
    fflush(stdout);
}