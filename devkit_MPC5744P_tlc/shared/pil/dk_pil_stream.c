/*
 * Purpose: Implementation of the reliable PIL byte stream (see dk_pil_stream.h).
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "dk_pil_stream.h"

#include <string.h>

void dk_pil_stream_init(dk_pil_stream_t *s, dk_pil_link_t link, uint32_t timeout_ms, uint32_t retries)
{
    (void)memset(s, 0, sizeof(*s));
    s->link = link;
    s->timeout_ms = timeout_ms;
    s->retries = retries;
    s->rx_expect = 1U;
}

static void send_ack(dk_pil_stream_t *s, uint16_t seq)
{
    dk_pil_frame_t a;
    a.ver = DK_PIL_VERSION; a.type = (uint8_t)DK_PIL_DATA_ACK; a.seq = seq; a.len = 0U;
    (void)s->link.send(s->link.ctx, &a);
}

/* Handle one received frame: buffer new DATA, re-acknowledge duplicates. Returns the ACK seq or 0. */
static uint16_t on_frame(dk_pil_stream_t *s, const dk_pil_frame_t *f)
{
    if (f->ver != DK_PIL_VERSION) { return 0U; }
    if (f->type == (uint8_t)DK_PIL_DATA_ACK) { return f->seq; }
    if ((f->type == (uint8_t)DK_PIL_HELLO) && (s->identity != NULL)) {
        dk_pil_frame_t r;
        r.ver = DK_PIL_VERSION; r.type = (uint8_t)DK_PIL_HELLO_RSP; r.seq = f->seq;
        r.len = (uint16_t)(1U + DK_PIL_ID_LEN + 4U);
        r.payload[0] = DK_PIL_VERSION;
        (void)memcpy(&r.payload[1], s->identity, DK_PIL_ID_LEN);
        r.payload[17] = (uint8_t)(s->iface_hash >> 24); r.payload[18] = (uint8_t)(s->iface_hash >> 16);
        r.payload[19] = (uint8_t)(s->iface_hash >> 8); r.payload[20] = (uint8_t)s->iface_hash;
        s->tx_seq = 0U; s->rx_expect = 1U; s->rx_n = 0U; s->rx_head = 0U;   /* new session */
        (void)s->link.send(s->link.ctx, &r);
        return 0U;
    }
    if (f->type != (uint8_t)DK_PIL_DATA) { return 0U; }
    if (f->seq == s->rx_expect) {
        uint16_t i;
        if (((uint32_t)s->rx_n + f->len) > DK_PIL_STREAM_RXBUF) { s->overflow++; return 0U; } /* no ACK: sender retries */
        for (i = 0U; i < f->len; i++) {
            s->rx[(uint16_t)((s->rx_head + s->rx_n + i) % DK_PIL_STREAM_RXBUF)] = f->payload[i];
        }
        s->rx_n = (uint16_t)(s->rx_n + f->len);
        s->rx_expect++;
        if (s->rx_expect == 0U) { s->rx_expect = 1U; }
        send_ack(s, f->seq);
    } else {
        s->duplicates++;
        send_ack(s, f->seq);          /* lost ACK: confirm again, never deliver twice */
    }
    return 0U;
}

dk_pil_err_t dk_pil_stream_send(dk_pil_stream_t *s, const uint8_t *src, uint32_t n, uint32_t *sent)
{
    uint32_t off = 0U;
    *sent = 0U;
    if (s->aborted != 0U) { return DK_PIL_E_ABORTED; }
    while (off < n) {
        dk_pil_frame_t f;
        uint32_t attempt;
        uint16_t chunk = (uint16_t)(((n - off) > DK_PIL_STREAM_CHUNK) ? DK_PIL_STREAM_CHUNK : (n - off));
        uint8_t acked = 0U;
        s->tx_seq++;
        if (s->tx_seq == 0U) { s->tx_seq = 1U; }
        f.ver = DK_PIL_VERSION; f.type = (uint8_t)DK_PIL_DATA; f.seq = s->tx_seq; f.len = chunk;
        (void)memcpy(f.payload, &src[off], chunk);
        for (attempt = 0U; (attempt <= s->retries) && (acked == 0U); attempt++) {
            if (attempt > 0U) { s->retransmissions++; }
            if (s->link.send(s->link.ctx, &f) != 0) { continue; }
            for (;;) {
                dk_pil_frame_t r;
                int got = s->link.recv(s->link.ctx, &r, s->timeout_ms);
                if (got <= 0) { break; }
                if (on_frame(s, &r) == f.seq) { acked = 1U; break; }
            }
        }
        if (acked == 0U) { s->aborted = 1U; return DK_PIL_E_TIMEOUT; }
        off += chunk;
        *sent = off;
    }
    return DK_PIL_OK;
}

dk_pil_err_t dk_pil_stream_recv(dk_pil_stream_t *s, uint8_t *dst, uint32_t n, uint32_t *got, uint32_t timeout_ms)
{
    uint32_t i;
    *got = 0U;
    if (s->aborted != 0U) { return DK_PIL_E_ABORTED; }
    {
        /* Always service one pending frame so ACKs are sent even while bytes wait unread. */
        dk_pil_frame_t f;
        int r = s->link.recv(s->link.ctx, &f, (s->rx_n > 0U) ? 0U : timeout_ms);
        if (r < 0) { s->aborted = 1U; return DK_PIL_E_ABORTED; }
        if (r > 0) { (void)on_frame(s, &f); }
    }
    for (i = 0U; (i < n) && (s->rx_n > 0U); i++) {
        dst[i] = s->rx[s->rx_head];
        s->rx_head = (uint16_t)((s->rx_head + 1U) % DK_PIL_STREAM_RXBUF);
        s->rx_n--;
    }
    *got = i;
    return DK_PIL_OK;
}

dk_pil_err_t dk_pil_stream_hello(dk_pil_stream_t *s, const uint8_t identity[DK_PIL_ID_LEN], uint32_t iface_hash)
{
    dk_pil_frame_t f;
    uint32_t attempt;
    f.ver = DK_PIL_VERSION; f.type = (uint8_t)DK_PIL_HELLO; f.seq = 0xFFFFU; f.len = 0U;
    for (attempt = 0U; attempt <= s->retries; attempt++) {
        if (s->link.send(s->link.ctx, &f) != 0) { continue; }
        for (;;) {
            dk_pil_frame_t r;
            int got = s->link.recv(s->link.ctx, &r, s->timeout_ms);
            if (got <= 0) { break; }
            if ((r.type == (uint8_t)DK_PIL_HELLO_RSP) && (r.seq == f.seq)) {
                uint32_t h = ((uint32_t)r.payload[17] << 24) | ((uint32_t)r.payload[18] << 16) |
                             ((uint32_t)r.payload[19] << 8) | r.payload[20];
                if ((r.len < 21U) || (r.payload[0] != DK_PIL_VERSION) ||
                    (memcmp(&r.payload[1], identity, DK_PIL_ID_LEN) != 0) || (h != iface_hash)) {
                    s->aborted = 1U;
                    return DK_PIL_E_IDENTITY;
                }
                s->tx_seq = 0U; s->rx_expect = 1U; s->rx_n = 0U; s->rx_head = 0U; s->aborted = 0U;
                return DK_PIL_OK;
            }
        }
    }
    s->aborted = 1U;
    return DK_PIL_E_TIMEOUT;
}
