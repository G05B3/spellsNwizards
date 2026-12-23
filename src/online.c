#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "online.h"
#include "netplay.h"
#include "access.h"
#include "board_art.h"
#include "controller.h"
#include "game_state.h"
#include "game_stats.h"
#include "menu.h"
#include "platform.h"
#include "renderer.h"
#include "rules.h"
#include "settings.h"


#define CARD_DATABASE_FILE "src/card_info.json"

/*
    How long joining may take before giving up.
*/
#define CONNECT_TIMEOUT_MS 10000
#define POLL_MS            15


/*=========================================================
    Waiting for the other player
=========================================================*/

/*
    The wait hook: outside a game a full screen ("Waiting
    for X to choose a deck...", Esc leaves); during a game
    a line in the event box (the game can't be left by Esc:
    closing the window or the terminal leaves it).
*/
static bool ui_wait(
    NetGame *net,
    NetWait reason,
    bool first)
{
    int key;

    if (first)
    {
        char line[MAX_PLAYER_NAME + 64];
        const char *lines[1] = { line };

        switch (reason)
        {
        case NET_WAIT_MOVE:
        case NET_WAIT_SYNC:
            if (net->game != NULL && !net->game->game_over)
            {
                snprintf(line, sizeof(line), "Waiting for %s...",
                         net->game->players[1 - net->local_player].name);
                write_event(line);
                fflush(stdout);
            }
            break;

        case NET_WAIT_HELLO:
            message_screen(YELLOW, "Online game", (const char *const[]){ "Connected. Saying hello..." },
                           1, "Esc: cancel");
            break;

        case NET_WAIT_DECK:
            snprintf(line, sizeof(line), "Waiting for %s to choose a deck...", net->peer_name);
            message_screen(YELLOW, "Online game", lines, 1, "Esc: leave");
            break;

        case NET_WAIT_START:
            snprintf(line, sizeof(line), "Waiting for %s to start the game...", net->peer_name);
            message_screen(YELLOW, "Online game", lines, 1, "Esc: leave");
            break;

        case NET_WAIT_NEXT:
            snprintf(line, sizeof(line), "Waiting for %s to choose...", net->peer_name);
            message_screen(YELLOW, "Online game", lines, 1, "Esc: leave");
            break;
        }
    }

    /*
        poll_key keeps the window drawn; in the terminal,
        the read itself waited POLL_MS.
    */
    key = poll_key();

    if (reason == NET_WAIT_MOVE || reason == NET_WAIT_SYNC)
        return true;

    return key != 27;
}


/*=========================================================
    Connecting
=========================================================*/

/*
    Host: listen and wait for someone to join. True with
    `conn` connected; false if cancelled or impossible.
*/
static bool host_connection(
    NetConnection *conn)
{
    char addresses[6][48];
    char port_line[64];
    const char *lines[16];
    int count = 0;
    int found;
    int listener = net_listen(NET_DEFAULT_PORT);

    if (listener < 0)
    {
        snprintf(port_line, sizeof(port_line),
                 "Port %d is already in use (is another game hosting here?).", NET_DEFAULT_PORT);
        show_message("Can't host a game", port_line);
        return false;
    }

    found = net_local_addresses(addresses, 6);
    snprintf(port_line, sizeof(port_line), "(port %d)", NET_DEFAULT_PORT);

    lines[count++] = "Waiting for another player to join...";
    lines[count++] = NULL;
    lines[count++] = "They choose \"Play online\" > \"Join a game\" and type one of these addresses:";
    lines[count++] = NULL;

    for (int i = 0; i < found; i++)
        lines[count++] = addresses[i];

    if (found == 0)
        lines[count++] = "(no network found: only this computer can join, at 127.0.0.1)";

    lines[count++] = port_line;
    lines[count++] = NULL;
    lines[count++] = "Same Wi-Fi / network: the 192.168... or 10... address.";
    lines[count++] = "Over the internet: both install Tailscale or ZeroTier and use its address,";
    lines[count++] = "or forward port 7878 on your router to this computer.";

    message_screen(YELLOW, "Hosting a game", lines, count, "Esc: cancel");
    flush_pending_input();

    net_init(conn);

    while (1)
    {
        int result = net_accept(listener, conn, POLL_MS);

        if (result == 1)
            break;

        if (result < 0 || poll_key() == 27)
        {
            net_close_listener(listener);

            if (result < 0)
                show_message("Can't host a game", "Something went wrong while waiting.");

            return false;
        }
    }

    /*
        One opponent: nobody else can join.
    */
    net_close_listener(listener);
    return true;
}


/*
    Join: ask for the address and connect.
*/
static bool join_connection(
    NetConnection *conn)
{
    char address[JOIN_ADDRESS_LIMIT + 1];
    char host[JOIN_ADDRESS_LIMIT + 1];
    char line[JOIN_ADDRESS_LIMIT + 32];
    const char *lines[1] = { line };
    int port;
    int waited = 0;
    int result;

    snprintf(address, sizeof(address), "%s", last_join_address());

    while (1)
    {
        if (!edit_text("Join a game",
                       "The host's address, e.g. 192.168.1.20 (or address:port)",
                       address, JOIN_ADDRESS_LIMIT))
        {
            return false;
        }

        if (net_parse_address(address, host, sizeof(host), &port))
            break;

        show_message("Join a game", "That is not an address. Type it as shown on the host's screen.");
    }

    set_last_join_address(address);

    snprintf(line, sizeof(line), "Connecting to %s...", address);
    message_screen(YELLOW, "Join a game", lines, 1, "Esc: cancel");
    flush_pending_input();

    result = net_connect_begin(conn, host, port);

    while (result == 0 && waited < CONNECT_TIMEOUT_MS)
    {
        if (poll_key() == 27)
        {
            net_close(conn);
            return false;
        }

        result = net_connect_wait(conn, POLL_MS);
        waited += POLL_MS;
    }

    if (result != 1)
    {
        net_close(conn);
        snprintf(line, sizeof(line), "No game found at %s.", address);
        show_message("Can't join", line);
        return false;
    }

    return true;
}


/*=========================================================
    The match
=========================================================*/

/*
    One online game, then the end screen.
*/
static EndChoice play_online_game(
    NetGame *net,
    CardDatabase *cards,
    const Deck *my_deck,
    const Deck *their_deck,
    uint64_t seed,
    int first_player)
{
    static GameState game;
    static GameStats stats;
    Deck mine = *my_deck;
    Deck theirs = *their_deck;
    const char *names[PLAYER_COUNT];
    int me = net->local_player;

    Controller human = human_controller();
    Controller local = netplay_local_controller(net, &human);
    Controller remote = netplay_remote_controller(net, true);

    /*
        The same names on both machines; two players called
        the same get told apart.
    */
    names[me] = player_name();
    names[1 - me] = net->peer_name;

    init_game_state_with_players(&game, names[PLAYER_ONE], names[PLAYER_TWO]);

    if (strcmp(game.players[PLAYER_ONE].name, game.players[PLAYER_TWO].name) == 0)
    {
        snprintf(game.players[PLAYER_TWO].name, sizeof(game.players[PLAYER_TWO].name),
                 "%s 2", names[PLAYER_ONE]);
    }

    game.card_db = cards;
    game.controllers[me] = &local;
    game.controllers[1 - me] = &remote;

    add_deck_to_player(&game.players[me], &mine);
    add_deck_to_player(&game.players[1 - me], &theirs);

    seed_game_random(&game, seed);
    shuffle_remaining_deck(&game, PLAYER_ONE);
    shuffle_remaining_deck(&game, PLAYER_TWO);

    renderer_attach(&game, me);
    game_stats_attach(&game, &stats);

    play_music(MUSIC_BATTLE);

    hide_cursor();
    render_full(&game);

    netplay_play_game(net, &game, first_player);

    flush_pending_input();

    while (read_key() == INPUT_MOUSE_MOVE)
        ;

    hide_pass_button();
    hide_concede_button();
    renderer_detach(&game);

    /*
        Back to the normal view for the other screens.
    */
    set_board_view(PLAYER_SIDE);

    return end_screen(&game, &stats, me);
}


static void peer_gone(
    NetGame *net)
{
    char line[128];

    if (net->desync)
        snprintf(line, sizeof(line), "The two games went out of sync, so the match was stopped.");
    else if (net->peer_left)
        snprintf(line, sizeof(line), "%s has left.", net->peer_name);
    else
        snprintf(line, sizeof(line), "The connection to %s was lost.", net->peer_name);

    show_message("Online game", line);
}


static void play_match(
    NetGame *net,
    CardDatabase *cards,
    DeckDatabase *decks)
{
    int first_player = -1;
    bool lost_in_game = false;

    while (!net->lost)
    {
        Deck their_deck;
        Deck *my_deck;
        char title[96];
        int selected;
        EndChoice mine = END_PLAY_AGAIN;
        int theirs = END_PLAY_AGAIN;

        snprintf(title, sizeof(title), "Choose YOUR deck (vs %s)", net->peer_name);
        selected = deck_selector_titled(decks, title, "ESC: leave");

        if (selected < 0)
        {
            netplay_leave(net);
            return;
        }

        my_deck = &decks->decks[selected];

        if (!netplay_send_deck(net, my_deck) ||
            !netplay_receive_deck(net, cards, &their_deck))
        {
            break;
        }

        do
        {
            uint64_t seed = 0;

            if (net->host)
            {
                seed = ((uint64_t)rand() << 32) ^ (uint64_t)rand() ^ (uint64_t)time(NULL);

                first_player = netplay_first_player(seed, first_player);

                if (!netplay_send_start(net, seed, first_player))
                    break;
            }
            else if (!netplay_receive_start(net, &seed, &first_player))
            {
                break;
            }

            mine = play_online_game(net, cards, my_deck, &their_deck, seed, first_player);

            if (net->lost)
            {
                lost_in_game = true;
                break;
            }

            if (mine == END_TITLE)
            {
                netplay_send_next(net, mine);
                netplay_leave(net);
                return;
            }

            if (!netplay_send_next(net, mine) || !netplay_receive_next(net, &theirs))
                break;

            if (theirs == END_TITLE)
            {
                char line[96];

                snprintf(line, sizeof(line), "%s went back to the title screen.", net->peer_name);
                netplay_leave(net);
                show_message("Online game", line);
                return;
            }
        }
        while (mine == END_PLAY_AGAIN && theirs == END_PLAY_AGAIN);
    }

    /*
        A game that ended by a forfeit or desync already
        said why on its end screen.
    */
    if (net->lost && !lost_in_game)
        peer_gone(net);
}


void play_online(
    CardDatabase *cards,
    DeckDatabase *decks)
{
    static const char *const items[] = { "Host a game", "Join a game", "Back" };
    static NetGame net;
    NetConnection conn;
    int choice;

    choice = title_menu("Play online: host a game, or join one", items, 3);

    if (choice != 0 && choice != 1)
        return;

    if (!(choice == 0 ? host_connection(&conn) : join_connection(&conn)))
        return;

    netplay_init(&net, &conn, choice == 0);
    net.wait = ui_wait;

    if (!netplay_handshake(&net, player_name(), netplay_file_checksum(CARD_DATABASE_FILE)))
    {
        show_message("Online game", net.error[0] ? net.error : "The connection was lost.");
        return;
    }

    play_match(&net, cards, decks);

    net_close(&net.conn);
}
