/*
 * Purpose: Host unit test of the shared PIL protocol over simulated UART and CAN links with
 *          injected loss, corruption, duplication and fragment errors.
 * Rationale: Protocol behavior (identity, exactly-once, bounded retry, abort) is verified here once;
 *            physical PIL evidence (PT-01..PT-04) still needs the board and stays PENDING.
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PT-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "dk_pil_proto.h"
#include <stdio.h>
#include <string.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

/* Stateful algorithm under test: running sum of input bytes. */
static uint32_t g_acc;
static void algo_step(const uint8_t *in, uint16_t n, uint8_t *out, uint16_t *out_len)
{
    uint16_t i;
    for (i = 0U; i < n; i++) { g_acc += in[i]; }
    out[0] = (uint8_t)(g_acc >> 24); out[1] = (uint8_t)(g_acc >> 16); out[2] = (uint8_t)(g_acc >> 8); out[3] = (uint8_t)g_acc;
    *out_len = 4U;
}
static void algo_reset(void) { g_acc = 0U; }
static uint32_t g_ticks;
static uint32_t clk(void) { return g_ticks += 7U; }

typedef struct {
    dk_pil_target_t *t;
    int use_can;
    int drop_rsp;        /* drop the next N responses */
    int corrupt_rsp;     /* corrupt the next N responses */
    int dup_rsp;         /* duplicate the next response */
    int drop_all;
    uint8_t q[4096];
    uint16_t qn;
    dk_pil_rx_t host_rx;
} sim_t;

static void deliver(sim_t *s, const uint8_t *bytes, uint16_t n)
{
    if ((uint32_t)s->qn + n <= sizeof(s->q)) { memcpy(&s->q[s->qn], bytes, n); s->qn = (uint16_t)(s->qn + n); }
}

static int sim_send(void *ctx, const dk_pil_frame_t *f)
{
    sim_t *s = (sim_t *)ctx;
    uint8_t wire[DK_PIL_MAX_FRAME];
    uint16_t n = dk_pil_encode(f, wire, sizeof wire);
    dk_pil_frame_t req, rsp;
    int got = 0;
    if (s->drop_all) { return 0; }
    if (s->use_can) {
        uint8_t can[64][8], dlc[64];
        dk_pil_reasm_t r;
        uint16_t i, nc = dk_pil_can_segment(wire, n, can, dlc, 64U);
        dk_pil_reasm_init(&r);
        for (i = 0U; i < nc; i++) {
            if (dk_pil_reasm_feed(&r, can[i], dlc[i]) == 1) {
                dk_pil_rx_t rx; uint16_t j; dk_pil_rx_init(&rx);
                for (j = 0U; j < r.n; j++) { got |= dk_pil_rx_feed(&rx, r.buf[j], &req); }
            }
        }
    } else {
        dk_pil_rx_t rx; uint16_t j; dk_pil_rx_init(&rx);
        for (j = 0U; j < n; j++) { got |= dk_pil_rx_feed(&rx, wire[j], &req); }
    }
    if (!got) { return 0; }
    dk_pil_target_handle(s->t, &req, &rsp);
    if (s->drop_rsp > 0) { s->drop_rsp--; return 0; }
    n = dk_pil_encode(&rsp, wire, sizeof wire);
    if (s->corrupt_rsp > 0) { s->corrupt_rsp--; wire[n / 2U] ^= 0x40U; }
    deliver(s, (const uint8_t *)"\x00\xA5\x13", 3U);   /* line noise before the frame: resync */
    deliver(s, wire, n);
    if (s->dup_rsp > 0) { s->dup_rsp--; deliver(s, wire, n); }
    return 0;
}

static int sim_recv(void *ctx, dk_pil_frame_t *f, uint32_t timeout_ms)
{
    sim_t *s = (sim_t *)ctx;
    (void)timeout_ms;
    while (s->qn > 0U) {
        uint8_t b = s->q[0];
        memmove(s->q, &s->q[1], --s->qn);
        if (dk_pil_rx_feed(&s->host_rx, b, f)) { return 1; }
    }
    return 0;   /* nothing more: timeout */
}

static uint32_t be32(const uint8_t *p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }

static void run(int use_can)
{
    static dk_pil_target_t t;
    static sim_t s;
    dk_pil_host_t h;
    uint8_t id[DK_PIL_ID_LEN] = "fw-0123456789ab";
    uint8_t bad[DK_PIL_ID_LEN] = "fw-mismatch-0000";
    uint8_t in[DK_PIL_MAX_PAYLOAD], out[DK_PIL_MAX_PAYLOAD];
    uint16_t on;
    uint32_t i, exec_before;
    memset(&t, 0, sizeof t); memset(&s, 0, sizeof s); memset(&h, 0, sizeof h);
    memcpy(t.identity, id, DK_PIL_ID_LEN); t.iface_hash = 0xC0FFEEU;
    t.step = algo_step; t.init = algo_reset; t.reset = algo_reset; t.clock = clk;
    s.t = &t; s.use_can = use_can; dk_pil_rx_init(&s.host_rx);
    h.link.ctx = &s; h.link.send = sim_send; h.link.recv = sim_recv;
    CHECK(dk_pil_host_config(&h, 5U, 3U) != DK_PIL_OK);                 /* below bound */
    CHECK(dk_pil_host_config(&h, DK_PIL_TIMEOUT_MS_DEFAULT, DK_PIL_RETRIES_DEFAULT) == DK_PIL_OK);

    CHECK(dk_pil_host_connect(&h, bad, 0xC0FFEEU) == DK_PIL_E_IDENTITY); /* PT-01 mismatch */
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_E_ABORTED);
    CHECK(dk_pil_host_connect(&h, id, 0xBADU) == DK_PIL_E_IDENTITY);     /* interface mismatch */
    CHECK(dk_pil_host_connect(&h, id, 0xC0FFEEU) == DK_PIL_OK);
    CHECK(dk_pil_host_init(&h) == DK_PIL_OK);

    for (i = 1U; i <= 3U; i++) {
        in[0] = (uint8_t)i; on = sizeof out;
        CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_OK && on == 4U && be32(out) == (i * (i + 1U)) / 2U);
    }
    CHECK(h.target_exec_ticks == 7U);

    /* Lost response: retransmitted step is answered from cache, not executed twice. */
    exec_before = t.executed; s.drop_rsp = 1; in[0] = 4U; on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_OK && be32(out) == 10U);
    CHECK(t.executed == exec_before + 1U && h.retransmissions == 1U);

    /* Corrupted response then duplicated response. */
    s.corrupt_rsp = 1; s.dup_rsp = 1; in[0] = 5U; on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_OK && be32(out) == 15U);
    CHECK(s.host_rx.crc_errors >= 1U);
    in[0] = 6U; on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_OK && be32(out) == 21U); /* stale duplicate ignored */
    CHECK(t.executed == 6U);

    /* Boundary payload sizes. */
    memset(in, 1, sizeof in); on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, DK_PIL_MAX_PAYLOAD - 4U, out, &on) == DK_PIL_OK && be32(out) == 21U + 252U);
    CHECK(dk_pil_host_step(&h, in, DK_PIL_MAX_PAYLOAD - 3U, out, &on) == DK_PIL_E_LEN);
    on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 0U, out, &on) == DK_PIL_OK && be32(out) == 273U);

    /* Disconnect: bounded failure, abort, no further stepping until reinitialized. */
    s.drop_all = 1; exec_before = t.executed; on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_E_TIMEOUT);
    CHECK(h.aborted == 1U && h.last_confirmed == 8U && t.executed == exec_before);
    s.drop_all = 0;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_E_ABORTED);
    CHECK(dk_pil_host_init(&h) == DK_PIL_OK);
    in[0] = 1U; on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_OK && be32(out) == 1U);   /* reset reproduces */
    CHECK(dk_pil_host_reset(&h) == DK_PIL_OK);
    on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_OK && be32(out) == 1U);
    CHECK(dk_pil_host_term(&h) == DK_PIL_OK);
}

static void can_fragments(void)
{
    uint8_t wire[DK_PIL_MAX_FRAME], can[64][8], dlc[64];
    dk_pil_frame_t f;
    dk_pil_reasm_t r;
    uint16_t n, nc, i;
    int res = 0;
    memset(&f, 0, sizeof f);
    f.ver = DK_PIL_VERSION; f.type = DK_PIL_STEP; f.seq = 9U; f.len = DK_PIL_MAX_PAYLOAD;
    n = dk_pil_encode(&f, wire, sizeof wire);
    nc = dk_pil_can_segment(wire, n, can, dlc, 64U);
    CHECK(nc == (uint16_t)((n + 6U) / 7U));
    dk_pil_reasm_init(&r);
    for (i = 0U; i < nc; i++) { res = dk_pil_reasm_feed(&r, can[i], dlc[i]); }
    CHECK(res == 1 && r.n == n && memcmp(r.buf, wire, n) == 0);
    dk_pil_reasm_init(&r);
    CHECK(dk_pil_reasm_feed(&r, can[0], dlc[0]) == 0);
    CHECK(dk_pil_reasm_feed(&r, can[2], dlc[2]) == -1);   /* missing fragment */
    CHECK(dk_pil_reasm_feed(&r, can[0], dlc[0]) == 0);
    CHECK(dk_pil_reasm_feed(&r, can[0], dlc[0]) == -1);   /* duplicate */
    CHECK(dk_pil_reasm_feed(&r, can[1], dlc[1]) == -1);   /* out of order after reset */
    CHECK(r.frag_errors == 3U);
}

int main(void)
{
    run(0);
    run(1);
    can_fragments();
    printf("%s (%d failures)\n", fails ? "FAILED" : "PASSED", fails);
    return fails ? 1 : 0;
}
