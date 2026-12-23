#include "dk_rt.h"
#include "Interrupts_tlc.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1 ms runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[1] = {
  { Interrupts_tlc_step, 10U }
};

int main(void)
{
  dk_rt_board_init();
  Interrupts_tlc_initialize();
  dk_rt_run(dk_rates, 1U);             /* does not return */
  return 0;
}
