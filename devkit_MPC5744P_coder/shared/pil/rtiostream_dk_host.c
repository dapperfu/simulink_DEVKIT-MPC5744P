/*
 * Purpose: Host rtiostream implementation for Embedded Coder PIL over UART or SocketCAN.
 * Rationale: The transport is chosen by open arguments from the target settings, so the PIL link is
 *            selected independently of the block implementation (PIL-002). The identity check runs
 *            inside rtIOStreamOpen, before any PIL command (PIL-006).
 * Assumptions: Linux host. Arguments are "-name value" pairs:
 *   -transport uart|can  -device /dev/ttyACM0 -baud 115200
 *   -if can0 -req 7F0 -rsp 7F1   -identity <32 hex chars> -iface <hex>
 *   -timeout <ms> -retries <n>
 * Constraints: One stream at a time (stream ID 0). Timeout and retries are checked against the
 *              documented bounds (PIL-006-2).
 * Reference: Req: PIL-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006-2, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "rtiostream.h"
#include "dk_pil_host_link.h"
#include "dk_pil_stream.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static dk_pil_serial_t g_serial;
static dk_pil_can_t g_can;
static dk_pil_stream_t g_stream;
static int g_open;
static int g_is_can;

static const char *arg(int argc, void *argv[], const char *name, const char *dflt)
{
    int i;
    for (i = 0; (i + 1) < argc; i++) {
        if (strcmp((const char *)argv[i], name) == 0) { return (const char *)argv[i + 1]; }
    }
    return dflt;
}

static int parse_hex_id(const char *s, uint8_t id[DK_PIL_ID_LEN])
{
    unsigned i;
    if (strlen(s) != (2U * DK_PIL_ID_LEN)) { return -1; }
    for (i = 0U; i < DK_PIL_ID_LEN; i++) {
        char b[3] = { s[2U * i], s[(2U * i) + 1U], '\0' };
        id[i] = (uint8_t)strtoul(b, NULL, 16);
    }
    return 0;
}

int rtIOStreamOpen(int argc, void *argv[])
{
    const char *transport = arg(argc, argv, "-transport", "uart");
    unsigned long timeout = strtoul(arg(argc, argv, "-timeout", "500"), NULL, 10);
    unsigned long retries = strtoul(arg(argc, argv, "-retries", "3"), NULL, 10);
    uint8_t id[DK_PIL_ID_LEN];
    uint32_t iface = (uint32_t)strtoul(arg(argc, argv, "-iface", "0"), NULL, 16);
    dk_pil_link_t link;
    if (g_open) { return RTIOSTREAM_ERROR; }
    if ((timeout < DK_PIL_TIMEOUT_MS_MIN) || (timeout > DK_PIL_TIMEOUT_MS_MAX) || (retries > DK_PIL_RETRIES_MAX)) {
        fprintf(stderr, "devkit_MPC5744P:pil:protocol: timeout %lu ms or retries %lu out of bounds\n", timeout, retries);
        return RTIOSTREAM_ERROR;
    }
    if (parse_hex_id(arg(argc, argv, "-identity", ""), id) != 0) {
        fprintf(stderr, "devkit_MPC5744P:pil:identity: -identity must be %u hex bytes\n", (unsigned)DK_PIL_ID_LEN);
        return RTIOSTREAM_ERROR;
    }
    if (strcmp(transport, "can") == 0) {
        uint32_t req = (uint32_t)strtoul(arg(argc, argv, "-req", "7F0"), NULL, 16);
        uint32_t rsp = (uint32_t)strtoul(arg(argc, argv, "-rsp", "7F1"), NULL, 16);
        if (dk_pil_can_open(&g_can, arg(argc, argv, "-if", "can0"), req, rsp) != 0) { return RTIOSTREAM_ERROR; }
        link = dk_pil_can_link(&g_can);
        g_is_can = 1;
    } else if (strcmp(transport, "uart") == 0) {
        uint32_t baud = (uint32_t)strtoul(arg(argc, argv, "-baud", "115200"), NULL, 10);
        if (dk_pil_serial_open(&g_serial, arg(argc, argv, "-device", "/dev/ttyACM0"), baud) != 0) { return RTIOSTREAM_ERROR; }
        link = dk_pil_serial_link(&g_serial);
        g_is_can = 0;
    } else {
        return RTIOSTREAM_ERROR;
    }
    dk_pil_stream_init(&g_stream, link, (uint32_t)timeout, (uint32_t)retries);
    if (dk_pil_stream_hello(&g_stream, id, iface) != DK_PIL_OK) {
        fprintf(stderr, "devkit_MPC5744P:pil:identity: target firmware identity or interface does not match\n");
        if (g_is_can) { dk_pil_can_close(&g_can); } else { dk_pil_serial_close(&g_serial); }
        return RTIOSTREAM_ERROR;
    }
    g_open = 1;
    return 0;
}

int rtIOStreamSend(int streamID, const void *src, size_t size, size_t *sizeSent)
{
    uint32_t sent = 0U;
    dk_pil_err_t e;
    *sizeSent = 0U;
    if ((streamID != 0) || !g_open) { return RTIOSTREAM_ERROR; }
    e = dk_pil_stream_send(&g_stream, (const uint8_t *)src, (uint32_t)size, &sent);
    *sizeSent = sent;
    if (e != DK_PIL_OK) {
        fprintf(stderr, "devkit_MPC5744P:pil:aborted: send failed after %u retransmissions; reinitialize the PIL run\n",
                (unsigned)g_stream.retransmissions);
        return RTIOSTREAM_ERROR;
    }
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamRecv(int streamID, void *dst, size_t size, size_t *sizeRecvd)
{
    uint32_t got = 0U;
    *sizeRecvd = 0U;
    if ((streamID != 0) || !g_open) { return RTIOSTREAM_ERROR; }
    /* Short poll: rtiostream callers loop on zero-length reads, so recv must not block for the full timeout. */
    if (dk_pil_stream_recv(&g_stream, (uint8_t *)dst, (uint32_t)size, &got, 10U) != DK_PIL_OK) {
        return RTIOSTREAM_ERROR;
    }
    *sizeRecvd = got;
    return RTIOSTREAM_NO_ERROR;
}

int rtIOStreamClose(int streamID)
{
    if ((streamID != 0) || !g_open) { return RTIOSTREAM_ERROR; }
    if (g_is_can) { dk_pil_can_close(&g_can); } else { dk_pil_serial_close(&g_serial); }
    g_open = 0;
    return RTIOSTREAM_NO_ERROR;
}
