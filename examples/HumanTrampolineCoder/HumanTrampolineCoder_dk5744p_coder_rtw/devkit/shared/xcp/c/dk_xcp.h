/*
 * Purpose: XCP server per transport (CAN, UART) behind the XCP Server blocks DK-0027 and DK-0028.
 * Rationale: Each block owns one xcp_server_t, so a CAN and a UART server run side by side in one image.
 * Assumptions: Called from the base-rate step only (single threaded); init runs before the first step.
 * Constraints: No heap (DP-010-1); budgets are checked against the compile-time XCP_MAX_* pool.
 * Reference: Req: XCP-012, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-2, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-3, plans/20261222_154813_xcp-server-config-blocks.md
 */
#ifndef DK_XCP_H
#define DK_XCP_H

#include <stdint.h>
#include "dk_hal.h"

#define DK_XCP_CAN 0U
#define DK_XCP_UART 1U
#define DK_XCP_TRANSPORTS 2U

/* Pool bounds the block parameters are checked against (xcp-c XCP_MAX_*). */
uint16_t dk_xcp_limit_daq(void);
uint16_t dk_xcp_limit_odt_entry(void);
uint16_t dk_xcp_limit_cto(void);
uint16_t dk_xcp_limit_dto(void);

dk_status_t dk_xcp_can_init(uint8_t module, uint32_t bitrate, uint32_t cro_id, uint32_t dto_id,
                            uint8_t extended, uint16_t max_daq, uint16_t max_odt_entry,
                            const char *station_id);
dk_status_t dk_xcp_uart_init(uint8_t instance, uint32_t baud, uint8_t format, uint16_t max_cto, uint16_t max_dto,
                             uint16_t max_daq, uint16_t max_odt_entry, const char *station_id);
/* Process every pending command of that transport's server; call once per base-rate step. */
dk_status_t dk_xcp_service(uint8_t transport);
/* Sample the DAQ lists bound to channel on that transport's server. */
void dk_xcp_event(uint8_t transport, uint16_t channel);
uint8_t dk_xcp_connected(uint8_t transport);
/* Close links and forget both servers (end of simulation). */
void dk_xcp_reset(void);

#endif
