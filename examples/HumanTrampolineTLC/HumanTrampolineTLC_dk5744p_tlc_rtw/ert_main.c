#include "dk_rt.h"
#include "HumanTrampolineTLC.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[3] = {
  { HumanTrampolineTLC_step0, 10U },

  { HumanTrampolineTLC_step1, 200U },

  { HumanTrampolineTLC_step2, 1000U }
};

int main(void)
{
  dk_rt_board_init();
  HumanTrampolineTLC_initialize();
  dk_rt_run(dk_rates, 3U);             /* does not return */
  return 0;
}
