/*
 * Purpose: Host rtiostream for Embedded Coder PIL over the shared dk_pil protocol, on SocketCAN
 *   or a serial device.
 * Rationale: Each rtIOStreamSend chunk becomes one confirmed STEP; rtIOStreamRecv polls with an
 *   empty STEP when nothing is buffered. Retransmission of an unconfirmed STEP returns the
 *   target's cached response, so no byte is delivered twice (PIL-006). Transport choice is a
 *   launch argument only, so the model is unchanged (PIL-002).
 * Assumptions: Arguments are "-transport can|uart", "-dev <ifname|tty>", "-baud <n>",
 *   "-req <hex>", "-rsp <hex>", "-timeout <ms>", "-retries <n>", "-identity <16 chars>",
 *   "-iface <n>", as written by devkit_MPC5744P_coder.pil.Communicator.
 * Constraints: Linux host; bounded timeouts and retries from dk_pil_proto.h (PIL-006-2).
 * Reference: Req: PIL-002, PIL-004, PIL-005, PIL-006, PIL-006-1, PIL-006-2, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_rtiostream.h"
#include "dk_pil_host_link.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct {
    int open;
    int is_can;
    dk_pil_serial_t ser;
    dk_pil_can_t can;
    dk_pil_host_t host;
    dk_rtio_ring_t rx;
    uint8_t poll[1];
} g;

static const char *arg(int argc, void *argv[], const char *key, const char *def)
{
    int i;
    for (i = 0; (i + 1) < argc; i++) {
        if (strcmp((const char *)argv[i], key) == 0) { return (const char *)argv[i + 1]; }
    }
    return def;
}

/* One STEP: send in[0..n), queue whatever the target returns. */
static int exchange(const uint8_t *in, uint16_t n)
{
    uint8_t out[DK_RTIO_CHUNK_OUT];
    uint16_t on = (uint16_t)sizeof(out);
    if (dk_pil_host_step(&g.host, in, n, out, &on) != DK_PIL_OK) {
        fprintf(stderr, "devkit_MPC5744P:pil:%s step %u failed (error %d, last confirmed %u)\n",
                g.is_can ? "can" : "uart", (unsigned)g.host.step, (int)g.host.last_error,
                (unsigned)g.host.last_confirmed);
        return RTIOSTREAM_ERROR;
    }
    if (dk_rtio_put(&g.rx, out, on) != on) { return RTIOSTREAM_ERROR; }
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamOpen(int argc, void *argv[])
{
    uint8_t id[DK_PIL_ID_LEN];
    const char *ident = arg(argc, argv, "-identity", "");
    const char *dev = arg(argc, argv, "-dev", "");
    uint32_t timeout = (uint32_t)strtoul(arg(argc, argv, "-timeout", "500"), NULL, 10);
    uint32_t retries = (uint32_t)strtoul(arg(argc, argv, "-retries", "3"), NULL, 10);
    int rc;
    if (g.open) { return RTIOSTREAM_ERROR; }
    memset(&g, 0, sizeof(g));
    g.is_can = (strcmp(arg(argc, argv, "-transport", "uart"), "can") == 0);
    if (g.is_can) {
        rc = dk_pil_can_open(&g.can, dev, (uint32_t)strtoul(arg(argc, argv, "-req", "7F0"), NULL, 16),
                             (uint32_t)strtoul(arg(argc, argv, "-rsp", "7F1"), NULL, 16));
        g.host.link = dk_pil_can_link(&g.can);
    } else {
        rc = dk_pil_serial_open(&g.ser, dev, (uint32_t)strtoul(arg(argc, argv, "-baud", "115200"), NULL, 10));
        g.host.link = dk_pil_serial_link(&g.ser);
    }
    if (rc != 0) { fprintf(stderr, "devkit_MPC5744P:pil:open cannot open %s\n", dev); return RTIOSTREAM_ERROR; }
    memset(id, 0, sizeof(id));
    memcpy(id, ident, (strlen(ident) < DK_PIL_ID_LEN) ? strlen(ident) : DK_PIL_ID_LEN);
    if ((dk_pil_host_config(&g.host, timeout, retries) != DK_PIL_OK) ||
        (dk_pil_host_connect(&g.host, id, (uint32_t)strtoul(arg(argc, argv, "-iface", "0"), NULL, 10)) != DK_PIL_OK) ||
        (dk_pil_host_init(&g.host) != DK_PIL_OK)) {
        fprintf(stderr, "devkit_MPC5744P:pil:identity target did not confirm identity or init (error %d)\n",
                (int)g.host.last_error);
        (void)rtIOStreamClose(0);
        return RTIOSTREAM_ERROR;
    }
    g.open = 1;
    return 0;
}

int rtIOStreamSend(int streamID, const void *src, size_t size, size_t *sizeSent)
{
    const uint8_t *p = (const uint8_t *)src;
    size_t done = 0U;
    *sizeSent = 0U;
    if (!g.open || (streamID != 0)) { return RTIOSTREAM_ERROR; }
    while (done < size) {
        uint16_t n = (uint16_t)(((size - done) < DK_RTIO_CHUNK_IN) ? (size - done) : DK_RTIO_CHUNK_IN);
        if (exchange(&p[done], n) != RTIOSTREAM_NO_ERROR) { return RTIOSTREAM_ERROR; }
        done += n;
    }
    *sizeSent = done;
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamRecv(int streamID, void *dst, size_t size, size_t *sizeRecvd)
{
    *sizeRecvd = 0U;
    if (!g.open || (streamID != 0)) { return RTIOSTREAM_ERROR; }
    if ((g.rx.n == 0U) && (exchange(g.poll, 0U) != RTIOSTREAM_NO_ERROR)) { return RTIOSTREAM_ERROR; }
    *sizeRecvd = dk_rtio_get(&g.rx, (uint8_t *)dst, (uint16_t)((size < 0xFFFFU) ? size : 0xFFFFU));
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamClose(int streamID)
{
    (void)streamID;
    if (g.open) { (void)dk_pil_host_term(&g.host); }
    if (g.is_can) { dk_pil_can_close(&g.can); } else { dk_pil_serial_close(&g.ser); }
    g.open = 0;
    return RTIOSTREAM_NO_ERROR;
}
