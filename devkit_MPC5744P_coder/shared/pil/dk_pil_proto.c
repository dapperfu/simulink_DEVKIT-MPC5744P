/*
 * Purpose: Implementation of the shared PIL protocol (framing, CAN segmentation, target server,
 *          host client with bounded retry and exactly-once stepping).
 * Rationale: A retransmitted STEP carries the same step number; the target answers it from its
 *            cached response instead of executing again, so an ambiguous response never advances
 *            state twice. The host aborts after bounded retries and refuses further steps until
 *            it is explicitly reinitialized.
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "dk_pil_proto.h"

#include <string.h>

static void put16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }
static void put32(uint8_t *p, uint32_t v) { put16(p, (uint16_t)(v >> 16)); put16(&p[2], (uint16_t)v); }
static uint16_t get16(const uint8_t *p) { return (uint16_t)(((uint16_t)p[0] << 8) | p[1]); }
static uint32_t get32(const uint8_t *p) { return ((uint32_t)get16(p) << 16) | get16(&p[2]); }

uint16_t dk_pil_crc16(const uint8_t *d, uint32_t n)
{
    uint16_t crc = 0xFFFFU;
    uint32_t i;
    uint8_t b;
    for (i = 0U; i < n; i++) {
        crc ^= (uint16_t)((uint16_t)d[i] << 8);
        for (b = 0U; b < 8U; b++) {
            crc = ((crc & 0x8000U) != 0U) ? (uint16_t)((uint16_t)(crc << 1) ^ 0x1021U) : (uint16_t)(crc << 1);
        }
    }
    return crc;
}

uint16_t dk_pil_encode(const dk_pil_frame_t *f, uint8_t *out, uint16_t cap)
{
    uint16_t n = (uint16_t)(f->len + DK_PIL_OVERHEAD);
    if ((f->len > DK_PIL_MAX_PAYLOAD) || (cap < n)) { return 0U; }
    out[0] = 0xA5U; out[1] = 0x5AU; out[2] = f->ver; out[3] = f->type;
    put16(&out[4], f->seq); put16(&out[6], f->len);
    (void)memcpy(&out[8], f->payload, f->len);
    put16(&out[8U + f->len], dk_pil_crc16(&out[2], 6U + (uint32_t)f->len));
    return n;
}

void dk_pil_rx_init(dk_pil_rx_t *rx) { (void)memset(rx, 0, sizeof(*rx)); }

int dk_pil_rx_feed(dk_pil_rx_t *rx, uint8_t byte, dk_pil_frame_t *f)
{
    if ((rx->n == 0U) && (byte != 0xA5U)) { return 0; }
    if ((rx->n == 1U) && (byte != 0x5AU)) { rx->n = (byte == 0xA5U) ? 1U : 0U; return 0; }
    rx->buf[rx->n++] = byte;
    if (rx->n == 8U) {
        uint16_t len = get16(&rx->buf[6]);
        if (len > DK_PIL_MAX_PAYLOAD) { rx->len_errors++; rx->n = 0U; return 0; }
        rx->need = (uint16_t)(len + DK_PIL_OVERHEAD);
    }
    if ((rx->n >= 8U) && (rx->n == rx->need)) {
        uint16_t len = get16(&rx->buf[6]);
        uint16_t crc = get16(&rx->buf[8U + len]);
        rx->n = 0U;
        if (crc != dk_pil_crc16(&rx->buf[2], 6U + (uint32_t)len)) { rx->crc_errors++; return 0; }
        f->ver = rx->buf[2]; f->type = rx->buf[3]; f->seq = get16(&rx->buf[4]); f->len = len;
        (void)memcpy(f->payload, &rx->buf[8], len);
        return 1;
    }
    return 0;
}

uint16_t dk_pil_can_segment(const uint8_t *frame, uint16_t n, uint8_t can[][8], uint8_t can_dlc[], uint16_t max_can)
{
    uint16_t count = 0U;
    uint16_t off = 0U;
    while ((off < n) && (count < max_can) && (count < 128U)) {
        uint16_t rem = (uint16_t)(n - off);
        uint16_t chunk = (rem > 7U) ? 7U : rem;
        uint8_t last = (uint8_t)((off + chunk) >= n);
        can[count][0] = (uint8_t)((count & 0x7FU) | ((last != 0U) ? 0x80U : 0U));
        (void)memcpy(&can[count][1], &frame[off], chunk);
        can_dlc[count] = (uint8_t)(chunk + 1U);
        off = (uint16_t)(off + chunk);
        count++;
    }
    return (off == n) ? count : 0U;
}

void dk_pil_reasm_init(dk_pil_reasm_t *r) { (void)memset(r, 0, sizeof(*r)); }

int dk_pil_reasm_feed(dk_pil_reasm_t *r, const uint8_t *can, uint8_t dlc)
{
    uint8_t idx;
    uint8_t chunk;
    if ((dlc < 2U) || (dlc > 8U)) { r->frag_errors++; r->n = 0U; r->next = 0U; return -1; }
    idx = (uint8_t)(can[0] & 0x7FU);
    chunk = (uint8_t)(dlc - 1U);
    if ((idx != r->next) || (((uint32_t)r->n + chunk) > DK_PIL_MAX_FRAME)) {
        r->frag_errors++; r->n = 0U; r->next = 0U;
        return -1;
    }
    (void)memcpy(&r->buf[r->n], &can[1], chunk);
    r->n = (uint16_t)(r->n + chunk);
    r->next++;
    if ((can[0] & 0x80U) != 0U) { r->next = 0U; return 1; }
    return 0;
}

static void reply(dk_pil_frame_t *rsp, const dk_pil_frame_t *req, uint8_t type, uint16_t len)
{
    rsp->ver = DK_PIL_VERSION; rsp->type = type; rsp->seq = req->seq; rsp->len = len;
}

static void nack(dk_pil_frame_t *rsp, const dk_pil_frame_t *req, dk_pil_err_t e)
{
    reply(rsp, req, (uint8_t)DK_PIL_NACK, 1U);
    rsp->payload[0] = (uint8_t)e;
}

void dk_pil_target_handle(dk_pil_target_t *t, const dk_pil_frame_t *req, dk_pil_frame_t *rsp)
{
    if (req->ver != DK_PIL_VERSION) { nack(rsp, req, DK_PIL_E_VERSION); return; }
    switch (req->type) {
    case DK_PIL_HELLO:
        reply(rsp, req, (uint8_t)DK_PIL_HELLO_RSP, (uint16_t)(1U + DK_PIL_ID_LEN + 4U));
        rsp->payload[0] = DK_PIL_VERSION;
        (void)memcpy(&rsp->payload[1], t->identity, DK_PIL_ID_LEN);
        put32(&rsp->payload[1U + DK_PIL_ID_LEN], t->iface_hash);
        break;
    case DK_PIL_INIT:
    case DK_PIL_RESET:
        if ((req->type == (uint8_t)DK_PIL_INIT) && (t->init != NULL)) { t->init(); }
        if ((req->type == (uint8_t)DK_PIL_RESET) && (t->reset != NULL)) { t->reset(); }
        t->initialized = 1U; t->last_step = 0U; t->have_cached = 0U;
        reply(rsp, req, (uint8_t)DK_PIL_ACK, 0U);
        break;
    case DK_PIL_TERM:
        if ((t->initialized != 0U) && (t->term != NULL)) { t->term(); }
        t->initialized = 0U; t->have_cached = 0U;
        reply(rsp, req, (uint8_t)DK_PIL_ACK, 0U);
        break;
    case DK_PIL_STEP: {
        uint32_t n;
        if ((t->initialized == 0U) || (req->len < 4U)) { nack(rsp, req, DK_PIL_E_STATE); break; }
        n = get32(req->payload);
        if ((n == t->last_step) && (t->have_cached != 0U)) {
            *rsp = t->cached;          /* retransmission: answer again, do not execute */
            rsp->seq = req->seq;
        } else if (n == (t->last_step + 1U)) {
            uint16_t out_len = (uint16_t)(DK_PIL_MAX_PAYLOAD - 8U);
            uint32_t t0 = (t->clock != NULL) ? t->clock() : 0U;
            t->step(&req->payload[4], (uint16_t)(req->len - 4U), &rsp->payload[8], &out_len);
            put32(&rsp->payload[4], (t->clock != NULL) ? (t->clock() - t0) : 0U);
            put32(rsp->payload, n);
            reply(rsp, req, (uint8_t)DK_PIL_STEP_RSP, (uint16_t)(out_len + 8U));
            t->last_step = n; t->executed++;
            t->cached = *rsp; t->have_cached = 1U;
        } else {
            nack(rsp, req, DK_PIL_E_SEQ);
        }
        break;
    }
    default:
        nack(rsp, req, DK_PIL_E_STATE);
        break;
    }
}

dk_pil_err_t dk_pil_host_config(dk_pil_host_t *h, uint32_t timeout_ms, uint32_t retries)
{
    if ((timeout_ms < DK_PIL_TIMEOUT_MS_MIN) || (timeout_ms > DK_PIL_TIMEOUT_MS_MAX) || (retries > DK_PIL_RETRIES_MAX)) {
        return DK_PIL_E_STATE;
    }
    h->timeout_ms = timeout_ms; h->retries = retries;
    return DK_PIL_OK;
}

/* One request with bounded retransmission; *rsp receives the matching response. */
static dk_pil_err_t transact(dk_pil_host_t *h, dk_pil_frame_t *req, uint8_t want, dk_pil_frame_t *rsp)
{
    uint32_t attempt;
    req->ver = DK_PIL_VERSION;
    req->seq = ++h->seq;
    for (attempt = 0U; attempt <= h->retries; attempt++) {
        int r;
        if (attempt > 0U) { h->retransmissions++; }
        if (h->link.send(h->link.ctx, req) != 0) { continue; }
        for (;;) {
            r = h->link.recv(h->link.ctx, rsp, h->timeout_ms);
            if (r <= 0) { break; }
            if (rsp->seq != req->seq) { continue; }   /* stale or duplicate response */
            if (rsp->type == (uint8_t)DK_PIL_NACK) {
                h->last_error = (rsp->len > 0U) ? (dk_pil_err_t)rsp->payload[0] : DK_PIL_E_STATE;
                h->aborted = 1U;
                return h->last_error;
            }
            if (rsp->type == want) { return DK_PIL_OK; }
        }
    }
    h->last_error = DK_PIL_E_TIMEOUT;
    h->aborted = 1U;
    return DK_PIL_E_TIMEOUT;
}

dk_pil_err_t dk_pil_host_connect(dk_pil_host_t *h, const uint8_t identity[DK_PIL_ID_LEN], uint32_t iface_hash)
{
    dk_pil_frame_t req;
    dk_pil_frame_t rsp;
    dk_pil_err_t e;
    h->aborted = 0U;
    req.type = (uint8_t)DK_PIL_HELLO; req.len = 0U;
    e = transact(h, &req, (uint8_t)DK_PIL_HELLO_RSP, &rsp);
    if (e != DK_PIL_OK) { return e; }
    if ((rsp.len < (1U + DK_PIL_ID_LEN + 4U)) || (rsp.payload[0] != DK_PIL_VERSION) ||
        (memcmp(&rsp.payload[1], identity, DK_PIL_ID_LEN) != 0) || (get32(&rsp.payload[1U + DK_PIL_ID_LEN]) != iface_hash)) {
        h->last_error = DK_PIL_E_IDENTITY;
        h->aborted = 1U;
        return DK_PIL_E_IDENTITY;
    }
    return DK_PIL_OK;
}

static dk_pil_err_t control(dk_pil_host_t *h, dk_pil_type_t type)
{
    dk_pil_frame_t req;
    dk_pil_frame_t rsp;
    dk_pil_err_t e;
    if ((h->aborted != 0U) && (type != DK_PIL_INIT)) { return DK_PIL_E_ABORTED; }
    req.type = (uint8_t)type; req.len = 0U;
    e = transact(h, &req, (uint8_t)DK_PIL_ACK, &rsp);
    if ((e == DK_PIL_OK) && (type != DK_PIL_TERM)) { h->step = 0U; h->last_confirmed = 0U; }
    return e;
}

dk_pil_err_t dk_pil_host_init(dk_pil_host_t *h) { h->aborted = 0U; return control(h, DK_PIL_INIT); }
dk_pil_err_t dk_pil_host_reset(dk_pil_host_t *h) { return control(h, DK_PIL_RESET); }
dk_pil_err_t dk_pil_host_term(dk_pil_host_t *h) { return control(h, DK_PIL_TERM); }

dk_pil_err_t dk_pil_host_step(dk_pil_host_t *h, const uint8_t *in, uint16_t in_len, uint8_t *out, uint16_t *out_len)
{
    dk_pil_frame_t req;
    dk_pil_frame_t rsp;
    dk_pil_err_t e;
    uint32_t n = h->step + 1U;
    if (h->aborted != 0U) { return DK_PIL_E_ABORTED; }
    if (in_len > (DK_PIL_MAX_PAYLOAD - 4U)) { return DK_PIL_E_LEN; }
    req.type = (uint8_t)DK_PIL_STEP;
    req.len = (uint16_t)(in_len + 4U);
    put32(req.payload, n);
    (void)memcpy(&req.payload[4], in, in_len);
    e = transact(h, &req, (uint8_t)DK_PIL_STEP_RSP, &rsp);
    if (e != DK_PIL_OK) { return e; }
    if ((rsp.len < 8U) || (get32(rsp.payload) != n) || ((uint16_t)(rsp.len - 8U) > *out_len)) {
        h->last_error = DK_PIL_E_SEQ; h->aborted = 1U;
        return DK_PIL_E_SEQ;
    }
    h->target_exec_ticks = get32(&rsp.payload[4]);
    *out_len = (uint16_t)(rsp.len - 8U);
    (void)memcpy(out, &rsp.payload[8], *out_len);
    h->step = n;
    h->last_confirmed = n;
    return DK_PIL_OK;
}
