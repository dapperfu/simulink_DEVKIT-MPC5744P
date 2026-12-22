/*
 * Purpose: rtiostream entry points and the channel rule shared by the host and target sides.
 * Rationale: Embedded Coder PIL moves its own messages through rtIOStream*. Each send is carried
 *   in a dk_pil STEP whose response returns the bytes the other side has queued, and an empty
 *   STEP polls. The shared protocol then supplies framing, CRC, sequence numbers, identity
 *   check and exactly-once delivery for both transports (PIL-006, PIL-006-1); the transports
 *   only deliver bytes or CAN frames.
 * Constraints: Prototypes match MathWorks rtiostream.h; one stream, id 0.
 * Reference: Req: PIL-004, PIL-005, PIL-006, PIL-006-1, plans/20261222_125823_path-b-system-object-target.md
 */
#ifndef DK_RTIOSTREAM_H
#define DK_RTIOSTREAM_H

#include <stddef.h>
#include "dk_pil_proto.h"

#ifndef RTIOSTREAM_ERROR
#define RTIOSTREAM_ERROR (-1)
#define RTIOSTREAM_NO_ERROR (0)
#endif

/* Largest payload of one STEP request and of one STEP response. */
#define DK_RTIO_CHUNK_IN  (DK_PIL_MAX_PAYLOAD - 4U)
#define DK_RTIO_CHUNK_OUT (DK_PIL_MAX_PAYLOAD - 8U)
/* Target queues in both directions; bounded (PIL-006). Simulink PIL messages must fit one queue. */
#define DK_RTIO_QUEUE 4096U

int rtIOStreamOpen(int argc, void *argv[]);
int rtIOStreamSend(int streamID, const void *src, size_t size, size_t *sizeSent);
int rtIOStreamRecv(int streamID, void *dst, size_t size, size_t *sizeRecvd);
int rtIOStreamClose(int streamID);

/* Byte ring used by both sides. */
typedef struct {
    uint8_t d[DK_RTIO_QUEUE];
    uint16_t head;
    uint16_t n;
} dk_rtio_ring_t;

uint16_t dk_rtio_put(dk_rtio_ring_t *r, const uint8_t *src, uint16_t n);
uint16_t dk_rtio_get(dk_rtio_ring_t *r, uint8_t *dst, uint16_t n);

#endif /* DK_RTIOSTREAM_H */
