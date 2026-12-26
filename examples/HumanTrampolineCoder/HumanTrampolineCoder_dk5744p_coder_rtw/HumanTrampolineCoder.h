/*
 * HumanTrampolineCoder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HumanTrampolineCoder".
 *
 * Model version              : 1.4
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 14:21:25 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef HumanTrampolineCoder_h_
#define HumanTrampolineCoder_h_
#ifndef HumanTrampolineCoder_COMMON_INCLUDES_
#define HumanTrampolineCoder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                               /* HumanTrampolineCoder_COMMON_INCLUDES_ */

#include "HumanTrampolineCoder_types.h"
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

/* Block signals (default storage) */
typedef struct {
  real_T RT1;                          /* '<Root>/RT1' */
  real_T RT_g;                         /* '<Root>/RT' */
} B_HumanTrampolineCoder_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  devkit_MPC5744P_coder_RgbLed__T obj; /* '<Root>/Board RGB LED Channel1' */
  devkit_MPC5744P_coder_RgbLed__T obj_i;/* '<Root>/Board RGB LED Channel' */
  real_T RT1_Buffer0;                  /* '<Root>/RT1' */
  real_T RT_Buffer0;                   /* '<Root>/RT' */
  int32_T clockTickCounter;            /* '<Root>/Pulse Generator' */
  int32_T clockTickCounter_c;          /* '<Root>/Pulse Generator1' */
  boolean_T objisempty;                /* '<Root>/Board RGB LED Channel1' */
  boolean_T objisempty_g;              /* '<Root>/Board RGB LED Channel' */
} DW_HumanTrampolineCoder_T;

/* Parameters (default storage) */
struct P_HumanTrampolineCoder_T_ {
  real_T RT1_InitialCondition;         /* Expression: 0
                                        * Referenced by: '<Root>/RT1'
                                        */
  real_T RT_InitialCondition;          /* Expression: 0
                                        * Referenced by: '<Root>/RT'
                                        */
  real_T PulseGenerator_Amp;           /* Expression: 1
                                        * Referenced by: '<Root>/Pulse Generator'
                                        */
  real_T PulseGenerator_Period;     /* Computed Parameter: PulseGenerator_Period
                                     * Referenced by: '<Root>/Pulse Generator'
                                     */
  real_T PulseGenerator_Duty;         /* Computed Parameter: PulseGenerator_Duty
                                       * Referenced by: '<Root>/Pulse Generator'
                                       */
  real_T PulseGenerator_PhaseDelay;    /* Expression: 0
                                        * Referenced by: '<Root>/Pulse Generator'
                                        */
  real_T PulseGenerator1_Amp;          /* Expression: 1
                                        * Referenced by: '<Root>/Pulse Generator1'
                                        */
  real_T PulseGenerator1_Period;   /* Computed Parameter: PulseGenerator1_Period
                                    * Referenced by: '<Root>/Pulse Generator1'
                                    */
  real_T PulseGenerator1_Duty;       /* Computed Parameter: PulseGenerator1_Duty
                                      * Referenced by: '<Root>/Pulse Generator1'
                                      */
  real_T PulseGenerator1_PhaseDelay;   /* Expression: 0
                                        * Referenced by: '<Root>/Pulse Generator1'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_HumanTrampolineCoder_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint8_T TID[3];
      uint8_T cLimit[3];
    } TaskCounters;

    struct {
      uint8_T TID0_1;
      uint8_T TID0_2;
    } RateInteraction;
  } Timing;
};

/* Block parameters (default storage) */
extern P_HumanTrampolineCoder_T HumanTrampolineCoder_P;

/* Block signals (default storage) */
extern B_HumanTrampolineCoder_T HumanTrampolineCoder_B;

/* Block states (default storage) */
extern DW_HumanTrampolineCoder_T HumanTrampolineCoder_DW;

/* Model entry point functions */
extern void HumanTrampolineCoder_initialize(void);
extern void HumanTrampolineCoder_step0(void);/* Sample time: [0.01s, 0.0s] */
extern void HumanTrampolineCoder_step1(void);/* Sample time: [0.2s, 0.0s] */
extern void HumanTrampolineCoder_step2(void);/* Sample time: [1.0s, 0.0s] */
extern void HumanTrampolineCoder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_HumanTrampolineCoder_T *const HumanTrampolineCoder_M;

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
 * '<Root>' : 'HumanTrampolineCoder'
 */
#endif                                 /* HumanTrampolineCoder_h_ */
