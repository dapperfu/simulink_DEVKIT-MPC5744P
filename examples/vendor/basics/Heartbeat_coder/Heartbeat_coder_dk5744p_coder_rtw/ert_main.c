#include "dk_rt.h"
#include "Heartbeat_coder.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[6] = {
  { Heartbeat_coder_step0, 5U },

  { Heartbeat_coder_step1, 10U },

  { Heartbeat_coder_step2, 100U },

  { Heartbeat_coder_step3, 125U },

  { Heartbeat_coder_step4, 1000U },

  { Heartbeat_coder_step5, 2000U }
};

int main(void)
{
  dk_rt_board_init();
  Heartbeat_coder_initialize();
  dk_rt_run(dk_rates, 6U);             /* does not return */
  return 0;
}
