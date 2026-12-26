/*
 * Hello_World_PLL_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Hello_World_PLL_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:59:19 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Hello_World_PLL_coder_h_
#define Hello_World_PLL_coder_h_
#ifndef Hello_World_PLL_coder_COMMON_INCLUDES_
#define Hello_World_PLL_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                              /* Hello_World_PLL_coder_COMMON_INCLUDES_ */

#include "Hello_World_PLL_coder_types.h"
#include <stddef.h>
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmCounterLimit
#define rtmCounterLimit(rtm, idx)      ((rtm)->Timing.TaskCounters.cLimit[(idx)])
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmStepTask
#define rtmStepTask(rtm, idx)          ((rtm)->Timing.TaskCounters.TID[(idx)] == 0)
#endif

#ifndef rtmTaskCounter
#define rtmTaskCounter(rtm, idx)       ((rtm)->Timing.TaskCounters.TID[(idx)])
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  devkit_MPC5744P_coder_RgbLed__T obj; /* '<S1>/Red' */
  boolean_T objisempty;                /* '<S1>/Red' */
} DW_Hello_World_PLL_coder_T;

/* Parameters (default storage) */
struct P_Hello_World_PLL_coder_T_ {
  boolean_T On_Value;                  /* Expression: true
                                        * Referenced by: '<S1>/On'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Hello_World_PLL_coder_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint16_T TID[2];
      uint16_T cLimit[2];
    } TaskCounters;
  } Timing;
};

/* Block parameters (default storage) */
extern P_Hello_World_PLL_coder_T Hello_World_PLL_coder_P;

/* Block states (default storage) */
extern DW_Hello_World_PLL_coder_T Hello_World_PLL_coder_DW;

/* Model entry point functions */
extern void Hello_World_PLL_coder_initialize(void);
extern void Hello_World_PLL_coder_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void Hello_World_PLL_coder_step1(void);/* Sample time: [1.0s, 0.0s] */
extern void Hello_World_PLL_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Hello_World_PLL_code_T *const Hello_World_PLL_coder_M;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'Hello_World_PLL_coder'
 * '<S1>'   : 'Hello_World_PLL_coder/Red LED on'
 */
#endif                                 /* Hello_World_PLL_coder_h_ */
