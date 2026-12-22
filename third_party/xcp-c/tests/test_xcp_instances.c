/* test_xcp_instances.c - two XCP servers in one image stay independent.
 *
 * A CAN server (8-byte packets) and a stream server (framed, larger packets)
 * each get CONNECT, GET_ID and DISCONNECT; responses must carry each server's
 * own sizes and station ID, and one server's session must not touch the other.
 * Usage: make -C third_party/xcp-c/tests check
 */
#include <stdio.h>
#include <string.h>
#include "xcp.h"

static int failures;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); failures++; } } while (0)

typedef struct { uint8_t last[256]; uint16_t len; uint32_t id; unsigned n; } sink_t;

static int can_tx(void *ctx, uint32_t id, const uint8_t *data, uint8_t dlc)
{
    sink_t *k = (sink_t *)ctx;
    memcpy(k->last, data, dlc);
    k->len = dlc;
    k->id = id;
    k->n++;
    return 0;
}

static int stream_tx(void *ctx, uint8_t *pkt, uint16_t len)
{
    sink_t *k = (sink_t *)ctx;
    memcpy(k->last, pkt, len);
    k->len = len;
    k->n++;
    return 0;
}

static xcp_server_t can_srv, sxi_srv;
static xcp_can_t can_link;

int main(void)
{
    sink_t ks = {{0}, 0, 0, 0}, kc = {{0}, 0, 0, 0};
    const uint8_t connect[2] = { 0xFF, 0x00 };
    const uint8_t get_id[2] = { 0xFA, 0x01 };
    const uint8_t disconnect[1] = { 0xFE };
    uint8_t frame[4 + 2];
    xcp_deframer_t rx;

    CHECK(xcp_server_init(&sxi_srv, stream_tx, &ks, 9u, 7u, "x") == -1);       /* DTO below 8 */
    CHECK(xcp_server_init(&sxi_srv, stream_tx, &ks, 64u, 128u, "dk_sxi") == 0);
    CHECK(xcp_can_attach(&can_link, &can_srv, can_tx, &kc, 0x7E1u, "dk_can") == 0);

    xcp_can_frame_rx(&can_link, connect, 2);
    CHECK(kc.n == 1 && kc.id == 0x7E1u && kc.last[0] == 0xFF);
    CHECK(kc.last[3] == 8u);                                    /* MAX_CTO */
    CHECK(xcp_server_is_connected(&can_srv) && !xcp_server_is_connected(&sxi_srv));

    /* Stream server receives CONNECT through a deframer bound to it. */
    memset(&rx, 0, sizeof rx);
    rx.srv = &sxi_srv;
    frame[0] = 2; frame[1] = 0; frame[2] = 0; frame[3] = 0;
    frame[4] = connect[0]; frame[5] = connect[1];
    xcp_deframer_feed(&rx, frame, sizeof frame);
    CHECK(ks.n == 1 && ks.last[0] == 0xFF && ks.last[3] == 64u);
    CHECK((uint16_t)(ks.last[4] | (ks.last[5] << 8)) == 128u || (uint16_t)(ks.last[5] | (ks.last[4] << 8)) == 128u);
    CHECK(kc.n == 1);                                           /* CAN side untouched */

    xcp_server_command(&sxi_srv, get_id, 2);
    CHECK(ks.last[0] == 0xFF && ks.last[4] == 6u);              /* strlen("dk_sxi") */
    xcp_server_command(&can_srv, get_id, 2);
    CHECK(kc.last[0] == 0xFF && kc.last[4] == 6u);

    xcp_server_command(&can_srv, disconnect, 1);
    CHECK(!xcp_server_is_connected(&can_srv) && xcp_server_is_connected(&sxi_srv));

    /* Single-server API still works and is separate from both instances. */
    xcp_init(stream_tx, &ks);
    xcp_command(connect, 2);
    CHECK(xcp_is_connected() && xcp_server_is_connected(&sxi_srv) && !xcp_server_is_connected(&can_srv));

    printf("%s (%d failures)\n", failures ? "FAILED" : "PASSED", failures);
    return failures ? 1 : 0;
}
