/* Output of dk_file_process.tlc for a two-rate multitasking model named
 * standin (1 ms, 500 ms), written by check_file_process.m. Do not edit by hand.
 * Reference: plans/20261222_170714_freertos-runtime-wiring.md */
#include "dk_rt.h"
#include "xcp.h"
#include "standin.h"

#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function, its period in runtime ticks and its DAQ event. */
static const dk_rt_rate_t dk_rates[2] = {
    { standin_step0, 1U, "event_1ms" },
    { standin_step1, 500U, "event_500ms" }
};

/* One XCP record per rate, so the A2L lists the event of every rate, in rate order. A record must
 * name an object; the runtime profile dk_rt_prof is one that every image has. */
static const xcp_symbol_t dk_rate_events[2] __attribute__((used, section("xcp_symbols"))) = {
    { "dk_rt_prof", "event_1ms", (uint8_t)XCP_SYM_MEAS, 0U,
      (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },
    { "dk_rt_prof", "event_500ms", (uint8_t)XCP_SYM_MEAS, 0U,
      (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof }
};

int main(void)
{
    dk_rt_board_init();
    standin_initialize();
    dk_rt_run(dk_rates, 2U);    /* does not return */
    return 0;
}

