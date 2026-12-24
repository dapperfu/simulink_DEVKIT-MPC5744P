#include "dk_rt.h"
#include "FreeRTOS_XCP_MPC5744P_coder.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1 ms runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[4] = {
  { FreeRTOS_XCP_MPC5744P_coder_step0, 1U },

  { FreeRTOS_XCP_MPC5744P_coder_step1, 10U },

  { FreeRTOS_XCP_MPC5744P_coder_step2, 100U },

  { FreeRTOS_XCP_MPC5744P_coder_step3, 1000U }
};

int main(void)
{
  dk_rt_board_init();
  FreeRTOS_XCP_MPC5744P_coder_initialize();
  dk_rt_run(dk_rates, 4U);             /* does not return */
  return 0;
}
