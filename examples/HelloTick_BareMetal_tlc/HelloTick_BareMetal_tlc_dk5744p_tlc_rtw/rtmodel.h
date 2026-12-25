/*
 *  rtmodel.h:
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloTick_BareMetal_tlc".
 *
 * Model version              : 18.2
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Fri Dec 25 11:02:33 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef rtmodel_h_
#define rtmodel_h_
#include "HelloTick_BareMetal_tlc.h"
#define GRTINTERFACE                   0

/* Macros generated for backwards compatibility  */
#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((void*) 0)
#endif

/* Model wrapper function */
/* Use this function only if you need to maintain compatibility with an existing static main program. */
extern void HelloTick_BareMetal_tlc_step(int_T tid);

#endif                                 /* rtmodel_h_ */
