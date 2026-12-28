/* Output of dk_file_process.tlc for a two-rate multitasking model named
 * standin (1 ms, 500 ms), written by check_file_process.m. Do not edit by hand.
 * Reference: plans/20261222_170714_freertos-runtime-wiring.md */
#include "dk_rt.h"
#include "standin.h"

#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1 ms runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[2] = {
    { standin_step0, 1U },
    { standin_step1, 500U }
};

int main(void)
{
    dk_rt_board_init();
    standin_initialize();
    dk_rt_run(dk_rates, 2U);    /* does not return */
    return 0;
}

