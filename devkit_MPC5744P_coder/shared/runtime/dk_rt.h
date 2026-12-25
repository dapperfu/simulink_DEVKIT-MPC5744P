/*
 * Purpose: Target-neutral interface between the generated main and the
 *   runtime (FreeRTOS or bare metal) linked with it.
 * Rationale: The generated main only describes the model's rates; how they
 *   are scheduled is the runtime's policy (plan decisions 1-4, 9, 10, 13).
 * Assumptions: rates[0] is the base (fastest) rate; each later rate's period
 *   is a whole multiple of the tick. The generated main checks this.
 * Constraints: Static storage only; at most DK_RT_MAX_RATES rates.
 * Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
 */
#ifndef DK_RT_H
#define DK_RT_H

#include <stdint.h>

/* Runtime tick (DP-012-10): 1 ms unless the model's fundamental step is shorter;
 * dk_add_runtime passes -DDK_RT_TICK_HZ=<hz>U then. dk_file_process.tlc converts rates with it. */
#ifndef DK_RT_TICK_HZ
#define DK_RT_TICK_HZ 1000U
#endif
#define DK_RT_MAX_RATES 6U                    /* FreeRTOS priorities 2..7 */
#define DK_RT_BACKGROUND DK_RT_MAX_RATES      /* index of the background (XCP) task profile */

typedef void (*dk_rt_step_fn)(void);

typedef struct {
    dk_rt_step_fn step;          /* model_step or model_stepN */
    uint32_t period_ticks;       /* period in runtime ticks (DK_RT_TICK_HZ) */
} dk_rt_rate_t;

/* Profile of one task, read over XCP as the dk_rt_prof measurement.
 * Times are in STM_0 counts (dk_rt_time_hz() per second). */
typedef struct {
    uint32_t steps;              /* completed steps */
    uint32_t overruns;           /* periods missed because a step ran late */
    uint32_t time_last;          /* run time of the last step */
    uint32_t time_max;           /* longest step */
    uint32_t time_total;         /* sum of step run times; wraps */
    uint32_t stack_free_words;   /* FreeRTOS stack high-water mark; 0 on bare metal */
    uint32_t jitter_last;        /* release-to-start delay of the last step (FreeRTOS rate tasks) */
    uint32_t jitter_max;         /* largest release-to-start delay */
    uint32_t response_last;      /* release-to-completion time of the last step */
    uint32_t response_max;       /* largest release-to-completion time */
} dk_rt_prof_t;

/* STM_0 time of the last FreeRTOS tick (traceTASK_INCREMENT_TICK), the release time of every
 * task that the tick makes ready. */
extern volatile uint32_t dk_rt_tick_time;

extern volatile dk_rt_prof_t dk_rt_prof[DK_RT_MAX_RATES + 1U];

/* Board: exception vectors, INTC, clocks (160 MHz), every peripheral clocked
 * in every run mode, STM_0 free-running for profiling. */
void dk_rt_board_init(void);
uint32_t dk_rt_time(void);
uint32_t dk_rt_time_hz(void);
/* Record one step of task `idx` that started at `start` (dk_rt_time()). */
void dk_rt_prof_step(uint32_t idx, uint32_t start);
/* Stop with interrupts disabled. */
void dk_rt_fatal(void);

/* Work run below every rate (XCP service). Weak; the default does nothing. */
void dk_rt_background(void);
/*
 * Purpose: After one rate step, fire the XCP DAQ event for that rate's period.
 * Rationale: Measurements are bound to rate_<ms>ms; the runtime is the only place that
 *            knows which rate just ran on the target.
 * Assumptions: dk_xcp_event_ms is linked when the image has an XCP server; otherwise the call is skipped.
 * Constraints: period_ticks 0 is ignored.
 * Reference: Req: SRS012, plans/20261225_014957_library-tofix-closeout.md
 */
void dk_rt_after_rate_step(uint32_t period_ticks);

/* Schedule the rates; never returns. n is 1..DK_RT_MAX_RATES. */
void dk_rt_run(const dk_rt_rate_t *rates, uint32_t n);

#endif /* DK_RT_H */
