/*
 * xcpUart.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "xcpUart".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:59:55 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef xcpUart_h_
#define xcpUart_h_
#ifndef xcpUart_COMMON_INCLUDES_
#define xcpUart_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* xcpUart_COMMON_INCLUDES_ */

#include "xcpUart_types.h"
#include "rtGetNaN.h"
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
  devkit_MPC5744P_coder_RgbLed__T obj; /* '<S2>/RedLed' */
  devkit_MPC5744P_coder_RgbLed__T obj_h;/* '<S2>/GreenLed' */
  devkit_MPC5744P_coder_RgbLed__T obj_hb;/* '<S2>/BlueLed' */
  devkit_MPC5744P_coder_XcpUart_T obj_d;/* '<Root>/XcpUart' */
  real32_T PhaseDelay_DSTATE;          /* '<S8>/PhaseDelay' */
  uint8_T Output_DSTATE;               /* '<S5>/Output' */
  boolean_T objisempty;                /* '<Root>/XcpUart' */
  boolean_T objisempty_b;              /* '<S2>/RedLed' */
  boolean_T objisempty_d;              /* '<S2>/GreenLed' */
  boolean_T objisempty_e;              /* '<S2>/BlueLed' */
} DW_xcpUart_T;

/* Parameters (default storage) */
struct P_xcpUart_T_ {
  uint8_T Count_uplimit;               /* Mask Parameter: Count_uplimit
                                        * Referenced by: '<S7>/FixPt Switch'
                                        */
  real32_T PhaseDelay_InitialCondition;/* Expression: single(0)
                                        * Referenced by: '<S8>/PhaseDelay'
                                        */
  uint8_T Constant_Value;              /* Computed Parameter: Constant_Value
                                        * Referenced by: '<S7>/Constant'
                                        */
  uint8_T FixPtConstant_Value;        /* Computed Parameter: FixPtConstant_Value
                                       * Referenced by: '<S6>/FixPt Constant'
                                       */
  uint8_T Output_InitialCondition;/* Computed Parameter: Output_InitialCondition
                                   * Referenced by: '<S5>/Output'
                                   */
};

/* Real-time Model Data Structure */
struct tag_RTM_xcpUart_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint16_T TID[3];
      uint16_T cLimit[3];
    } TaskCounters;
  } Timing;
};

/* Block parameters (default storage) */
extern P_xcpUart_T xcpUart_P;

/* Block states (default storage) */
extern DW_xcpUart_T xcpUart_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T sineOut;               /* '<S8>/Scale' */
extern real32_T sinePhase;             /* '<S8>/PhaseStep' */
extern uint8_T counter;                /* '<S4>/ToU8' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T sineAmp;               /* Variable: sineAmp
                                        * Referenced by: '<S8>/Amp'
                                        */
extern real32_T sineFreqHz;            /* Variable: sineFreqHz
                                        * Referenced by: '<S8>/Freq'
                                        */
extern boolean_T blueLedOn;            /* Variable: blueLedOn
                                        * Referenced by: '<S2>/BlueOn'
                                        */
extern boolean_T greenLedOn;           /* Variable: greenLedOn
                                        * Referenced by: '<S2>/GreenOn'
                                        */
extern boolean_T redLedOn;             /* Variable: redLedOn
                                        * Referenced by: '<S2>/RedOn'
                                        */

/* Model entry point functions */
extern void xcpUart_initialize(void);
extern void xcpUart_step0(void);       /* Sample time: [0.001s, 0.0s] */
extern void xcpUart_step1(void);       /* Sample time: [0.05s, 0.0s] */
extern void xcpUart_step2(void);       /* Sample time: [1.0s, 0.0s] */
extern void xcpUart_terminate(void);

/* Real-time Model object */
extern RT_MODEL_xcpUart_T *const xcpUart_M;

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
 * '<Root>' : 'xcpUart'
 * '<S1>'   : 'xcpUart/Counter'
 * '<S2>'   : 'xcpUart/Leds'
 * '<S3>'   : 'xcpUart/Sine'
 * '<S4>'   : 'xcpUart/Counter/CounterAlgorithm'
 * '<S5>'   : 'xcpUart/Counter/CounterAlgorithm/Count'
 * '<S6>'   : 'xcpUart/Counter/CounterAlgorithm/Count/Increment Real World'
 * '<S7>'   : 'xcpUart/Counter/CounterAlgorithm/Count/Wrap To Zero'
 * '<S8>'   : 'xcpUart/Sine/SineAlgorithm'
 * '<S9>'   : 'xcpUart/Sine/SineAlgorithm/PhaseStep'
 */
#endif                                 /* xcpUart_h_ */
