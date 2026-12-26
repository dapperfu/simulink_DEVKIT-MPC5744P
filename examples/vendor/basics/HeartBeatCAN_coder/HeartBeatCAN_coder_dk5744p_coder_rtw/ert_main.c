#include "dk_rt.h"
#include "HeartBeatCAN_coder.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[6] = {
  { HeartBeatCAN_coder_step0, 2U },

  { HeartBeatCAN_coder_step1, 20U },

  { HeartBeatCAN_coder_step2, 50U },

  { HeartBeatCAN_coder_step3, 100U },

  { HeartBeatCAN_coder_step4, 500U },

  { HeartBeatCAN_coder_step5, 1000U }
};

int main(void)
{
  dk_rt_board_init();
  HeartBeatCAN_coder_initialize();
  dk_rt_run(dk_rates, 6U);             /* does not return */
  return 0;
}
