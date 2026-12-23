#include "menu.h"
#include "access.h"
#include "board_art.h"
#include "inspection.h"
#include "selection.h"
#include "platform.h"
#include "board_state.h"
#include "card_artwork.h"
#include "settings.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/*=========================================================
    Helpers
=========================================================*/

/*
    A clickable label on a full-screen page.
*/
typedef struct
{
    int x;
    int y;
    const char *label;
} Button;


static int text_width(
    const char *text)
{
    int width = 0;

    /*
        UTF-8: count characters, not bytes.
    */
    for (; *text != '\0'; text++)
    {
        if (((unsigned char)*text & 0xC0) != 0x80)
            width++;
    }

    return width;
}


static void centered(
    int y,
    Color color,
    const char *text)
{
    draw_text(terminal_width / 2 - text_width(text) / 2 + 1, y, color, "%s", text);
}


static void draw_button(
    const Button *button,
    bool hovered)
{
    draw_text(button->x, button->y, hovered ? HOVER_COLOR : WHITE,
              "%s", button->label);
    reset_color();
}


static bool button_hit(
    const Button *button,
    int x,
    int y)
{
    return y == button->y &&
           x >= button->x &&
           x < button->x + text_width(button->label);
}


/*
    Arrow keys as w / a / s / d.
*/
static int menu_key(void)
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


/*
    Previous / page counter / next / back, along the bottom
    of a paged screen. Returns the key a click on one of
    them stands for ('a', 'd', 27), or 0.
*/
#define NAV_PREV 0
#define NAV_NEXT 1
#define NAV_BACK 2

static void nav_buttons(
    Button buttons[3],
    int y)
{
    static const char *labels[3] = {
        "[ < Prev (A) ]", "[ Next (D) > ]", "[ Back (Esc) ]"
    };
    int center = terminal_width / 2;

    buttons[NAV_PREV] = (Button){ center - 34, y, labels[NAV_PREV] };
    buttons[NAV_NEXT] = (Button){ center + 20, y, labels[NAV_NEXT] };
    buttons[NAV_BACK] = (Button){ center - 6, y + 2, labels[NAV_BACK] };
}


static int nav_mouse(
    Button buttons[3],
    int key,
    int *hovered)
{
    int hit = -1;

    for (int i = 0; i < 3; i++)
    {
        if (button_hit(&buttons[i], mouse_cell_x, mouse_cell_y))
            hit = i;
    }

    if (hit != *hovered)
    {
        if (*hovered >= 0)
            draw_button(&buttons[*hovered], false);

        if (hit >= 0)
            draw_button(&buttons[hit], true);

        *hovered = hit;
        fflush(stdout);
    }

    if (key != INPUT_MOUSE_CLICK || hit < 0)
        return 0;

    switch (hit)
    {
    case NAV_PREV: return 'a';
    case NAV_NEXT: return 'd';
    default:       return 27;
    }
}


/*=========================================================
    Title menu
=========================================================*/

#define LOGO_ROWS 5

static const char *const LOGO[LOGO_ROWS] = {
    "█████ ████  █████ █     █     █████     ██      █   █ ███ █████  ███  ████  ████  █████",
    "█     █   █ █     █     █     █        █  █     █   █  █     █  █   █ █   █ █   █ █    ",
    "█████ ████  ████  █     █     █████     ██ █    █ █ █  █    █   █████ ████  █   █ █████",
    "    █ █     █     █     █         █    █  █     ██ ██  █   █    █   █ █  █  █   █     █",
    "█████ █     █████ █████ █████ █████     ██ █    █   █ ███ █████ █   █ █   █ ████  █████",
};

static const Color LOGO_COLORS[LOGO_ROWS] = {
    MAGENTA, PURPLE, PURPLE, LIGHT_BLUE, CYAN
};

#define MENU_ITEM_WIDTH 28


static void draw_menu_item(
    int x,
    int y,
    const char *text,
    bool selected)
{
    char line[MENU_ITEM_WIDTH + 1];
    int width = text_width(text);
    int left = (MENU_ITEM_WIDTH - 4 - width) / 2;

    if (left < 0)
        left = 0;

    snprintf(line, sizeof(line), "%s%*s%s%*s%s",
             selected ? "> " : "  ",
             left, "", text,
             MENU_ITEM_WIDTH - 4 - left - width, "",
             selected ? " <" : "  ");

    draw_text(x, y, selected ? YELLOW : WHITE, "%s", line);
    reset_color();
}


int title_menu(
    const char *subtitle,
    const char *const *items,
    int item_count)
{
    /*
        Coming back to a menu, the cursor stays on its last
        choice (each menu, told apart by its item list,
        remembers its own).
    */
    #define REMEMBERED_MENUS 4
    static const char *const *menus[REMEMBERED_MENUS];
    static int remembered[REMEMBERED_MENUS];
    int slot = 0;
    int last;
    int current;

    for (int i = 0; i < REMEMBERED_MENUS; i++)
    {
        if (menus[i] == items || menus[i] == NULL)
        {
            slot = i;
            break;
        }
    }

    menus[slot] = items;
    last = remembered[slot];
    current = last < item_count ? last : 0;
    bool redraw = true;
    int item_x = 0;
    int item_y = 0;

    if (item_count <= 0)
        return -1;

    while (1)
    {
        int key;

        if (redraw)
        {
            int logo_y;

            play_music(MUSIC_TITLE);

            get_terminal_size();
            clear_screen();

            logo_y = terminal_height / 2 - (LOGO_ROWS + 6 + item_count * 2) / 2;

            if (logo_y < 2)
                logo_y = 2;

            for (int row = 0; row < LOGO_ROWS; row++)
                centered(logo_y + row, LOGO_COLORS[row], LOGO[row]);

            if (subtitle != NULL)
                centered(logo_y + LOGO_ROWS + 2, GRAY, subtitle);

            item_x = terminal_width / 2 - MENU_ITEM_WIDTH / 2 + 1;
            item_y = logo_y + LOGO_ROWS + 5;

            for (int i = 0; i < item_count; i++)
                draw_menu_item(item_x, item_y + i * 2, items[i], i == current);

            centered(item_y + item_count * 2 + 2, DARK_GRAY,
                     "W / S or arrows: move    Enter or click: choose    Esc: quit");

            hide_cursor();
            fflush(stdout);
            redraw = false;
        }

        key = menu_key();

        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
        {
            int hit = -1;

            for (int i = 0; i < item_count; i++)
            {
                if (mouse_cell_y == item_y + i * 2 &&
                    mouse_cell_x >= item_x &&
                    mouse_cell_x < item_x + MENU_ITEM_WIDTH)
                {
                    hit = i;
                }
            }

            if (hit < 0)
                continue;

            if (hit != current)
            {
                draw_menu_item(item_x, item_y + current * 2, items[current], false);
                current = hit;
                draw_menu_item(item_x, item_y + current * 2, items[current], true);
                fflush(stdout);
            }

            if (key == INPUT_MOUSE_CLICK)
                return remembered[slot] = current;

            continue;
        }

        switch (key)
        {
        case 'w':
            if (current > 0)
            {
                draw_menu_item(item_x, item_y + current * 2, items[current], false);
                current--;
                draw_menu_item(item_x, item_y + current * 2, items[current], true);
                fflush(stdout);
            }
            break;

        case 's':
            if (current < item_count - 1)
            {
                draw_menu_item(item_x, item_y + current * 2, items[current], false);
                current++;
                draw_menu_item(item_x, item_y + current * 2, items[current], true);
                fflush(stdout);
            }
            break;

        case '\n':
            return remembered[slot] = current;

        case 27:
            return -1;
        }
    }
}


/*=========================================================
    Rules
=========================================================*/

#define RULES_MAX_LINES  2000
#define RULES_MAX_PAGES  200
#define RULES_LINE_SIZE  256
#define RULES_MAX_WIDTH  100
#define RULES_MAX_ROWS   26

typedef enum
{
    LINE_TEXT,
    LINE_TITLE,
    LINE_PAGE_BREAK
} RuleLineKind;

typedef struct
{
    RuleLineKind kind;
    char text[RULES_LINE_SIZE];
} RuleLine;

static RuleLine rule_lines[RULES_MAX_LINES];
static int rule_line_count;


static void add_rule_line(
    RuleLineKind kind,
    const char *text,
    int length)
{
    if (rule_line_count >= RULES_MAX_LINES)
        return;

    if (length >= RULES_LINE_SIZE)
        length = RULES_LINE_SIZE - 1;

    rule_lines[rule_line_count].kind = kind;
    memcpy(rule_lines[rule_line_count].text, text, length);
    rule_lines[rule_line_count].text[length] = '\0';
    rule_line_count++;
}


/*
    Word-wrap one paragraph (bullets keep a hanging indent).
*/
static void wrap_paragraph(
    const char *text,
    int width)
{
    char line[RULES_LINE_SIZE];
    int indent = 0;
    int length = (int)strlen(text);
    int start = 0;
    bool first = true;

    if (length >= 2 && (text[0] == '-' || text[0] == '*') && text[1] == ' ')
        indent = 2;

    while (start < length)
    {
        int room = width - (first ? 0 : indent);
        int end = start + room;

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

        snprintf(line, sizeof(line), "%*s%.*s",
                 first ? 0 : indent, "", end - start, text + start);
        add_rule_line(LINE_TEXT, line, (int)strlen(line));

        first = false;
        start = end;

        while (start < length && text[start] == ' ')
            start++;
    }
}


/*
    Read RULES_FILE into wrapped lines. False if missing.
*/
static bool load_rules(
    int width)
{
    FILE *file = fopen(RULES_FILE, "r");
    char raw[2048];
    char paragraph[4096];

    rule_line_count = 0;
    paragraph[0] = '\0';

    if (file == NULL)
        return false;

    while (1)
    {
        bool end = fgets(raw, sizeof(raw), file) == NULL;
        int length = end ? 0 : (int)strcspn(raw, "\r\n");
        bool blank = true;

        if (!end)
            raw[length] = '\0';

        for (int i = 0; i < length; i++)
        {
            if (raw[i] != ' ' && raw[i] != '\t')
                blank = false;
        }

        /*
            A paragraph ends at a blank line, a title, a
            bullet or the end of the file.
        */
        if (paragraph[0] != '\0' &&
            (end || blank || raw[0] == '#' ||
             ((raw[0] == '-' || raw[0] == '*') && raw[1] == ' ')))
        {
            wrap_paragraph(paragraph, width);
            paragraph[0] = '\0';

            if (end || blank)
                add_rule_line(LINE_TEXT, "", 0);
        }

        if (end)
            break;

        if (blank)
            continue;

        if (raw[0] == '#' && raw[1] == ' ')
        {
            if (rule_line_count > 0)
                add_rule_line(LINE_PAGE_BREAK, "", 0);

            add_rule_line(LINE_TITLE, raw + 2, length - 2);
            continue;
        }

        if (paragraph[0] != '\0')
            strncat(paragraph, " ", sizeof(paragraph) - strlen(paragraph) - 1);

        strncat(paragraph, raw, sizeof(paragraph) - strlen(paragraph) - 1);
    }

    fclose(file);

    return true;
}


/*
    Split the lines into pages of at most `rows` lines.
    Returns the page count; page p is lines
    [starts[p], starts[p + 1]).
*/
static int paginate_rules(
    int rows,
    int starts[RULES_MAX_PAGES + 1],
    int titles[RULES_MAX_PAGES])
{
    int pages = 0;
    int title = -1;
    int i = 0;

    while (i < rule_line_count && pages < RULES_MAX_PAGES)
    {
        int used = 0;

        if (rule_lines[i].kind == LINE_PAGE_BREAK)
        {
            i++;
            continue;
        }

        if (rule_lines[i].kind == LINE_TITLE)
        {
            title = i;
            i++;
        }

        /*
            Skip blank lines at the top of a page.
        */
        while (i < rule_line_count && rule_lines[i].kind == LINE_TEXT &&
               rule_lines[i].text[0] == '\0')
        {
            i++;
        }

        starts[pages] = i;
        titles[pages] = title;

        while (i < rule_line_count && used < rows &&
               rule_lines[i].kind == LINE_TEXT)
        {
            i++;
            used++;
        }

        if (used > 0)
            pages++;
    }

    starts[pages] = i;

    return pages;
}


/*---------------------------------------------------------
    Keyword colours

    The rules text is plain; when it's drawn, game terms are
    coloured the way the game shows them: statuses in their
    counter colours, attack types and card types in theirs,
    abilities in yellow, HP green, mana cyan. Matching is
    whole-word and case-sensitive, longest keyword first, and
    accepts a plural "s".
---------------------------------------------------------*/

typedef struct
{
    char word[32];
    Color color;
} Keyword;

#define MAX_KEYWORDS 96

static Keyword keywords[MAX_KEYWORDS];
static int keyword_count = 0;


static void add_keyword(
    const char *word,
    Color color)
{
    if (keyword_count >= MAX_KEYWORDS)
        return;

    snprintf(keywords[keyword_count].word, sizeof(keywords[0].word), "%s", word);
    keywords[keyword_count].color = color;
    keyword_count++;
}


static int keyword_longer_first(
    const void *a,
    const void *b)
{
    return (int)strlen(((const Keyword *)b)->word) -
           (int)strlen(((const Keyword *)a)->word);
}


static void build_keywords(void)
{
    static const char *const ABILITIES[] = {
        "First Strike", "Guardian", "Healer", "Vampirism",
        "Multiple Attacks", "Berserk", "Mana Harvest",
        "Mana Generation", "Army", "Call Kin", "Poison Tip",
        "Flammable", "Cold Touch", "Blight Touch", "Counter",
        "Immunities", "Usage"
    };
    static const char *const CARD_TYPES[] = {
        "Creature", "creature", "Spell", "spell",
        "Artifact", "artifact", "Environment", "environment"
    };
    static const CardType CARD_TYPE_OF[] = {
        CARD_CREATURE, CARD_CREATURE, CARD_SPELL, CARD_SPELL,
        CARD_ARTIFACT, CARD_ARTIFACT, CARD_ENVIRONMENT, CARD_ENVIRONMENT
    };

    if (keyword_count > 0)
        return;

    for (int s = 0; s < STATUS_COUNT; s++)
        add_keyword(status_name(s), status_color(s));

    add_keyword("Invincible", status_color(STATUS_INVINCIBILITY));
    add_keyword("Frozen", status_color(STATUS_FREEZE));

    for (int a = ATTACK_NONE + 1; a < ATTACK_TYPE_COUNT; a++)
        add_keyword(attack_type_name(a), ATK_TYPE_COLORS[a]);

    for (size_t i = 0; i < sizeof(CARD_TYPES) / sizeof(CARD_TYPES[0]); i++)
    {
        /*
            Environments have no colour of their own.
        */
        Color color = CARD_TYPE_OF[i] == CARD_ENVIRONMENT ?
                      LIGHT_BROWN : CARD_TYPE_COLORS[CARD_TYPE_OF[i]];

        add_keyword(CARD_TYPES[i], color);
    }

    for (size_t i = 0; i < sizeof(ABILITIES) / sizeof(ABILITIES[0]); i++)
        add_keyword(ABILITIES[i], YELLOW);

    add_keyword("HP", GREEN);
    add_keyword("ATK", RED);
    add_keyword("mana", CYAN);
    add_keyword("Mana", CYAN);

    qsort(keywords, keyword_count, sizeof(Keyword), keyword_longer_first);
}


static bool is_word_char(
    char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}


/*
    Length of the keyword (plus a plural "s") starting at
    text[i], or 0. *color gets its colour.
*/
static int keyword_at(
    const char *text,
    int i,
    Color *color)
{
    if (i > 0 && is_word_char(text[i - 1]))
        return 0;

    for (int k = 0; k < keyword_count; k++)
    {
        int length = (int)strlen(keywords[k].word);

        if (strncmp(text + i, keywords[k].word, length) != 0)
            continue;

        if (text[i + length] == 's' && !is_word_char(text[i + length + 1]))
            length++;

        if (is_word_char(text[i + length]))
            continue;

        *color = keywords[k].color;
        return length;
    }

    return 0;
}


static void draw_rich_line(
    int x,
    int y,
    const char *text)
{
    int i = 0;
    int start = 0;

    gotoxy(x, y);
    set_color(WHITE);

    while (text[i] != '\0')
    {
        Color color;
        int length = keyword_at(text, i, &color);

        if (length == 0)
        {
            i++;
            continue;
        }

        printf("%.*s", i - start, text + start);

        set_color(color);
        printf("%.*s", length, text + i);
        set_color(WHITE);

        i += length;
        start = i;
    }

    printf("%s", text + start);
    reset_color();
}


void show_rules(void)
{
    static int starts[RULES_MAX_PAGES + 1];
    static int titles[RULES_MAX_PAGES];
    int pages;
    int page = 0;
    bool redraw = true;
    Button buttons[3];
    int hovered = -1;
    int width;
    int rows;
    int top;
    int left;

    build_keywords();
    get_terminal_size();

    width = terminal_width - 10;

    if (width > RULES_MAX_WIDTH)
        width = RULES_MAX_WIDTH;

    rows = terminal_height - 14;

    if (rows > RULES_MAX_ROWS)
        rows = RULES_MAX_ROWS;

    if (rows < 5)
        rows = 5;

    play_music(MUSIC_BROWSER);

    if (!load_rules(width))
    {
        clear_screen();
        centered(terminal_height / 2, RED, "Could not open " RULES_FILE);
        centered(terminal_height / 2 + 2, GRAY, "Press any key");
        fflush(stdout);
        read_key();
        return;
    }

    pages = paginate_rules(rows, starts, titles);

    if (pages == 0)
        return;

    top = terminal_height / 2 - (rows + 9) / 2;

    if (top < 2)
        top = 2;

    left = terminal_width / 2 - width / 2;

    while (1)
    {
        int key;

        if (redraw)
        {
            char counter[64];
            int end = page + 1 <= pages ? starts[page + 1] : rule_line_count;
            int y = top + 3;

            clear_screen();
            hide_cursor();

            draw_frame(left - 3, top - 1, width + 4, rows + 5, LIGHT_YELLOW);

            centered(top, YELLOW,
                     titles[page] >= 0 ? rule_lines[titles[page]].text : "Rules");

            for (int i = starts[page]; i < end && i < rule_line_count; i++)
            {
                if (rule_lines[i].kind != LINE_TEXT)
                    continue;

                draw_rich_line(left, y++, rule_lines[i].text);
            }

            snprintf(counter, sizeof(counter), "Page %d / %d", page + 1, pages);
            nav_buttons(buttons, top + rows + 6);
            centered(buttons[0].y, GRAY, counter);

            for (int i = 0; i < 3; i++)
                draw_button(&buttons[i], i == hovered);

            reset_color();
            fflush(stdout);
            redraw = false;
        }

        key = menu_key();

        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
        {
            key = nav_mouse(buttons, key, &hovered);

            if (key == 0)
                continue;
        }

        if ((key == 'a' || key == 'w') && page > 0)
        {
            page--;
            redraw = true;
        }
        else if ((key == 'd' || key == 's' || key == '\n' || key == ' ') &&
                 page < pages - 1)
        {
            page++;
            redraw = true;
        }
        else if (key == 27 || key == 'q')
        {
            return;
        }
    }
}


/*=========================================================
    Card browser
=========================================================*/

typedef enum
{
    FILTER_ALL,
    FILTER_CREATURES,
    FILTER_SPELLS,
    FILTER_ARTIFACTS,
    FILTER_ENVIRONMENTS,
    FILTER_COUNT
} CardFilter;

static const char *const FILTER_NAMES[FILTER_COUNT] = {
    "All cards", "Creatures", "Spells", "Artifacts", "Environments"
};


static bool filter_accepts(
    CardFilter filter,
    const Card *card)
{
    switch (filter)
    {
    case FILTER_CREATURES:    return card->card_type == CARD_CREATURE;
    case FILTER_SPELLS:       return card->card_type == CARD_SPELL;
    case FILTER_ARTIFACTS:    return card->card_type == CARD_ARTIFACT;
    case FILTER_ENVIRONMENTS: return card->card_type == CARD_ENVIRONMENT;
    default:                  return true;
    }
}


void card_browser(
    const CardDatabase *db)
{
    BoardPosition saved_slot = inspection_slot;
    CardFilter filter = FILTER_ALL;
    int shown[MAX_CARDS];
    int count = 0;
    int current = 0;
    bool refilter = true;
    bool redraw = true;
    Button buttons[3];
    Button filter_button;
    int hovered = -1;
    bool filter_hovered = false;
    char filter_label[64];

    if (db == NULL || db->card_count == 0)
        return;

    play_music(MUSIC_BROWSER);

    while (1)
    {
        int key;

        if (refilter)
        {
            count = 0;

            for (int i = 0; i < db->card_count; i++)
            {
                if (filter_accepts(filter, &db->cards[i]))
                    shown[count++] = i;
            }

            current = 0;
            refilter = false;
            redraw = true;
        }

        if (redraw)
        {
            char counter[64];
            int box_x;
            int box_y;

            get_terminal_size();
            clear_screen();
            hide_cursor();

            box_x = terminal_width / 2 - (INSPECTION_WIDTH + 2) / 2;
            box_y = terminal_height / 2 - (INSPECTION_HEIGHT + 2) / 2 - 2;

            if (box_y < 4)
                box_y = 4;

            centered(box_y - 3, YELLOW, "CARD BROWSER");

            snprintf(filter_label, sizeof(filter_label),
                     "[ Show: %s (T) ]", FILTER_NAMES[filter]);
            filter_button = (Button){
                terminal_width / 2 - text_width(filter_label) / 2 + 1,
                box_y - 2,
                filter_label
            };
            draw_button(&filter_button, filter_hovered);

            draw_frame(box_x, box_y, INSPECTION_WIDTH, INSPECTION_HEIGHT, LIGHT_YELLOW);

            inspection_slot.x = box_x;
            inspection_slot.y = box_y;

            if (count > 0)
            {
                const char *artist = art_credit(&db->cards[shown[current]]);

                inspect_card(&db->cards[shown[current]], NULL);

                if (artist != NULL)
                {
                    char credit[128];

                    snprintf(credit, sizeof(credit), "ASCII art: %s", artist);
                    centered(box_y + INSPECTION_HEIGHT + 2, DARK_GRAY, credit);
                }
            }
            else
            {
                draw_text(box_x + 2, box_y + 2, GRAY, "No cards of this type yet.");
            }

            nav_buttons(buttons, box_y + INSPECTION_HEIGHT + 3);

            snprintf(counter, sizeof(counter), "%d / %d",
                     count > 0 ? current + 1 : 0, count);
            centered(buttons[0].y, GRAY, counter);

            for (int i = 0; i < 3; i++)
                draw_button(&buttons[i], i == hovered);

            reset_color();
            fflush(stdout);
            redraw = false;
        }

        key = menu_key();

        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
        {
            bool over = button_hit(&filter_button, mouse_cell_x, mouse_cell_y);

            if (over != filter_hovered)
            {
                filter_hovered = over;
                draw_button(&filter_button, over);
                fflush(stdout);
            }

            if (over && key == INPUT_MOUSE_CLICK)
            {
                key = 't';
            }
            else
            {
                key = nav_mouse(buttons, key, &hovered);

                if (key == 0)
                    continue;
            }
        }

        if ((key == 'a' || key == 'w') && current > 0)
        {
            current--;
            redraw = true;
        }
        else if ((key == 'd' || key == 's') && current < count - 1)
        {
            current++;
            redraw = true;
        }
        else if (key == 't')
        {
            filter = (filter + 1) % FILTER_COUNT;
            refilter = true;
        }
        else if (key == 27 || key == 'q')
        {
            break;
        }
    }

    inspection_slot = saved_slot;
}


/*
    "Your name" screen: type, Backspace, Enter saves, Esc
    keeps the old name. An empty name means the default.
*/
void edit_player_name(void)
{
    char text[PLAYER_NAME_LIMIT + 1];

    snprintf(text, sizeof(text), "%s", player_name());

    if (edit_text("Your name", "Up to 16 letters. Empty: \"" DEFAULT_PLAYER_NAME "\"",
                  text, PLAYER_NAME_LIMIT))
    {
        set_player_name(text);
    }
}


bool edit_text(
    const char *title,
    const char *hint,
    char *text,
    int limit)
{
    char line[256];
    int length = (int)strlen(text);
    bool redraw = true;

    if (limit > (int)sizeof(line) - 2)
        limit = (int)sizeof(line) - 2;

    if (length > limit)
        text[length = limit] = '\0';

    while (1)
    {
        int key;

        if (redraw)
        {
            int y;

            get_terminal_size();
            clear_screen();
            y = terminal_height / 2 - 3;

            centered(y, YELLOW, title);
            snprintf(line, sizeof(line), "%s_", text);
            draw_text(terminal_width / 2 - limit / 2 + 1, y + 2, WHITE, "%-*s",
                      limit + 1, line);

            if (hint != NULL)
                centered(y + 4, DARK_GRAY, hint);

            centered(y + 6, DARK_GRAY, "Enter: OK    Backspace: erase    Esc: cancel");
            reset_color();
            hide_cursor();
            fflush(stdout);
        }

        key = read_key();
        redraw = true;

        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
            redraw = false;
        else if (key == '\n' || key == '\r')
            return true;
        else if (key == 27 || key == INPUT_MOUSE_RIGHT)
            return false;
        else if ((key == INPUT_BACKSPACE || key == 8) && length > 0)
            text[--length] = '\0';
        else if (key >= 32 && key < 127 && length < limit &&
                 !(length == 0 && key == ' '))
        {
            text[length++] = (char)key;
            text[length] = '\0';
        }
    }
}


void message_screen(
    Color title_color,
    const char *title,
    const char *const *lines,
    int line_count,
    const char *footer)
{
    int y;

    get_terminal_size();
    clear_screen();

    y = terminal_height / 2 - (line_count + 6) / 2;

    if (y < 1)
        y = 1;

    centered(y, title_color, title);

    for (int i = 0; i < line_count; i++)
    {
        if (lines[i] != NULL)
            centered(y + 2 + i, WHITE, lines[i]);
    }

    if (footer != NULL)
        centered(y + line_count + 4, DARK_GRAY, footer);

    reset_color();
    hide_cursor();
    fflush(stdout);
}


void show_message(
    const char *title,
    const char *line)
{
    const char *lines[1] = { line };

    message_screen(YELLOW, title, lines, 1, "Press any key");
    flush_pending_input();

    while (1)
    {
        int key = read_key();

        if (key != INPUT_MOUSE_MOVE && key != INPUT_SCROLL_UP && key != INPUT_SCROLL_DOWN)
            return;
    }
}


/*=========================================================
    End screen
=========================================================*/

#define BANNER_ROWS 5

typedef struct
{
    char letter;
    const char *rows[BANNER_ROWS];
} BannerGlyph;

static const BannerGlyph BANNER_GLYPHS[] = {
    { 'A', { " ███ ", "█   █", "█████", "█   █", "█   █" } },
    { 'C', { " ████", "█    ", "█    ", "█    ", " ████" } },
    { 'D', { "████ ", "█   █", "█   █", "█   █", "████ " } },
    { 'E', { "█████", "█    ", "████ ", "█    ", "█████" } },
    { 'F', { "█████", "█    ", "████ ", "█    ", "█    " } },
    { 'I', { "███", " █ ", " █ ", " █ ", "███" } },
    { 'O', { " ███ ", "█   █", "█   █", "█   █", " ███ " } },
    { 'R', { "████ ", "█   █", "████ ", "█  █ ", "█   █" } },
    { 'T', { "█████", "  █  ", "  █  ", "  █  ", "  █  " } },
    { 'V', { "█   █", "█   █", "█   █", " █ █ ", "  █  " } },
    { 'W', { "█   █", "█   █", "█ █ █", "██ ██", "█   █" } },
    { 'Y', { "█   █", " █ █ ", "  █  ", "  █  ", "  █  " } },
};


static const BannerGlyph *banner_glyph(
    char letter)
{
    for (size_t i = 0; i < sizeof(BANNER_GLYPHS) / sizeof(BANNER_GLYPHS[0]); i++)
    {
        if (BANNER_GLYPHS[i].letter == letter)
            return &BANNER_GLYPHS[i];
    }

    return NULL;
}


/*
    `word` in block letters, centred, starting at row y.
*/
static void draw_banner(
    int y,
    const char *word,
    const Color colors[BANNER_ROWS])
{
    for (int row = 0; row < BANNER_ROWS; row++)
    {
        char line[256] = "";

        for (const char *c = word; *c != '\0'; c++)
        {
            const BannerGlyph *glyph = banner_glyph(*c);

            if (glyph == NULL)
                continue;

            if (c != word)
                strncat(line, " ", sizeof(line) - strlen(line) - 1);

            strncat(line, glyph->rows[row], sizeof(line) - strlen(line) - 1);
        }

        centered(y + row, colors[row], line);
    }
}


#define END_LABEL_WIDTH  22
#define END_COLUMN_WIDTH 26
#define END_TABLE_WIDTH  (END_LABEL_WIDTH + 2 * END_COLUMN_WIDTH)


static void stat_row(
    int y,
    Color color,
    const char *label,
    const char *left,
    const char *right)
{
    int x = terminal_width / 2 - END_TABLE_WIDTH / 2 + 1;

    draw_text(x, y, GRAY, "%-*s", END_LABEL_WIDTH, label);
    draw_text(x + END_LABEL_WIDTH, y, color, "%-*.*s", END_COLUMN_WIDTH, END_COLUMN_WIDTH - 1, left);
    draw_text(x + END_LABEL_WIDTH + END_COLUMN_WIDTH, y, color, "%-*.*s",
              END_COLUMN_WIDTH, END_COLUMN_WIDTH - 1, right);
}


static void stat_numbers(
    int y,
    const char *label,
    int left,
    int right)
{
    char a[16];
    char b[16];

    snprintf(a, sizeof(a), "%d", left);
    snprintf(b, sizeof(b), "%d", right);

    stat_row(y, WHITE, label, a, b);
}


static void card_stat(
    char *out,
    size_t size,
    const Card *card,
    int amount)
{
    if (card == NULL)
        snprintf(out, size, "-");
    else
        snprintf(out, size, "%s (%d)", card->name, amount);
}


/*
    How the game ended, in one line.
*/
static void end_reason(
    const GameState *game,
    const GameStats *stats,
    char *out,
    size_t size)
{
    int winner = game->winner;
    int loser = 1 - winner;

    if (game->end_cause == GAME_END_DESYNC)
    {
        snprintf(out, size, "The two games went out of sync: no result.");
        return;
    }

    if (winner < 0)
    {
        snprintf(out, size, "Both players fell at once.");
        return;
    }

    if (game->end_cause == GAME_END_CONCEDE)
    {
        snprintf(out, size, "%s conceded.", game->players[loser].name);
        return;
    }

    if (game->end_cause == GAME_END_FORFEIT)
    {
        snprintf(out, size, "%s left the game.", game->players[loser].name);
        return;
    }

    if (stats->godhood)
        snprintf(out, size, "%s ascended to godhood with %d HP.",
                 game->players[winner].name, game->players[winner].hp);
    else if (game->players[loser].hp <= 0)
        snprintf(out, size, "%s was reduced to %d HP.",
                 game->players[loser].name, game->players[loser].hp);
    else
        snprintf(out, size, "%s ran out of cards, with nothing left on the board.",
                 game->players[loser].name);
}


#define END_CHOICES 3

static void end_buttons(
    Button buttons[END_CHOICES],
    int y)
{
    static const char *labels[END_CHOICES] = {
        "[ Play again ]", "[ New decks ]", "[ Title screen ]"
    };
    int width = 0;
    int x;

    for (int i = 0; i < END_CHOICES; i++)
        width += text_width(labels[i]) + (i > 0 ? 6 : 0);

    x = terminal_width / 2 - width / 2 + 1;

    for (int i = 0; i < END_CHOICES; i++)
    {
        buttons[i] = (Button){ x, y, labels[i] };
        x += text_width(labels[i]) + 6;
    }
}


static void draw_end_screen(
    const GameState *game,
    const GameStats *stats,
    int viewer,
    Button buttons[END_CHOICES],
    int current)
{
    static const Color WIN_COLORS[BANNER_ROWS]  = { YELLOW, YELLOW, OUTLINE_YELLOW, ORANGE, ORANGE };
    static const Color LOSE_COLORS[BANNER_ROWS] = { RED, RED, CRIMSON, CRIMSON, BLOOD_RED };
    static const Color DRAW_COLORS[BANNER_ROWS] = { WHITE, WHITE, GRAY, GRAY, DARK_GRAY };
    const PlayerStats *me = &stats->players[viewer];
    const PlayerStats *them = &stats->players[1 - viewer];
    char reason[160];
    char line[64];
    char a[64];
    char b[64];
    int damage;
    int y;

    get_terminal_size();
    clear_screen();

    y = terminal_height / 2 - 14;

    if (y < 1)
        y = 1;

    if (game->winner < 0)
        draw_banner(y, "DRAW", DRAW_COLORS);
    else if (game->winner == viewer)
        draw_banner(y, "VICTORY", WIN_COLORS);
    else
        draw_banner(y, "DEFEAT", LOSE_COLORS);

    y += BANNER_ROWS + 2;

    end_reason(game, stats, reason, sizeof(reason));
    centered(y, WHITE, reason);

    snprintf(line, sizeof(line), "Round %d", game->round);
    centered(y + 1, DARK_GRAY, line);

    y += 4;

    stat_row(y, YELLOW, "", game->players[viewer].name, game->players[1 - viewer].name);
    y += 2;

    snprintf(a, sizeof(a), "%d", game->players[viewer].hp);
    snprintf(b, sizeof(b), "%d", game->players[1 - viewer].hp);
    stat_row(y++, WHITE, "HP left", a, b);

    stat_numbers(y++, "Damage to the player", me->damage_to_player, them->damage_to_player);
    stat_numbers(y++, "Damage to creatures", me->damage_to_creatures, them->damage_to_creatures);
    stat_numbers(y++, "Creatures destroyed", me->creatures_destroyed, them->creatures_destroyed);
    stat_numbers(y++, "Cards cast", me->cards_cast, them->cards_cast);
    stat_numbers(y++, "HP healed", me->hp_healed, them->hp_healed);

    card_stat(a, sizeof(a), me->biggest_hit_card, me->biggest_hit);
    card_stat(b, sizeof(b), them->biggest_hit_card, them->biggest_hit);
    stat_row(y++, WHITE, "Biggest hit", a, b);

    {
        const Card *mine = best_card(me, &damage);
        card_stat(a, sizeof(a), mine, damage);
    }
    {
        const Card *theirs = best_card(them, &damage);
        card_stat(b, sizeof(b), theirs, damage);
    }
    stat_row(y++, WHITE, "Most damage", a, b);

    y += 3;

    end_buttons(buttons, y);

    for (int i = 0; i < END_CHOICES; i++)
        draw_button(&buttons[i], i == current);

    centered(y + 2, DARK_GRAY,
             "A / D or arrows: move    Enter or click: choose    Esc: title screen");

    hide_cursor();
    fflush(stdout);
}


EndChoice end_screen(
    const GameState *game,
    const GameStats *stats,
    int viewer)
{
    Button buttons[END_CHOICES];
    int current = END_PLAY_AGAIN;

    flush_pending_input();
    draw_end_screen(game, stats, viewer, buttons, current);

    while (1)
    {
        int key = menu_key();
        int next = current;

        if (key == INPUT_MOUSE_MOVE || key == INPUT_MOUSE_CLICK)
        {
            int hit = -1;

            for (int i = 0; i < END_CHOICES; i++)
            {
                if (button_hit(&buttons[i], mouse_cell_x, mouse_cell_y))
                    hit = i;
            }

            if (hit < 0)
                continue;

            next = hit;

            if (key == INPUT_MOUSE_CLICK)
                return (EndChoice)hit;
        }
        else if (key == 'a' && current > 0)
            next = current - 1;
        else if (key == 'd' && current < END_CHOICES - 1)
            next = current + 1;
        else if (key == '\n')
            return (EndChoice)current;
        else if (key == 27)
            return END_TITLE;

        if (next != current)
        {
            draw_button(&buttons[current], false);
            current = next;
            draw_button(&buttons[current], true);
            fflush(stdout);
        }
    }
}
