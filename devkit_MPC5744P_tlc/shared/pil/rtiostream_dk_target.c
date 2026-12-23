/*
 * Purpose: Target rtiostream implementation for Embedded Coder PIL on the MPC5744P over LINFlexD UART
 *          or FlexCAN, built on the shared reliable stream and the dk_hal drivers.
 * Rationale: The PIL transport is a build-time choice from the target settings (PIL-002); the PIL
 *            CAN identifiers and UART instance are claimed in the resource report (PIL-007).
 * Assumptions: STM_0 runs at DK_STM_TICKS_PER_MS (unverified clock, OI-04). Build defines:
 *   DK_PIL_TRANSPORT_CAN (else UART), DK_PIL_CAN_MODULE, DK_PIL_CAN_BITRATE, DK_PIL_CAN_REQ_ID,
 *   DK_PIL_CAN_RSP_ID, DK_PIL_UART_INSTANCE, DK_PIL_BAUD, DK_PIL_IDENTITY (16-byte string),
 *   DK_PIL_IFACE_HASH.
 * Constraints: Static buffers; every wait bounded (DP-010, DP-010-1).
 * Reference: Req: PIL-001, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Verification: PENDING
 */
#include "rtiostream.h"
#include "dk_hal.h"
#include "dk_pil_stream.h"

#include <string.h>

#ifndef DK_PIL_CAN_MODULE
#define DK_PIL_CAN_MODULE 0U
#endif
#ifndef DK_PIL_CAN_BITRATE
#define DK_PIL_CAN_BITRATE 500000U
#endif
#ifndef DK_PIL_CAN_REQ_ID
#define DK_PIL_CAN_REQ_ID 0x7F0U
#endif
#ifndef DK_PIL_CAN_RSP_ID
#define DK_PIL_CAN_RSP_ID 0x7F1U
#endif
#ifndef DK_PIL_UART_INSTANCE
#define DK_PIL_UART_INSTANCE DK_UART_INSTANCE   /* LINFlexD_1, OpenSDA (HW-07-1) */
#endif
#ifndef DK_PIL_BAUD
#define DK_PIL_BAUD 115200U
#endif
#ifndef DK_PIL_IDENTITY
#define DK_PIL_IDENTITY "unset-identity!!"
#endif
#ifndef DK_PIL_IFACE_HASH
#define DK_PIL_IFACE_HASH 0U
#endif
#ifndef DK_STM_TICKS_PER_MS
#define DK_STM_TICKS_PER_MS 50000U
#endif

static dk_pil_stream_t g_stream;
static const uint8_t g_identity[DK_PIL_ID_LEN + 1U] = DK_PIL_IDENTITY;

static uint32_t now_ms(void)
{
    uint32_t c = 0U;
    (void)dk_stm_read(&c);
    return c / DK_STM_TICKS_PER_MS;
}

#ifdef DK_PIL_TRANSPORT_CAN
static dk_pil_reasm_t g_reasm;

static int link_send(void *ctx, const dk_pil_frame_t *f)
{
    static uint8_t wire[DK_PIL_MAX_FRAME];
    static uint8_t seg[(DK_PIL_MAX_FRAME / 7U) + 1U][8];
    static uint8_t dlc[(DK_PIL_MAX_FRAME / 7U) + 1U];
    uint16_t n = dk_pil_encode(f, wire, (uint16_t)sizeof(wire));
    uint16_t k = dk_pil_can_segment(wire, n, seg, dlc, (uint16_t)(sizeof(dlc)));
    uint16_t i;
    (void)ctx;
    for (i = 0U; i < k; i++) {
        uint32_t t0 = now_ms();
        dk_status_t st;
        do {
            st = dk_can_tx(DK_PIL_CAN_MODULE, DK_PIL_CAN_RSP_ID, 0U, dlc[i], seg[i]);
        } while ((st == DK_E_BUSY) && ((now_ms() - t0) < 50U));
        if (st != DK_OK) { return -1; }
    }
    return 0;
}

static int link_recv(void *ctx, dk_pil_frame_t *f, uint32_t timeout_ms)
{
    uint32_t t0 = now_ms();
    (void)ctx;
    do {
        uint8_t d[8];
        uint8_t len = 0U;
        uint8_t fresh = 0U;
        dk_status_t st = dk_can_rx(DK_PIL_CAN_MODULE, DK_PIL_CAN_REQ_ID, 0x7FFU, 0U, d, &len, &fresh);
        if (st == DK_E_BUSOFF) { return -1; }
        if (fresh != 0U) {
            if (dk_pil_reasm_feed(&g_reasm, d, len) == 1) {
                dk_pil_rx_t rx;
                uint16_t j;
                dk_pil_rx_init(&rx);
                for (j = 0U; j < g_reasm.n; j++) {
                    if (dk_pil_rx_feed(&rx, g_reasm.buf[j], f) != 0) { return 1; }
                }
            }
        }
    } while ((now_ms() - t0) < timeout_ms);
    return 0;
}

static dk_status_t link_open(void)
{
    dk_pil_reasm_init(&g_reasm);
    return dk_can_init(DK_PIL_CAN_MODULE, DK_PIL_CAN_BITRATE);
}
#else
static dk_pil_rx_t g_rx;

static int link_send(void *ctx, const dk_pil_frame_t *f)
{
    static uint8_t wire[DK_PIL_MAX_FRAME];
    uint16_t n = dk_pil_encode(f, wire, (uint16_t)sizeof(wire));
    uint16_t off = 0U;
    (void)ctx;
    while (off < n) {
        uint16_t rem = (uint16_t)(n - off);
        uint16_t chunk = (rem > DK_UART_BUF) ? (uint16_t)DK_UART_BUF : rem;
        uint16_t sent = 0U;
        if (dk_uart_tx(DK_PIL_UART_INSTANCE, &wire[off], chunk, &sent) != DK_OK) { return -1; }
        off = (uint16_t)(off + sent);
    }
    return 0;
}

static int link_recv(void *ctx, dk_pil_frame_t *f, uint32_t timeout_ms)
{
    uint32_t t0 = now_ms();
    (void)ctx;
    do {
        uint8_t b = 0U;
        uint16_t got = 0U;
        (void)dk_uart_rx(DK_PIL_UART_INSTANCE, &b, 1U, &got);   /* one byte at a time: no bytes lost after a frame */
        if ((got == 1U) && (dk_pil_rx_feed(&g_rx, b, f) != 0)) { return 1; }
    } while ((now_ms() - t0) < timeout_ms);
    return 0;
}

static dk_status_t link_open(void)
{
    dk_pil_rx_init(&g_rx);
    return dk_uart_init(DK_PIL_UART_INSTANCE, DK_PIL_BAUD, DK_UART_8N1);
}
#endif

int rtIOStreamOpen(int argc, void *argv[])
{
    dk_pil_link_t link;
    (void)argc; (void)argv;
    if ((dk_stm_init() != DK_OK) || (link_open() != DK_OK)) { return RTIOSTREAM_ERROR; }
    link.ctx = NULL; link.send = link_send; link.recv = link_recv;
    dk_pil_stream_init(&g_stream, link, DK_PIL_TIMEOUT_MS_DEFAULT, DK_PIL_RETRIES_DEFAULT);
    g_stream.identity = g_identity;
    g_stream.iface_hash = DK_PIL_IFACE_HASH;
    return 0;
}

int rtIOStreamSend(int streamID, const void *src, size_t size, size_t *sizeSent)
{
    uint32_t sent = 0U;
    dk_pil_err_t e;
    (void)streamID;
    g_stream.aborted = 0U;          /* target never stays aborted: the host decides to reinitialize */
    e = dk_pil_stream_send(&g_stream, (const uint8_t *)src, (uint32_t)size, &sent);
    *sizeSent = sent;
    return (e == DK_PIL_OK) ? RTIOSTREAM_NO_ERROR : RTIOSTREAM_ERROR;
}

int rtIOStreamRecv(int streamID, void *dst, size_t size, size_t *sizeRecvd)
{
    uint32_t got = 0U;
    (void)streamID;
    g_stream.aborted = 0U;
    (void)dk_pil_stream_recv(&g_stream, (uint8_t *)dst, (uint32_t)size, &got, 0U);
    *sizeRecvd = got;
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamClose(int streamID)
{
    (void)streamID;
    return RTIOSTREAM_NO_ERROR;
}
