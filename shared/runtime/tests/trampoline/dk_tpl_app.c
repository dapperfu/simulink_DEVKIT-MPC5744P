/*
 * Purpose: Kernel glue of the stand-in model: task bodies and the rate
 *   order of the Trampoline objects in standin.oil.
 * Rationale: Same shape as the dk_tpl_app.c that dkOilEmit writes, so the
 *   runtime link check covers the generated form without MATLAB.
 * Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
 */
#include "dk_rt_trampoline.h"

const TaskType *const dk_tpl_tasks[] = { &dk_rate0, &dk_rate1 };
const AlarmType *const dk_tpl_alarms[] = { &dk_alarm_rate0, &dk_alarm_rate1 };
const uint32_t dk_tpl_rate_count = 2U;

TASK(dk_rate0)
{
    dk_rt_tpl_step(0U);
    (void)TerminateTask();
}

TASK(dk_rate1)
{
    dk_rt_tpl_step(1U);
    (void)TerminateTask();
}

TASK(dk_background)
{
    dk_rt_tpl_background();
}
