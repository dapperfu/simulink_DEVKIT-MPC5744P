#include "dk_rt.h"
#include "LED_Blink_XCP_MPC5744P_coder.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[2] = {
  { LED_Blink_XCP_MPC5744P_coder_step0, 1U },

  { LED_Blink_XCP_MPC5744P_coder_step1, 10U }
};

int main(void)
{
  dk_rt_board_init();
  LED_Blink_XCP_MPC5744P_coder_initialize();
  dk_rt_run(dk_rates, 2U);             /* does not return */
  return 0;
}
