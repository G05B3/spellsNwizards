#ifndef NET_H
#define NET_H

#include <stdbool.h>
#include <stddef.h>

/*=========================================================
    Network connection (TCP, one text line per message)
===========================================================

    Plain POSIX sockets, IPv4. One player hosts (listens on
    a port), the other joins by address. Messages are lines
    of text ending in '\n' (see netplay.h for what they
    say). Nothing here knows about the game, and nothing
    here draws: waiting functions take a timeout so the UI
    can keep the window alive and watch for Esc between
    calls.

    Over the internet: Tailscale / ZeroTier (both players
    on the same virtual network) or a forwarded port.
=========================================================*/

#define NET_DEFAULT_PORT 7878
#define NET_LINE_LIMIT   4096

typedef struct
{
    int fd;                         // -1: not connected

    /*
        Bytes received but not yet returned as lines.
    */
    char buffer[NET_LINE_LIMIT * 2];
    int length;

} NetConnection;

void net_init(
    NetConnection *conn);

bool net_is_open(
    const NetConnection *conn);

/*
    Listen on `port` (all interfaces). Returns the listening
    socket, or -1 (e.g. the port is already in use).
*/
int net_listen(
    int port);

/*
    Wait up to `timeout_ms` for someone to join. Returns 1
    (conn is connected), 0 (nobody yet) or -1 (error).
*/
int net_accept(
    int listener,
    NetConnection *conn,
    int timeout_ms);

void net_close_listener(
    int listener);

/*
    Start connecting to `host` (a name or IPv4 address).
    Returns 0 (in progress: call net_connect_wait), 1
    (connected) or -1 (unknown host / refused).
*/
int net_connect_begin(
    NetConnection *conn,
    const char *host,
    int port);

/*
    Returns 1 (connected), 0 (still trying after
    `timeout_ms`) or -1 (failed: conn is closed).
*/
int net_connect_wait(
    NetConnection *conn,
    int timeout_ms);

/*
    Split "host", "host:port" into its parts (port defaults
    to NET_DEFAULT_PORT). False if it's empty or the port
    is not a number in 1..65535.
*/
bool net_parse_address(
    const char *text,
    char *host,
    size_t host_size,
    int *port);

/*
    Send one line (printf-style; '\n' is added). False if
    the connection is lost (it is then closed).
*/
bool net_send_line(
    NetConnection *conn,
    const char *format,
    ...) __attribute__((format(printf, 2, 3)));

/*
    The next line, without its '\n'. Waits up to
    `timeout_ms` (-1: forever). Returns 1 (a line), 0
    (none yet) or -1 (the connection is closed or lost, or
    the line was too long).
*/
int net_read_line(
    NetConnection *conn,
    char *out,
    size_t size,
    int timeout_ms);

void net_close(
    NetConnection *conn);

/*
    This machine's IPv4 addresses (loopback left out), for
    the host to tell the other player. Returns how many
    were written.
*/
int net_local_addresses(
    char addresses[][48],
    int max);

#endif
