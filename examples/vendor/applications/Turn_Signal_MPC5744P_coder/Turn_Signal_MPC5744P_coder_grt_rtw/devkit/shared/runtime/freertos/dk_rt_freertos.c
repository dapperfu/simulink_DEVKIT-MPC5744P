/*
 * Purpose: FreeRTOS runtime: one task per model rate and a background task.
 * Rationale: Rate-monotonic priorities (plan decision 2); each task waits with
 *   xTaskDelayUntil on the 1 kHz tick (decision 3); a late step is counted
 *   and the task re-aligns to its next period instead of running the missed
 *   steps back to back (decision 4); the XCP background task runs below
 *   every rate (decision 10). Each task records its run time and stack
 *   high-water mark in dk_rt_prof (decision 13).
 * Assumptions: rates[0] is the fastest rate. At one tick where several rates
 *   are due, the faster task runs first because it has the higher priority,
 *   which is the order Simulink Coder multitasking expects (model_step0 before stepN).
 * Constraints: Tasks are created once from heap_4 and never deleted.
 *   UNVERIFIED on hardware.
 * Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
 */
#include "FreeRTOS.h"
#include "task.h"

#include "dk_rt.h"
#include "derivative.h"
#if DK_TRACE_SCHEDULER
#include "dk_mpc5744p_regs.h"
#endif

/*
 * Purpose: Under a sub-millisecond tick, step the base rate from the tick hook
 *   instead of a task.
 * Rationale: A base-rate task costs two interrupts and two context switches
 *   per tick (tick ISR, then the xTaskDelayUntil yield), more than a 50 us tick
 *   leaves. In the tick interrupt the base rate still runs before every slower
 *   rate task, the order Simulink Coder multitasking expects. At the 1 ms tick every rate
 *   keeps its own task.
 * Assumptions: With a sub-millisecond tick the tick equals the fundamental step
 *   (dk_file_process.tlc), so rates[0] has a period of one tick.
 * Constraints: model_step0 runs with external interrupts disabled; its stack is
 *   the start-up stack, so its stack_free_words stays 0.
 * Reference: Req: DP-012-10, plans/20261224_162120_hellotick-xcp-examples.md
 */
#define DK_RT_BASE_IN_TICK   (configUSE_TICK_HOOK != 0)

#if configTICK_RATE_HZ != DK_RT_TICK_HZ
#error "FreeRTOSConfig.h tick rate differs from DK_RT_TICK_HZ, which the generated rate table uses"
#endif

#define DK_RT_STACK_WORDS    512U
#define DK_RT_BG_PRIORITY    (tskIDLE_PRIORITY + 1U)
#define DK_RT_TOP_PRIORITY   (configMAX_PRIORITIES - 1U)

static dk_rt_rate_t g_rates[DK_RT_MAX_RATES];
volatile uint32_t dk_rt_tick_time;

#if DK_TRACE_SCHEDULER
/*
 * Purpose: Task-to-pad map for scheduler-mode trace (SSS013); 0xFFFF = no trace pin.
 * Rationale: Defaults follow the design pin map (IRS001): rate 0 (ADC) PF4, rate 2 (control) PF5,
 *            rate 4 (slow model) PF6 and the background XCP task PF7. A build overrides one with
 *            -DDK_TRACE_PAD_<n>=<pad>.
 * Reference: Req: SSS013, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
#ifndef DK_TRACE_PAD_0
#define DK_TRACE_PAD_0 84U
#endif
#ifndef DK_TRACE_PAD_1
#define DK_TRACE_PAD_1 0xFFFFU
#endif
#ifndef DK_TRACE_PAD_2
#define DK_TRACE_PAD_2 85U
#endif
#ifndef DK_TRACE_PAD_3
#define DK_TRACE_PAD_3 0xFFFFU
#endif
#ifndef DK_TRACE_PAD_4
#define DK_TRACE_PAD_4 86U
#endif
#ifndef DK_TRACE_PAD_5
#define DK_TRACE_PAD_5 0xFFFFU
#endif
#ifndef DK_TRACE_PAD_BG
#define DK_TRACE_PAD_BG 87U
#endif
static const uint16_t k_trace_pad[DK_RT_MAX_RATES + 1U] = {
    DK_TRACE_PAD_0, DK_TRACE_PAD_1, DK_TRACE_PAD_2, DK_TRACE_PAD_3, DK_TRACE_PAD_4, DK_TRACE_PAD_5, DK_TRACE_PAD_BG };
static TaskHandle_t g_trace_task[DK_RT_MAX_RATES + 1U];

void dk_rt_trace_switch(const void *task, uint8_t running)
{
    uint32_t i;
    for (i = 0U; i <= DK_RT_MAX_RATES; i++) {
        if ((g_trace_task[i] != NULL) && ((const void *)g_trace_task[i] == task) && (k_trace_pad[i] != 0xFFFFU)) {
            DK_SIUL2_GPDO(k_trace_pad[i]) = running;
            return;
        }
    }
}

static void prv_trace_init(void)
{
    uint32_t i;
    for (i = 0U; i <= DK_RT_MAX_RATES; i++) {
        if (k_trace_pad[i] != 0xFFFFU) {
            DK_SIUL2_GPDO(k_trace_pad[i]) = 0U;
            DK_SIUL2_MSCR(k_trace_pad[i]) = DK_MSCR_SRC_FULL | DK_MSCR_OBE;
        }
    }
}
#define DK_TRACE_HANDLE(i) (&g_trace_task[(i)])
#else
#define DK_TRACE_HANDLE(i) (NULL)
#endif

/*
 * Purpose: Record release jitter and response time of one rate step (SRS013, IRS011).
 * Rationale: The release time is the tick time stamp of the tick the task was due at. When ticks
 *            passed before the task read it, the release is moved back by those whole ticks.
 * Constraints: STM counts; unsigned differences stay correct across the 32-bit wrap.
 * Reference: Req: SRS013, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
static uint32_t prv_release_time(TickType_t due)
{
    uint32_t tick_time = dk_rt_tick_time;
    TickType_t behind = xTaskGetTickCount() - due;
    return tick_time - ((uint32_t)behind * (dk_rt_time_hz() / DK_RT_TICK_HZ));
}

static void prv_profile_release(uint32_t idx, uint32_t release, uint32_t start)
{
    volatile dk_rt_prof_t *p = &dk_rt_prof[idx];
    uint32_t jitter = start - release;
    uint32_t response = dk_rt_time() - release;
    p->jitter_last = jitter;
    if (jitter > p->jitter_max) { p->jitter_max = jitter; }
    p->response_last = response;
    if (response > p->response_max) { p->response_max = response; }
}

/*
 * Purpose: Steps between stack high-water mark scans of one rate task.
 * Rationale: The scan reads the task's whole stack; under a sub-millisecond tick
 *   (DP-012-10) doing it every step costs more than a 50 us step, so it runs about
 *   once per millisecond. At the 1 ms tick it still runs every step.
 * Reference: Req: DP-012-10, plans/20261224_162120_hellotick-xcp-examples.md
 */
static uint32_t prv_stack_stride(TickType_t period)
{
    uint32_t per_ms = (uint32_t)(DK_RT_TICK_HZ / 1000U);
    uint32_t stride = per_ms / (uint32_t)period;
    return (stride == 0U) ? 1U : stride;
}

static void prv_profile_stack(uint32_t idx)
{
    dk_rt_prof[idx].stack_free_words = (uint32_t)uxTaskGetStackHighWaterMark(NULL);
}

static void prv_rate_task(void *arg)
{
    const uint32_t idx = (uint32_t)arg;
    const TickType_t period = (TickType_t)g_rates[idx].period_ticks;
    const uint32_t stride = prv_stack_stride(period);
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        uint32_t start = dk_rt_time();
        uint32_t release = prv_release_time(last);
        TickType_t late;

        g_rates[idx].step();
        dk_rt_after_rate_step((uint32_t)period);
        dk_rt_prof_step(idx, start);
        prv_profile_release(idx, release, start);
        if ((dk_rt_prof[idx].steps % stride) == 0U) {
            prv_profile_stack(idx);
        }

        /* Periods that ended while this step ran: count them and skip them. */
        late = xTaskGetTickCount() - last;
        if (late >= period) {
            TickType_t missed = late / period;
            dk_rt_prof[idx].overruns += (uint32_t)missed;
            last += missed * period;
        }
        (void)xTaskDelayUntil(&last, period);
    }
}

static void prv_background_task(void *arg)
{
    (void)arg;
    for (;;) {
        uint32_t start = dk_rt_time();

        dk_rt_background();
        dk_rt_prof_step(DK_RT_BACKGROUND, start);
        prv_profile_stack(DK_RT_BACKGROUND);
        /* let the idle task run; about 1 ms whatever the tick (DP-012-10) */
        vTaskDelay((pdMS_TO_TICKS(1U) > 0U) ? pdMS_TO_TICKS(1U) : 1U);
    }
}

void dk_rt_run(const dk_rt_rate_t *rates, uint32_t n)
{
    static const char *const names[DK_RT_MAX_RATES] = { "rate0", "rate1", "rate2", "rate3", "rate4", "rate5" };
    uint32_t i;
    uint32_t first = DK_RT_BASE_IN_TICK ? 1U : 0U;

    if ((rates == NULL) || (n == 0U) || (n > DK_RT_MAX_RATES)) { dk_rt_fatal(); }
    for (i = 0U; i < n; i++) {
        if ((rates[i].step == NULL) || (rates[i].period_ticks == 0U)) { dk_rt_fatal(); }
        g_rates[i] = rates[i];
        if (i < first) {
            if (rates[i].period_ticks != 1U) { dk_rt_fatal(); }
            continue;   /* stepped by vApplicationTickHook */
        }
        if (xTaskCreate(prv_rate_task, names[i], DK_RT_STACK_WORDS, (void *)i,
                        (UBaseType_t)(DK_RT_TOP_PRIORITY - i), DK_TRACE_HANDLE(i)) != pdPASS) {
            dk_rt_fatal();
        }
    }
    if (xTaskCreate(prv_background_task, "bg", DK_RT_STACK_WORDS, NULL, DK_RT_BG_PRIORITY,
                    DK_TRACE_HANDLE(DK_RT_BACKGROUND)) != pdPASS) {
        dk_rt_fatal();
    }
#if DK_TRACE_SCHEDULER
    prv_trace_init();
#endif
    vTaskStartScheduler();  /* does not return */
    dk_rt_fatal();
}

#if DK_RT_BASE_IN_TICK
void vApplicationTickHook(void)
{
    uint32_t start = dk_rt_time();

    g_rates[0].step();
    dk_rt_after_rate_step(g_rates[0].period_ticks);
    dk_rt_prof_step(0U, start);
    /* The next tick already came due: this step overran its period. */
    if (PIT_0.TIMER[0].TFLG.R != 0UL) { dk_rt_prof[0].overruns++; }
}
#endif

void vApplicationMallocFailedHook(void)
{
    dk_rt_fatal();
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void)task;
    (void)name;
    dk_rt_fatal();
}
