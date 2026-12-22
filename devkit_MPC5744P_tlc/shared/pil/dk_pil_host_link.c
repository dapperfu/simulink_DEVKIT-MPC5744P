/*
 * Purpose: Linux host transports for the PIL protocol: serial (termios) and SocketCAN.
 * Rationale: Each transport only moves bytes or CAN frames; framing, integrity, ordering and
 *            exactly-once behavior stay in dk_pil_proto.c (PIL-006-1).
 * Assumptions: Linux host (DP-012-6). The serial device is the OpenSDA virtual port or an adapter.
 * Constraints: Reads are bounded by the configured timeout through poll().
 * Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#define _DEFAULT_SOURCE
#include "dk_pil_host_link.h"

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <linux/can/error.h>

static speed_t baud_const(uint32_t baud)
{
    switch (baud) {
    case 9600U: return B9600;
    case 19200U: return B19200;
    case 38400U: return B38400;
    case 57600U: return B57600;
    case 115200U: return B115200;
    case 230400U: return B230400;
    case 460800U: return B460800;
    case 921600U: return B921600;
    default: return (speed_t)0;
    }
}

int dk_pil_serial_open(dk_pil_serial_t *s, const char *dev, uint32_t baud)
{
    struct termios tio;
    speed_t sp = baud_const(baud);
    memset(s, 0, sizeof(*s));
    dk_pil_rx_init(&s->rx);
    if (sp == (speed_t)0) { return -1; }
    s->fd = open(dev, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (s->fd < 0) { return -1; }
    if (tcgetattr(s->fd, &tio) == 0) {
        cfmakeraw(&tio);
        cfsetispeed(&tio, sp);
        cfsetospeed(&tio, sp);
        tio.c_cflag |= (tcflag_t)(CLOCAL | CREAD);
        tio.c_cflag &= (tcflag_t)~(CSTOPB | PARENB | CRTSCTS);
        (void)tcsetattr(s->fd, TCSANOW, &tio);
    }
    (void)tcflush(s->fd, TCIOFLUSH);
    return 0;
}

static int serial_send(void *ctx, const dk_pil_frame_t *f)
{
    dk_pil_serial_t *s = (dk_pil_serial_t *)ctx;
    uint8_t wire[DK_PIL_MAX_FRAME];
    uint16_t n = dk_pil_encode(f, wire, sizeof(wire));
    uint16_t off = 0U;
    while (off < n) {
        ssize_t w = write(s->fd, &wire[off], (size_t)(n - off));
        if (w < 0) {
            if (errno == EAGAIN) { struct pollfd p = { s->fd, POLLOUT, 0 }; (void)poll(&p, 1, 100); continue; }
            s->disconnected = 1;
            return -1;
        }
        off = (uint16_t)(off + (uint16_t)w);
    }
    return 0;
}

static int serial_recv(void *ctx, dk_pil_frame_t *f, uint32_t timeout_ms)
{
    dk_pil_serial_t *s = (dk_pil_serial_t *)ctx;
    for (;;) {
        uint8_t b[64];
        ssize_t r;
        ssize_t i;
        struct pollfd p;
        p.fd = s->fd; p.events = POLLIN; p.revents = 0;
        if (poll(&p, 1, (int)timeout_ms) <= 0) { return 0; }
        if ((p.revents & (POLLHUP | POLLERR)) != 0) { s->disconnected = 1; return -1; }
        r = read(s->fd, b, sizeof(b));
        if (r <= 0) { if ((r < 0) && (errno == EAGAIN)) { continue; } s->disconnected = 1; return -1; }
        for (i = 0; i < r; i++) {
            if (dk_pil_rx_feed(&s->rx, b[i], f) != 0) {
                /* Unconsumed bytes stay in the kernel buffer only up to this read; keep them. */
                s->pending_n = (uint16_t)(r - i - 1);
                memcpy(s->pending, &b[i + 1], (size_t)s->pending_n);
                return 1;
            }
        }
    }
}

static int serial_recv_buffered(void *ctx, dk_pil_frame_t *f, uint32_t timeout_ms)
{
    dk_pil_serial_t *s = (dk_pil_serial_t *)ctx;
    while (s->pending_n > 0U) {
        uint8_t b = s->pending[0];
        memmove(s->pending, &s->pending[1], --s->pending_n);
        if (dk_pil_rx_feed(&s->rx, b, f) != 0) { return 1; }
    }
    return serial_recv(ctx, f, timeout_ms);
}

dk_pil_link_t dk_pil_serial_link(dk_pil_serial_t *s)
{
    dk_pil_link_t l;
    l.ctx = s; l.send = serial_send; l.recv = serial_recv_buffered;
    return l;
}

void dk_pil_serial_close(dk_pil_serial_t *s) { if (s->fd >= 0) { (void)close(s->fd); s->fd = -1; } }

int dk_pil_can_open(dk_pil_can_t *c, const char *ifname, uint32_t req_id, uint32_t rsp_id)
{
    struct sockaddr_can addr;
    struct ifreq ifr;
    struct can_filter flt;
    memset(c, 0, sizeof(*c));
    dk_pil_reasm_init(&c->reasm);
    dk_pil_rx_init(&c->rx);
    if ((req_id == rsp_id) || (req_id > 0x7FFU) || (rsp_id > 0x7FFU)) { return -1; }
    c->req_id = req_id; c->rsp_id = rsp_id;
    c->fd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (c->fd < 0) { return -1; }
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(c->fd, SIOCGIFINDEX, &ifr) < 0) { (void)close(c->fd); c->fd = -1; return -1; }
    flt.can_id = rsp_id; flt.can_mask = CAN_SFF_MASK | CAN_EFF_FLAG | CAN_RTR_FLAG;
    (void)setsockopt(c->fd, SOL_CAN_RAW, CAN_RAW_FILTER, &flt, sizeof(flt));
    {
        can_err_mask_t em = CAN_ERR_BUSOFF;
        (void)setsockopt(c->fd, SOL_CAN_RAW, CAN_RAW_ERR_FILTER, &em, sizeof(em));
    }
    memset(&addr, 0, sizeof(addr));
    addr.can_family = AF_CAN; addr.can_ifindex = ifr.ifr_ifindex;
    if (bind(c->fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) { (void)close(c->fd); c->fd = -1; return -1; }
    return 0;
}

static int can_send(void *ctx, const dk_pil_frame_t *f)
{
    dk_pil_can_t *c = (dk_pil_can_t *)ctx;
    uint8_t wire[DK_PIL_MAX_FRAME];
    uint8_t seg[64][8];
    uint8_t dlc[64];
    uint16_t n = dk_pil_encode(f, wire, sizeof(wire));
    uint16_t k = dk_pil_can_segment(wire, n, seg, dlc, 64U);
    uint16_t i;
    if (k == 0U) { return -1; }
    for (i = 0U; i < k; i++) {
        struct can_frame cf;
        memset(&cf, 0, sizeof(cf));
        cf.can_id = c->req_id; cf.can_dlc = dlc[i];
        memcpy(cf.data, seg[i], dlc[i]);
        if (write(c->fd, &cf, sizeof(cf)) != (ssize_t)sizeof(cf)) { return -1; }
    }
    return 0;
}

static int can_recv(void *ctx, dk_pil_frame_t *f, uint32_t timeout_ms)
{
    dk_pil_can_t *c = (dk_pil_can_t *)ctx;
    for (;;) {
        struct can_frame cf;
        struct pollfd p;
        int r;
        p.fd = c->fd; p.events = POLLIN; p.revents = 0;
        if (poll(&p, 1, (int)timeout_ms) <= 0) { return 0; }
        if (read(c->fd, &cf, sizeof(cf)) != (ssize_t)sizeof(cf)) { return -1; }
        if ((cf.can_id & CAN_ERR_FLAG) != 0U) {
            if ((cf.can_id & CAN_ERR_BUSOFF) != 0U) { c->busoff = 1; return -1; }
            continue;
        }
        r = dk_pil_reasm_feed(&c->reasm, cf.data, cf.can_dlc);
        if (r == 1) {
            uint16_t j;
            int got = 0;
            dk_pil_rx_init(&c->rx);
            for (j = 0U; j < c->reasm.n; j++) { got |= dk_pil_rx_feed(&c->rx, c->reasm.buf[j], f); }
            if (got != 0) { return 1; }
        }
    }
}

dk_pil_link_t dk_pil_can_link(dk_pil_can_t *c)
{
    dk_pil_link_t l;
    l.ctx = c; l.send = can_send; l.recv = can_recv;
    return l;
}

void dk_pil_can_close(dk_pil_can_t *c) { if (c->fd >= 0) { (void)close(c->fd); c->fd = -1; } }
