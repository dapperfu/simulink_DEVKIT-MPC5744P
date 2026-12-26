/*
 * HelloTick_BareMetal_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloTick_BareMetal_coder".
 *
 * Model version              : 18.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:51:26 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef HelloTick_BareMetal_coder_h_
#define HelloTick_BareMetal_coder_h_
#ifndef HelloTick_BareMetal_coder_COMMON_INCLUDES_
#define HelloTick_BareMetal_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                          /* HelloTick_BareMetal_coder_COMMON_INCLUDES_ */

#include "HelloTick_BareMetal_coder_types.h"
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
  devkit_MPC5744P_coder_RgbLed__T obj; /* '<S4>/LED' */
  devkit_MPC5744P_coder_RgbLed__T obj_l;/* '<S2>/LED' */
  devkit_MPC5744P_coder_RgbLed__T obj_g;/* '<S1>/LED' */
  devkit_MPC5744P_coder_Potenti_T obj_j;/* '<S3>/Pot' */
  devkit_MPC5744P_coder_XcpCan__T obj_k;/* '<Root>/XcpCan' */
  real32_T state;                      /* '<S3>/Lowpass' */
  boolean_T State_DSTATE;              /* '<S1>/State' */
  boolean_T State_DSTATE_b;            /* '<S2>/State' */
  boolean_T State_DSTATE_d;            /* '<S4>/State' */
  boolean_T objisempty;                /* '<Root>/XcpCan' */
  boolean_T objisempty_h;              /* '<S4>/LED' */
  boolean_T objisempty_k;              /* '<S3>/Pot' */
  boolean_T state_not_empty;           /* '<S3>/Lowpass' */
  boolean_T objisempty_f;              /* '<S2>/LED' */
  boolean_T objisempty_b;              /* '<S1>/LED' */
} DW_HelloTick_BareMetal_coder_T;

/* Parameters (default storage) */
struct P_HelloTick_BareMetal_coder_T_ {
  real_T TwoPi_Gain;                   /* Expression: 2*pi
                                        * Referenced by: '<S5>/TwoPi'
                                        */
  boolean_T State_InitialCondition;    /* Expression: false
                                        * Referenced by: '<S1>/State'
                                        */
  boolean_T State_InitialCondition_b;  /* Expression: false
                                        * Referenced by: '<S2>/State'
                                        */
  boolean_T State_InitialCondition_i;  /* Expression: false
                                        * Referenced by: '<S4>/State'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_HelloTick_BareMetal_c_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick3;
    uint32_T clockTickH3;
    struct {
      uint16_T TID[4];
      uint16_T cLimit[4];
    } TaskCounters;
  } Timing;
};

/* Block parameters (default storage) */
extern P_HelloTick_BareMetal_coder_T HelloTick_BareMetal_coder_P;

/* Block states (default storage) */
extern DW_HelloTick_BareMetal_coder_T HelloTick_BareMetal_coder_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T pot;                   /* '<S3>/Counts' */
extern real32_T sine;                  /* '<S5>/Scale' */
extern real32_T potFiltered;           /* '<S3>/Lowpass' */
extern boolean_T blueLed;              /* '<S1>/Gate' */
extern boolean_T greenLed;             /* '<S2>/Gate' */
extern boolean_T redLed;               /* '<S4>/Gate' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T sineAmp;               /* Variable: sineAmp
                                        * Referenced by: '<S5>/Amp'
                                        */
extern real32_T sineFreqHz;            /* Variable: sineFreqHz
                                        * Referenced by: '<S5>/Freq'
                                        */
extern real32_T tau;                   /* Variable: tau
                                        * Referenced by: '<S3>/Tau'
                                        */
extern boolean_T blueEnable;           /* Variable: blueEnable
                                        * Referenced by: '<S1>/Enable'
                                        */
extern boolean_T greenEnable;          /* Variable: greenEnable
                                        * Referenced by: '<S2>/Enable'
                                        */
extern boolean_T redEnable;            /* Variable: redEnable
                                        * Referenced by: '<S4>/Enable'
                                        */

/* Model entry point functions */
extern void HelloTick_BareMetal_coder_initialize(void);
extern void HelloTick_BareMetal_coder_step0(void);/* Sample time: [5e-05s, 0.0s] */
extern void HelloTick_BareMetal_coder_step1(void);/* Sample time: [0.0005s, 0.0s] */
extern void HelloTick_BareMetal_coder_step2(void);/* Sample time: [0.005s, 0.0s] */
extern void HelloTick_BareMetal_coder_step3(void);/* Sample time: [0.01s, 0.0s] */
extern void HelloTick_BareMetal_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_HelloTick_BareMetal__T *const HelloTick_BareMetal_coder_M;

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
 * '<Root>' : 'HelloTick_BareMetal_coder'
 * '<S1>'   : 'HelloTick_BareMetal_coder/BlueBlink'
 * '<S2>'   : 'HelloTick_BareMetal_coder/GreenBlink'
 * '<S3>'   : 'HelloTick_BareMetal_coder/Potentiometer'
 * '<S4>'   : 'HelloTick_BareMetal_coder/RedBlink'
 * '<S5>'   : 'HelloTick_BareMetal_coder/Sine'
 * '<S6>'   : 'HelloTick_BareMetal_coder/Potentiometer/Lowpass'
 */
#endif                                 /* HelloTick_BareMetal_coder_h_ */
