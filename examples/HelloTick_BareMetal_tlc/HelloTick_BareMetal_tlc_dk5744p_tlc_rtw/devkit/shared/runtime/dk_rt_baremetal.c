/*
 * Purpose: Bare-metal runtime: a polled 1 ms PIT tick runs each due rate in
 *   rate order, and the background work runs while waiting for the next tick.
 * Rationale: Same rate table and profile record as the FreeRTOS runtime, so
 *   the generated main is the same for both (plan decision 9). External
 *   interrupts stay disabled: nothing preempts a step.
 * Assumptions: PIT_0 runs from the peripheral bridge clock (dk_clock.h: 40 MHz, or 8 MHz at
 *   16 MHz IRC, HW-12-2).
 *   UNVERIFIED on hardware.
 * Constraints: A tick that ends while steps are still running is counted as
 *   an overrun of rate 0; stack_free_words stays 0 (one stack, no tasks).
 * Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
 */
#include "dk_rt.h"
#include "derivative.h"
#include "dk_clock.h"

#define DK_RT_PIT_HZ   DK_CLK_PBRIDGE_HZ

void dk_rt_run(const dk_rt_rate_t *rates, uint32_t n)
{
    uint32_t tick = 0U;
    uint32_t i;

    if ((rates == 0) || (n == 0U) || (n > DK_RT_MAX_RATES)) { dk_rt_fatal(); }
    for (i = 0U; i < n; i++) {
        if ((rates[i].step == 0) || (rates[i].period_ticks == 0U)) { dk_rt_fatal(); }
    }
    PIT_0.MCR.R = 0x00000001UL;                         /* enabled, frozen in debug */
    PIT_0.TIMER[0].LDVAL.R = (DK_RT_PIT_HZ / DK_RT_TICK_HZ) - 1UL;
    PIT_0.TIMER[0].TFLG.R = 1UL;
    PIT_0.TIMER[0].TCTRL.R = 1UL;                       /* TEN, no interrupt */
    for (;;) {
        while (PIT_0.TIMER[0].TFLG.R == 0UL) {
            uint32_t start = dk_rt_time();
            dk_rt_background();
            dk_rt_prof_step(DK_RT_BACKGROUND, start);
        }
        PIT_0.TIMER[0].TFLG.R = 1UL;
        for (i = 0U; i < n; i++) {
            if ((tick % rates[i].period_ticks) == 0U) {
                uint32_t start = dk_rt_time();
                rates[i].step();
                dk_rt_after_rate_step(rates[i].period_ticks);
                dk_rt_prof_step(i, start);
            }
        }
        if (PIT_0.TIMER[0].TFLG.R != 0UL) { dk_rt_prof[0].overruns++; }
        tick++;
    }
}

/* The vector tables name the FreeRTOS port handlers. With external
 * interrupts disabled none can be taken; reaching one is a fault. */
void IVOR4_Handler(void) { dk_rt_fatal(); }
void vPortYieldISR(void) { dk_rt_fatal(); }
void vPortTickISR(void) { dk_rt_fatal(); }
