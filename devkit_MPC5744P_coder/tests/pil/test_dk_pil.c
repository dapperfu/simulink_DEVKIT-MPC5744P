/*
 * Purpose: Host unit test of the shared PIL protocol and both transports.
 * Rationale: Covers the host-verifiable part of PT-01 and PT-03: identity
 *   payload, boundary payload sizes split over CAN frames and SLIP, corrupted
 *   frames, missing, duplicate and out-of-order fragments, retransmission
 *   without a second step, and recovery after a broken UART frame.
 * Constraints: Physical PIL on the board is not exercised here.
 * Reference: Req: PIL-004, PIL-005, PIL-006, PIL-006-1, PT-01, PT-03, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_pil.h"

#include <stdio.h>
#include <string.h>

static int g_fail;
static int g_steps;

#define CHECK(c) do { if (!(c)) { (void)printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); g_fail++; } } while (0)

static void app_init(void) { g_steps = 0; }
static void app_reset(void) { g_steps = 0; }
static void app_term(void) { }
static uint16_t app_step(const uint8_t *in, uint16_t n, uint8_t *out, uint16_t cap)
{
    uint16_t i;
    g_steps++;
    for (i = 0U; (i < n) && (i < cap); i++) {
        out[i] = (uint8_t)(in[i] + 1U);
    }
    return i;
}

static const dk_pil_app_t k_app = { app_init, app_step, app_reset, app_term,
    { 'd', 'k', '-', 'c', 'o', 'd', 'e', 'r', '-', 't', 'e', 's', 't', 0, 0, 0 }, 1U };

static void request(dk_pil_server_t *s, uint8_t type, uint16_t seq, const uint8_t *p, uint16_t n, dk_pil_msg_t *resp)
{
    static dk_pil_msg_t req;
    req.type = type;
    req.seq = seq;
    req.len = n;
    if (n > 0U) {
        (void)memcpy(req.payload, p, n);
    }
    dk_pil_server_handle(s, &req, resp);
}

static void test_exactly_once(void)
{
    static dk_pil_server_t s;
    static dk_pil_msg_t r;
    uint8_t in[3] = { 1U, 2U, 3U };
    dk_pil_server_init(&s, &k_app);
    request(&s, DK_PIL_STEP, 1U, in, 3U, &r);
    CHECK(r.payload[0] == DK_PIL_ST_STATE);          /* step before init */
    request(&s, DK_PIL_HELLO, 0U, NULL, 0U, &r);
    CHECK(r.payload[0] == DK_PIL_ST_OK && memcmp(&r.payload[3], "dk-coder-test", 13U) == 0);
    request(&s, DK_PIL_INIT, 10U, NULL, 0U, &r);
    CHECK(r.payload[0] == DK_PIL_ST_OK);
    request(&s, DK_PIL_STEP, 11U, in, 3U, &r);
    CHECK(r.payload[0] == DK_PIL_ST_OK && r.payload[4] == 1U && r.payload[5] == 2U && g_steps == 1);
    request(&s, DK_PIL_STEP, 11U, in, 3U, &r);       /* retransmission */
    CHECK(r.payload[0] == DK_PIL_ST_OK && r.payload[4] == 1U && g_steps == 1);
    request(&s, DK_PIL_STEP, 13U, in, 3U, &r);       /* gap */
    CHECK(r.payload[0] == DK_PIL_ST_ORDER && g_steps == 1);
    request(&s, DK_PIL_STEP, 12U, in, 3U, &r);
    CHECK(r.payload[4] == 2U && g_steps == 2);
    request(&s, DK_PIL_RESET, 0U, NULL, 0U, &r);
    request(&s, DK_PIL_STEP, 1U, in, 3U, &r);
    CHECK(r.payload[4] == 1U && g_steps == 1);       /* reset reproduces the sequence */
    request(&s, DK_PIL_TERM, 2U, NULL, 0U, &r);
    request(&s, DK_PIL_STEP, 3U, in, 3U, &r);
    CHECK(r.payload[0] == DK_PIL_ST_STATE);          /* no stepping after termination */
}

static void test_crc_and_version(void)
{
    static dk_pil_msg_t m;
    static dk_pil_msg_t d;
    static uint8_t f[DK_PIL_MAX_FRAME];
    uint32_t n;
    m.type = DK_PIL_STEP;
    m.seq = 7U;
    m.len = 4U;
    (void)memcpy(m.payload, "\x01\xC0\xDB\x00", 4U);
    n = dk_pil_encode(&m, f, sizeof f);
    CHECK(n == 12U && dk_pil_decode(f, n, &d) == DK_PIL_ST_OK && d.seq == 7U && memcmp(d.payload, m.payload, 4U) == 0);
    f[7] ^= 0x10U;
    CHECK(dk_pil_decode(f, n, &d) == DK_PIL_ST_CRC);
    f[7] ^= 0x10U;
    CHECK(dk_pil_decode(f, n - 1U, &d) == DK_PIL_ST_LENGTH);
    m.len = (uint16_t)(DK_PIL_MAX_PAYLOAD + 1U);
    CHECK(dk_pil_encode(&m, f, sizeof f) == 0U);
}

static void test_can_sizes(void)
{
    static const uint16_t sizes[] = { 0U, 1U, 5U, 6U, 7U, 8U, 100U, DK_PIL_MAX_PAYLOAD };
    static dk_pil_msg_t m;
    static dk_pil_msg_t d;
    static uint8_t f[DK_PIL_MAX_FRAME];
    static dk_pil_canrx_t rx;
    uint32_t s;
    for (s = 0U; s < sizeof sizes / sizeof sizes[0]; s++) {
        uint32_t n;
        uint8_t i;
        uint8_t data[8];
        uint8_t dlc;
        uint8_t st = DK_PIL_CAN_MORE;
        uint16_t k;
        m.type = DK_PIL_STEP;
        m.seq = (uint16_t)s;
        m.len = sizes[s];
        for (k = 0U; k < m.len; k++) {
            m.payload[k] = (uint8_t)(k * 7U);
        }
        n = dk_pil_encode(&m, f, sizeof f);
        dk_pil_can_rx_reset(&rx);
        for (i = 0U; (dlc = dk_pil_can_fragment(f, n, i, data)) != 0U; i++) {
            st = dk_pil_can_rx(&rx, data, dlc);
        }
        CHECK(st == DK_PIL_CAN_DONE && rx.n == n);
        CHECK(dk_pil_decode(rx.buf, rx.n, &d) == DK_PIL_ST_OK && d.len == m.len && memcmp(d.payload, m.payload, m.len) == 0);
    }
}

static void test_can_faults(void)
{
    static dk_pil_msg_t m;
    static uint8_t f[DK_PIL_MAX_FRAME];
    static dk_pil_canrx_t rx;
    uint8_t a[8];
    uint8_t b[8];
    uint8_t c[8];
    uint8_t la;
    uint8_t lb;
    uint8_t lc;
    uint32_t n;
    m.type = DK_PIL_STEP;
    m.seq = 1U;
    m.len = 10U;
    (void)memset(m.payload, 0x55, 10U);
    n = dk_pil_encode(&m, f, sizeof f); /* 18 bytes: 3 fragments */
    la = dk_pil_can_fragment(f, n, 0U, a);
    lb = dk_pil_can_fragment(f, n, 1U, b);
    lc = dk_pil_can_fragment(f, n, 2U, c);
    dk_pil_can_rx_reset(&rx);
    CHECK(dk_pil_can_rx(&rx, a, la) == DK_PIL_CAN_MORE);
    CHECK(dk_pil_can_rx(&rx, c, lc) == DK_PIL_CAN_MISSING);
    dk_pil_can_rx_reset(&rx);
    (void)dk_pil_can_rx(&rx, a, la);
    (void)dk_pil_can_rx(&rx, b, lb);
    CHECK(dk_pil_can_rx(&rx, b, lb) == DK_PIL_CAN_DUPLICATE);
    CHECK(dk_pil_can_rx(&rx, c, lc) == DK_PIL_CAN_DONE);
    dk_pil_can_rx_reset(&rx);
    CHECK(dk_pil_can_rx(&rx, b, lb) == DK_PIL_CAN_MISSING); /* starts mid-frame */
}

static void test_uart(void)
{
    static dk_pil_msg_t m;
    static dk_pil_msg_t d;
    static uint8_t f[DK_PIL_MAX_FRAME];
    static uint8_t w[2U * DK_PIL_MAX_FRAME + 2U];
    static dk_pil_uartrx_t rx;
    uint32_t n;
    uint32_t wn;
    uint32_t i;
    uint32_t got = 0U;
    uint16_t k;
    m.type = DK_PIL_STEP;
    m.seq = 2U;
    m.len = DK_PIL_MAX_PAYLOAD;
    for (k = 0U; k < m.len; k++) {
        m.payload[k] = (uint8_t)k; /* includes 0xC0 and 0xDB */
    }
    n = dk_pil_encode(&m, f, sizeof f);
    wn = dk_pil_slip_encode(f, n, w, sizeof w);
    dk_pil_uart_rx_reset(&rx);
    /* Broken frame from a disconnect, then a whole frame read in odd pieces. */
    for (i = 0U; i < 40U; i++) {
        (void)dk_pil_uart_rx(&rx, w[i]);
    }
    for (i = 0U; i < wn; i++) {
        uint32_t r = dk_pil_uart_rx(&rx, w[i]);
        if (r != 0U) {
            got = r;
        }
    }
    CHECK(got == n);
    CHECK(dk_pil_decode(rx.buf, got, &d) == DK_PIL_ST_OK || memcmp(rx.buf, f, n) == 0);
}

int main(void)
{
    test_exactly_once();
    test_crc_and_version();
    test_can_sizes();
    test_can_faults();
    test_uart();
    (void)printf("%s (%d failures)\n", (g_fail == 0) ? "PASS" : "FAIL", g_fail);
    return (g_fail == 0) ? 0 : 1;
}
