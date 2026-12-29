#include "dk_rt.h"
#include "xcp.h"
#include "HeartBeatCAN_coder.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function, its period in runtime ticks and its DAQ event. */
static const dk_rt_rate_t dk_rates[6] = {
  { HeartBeatCAN_coder_step0, 2U, "event_2ms" },

  { HeartBeatCAN_coder_step1, 20U, "event_20ms" },

  { HeartBeatCAN_coder_step2, 50U, "event_50ms" },

  { HeartBeatCAN_coder_step3, 100U, "event_100ms" },

  { HeartBeatCAN_coder_step4, 500U, "event_500ms" },

  { HeartBeatCAN_coder_step5, 1000U, "event_1000ms" }
};

/* One XCP record per rate, so the A2L lists the event of every rate, in rate order. A record must
 * name an object; the runtime profile dk_rt_prof is one that every image has. */
static const xcp_symbol_t dk_rate_events[6] __attribute__((used, section(
  "xcp_symbols"))) = {
  { "dk_rt_prof", "event_2ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_20ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_50ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_100ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_500ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof },

  { "dk_rt_prof", "event_1000ms", (uint8_t)XCP_SYM_MEAS, 0U,
    (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof }
};

int main(void)
{
  dk_rt_board_init();
  HeartBeatCAN_coder_initialize();
  dk_rt_run(dk_rates, 6U);             /* does not return */
  return 0;
}
