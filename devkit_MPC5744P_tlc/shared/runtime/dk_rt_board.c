/*
 * Purpose: MPC5744P board start-up and profiling time base shared by both runtimes.
 * Rationale: Same sequence as Hello_World_FreeRTOS (DEVKIT-MPC5744P-Examples):
 *   vectors and INTC first, then clocks, interrupts left disabled.
 * Assumptions: STM_0 runs from the peripheral bridge clock (dk_clock.h: 40 MHz, or
 *   8 MHz at 16 MHz IRC) with a prescaler of 1. UNVERIFIED on hardware (no board run).
 * Constraints: Every peripheral is clocked in every run mode, so the drivers
 *   in drivers/target need no per-peripheral clock gating.
 * Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
 */
#include "dk_rt.h"
#include "dk_hal.h"
#include "derivative.h"
#include "mode_entry.h"
#include "dk_clock.h"
#include "xcp.h"
#include "dk_xcp.h"

#define DK_RT_STM_HZ DK_CLK_PBRIDGE_HZ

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

/*
 * Purpose: Run the system clock from the 16 MHz IRC with an 8 MHz bridge clock (Clock Config).
 * Rationale: Vendor Hello_World stays on the IRC. DRUN keeps the IRC as SYS_CLK and turns the
 *   40 MHz XOSC on, which FlexCAN (CLKSRC 0) and CLKOUT0 from XOSC need; PLL0 and PLL1 stay off.
 *   SC_DC0 must divide by an even factor, so DIV 1 gives 8 MHz.
 * Assumptions: The MC_ME mode transition applies the RUN_PC gating written before it.
 * Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
 * Reference: MPC5744PRM Rev 6.1, sections 27.3.12 (SC_DC0) and 38.3 (MC_ME_DRUN_MC)
 */
#if DK_CFG_CLK0_SYSCLK == 1U
static void dk_rt_irc16mhz(void)
{
    MC_CGM.SC_DC0.R = 0x80000000UL | (DK_CLK_PBRIDGE_DIV << 16);   /* DE, PBRIDGE = SYS / 2 */
    MC_ME.DRUN_MC.R = 0x00130030UL;     /* MVRON, FLAON normal, XOSCON, IRCON, SYSCLK = IRC */
    MC_ME.MCTL.R = 0x30005AF0UL;        /* re-enter DRUN, key */
    MC_ME.MCTL.R = 0x3000A50FUL;        /* inverted key */
    while (MC_ME.GS.B.S_MTRANS == 1U) {}
}
#endif

/*
 * Purpose: Drive CLKOUT0 on PB6 from the source and divider of the Clock Config block.
 * Rationale: Vendor Hello_World and Hello_World_PLL show their clock on PB6 (IRC / 10,
 *   PLL0 / 10). AC6_SC.SELCTL picks IRC (0), XOSC (1) or PLL0 PHI (2); AC6_DC0.DIV divides by
 *   DIV + 1. dkOptionRules allows PLL0 only at 160 MHz and the dropdown stops at 40 MHz.
 * Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
 * Reference: MPC5744PRM Rev 6.1, sections 27.3.28 and 27.3.30; pins.json PB6 SSS 1 = CLK_OUT
 */
static void dk_rt_clkout(void)
{
#if DK_CFG_CLK0_CLKOUT != 0U
    MC_CGM.AC6_SC.R = DK_CLK_CLKOUT_SEL << 24;
    MC_CGM.AC6_DC0.R = 0x80000000UL | ((DK_CLK_CLKOUT_DIV - 1UL) << 16);
    SIUL2.MSCR[DK_CLK_CLKOUT_PAD].R = 0x02000001UL;   /* SRC full drive, SSS 1 = CLK_OUT */
#endif
}

void dk_rt_board_init(void)
{
    SetIVPR((unsigned int)&VTABLE);
    InitINTC();
    MC_ME.RUN_PC[0].R = 0x000000FEUL;   /* peripherals on in every run mode */
    MC_ME.RUN_PC[1].R = 0x000000FEUL;
#if DK_CFG_CLK0_SYSCLK == 1U
    dk_rt_irc16mhz();                   /* no PLL: ADC, FlexPWM, eTimer and SENT are rejected */
#else
    system160mhz();                     /* mode transition applies the gating */
    dk_rt_aux_clocks();
#endif
    dk_rt_clkout();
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

__attribute__((weak)) void dk_xcp_event_ms(uint32_t period_ms);

/*
 * Purpose: After one rate step, fire the XCP DAQ event for that rate's period.
 * Rationale: Measurements are bound to rate_<ms>ms; the runtime is the only place that
 *            knows which rate just ran on the target.
 * Assumptions: dk_xcp_event_ms is linked when the image has an XCP server; otherwise the weak stub is empty.
 * Constraints: period_ticks 0 is ignored. A sub-millisecond period rounds to at least 1 ms.
 * Reference: Req: SRS012, plans/20261225_014957_library-tofix-closeout.md
 */
void dk_rt_after_rate_step(uint32_t period_ticks)
{
    uint32_t ms;
    if (period_ticks == 0U) { return; }
    ms = ((period_ticks * 1000UL) + (DK_RT_TICK_HZ / 2U)) / DK_RT_TICK_HZ;
    if (ms == 0U) { ms = 1U; }
    if (dk_xcp_event_ms != 0) { dk_xcp_event_ms(ms); }
}

__attribute__((weak)) void dk_xcp_event_ms(uint32_t period_ms)
{
    (void)period_ms;
}

/*
 * Purpose: Task profile for the Runtime Task Profile block (IRS011 per-task measurements).
 * Rationale: Converts dk_rt_prof STM counts to microseconds; CPU load is the run time added since
 *            the previous read divided by the elapsed STM time, in permille.
 * Constraints: One reader per task (the block that reads it), so the read state is per task.
 * Reference: Req: IRS011, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 * Reference: Req: SRS013, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
dk_status_t dk_rt_profile_read(uint8_t task, uint32_t out[6])
{
    static uint32_t prev_total[DK_RT_MAX_RATES + 1U];
    static uint32_t prev_time[DK_RT_MAX_RATES + 1U];
    const uint32_t per_us = DK_RT_STM_HZ / 1000000UL;
    volatile const dk_rt_prof_t *p;
    uint32_t now;
    uint32_t total;
    uint32_t span;
    if ((task > DK_RT_MAX_RATES) || (out == 0)) { return DK_E_PARAM; }
    p = &dk_rt_prof[task];
    now = dk_rt_time();
    total = p->time_total;
    span = now - prev_time[task];
    out[0] = p->response_last / per_us;
    out[1] = p->response_max / per_us;
    out[2] = p->overruns;
    out[3] = p->jitter_last / per_us;
    out[4] = ((prev_time[task] != 0UL) && (span != 0UL)) ?
        (uint32_t)(((uint64_t)(total - prev_total[task]) * 1000ULL) / (uint64_t)span) : 0UL;
    out[5] = p->stack_free_words;
    prev_total[task] = total;
    prev_time[task] = now;
    return DK_OK;
}
