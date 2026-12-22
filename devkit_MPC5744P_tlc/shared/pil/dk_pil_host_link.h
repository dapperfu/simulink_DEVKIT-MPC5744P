/*
 * Purpose: Linux host transports (serial, SocketCAN) for the shared PIL protocol.
 * Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#ifndef DK_PIL_HOST_LINK_H
#define DK_PIL_HOST_LINK_H

#include "dk_pil_proto.h"

typedef struct {
    int fd;
    int disconnected;
    dk_pil_rx_t rx;
    uint8_t pending[64];
    uint16_t pending_n;
} dk_pil_serial_t;

int dk_pil_serial_open(dk_pil_serial_t *s, const char *dev, uint32_t baud);
dk_pil_link_t dk_pil_serial_link(dk_pil_serial_t *s);
void dk_pil_serial_close(dk_pil_serial_t *s);

typedef struct {
    int fd;
    int busoff;
    uint32_t req_id;
    uint32_t rsp_id;
    dk_pil_reasm_t reasm;
    dk_pil_rx_t rx;
} dk_pil_can_t;

int dk_pil_can_open(dk_pil_can_t *c, const char *ifname, uint32_t req_id, uint32_t rsp_id);
dk_pil_link_t dk_pil_can_link(dk_pil_can_t *c);
void dk_pil_can_close(dk_pil_can_t *c);

#endif /* DK_PIL_HOST_LINK_H */
