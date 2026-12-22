/* xcp_posix.c - XCP on Ethernet (TCP + UDP on the same port) for hosts. */
#if (defined(__unix__) || defined(__APPLE__)) && !defined(ARDUINO)

#ifndef _POSIX_C_SOURCE
#  define _POSIX_C_SOURCE 200809L
#endif
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>

#include "xcp.h"

#ifndef MSG_NOSIGNAL
#  define MSG_NOSIGNAL 0
#endif

enum { LINK_NONE, LINK_UDP, LINK_TCP };

static xcp_posix_t default_link = XCP_POSIX_INIT;

#define PEER(t) ((struct sockaddr_in *)(void *)(t)->udp_peer.raw)

uint32_t xcp_port_timestamp(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)((uint64_t)ts.tv_sec * 1000000u + (uint64_t)ts.tv_nsec / 1000u);
}

static int posix_send(void *ctx, uint8_t *pkt, uint16_t len)
{
    xcp_posix_t *t = (xcp_posix_t *)ctx;
    uint8_t *f = xcp_frame(pkt, len, &t->tx_ctr);
    size_t n = (size_t)len + XCP_TL_HEADROOM;
    if (t->active == LINK_UDP) {
        return sendto(t->udp_fd, f, n, 0, (struct sockaddr *)PEER(t), sizeof *PEER(t)) < 0 ? -1 : 0;
    }
    if (t->active == LINK_TCP && t->tcp_fd >= 0) {
        while (n) {
            ssize_t w = send(t->tcp_fd, f, n, MSG_NOSIGNAL);
            if (w < 0) {
                if (errno == EINTR)
                    continue;
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    struct pollfd p = { t->tcp_fd, POLLOUT, 0 };
                    if (poll(&p, 1, 100) <= 0)
                        return -1;      /* master not reading: drop */
                    continue;
                }
                return -1;
            }
            f += w;
            n -= (size_t)w;
        }
        return 0;
    }
    return -1;
}

static void tcp_drop(xcp_posix_t *t)
{
    if (t->tcp_fd >= 0)
        close(t->tcp_fd);
    t->tcp_fd = -1;
    if (t->active == LINK_TCP) {
        t->active = LINK_NONE;
        xcp_server_disconnect(t->srv);
    }
}

void xcp_posix_shutdown(xcp_posix_t *t)
{
    tcp_drop(t);
    if (t->udp_fd >= 0) close(t->udp_fd);
    if (t->lst_fd >= 0) close(t->lst_fd);
    t->udp_fd = t->lst_fd = -1;
    t->active = LINK_NONE;
}

int xcp_posix_open(xcp_posix_t *t, xcp_server_t *s, uint16_t port,
                   uint8_t max_cto, uint16_t max_dto, const char *station_id)
{
    struct sockaddr_in a;
    int one = 1;

    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_ANY);
    a.sin_port = htons(port);

    t->udp_fd = socket(AF_INET, SOCK_DGRAM, 0);
    t->lst_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (t->udp_fd < 0 || t->lst_fd < 0)
        goto fail;
    setsockopt(t->udp_fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    setsockopt(t->lst_fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    if (bind(t->udp_fd, (struct sockaddr *)&a, sizeof a) < 0)
        goto fail;
    if (bind(t->lst_fd, (struct sockaddr *)&a, sizeof a) < 0 || listen(t->lst_fd, 1) < 0)
        goto fail;

    xcp_deframer_reset(&t->tcp_rx);
    t->tx_ctr = 0;
    t->active = LINK_NONE;
    t->srv = s;
    t->tcp_rx.srv = s;
    if (xcp_server_init(s, posix_send, t, max_cto, max_dto, station_id) != 0)
        goto fail;
    return 0;
fail:
    xcp_posix_shutdown(t);
    return -1;
}

int xcp_posix_service(xcp_posix_t *t, int timeout_ms)
{
    struct pollfd p[3];
    int n = 2, rc;

    p[0].fd = t->udp_fd; p[0].events = POLLIN; p[0].revents = 0;
    p[1].fd = t->lst_fd; p[1].events = POLLIN; p[1].revents = 0;
    if (t->tcp_fd >= 0) {
        p[2].fd = t->tcp_fd; p[2].events = POLLIN; p[2].revents = 0;
        n = 3;
    }
    rc = poll(p, (nfds_t)n, timeout_ms);
    if (rc < 0)
        return errno == EINTR ? 0 : -1;
    if (rc == 0)
        return 0;

    if (p[0].revents & POLLIN) {
        uint8_t buf[XCP_MAX_CTO + XCP_TL_HEADROOM + 64];
        struct sockaddr_in from;
        socklen_t fl = sizeof from;
        ssize_t r = recvfrom(t->udp_fd, buf, sizeof buf, 0, (struct sockaddr *)&from, &fl);
        ssize_t off = 0;
        /* A datagram carries one or more complete frames. */
        while (r - off >= XCP_TL_HEADROOM) {
            uint16_t len = (uint16_t)(buf[off] | (buf[off + 1] << 8));
            if (len == 0 || len > t->srv->max_cto || off + XCP_TL_HEADROOM + len > r)
                break;
            if (t->active == LINK_TCP && buf[off + XCP_TL_HEADROOM] != 0xFF)
                break;                  /* TCP session owns the slave */
            if (t->active != LINK_UDP || memcmp(&from, PEER(t), sizeof from) != 0) {
                /* Only CONNECT may move the session to a new UDP peer. */
                if (xcp_server_is_connected(t->srv) && buf[off + XCP_TL_HEADROOM] != 0xFF)
                    break;
                memcpy(PEER(t), &from, sizeof from);
                t->active = LINK_UDP;
            }
            xcp_server_command(t->srv, buf + off + XCP_TL_HEADROOM, len);
            off += XCP_TL_HEADROOM + len;
        }
    }

    if (p[1].revents & POLLIN) {
        int fd = accept(t->lst_fd, 0, 0);
        if (fd >= 0) {
            int one = 1;
            tcp_drop(t);                 /* newest master wins */
            t->tcp_fd = fd;
            fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
            setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);
            xcp_deframer_reset(&t->tcp_rx);
        }
    }

    if (n == 3 && (p[2].revents & (POLLIN | POLLHUP | POLLERR))) {
        uint8_t buf[512];
        ssize_t r = recv(t->tcp_fd, buf, sizeof buf, 0);
        if (r > 0) {
            if (t->active != LINK_TCP) {
                if (t->active == LINK_UDP)
                    xcp_server_disconnect(t->srv);
                t->active = LINK_TCP;
            }
            xcp_deframer_feed(&t->tcp_rx, buf, (size_t)r);
        } else if (r == 0 || (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)) {
            tcp_drop(t);
        }
    }
    return 0;
}

int xcp_posix_init(uint16_t port)
{
    return xcp_posix_open(&default_link, xcp_server_default(), port, XCP_MAX_CTO, XCP_MAX_DTO, XCP_STATION_ID);
}
int xcp_posix_poll(int timeout_ms) { return xcp_posix_service(&default_link, timeout_ms); }
void xcp_posix_close(void) { xcp_posix_shutdown(&default_link); }
#else
typedef int xcp_posix_unused_t; /* keep ISO C happy on other targets */
#endif
