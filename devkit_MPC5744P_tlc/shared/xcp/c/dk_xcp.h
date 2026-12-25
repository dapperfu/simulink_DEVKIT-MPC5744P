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
/*
 * Purpose: Sample every live transport's DAQ lists for the rate_<ms>ms event.
 * Rationale: Each measurement is bound to the event of its sample time; the runtime
 *            fires that event after the matching rate step.
 * Assumptions: Bind named the events rate_<ms>ms. A period with no linked measurement is a no-op.
 * Constraints: period_ms 0 is ignored. Channel 0 is not assumed to be the rate event.
 * Reference: Req: SRS012, plans/20261225_014957_library-tofix-closeout.md
 */
void dk_xcp_event_ms(uint32_t period_ms);
/* Sample every bound event on that transport. Host simulation has no runtime rate tasks. */
void dk_xcp_event_all(uint8_t transport);
uint8_t dk_xcp_connected(uint8_t transport);
/*
 * Calibration limits (IRS007, SRS011): one entry per calibration object, written by
 * dkXcpLimitsEmit from each Simulink.Parameter's Min and Max. With no table linked every write is
 * accepted as before; with a table a DOWNLOAD must cover whole elements of one entry, and each
 * element must be finite and within [min, max], or the whole write is rejected.
 */
#define DK_XCP_T_U8   0U
#define DK_XCP_T_I8   1U
#define DK_XCP_T_U16  2U
#define DK_XCP_T_I16  3U
#define DK_XCP_T_U32  4U
#define DK_XCP_T_I32  5U
#define DK_XCP_T_F32  6U
#define DK_XCP_T_BOOL 7U
typedef struct {
    const void *addr;
    uint16_t count;     /* elements */
    uint8_t type;       /* DK_XCP_T_* */
    float min;
    float max;
} dk_xcp_limit_t;
/* 0 to accept, else an XCP error code: 0x22 out of range / nonfinite, 0x24 not a calibration. */
uint8_t dk_xcp_check_write(const dk_xcp_limit_t *table, uint16_t count, const uint8_t *ptr,
                           const uint8_t *data, uint8_t len);

/* Close links and forget both servers (end of simulation). */
void dk_xcp_reset(void);

#endif
