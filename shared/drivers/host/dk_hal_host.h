/*
 * Purpose: Host-only controls for the deterministic driver model (reset, read counters).
 * Rationale: Kept out of dk_hal.h so target code cannot depend on host test hooks.
 * Reference: Req: DP-011, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#ifndef DK_HAL_HOST_H
#define DK_HAL_HOST_H

#include <stdint.h>

void dk_host_reset(void);
uint32_t dk_host_count(const char *key);

#endif /* DK_HAL_HOST_H */
