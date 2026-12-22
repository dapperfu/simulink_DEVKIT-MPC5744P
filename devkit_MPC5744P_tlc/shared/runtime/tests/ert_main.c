/* What dk_file_process.tlc writes for a two-rate multitasking model named
 * standin (1 ms base rate, 500 ms subrate). Keep it in step with the TLC.
 * Reference: plans/20261222_170714_freertos-runtime-wiring.md */
#include "dk_rt.h"
#include "standin.h"

static const dk_rt_rate_t dk_rates[2] = {
    { standin_step0, 1U },
    { standin_step1, 500U }
};

int main(void)
{
    dk_rt_board_init();
    standin_initialize();
    dk_rt_run(dk_rates, 2U);
    return 0;
}
