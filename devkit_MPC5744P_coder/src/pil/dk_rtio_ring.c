/*
 * Purpose: Bounded byte ring for the rtiostream channel queues.
 * Reference: Req: PIL-006, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_rtiostream.h"

uint16_t dk_rtio_put(dk_rtio_ring_t *r, const uint8_t *src, uint16_t n)
{
    uint16_t i;
    for (i = 0U; (i < n) && (r->n < DK_RTIO_QUEUE); i++) {
        r->d[(uint16_t)((r->head + r->n) % DK_RTIO_QUEUE)] = src[i];
        r->n++;
    }
    return i;
}

uint16_t dk_rtio_get(dk_rtio_ring_t *r, uint8_t *dst, uint16_t n)
{
    uint16_t i;
    for (i = 0U; (i < n) && (r->n > 0U); i++) {
        dst[i] = r->d[r->head];
        r->head = (uint16_t)((r->head + 1U) % DK_RTIO_QUEUE);
        r->n--;
    }
    return i;
}
