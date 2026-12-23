#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#include "netplay.h"
#include "game_state.h"
#include "turn.h"


/*=========================================================
    Helpers
=========================================================*/

uint32_t netplay_file_checksum(
    const char *path)
{
    FILE *file = fopen(path, "rb");
    uint32_t hash = 2166136261u;
    int c;

    if (file == NULL)
        return 0;

    while ((c = fgetc(file)) != EOF)
    {
        hash ^= (uint32_t)(unsigned char)c;
        hash *= 16777619u;
    }

    fclose(file);
    return hash;
}


void netplay_init(
    NetGame *net,
    const NetConnection *conn,
    bool host)
{
    memset(net, 0, sizeof(*net));

    net->conn = *conn;
    net->host = host;
    net->local_player = host ? PLAYER_ONE : PLAYER_TWO;
    net->local.net = net;
}


/*
    The game can't go on (connection lost, the other player
    left or gave up waiting): it ends as a forfeit by
    whoever is gone.
*/
static void connection_lost(
    NetGame *net,
    bool we_left)
{
    net->lost = true;

    if (net->game != NULL)
    {
        int winner = we_left ? 1 - net->local_player : net->local_player;

        end_game_early(net->game, winner, GAME_END_FORFEIT);
    }
}


/*
    The two games differ: tell the other player, stop.
*/
static void games_differ(
    NetGame *net)
{
    if (!net->lost)
        net_send_line(&net->conn, "DESYNC");

    net->desync = true;
    net->lost = true;
    net_close(&net->conn);

    if (net->game != NULL)
        end_game_early(net->game, -1, GAME_END_DESYNC);
}


static bool send_message(
    NetGame *net,
    const char *format,
    const char *text)
{
    if (net->lost)
        return false;

    if (!net_send_line(&net->conn, format, text))
    {
        connection_lost(net, false);
        return false;
    }

    return true;
}


/*
    The next message from the other player (BYE / DESYNC
    handled here). Waits through net->wait.
*/
static bool read_message(
    NetGame *net,
    char *out,
    size_t size,
    NetWait reason)
{
    bool first = true;

    if (net->lost)
        return false;

    while (1)
    {
        int result = net_read_line(&net->conn, out, size, net->wait != NULL ? 15 : -1);

        if (result == 1)
        {
            if (strcmp(out, "BYE") == 0)
            {
                net->peer_left = true;
                net_close(&net->conn);
                connection_lost(net, false);
                return false;
            }

            if (strcmp(out, "DESYNC") == 0)
            {
                games_differ(net);
                return false;
            }

            return true;
        }

        if (result < 0)
        {
            connection_lost(net, false);
            return false;
        }

        if (net->wait != NULL && !net->wait(net, reason, first))
        {
            netplay_leave(net);
            connection_lost(net, true);
            return false;
        }

        first = false;
    }
}


void netplay_leave(
    NetGame *net)
{
    if (net_is_open(&net->conn))
        net_send_line(&net->conn, "BYE");

    net_close(&net->conn);
    net->lost = true;
}


/*
    Copy a name, keeping printable ASCII only.
*/
static void copy_name(
    char *out,
    size_t size,
    const char *text)
{
    size_t length = 0;

    for (; *text && length + 1 < size; text++)
    {
        if ((unsigned char)*text >= 32 && (unsigned char)*text < 127)
            out[length++] = *text;
    }

    out[length] = '\0';

    if (length == 0)
        snprintf(out, size, "Opponent");
}


/*=========================================================
    Handshake
=========================================================*/

/*
    "<WORD> <version> <cards> <name>": false if malformed.
*/
static bool parse_hello(
    const char *line,
    const char *word,
    int *version,
    uint32_t *cards,
    char *name,
    size_t name_size)
{
    size_t length = strlen(word);
    unsigned long sum;
    int used = 0;

    if (strncmp(line, word, length) != 0 || line[length] != ' ')
        return false;

    if (sscanf(line + length, " %d %lu %n", version, &sum, &used) < 2 || used == 0)
        return false;

    *cards = (uint32_t)sum;
    copy_name(name, name_size, line + length + used);

    return true;
}


bool netplay_handshake(
    NetGame *net,
    const char *my_name,
    uint32_t cards_checksum)
{
    char line[NET_LINE_LIMIT];
    char text[NETPLAY_NAME_LIMIT + 32];
    int version = 0;
    uint32_t cards = 0;

    net->error[0] = '\0';

    if (!net->host)
    {
        snprintf(text, sizeof(text), "%d %" PRIu32 " %s",
                 NETPLAY_VERSION, cards_checksum, my_name);

        if (!send_message(net, "HELLO %s", text) ||
            !read_message(net, line, sizeof(line), NET_WAIT_HELLO))
        {
            snprintf(net->error, sizeof(net->error), "The connection was lost.");
            return false;
        }

        if (strncmp(line, "REFUSE ", 7) == 0)
        {
            snprintf(net->error, sizeof(net->error), "%s", line + 7);
            net_close(&net->conn);
            net->lost = true;
            return false;
        }

        if (!parse_hello(line, "WELCOME", &version, &cards,
                         net->peer_name, sizeof(net->peer_name)))
        {
            snprintf(net->error, sizeof(net->error), "That is not a Spells & Wizards game.");
            netplay_leave(net);
            return false;
        }

        return true;
    }

    if (!read_message(net, line, sizeof(line), NET_WAIT_HELLO))
    {
        snprintf(net->error, sizeof(net->error), "The connection was lost.");
        return false;
    }

    if (!parse_hello(line, "HELLO", &version, &cards,
                     net->peer_name, sizeof(net->peer_name)))
    {
        snprintf(net->error, sizeof(net->error), "Someone connected, but not to play.");
        netplay_leave(net);
        return false;
    }

    if (version != NETPLAY_VERSION || cards != cards_checksum)
    {
        snprintf(net->error, sizeof(net->error),
                 version != NETPLAY_VERSION
                 ? "%s has a different version of the game."
                 : "%s has different cards (card_info.json differs).",
                 net->peer_name);

        send_message(net, "REFUSE %s",
                     version != NETPLAY_VERSION
                     ? "The host has a different version of the game."
                     : "The host has different cards (card_info.json differs).");
        net_close(&net->conn);
        net->lost = true;
        return false;
    }

    snprintf(text, sizeof(text), "%d %" PRIu32 " %s",
             NETPLAY_VERSION, cards_checksum, my_name);

    return send_message(net, "WELCOME %s", text);
}


/*=========================================================
    Decks and start
=========================================================*/

bool netplay_send_deck(
    NetGame *net,
    const Deck *deck)
{
    char line[NET_LINE_LIMIT];
    int length;

    length = snprintf(line, sizeof(line), "%s\t%s", deck->name,
                      deck->front_card != NULL ? deck->front_card->name : "");

    for (int i = 0; i < DECK_SIZE && length < (int)sizeof(line); i++)
    {
        length += snprintf(line + length, sizeof(line) - (size_t)length, "\t%s",
                           deck->cards[i] != NULL ? deck->cards[i]->name : "");
    }

    if (length >= (int)sizeof(line) - 8)
        return false;

    return send_message(net, "DECK %s", line);
}


bool netplay_receive_deck(
    NetGame *net,
    CardDatabase *db,
    Deck *deck)
{
    char line[NET_LINE_LIMIT];
    char *field;
    char *rest;
    int count = 0;

    if (!read_message(net, line, sizeof(line), NET_WAIT_DECK))
        return false;

    if (strncmp(line, "DECK ", 5) != 0)
    {
        games_differ(net);
        return false;
    }

    memset(deck, 0, sizeof(*deck));
    rest = line + 5;

    field = strsep(&rest, "\t");
    snprintf(deck->name, sizeof(deck->name), "%s", field != NULL ? field : "");

    field = strsep(&rest, "\t");
    deck->front_card = field != NULL ? find_card_by_name(db, field) : NULL;

    while ((field = strsep(&rest, "\t")) != NULL && count < DECK_SIZE)
    {
        Card *card = find_card_by_name(db, field);

        if (card == NULL)
            break;

        deck->cards[count++] = card;
    }

    if (count != DECK_SIZE || field != NULL || !validate_deck(deck))
    {
        games_differ(net);
        return false;
    }

    if (deck->front_card == NULL)
        deck->front_card = deck->cards[0];

    return true;
}


int netplay_first_player(
    uint64_t seed,
    int previous)
{
    if (previous == PLAYER_ONE || previous == PLAYER_TWO)
        return 1 - previous;

    /* take the remainder before narrowing: a cast first can go negative */
    return (int)((seed >> 7) % PLAYER_COUNT);
}


bool netplay_send_start(
    NetGame *net,
    uint64_t seed,
    int first_player)
{
    char text[64];

    if (first_player != PLAYER_ONE && first_player != PLAYER_TWO)
        return false;

    snprintf(text, sizeof(text), "%" PRIu64 " %d", seed, first_player);

    return send_message(net, "START %s", text);
}


bool netplay_receive_start(
    NetGame *net,
    uint64_t *seed,
    int *first_player)
{
    char line[NET_LINE_LIMIT];

    if (!read_message(net, line, sizeof(line), NET_WAIT_START))
        return false;

    if (sscanf(line, "START %" SCNu64 " %d", seed, first_player) != 2 ||
        (*first_player != PLAYER_ONE && *first_player != PLAYER_TWO))
    {
        games_differ(net);
        return false;
    }

    return true;
}


/*=========================================================
    Decisions
===========================================================

    One letter per kind of decision, then the numbers.
    Every Controller function is answered by both sides
    (a missing inner function gets its default), so both
    games ask the same questions.
=========================================================*/

static NetGame *net_of(
    Controller *self)
{
    return ((NetLocalPlayer *)self->data)->net;
}


static Controller *inner_of(
    Controller *self)
{
    return ((NetLocalPlayer *)self->data)->inner;
}


static int send_value(
    NetGame *net,
    char kind,
    int value)
{
    char text[32];

    snprintf(text, sizeof(text), "%c %d", kind, value);
    send_message(net, "%s", text);

    return value;
}


static int local_cast(Controller *self, GameState *game, int player)
{
    NetGame *net = net_of(self);
    Controller *inner = inner_of(self);

    if (net->lost)
        return CHOICE_PASS;

    return send_value(net, 'C', inner->choose_card_to_cast(inner, game, player));
}


static int local_attack(Controller *self, GameState *game, int player,
                        SlotRef *attacker, Target *target)
{
    NetGame *net = net_of(self);
    Controller *inner = inner_of(self);
    char text[96];
    int choice;

    if (net->lost)
        return CHOICE_PASS;

    memset(attacker, 0, sizeof(*attacker));
    memset(target, 0, sizeof(*target));

    choice = inner->choose_attack(inner, game, player, attacker, target);

    snprintf(text, sizeof(text), "A %d %d %d %d %d %d", choice,
             attacker->side, attacker->slot,
             (int)target->kind, target->side, target->slot);
    send_message(net, "%s", text);

    return choice;
}


static int local_target(Controller *self, GameState *game, int player,
                        const Target *options, int count, const PendingEffect *effect)
{
    NetGame *net = net_of(self);
    Controller *inner = inner_of(self);

    if (net->lost)
        return 0;

    return send_value(net, 'T', inner->choose_target(inner, game, player, options, count, effect));
}


static int local_response(Controller *self, GameState *game, int player)
{
    NetGame *net = net_of(self);
    Controller *inner = inner_of(self);

    if (net->lost)
        return CHOICE_PASS;

    return send_value(net, 'R', inner->choose_response != NULL
                                ? inner->choose_response(inner, game, player)
                                : CHOICE_PASS);
}


static int local_mulligan(Controller *self, GameState *game, int player, int taken)
{
    NetGame *net = net_of(self);
    Controller *inner = inner_of(self);

    if (net->lost)
        return 0;

    return send_value(net, 'M', inner->choose_mulligan != NULL
                                ? inner->choose_mulligan(inner, game, player, taken)
                                : 0);
}


static int local_bottom(Controller *self, GameState *game, int player, int left)
{
    NetGame *net = net_of(self);
    Controller *inner = inner_of(self);

    if (net->lost)
        return -1;

    return send_value(net, 'B', inner->choose_bottom_card != NULL
                                ? inner->choose_bottom_card(inner, game, player, left)
                                : -1);
}


Controller netplay_local_controller(
    NetGame *net,
    Controller *inner)
{
    Controller controller;

    memset(&controller, 0, sizeof(controller));

    net->local.net = net;
    net->local.inner = inner;

    controller.name = inner->name;
    controller.interactive = inner->interactive;
    controller.choose_card_to_cast = local_cast;
    controller.choose_attack = local_attack;
    controller.choose_target = local_target;
    controller.choose_response = local_response;
    controller.choose_mulligan = local_mulligan;
    controller.choose_bottom_card = local_bottom;
    controller.data = &net->local;

    return controller;
}


/*
    The other player's next decision, which must be of
    `kind`. Fills up to `count` numbers; false (and the game
    ends) if it can't be read.
*/
static bool receive_values(
    Controller *self,
    char kind,
    int *values,
    int count)
{
    NetGame *net = self->data;
    char line[NET_LINE_LIMIT];
    const char *p;

    if (!read_message(net, line, sizeof(line), NET_WAIT_MOVE))
        return false;

    if (line[0] != kind || line[1] != ' ')
    {
        games_differ(net);
        return false;
    }

    p = line + 1;

    for (int i = 0; i < count; i++)
    {
        char *end;
        long value = strtol(p, &end, 10);

        if (end == p)
        {
            games_differ(net);
            return false;
        }

        values[i] = (int)value;
        p = end;
    }

    return true;
}


static int remote_cast(Controller *self, GameState *game, int player)
{
    int value;

    (void)game;
    (void)player;

    return receive_values(self, 'C', &value, 1) ? value : CHOICE_PASS;
}


static int remote_attack(Controller *self, GameState *game, int player,
                         SlotRef *attacker, Target *target)
{
    int v[6];

    (void)game;
    (void)player;

    if (!receive_values(self, 'A', v, 6))
        return CHOICE_PASS;

    attacker->side = v[1];
    attacker->slot = v[2];
    target->kind = (TargetKind)v[3];
    target->side = v[4];
    target->slot = v[5];

    return v[0];
}


static int remote_target(Controller *self, GameState *game, int player,
                         const Target *options, int count, const PendingEffect *effect)
{
    int value;

    (void)game;
    (void)player;
    (void)options;
    (void)count;
    (void)effect;

    return receive_values(self, 'T', &value, 1) ? value : 0;
}


static int remote_response(Controller *self, GameState *game, int player)
{
    int value;

    (void)game;
    (void)player;

    return receive_values(self, 'R', &value, 1) ? value : CHOICE_PASS;
}


static int remote_mulligan(Controller *self, GameState *game, int player, int taken)
{
    int value;

    (void)game;
    (void)player;
    (void)taken;

    return receive_values(self, 'M', &value, 1) ? value : 0;
}


static int remote_bottom(Controller *self, GameState *game, int player, int left)
{
    int value;

    (void)game;
    (void)player;
    (void)left;

    return receive_values(self, 'B', &value, 1) ? value : -1;
}


Controller netplay_remote_controller(
    NetGame *net,
    bool interactive)
{
    Controller controller;

    memset(&controller, 0, sizeof(controller));

    controller.name = net->peer_name;
    controller.interactive = interactive;
    controller.choose_card_to_cast = remote_cast;
    controller.choose_attack = remote_attack;
    controller.choose_target = remote_target;
    controller.choose_response = remote_response;
    controller.choose_mulligan = remote_mulligan;
    controller.choose_bottom_card = remote_bottom;
    controller.data = net;

    return controller;
}


/*=========================================================
    The game
=========================================================*/

void netplay_begin_game(
    NetGame *net,
    GameState *game)
{
    net->game = game;
    net->sums = 0;
}


bool netplay_sync(
    NetGame *net,
    GameState *game)
{
    char line[NET_LINE_LIMIT];
    char text[48];
    uint32_t mine = game_checksum(game);
    unsigned long theirs = 0;
    int n = -1;

    snprintf(text, sizeof(text), "%d %" PRIu32, net->sums, mine);

    if (!send_message(net, "SUM %s", text) ||
        !read_message(net, line, sizeof(line), NET_WAIT_SYNC))
    {
        return false;
    }

    if (sscanf(line, "SUM %d %lu", &n, &theirs) != 2 ||
        n != net->sums || (uint32_t)theirs != mine)
    {
        games_differ(net);
        return false;
    }

    net->sums++;
    return true;
}


void netplay_play_game(
    NetGame *net,
    GameState *game,
    int first_player)
{
    netplay_begin_game(net, game);

    start_game(game, first_player);
    mulligan_phase(game);

    if (netplay_sync(net, game))
    {
        while (!game->game_over)
        {
            play_turn(game);

            if (!netplay_sync(net, game))
                break;
        }
    }

    net->game = NULL;
}


bool netplay_send_next(
    NetGame *net,
    int mine)
{
    char text[16];

    snprintf(text, sizeof(text), "%d", mine);

    return send_message(net, "NEXT %s", text);
}


bool netplay_receive_next(
    NetGame *net,
    int *theirs)
{
    char line[NET_LINE_LIMIT];

    if (!read_message(net, line, sizeof(line), NET_WAIT_NEXT))
        return false;

    if (sscanf(line, "NEXT %d", theirs) != 1)
    {
        games_differ(net);
        return false;
    }

    return true;
}
