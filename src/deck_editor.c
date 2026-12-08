#include "deck_editor.h"
#include "access.h"
#include "board_art.h"
#include "inspection.h"
#include "selection.h"
#include "platform.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


/*=========================================================
    Layout
=========================================================*/

#define LIST_X        2
#define LIST_WIDTH    52
#define TOP_Y         4
#define BOTTOM_ROWS   6          /* help line + buttons */
#define SUMMARY_WIDTH 44
#define NAME_LIMIT    40

/* Columns inside a list row: " [-] 3/3 [+]  Name ... cost" */
#define MINUS_COL     1
#define PLUS_COL      9
#define NAME_COL      14


typedef enum
{
    SHOW_ALL,
    SHOW_CREATURES,
    SHOW_SPELLS,
    SHOW_ARTIFACTS,
    SHOW_ENVIRONMENTS,
    SHOW_IN_DECK,
    SHOW_COUNT
} ShowFilter;

static const char *const SHOW_NAMES[SHOW_COUNT] = {
    "All cards", "Creatures", "Spells", "Artifacts", "Environments", "In this deck"
};


typedef struct
{
    int x;
    int y;
    const char *label;
    int key;                     /* key a click stands for */
} EditorButton;

#define BUTTON_COUNT 5


typedef struct
{
    const CardDatabase *db;

    char name[MAX_DECK_NAME];
    char file[256];              /* "" = new deck */
    const Card *front;

    int counts[MAX_CARDS];       /* copies of db->cards[i] */
    int total;

    ShowFilter filter;
    int rows[MAX_CARDS];         /* db indices shown */
    int row_count;
    int current;                 /* index into rows */
    int scroll;

    bool dirty;
    char message[160];
    Color message_color;

    EditorButton buttons[BUTTON_COUNT];
    int hovered_button;
} Editor;


/*=========================================================
    Helpers
=========================================================*/

static int text_width(
    const char *text)
{
    int width = 0;

    for (; *text != '\0'; text++)
    {
        if (((unsigned char)*text & 0xC0) != 0x80)
            width++;
    }

    return width;
}


static int editor_key(void)
{
    int key = read_key();

    switch (key)
    {
    case INPUT_UP:    return 'w';
    case INPUT_DOWN:  return 's';
    case INPUT_LEFT:  return 'a';
    case INPUT_RIGHT: return 'd';
    case '\r':        return '\n';
    default:
        if (key >= 'A' && key <= 'Z')
            return key | 0x20;

        return key;
    }
}


static int list_rows(void)
{
    int rows = terminal_height - TOP_Y - 3 - BOTTOM_ROWS;

    return rows < 5 ? 5 : rows;
}


static int summary_x(void)
{
    return LIST_X + LIST_WIDTH + 4 + INSPECTION_WIDTH + 4;
}


static void set_message(
    Editor *ed,
    Color color,
    const char *text)
{
    snprintf(ed->message, sizeof(ed->message), "%s", text);
    ed->message_color = color;
}


static int card_index(
    const Editor *ed,
    const Card *card)
{
    return (int)(card - ed->db->cards);
}


/*
    Creatures, spells, artifacts, environments; then cost,
    then name.
*/
static const CardDatabase *sort_db;

static int compare_cards(
    const void *a,
    const void *b)
{
    const Card *x = &sort_db->cards[*(const int *)a];
    const Card *y = &sort_db->cards[*(const int *)b];

    static const int rank[CARD_TYPE_COUNT] = {
        [CARD_CREATURE] = 0, [CARD_SPELL] = 1, [CARD_ARTIFACT] = 2,
        [CARD_ENVIRONMENT] = 3, [CARD_NONE] = 4
    };

    if (x->card_type != y->card_type)
        return rank[x->card_type] - rank[y->card_type];

    if (x->cost != y->cost)
        return x->cost - y->cost;

    return strcmp(x->name, y->name);
}


static bool shown(
    const Editor *ed,
    int index)
{
    const Card *card = &ed->db->cards[index];

    switch (ed->filter)
    {
    case SHOW_CREATURES:    return card->card_type == CARD_CREATURE;
    case SHOW_SPELLS:       return card->card_type == CARD_SPELL;
    case SHOW_ARTIFACTS:    return card->card_type == CARD_ARTIFACT;
    case SHOW_ENVIRONMENTS: return card->card_type == CARD_ENVIRONMENT;
    case SHOW_IN_DECK:      return ed->counts[index] > 0;
    default:                return deck_copy_limit(card) > 0;
    }
}


static void refilter(
    Editor *ed)
{
    const Card *keep = ed->row_count > 0 ? &ed->db->cards[ed->rows[ed->current]] : NULL;

    ed->row_count = 0;

    for (int i = 0; i < ed->db->card_count; i++)
    {
        if (shown(ed, i))
            ed->rows[ed->row_count++] = i;
    }

    sort_db = ed->db;
    qsort(ed->rows, (size_t)ed->row_count, sizeof(int), compare_cards);

    ed->current = 0;

    for (int r = 0; r < ed->row_count && keep != NULL; r++)
    {
        if (&ed->db->cards[ed->rows[r]] == keep)
            ed->current = r;
    }

    ed->scroll = 0;
}


static void keep_visible(
    Editor *ed)
{
    int rows = list_rows();

    if (ed->current < ed->scroll)
        ed->scroll = ed->current;

    if (ed->current >= ed->scroll + rows)
        ed->scroll = ed->current - rows + 1;

    if (ed->scroll < 0)
        ed->scroll = 0;
}


/*=========================================================
    Drawing
=========================================================*/

static void draw_row(
    const Editor *ed,
    int row)
{
    int y = TOP_Y + 2 + (row - ed->scroll);
    int index;
    const Card *card;
    int count;
    int limit;
    bool selected;
    char name[64];

    if (row < ed->scroll || row >= ed->scroll + list_rows())
        return;

    if (row >= ed->row_count)
    {
        draw_text(LIST_X, y, WHITE, "%*s", LIST_WIDTH, "");
        return;
    }

    index = ed->rows[row];
    card = &ed->db->cards[index];
    count = ed->counts[index];
    limit = deck_copy_limit(card);
    selected = row == ed->current;

    snprintf(name, sizeof(name), "%s%.*s",
             card == ed->front ? "* " : "", 60, card->name);

    draw_text(LIST_X, y, selected ? HOVER_COLOR : DARK_GRAY, "%s", selected ? ">" : " ");
    draw_text(LIST_X + MINUS_COL, y, count > 0 ? RED : DARK_GRAY, "[-]");
    draw_text(LIST_X + MINUS_COL + 4, y, count > 0 ? YELLOW : GRAY, "%d/%d", count, limit);
    draw_text(LIST_X + PLUS_COL, y,
              count < limit && ed->total < DECK_SIZE ? GREEN : DARK_GRAY, "[+]");
    draw_text(LIST_X + NAME_COL, y,
              selected ? HOVER_COLOR : CARD_TYPE_COLORS[card->card_type],
              "%-*.*s", LIST_WIDTH - NAME_COL - 4, LIST_WIDTH - NAME_COL - 4, name);
    draw_text(LIST_X + LIST_WIDTH - 3, y, CYAN, "%3d", card->cost);
    reset_color();
}


static void draw_list(
    const Editor *ed)
{
    char header[96];
    int rows = list_rows();

    snprintf(header, sizeof(header), "CARDS - %s (T)        cost", SHOW_NAMES[ed->filter]);
    draw_text(LIST_X, TOP_Y, YELLOW, "%-*s", LIST_WIDTH, header);

    for (int r = ed->scroll; r < ed->scroll + rows; r++)
        draw_row(ed, r);

    draw_text(LIST_X, TOP_Y + 2 + rows, DARK_GRAY, "%-*s", LIST_WIDTH,
              ed->row_count > rows
                  ? (ed->scroll + rows < ed->row_count ? "  ... more below (S / wheel)" : "  (end of list)")
                  : "");
    reset_color();
}


static void draw_preview(
    const Editor *ed)
{
    int x = LIST_X + LIST_WIDTH + 4;

    draw_frame(x, TOP_Y, INSPECTION_WIDTH, INSPECTION_HEIGHT, LIGHT_YELLOW);

    inspection_slot.x = x;
    inspection_slot.y = TOP_Y;

    if (ed->row_count > 0)
        inspect_card(&ed->db->cards[ed->rows[ed->current]], NULL);
}


static void draw_summary(
    const Editor *ed)
{
    int x = summary_x();
    int y = TOP_Y;
    int by_type[CARD_TYPE_COUNT] = { 0 };
    int max_y = TOP_Y + 2 + list_rows();

    for (int i = 0; i < ed->db->card_count; i++)
        by_type[ed->db->cards[i].card_type] += ed->counts[i];

    draw_text(x, y++, YELLOW, "DECK");
    draw_text(x, y++, WHITE, "%-*.*s", SUMMARY_WIDTH, SUMMARY_WIDTH,
              ed->name[0] != '\0' ? ed->name : "(unnamed: press N)");
    y++;
    draw_text(x, y++, ed->total == DECK_SIZE ? GREEN : ORANGE,
              "Cards: %d / %d   ", ed->total, DECK_SIZE);
    draw_text(x, y++, WHITE, "Front card: %-*.*s", SUMMARY_WIDTH - 12, SUMMARY_WIDTH - 12,
              ed->front != NULL ? ed->front->name : "(none: press F)");
    draw_text(x, y++, CARD_TYPE_COLORS[CARD_CREATURE], "Creatures %-3d ", by_type[CARD_CREATURE]);
    draw_text(x + 15, y - 1, CARD_TYPE_COLORS[CARD_SPELL], "Spells %-3d", by_type[CARD_SPELL]);
    draw_text(x, y++, CARD_TYPE_COLORS[CARD_ARTIFACT], "Artifacts %-3d ", by_type[CARD_ARTIFACT]);
    draw_text(x + 15, y - 1, LIGHT_BROWN, "Environments %-3d", by_type[CARD_ENVIRONMENT]);
    y++;

    /*
        The cards in the deck, in list order.
    */
    {
        int order[MAX_CARDS];
        int n = 0;
        int shown_rows = 0;
        int hidden = 0;

        for (int i = 0; i < ed->db->card_count; i++)
        {
            if (ed->counts[i] > 0)
                order[n++] = i;
        }

        sort_db = ed->db;
        qsort(order, (size_t)n, sizeof(int), compare_cards);

        for (int k = 0; k < n; k++)
        {
            const Card *card = &ed->db->cards[order[k]];

            if (y >= max_y)
            {
                hidden++;
                continue;
            }

            draw_text(x, y++, CARD_TYPE_COLORS[card->card_type], "%dx %-*.*s",
                      ed->counts[order[k]], SUMMARY_WIDTH - 4, SUMMARY_WIDTH - 4, card->name);
            shown_rows++;
        }

        if (hidden > 0)
            draw_text(x, y++, DARK_GRAY, "... and %d more (T: In this deck)", hidden);
        else if (n == 0)
            draw_text(x, y++, DARK_GRAY, "Empty: add cards with D, + or [+]");

        (void)shown_rows;
    }

    reset_color();
}


static void layout_buttons(
    Editor *ed)
{
    static const char *const labels[BUTTON_COUNT] = {
        "[ Save (Enter) ]", "[ Rename (N) ]", "[ Front card (F) ]",
        "[ Filter (T) ]", "[ Back (Esc) ]"
    };
    static const int keys[BUTTON_COUNT] = { '\n', 'n', 'f', 't', 27 };
    int width = 0;
    int x;
    int y = terminal_height - 3;

    for (int i = 0; i < BUTTON_COUNT; i++)
        width += text_width(labels[i]) + 3;

    x = terminal_width / 2 - width / 2;

    for (int i = 0; i < BUTTON_COUNT; i++)
    {
        ed->buttons[i] = (EditorButton){ x, y, labels[i], keys[i] };
        x += text_width(labels[i]) + 3;
    }
}


static void draw_buttons(
    const Editor *ed)
{
    for (int i = 0; i < BUTTON_COUNT; i++)
    {
        draw_text(ed->buttons[i].x, ed->buttons[i].y,
                  i == ed->hovered_button ? HOVER_COLOR : WHITE,
                  "%s", ed->buttons[i].label);
    }

    reset_color();
}


static void draw_footer(
    const Editor *ed)
{
    int y = terminal_height - 5;

    gotoxy(1, y);
    printf("\033[2K");
    draw_text(LIST_X, y, ed->message_color, "%s", ed->message);

    gotoxy(1, y + 1);
    printf("\033[2K");
    draw_text(LIST_X, y + 1, DARK_GRAY,
              "W/S: move   D or +: add a copy   A or -: remove one   "
              "F: make it the front card   * = front card");
    reset_color();
}


static void draw_all(
    Editor *ed)
{
    get_terminal_size();
    clear_screen();
    hide_cursor();

    {
        const char *title = "DECK BUILDER";

        draw_text(terminal_width / 2 - text_width(title) / 2, 1, YELLOW, "%s", title);
    }

    keep_visible(ed);
    layout_buttons(ed);

    draw_list(ed);
    draw_preview(ed);
    draw_summary(ed);
    draw_footer(ed);
    draw_buttons(ed);

    fflush(stdout);
}


/*=========================================================
    Editing
=========================================================*/

static void add_copy(
    Editor *ed,
    int index)
{
    const Card *card = &ed->db->cards[index];
    char text[160];

    if (ed->total >= DECK_SIZE)
    {
        set_message(ed, ORANGE, "The deck is full (40 cards).");
        return;
    }

    if (ed->counts[index] >= deck_copy_limit(card))
    {
        snprintf(text, sizeof(text), "At most %d %s of %.*s.",
                 deck_copy_limit(card), deck_copy_limit(card) == 1 ? "copy" : "copies",
                 100, card->name);
        set_message(ed, ORANGE, text);
        return;
    }

    ed->counts[index]++;
    ed->total++;
    ed->dirty = true;

    if (ed->front == NULL && card->card_type == CARD_CREATURE)
        ed->front = card;

    set_message(ed, GRAY, "");
}


static void remove_copy(
    Editor *ed,
    int index)
{
    if (ed->counts[index] <= 0)
        return;

    ed->counts[index]--;
    ed->total--;
    ed->dirty = true;

    if (ed->counts[index] == 0 && ed->front == &ed->db->cards[index])
        ed->front = NULL;

    set_message(ed, GRAY, "");
}


/*
    Edit the deck name on the footer line. Returns false if
    cancelled (Esc).
*/
static bool rename_deck(
    Editor *ed)
{
    char text[NAME_LIMIT + 1];
    int length;
    int y = terminal_height - 5;

    snprintf(text, sizeof(text), "%.*s", NAME_LIMIT, ed->name);
    length = (int)strlen(text);

    while (1)
    {
        int key;

        gotoxy(1, y);
        printf("\033[2K");
        draw_text(LIST_X, y, YELLOW, "Deck name: ");
        draw_text(LIST_X + 11, y, WHITE, "%s_", text);
        draw_text(LIST_X + 11 + NAME_LIMIT + 3, y, DARK_GRAY, "(Enter: OK, Esc: cancel)");
        reset_color();
        fflush(stdout);

        key = read_key();

        if (key == '\n' || key == '\r')
        {
            /* Trim spaces. */
            while (length > 0 && text[length - 1] == ' ')
                text[--length] = '\0';

            if (length == 0)
                continue;

            if (strcmp(text, ed->name) != 0)
                ed->dirty = true;

            snprintf(ed->name, sizeof(ed->name), "%s", text);
            return true;
        }

        if (key == 27)
            return false;

        if ((key == INPUT_BACKSPACE || key == 8) && length > 0)
        {
            text[--length] = '\0';
            continue;
        }

        if (key >= 32 && key < 127 && key != '"' && key != '\\' &&
            length < NAME_LIMIT && !(length == 0 && key == ' '))
        {
            text[length++] = (char)key;
            text[length] = '\0';
        }
    }
}


/*
    decks/<name in lowercase, _ for spaces>.json, not taken
    by another file.
*/
static void new_deck_file(
    const Editor *ed,
    char *out,
    size_t size)
{
    char slug[64];
    size_t n = 0;

    for (const char *p = ed->name; *p != '\0' && n + 1 < sizeof(slug); p++)
    {
        if (isalnum((unsigned char)*p))
            slug[n++] = (char)tolower((unsigned char)*p);
        else if ((*p == ' ' || *p == '-' || *p == '_') && n > 0 && slug[n - 1] != '_')
            slug[n++] = '_';
    }

    while (n > 0 && slug[n - 1] == '_')
        n--;

    slug[n] = '\0';

    if (n == 0)
        snprintf(slug, sizeof(slug), "deck");

    snprintf(out, size, "%s/%s.json", DEFAULT_DECK_PATH, slug);

    for (int i = 2; access(out, F_OK) == 0 && i < 1000; i++)
        snprintf(out, size, "%s/%s_%d.json", DEFAULT_DECK_PATH, slug, i);
}


static bool save(
    Editor *ed)
{
    Deck deck;
    int order[MAX_CARDS];
    int n = 0;
    int count = 0;
    char text[400];

    if (ed->total != DECK_SIZE)
    {
        snprintf(text, sizeof(text), "A deck needs exactly %d cards (it has %d).",
                 DECK_SIZE, ed->total);
        set_message(ed, ORANGE, text);
        return false;
    }

    if (ed->name[0] == '\0' && !rename_deck(ed))
    {
        set_message(ed, ORANGE, "Not saved: the deck needs a name.");
        return false;
    }

    memset(&deck, 0, sizeof(deck));
    snprintf(deck.name, sizeof(deck.name), "%s", ed->name);
    deck.front_card = (Card *)ed->front;

    for (int i = 0; i < ed->db->card_count; i++)
    {
        if (ed->counts[i] > 0)
            order[n++] = i;
    }

    sort_db = ed->db;
    qsort(order, (size_t)n, sizeof(int), compare_cards);

    for (int k = 0; k < n; k++)
    {
        for (int c = 0; c < ed->counts[order[k]] && count < DECK_SIZE; c++)
            deck.cards[count++] = (Card *)&ed->db->cards[order[k]];
    }

    /*
        No front card chosen: the first creature (else the
        first card).
    */
    for (int i = 0; i < count && deck.front_card == NULL; i++)
    {
        if (deck.cards[i]->card_type == CARD_CREATURE)
            deck.front_card = deck.cards[i];
    }

    if (deck.front_card == NULL)
        deck.front_card = deck.cards[0];

    if (ed->file[0] == '\0')
        new_deck_file(ed, ed->file, sizeof(ed->file));

    if (!save_deck(&deck, count, ed->file))
    {
        snprintf(text, sizeof(text), "Could not write %s.", ed->file);
        set_message(ed, RED, text);
        return false;
    }

    ed->front = deck.front_card;
    ed->dirty = false;
    snprintf(text, sizeof(text), "Saved to %s.", ed->file);
    set_message(ed, GREEN, text);

    return true;
}


/*
    Mouse over the list: which row, and was it on [-] / [+]?
*/
static int row_at(
    const Editor *ed,
    int x,
    int y,
    int *column)
{
    int row = y - (TOP_Y + 2) + ed->scroll;

    if (y < TOP_Y + 2 || y >= TOP_Y + 2 + list_rows() ||
        x < LIST_X || x >= LIST_X + LIST_WIDTH ||
        row < 0 || row >= ed->row_count)
    {
        return -1;
    }

    *column = x - LIST_X;
    return row;
}


static void move_to(
    Editor *ed,
    int row)
{
    int old = ed->current;
    int old_scroll = ed->scroll;

    if (row < 0 || row >= ed->row_count || row == old)
        return;

    ed->current = row;
    keep_visible(ed);

    if (ed->scroll != old_scroll)
    {
        draw_list(ed);
    }
    else
    {
        draw_row(ed, old);
        draw_row(ed, row);
    }

    draw_preview(ed);
    fflush(stdout);
}


/*
    Returns true if the deck was saved.
*/
static bool edit_deck(
    const CardDatabase *db,
    const Deck *source)
{
    static Editor ed;
    BoardPosition saved_slot = inspection_slot;
    bool saved = false;
    bool confirm_leave = false;

    memset(&ed, 0, sizeof(ed));
    ed.db = db;
    ed.hovered_button = -1;
    ed.message_color = GRAY;

    if (source != NULL)
    {
        snprintf(ed.name, sizeof(ed.name), "%s", source->name);
        snprintf(ed.file, sizeof(ed.file), "%s", source->file);
        ed.front = source->front_card;

        for (int i = 0; i < DECK_SIZE; i++)
        {
            if (source->cards[i] != NULL)
            {
                ed.counts[card_index(&ed, source->cards[i])]++;
                ed.total++;
            }
        }

        set_message(&ed, GRAY, "Editing an existing deck: Enter saves over its file.");
    }
    else
    {
        set_message(&ed, GRAY, "New deck: add 40 cards, name it (N) and save (Enter).");
    }

    refilter(&ed);
    draw_all(&ed);

    while (1)
    {
        int key = editor_key();
        bool redraw = false;

        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
        {
            int column = 0;
            int row = row_at(&ed, mouse_cell_x, mouse_cell_y, &column);
            int hit = -1;

            for (int i = 0; i < BUTTON_COUNT; i++)
            {
                if (mouse_cell_y == ed.buttons[i].y &&
                    mouse_cell_x >= ed.buttons[i].x &&
                    mouse_cell_x < ed.buttons[i].x + text_width(ed.buttons[i].label))
                {
                    hit = i;
                }
            }

            if (hit != ed.hovered_button)
            {
                ed.hovered_button = hit;
                draw_buttons(&ed);
                fflush(stdout);
            }

            if (row >= 0)
                move_to(&ed, row);

            if (key == INPUT_MOUSE_MOVE)
                continue;

            if (hit >= 0)
            {
                key = ed.buttons[hit].key;
            }
            else if (row >= 0 && column >= MINUS_COL && column < MINUS_COL + 3)
            {
                key = '-';
            }
            else if (row >= 0 && column >= PLUS_COL && column < PLUS_COL + 3)
            {
                key = '+';
            }
            else
            {
                continue;
            }
        }

        if (key != 27)
            confirm_leave = false;

        switch (key)
        {
        case 'w':
            move_to(&ed, ed.current - 1);
            continue;

        case 's':
            move_to(&ed, ed.current + 1);
            continue;

        case INPUT_SCROLL_UP:
            move_to(&ed, ed.current - 3 < 0 ? 0 : ed.current - 3);
            continue;

        case INPUT_SCROLL_DOWN:
            move_to(&ed, ed.current + 3 >= ed.row_count ? ed.row_count - 1 : ed.current + 3);
            continue;

        case 'd':
        case '+':
        case '=':
            if (ed.row_count > 0)
                add_copy(&ed, ed.rows[ed.current]);
            redraw = true;
            break;

        case 'a':
        case '-':
            if (ed.row_count > 0)
                remove_copy(&ed, ed.rows[ed.current]);

            if (ed.filter == SHOW_IN_DECK)
                refilter(&ed);
            redraw = true;
            break;

        case 't':
            ed.filter = (ed.filter + 1) % SHOW_COUNT;
            refilter(&ed);
            redraw = true;
            break;

        case 'f':
            if (ed.row_count > 0)
            {
                const Card *card = &db->cards[ed.rows[ed.current]];

                if (ed.counts[ed.rows[ed.current]] > 0)
                {
                    ed.front = card;
                    ed.dirty = true;
                    set_message(&ed, GRAY, "");
                }
                else
                {
                    set_message(&ed, ORANGE, "The front card must be in the deck.");
                }
            }
            redraw = true;
            break;

        case 'n':
            rename_deck(&ed);
            redraw = true;
            break;

        case '\n':
            saved = save(&ed) || saved;
            redraw = true;
            break;

        case 27:
        case 'q':
            if (ed.dirty && !confirm_leave)
            {
                confirm_leave = true;
                set_message(&ed, ORANGE,
                            "Unsaved changes. Esc again to leave without saving, Enter to save.");
                redraw = true;
                break;
            }

            inspection_slot = saved_slot;
            return saved;

        default:
            break;
        }

        if (redraw)
            draw_all(&ed);
    }
}


/*=========================================================
    Deck list
=========================================================*/

#define PICK_WIDTH 40

static void draw_pick_item(
    int x,
    int y,
    const char *text,
    bool selected)
{
    draw_text(x, y, selected ? YELLOW : WHITE, "%s %-*.*s",
              selected ? ">" : " ", PICK_WIDTH - 2, PICK_WIDTH - 2, text);
    reset_color();
}


/*
    -1: back, 0: new deck, 1+: decks->decks[n - 1].
*/
static int pick_deck(
    const DeckDatabase *decks)
{
    static int current = 0;
    int count = decks->deck_count + 1;
    int x;
    int y;
    int first;
    int visible;
    bool redraw = true;

    if (current >= count)
        current = 0;

    while (1)
    {
        int key;

        get_terminal_size();
        visible = terminal_height - 12;

        if (visible > count)
            visible = count;

        first = current >= visible ? current - visible + 1 : 0;
        x = terminal_width / 2 - PICK_WIDTH / 2;
        y = 6;

        if (redraw)
        {
            clear_screen();
            hide_cursor();
            draw_text(terminal_width / 2 - 6, 2, YELLOW, "DECK BUILDER");
            draw_text(terminal_width / 2 - 14, 4, GRAY, "Choose a deck to edit, or a new one");

            for (int i = first; i < first + visible; i++)
            {
                draw_pick_item(x, y + (i - first), i == 0 ? "+ New deck" : decks->decks[i - 1].name,
                               i == current);
            }

            draw_text(terminal_width / 2 - 30, y + visible + 2, DARK_GRAY,
                      "W / S or arrows: move    Enter or click: choose    Esc: back");
            reset_color();
            fflush(stdout);
            redraw = false;
        }

        key = editor_key();

        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
        {
            int row = mouse_cell_y - y + first;

            if (mouse_cell_y < y || mouse_cell_y >= y + visible ||
                mouse_cell_x < x || mouse_cell_x >= x + PICK_WIDTH)
            {
                continue;
            }

            if (row != current)
            {
                current = row;
                redraw = true;
            }

            if (key == INPUT_MOUSE_CLICK)
                return current;

            continue;
        }

        switch (key)
        {
        case 'w':
        case INPUT_SCROLL_UP:
            if (current > 0)
            {
                current--;
                redraw = true;
            }
            break;

        case 's':
        case INPUT_SCROLL_DOWN:
            if (current < count - 1)
            {
                current++;
                redraw = true;
            }
            break;

        case '\n':
            return current;

        case 27:
        case 'q':
            return -1;
        }
    }
}


void deck_builder_menu(
    CardDatabase *cards,
    DeckDatabase *decks)
{
    if (cards == NULL || decks == NULL)
        return;

    play_music(MUSIC_BROWSER);

    while (1)
    {
        int choice = pick_deck(decks);

        if (choice < 0)
            return;

        if (edit_deck(cards, choice == 0 ? NULL : &decks->decks[choice - 1]))
        {
            /*
                load_decks prints; keep it off the screen.
            */
            FILE *real = stdout;
            FILE *quiet = fopen("/dev/null", "w");

            fflush(stdout);

            if (quiet != NULL)
                stdout = quiet;

            load_decks(decks, cards, DEFAULT_DECK_PATH);

            if (quiet != NULL)
            {
                stdout = real;
                fclose(quiet);
            }
        }
    }
}
