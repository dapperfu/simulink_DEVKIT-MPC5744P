/*
 * Purpose: Byte or CAN-frame port beneath the target rtiostream.
 * Rationale: The target side is the same for every transport; only these two calls change
 *   (PIL-006-1). dk_rtiostream_port_mpc5744p.c binds them to LINFlexD or FlexCAN, and the
 *   loopback test binds them to a pseudo-terminal.
 * Reference: Req: PIL-004, PIL-005, PIL-006-1, plans/20261222_125823_path-b-system-object-target.md
 */
#ifndef DK_RTIOSTREAM_TARGET_H
#define DK_RTIOSTREAM_TARGET_H

#include <stdint.h>

typedef struct {
    int is_can;
    /* Byte port: returns bytes read (0 when none), writes all n bytes. */
    uint16_t (*read)(uint8_t *buf, uint16_t max);
    void (*write)(const uint8_t *buf, uint16_t n);
    /* CAN port: returns 1 with one request frame, sends one response frame. */
    int (*can_read)(uint8_t data[8], uint8_t *dlc);
    void (*can_write)(const uint8_t data[8], uint8_t dlc);
    uint32_t (*clock)(void);
    uint8_t identity[16];
    uint32_t iface_hash;
} dk_rtio_port_t;

/* Must be set before rtIOStreamOpen on the target. */
void dk_rtio_target_bind(const dk_rtio_port_t *port);
/* Serve pending link traffic once (called by Send/Recv; may be called from a background loop). */
void dk_rtio_target_service(void);
/* dk_rtiostream_port_mpc5744p.c: bind LINFlexD or FlexCAN from build defines; 0 on success. */
int dk_rtio_port_init(void);

#endif /* DK_RTIOSTREAM_TARGET_H */
