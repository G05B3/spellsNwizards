#include "inspection.h"
#include "effects.h"
#include "card_artwork.h"
#include "board_art.h"
#include "access.h"

#include <stdio.h>
#include <string.h>


/*
    Layout inside the box (interior starts at +1, +1):

        +2  card art + stat boxes      +30  type / race / cost...
        ...
        +18 Abilities / statuses / effects (full width)
*/
#define CARD_X         2
#define CARD_Y         2
#define COLUMN_X       30
#define COLUMN_WIDTH   (INSPECTION_WIDTH - COLUMN_X)
#define DETAILS_X      2
#define DETAILS_Y      18
#define DETAILS_WIDTH  (INSPECTION_WIDTH - 3)


/*=========================================================
    Helpers
=========================================================*/

static void clear_interior(void)
{
    char blank[INSPECTION_WIDTH + 1];

    memset(blank, ' ', INSPECTION_WIDTH);
    blank[INSPECTION_WIDTH] = '\0';

    reset_color();

    for (int row = 1; row <= INSPECTION_HEIGHT; row++)
    {
        gotoxy(inspection_slot.x + 1, inspection_slot.y + row);
        printf("%s", blank);
    }
}


/*
    One line of the right-hand column, cut to fit.
*/
static void column_line(
    int row,
    Color color,
    const char *text)
{
    draw_text(
        inspection_slot.x + COLUMN_X,
        inspection_slot.y + CARD_Y + row,
        color,
        "%.*s",
        COLUMN_WIDTH,
        text);
}


/*
    Word-wrapped list in the details area:
        "Title: item, item, item..."
    Returns the next free row.
*/
typedef struct
{
    char text[512];
    int length;

} TextList;

static void list_init(
    TextList *list)
{
    list->text[0] = '\0';
    list->length = 0;
}

static void list_add_separated(
    TextList *list,
    const char *item,
    const char *separator)
{
    int written = snprintf(
        list->text + list->length,
        sizeof(list->text) - list->length,
        "%s%s",
        list->length > 0 ? separator : "",
        item);

    if (written > 0)
        list->length += written;

    if (list->length >= (int)sizeof(list->text))
        list->length = sizeof(list->text) - 1;
}

static void list_add(
    TextList *list,
    const char *item)
{
    list_add_separated(list, item, ", ");
}

static int details_block(
    int row,
    const char *title,
    Color title_color,
    const TextList *list,
    const char *empty_text)
{
    const char *text = list->length > 0 ? list->text : empty_text;
    int x = inspection_slot.x + DETAILS_X;
    int length = strlen(text);
    int start = 0;

    if (row > INSPECTION_HEIGHT)
        return row;

    draw_text(x, inspection_slot.y + row, title_color, "%s", title);
    row++;

    /*
        Wrap at spaces, two spaces of indent.
    */
    while (start < length && row <= INSPECTION_HEIGHT)
    {
        int end = start + DETAILS_WIDTH - 2;

        if (end >= length)
        {
            end = length;
        }
        else
        {
            int cut = end;

            while (cut > start && text[cut] != ' ')
                cut--;

            if (cut > start)
                end = cut;
        }

        draw_text(x + 2, inspection_slot.y + row, WHITE,
                  "%.*s", end - start, text + start);

        row++;
        start = end;

        while (start < length && text[start] == ' ')
            start++;
    }

    return row;
}


/*=========================================================
    Inspection
=========================================================*/

void inspect_card(
    const Card *card,
    const CardInstance *instance)
{
    CardInstance printed;
    const CardInstance *shown;
    char line[640];
    TextList list;
    int row;

    if (card == NULL)
        return;

    /*
        For cards in hand, show the printed values through a
        fresh instance, so both cases use the same code.
    */
    if (instance == NULL)
    {
        init_card_instance(&printed, (Card *)card, -1);
        shown = &printed;
    }
    else
    {
        shown = instance;
    }

    clear_interior();

    /*-----------------------------------------------------
        Card
    -----------------------------------------------------*/

    draw_cardInstance(
        inspection_slot.x + CARD_X,
        inspection_slot.y + CARD_Y,
        shown);

    /*-----------------------------------------------------
        Right column
    -----------------------------------------------------*/

    row = 0;

    column_line(row++, YELLOW, card_type_name(card->card_type));

    if (instance != NULL)
    {
        column_line(row++, GRAY,
                    instance->owner == board_bottom_side() ?
                    "Yours" : "Opponent's");
    }

    row++;

    snprintf(line, sizeof(line), "Cost: %d", card->cost);
    column_line(row++, CYAN, line);

    if (card->card_type == CARD_ARTIFACT && card->usage > 0)
    {
        if (instance != NULL)
            snprintf(line, sizeof(line), "Usage: %d / %d %s", instance->usage, card->usage,
                     card->usage_per_activation ? "uses" : "turns");
        else
            snprintf(line, sizeof(line), "Usage: %d %s", card->usage,
                     card->usage_per_activation ? "uses" : "turns");

        column_line(row++, LIGHT_GREEN, line);
    }

    if (card->card_type == CARD_CREATURE)
    {
        list_init(&list);

        for (int r = 0; r < RACE_COUNT; r++)
        {
            if (card->race[r])
                list_add(&list, race_name(r));
        }

        snprintf(line, sizeof(line), "%s",
                 list.length > 0 ? list.text : "No race");
        column_line(row++, WHITE, line);

        snprintf(line, sizeof(line), "Attack: %s",
                 attack_type_name(shown->atk_type));
        column_line(row++, ATK_TYPE_COLORS[shown->atk_type], line);

        row++;

        if (shown->atk != card->atk)
            snprintf(line, sizeof(line), "ATK: %d (base %d)", shown->atk, card->atk);
        else
            snprintf(line, sizeof(line), "ATK: %d", shown->atk);

        column_line(row++, WHITE, line);

        snprintf(line, sizeof(line), "HP:  %d / %d", shown->hp, shown->max_hp);
        column_line(row++, GREEN, line);

        if (shown->max_hp != card->hp)
        {
            snprintf(line, sizeof(line), "     (base %d)", card->hp);
            column_line(row++, GRAY, line);
        }

        if (instance != NULL)
        {
            row++;

            snprintf(line, sizeof(line), "Attacks: %d / %d",
                     instance->attacks_remaining,
                     instance->multiple_attacks);
            column_line(row++, WHITE, line);

            if (instance->stored_mana > 0)
            {
                snprintf(line, sizeof(line), "Stored mana: %d",
                         instance->stored_mana);
                column_line(row++, CYAN, line);
            }
        }
    }

    /*-----------------------------------------------------
        Details
    -----------------------------------------------------*/

    row = DETAILS_Y;

    if (card->card_type == CARD_CREATURE)
    {
        list_init(&list);

        if (shown->first_strike) list_add(&list, "First Strike");
        if (shown->guardian)     list_add(&list, "Guardian");
        if (shown->healer)       list_add(&list, "Healer");
        if (shown->vampirism)    list_add(&list, "Vampirism");
        if (shown->mana_harvest) list_add(&list, "Mana Harvest");

        if (shown->multiple_attacks != 1)
        {
            snprintf(line, sizeof(line), "Multiple Attacks %d", shown->multiple_attacks);
            list_add(&list, line);
        }

        if (shown->mana_generation > 0)
        {
            snprintf(line, sizeof(line), "Mana Generation %d", shown->mana_generation);
            list_add(&list, line);
        }

        if (shown->berserk > 0)
        {
            snprintf(line, sizeof(line), "Berserk %d", shown->berserk);
            list_add(&list, line);
        }

        for (int s = 0; s < STATUS_COUNT; s++)
        {
            if (card->inflicts[s] > 0)
            {
                snprintf(line, sizeof(line), "Inflicts %s %d",
                         status_name(s), card->inflicts[s]);
                list_add(&list, line);
            }
        }

        /*
            Army / Call Kin are listed by name here, and
            explained under Effects.
        */
        if (card->army[0] != '\0')
            list_add(&list, "Army");

        if (card->call_kin[0] != '\0')
            list_add(&list, "Call Kin");

        for (int a = ATTACK_NONE + 1; a < ATTACK_TYPE_COUNT; a++)
        {
            if (shown->attack_immunity[a])
            {
                snprintf(line, sizeof(line), "Immune to %s", attack_type_name(a));
                list_add(&list, line);
            }
        }

        for (int s = 0; s < STATUS_COUNT; s++)
        {
            if (shown->status_immunity[s])
            {
                snprintf(line, sizeof(line), "Immune to %s", status_name(s));
                list_add(&list, line);
            }
        }

        row = details_block(row, "Abilities:", YELLOW, &list, "None");

        if (instance != NULL)
        {
            list_init(&list);

            for (int s = 0; s < STATUS_COUNT; s++)
            {
                if (instance->current_status[s] > 0)
                {
                    snprintf(line, sizeof(line), "%s %d",
                             status_name(s), instance->current_status[s]);
                    list_add(&list, line);
                }
            }

            row = details_block(row, "Statuses:", MAGENTA, &list, "None");
        }
    }

    /*
        Effects, one sentence each.
    */
    if (card->effect_count > 0 || card->card_type != CARD_CREATURE)
    {
        list_init(&list);

        for (int e = 0; e < card->effect_count; e++)
        {
            char rules[256];

            describe_effect(&card->effects[e], rules, sizeof(rules));
            list_add_separated(&list, rules, ". ");
        }

        details_block(row, "Effects:", LIGHT_CYAN, &list,
                      "None");
    }

    reset_color();
    fflush(stdout);
}


void clear_inspection(void)
{
    clear_interior();

    draw_text(
        inspection_slot.x + INSPECTION_WIDTH / 2 - 15,
        inspection_slot.y + INSPECTION_HEIGHT / 2,
        GRAY,
        "Press I on a card to inspect it");

    reset_color();
    fflush(stdout);
}
