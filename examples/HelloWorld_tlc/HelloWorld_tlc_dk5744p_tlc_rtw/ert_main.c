#include "dk_rt.h"
#include "xcp.h"
#include "HelloWorld_tlc.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function, its period in runtime ticks and its DAQ event. */
static const dk_rt_rate_t dk_rates[5] = {
  { HelloWorld_tlc_step0, 1U, "event_1ms" },

  { HelloWorld_tlc_step1, 50U, "event_50ms" },

  { HelloWorld_tlc_step2, 100U, "event_100ms" },

  { HelloWorld_tlc_step3, 250U, "event_250ms" },

  { HelloWorld_tlc_step4, 500U, "event_500ms" }
};

/* One XCP record per rate, so the A2L lists the event of every rate, in rate order. A record must
 * name an object; the runtime profile dk_rt_prof is one that every image has. */
static const xcp_symbol_t dk_rate_events[5] __attribute__((used, section(
  "xcp_symbols"))) = {
  { "dk_rt_prof", "event_1ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_50ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_100ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_250ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_500ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof }
};

int main(void)
{
  dk_rt_board_init();
  HelloWorld_tlc_initialize();
  dk_rt_run(dk_rates, 5U);             /* does not return */
  return 0;
}
