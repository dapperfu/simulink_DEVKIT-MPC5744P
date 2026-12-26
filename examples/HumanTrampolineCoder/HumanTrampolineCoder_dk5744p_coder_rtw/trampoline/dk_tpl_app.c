/* Kernel glue of HumanTrampolineCoder, written by dkOilEmit with HumanTrampolineCoder.oil. Do not edit. */
#include "dk_rt_trampoline.h"

const TaskType *const dk_tpl_tasks[] = { &dk_rate0, &dk_rate1, &dk_rate2 };
const AlarmType *const dk_tpl_alarms[] = { &dk_alarm_rate0, &dk_alarm_rate1, &dk_alarm_rate2 };
const uint32_t dk_tpl_rate_count = 3U;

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

TASK(dk_rate2)
{
    dk_rt_tpl_step(2U);
    (void)TerminateTask();
}

TASK(dk_background)
{
    dk_rt_tpl_background();
}
