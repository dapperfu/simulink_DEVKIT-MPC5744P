/*
 * Purpose: One versioned PIL protocol shared by both transports and both paths.
 * Rationale: Framing, sequence numbers, identity check and step confirmation
 *   live here once; CAN and UART only move bytes (PIL-006-1). The target keeps
 *   the last sequence number and its response, so a retransmitted request is
 *   answered from that copy and never executes a step twice (PIL-006).
 * Constraints: Static buffers only (DP-010-1). Big-endian on the wire.
 * Reference: Req: PIL-003, PIL-004, PIL-005, PIL-006, PIL-006-1, PT-03, plans/20261222_125823_path-b-system-object-target.md
 *
 * Frame: ver(1) type(1) seq(2) len(2) payload(len) crc16(2)
 *   crc16 is CRC-16/CCITT-FALSE over every preceding byte.
 * Request types: HELLO 0x01, INIT 0x02, STEP 0x03, RESET 0x04, TERM 0x05.
 * Response type: request | 0x80; payload[0] is a DK_PIL_ST_* status.
 * HELLO response payload: status, iface version (2), firmware id (16).
 * Sequence: seq == last -> cached response, seq == last + 1 -> execute,
 *   anything else -> DK_PIL_ST_ORDER. INIT and RESET restart at the seq sent.
 */
#ifndef DK_PIL_H
#define DK_PIL_H

#include <stdint.h>

#define DK_PIL_VERSION      1U
#define DK_PIL_MAX_PAYLOAD  512U
#define DK_PIL_HDR          6U
#define DK_PIL_MAX_FRAME    (DK_PIL_HDR + DK_PIL_MAX_PAYLOAD + 2U)
#define DK_PIL_ID_LEN       16U

#define DK_PIL_HELLO  0x01U
#define DK_PIL_INIT   0x02U
#define DK_PIL_STEP   0x03U
#define DK_PIL_RESET  0x04U
#define DK_PIL_TERM   0x05U
#define DK_PIL_RESP   0x80U

#define DK_PIL_ST_OK        0U
#define DK_PIL_ST_ORDER     1U
#define DK_PIL_ST_CRC       2U
#define DK_PIL_ST_VERSION   3U
#define DK_PIL_ST_LENGTH    4U
#define DK_PIL_ST_STATE     5U
#define DK_PIL_ST_TYPE      6U

typedef struct {
    uint8_t  type;
    uint16_t seq;
    uint16_t len;
    uint8_t  payload[DK_PIL_MAX_PAYLOAD];
} dk_pil_msg_t;

uint16_t dk_pil_crc16(const uint8_t *d, uint32_t n);
/* Returns frame length, 0 when the payload does not fit. */
uint32_t dk_pil_encode(const dk_pil_msg_t *m, uint8_t *frame, uint32_t cap);
/* Returns DK_PIL_ST_OK or the reason the frame was rejected. */
uint8_t  dk_pil_decode(const uint8_t *frame, uint32_t n, dk_pil_msg_t *m);

/* Target side. step() runs the code under test once with the STEP payload as
 * inputs, writes outputs and returns their length. */
typedef struct {
    void     (*init)(void);
    uint16_t (*step)(const uint8_t *in, uint16_t in_len, uint8_t *out, uint16_t out_cap);
    void     (*reset)(void);
    void     (*term)(void);
    uint8_t  firmware_id[DK_PIL_ID_LEN];
    uint16_t iface_version;
} dk_pil_app_t;

typedef struct {
    const dk_pil_app_t *app;
    uint8_t      started;
    uint16_t     last_seq;
    uint32_t     steps;
    dk_pil_msg_t last_resp;
} dk_pil_server_t;

void dk_pil_server_init(dk_pil_server_t *s, const dk_pil_app_t *app);
/* Handle one decoded request and fill the response. */
void dk_pil_server_handle(dk_pil_server_t *s, const dk_pil_msg_t *req, dk_pil_msg_t *resp);

/* CAN transport: classical frames, byte 0 = (last ? 0x80 : 0) | index. */
typedef struct {
    uint8_t  buf[DK_PIL_MAX_FRAME];
    uint32_t n;
    uint8_t  next;
    uint8_t  active;
} dk_pil_canrx_t;

#define DK_PIL_CAN_MORE      0U
#define DK_PIL_CAN_DONE      1U
#define DK_PIL_CAN_MISSING   2U
#define DK_PIL_CAN_DUPLICATE 3U
#define DK_PIL_CAN_OVERFLOW  4U

/* Fragment i of a frame into data[8]; returns DLC, 0 when i is past the end. */
uint8_t dk_pil_can_fragment(const uint8_t *frame, uint32_t n, uint8_t i, uint8_t *data);
void    dk_pil_can_rx_reset(dk_pil_canrx_t *r);
uint8_t dk_pil_can_rx(dk_pil_canrx_t *r, const uint8_t *data, uint8_t dlc);

/* UART transport: SLIP framing (END 0xC0, ESC 0xDB). */
typedef struct {
    uint8_t  buf[DK_PIL_MAX_FRAME];
    uint32_t n;
    uint8_t  esc;
    uint8_t  overflow;
} dk_pil_uartrx_t;

uint32_t dk_pil_slip_encode(const uint8_t *frame, uint32_t n, uint8_t *out, uint32_t cap);
void     dk_pil_uart_rx_reset(dk_pil_uartrx_t *r);
/* Feed one byte; returns frame length when a frame ends, else 0. */
uint32_t dk_pil_uart_rx(dk_pil_uartrx_t *r, uint8_t byte);

#endif /* DK_PIL_H */
