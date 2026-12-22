/* xcp_socketcan.c - XCP on CAN via Linux SocketCAN.
 *
 * One XCP packet per classic CAN frame (MAX_CTO = MAX_DTO = 8). Default IDs
 * are documented in CONTRACT.md: command 0x7E0, response 0x7E1.
 * Layout matches a raw CTO/DTO with no transport header, as pyxcp's CAN
 * interface does (christoph2/pyxcp).
 */
#ifndef _DEFAULT_SOURCE
#  define _DEFAULT_SOURCE
#endif
#include "xcp.h"

#if defined(__linux__) && !defined(ARDUINO)

#ifndef _DEFAULT_SOURCE
#  define _DEFAULT_SOURCE
#endif
#ifndef _POSIX_C_SOURCE
#  define _POSIX_C_SOURCE 200809L
#endif
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <poll.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>

static xcp_socketcan_t default_link = XCP_SOCKETCAN_INIT;

static int can_send(void *ctx, uint8_t *pkt, uint16_t len)
{
    xcp_socketcan_t *t = (xcp_socketcan_t *)ctx;
    struct can_frame fr;
    if (t->fd < 0)
        return -1;
    if (len > 8)
        len = 8;
    memset(&fr, 0, sizeof fr);
    fr.can_id = t->res_id;
    fr.can_dlc = (uint8_t)len;
    memcpy(fr.data, pkt, len);
    return write(t->fd, &fr, sizeof fr) == (ssize_t)sizeof fr ? 0 : -1;
}

int xcp_socketcan_open(xcp_socketcan_t *t, xcp_server_t *s, const char *ifname,
                       uint32_t cmd_id, uint32_t res_id, const char *station_id)
{
    struct ifreq ifr;
    struct sockaddr_can addr;
    struct can_filter flt;
    int fd;

    if (!t || !s || !ifname)
        return -1;
    fd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (fd < 0)
        return -1;
    memset(&ifr, 0, sizeof ifr);
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(fd, SIOCGIFINDEX, &ifr) < 0) {
        close(fd);
        return -1;
    }
    memset(&addr, 0, sizeof addr);
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    if (bind(fd, (struct sockaddr *)&addr, sizeof addr) < 0) {
        close(fd);
        return -1;
    }
    flt.can_id = cmd_id;
    flt.can_mask = (cmd_id & CAN_EFF_FLAG) ? (CAN_EFF_FLAG | CAN_EFF_MASK) : CAN_SFF_MASK;
    setsockopt(fd, SOL_CAN_RAW, CAN_RAW_FILTER, &flt, sizeof flt);

    if (t->srv && t->fd >= 0)
        close(t->fd);
    t->fd = fd;
    t->res_id = res_id;
    t->srv = s;
    return xcp_server_init(s, can_send, t, 8u, 8u, station_id);
}

int xcp_socketcan_service(xcp_socketcan_t *t, int timeout_ms)
{
    struct pollfd p;
    struct can_frame fr;
    ssize_t n;

    if (t->fd < 0)
        return -1;
    p.fd = t->fd;
    p.events = POLLIN;
    p.revents = 0;
    while (poll(&p, 1, timeout_ms) > 0) {
        n = read(t->fd, &fr, sizeof fr);
        if (n < 0)
            return errno == EINTR ? 0 : -1;
        if (n >= (ssize_t)CAN_MTU && fr.can_dlc > 0)
            xcp_server_command(t->srv, fr.data, fr.can_dlc);
        timeout_ms = 0;     /* drain what is queued, then return */
    }
    return 0;
}

void xcp_socketcan_shutdown(xcp_socketcan_t *t)
{
    if (t->fd >= 0)
        close(t->fd);
    t->fd = -1;
}

int xcp_socketcan_init(const char *ifname, uint32_t cmd_id, uint32_t res_id)
{
    return xcp_socketcan_open(&default_link, xcp_server_default(), ifname, cmd_id, res_id, XCP_STATION_ID);
}
int xcp_socketcan_poll(int timeout_ms) { return xcp_socketcan_service(&default_link, timeout_ms); }
void xcp_socketcan_close(void) { xcp_socketcan_shutdown(&default_link); }

#else

int xcp_socketcan_init(const char *ifname, uint32_t cmd_id, uint32_t res_id)
{
    (void)ifname;
    (void)cmd_id;
    (void)res_id;
    return -1;
}
int xcp_socketcan_poll(int timeout_ms)
{
    (void)timeout_ms;
    return -1;
}
void xcp_socketcan_close(void) {}
int xcp_socketcan_open(xcp_socketcan_t *t, xcp_server_t *s, const char *ifname,
                       uint32_t cmd_id, uint32_t res_id, const char *station_id)
{
    (void)t; (void)s; (void)ifname; (void)cmd_id; (void)res_id; (void)station_id;
    return -1;
}
int xcp_socketcan_service(xcp_socketcan_t *t, int timeout_ms)
{
    (void)t;
    (void)timeout_ms;
    return -1;
}
void xcp_socketcan_shutdown(xcp_socketcan_t *t) { (void)t; }

#endif
