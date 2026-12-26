/*
 * HelloWorld_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld_coder".
 *
 * Model version              : 18.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:52:33 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef HelloWorld_coder_h_
#define HelloWorld_coder_h_
#ifndef HelloWorld_coder_COMMON_INCLUDES_
#define HelloWorld_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* HelloWorld_coder_COMMON_INCLUDES_ */

#include "HelloWorld_coder_types.h"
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
  uint16_T counter50;                  /* '<S7>/Output' */
  uint16_T potRaw;                     /* '<S5>/Pot' */
  uint8_T greenDuty;                   /* '<S5>/Duty' */
  uint8_T buttonsPacked;               /* '<S2>/Pack' */
  uint8_T greenDuty_p;                 /* '<S5>/Duty' */
  uint8_T counter500;                  /* '<S10>/Output' */
  boolean_T sw2Pressed;                /* '<S2>/SW2Bool' */
  boolean_T sw1Pressed;                /* '<S2>/SW1Bool' */
} B_HelloWorld_coder_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  devkit_MPC5744P_coder_RgbLed__T obj; /* '<S6>/LED' */
  devkit_MPC5744P_coder_RgbLed__T obj_c;/* '<S5>/Green' */
  devkit_MPC5744P_coder_RgbLed__T obj_l;/* '<S1>/LED' */
  devkit_MPC5744P_coder_CanTran_T obj_b;/* '<S5>/CanTx' */
  devkit_MPC5744P_coder_CanTran_T obj_e;/* '<S4>/CanTx' */
  devkit_MPC5744P_coder_CanTran_T obj_f;/* '<S3>/CanTx' */
  devkit_MPC5744P_coder_CanTran_T obj_ep;/* '<S2>/CanTx' */
  devkit_MPC5744P_coder_UserSwi_T obj_n;/* '<S2>/SW2' */
  devkit_MPC5744P_coder_UserSwi_T obj_lo;/* '<S2>/SW1' */
  devkit_MPC5744P_coder_Potenti_T obj_h;/* '<S5>/Pot' */
  uint16_T Output_DSTATE;              /* '<S7>/Output' */
  uint8_T Output_DSTATE_c;             /* '<S13>/Output' */
  uint8_T Output_DSTATE_cc;            /* '<S10>/Output' */
  boolean_T State_DSTATE;              /* '<S1>/State' */
  boolean_T State_DSTATE_d;            /* '<S6>/State' */
  uint8_T greenDuty_Buffer0;           /* synthesized block */
  boolean_T objisempty;                /* '<S6>/LED' */
  boolean_T objisempty_d;              /* '<S5>/Pot' */
  boolean_T objisempty_c;              /* '<S5>/Green' */
  boolean_T objisempty_l;              /* '<S5>/CanTx' */
  boolean_T objisempty_e;              /* '<S4>/CanTx' */
  boolean_T objisempty_p;              /* '<S3>/CanTx' */
  boolean_T objisempty_a;              /* '<S2>/SW2' */
  boolean_T objisempty_b;              /* '<S2>/SW1' */
  boolean_T objisempty_m;              /* '<S2>/CanTx' */
  boolean_T objisempty_f;              /* '<S1>/LED' */
} DW_HelloWorld_coder_T;

/* Parameters (default storage) */
struct P_HelloWorld_coder_T_ {
  uint16_T Counter_uplimit;            /* Mask Parameter: Counter_uplimit
                                        * Referenced by: '<S9>/FixPt Switch'
                                        */
  uint8_T PwmCount_uplimit;            /* Mask Parameter: PwmCount_uplimit
                                        * Referenced by: '<S15>/FixPt Switch'
                                        */
  uint8_T Counter_uplimit_c;           /* Mask Parameter: Counter_uplimit_c
                                        * Referenced by: '<S12>/FixPt Switch'
                                        */
  real_T Scale_Gain;                   /* Expression: 10/4096
                                        * Referenced by: '<S5>/Scale'
                                        */
  uint16_T Constant_Value;             /* Computed Parameter: Constant_Value
                                        * Referenced by: '<S9>/Constant'
                                        */
  uint16_T Output_InitialCondition;
                                  /* Computed Parameter: Output_InitialCondition
                                   * Referenced by: '<S7>/Output'
                                   */
  uint16_T FixPtConstant_Value;       /* Computed Parameter: FixPtConstant_Value
                                       * Referenced by: '<S8>/FixPt Constant'
                                       */
  boolean_T State_InitialCondition;    /* Expression: false
                                        * Referenced by: '<S1>/State'
                                        */
  boolean_T State_InitialCondition_i;  /* Expression: false
                                        * Referenced by: '<S6>/State'
                                        */
  uint8_T Constant_Value_d;            /* Computed Parameter: Constant_Value_d
                                        * Referenced by: '<S12>/Constant'
                                        */
  uint8_T Constant_Value_e;            /* Computed Parameter: Constant_Value_e
                                        * Referenced by: '<S15>/Constant'
                                        */
  uint8_T Output_InitialCondition_c;
                                /* Computed Parameter: Output_InitialCondition_c
                                 * Referenced by: '<S13>/Output'
                                 */
  uint8_T greenDuty_InitialCondition;
                               /* Computed Parameter: greenDuty_InitialCondition
                                * Referenced by:
                                */
  uint8_T FixPtConstant_Value_i;    /* Computed Parameter: FixPtConstant_Value_i
                                     * Referenced by: '<S14>/FixPt Constant'
                                     */
  uint8_T Bit1_Gain;                   /* Computed Parameter: Bit1_Gain
                                        * Referenced by: '<S2>/Bit1'
                                        */
  uint8_T Pad_Value[7];                /* Expression: zeros(7,1,'uint8')
                                        * Referenced by: '<S2>/Pad'
                                        */
  uint8_T Pad_Value_m[6];              /* Expression: zeros(6,1,'uint8')
                                        * Referenced by: '<S3>/Pad'
                                        */
  uint8_T Pad_Value_mf[6];             /* Expression: zeros(6,1,'uint8')
                                        * Referenced by: '<S5>/Pad'
                                        */
  uint8_T Output_InitialCondition_o;
                                /* Computed Parameter: Output_InitialCondition_o
                                 * Referenced by: '<S10>/Output'
                                 */
  uint8_T Pad_Value_b[7];              /* Expression: zeros(7,1,'uint8')
                                        * Referenced by: '<S4>/Pad'
                                        */
  uint8_T FixPtConstant_Value_p;    /* Computed Parameter: FixPtConstant_Value_p
                                     * Referenced by: '<S11>/FixPt Constant'
                                     */
};

/* Real-time Model Data Structure */
struct tag_RTM_HelloWorld_coder_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint16_T TID[5];
      uint16_T cLimit[5];
    } TaskCounters;

    struct {
      uint16_T TID0_2;
    } RateInteraction;
  } Timing;
};

/* Block parameters (default storage) */
extern P_HelloWorld_coder_T HelloWorld_coder_P;

/* Block signals (default storage) */
extern B_HelloWorld_coder_T HelloWorld_coder_B;

/* Block states (default storage) */
extern DW_HelloWorld_coder_T HelloWorld_coder_DW;

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern boolean_T BlueEnable;           /* Variable: BlueEnable
                                        * Referenced by: '<S1>/Enable'
                                        */
extern boolean_T RedEnable;            /* Variable: RedEnable
                                        * Referenced by: '<S6>/Enable'
                                        */

/* Model entry point functions */
extern void HelloWorld_coder_initialize(void);
extern void HelloWorld_coder_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void HelloWorld_coder_step1(void);/* Sample time: [0.05s, 0.0s] */
extern void HelloWorld_coder_step2(void);/* Sample time: [0.1s, 0.0s] */
extern void HelloWorld_coder_step3(void);/* Sample time: [0.25s, 0.0s] */
extern void HelloWorld_coder_step4(void);/* Sample time: [0.5s, 0.0s] */
extern void HelloWorld_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_HelloWorld_coder_T *const HelloWorld_coder_M;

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
 * '<Root>' : 'HelloWorld_coder'
 * '<S1>'   : 'HelloWorld_coder/BlueBlink'
 * '<S2>'   : 'HelloWorld_coder/Buttons'
 * '<S3>'   : 'HelloWorld_coder/Heartbeat50'
 * '<S4>'   : 'HelloWorld_coder/Heartbeat500'
 * '<S5>'   : 'HelloWorld_coder/Potentiometer'
 * '<S6>'   : 'HelloWorld_coder/RedBlink'
 * '<S7>'   : 'HelloWorld_coder/Heartbeat50/Counter'
 * '<S8>'   : 'HelloWorld_coder/Heartbeat50/Counter/Increment Real World'
 * '<S9>'   : 'HelloWorld_coder/Heartbeat50/Counter/Wrap To Zero'
 * '<S10>'  : 'HelloWorld_coder/Heartbeat500/Counter'
 * '<S11>'  : 'HelloWorld_coder/Heartbeat500/Counter/Increment Real World'
 * '<S12>'  : 'HelloWorld_coder/Heartbeat500/Counter/Wrap To Zero'
 * '<S13>'  : 'HelloWorld_coder/Potentiometer/PwmCount'
 * '<S14>'  : 'HelloWorld_coder/Potentiometer/PwmCount/Increment Real World'
 * '<S15>'  : 'HelloWorld_coder/Potentiometer/PwmCount/Wrap To Zero'
 */
#endif                                 /* HelloWorld_coder_h_ */
