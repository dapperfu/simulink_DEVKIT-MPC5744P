/*
 * Purpose: Remove the echo of our own transmissions from a received UART byte stream.
 * Rationale: On the DEVKIT, LINFlexD_1 reaches the PC through the SBC LIN transceiver (J175),
 *            which puts every TXD byte on RXD. An XCP server that reads its own response as a
 *            command answers it without end. Transmitted bytes are queued as the expected echo.
 *            Received bytes that match the queue are held. A held run that completes the queue
 *            is dropped. A mismatch passes the held bytes on and clears the queue, so a link
 *            without echo loses nothing. After a receiver overrun (dk_echo_lost) a mismatch
 *            drops the held bytes instead: the peer's next byte overwrote the echo's tail.
 * Assumptions: The echo of a transmission arrives before any later byte from the peer (XCP
 *              standard mode: the master waits for each response).
 * Constraints: Header only (static inline), so the transport needs no extra build source. Echo
 *              beyond DK_ECHO_MAX bytes is not tracked; that part is fed to the deframer.
 * Reference: Req: HW-07-2, reqs/srs/SRS-002_hardware_capability.sdoc
 */
#ifndef DK_ECHO_H
#define DK_ECHO_H

#include <stdint.h>

#define DK_ECHO_MAX 1024U

typedef struct {
    uint8_t q[DK_ECHO_MAX];
    uint16_t len;       /* expected echo bytes queued */
    uint16_t held;      /* leading bytes of q already received and held back */
    uint8_t lost;       /* the receiver overran since the echo was queued */
} dk_echo_t;

static inline void dk_echo_reset(dk_echo_t *e)
{
    e->len = 0U;
    e->held = 0U;
    e->lost = 0U;
}

/* The receiver dropped bytes (DK_E_OVERFLOW): part of the queued echo may never arrive. */
static inline void dk_echo_lost(dk_echo_t *e)
{
    if (e->len != 0U) { e->lost = 1U; }
}

/* Queue bytes just transmitted as expected echo. */
static inline void dk_echo_sent(dk_echo_t *e, const uint8_t *d, uint16_t n)
{
    uint16_t i;
    for (i = 0U; (i < n) && (e->len < DK_ECHO_MAX); i++) { e->q[e->len++] = d[i]; }
}

/* Filter n received bytes from in into out (room for at least held + n bytes); returns the count. */
static inline uint16_t dk_echo_filter(dk_echo_t *e, const uint8_t *in, uint16_t n, uint8_t *out)
{
    uint16_t o = 0U;
    uint16_t i;
    for (i = 0U; i < n; i++) {
        if ((e->held < e->len) && (in[i] == e->q[e->held])) {
            e->held++;
            if (e->held == e->len) { dk_echo_reset(e); }    /* whole echo seen: drop it */
        } else {
            uint16_t k;
            if (e->lost == 0U) {
                for (k = 0U; k < e->held; k++) { out[o++] = e->q[k]; }   /* not an echo: pass on */
            }
            dk_echo_reset(e);
            out[o++] = in[i];
        }
    }
    return o;
}

#endif
