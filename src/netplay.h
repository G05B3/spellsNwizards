#ifndef NETPLAY_H
#define NETPLAY_H

#include <stdbool.h>
#include <stdint.h>

#include "net.h"
#include "controller.h"
#include "deck.h"
#include "cards.h"

/*=========================================================
    Online play (lockstep)
===========================================================

    Both machines run the whole game. They start from the
    same decks and the same seed, and send each other only
    the decisions their own player makes: since the rules
    (with game_random) give the same result for the same
    decisions, both games stay identical. After the
    mulligans and after every turn they compare
    game_checksum(); a difference ends the game as a desync.

    The host is PLAYER_ONE and the joining player
    PLAYER_TWO on both machines; each draws its own side
    at the bottom (set_board_view).

    Messages (one line each, see net.h):

        HELLO <version> <cards> <name>     joiner -> host
        WELCOME <version> <cards> <name>   host -> joiner
        REFUSE <reason>                    host -> joiner
        DECK <name>\t<front>\t<card>x40    both, each game
        START <seed> <first player>        host -> joiner
        C|A|T|R|M|B ...                    a decision (cast,
                                           attack, target,
                                           response, mulligan,
                                           bottom card)
        SUM <n> <checksum>                 both, after turns
        NEXT <EndChoice>                   both, after a game
        BYE                                leaving

    <cards> is a checksum of the card database file: both
    players need the same cards (and the same version of the
    game) or the games drift apart.

    Nothing here draws: the UI waits through
    NetGame.wait (see below). No wait hook (tests): block.
=========================================================*/

#define NETPLAY_VERSION 1
#define NETPLAY_NAME_LIMIT 32

typedef enum
{
    NET_WAIT_HELLO,         // handshake
    NET_WAIT_DECK,          // the other player chooses a deck
    NET_WAIT_START,         // the host starts the game
    NET_WAIT_MOVE,          // the other player's decision
    NET_WAIT_SYNC,          // the other player finishing the turn
    NET_WAIT_NEXT           // the other player's end screen choice

} NetWait;

typedef struct NetGame NetGame;

/*
    Called again and again while waiting for the other
    player (every few ms; `first` on the first call of each
    wait, e.g. to draw "Waiting for..."). Return false to
    give up (the player pressed Esc): we leave (BYE), and
    the wait fails.
*/
typedef bool (*NetWaitHook)(
    NetGame *net,
    NetWait reason,
    bool first);

typedef struct
{
    NetGame *net;
    Controller *inner;
} NetLocalPlayer;

struct NetGame
{
    NetConnection conn;

    bool host;
    int local_player;               // host: PLAYER_ONE, joiner: PLAYER_TWO

    char peer_name[NETPLAY_NAME_LIMIT + 1];

    NetWaitHook wait;               // NULL: block
    void *wait_data;

    /*
        Set once the connection is lost, the other player
        left, or the games differ.
    */
    bool lost;
    bool peer_left;                 // BYE received
    bool desync;

    /*
        The game being played (NULL outside one): a lost
        connection ends it (forfeit), a wrong message as a
        desync.
    */
    GameState *game;
    int sums;                       // SUM messages exchanged this game

    NetLocalPlayer local;

    char error[128];                // why the handshake failed
};

/*
    A checksum of a file's bytes (0 if it can't be read).
*/
uint32_t netplay_file_checksum(
    const char *path);

/*
    Ready a NetGame around a connected `conn` (copied).
*/
void netplay_init(
    NetGame *net,
    const NetConnection *conn,
    bool host);

/*
    Exchange names and check the versions / card database.
    False on failure (net->error says why; the connection
    is closed).
*/
bool netplay_handshake(
    NetGame *net,
    const char *my_name,
    uint32_t cards_checksum);

/*
    Each player sends the deck they chose and receives the
    other's (looked up in `db` and validated). False if the
    connection is lost or the deck is unknown / illegal.
*/
bool netplay_send_deck(
    NetGame *net,
    const Deck *deck);

bool netplay_receive_deck(
    NetGame *net,
    CardDatabase *db,
    Deck *deck);

/*
    The host picks the seed and who goes first, and sends
    them; the joiner receives them.
*/
/*
    Who goes first: random (from the seed) in the first
    game of a match (`previous` < 0), then the other player
    than last time.
*/
int netplay_first_player(
    uint64_t seed,
    int previous);

bool netplay_send_start(
    NetGame *net,
    uint64_t seed,
    int first_player);

bool netplay_receive_start(
    NetGame *net,
    uint64_t *seed,
    int *first_player);

/*
    Controllers for an online game:
      - local: `inner` (the human controller) decides, and
        every decision is sent to the other player;
      - remote: the other player's decisions, as received.
        `interactive` must match the other side's real
        controller (true for a human).
    netplay_begin_game sets net->game (for forfeits and
    desyncs) and resets the checksum count.
*/
Controller netplay_local_controller(
    NetGame *net,
    Controller *inner);

Controller netplay_remote_controller(
    NetGame *net,
    bool interactive);

void netplay_begin_game(
    NetGame *net,
    GameState *game);

/*
    Send our checksum of `game` and compare it with the
    other player's. A difference ends the game
    (GAME_END_DESYNC); a lost connection ends it as a
    forfeit. False if the game can't go on.
*/
bool netplay_sync(
    NetGame *net,
    GameState *game);

/*
    The whole online game: start_game, mulligans, turns,
    checksums. Both controllers must already be in
    game->controllers.
*/
void netplay_play_game(
    NetGame *net,
    GameState *game,
    int first_player);

/*
    After a game: send our end screen choice (EndChoice),
    and get theirs. False if the connection is lost (or
    they left).
*/
bool netplay_send_next(
    NetGame *net,
    int mine);

bool netplay_receive_next(
    NetGame *net,
    int *theirs);

/*
    Tell the other player we leave, and close.
*/
void netplay_leave(
    NetGame *net);

#endif
