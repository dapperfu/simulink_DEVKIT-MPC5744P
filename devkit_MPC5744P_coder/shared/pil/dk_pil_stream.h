/*
 * Purpose: Reliable, exactly-once byte stream over dk_pil frames (DATA / DATA_ACK), used beneath
 *          the Embedded Coder rtiostream API on host and target.
 * Rationale: Embedded Coder PIL runs its own command protocol over rtiostream. Delivering its bytes
 *            exactly once and in order, with duplicates dropped by sequence number, means a
 *            retransmitted request can never execute a stateful step twice (PIL-006), and both
 *            transports keep sharing one protocol layer (PIL-006-1).
 * Constraints: Stop-and-wait, one outstanding DATA frame; bounded retries; static buffers.
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#ifndef DK_PIL_STREAM_H
#define DK_PIL_STREAM_H

#include "dk_pil_proto.h"

#define DK_PIL_DATA 10U
#define DK_PIL_DATA_ACK 11U
#define DK_PIL_STREAM_CHUNK 200U
#define DK_PIL_STREAM_RXBUF 1024U

typedef struct {
    dk_pil_link_t link;
    uint32_t timeout_ms;
    uint32_t retries;
    uint16_t tx_seq;
    uint16_t rx_expect;
    uint8_t rx[DK_PIL_STREAM_RXBUF];
    uint16_t rx_head;
    uint16_t rx_n;
    uint8_t aborted;
    uint32_t retransmissions;
    uint32_t duplicates;
    uint32_t overflow;
    const uint8_t *identity;   /* target side: answered to HELLO; NULL on host */
    uint32_t iface_hash;
} dk_pil_stream_t;

void dk_pil_stream_init(dk_pil_stream_t *s, dk_pil_link_t link, uint32_t timeout_ms, uint32_t retries);
/* Sends all bytes or returns DK_PIL_E_TIMEOUT / DK_PIL_E_ABORTED; *sent counts confirmed bytes. */
dk_pil_err_t dk_pil_stream_send(dk_pil_stream_t *s, const uint8_t *src, uint32_t n, uint32_t *sent);
/* Returns up to n buffered bytes, waiting at most timeout_ms for one frame when none are buffered. */
dk_pil_err_t dk_pil_stream_recv(dk_pil_stream_t *s, uint8_t *dst, uint32_t n, uint32_t *got, uint32_t timeout_ms);

/* Host: verify firmware identity and interface hash before any PIL traffic (PIL-006, PT-01). */
dk_pil_err_t dk_pil_stream_hello(dk_pil_stream_t *s, const uint8_t identity[DK_PIL_ID_LEN], uint32_t iface_hash);

#endif /* DK_PIL_STREAM_H */
