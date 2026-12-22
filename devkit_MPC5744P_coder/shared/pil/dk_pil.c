/*
 * Purpose: Implementation of the shared PIL protocol and its two thin transports.
 * Rationale: See dk_pil.h. Kept free of peripheral access so the same file
 *   builds on host and target and is unit tested on the host.
 * Reference: Req: PIL-003, PIL-004, PIL-005, PIL-006, PIL-006-1, PT-03, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_pil.h"

#include <string.h>

#define SLIP_END      0xC0U
#define SLIP_ESC      0xDBU
#define SLIP_ESC_END  0xDCU
#define SLIP_ESC_ESC  0xDDU

uint16_t dk_pil_crc16(const uint8_t *d, uint32_t n)
{
    uint16_t crc = 0xFFFFU;
    uint32_t i;
    uint8_t b;
    for (i = 0U; i < n; i++) {
        crc ^= (uint16_t)((uint16_t)d[i] << 8);
        for (b = 0U; b < 8U; b++) {
            crc = ((crc & 0x8000U) != 0U) ? (uint16_t)((crc << 1) ^ 0x1021U) : (uint16_t)(crc << 1);
        }
    }
    return crc;
}

uint32_t dk_pil_encode(const dk_pil_msg_t *m, uint8_t *frame, uint32_t cap)
{
    uint32_t n = DK_PIL_HDR + (uint32_t)m->len + 2U;
    uint16_t crc;
    if ((m->len > DK_PIL_MAX_PAYLOAD) || (n > cap)) {
        return 0U;
    }
    frame[0] = (uint8_t)DK_PIL_VERSION;
    frame[1] = m->type;
    frame[2] = (uint8_t)(m->seq >> 8);
    frame[3] = (uint8_t)m->seq;
    frame[4] = (uint8_t)(m->len >> 8);
    frame[5] = (uint8_t)m->len;
    (void)memcpy(&frame[DK_PIL_HDR], m->payload, m->len);
    crc = dk_pil_crc16(frame, n - 2U);
    frame[n - 2U] = (uint8_t)(crc >> 8);
    frame[n - 1U] = (uint8_t)crc;
    return n;
}

uint8_t dk_pil_decode(const uint8_t *frame, uint32_t n, dk_pil_msg_t *m)
{
    uint16_t len;
    uint16_t crc;
    if (n < (DK_PIL_HDR + 2U)) {
        return DK_PIL_ST_LENGTH;
    }
    len = (uint16_t)(((uint16_t)frame[4] << 8) | frame[5]);
    if ((len > DK_PIL_MAX_PAYLOAD) || (n != (DK_PIL_HDR + (uint32_t)len + 2U))) {
        return DK_PIL_ST_LENGTH;
    }
    crc = (uint16_t)(((uint16_t)frame[n - 2U] << 8) | frame[n - 1U]);
    if (crc != dk_pil_crc16(frame, n - 2U)) {
        return DK_PIL_ST_CRC;
    }
    if (frame[0] != (uint8_t)DK_PIL_VERSION) {
        return DK_PIL_ST_VERSION;
    }
    m->type = frame[1];
    m->seq = (uint16_t)(((uint16_t)frame[2] << 8) | frame[3]);
    m->len = len;
    (void)memcpy(m->payload, &frame[DK_PIL_HDR], len);
    return DK_PIL_ST_OK;
}

void dk_pil_server_init(dk_pil_server_t *s, const dk_pil_app_t *app)
{
    (void)memset(s, 0, sizeof *s);
    s->app = app;
}

static void dk_pil_status(dk_pil_msg_t *resp, const dk_pil_msg_t *req, uint8_t st)
{
    resp->type = (uint8_t)(req->type | DK_PIL_RESP);
    resp->seq = req->seq;
    resp->len = 1U;
    resp->payload[0] = st;
}

void dk_pil_server_handle(dk_pil_server_t *s, const dk_pil_msg_t *req, dk_pil_msg_t *resp)
{
    const dk_pil_app_t *a = s->app;
    /* A repeated request gets the cached answer and executes nothing. */
    if ((s->started != 0U) && (req->seq == s->last_seq) && (req->type == (uint8_t)(s->last_resp.type & 0x7FU))) {
        *resp = s->last_resp;
        return;
    }
    switch (req->type) {
    case DK_PIL_HELLO:
        dk_pil_status(resp, req, DK_PIL_ST_OK);
        resp->payload[1] = (uint8_t)(a->iface_version >> 8);
        resp->payload[2] = (uint8_t)a->iface_version;
        (void)memcpy(&resp->payload[3], a->firmware_id, DK_PIL_ID_LEN);
        resp->len = (uint16_t)(3U + DK_PIL_ID_LEN);
        return; /* HELLO is stateless and not cached */
    case DK_PIL_INIT:
    case DK_PIL_RESET:
        if (req->type == DK_PIL_INIT) {
            a->init();
        } else {
            a->reset();
        }
        s->started = 1U;
        s->steps = 0U;
        dk_pil_status(resp, req, DK_PIL_ST_OK);
        break;
    case DK_PIL_STEP:
    case DK_PIL_TERM:
        if (s->started == 0U) {
            dk_pil_status(resp, req, DK_PIL_ST_STATE);
            return;
        }
        if (req->seq != (uint16_t)(s->last_seq + 1U)) {
            dk_pil_status(resp, req, DK_PIL_ST_ORDER);
            return;
        }
        if (req->type == DK_PIL_STEP) {
            uint16_t n;
            dk_pil_status(resp, req, DK_PIL_ST_OK);
            n = a->step(req->payload, req->len, &resp->payload[5], (uint16_t)(DK_PIL_MAX_PAYLOAD - 5U));
            s->steps++;
            resp->payload[1] = (uint8_t)(s->steps >> 24);
            resp->payload[2] = (uint8_t)(s->steps >> 16);
            resp->payload[3] = (uint8_t)(s->steps >> 8);
            resp->payload[4] = (uint8_t)s->steps;
            resp->len = (uint16_t)(5U + n);
        } else {
            a->term();
            dk_pil_status(resp, req, DK_PIL_ST_OK);
            s->started = 0U;
        }
        break;
    default:
        dk_pil_status(resp, req, DK_PIL_ST_TYPE);
        return;
    }
    s->last_seq = req->seq;
    s->last_resp = *resp;
}

uint8_t dk_pil_can_fragment(const uint8_t *frame, uint32_t n, uint8_t i, uint8_t *data)
{
    uint32_t off = (uint32_t)i * 7U;
    uint32_t k;
    uint32_t take;
    if ((off >= n) || (i > 0x7FU)) {
        return 0U;
    }
    take = n - off;
    if (take > 7U) {
        take = 7U;
    }
    data[0] = (uint8_t)(i | (((off + take) >= n) ? 0x80U : 0U));
    for (k = 0U; k < take; k++) {
        data[1U + k] = frame[off + k];
    }
    return (uint8_t)(1U + take);
}

void dk_pil_can_rx_reset(dk_pil_canrx_t *r)
{
    r->n = 0U;
    r->next = 0U;
    r->active = 0U;
}

uint8_t dk_pil_can_rx(dk_pil_canrx_t *r, const uint8_t *data, uint8_t dlc)
{
    uint8_t idx;
    uint8_t take;
    if (dlc < 1U) {
        return DK_PIL_CAN_MORE;
    }
    idx = (uint8_t)(data[0] & 0x7FU);
    if ((r->active != 0U) && (idx < r->next)) {
        return DK_PIL_CAN_DUPLICATE;
    }
    if (idx != r->next) {
        dk_pil_can_rx_reset(r);
        return DK_PIL_CAN_MISSING;
    }
    take = (uint8_t)(dlc - 1U);
    if ((r->n + take) > DK_PIL_MAX_FRAME) {
        dk_pil_can_rx_reset(r);
        return DK_PIL_CAN_OVERFLOW;
    }
    (void)memcpy(&r->buf[r->n], &data[1], take);
    r->n += take;
    r->next++;
    r->active = 1U;
    if ((data[0] & 0x80U) != 0U) {
        r->active = 0U;
        r->next = 0U;
        return DK_PIL_CAN_DONE;
    }
    return DK_PIL_CAN_MORE;
}

uint32_t dk_pil_slip_encode(const uint8_t *frame, uint32_t n, uint8_t *out, uint32_t cap)
{
    uint32_t i;
    uint32_t o = 0U;
    if (cap < 2U) {
        return 0U;
    }
    out[o++] = SLIP_END; /* flushes any partial frame left by a disconnect */
    for (i = 0U; i < n; i++) {
        uint8_t b = frame[i];
        if ((o + 3U) > cap) {
            return 0U;
        }
        if (b == SLIP_END) {
            out[o++] = SLIP_ESC;
            out[o++] = SLIP_ESC_END;
        } else if (b == SLIP_ESC) {
            out[o++] = SLIP_ESC;
            out[o++] = SLIP_ESC_ESC;
        } else {
            out[o++] = b;
        }
    }
    out[o++] = SLIP_END;
    return o;
}

void dk_pil_uart_rx_reset(dk_pil_uartrx_t *r)
{
    r->n = 0U;
    r->esc = 0U;
    r->overflow = 0U;
}

uint32_t dk_pil_uart_rx(dk_pil_uartrx_t *r, uint8_t byte)
{
    uint32_t done = 0U;
    if (byte == SLIP_END) {
        if ((r->n > 0U) && (r->overflow == 0U)) {
            done = r->n;
        }
        r->n = 0U;
        r->esc = 0U;
        r->overflow = 0U;
        return done;
    }
    if (r->esc != 0U) {
        byte = (byte == SLIP_ESC_END) ? SLIP_END : ((byte == SLIP_ESC_ESC) ? SLIP_ESC : byte);
        r->esc = 0U;
    } else if (byte == SLIP_ESC) {
        r->esc = 1U;
        return 0U;
    } else {
        /* Plain data byte. */
    }
    if (r->n < DK_PIL_MAX_FRAME) {
        r->buf[r->n] = byte;
        r->n++;
    } else {
        r->overflow = 1U;
    }
    return 0U;
}
