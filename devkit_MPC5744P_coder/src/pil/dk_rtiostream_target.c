/*
 * Purpose: Target rtiostream for Embedded Coder PIL over the shared dk_pil protocol.
 * Rationale: The target answers each host STEP by queueing the request bytes for
 *   rtIOStreamRecv and returning up to one chunk of bytes queued by rtIOStreamSend. The shared
 *   dk_pil_target_handle caches the last response, so a retransmitted STEP is answered again
 *   without moving bytes twice (PIL-006). HELLO carries the firmware identity (PIL-006).
 * Constraints: Polled, no heap, bounded queues (DK_RTIO_QUEUE); Send blocks while serving the
 *   link until the host has drained enough of the queue.
 * Reference: Req: PIL-003, PIL-004, PIL-005, PIL-006, PIL-006-1, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_rtiostream.h"
#include "dk_rtiostream_target.h"
#include <string.h>

static dk_rtio_port_t g_port;
static dk_pil_target_t g_t;
static dk_pil_rx_t g_rx;
static dk_pil_reasm_t g_reasm;
static dk_rtio_ring_t g_in;
static dk_rtio_ring_t g_out;
static int g_open;

static void on_step(const uint8_t *in, uint16_t in_len, uint8_t *out, uint16_t *out_len)
{
    (void)dk_rtio_put(&g_in, in, in_len);  /* host sends only while Recv has room: bounded */
    *out_len = dk_rtio_get(&g_out, out, (uint16_t)((*out_len < DK_RTIO_CHUNK_OUT) ? *out_len : DK_RTIO_CHUNK_OUT));
}

static void on_ctl(void) { }

static void respond(const dk_pil_frame_t *req)
{
    static dk_pil_frame_t rsp;
    static uint8_t wire[DK_PIL_MAX_FRAME];
    uint16_t n;
    dk_pil_target_handle(&g_t, req, &rsp);
    n = dk_pil_encode(&rsp, wire, (uint16_t)sizeof(wire));
    if (g_port.is_can) {
        static uint8_t can[(DK_PIL_MAX_FRAME / 7U) + 2U][8];
        static uint8_t dlc[(DK_PIL_MAX_FRAME / 7U) + 2U];
        uint16_t k;
        uint16_t m = dk_pil_can_segment(wire, n, can, dlc, (uint16_t)((DK_PIL_MAX_FRAME / 7U) + 2U));
        for (k = 0U; k < m; k++) { g_port.can_write(can[k], dlc[k]); }
    } else {
        g_port.write(wire, n);
    }
}

void dk_rtio_target_bind(const dk_rtio_port_t *port)
{
    g_port = *port;
}

void dk_rtio_target_service(void)
{
    static dk_pil_frame_t req;
    if (g_port.is_can) {
        uint8_t data[8];
        uint8_t dlc;
        while (g_port.can_read(data, &dlc) == 1) {
            int r = dk_pil_reasm_feed(&g_reasm, data, dlc);
            if (r == 1) {
                dk_pil_rx_t one;
                uint16_t i;
                dk_pil_rx_init(&one);
                for (i = 0U; i < g_reasm.n; i++) {
                    if (dk_pil_rx_feed(&one, g_reasm.buf[i], &req) == 1) { respond(&req); }
                }
                dk_pil_reasm_init(&g_reasm);
            }
        }
    } else {
        uint8_t buf[32];
        uint16_t n;
        uint16_t i;
        while ((n = g_port.read(buf, (uint16_t)sizeof(buf))) > 0U) {
            for (i = 0U; i < n; i++) {
                if (dk_pil_rx_feed(&g_rx, buf[i], &req) == 1) { respond(&req); }
            }
        }
    }
}

int rtIOStreamOpen(int argc, void *argv[])
{
    (void)argc;
    (void)argv;
    if ((g_port.clock == NULL) || (g_port.is_can ? (g_port.can_read == NULL) : (g_port.read == NULL))) {
        return RTIOSTREAM_ERROR;
    }
    memset(&g_t, 0, sizeof(g_t));
    memcpy(g_t.identity, g_port.identity, DK_PIL_ID_LEN);
    g_t.iface_hash = g_port.iface_hash;
    g_t.step = on_step;
    g_t.init = on_ctl;
    g_t.reset = on_ctl;
    g_t.term = on_ctl;
    g_t.clock = g_port.clock;
    dk_pil_rx_init(&g_rx);
    dk_pil_reasm_init(&g_reasm);
    memset(&g_in, 0, sizeof(g_in));
    memset(&g_out, 0, sizeof(g_out));
    g_open = 1;
    return 0;
}

int rtIOStreamSend(int streamID, const void *src, size_t size, size_t *sizeSent)
{
    const uint8_t *p = (const uint8_t *)src;
    size_t done = 0U;
    if ((g_open == 0) || (streamID != 0)) { *sizeSent = 0U; return RTIOSTREAM_ERROR; }
    while (done < size) {
        uint16_t room = (uint16_t)(DK_RTIO_QUEUE - g_out.n);
        uint16_t n = (uint16_t)(((size - done) < room) ? (size - done) : room);
        done += dk_rtio_put(&g_out, &p[done], n);
        if (done < size) { dk_rtio_target_service(); }
    }
    *sizeSent = done;
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamRecv(int streamID, void *dst, size_t size, size_t *sizeRecvd)
{
    if ((g_open == 0) || (streamID != 0)) { *sizeRecvd = 0U; return RTIOSTREAM_ERROR; }
    if (g_in.n == 0U) { dk_rtio_target_service(); }
    *sizeRecvd = dk_rtio_get(&g_in, (uint8_t *)dst, (uint16_t)((size < 0xFFFFU) ? size : 0xFFFFU));
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamClose(int streamID)
{
    (void)streamID;
    g_open = 0;
    return RTIOSTREAM_NO_ERROR;
}
