/*
 * Purpose: Unit test of the reliable PIL stream: in-order exactly-once delivery under lost DATA,
 *          lost ACK, large transfers and bounded failure on disconnect.
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PT-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "dk_pil_stream.h"
#include <stdio.h>
#include <string.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

typedef struct end_s {
    dk_pil_frame_t q[16];
    int n;
    struct end_s *peer;
    dk_pil_stream_t *owner;
    int drop_type;      /* drop the next frame of this type sent from this end (0 = none) */
    int cut;            /* drop everything */
} end_t;

static int ep_send(void *ctx, const dk_pil_frame_t *f)
{
    end_t *e = (end_t *)ctx;
    end_t *p = e->peer;
    uint8_t dummy;
    uint32_t g;
    if (e->cut) { return 0; }
    if (e->drop_type == (int)f->type) { e->drop_type = 0; return 0; }
    if (p->n < 16) { p->q[p->n++] = *f; }
    if (f->type == DK_PIL_DATA) { (void)dk_pil_stream_recv(p->owner, &dummy, 0U, &g, 0U); } /* peer processes now */
    return 0;
}

static int ep_recv(void *ctx, dk_pil_frame_t *f, uint32_t t)
{
    end_t *e = (end_t *)ctx;
    (void)t;
    if (e->n == 0) { return 0; }
    *f = e->q[0];
    memmove(e->q, &e->q[1], sizeof(e->q[0]) * (size_t)(--e->n));
    return 1;
}

int main(void)
{
    static dk_pil_stream_t a, b;
    static end_t ea, eb;
    static uint8_t big[1000], out[1000];
    dk_pil_link_t la = { &ea, ep_send, ep_recv }, lb = { &eb, ep_send, ep_recv };
    uint32_t sent, got, total, i;
    ea.peer = &eb; eb.peer = &ea; ea.owner = &a; eb.owner = &b;
    dk_pil_stream_init(&a, la, 10U, 3U);
    dk_pil_stream_init(&b, lb, 10U, 3U);
    for (i = 0U; i < sizeof big; i++) { big[i] = (uint8_t)(i * 7U); }

    CHECK(dk_pil_stream_send(&a, (const uint8_t *)"hello", 5U, &sent) == DK_PIL_OK && sent == 5U);
    CHECK(dk_pil_stream_recv(&b, out, sizeof out, &got, 0U) == DK_PIL_OK && got == 5U && memcmp(out, "hello", 5) == 0);

    ea.drop_type = DK_PIL_DATA;          /* lost request frame */
    CHECK(dk_pil_stream_send(&a, (const uint8_t *)"AB", 2U, &sent) == DK_PIL_OK);
    eb.drop_type = DK_PIL_DATA_ACK;      /* lost acknowledgement: peer must not deliver twice */
    CHECK(dk_pil_stream_send(&a, (const uint8_t *)"CD", 2U, &sent) == DK_PIL_OK);
    CHECK(dk_pil_stream_recv(&b, out, sizeof out, &got, 0U) == DK_PIL_OK && got == 4U && memcmp(out, "ABCD", 4) == 0);
    CHECK(b.duplicates == 1U && a.retransmissions == 2U);

    CHECK(dk_pil_stream_send(&a, big, sizeof big, &sent) == DK_PIL_OK && sent == sizeof big);
    total = 0U;
    while (total < sizeof big) {
        CHECK(dk_pil_stream_recv(&b, &out[total], sizeof big - total, &got, 0U) == DK_PIL_OK);
        if (got == 0U) { break; }
        total += got;
    }
    CHECK(total == sizeof big && memcmp(out, big, sizeof big) == 0);

    CHECK(dk_pil_stream_send(&b, (const uint8_t *)"rsp", 3U, &sent) == DK_PIL_OK);   /* reverse direction */
    CHECK(dk_pil_stream_recv(&a, out, 8U, &got, 0U) == DK_PIL_OK && got == 3U);

    ea.cut = 1;
    CHECK(dk_pil_stream_send(&a, (const uint8_t *)"x", 1U, &sent) == DK_PIL_E_TIMEOUT && sent == 0U);
    CHECK(dk_pil_stream_send(&a, (const uint8_t *)"x", 1U, &sent) == DK_PIL_E_ABORTED);
    printf("%s (%d failures)\n", fails ? "FAILED" : "PASSED", fails);
    return fails ? 1 : 0;
}
