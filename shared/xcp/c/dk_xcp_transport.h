/*
 * Purpose: Layout of dk_xcp_transport_cfg, the constant record of every XCP server block's transport
 *          settings. The firmware starts its XCP servers from it, and xcp-a2l reads the same bytes from
 *          the ELF to write XCP_ON_CAN, XCP_ON_SCI and PROTOCOL_LAYER into the A2L.
 * Rationale: The A2L then describes the transport the flashed image uses, not what the model said.
 * Assumptions: dkXcpTransportEmit writes dk_xcp_transport_cfg.c (the array and its count) per build.
 *              A build without XCP server blocks has no such file; the weak declarations below let the
 *              glue see an empty table. Compilers without weak symbols (MSVC, used by mex on Windows)
 *              build only the host simulation, which never has the file, so they always see an empty table.
 * Constraints: Layout version 1 is fixed: 40 bytes, every field at its natural alignment, target byte
 *              order. Any change to it SHALL bump DK_XCP_TRANSPORT_VERSION and the reader in
 *              xcp-tools-rs (client/xcp-a2l) together.
 * Reference: Req: XCP-014-1, plans/20261224_112643_a2l-transport-from-elf.md
 */
#ifndef DK_XCP_TRANSPORT_H
#define DK_XCP_TRANSPORT_H

#include <stdint.h>

#define DK_XCP_TRANSPORT_MAGIC   0x58435054UL   /* "XCPT" */
#define DK_XCP_TRANSPORT_VERSION 1U

#define DK_XCP_TRANSPORT_KIND_CAN  1U
#define DK_XCP_TRANSPORT_KIND_UART 2U

/* Master-side timeouts in ms for PROTOCOL_LAYER (ASAM XCP typical values). The server has none of its
 * own; these tell the master how long to wait. */
#define DK_XCP_T1_MS 1000U
#define DK_XCP_T2_MS 2000U
#define DK_XCP_T3_MS 0U
#define DK_XCP_T4_MS 10000U
#define DK_XCP_T5_MS 1000U
#define DK_XCP_T6_MS 1000U
#define DK_XCP_T7_MS 200U

typedef struct {
    uint32_t magic;       /*  0 DK_XCP_TRANSPORT_MAGIC */
    uint16_t version;     /*  4 DK_XCP_TRANSPORT_VERSION */
    uint8_t  kind;        /*  6 DK_XCP_TRANSPORT_KIND_* */
    uint8_t  instance;    /*  7 FlexCAN module or LINFlexD instance */
    uint32_t rate;        /*  8 CAN bit rate or UART baud rate, bit/s */
    uint32_t cro_id;      /* 12 CAN: master -> slave identifier; UART: 0 */
    uint32_t dto_id;      /* 16 CAN: slave -> master identifier; UART: 0 */
    uint8_t  extended;    /* 20 CAN: 1 for 29-bit identifiers */
    uint8_t  format;      /* 21 UART: DK_UART_FORMAT(parity, stop bits); CAN: 0 */
    uint16_t max_cto;     /* 22 */
    uint16_t max_dto;     /* 24 */
    uint16_t t_ms[7];     /* 26 T1..T7 */
} dk_xcp_transport_t;     /* 40 bytes */

typedef char dk_xcp_transport_size_check[(sizeof(dk_xcp_transport_t) == 40U) ? 1 : -1];

#if defined(__GNUC__)
extern const dk_xcp_transport_t dk_xcp_transport_cfg[] __attribute__((weak));
extern const uint8_t dk_xcp_transport_cfg_count __attribute__((weak));
#endif

/* The record for this transport kind and instance, or NULL when the build has none. */
static inline const dk_xcp_transport_t *dk_xcp_transport_find(uint8_t kind, uint8_t instance)
{
#if defined(__GNUC__)
    uint8_t n = (&dk_xcp_transport_cfg_count != (const uint8_t *)0) ? dk_xcp_transport_cfg_count : 0U;
    for (uint8_t i = 0U; i < n; i++) {
        const dk_xcp_transport_t *t = &dk_xcp_transport_cfg[i];
        if ((t->magic == DK_XCP_TRANSPORT_MAGIC) && (t->version == DK_XCP_TRANSPORT_VERSION) &&
            (t->kind == kind) && (t->instance == instance)) {
            return t;
        }
    }
#else
    (void)kind; (void)instance;
#endif
    return (const dk_xcp_transport_t *)0;
}

#endif
