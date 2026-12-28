/*
 * Purpose: Target-neutral interface between the generated main and the
 *   runtime (FreeRTOS or bare metal) linked with it.
 * Rationale: The generated main only describes the model's rates; how they
 *   are scheduled is the runtime's policy (plan decisions 1-4, 9, 10, 13).
 * Assumptions: rates[0] is the base (fastest) rate; each later rate's period
 *   is a whole multiple of the tick. The generated main checks this.
 * Constraints: Static storage only; at most DK_RT_MAX_RATES rates.
 * Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
 * Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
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
    const char *event;           /* DAQ event name, e.g. "event_10ms" */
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
} dk_rt_prof_t;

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

/* Run one step of rate idx, then dk_rt_rate_done; every runtime steps its rates through this. */
void dk_rt_rate_step(uint32_t idx, const dk_rt_rate_t *rate);

/* A step of rate idx has finished: raise its DAQ event. Weak; dk_xcp.c defines it when an XCP
 * server is linked, otherwise it does nothing. May run in the tick interrupt. */
void dk_rt_rate_done(uint32_t idx, const char *event);

/* Work run below every rate (XCP service). Weak; the default does nothing. */
void dk_rt_background(void);

/* Schedule the rates; never returns. n is 1..DK_RT_MAX_RATES. */
void dk_rt_run(const dk_rt_rate_t *rates, uint32_t n);

#endif /* DK_RT_H */
