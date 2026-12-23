/*
 * Purpose: MPC5744P board start-up and profiling time base shared by both runtimes.
 * Rationale: Same sequence as Hello_World_FreeRTOS (DEVKIT-MPC5744P-Examples):
 *   vectors and INTC first, then clocks, interrupts left disabled.
 * Assumptions: STM_0 runs from the 40 MHz peripheral bridge clock with a
 *   prescaler of 1. UNVERIFIED on hardware (no board run, no Embedded Coder).
 * Constraints: Every peripheral is clocked in every run mode, so the drivers
 *   in drivers/target need no per-peripheral clock gating.
 * Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
 */
#include "dk_rt.h"
#include "derivative.h"
#include "mode_entry.h"
#include "xcp.h"

#define DK_RT_STM_HZ 40000000UL

/* MPC57xx__Interrupt_Init.c */
extern void SetIVPR(unsigned int x);
extern void InitINTC(void);
extern void VTABLE(void);

volatile dk_rt_prof_t dk_rt_prof[DK_RT_MAX_RATES + 1U];
/* XCP_MEAS cannot name an array, so its symbol record is written out. No
 * event name: the master polls it. */
static const xcp_symbol_t xcp_sym_dk_rt_prof __attribute__((used, section("xcp_symbols"))) = {
    "dk_rt_prof", "", (uint8_t)XCP_SYM_MEAS, 0U, (uint16_t)sizeof(dk_rt_prof), (const void *)dk_rt_prof
};

/*
 * Purpose: Start the motor-control clock (FlexPWM, eTimer, CTU) and the ADC clock.
 * Rationale: Auxiliary clock 0 resets to the 16 MHz IRC with both dividers disabled, so
 *   without this the SAR ADCs never convert and FlexPWM/eTimer never count.
 * Assumptions: PLL0 PHI is 160 MHz (system160mhz). SELCTL 010 = PLL0 PHI; DIV n divides by n+1.
 * Constraints: MOTC_CLK 160 MHz and ADC_CLK 80 MHz are the device maxima (user decision Q3).
 * Reference: Req: HW-03-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: Req: HW-04-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, sections 27.3.13 to 27.3.17
 */
static void dk_rt_aux_clocks(void)
{
    MC_CGM.AC0_SC.R  = 0x02000000UL;    /* SELCTL = PLL0 PHI (160 MHz) */
    MC_CGM.AC0_DC0.R = 0x80000000UL;    /* MOTC_CLK: DE, /1 = 160 MHz */
    MC_CGM.AC0_DC2.R = 0x80010000UL;    /* ADC_CLK:  DE, /2 = 80 MHz */
    MC_CGM.AC1_DC1.R = 0x80010000UL;    /* SENT_CLK: DE, PLL0 PHI /2 = 80 MHz (HW-09-1, RM 2.16.9) */
}

void dk_rt_board_init(void)
{
    SetIVPR((unsigned int)&VTABLE);
    InitINTC();
    MC_ME.RUN_PC[0].R = 0x000000FEUL;   /* peripherals on in every run mode */
    MC_ME.RUN_PC[1].R = 0x000000FEUL;
    system160mhz();                     /* mode transition applies the gating */
    dk_rt_aux_clocks();
    STM_0.CR.R = 0UL;
    STM_0.CNT.R = 0UL;
    STM_0.CR.B.TEN = 1U;                /* prescaler 1, free-running */
}

uint32_t dk_rt_time(void)
{
    return STM_0.CNT.R;
}

uint32_t dk_rt_time_hz(void)
{
    return DK_RT_STM_HZ;
}

void dk_rt_prof_step(uint32_t idx, uint32_t start)
{
    volatile dk_rt_prof_t *p = &dk_rt_prof[idx];
    uint32_t t = dk_rt_time() - start;  /* unsigned: correct across a wrap */
    p->time_last = t;
    if (t > p->time_max) { p->time_max = t; }
    p->time_total += t;
    p->steps++;
}

void dk_rt_fatal(void)
{
    __asm__ volatile ("wrteei 0");
    for (;;) { }
}

__attribute__((weak)) void dk_rt_background(void)
{
}
