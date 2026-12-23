#define _POSIX_C_SOURCE 200809L
#define _DEFAULT_SOURCE

#include <errno.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <poll.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/types.h>

#include "net.h"


void net_init(
    NetConnection *conn)
{
    conn->fd = -1;
    conn->length = 0;
}


bool net_is_open(
    const NetConnection *conn)
{
    return conn != NULL && conn->fd >= 0;
}


void net_close(
    NetConnection *conn)
{
    if (conn == NULL)
        return;

    if (conn->fd >= 0)
        close(conn->fd);

    conn->fd = -1;
    conn->length = 0;
}


/*
    A connected socket: blocking, and small messages are
    sent at once (no Nagle delay).
*/
static void set_connected(
    NetConnection *conn,
    int fd)
{
    int one = 1;
    int flags = fcntl(fd, F_GETFL, 0);

    if (flags >= 0)
        fcntl(fd, F_SETFL, flags & ~O_NONBLOCK);

    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));

    conn->fd = fd;
    conn->length = 0;
}


/*=========================================================
    Hosting
=========================================================*/

int net_listen(
    int port)
{
    struct sockaddr_in address;
    int one = 1;
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd < 0)
        return -1;

    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons((unsigned short)port);

    if (bind(fd, (struct sockaddr *)&address, sizeof(address)) < 0 ||
        listen(fd, 1) < 0)
    {
        close(fd);
        return -1;
    }

    return fd;
}


int net_accept(
    int listener,
    NetConnection *conn,
    int timeout_ms)
{
    struct pollfd fds = { listener, POLLIN, 0 };
    int ready;
    int fd;

    if (listener < 0)
        return -1;

    ready = poll(&fds, 1, timeout_ms);

    if (ready == 0 || (ready < 0 && errno == EINTR))
        return 0;

    if (ready < 0)
        return -1;

    fd = accept(listener, NULL, NULL);

    if (fd < 0)
        return errno == EINTR || errno == EAGAIN ? 0 : -1;

    set_connected(conn, fd);
    return 1;
}


void net_close_listener(
    int listener)
{
    if (listener >= 0)
        close(listener);
}


/*=========================================================
    Joining
=========================================================*/

int net_connect_begin(
    NetConnection *conn,
    const char *host,
    int port)
{
    struct addrinfo hints;
    struct addrinfo *found = NULL;
    char service[16];
    int fd;
    int result;

    net_init(conn);

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    snprintf(service, sizeof(service), "%d", port);

    if (getaddrinfo(host, service, &hints, &found) != 0 || found == NULL)
        return -1;

    fd = socket(found->ai_family, found->ai_socktype, found->ai_protocol);

    if (fd < 0)
    {
        freeaddrinfo(found);
        return -1;
    }

    /*
        Non-blocking, so the UI can keep drawing (and the
        player can give up) while it connects.
    */
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);

    result = connect(fd, found->ai_addr, found->ai_addrlen);
    freeaddrinfo(found);

    if (result == 0)
    {
        set_connected(conn, fd);
        return 1;
    }

    if (errno != EINPROGRESS)
    {
        close(fd);
        return -1;
    }

    conn->fd = fd;
    return 0;
}


int net_connect_wait(
    NetConnection *conn,
    int timeout_ms)
{
    struct pollfd fds;
    int error = 0;
    socklen_t length = sizeof(error);
    int ready;

    if (conn->fd < 0)
        return -1;

    fds.fd = conn->fd;
    fds.events = POLLOUT;
    fds.revents = 0;

    ready = poll(&fds, 1, timeout_ms);

    if (ready == 0 || (ready < 0 && errno == EINTR))
        return 0;

    if (ready < 0 ||
        getsockopt(conn->fd, SOL_SOCKET, SO_ERROR, &error, &length) < 0 ||
        error != 0)
    {
        net_close(conn);
        return -1;
    }

    set_connected(conn, conn->fd);
    return 1;
}


bool net_parse_address(
    const char *text,
    char *host,
    size_t host_size,
    int *port)
{
    const char *colon;
    size_t length;

    while (*text == ' ')
        text++;

    colon = strrchr(text, ':');
    length = colon != NULL ? (size_t)(colon - text) : strlen(text);

    while (length > 0 && text[length - 1] == ' ')
        length--;

    if (length == 0 || length >= host_size)
        return false;

    memcpy(host, text, length);
    host[length] = '\0';

    *port = NET_DEFAULT_PORT;

    if (colon != NULL)
    {
        char *end;
        long value = strtol(colon + 1, &end, 10);

        while (*end == ' ')
            end++;

        if (end == colon + 1 || *end != '\0' || value < 1 || value > 65535)
            return false;

        *port = (int)value;
    }

    return true;
}


/*=========================================================
    Messages
=========================================================*/

bool net_send_line(
    NetConnection *conn,
    const char *format,
    ...)
{
    char line[NET_LINE_LIMIT];
    va_list args;
    int length;
    int sent = 0;

    if (conn == NULL || conn->fd < 0)
        return false;

    va_start(args, format);
    length = vsnprintf(line, sizeof(line) - 1, format, args);
    va_end(args);

    if (length < 0 || length >= (int)sizeof(line) - 1)
        return false;

    line[length++] = '\n';

    while (sent < length)
    {
        /*
            MSG_NOSIGNAL: a closed connection is an error
            here, not a SIGPIPE that kills the game.
        */
        ssize_t n = send(conn->fd, line + sent, (size_t)(length - sent), MSG_NOSIGNAL);

        if (n < 0 && errno == EINTR)
            continue;

        if (n <= 0)
        {
            net_close(conn);
            return false;
        }

        sent += (int)n;
    }

    return true;
}


/*
    A complete line already in the buffer: copy it out.
*/
static bool take_line(
    NetConnection *conn,
    char *out,
    size_t size)
{
    char *newline = memchr(conn->buffer, '\n', (size_t)conn->length);
    size_t length;

    if (newline == NULL)
        return false;

    length = (size_t)(newline - conn->buffer);

    if (length > 0 && conn->buffer[length - 1] == '\r')
        length--;

    if (length >= size)
        length = size - 1;

    memcpy(out, conn->buffer, length);
    out[length] = '\0';

    conn->length -= (int)(newline + 1 - conn->buffer);
    memmove(conn->buffer, newline + 1, (size_t)conn->length);

    return true;
}


int net_read_line(
    NetConnection *conn,
    char *out,
    size_t size,
    int timeout_ms)
{
    if (conn == NULL || size == 0)
        return -1;

    while (1)
    {
        struct pollfd fds;
        ssize_t n;
        int ready;

        if (take_line(conn, out, size))
            return 1;

        if (conn->fd < 0)
            return -1;

        if (conn->length >= (int)sizeof(conn->buffer))
        {
            /* a line longer than any message: not our game */
            net_close(conn);
            return -1;
        }

        fds.fd = conn->fd;
        fds.events = POLLIN;
        fds.revents = 0;

        ready = poll(&fds, 1, timeout_ms);

        if (ready == 0 || (ready < 0 && errno == EINTR))
            return 0;

        if (ready < 0)
        {
            net_close(conn);
            return -1;
        }

        n = recv(conn->fd, conn->buffer + conn->length,
                 sizeof(conn->buffer) - (size_t)conn->length, 0);

        if (n < 0 && errno == EINTR)
            continue;

        if (n <= 0)
        {
            net_close(conn);
            return take_line(conn, out, size) ? 1 : -1;
        }

        conn->length += (int)n;
    }
}


/*=========================================================
    Local addresses
=========================================================*/

int net_local_addresses(
    char addresses[][48],
    int max)
{
    struct ifaddrs *list = NULL;
    int count = 0;

    if (getifaddrs(&list) != 0)
        return 0;

    for (struct ifaddrs *a = list; a != NULL && count < max; a = a->ifa_next)
    {
        const struct sockaddr_in *ip;

        if (a->ifa_addr == NULL || a->ifa_addr->sa_family != AF_INET)
            continue;

        ip = (const struct sockaddr_in *)a->ifa_addr;

        if ((ntohl(ip->sin_addr.s_addr) >> 24) == 127)
            continue;

        if (inet_ntop(AF_INET, &ip->sin_addr, addresses[count], 48) != NULL)
            count++;
    }

    freeifaddrs(list);
    return count;
}
