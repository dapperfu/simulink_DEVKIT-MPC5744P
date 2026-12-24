#include "dk_rt.h"
#include "HelloTick_BareMetal_coder.h"
#if DK_RT_TICK_HZ != 20000U
#error "ert_main.c was generated for a 20000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[4] = {
  { HelloTick_BareMetal_coder_step0, 1U },

  { HelloTick_BareMetal_coder_step1, 10U },

  { HelloTick_BareMetal_coder_step2, 100U },

  { HelloTick_BareMetal_coder_step3, 200U }
};

int main(void)
{
  dk_rt_board_init();
  HelloTick_BareMetal_coder_initialize();
  dk_rt_run(dk_rates, 4U);             /* does not return */
  return 0;
}
