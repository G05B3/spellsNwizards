#define _DEFAULT_SOURCE
#include "access.h"
#include "platform.h"

#include <stdio.h>
#include <string.h>

#include <sys/ioctl.h>
#include <termios.h>
#include <poll.h>
#include <unistd.h>


/*=========================================================
    Globals
=========================================================*/

int terminal_width = 80;
int terminal_height = 24;


/*=========================================================
    Platform (platform.h)
=========================================================*/

int mouse_cell_x = 0;
int mouse_cell_y = 0;

static Platform platform_copy;
static const Platform *active_platform = NULL;

void set_platform(
    const Platform *platform)
{
    if (platform == NULL)
    {
        active_platform = NULL;
        return;
    }

    platform_copy = *platform;
    active_platform = &platform_copy;
}


bool platform_is_graphical(void)
{
    return active_platform != NULL && active_platform->graphical;
}


/*
    Terminal: one key from raw stdin. Arrow keys arrive as
    ESC [ A..D.
*/
/*
    One byte from stdin, or -1 if none arrives within
    `timeout_ms` (-1: wait forever). Reads the file
    descriptor directly (not stdio), so poll() sees
    everything that is pending.
*/
static int read_byte(
    int timeout_ms)
{
    struct pollfd fds = { STDIN_FILENO, POLLIN, 0 };
    unsigned char byte;

    if (timeout_ms >= 0 && poll(&fds, 1, timeout_ms) <= 0)
        return -1;

    if (read(STDIN_FILENO, &byte, 1) != 1)
        return -1;

    return byte;
}

/*
    How long to wait after Esc for the rest of an arrow key
    sequence: a lone Esc is returned after this.
*/
#define ESCAPE_TIMEOUT_MS 40

static int terminal_read_key(void)
{
    struct termios old_termios;
    struct termios new_termios;
    int c;

    tcgetattr(STDIN_FILENO, &old_termios);

    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);

    fflush(stdout);

    c = read_byte(-1);

    if (c == 27)
    {
        int c2 = read_byte(ESCAPE_TIMEOUT_MS);

        if (c2 == '[' || c2 == 'O')
        {
            switch (read_byte(ESCAPE_TIMEOUT_MS))
            {
            case 'A': c = INPUT_UP;    break;
            case 'B': c = INPUT_DOWN;  break;
            case 'C': c = INPUT_RIGHT; break;
            case 'D': c = INPUT_LEFT;  break;
            default:  c = 27;          break;
            }
        }
        else
        {
            c = 27;
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);

    return c;
}


bool play_music(
    const char *track)
{
    if (active_platform != NULL && active_platform->play_music != NULL)
        return active_platform->play_music(track);

    return false;
}


int read_key(void)
{
    if (active_platform != NULL)
        return active_platform->read_key();

    return terminal_read_key();
}


int poll_key(void)
{
    struct pollfd fds = { STDIN_FILENO, POLLIN, 0 };

    if (active_platform != NULL)
        return active_platform->poll_key != NULL ? active_platform->poll_key() : -1;

    fflush(stdout);

    if (poll(&fds, 1, 0) <= 0)
        return -1;

    return terminal_read_key();
}


void sleep_ms(
    int ms)
{
    if (active_platform != NULL)
    {
        active_platform->sleep_ms(ms);
        return;
    }

    fflush(stdout);
    usleep((useconds_t)ms * 1000);
}


void mark_art(
    int x,
    int y,
    int columns,
    int rows,
    int image_id,
    const char *card_name)
{
    if (!platform_is_graphical())
        return;

    /*
        A private OSC sequence, parsed by the window.
    */
    printf("\033]777;art;%d;%d;%d;%d;%d;%s\007",
           x, y, columns, rows, image_id,
           card_name != NULL ? card_name : "");
}

/*=========================================================
    Color Name Lookup
=========================================================*/

typedef struct
{
    const char *name;
    Color color;
    int ansi256;

} ColorEntry;

static const ColorEntry color_table[] =
{
    {"black",     BLACK,      16},
    {"white",     WHITE,      15},
    {"red",       RED,       196},
    {"green",     GREEN,      46},
    {"blue",      BLUE,       21},
    {"yellow",    YELLOW,    226},
    {"orange",    ORANGE,    208},
    {"cyan",      CYAN,       51},
    {"purple",    PURPLE,    135},
    {"pink",      PINK,      205},
    {"gray",      GRAY,      245},
    {"dark_gray", DARK_GRAY, 240},
    {"lime",      LIME,      118},
    {"brown",     BROWN,      94},
    {"magenta",    MAGENTA,   201},
    {"olive",     OLIVE,     154},
    {"light_yellow", LIGHT_YELLOW, 230},
    {"light_cyan",   LIGHT_CYAN,   159},
    {"light_green",  LIGHT_GREEN,  157},
    {"light_blue",   LIGHT_BLUE,   117},
    {"light_brown", LIGHT_BROWN, 180},
    {"dark_green", DARK_GREEN, 22},
    {"dark_red",   DARK_RED,   88},
    {"blood_red",  BLOOD_RED,  124},
    {"crimson",    CRIMSON,    160},
    {"dark_orange", DARK_ORANGE, 166},
    {"rust",       RUST,       130},
    {"mint",       MINT,       121},
    {"dark_purple", DARK_PURPLE, 54},
    {"light_purple", LIGHT_PURPLE, 183}
};


/*=========================================================
    Cursor
=========================================================*/

void gotoxy(int x, int y)
{
    printf("\033[%d;%dH", y, x);
}


void clear_screen(void)
{
    printf("\033[2J");
    printf("\033[H");
}


void hide_cursor(void)
{
    printf("\033[?25l");
}


void show_cursor(void)
{
    printf("\033[?25h");
}


/*=========================================================
    Colors
=========================================================*/

void set_color(Color c)
{
    printf("\033[38;5;%dm", c);
}


void reset_color(void)
{
    printf("\033[0m");
}


int color_from_name(const char *name)
{
    int i;

    for (i = 0;
         i < (int)(sizeof(color_table) / sizeof(color_table[0]));
         i++)
    {
        if (!strcmp(name, color_table[i].name))
            return color_table[i].color;
    }

    return -1;
}


/*=========================================================
    Drawing Helpers
=========================================================*/

void draw_line(
    int x,
    int y,
    Color color,
    const char *text)
{
    gotoxy(x, y);

    set_color(color);

    printf("%s", text);

    reset_color();
}


void draw_text(
    int x,
    int y,
    Color color,
    const char *fmt,
    ...)
{
    va_list args;

    gotoxy(x, y);

    set_color(color);

    va_start(args, fmt);

    vprintf(fmt, args);

    va_end(args);

    reset_color();
}


/*=========================================================
    Terminal Size
=========================================================*/

void get_terminal_size(void)
{
    struct winsize ws;

    if (active_platform != NULL)
    {
        active_platform->get_size(&terminal_width, &terminal_height);
        return;
    }

    if (ioctl(STDOUT_FILENO,
              TIOCGWINSZ,
              &ws) == 0)
    {
        terminal_width = ws.ws_col;
        terminal_height = ws.ws_row;
    }
}


int cards_per_row(void)
{
    int n;

    get_terminal_size();

    n = terminal_width /
        (CLENGTH + CARD_SPACING);

    if (n < 1)
        n = 1;

    return n;
}

void draw(
    int x,
    int y,
    Color c1,
    const char *s1,
    Color c2,
    const char *s2)
{
    gotoxy(x, y);

    set_color(c1);
    printf("%s", s1);

    set_color(c2);
    printf("%s", s2);

    reset_color();
}

void draw3(
    int x,
    int y,
    Color c1,
    const char *s1,
    Color c2,
    const char *s2,
    Color c3,
    const char *s3)
{
    gotoxy(x, y);

    set_color(c1);
    printf("%s", s1);

    set_color(c2);
    printf("%s", s2);

    set_color(c3);
    printf("%s", s3);

    reset_color();
}

void draw4(
    int x,
    int y,
    Color c1,
    const char *s1,
    Color c2,
    const char *s2,
    Color c3,
    const char *s3,
    Color c4,
    const char *s4)
{
    gotoxy(x, y);

    set_color(c1);
    printf("%s", s1);

    set_color(c2);
    printf("%s", s2);

    set_color(c3);
    printf("%s", s3);

    set_color(c4);
    printf("%s", s4);

    reset_color();
}

void draw5(
    int x,
    int y,
    Color c1,
    const char *s1,
    Color c2,
    const char *s2,
    Color c3,
    const char *s3,
    Color c4,
    const char *s4,
    Color c5,
    const char *s5)
{
    gotoxy(x, y);

    set_color(c1);
    printf("%s", s1);

    set_color(c2);
    printf("%s", s2);

    set_color(c3);
    printf("%s", s3);

    set_color(c4);
    printf("%s", s4);

    set_color(c5);
    printf("%s", s5);

    reset_color();
}

void draw6(
    int x,
    int y,
    Color c1,
    const char *s1,
    Color c2,
    const char *s2,
    Color c3,
    const char *s3,
    Color c4,
    const char *s4,
    Color c5,
    const char *s5,
    Color c6,
    const char *s6)
{
    gotoxy(x, y);

    set_color(c1);
    printf("%s", s1);

    set_color(c2);
    printf("%s", s2);

    set_color(c3);
    printf("%s", s3);

    set_color(c4);
    printf("%s", s4);

    set_color(c5);
    printf("%s", s5);

    set_color(c6);
    printf("%s", s6);

    reset_color();
}

void draw7(
    int x,
    int y,
    Color c1,
    const char *s1,
    Color c2,
    const char *s2,
    Color c3,
    const char *s3,
    Color c4,
    const char *s4,
    Color c5,
    const char *s5,
    Color c6,
    const char *s6,
    Color c7,
    const char *s7)
{
    gotoxy(x, y);

    set_color(c1);
    printf("%s", s1);

    set_color(c2);
    printf("%s", s2);

    set_color(c3);
    printf("%s", s3);

    set_color(c4);
    printf("%s", s4);

    set_color(c5);
    printf("%s", s5);

    set_color(c6);
    printf("%s", s6);

    set_color(c7);
    printf("%s", s7);

    reset_color();
}

/*=========================================================
    Keyboard Input
=========================================================*/

static struct termios saved_termios;
static int game_input_active = 0;


void begin_game_input(void)
{
    struct termios raw;

    if (game_input_active)
        return;

    if (tcgetattr(STDIN_FILENO, &saved_termios) != 0)
        return;

    raw = saved_termios;
    raw.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    game_input_active = 1;
}


void end_game_input(void)
{
    if (!game_input_active)
        return;

    tcsetattr(STDIN_FILENO, TCSANOW, &saved_termios);

    game_input_active = 0;
}


void flush_pending_input(void)
{
    if (active_platform != NULL)
    {
        active_platform->flush_input();
        return;
    }

    tcflush(STDIN_FILENO, TCIFLUSH);
}
