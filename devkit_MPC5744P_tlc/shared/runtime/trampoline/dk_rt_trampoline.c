/*
 * Purpose: Trampoline runtime: one basic task per model rate, each activated
 *   by its own alarm on SystemCounter (PIT_0 channel 0 at DK_RT_TICK_HZ), and
 *   a lowest-priority background task for XCP.
 * Rationale: Same rate table, profile record and dk_rt_run entry as the
 *   bare-metal and FreeRTOS runtimes, so the generated main does not change.
 *   Alarm periods come from that table at run time (rates[i].period_ticks),
 *   so the OIL only fixes how many rates there are. A rate whose alarm fires
 *   while its task still runs is refused by ActivateTask (ACTIVATION = 1);
 *   ErrorHook counts that as an overrun, like the other runtimes.
 * Assumptions: The OIL enables ERRORHOOK, PROTECTIONHOOK, USEGETSERVICEID,
 *   USEPARAMETERACCESS and STACKMONITORING (dkOilEmit writes all five).
 *   Interrupts arrive in INTC software vector mode with VTBA = 0, so
 *   INTC_IACKR >> 2 is the IRQ number the kernel's table uses.
 * Constraints: SWT_0 is serviced from the background task; a background task
 *   starved for DK_TPL_SWT_TIMEOUT resets the MCU (safe state).
 *   UNVERIFIED on hardware.
 * Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
 */
/* derivative.h first: Trampoline defines RESTART, a field name in MPC5744P.h. */
#include "derivative.h"
#include "dk_rt_trampoline.h"
#include "tpl_as_protec_hook.h"
#include "dk_clock.h"

/* SWT_0 runs from the 16 MHz IRC: 1 600 000 counts is 100 ms. */
#define DK_TPL_SWT_TIMEOUT  1600000UL
#define DK_TPL_SWT_KEY1     0xC520UL
#define DK_TPL_SWT_KEY2     0xD928UL

static const dk_rt_rate_t *g_rates;
static uint32_t g_rate_count;

static void prv_swt_start(void)
{
    SWT_0.SR.R = DK_TPL_SWT_KEY1;       /* clear the soft lock */
    SWT_0.SR.R = DK_TPL_SWT_KEY2;
    SWT_0.TO.R = DK_TPL_SWT_TIMEOUT;
    SWT_0.CR.R = 0xFF000103UL;          /* all masters, RIA, reset on timeout (ITR = 0), FRZ, WEN */
}

static void prv_swt_service(void)
{
    SWT_0.SR.R = 0xA602UL;
    SWT_0.SR.R = 0xB480UL;
}

void dk_rt_run(const dk_rt_rate_t *rates, uint32_t n)
{
    uint32_t i;

    if ((rates == 0) || (n == 0U) || (n > DK_RT_MAX_RATES) || (n != dk_tpl_rate_count)) { dk_rt_fatal(); }
    for (i = 0U; i < n; i++) {
        if ((rates[i].step == 0) || (rates[i].period_ticks == 0U)) { dk_rt_fatal(); }
    }
    g_rates = rates;
    g_rate_count = n;
    INTC_0.IACKR0.R = 0UL;              /* VTBA = 0: the kernel decodes IACKR as IRQ * 4 */
    prv_swt_start();
    StartOS(OSDEFAULTAPPMODE);          /* does not return */
    dk_rt_fatal();
}

void dk_rt_tpl_step(uint32_t idx)
{
    uint32_t start = dk_rt_time();

    g_rates[idx].step();
    dk_rt_after_rate_step(g_rates[idx].period_ticks);
    dk_rt_prof_step(idx, start);
}

void dk_rt_tpl_background(void)
{
    uint32_t i;

    /* The OIL gives goil a nominal PIT reload; the clock configuration of the
     * model decides the bridge clock, so set the exact 1 ms reload here. */
    PIT_0.TIMER[0].LDVAL.R = (DK_CLK_PBRIDGE_HZ / DK_RT_TICK_HZ) - 1UL;
    for (i = 0U; i < g_rate_count; i++) {
        TickType period = (TickType)g_rates[i].period_ticks;
        if (SetRelAlarm(*dk_tpl_alarms[i], period, period) != E_OK) { dk_rt_fatal(); }
    }
    for (;;) {
        uint32_t start = dk_rt_time();

        dk_rt_background();
        dk_rt_prof_step(DK_RT_BACKGROUND, start);
        prv_swt_service();
    }
}

FUNC(void, OS_APPL_CODE) ErrorHook(StatusType error)
{
    uint32_t i;

    if ((error == E_OS_LIMIT) && (OSErrorGetServiceId() == OSServiceId_ActivateTask)) {
        TaskType task = OSError_ActivateTask_TaskID();
        for (i = 0U; i < g_rate_count; i++) {
            if (*dk_tpl_tasks[i] == task) { dk_rt_prof[i].overruns++; }
        }
        return;
    }
    dk_rt_fatal();
}

FUNC(ProtectionReturnType, OS_APPL_CODE) ProtectionHook(StatusType FatalError)
{
    (void)FatalError;                   /* stack overflow or other protection fault */
    dk_rt_fatal();
    return PRO_SHUTDOWN;
}

/* The board vector tables name the FreeRTOS port handlers; the kernel takes
 * the PIT tick and has no yield interrupt, so reaching one is a fault. */
void vPortYieldISR(void) { dk_rt_fatal(); }
void vPortTickISR(void) { dk_rt_fatal(); }
