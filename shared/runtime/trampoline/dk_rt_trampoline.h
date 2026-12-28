/*
 * Purpose: Interface between the Trampoline runtime and the per-model
 *   kernel glue (dk_tpl_app.c) that dkOilEmit writes next to <model>.oil.
 * Rationale: The OIL names one task and one alarm per model rate; the glue
 *   lists their ids in rate order so dk_rt_trampoline.c stays model
 *   independent and the periods come from the same rate table the other
 *   runtimes use.
 * Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
 */
#ifndef DK_RT_TRAMPOLINE_H
#define DK_RT_TRAMPOLINE_H

#include "tpl_os.h"
#include "dk_rt.h"

/* Written by dkOilEmit, in rate order (index 0 is the fastest rate). The
 * kernel ids are const objects, so the tables hold their addresses. */
extern const TaskType *const dk_tpl_tasks[];
extern const AlarmType *const dk_tpl_alarms[];
extern const uint32_t dk_tpl_rate_count;

/* Body of rate task idx: one step of rates[idx], then TerminateTask. */
void dk_rt_tpl_step(uint32_t idx);
/* Body of the background task: start the alarms, then loop. Never returns. */
void dk_rt_tpl_background(void);

#endif /* DK_RT_TRAMPOLINE_H */
