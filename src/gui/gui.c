#define _GNU_SOURCE
#include "gui.h"
#include "platform.h"

#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raylib.h"

/*
    From access.h (which can't be included here: its Color
    clashes with raylib's).
*/
void end_game_input(void);


#define FONT_PATH       "assets/fonts/DejaVuSansMono.ttf"
#define ART_DIRECTORY   "art"
#define WINDOW_TITLE    "Spells & Wizards"

#define DEFAULT_COLOR   256        // the terminal's default fg / bg
#define MAX_ARTS        256
#define INPUT_QUEUE     128

static const Color BACKGROUND = { 14, 14, 18, 255 };
static const Color FOREGROUND = { 210, 210, 210, 255 };


/*=========================================================
    Character grid
=========================================================*/

typedef struct
{
    uint32_t codepoint;
    uint16_t fg;
    uint16_t bg;
    int16_t art;        // index into arts[] if a picture area starts here, else -1
} Cell;

typedef enum
{
    ART_UNTRIED = 0,
    ART_LOADED,
    ART_MISSING
} ArtState;

typedef struct
{
    char name[64];
    int image_id;
    int columns;
    int rows;
    ArtState state;
    Texture2D texture;
} Art;

static Cell grid[GUI_ROWS][GUI_COLUMNS];

static Art arts[MAX_ARTS];
static int art_count = 0;


static void clear_grid(void)
{
    for (int y = 0; y < GUI_ROWS; y++)
    {
        for (int x = 0; x < GUI_COLUMNS; x++)
        {
            grid[y][x].codepoint = ' ';
            grid[y][x].fg = DEFAULT_COLOR;
            grid[y][x].bg = DEFAULT_COLOR;
            grid[y][x].art = -1;
        }
    }
}


/*=========================================================
    Terminal parser (stdout -> grid)
=========================================================*/

typedef enum
{
    VT_TEXT,
    VT_ESCAPE,
    VT_CSI,
    VT_OSC,
    VT_OSC_ESCAPE
} VtState;

static struct
{
    VtState state;
    int x;              // 0-based cursor
    int y;
    uint16_t fg;
    uint16_t bg;

    char sequence[512];
    int length;

    uint32_t codepoint; // UTF-8 being decoded
    int pending;        // continuation bytes still expected
} vt;


static void vt_put(
    uint32_t codepoint)
{
    if (vt.x >= 0 && vt.x < GUI_COLUMNS && vt.y >= 0 && vt.y < GUI_ROWS)
    {
        Cell *cell = &grid[vt.y][vt.x];

        cell->codepoint = codepoint;
        cell->fg = vt.fg;
        cell->bg = vt.bg;
        cell->art = -1;
    }

    vt.x++;
}


/*
    Numbers in a CSI parameter string ("38;5;135").
*/
static int vt_params(
    const char *text,
    int *out,
    int max)
{
    int count = 0;

    if (*text == '?')
        text++;

    while (count < max)
    {
        char *end;
        long value = strtol(text, &end, 10);

        out[count++] = end == text ? 0 : (int)value;

        if (*end != ';')
            break;

        text = end + 1;
    }

    return count;
}


static void vt_sgr(
    const char *text)
{
    int params[16];
    int count = vt_params(text, params, 16);

    for (int i = 0; i < count; i++)
    {
        int p = params[i];

        if (p == 0)
        {
            vt.fg = DEFAULT_COLOR;
            vt.bg = DEFAULT_COLOR;
        }
        else if ((p == 38 || p == 48) && i + 2 < count && params[i + 1] == 5)
        {
            uint16_t color = (uint16_t)(params[i + 2] & 0xFF);

            if (p == 38)
                vt.fg = color;
            else
                vt.bg = color;

            i += 2;
        }
        else if (p == 39)
            vt.fg = DEFAULT_COLOR;
        else if (p == 49)
            vt.bg = DEFAULT_COLOR;
        else if (p >= 30 && p <= 37)
            vt.fg = (uint16_t)(p - 30);
        else if (p >= 90 && p <= 97)
            vt.fg = (uint16_t)(p - 90 + 8);
        else if (p >= 40 && p <= 47)
            vt.bg = (uint16_t)(p - 40);
    }
}


static void vt_csi(
    char command)
{
    int params[4] = { 0, 0, 0, 0 };

    vt.sequence[vt.length] = '\0';

    switch (command)
    {
    case 'H':
    case 'f':
    {
        int count = vt_params(vt.sequence, params, 2);
        int row = count > 0 && params[0] > 0 ? params[0] : 1;
        int column = count > 1 && params[1] > 0 ? params[1] : 1;

        vt.y = row - 1;
        vt.x = column - 1;
        break;
    }

    case 'J':
        vt_params(vt.sequence, params, 1);

        if (params[0] == 2 || params[0] == 3)
            clear_grid();
        break;

    case 'K':
        for (int x = vt.x; x >= 0 && x < GUI_COLUMNS && vt.y >= 0 && vt.y < GUI_ROWS; x++)
        {
            grid[vt.y][x].codepoint = ' ';
            grid[vt.y][x].bg = vt.bg;
            grid[vt.y][x].art = -1;
        }
        break;

    case 'm':
        vt_sgr(vt.sequence);
        break;

    default:
        break;      // ?25l / ?25h (cursor) and the rest: ignored
    }
}


static int find_art(
    const char *name,
    int image_id,
    int columns,
    int rows)
{
    for (int i = 0; i < art_count; i++)
    {
        if (arts[i].image_id == image_id && !strcmp(arts[i].name, name))
            return i;
    }

    if (art_count >= MAX_ARTS)
        return -1;

    memset(&arts[art_count], 0, sizeof(Art));
    snprintf(arts[art_count].name, sizeof(arts[art_count].name), "%s", name);
    arts[art_count].image_id = image_id;
    arts[art_count].columns = columns;
    arts[art_count].rows = rows;

    return art_count++;
}


/*
    "777;art;x;y;columns;rows;image_id;name" (mark_art).
*/
static void vt_osc(void)
{
    int x, y, columns, rows, image_id, offset = 0;

    vt.sequence[vt.length] = '\0';

    if (sscanf(vt.sequence, "777;art;%d;%d;%d;%d;%d;%n",
               &x, &y, &columns, &rows, &image_id, &offset) < 5 || offset == 0)
    {
        return;
    }

    if (x >= 1 && x <= GUI_COLUMNS && y >= 1 && y <= GUI_ROWS)
        grid[y - 1][x - 1].art =
            (int16_t)find_art(vt.sequence + offset, image_id, columns, rows);
}


static void vt_byte(
    unsigned char c)
{
    switch (vt.state)
    {
    case VT_TEXT:
        if (vt.pending > 0)
        {
            if ((c & 0xC0) == 0x80)
            {
                vt.codepoint = (vt.codepoint << 6) | (c & 0x3F);

                if (--vt.pending == 0)
                    vt_put(vt.codepoint);
                return;
            }

            vt.pending = 0;     // broken sequence: start over
        }

        if (c == 0x1B)
            vt.state = VT_ESCAPE;
        else if (c == '\n')
        {
            vt.y++;
            vt.x = 0;
        }
        else if (c == '\r')
            vt.x = 0;
        else if (c == '\b')
            vt.x = vt.x > 0 ? vt.x - 1 : 0;
        else if (c >= 0xF0)
        {
            vt.codepoint = c & 0x07;
            vt.pending = 3;
        }
        else if (c >= 0xE0)
        {
            vt.codepoint = c & 0x0F;
            vt.pending = 2;
        }
        else if (c >= 0xC0)
        {
            vt.codepoint = c & 0x1F;
            vt.pending = 1;
        }
        else if (c >= 0x20 && c < 0x7F)
            vt_put(c);
        break;

    case VT_ESCAPE:
        vt.length = 0;

        if (c == '[')
            vt.state = VT_CSI;
        else if (c == ']')
            vt.state = VT_OSC;
        else
            vt.state = VT_TEXT;
        break;

    case VT_CSI:
        if (c >= 0x40 && c <= 0x7E)
        {
            vt_csi((char)c);
            vt.state = VT_TEXT;
        }
        else if (vt.length < (int)sizeof(vt.sequence) - 1)
            vt.sequence[vt.length++] = (char)c;
        break;

    case VT_OSC:
        if (c == 0x07)
        {
            vt_osc();
            vt.state = VT_TEXT;
        }
        else if (c == 0x1B)
            vt.state = VT_OSC_ESCAPE;
        else if (vt.length < (int)sizeof(vt.sequence) - 1)
            vt.sequence[vt.length++] = (char)c;
        break;

    case VT_OSC_ESCAPE:     // ESC \ ends an OSC too
        vt_osc();
        vt.state = VT_TEXT;
        break;
    }
}


static ssize_t vt_write(
    void *cookie,
    const char *buffer,
    size_t size)
{
    (void)cookie;

    for (size_t i = 0; i < size; i++)
        vt_byte((unsigned char)buffer[i]);

    return (ssize_t)size;
}


/*=========================================================
    Colours
=========================================================*/

static Color ansi_color(
    uint16_t index,
    Color fallback)
{
    static const unsigned char base[16][3] = {
        {   0,   0,   0 }, { 205,   0,   0 }, {   0, 205,   0 }, { 205, 205,   0 },
        {   0,   0, 238 }, { 205,   0, 205 }, {   0, 205, 205 }, { 229, 229, 229 },
        { 127, 127, 127 }, { 255,   0,   0 }, {   0, 255,   0 }, { 255, 255,   0 },
        {  92,  92, 255 }, { 255,   0, 255 }, {   0, 255, 255 }, { 255, 255, 255 }
    };
    Color color = { 0, 0, 0, 255 };

    if (index >= 256)
        return fallback;

    if (index < 16)
    {
        color.r = base[index][0];
        color.g = base[index][1];
        color.b = base[index][2];
    }
    else if (index < 232)
    {
        int i = index - 16;
        int r = i / 36, g = (i / 6) % 6, b = i % 6;

        color.r = (unsigned char)(r ? 55 + r * 40 : 0);
        color.g = (unsigned char)(g ? 55 + g * 40 : 0);
        color.b = (unsigned char)(b ? 55 + b * 40 : 0);
    }
    else
    {
        unsigned char v = (unsigned char)(8 + (index - 232) * 10);

        color.r = color.g = color.b = v;
    }

    return color;
}


/*=========================================================
    Layout and font
=========================================================*/

static Font font;
static bool font_loaded = false;
static int font_size = 0;
static float cell_w = 8.0f;
static float cell_h = 16.0f;
static float origin_x = 0.0f;
static float origin_y = 0.0f;

/*
    Glyph width / height of the font (measured on load).
*/
static float advance_ratio = 0.602f;

static int codepoints[1024];
static int codepoint_count = 0;

static void add_range(
    int first,
    int last)
{
    for (int c = first; c <= last && codepoint_count < 1024; c++)
        codepoints[codepoint_count++] = c;
}


static void load_font(
    int size)
{
    if (font_loaded)
        UnloadFont(font);

    font = LoadFontEx(FONT_PATH, size, codepoints, codepoint_count);
    font_loaded = font.texture.id != 0 && font.glyphCount > 0;

    if (!font_loaded)
    {
        font = GetFontDefault();
        advance_ratio = 0.6f;
    }
    else
    {
        int index = GetGlyphIndex(font, 'M');
        float advance = (float)font.glyphs[index].advanceX;

        if (advance <= 0.0f)
            advance = font.recs[index].width;

        advance_ratio = advance / (float)font.baseSize;
        SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    }

    font_size = size;
}


/*
    Fit the grid in the window: the largest font size for
    which GUI_COLUMNS x GUI_ROWS cells fit, centred.
*/
static void layout(void)
{
    float width = (float)GetScreenWidth();
    float height = (float)GetScreenHeight();
    int size = (int)fminf(height / GUI_ROWS, width / (GUI_COLUMNS * advance_ratio));

    if (size < 6)
        size = 6;

    if (size != font_size)
        load_font(size);

    cell_h = (float)size;
    cell_w = (float)size * advance_ratio;

    /*
        The ratio may have changed with the new size.
    */
    if (cell_w * GUI_COLUMNS > width)
        cell_w = width / GUI_COLUMNS;

    origin_x = floorf((width - cell_w * GUI_COLUMNS) / 2.0f);
    origin_y = floorf((height - cell_h * GUI_ROWS) / 2.0f);
}


static float cell_left(int x)  { return roundf(origin_x + x * cell_w); }
static float cell_top(int y)   { return roundf(origin_y + y * cell_h); }


/*=========================================================
    Box drawing (drawn as lines so they always join)
=========================================================*/

/*
    Arms of a box-drawing character: up, down, left, right;
    0 none, 1 light, 2 double. Returns false if `c` isn't
    one we draw.
*/
static bool box_arms(
    uint32_t c,
    int arms[4])
{
    static const struct { uint32_t c; int u, d, l, r; } table[] = {
        { 0x2500, 0, 0, 1, 1 }, { 0x2502, 1, 1, 0, 0 },
        { 0x250C, 0, 1, 0, 1 }, { 0x2510, 0, 1, 1, 0 },
        { 0x2514, 1, 0, 0, 1 }, { 0x2518, 1, 0, 1, 0 },
        { 0x251C, 1, 1, 0, 1 }, { 0x2524, 1, 1, 1, 0 },
        { 0x252C, 0, 1, 1, 1 }, { 0x2534, 1, 0, 1, 1 },
        { 0x253C, 1, 1, 1, 1 },
        { 0x2550, 0, 0, 2, 2 }, { 0x2551, 2, 2, 0, 0 },
        { 0x2554, 0, 2, 0, 2 }, { 0x2557, 0, 2, 2, 0 },
        { 0x255A, 2, 0, 0, 2 }, { 0x255D, 2, 0, 2, 0 },
        { 0x2560, 2, 2, 0, 2 }, { 0x2563, 2, 2, 2, 0 },
        { 0x2566, 0, 2, 2, 2 }, { 0x2569, 2, 0, 2, 2 },
        { 0x256C, 2, 2, 2, 2 },
    };

    for (size_t i = 0; i < sizeof(table) / sizeof(table[0]); i++)
    {
        if (table[i].c == c)
        {
            arms[0] = table[i].u;
            arms[1] = table[i].d;
            arms[2] = table[i].l;
            arms[3] = table[i].r;
            return true;
        }
    }

    return false;
}


static void hline(float x0, float x1, float y, float t, Color color)
{
    DrawRectangleRec((Rectangle){ x0, y, x1 - x0, t }, color);
}

static void vline(float y0, float y1, float x, float t, Color color)
{
    DrawRectangleRec((Rectangle){ x, y0, t, y1 - y0 }, color);
}


static void draw_box(
    const int arms[4],
    float left,
    float top,
    float right,
    float bottom,
    Color color)
{
    float t = fmaxf(1.0f, roundf(cell_h / 16.0f));
    float g = fmaxf(t + 1.0f, roundf(cell_w / 4.5f));
    float cx = roundf((left + right) / 2.0f - t / 2.0f);
    float cy = roundf((top + bottom) / 2.0f - t / 2.0f);
    bool U = arms[0] == 2, D = arms[1] == 2, L = arms[2] == 2, R = arms[3] == 2;

    /* Light arms: from the centre to the edge. */
    if (arms[0] == 1) vline(top, cy + t, cx, t, color);
    if (arms[1] == 1) vline(cy, bottom, cx, t, color);
    if (arms[2] == 1) hline(left, cx + t, cy, t, color);
    if (arms[3] == 1) hline(cx, right, cy, t, color);

    /*
        Double arms: two lines, cut where another double arm
        crosses, so corners and junctions join cleanly.
    */
    if (R)
    {
        hline(U ? cx + g : cx - g, right, cy - g, t, color);
        hline(D ? cx + g : cx - g, right, cy + g, t, color);
    }

    if (L)
    {
        hline(left, (U ? cx - g : cx + g) + t, cy - g, t, color);
        hline(left, (D ? cx - g : cx + g) + t, cy + g, t, color);
    }

    if (U)
    {
        vline(top, (L ? cy - g : cy + g) + t, cx - g, t, color);
        vline(top, (R ? cy - g : cy + g) + t, cx + g, t, color);
    }

    if (D)
    {
        vline(L ? cy + g : cy - g, bottom, cx - g, t, color);
        vline(R ? cy + g : cy - g, bottom, cx + g, t, color);
    }
}


/*=========================================================
    Drawing
=========================================================*/

static void draw_grid(void)
{
    for (int y = 0; y < GUI_ROWS; y++)
    {
        float top = cell_top(y);
        float bottom = cell_top(y + 1);

        for (int x = 0; x < GUI_COLUMNS; x++)
        {
            const Cell *cell = &grid[y][x];
            float left = cell_left(x);
            float right = cell_left(x + 1);
            Color fg;
            int arms[4];

            if (cell->bg != DEFAULT_COLOR)
                DrawRectangleRec((Rectangle){ left, top, right - left, bottom - top },
                                 ansi_color(cell->bg, BACKGROUND));

            if (cell->codepoint == ' ')
                continue;

            fg = ansi_color(cell->fg, FOREGROUND);

            if (box_arms(cell->codepoint, arms))
            {
                draw_box(arms, left, top, right, bottom, fg);
            }
            else if (cell->codepoint == 0x2588)            /* full block */
            {
                DrawRectangleRec((Rectangle){ left, top, right - left, bottom - top }, fg);
            }
            else if (cell->codepoint == 0x2580)            /* upper half */
            {
                DrawRectangleRec((Rectangle){ left, top, right - left, roundf((bottom - top) / 2) }, fg);
            }
            else if (cell->codepoint == 0x2584)            /* lower half */
            {
                float half = roundf((bottom - top) / 2);

                DrawRectangleRec((Rectangle){ left, bottom - half, right - left, half }, fg);
            }
            else
            {
                DrawTextCodepoint(font, (int)cell->codepoint,
                                  (Vector2){ left, top }, (float)font_size, fg);
            }
        }
    }
}


/*
    "Lightning Bolt" -> "lightning_bolt"
*/
static void art_file_name(
    const char *name,
    char *out,
    size_t size)
{
    size_t n = 0;

    for (const char *p = name; *p != '\0' && n + 1 < size; p++)
    {
        if (isalnum((unsigned char)*p))
            out[n++] = (char)tolower((unsigned char)*p);
        else if ((*p == ' ' || *p == '-' || *p == '_') && n > 0 && out[n - 1] != '_')
            out[n++] = '_';
    }

    out[n] = '\0';
}


static bool load_art(
    Art *art)
{
    char slug[64];
    char path[160];

    art_file_name(art->name, slug, sizeof(slug));

    snprintf(path, sizeof(path), ART_DIRECTORY "/%s.png", slug);

    if (!FileExists(path))
        snprintf(path, sizeof(path), ART_DIRECTORY "/%d.png", art->image_id);

    if (art->image_id < 0 && !FileExists(path))
        return false;

    if (!FileExists(path))
        return false;

    art->texture = LoadTexture(path);

    if (art->texture.id == 0)
        return false;

    /*
        Small pictures are pixel art: keep the pixels sharp.
    */
    SetTextureFilter(art->texture,
                     art->texture.width <= 128 ? TEXTURE_FILTER_POINT
                                               : TEXTURE_FILTER_BILINEAR);
    return true;
}


static void draw_arts(void)
{
    for (int y = 0; y < GUI_ROWS; y++)
    {
        for (int x = 0; x < GUI_COLUMNS; x++)
        {
            Art *art;
            Rectangle area, dest;
            float scale;

            if (grid[y][x].art < 0)
                continue;

            art = &arts[grid[y][x].art];

            if (art->state == ART_UNTRIED)
                art->state = load_art(art) ? ART_LOADED : ART_MISSING;

            if (art->state != ART_LOADED)
                continue;

            area.x = cell_left(x);
            area.y = cell_top(y);
            area.width = cell_left(x + art->columns) - area.x;
            area.height = cell_top(y + art->rows) - area.y;

            /*
                Fit, keeping the picture's proportions.
            */
            scale = fminf(area.width / art->texture.width,
                          area.height / art->texture.height);

            dest.width = art->texture.width * scale;
            dest.height = art->texture.height * scale;
            dest.x = area.x + (area.width - dest.width) / 2.0f;
            dest.y = area.y + (area.height - dest.height) / 2.0f;

            DrawRectangleRec(area, BACKGROUND);
            DrawTexturePro(art->texture,
                           (Rectangle){ 0, 0, (float)art->texture.width,
                                        (float)art->texture.height },
                           dest, (Vector2){ 0, 0 }, 0.0f, WHITE);
        }
    }
}


/*=========================================================
    Input
=========================================================*/

static int queue[INPUT_QUEUE];
static int queue_head = 0;
static int queue_tail = 0;

static void push_key(
    int key)
{
    int next = (queue_tail + 1) % INPUT_QUEUE;

    if (next == queue_head)
        return;

    /*
        Mouse moves: only the latest one matters.
    */
    if (key == INPUT_MOUSE_MOVE && queue_tail != queue_head &&
        queue[(queue_tail + INPUT_QUEUE - 1) % INPUT_QUEUE] == INPUT_MOUSE_MOVE)
    {
        return;
    }

    queue[queue_tail] = key;
    queue_tail = next;
}


static bool mouse_cell(
    int *x,
    int *y)
{
    Vector2 mouse = GetMousePosition();
    int column = (int)floorf((mouse.x - origin_x) / cell_w);
    int row = (int)floorf((mouse.y - origin_y) / cell_h);

    if (column < 0 || column >= GUI_COLUMNS || row < 0 || row >= GUI_ROWS)
        return false;

    *x = column + 1;
    *y = row + 1;
    return true;
}


static void poll_input(void)
{
    static const struct { int raylib; int key; } keys[] = {
        { KEY_UP, INPUT_UP }, { KEY_DOWN, INPUT_DOWN },
        { KEY_LEFT, INPUT_LEFT }, { KEY_RIGHT, INPUT_RIGHT },
        { KEY_ENTER, '\n' }, { KEY_KP_ENTER, '\n' },
        { KEY_ESCAPE, 27 }, { KEY_BACKSPACE, INPUT_BACKSPACE },
    };
    int x, y;
    int c;

    for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); i++)
    {
        if (IsKeyPressed(keys[i].raylib) || IsKeyPressedRepeat(keys[i].raylib))
            push_key(keys[i].key);
    }

    while ((c = GetCharPressed()) != 0)
    {
        if (c > 0 && c < 128)
            push_key(c);
    }

    if (mouse_cell(&x, &y))
    {
        if (x != mouse_cell_x || y != mouse_cell_y)
        {
            mouse_cell_x = x;
            mouse_cell_y = y;
            push_key(INPUT_MOUSE_MOVE);
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            push_key(INPUT_MOUSE_CLICK);

        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            push_key(INPUT_MOUSE_RIGHT);

        {
            float wheel = GetMouseWheelMove();

            if (wheel > 0.0f)
                push_key(INPUT_SCROLL_UP);
            else if (wheel < 0.0f)
                push_key(INPUT_SCROLL_DOWN);
        }
    }
}


/*=========================================================
    Frames
=========================================================*/

static bool window_open = false;

/*=========================================================
    Music
=========================================================*/

static bool audio_ready = false;
static bool music_muted = false;
static bool music_playing = false;
static Music music;
static char music_file[256] = "";
static unsigned char *music_data = NULL;


static void stop_music(void)
{
    if (!music_playing)
        return;

    StopMusicStream(music);
    UnloadMusicStream(music);

    if (music_data != NULL)
    {
        UnloadFileData(music_data);
        music_data = NULL;
    }

    music_playing = false;
    music_file[0] = '\0';
}


/*
    Is this an Ogg Opus file? (raylib only decodes Vorbis.)
*/
static bool is_opus(
    const char *path)
{
    char header[64] = { 0 };
    FILE *file = fopen(path, "rb");
    size_t n;

    if (file == NULL)
        return false;

    n = fread(header, 1, sizeof(header), file);
    fclose(file);

    for (size_t i = 0; i + 8 <= n; i++)
    {
        if (!memcmp(header + i, "OpusHead", 8))
            return true;
    }

    return false;
}


/*
    The file for a track: <track>.ogg / .oga, then the
    track's slug (as for card art).
*/
static bool find_music_file(
    const char *track,
    char *path,
    size_t size)
{
    static const char *const extensions[] = { ".ogg", ".oga" };
    char slug[128];

    art_file_name(track, slug, sizeof(slug));

    for (int name = 0; name < 2; name++)
    {
        for (int e = 0; e < 2; e++)
        {
            snprintf(path, size, "%s/%s%s", MUSIC_DIRECTORY,
                     name == 0 ? track : slug, extensions[e]);

            if (FileExists(path))
                return true;
        }
    }

    return false;
}


static bool gui_play_music(
    const char *track)
{
    char path[512];
    Music next;

    if (!audio_ready || music_muted)
        return false;

    if (track == NULL)
    {
        stop_music();
        return true;
    }

    if (music_playing && !strcmp(track, music_file))
        return true;

    if (!find_music_file(track, path, sizeof(path)))
        return false;

    if (is_opus(path))
    {
        fprintf(stderr, "music: %s is Ogg Opus; raylib only plays Ogg Vorbis (re-export it as Vorbis)\n", path);
        return false;
    }

    /*
        Loaded from memory as ".ogg" so .oga files work too
        (raylib picks the decoder by extension).
    */
    {
        int size = 0;
        unsigned char *data = LoadFileData(path, &size);

        if (data == NULL)
            return false;

        next = LoadMusicStreamFromMemory(".ogg", data, size);

        if (!IsMusicValid(next))
        {
            UnloadFileData(data);
            return false;
        }

        stop_music();
        music = next;
        music_data = data;
    }

    music.looping = true;
    PlayMusicStream(music);
    music_playing = true;
    snprintf(music_file, sizeof(music_file), "%s", track);

    return true;
}


void gui_set_muted(
    bool muted)
{
    music_muted = muted;

    if (muted)
        stop_music();
}


/*
    Draw one frame and collect input. Called while the game
    waits (read_key, sleep_ms).
*/
static void pump(void)
{
    if (WindowShouldClose())
    {
        gui_close();
        exit(0);
    }

    fflush(stdout);

    if (IsWindowResized())
        layout();

    if (music_playing)
        UpdateMusicStream(music);

    BeginDrawing();
    ClearBackground(BACKGROUND);
    draw_grid();
    draw_arts();
    EndDrawing();

    poll_input();
}


static int gui_read_key(void)
{
    int key;

    while (queue_head == queue_tail)
        pump();

    key = queue[queue_head];
    queue_head = (queue_head + 1) % INPUT_QUEUE;

    return key;
}


static int gui_poll_key(void)
{
    int key;

    pump();

    if (queue_head == queue_tail)
        return -1;

    key = queue[queue_head];
    queue_head = (queue_head + 1) % INPUT_QUEUE;

    return key;
}


static void gui_sleep_ms(
    int ms)
{
    double end = GetTime() + ms / 1000.0;

    do
    {
        pump();
    }
    while (GetTime() < end);
}


static void gui_flush_input(void)
{
    queue_head = queue_tail;
}


static void gui_get_size(
    int *columns,
    int *rows)
{
    *columns = GUI_COLUMNS;
    *rows = GUI_ROWS;
}


/*=========================================================
    Open / close
=========================================================*/

static FILE *terminal_stdout = NULL;

/*
    raylib's log goes to stderr (stdout is the grid).
*/
static void log_to_stderr(
    int level,
    const char *format,
    va_list args)
{
    if (level < LOG_WARNING)
        return;

    vfprintf(stderr, format, args);
    fputc('\n', stderr);
}


static void restore_terminal(void)
{
    end_game_input();
}


bool gui_open(void)
{
    cookie_io_functions_t io = { NULL, vt_write, NULL, NULL };
    Platform platform;
    FILE *grid_stream;

    SetTraceLogCallback(log_to_stderr);
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(1600, 900, WINDOW_TITLE);

    if (!IsWindowReady())
        return false;

    window_open = true;

    SetExitKey(KEY_NULL);      /* Esc is a game key */
    SetTargetFPS(60);
    MaximizeWindow();

    codepoint_count = 0;
    add_range(32, 126);
    add_range(0xA0, 0xFF);
    add_range(0x2010, 0x2027);      /* dashes, quotes, bullets */
    add_range(0x2190, 0x21FF);      /* arrows */
    add_range(0x2500, 0x25FF);      /* boxes, blocks, shapes */
    add_range(0x2600, 0x26FF);      /* symbols */

    clear_grid();
    vt.fg = DEFAULT_COLOR;
    vt.bg = DEFAULT_COLOR;

    font_size = 0;
    layout();

    /*
        From now on, everything printed goes to the grid.
    */
    grid_stream = fopencookie(NULL, "w", io);

    if (grid_stream == NULL)
    {
        CloseWindow();
        window_open = false;
        return false;
    }

    setvbuf(grid_stream, NULL, _IOFBF, 1 << 16);
    fflush(stdout);
    terminal_stdout = stdout;
    stdout = grid_stream;

    platform.read_key = gui_read_key;
    platform.poll_key = gui_poll_key;
    platform.sleep_ms = gui_sleep_ms;
    platform.flush_input = gui_flush_input;
    platform.get_size = gui_get_size;
    platform.graphical = true;
    platform.play_music = gui_play_music;

    InitAudioDevice();
    audio_ready = IsAudioDeviceReady();

    set_platform(&platform);
    atexit(restore_terminal);

    return true;
}


void gui_close(void)
{
    if (!window_open)
        return;

    set_platform(NULL);

    stop_music();

    if (audio_ready)
    {
        CloseAudioDevice();
        audio_ready = false;
    }

    if (terminal_stdout != NULL)
    {
        FILE *grid_stream = stdout;

        stdout = terminal_stdout;
        terminal_stdout = NULL;
        fclose(grid_stream);
    }

    for (int i = 0; i < art_count; i++)
    {
        if (arts[i].state == ART_LOADED)
            UnloadTexture(arts[i].texture);
    }

    art_count = 0;

    if (font_loaded)
        UnloadFont(font);

    font_loaded = false;
    window_open = false;

    CloseWindow();
}
