/*
 * Purpose: Versioned PIL protocol shared by both transports and both paths.
 * Rationale: One framing, sequence, identity and step-confirmation layer over thin byte (UART)
 *            or frame (CAN) delivery keeps integrity and exactly-once behavior identical and
 *            testable once (PIL-006-1).
 * Assumptions: Single host, single target, one outstanding request at a time.
 * Constraints: Static buffers only (DP-010-1); all waits are bounded by configured timeouts.
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006-2, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 *
 * Frame (all multi-byte fields big endian, matching the e200 target):
 *   0xA5 0x5A | ver u8 | type u8 | seq u16 | len u16 | payload[len] | crc16 u16
 *   crc16 = CRC-16/CCITT-FALSE over ver..payload.
 * CAN segmentation: each CAN data byte 0 = fragment index (bits 0..6) | last flag (bit 7),
 *   bytes 1..7 carry frame bytes. Missing, duplicate and out-of-order fragments are errors.
 */
#ifndef DK_PIL_PROTO_H
#define DK_PIL_PROTO_H

#include <stdint.h>

#define DK_PIL_VERSION 1U
#define DK_PIL_MAX_PAYLOAD 256U
#define DK_PIL_OVERHEAD 10U
#define DK_PIL_MAX_FRAME (DK_PIL_MAX_PAYLOAD + DK_PIL_OVERHEAD)
#define DK_PIL_ID_LEN 16U

/* Documented defaults and bounds (PIL-006-2), milliseconds and counts. */
#define DK_PIL_TIMEOUT_MS_DEFAULT 500U
#define DK_PIL_TIMEOUT_MS_MIN 10U
#define DK_PIL_TIMEOUT_MS_MAX 10000U
#define DK_PIL_RETRIES_DEFAULT 3U
#define DK_PIL_RETRIES_MAX 10U
#define DK_PIL_CONNECT_MS_DEFAULT 2000U
#define DK_PIL_CONNECT_MS_MIN 100U
#define DK_PIL_CONNECT_MS_MAX 60000U

typedef enum {
    DK_PIL_HELLO = 1, DK_PIL_HELLO_RSP = 2,
    DK_PIL_INIT = 3, DK_PIL_STEP = 4, DK_PIL_STEP_RSP = 5,
    DK_PIL_RESET = 6, DK_PIL_TERM = 7, DK_PIL_ACK = 8, DK_PIL_NACK = 9
} dk_pil_type_t;

typedef enum {
    DK_PIL_OK = 0, DK_PIL_E_CRC = 1, DK_PIL_E_LEN = 2, DK_PIL_E_VERSION = 3,
    DK_PIL_E_SEQ = 4, DK_PIL_E_FRAG = 5, DK_PIL_E_TIMEOUT = 6, DK_PIL_E_IDENTITY = 7,
    DK_PIL_E_ABORTED = 8, DK_PIL_E_STATE = 9
} dk_pil_err_t;

typedef struct {
    uint8_t ver;
    uint8_t type;
    uint16_t seq;
    uint16_t len;
    uint8_t payload[DK_PIL_MAX_PAYLOAD];
} dk_pil_frame_t;

uint16_t dk_pil_crc16(const uint8_t *d, uint32_t n);
uint16_t dk_pil_encode(const dk_pil_frame_t *f, uint8_t *out, uint16_t cap);

/* Byte-stream receiver with resynchronization on SYNC (UART). */
typedef struct {
    uint8_t buf[DK_PIL_MAX_FRAME];
    uint16_t n;
    uint16_t need;
    uint32_t crc_errors;
    uint32_t len_errors;
} dk_pil_rx_t;

void dk_pil_rx_init(dk_pil_rx_t *rx);
/* Returns 1 when a complete valid frame was decoded into *f, 0 otherwise. */
int dk_pil_rx_feed(dk_pil_rx_t *rx, uint8_t byte, dk_pil_frame_t *f);

/* CAN segmentation and reassembly. */
uint16_t dk_pil_can_segment(const uint8_t *frame, uint16_t n, uint8_t can[][8], uint8_t can_dlc[], uint16_t max_can);
typedef struct {
    uint8_t buf[DK_PIL_MAX_FRAME];
    uint16_t n;
    uint8_t next;
    uint32_t frag_errors;
} dk_pil_reasm_t;
void dk_pil_reasm_init(dk_pil_reasm_t *r);
/* Returns 1 when a full encoded frame is in r->buf[0..r->n), 0 when more fragments are
 * needed, -1 on a missing, duplicate or out-of-order fragment (state is reset). */
int dk_pil_reasm_feed(dk_pil_reasm_t *r, const uint8_t *can, uint8_t dlc);

/* Target-side server: exactly-once step execution with a cached response. */
typedef void (*dk_pil_step_fn)(const uint8_t *in, uint16_t in_len, uint8_t *out, uint16_t *out_len);
typedef void (*dk_pil_ctl_fn)(void);
typedef uint32_t (*dk_pil_clock_fn)(void);
typedef struct {
    uint8_t identity[DK_PIL_ID_LEN];
    uint32_t iface_hash;
    dk_pil_step_fn step;
    dk_pil_ctl_fn init;
    dk_pil_ctl_fn reset;
    dk_pil_ctl_fn term;
    dk_pil_clock_fn clock;
    uint8_t initialized;
    uint32_t last_step;
    uint32_t executed;
    dk_pil_frame_t cached;
    uint8_t have_cached;
} dk_pil_target_t;

void dk_pil_target_handle(dk_pil_target_t *t, const dk_pil_frame_t *req, dk_pil_frame_t *rsp);

/* Host-side client over an abstract transport. */
typedef struct {
    void *ctx;
    int (*send)(void *ctx, const dk_pil_frame_t *f);
    /* Returns 1 with a frame, 0 on timeout, -1 on a transport error. */
    int (*recv)(void *ctx, dk_pil_frame_t *f, uint32_t timeout_ms);
} dk_pil_link_t;

typedef struct {
    dk_pil_link_t link;
    uint32_t timeout_ms;
    uint32_t retries;
    uint16_t seq;
    uint32_t step;
    uint8_t aborted;
    uint32_t last_confirmed;
    uint32_t retransmissions;
    dk_pil_err_t last_error;
    uint32_t target_exec_ticks;
} dk_pil_host_t;

dk_pil_err_t dk_pil_host_config(dk_pil_host_t *h, uint32_t timeout_ms, uint32_t retries);
dk_pil_err_t dk_pil_host_connect(dk_pil_host_t *h, const uint8_t identity[DK_PIL_ID_LEN], uint32_t iface_hash);
dk_pil_err_t dk_pil_host_init(dk_pil_host_t *h);
dk_pil_err_t dk_pil_host_step(dk_pil_host_t *h, const uint8_t *in, uint16_t in_len, uint8_t *out, uint16_t *out_len);
dk_pil_err_t dk_pil_host_reset(dk_pil_host_t *h);
dk_pil_err_t dk_pil_host_term(dk_pil_host_t *h);

#endif /* DK_PIL_PROTO_H */
