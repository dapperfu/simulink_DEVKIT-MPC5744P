/*
 * HelloWorld2_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld2_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Tue Dec 22 22:31:00 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef HelloWorld2_coder_h_
#define HelloWorld2_coder_h_
#ifndef HelloWorld2_coder_COMMON_INCLUDES_
#define HelloWorld2_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                                 /* HelloWorld2_coder_COMMON_INCLUDES_ */

#include "HelloWorld2_coder_types.h"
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
  real32_T ToFast;                     /* '<S9>/ToFast' */
} B_HelloWorld2_coder_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  devkit_MPC5744P_coder_RgbLed__T obj; /* '<S4>/Red' */
  devkit_MPC5744P_coder_RgbLed__T obj_d;/* '<S2>/Green' */
  devkit_MPC5744P_coder_RgbLed__T obj_f;/* '<S1>/Blue' */
  devkit_MPC5744P_coder_CanRece_T obj_n;/* '<S1>/CanRx' */
  devkit_MPC5744P_coder_Potenti_T obj_g;/* '<S2>/Pot' */
  devkit_MPC5744P_coder_CanTran_T obj_b;/* '<S6>/TxSlow' */
  devkit_MPC5744P_coder_CanTran_T obj_o;/* '<S6>/TxRaw' */
  devkit_MPC5744P_coder_CanTran_T obj_k;/* '<S6>/TxFast' */
  devkit_MPC5744P_coder_CanTran_T obj_dl;/* '<S5>/TxSq' */
  devkit_MPC5744P_coder_CanTran_T obj_ds;/* '<S3>/TxHb' */
  devkit_MPC5744P_coder_UserSwi_T obj_h;/* '<S6>/SW1' */
  devkit_MPC5744P_coder_UserSwi_T obj_e;/* '<S4>/SW2' */
  devkit_MPC5744P_coder_XcpCan__T obj_m;/* '<Root>/XcpCan' */
  devkit_MPC5744P_coder_XcpUart_T obj_km;/* '<Root>/XcpUart' */
  real32_T StateFast_DSTATE;           /* '<S25>/StateFast' */
  real32_T StateSlow_DSTATE;           /* '<S25>/StateSlow' */
  real32_T ToFast_Buffer0;             /* '<S9>/ToFast' */
  real32_T phase;                      /* '<S9>/Blink' */
  uint8_T Output_DSTATE;               /* '<S12>/Output' */
  uint8_T Output_DSTATE_g;             /* '<S19>/Output' */
  boolean_T objisempty;                /* '<Root>/XcpUart' */
  boolean_T objisempty_f;              /* '<Root>/XcpCan' */
  boolean_T objisempty_o;              /* '<S6>/TxSlow' */
  boolean_T objisempty_h;              /* '<S6>/TxRaw' */
  boolean_T objisempty_d;              /* '<S6>/TxFast' */
  boolean_T objisempty_g;              /* '<S6>/SW1' */
  boolean_T objisempty_j;              /* '<S5>/TxSq' */
  boolean_T objisempty_c;              /* '<S4>/SW2' */
  boolean_T objisempty_b;              /* '<S4>/Red' */
  boolean_T objisempty_fr;             /* '<S3>/TxHb' */
  boolean_T objisempty_gu;             /* '<S2>/Pot' */
  boolean_T state;                     /* '<S9>/Blink' */
  boolean_T objisempty_p;              /* '<S2>/Green' */
  boolean_T objisempty_jn;             /* '<S1>/CanRx' */
  boolean_T last;                      /* '<S7>/Hold' */
  boolean_T objisempty_fk;             /* '<S1>/Blue' */
} DW_HelloWorld2_coder_T;

/* Parameters (default storage) */
struct P_HelloWorld2_coder_T_ {
  uint8_T High_const;                  /* Mask Parameter: High_const
                                        * Referenced by: '<S18>/Constant'
                                        */
  uint8_T Step_uplimit;                /* Mask Parameter: Step_uplimit
                                        * Referenced by: '<S21>/FixPt Switch'
                                        */
  uint8_T Counter_uplimit;             /* Mask Parameter: Counter_uplimit
                                        * Referenced by: '<S15>/FixPt Switch'
                                        */
  real32_T ToFast_InitialCondition;
                                  /* Computed Parameter: ToFast_InitialCondition
                                   * Referenced by: '<S9>/ToFast'
                                   */
  real32_T StateFast_InitialCondition; /* Expression: single(0)
                                        * Referenced by: '<S25>/StateFast'
                                        */
  real32_T StateSlow_InitialCondition; /* Expression: single(0)
                                        * Referenced by: '<S25>/StateSlow'
                                        */
  uint8_T Constant_Value;              /* Computed Parameter: Constant_Value
                                        * Referenced by: '<S15>/Constant'
                                        */
  uint8_T Constant_Value_g;            /* Computed Parameter: Constant_Value_g
                                        * Referenced by: '<S21>/Constant'
                                        */
  uint8_T Output_InitialCondition;/* Computed Parameter: Output_InitialCondition
                                   * Referenced by: '<S19>/Output'
                                   */
  uint8_T FixPtConstant_Value;        /* Computed Parameter: FixPtConstant_Value
                                       * Referenced by: '<S20>/FixPt Constant'
                                       */
  uint8_T FixPtConstant_Value_o;    /* Computed Parameter: FixPtConstant_Value_o
                                     * Referenced by: '<S14>/FixPt Constant'
                                     */
  uint8_T Output_InitialCondition_f;
                                /* Computed Parameter: Output_InitialCondition_f
                                 * Referenced by: '<S12>/Output'
                                 */
};

/* Real-time Model Data Structure */
struct tag_RTM_HelloWorld2_coder_T {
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
    } RateInteraction;
  } Timing;
};

/* Block parameters (default storage) */
extern P_HelloWorld2_coder_T HelloWorld2_coder_P;

/* Block signals (default storage) */
extern B_HelloWorld2_coder_T HelloWorld2_coder_B;

/* Block states (default storage) */
extern DW_HelloWorld2_coder_T HelloWorld2_coder_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T sw1Float;              /* '<S25>/ToSingle' */
extern real32_T sw1Filt1s;             /* '<S25>/AccFast' */
extern real32_T sw1Filt10s;            /* '<S25>/AccSlow' */
extern real32_T greenFreqHz;           /* '<S9>/PotToFreq' */
extern uint16_T potRaw;                /* '<S2>/Pot' */
extern uint8_T heartbeat;              /* '<S3>/ToU8' */
extern uint8_T sw1Raw;                 /* '<S6>/Sw1Raw' */
extern uint8_T squareWave;             /* '<S17>/ToU8' */
extern boolean_T sw2Pressed;           /* '<S4>/Pressed' */
extern boolean_T greenLed;             /* '<S9>/Blink' */
extern boolean_T blueCmd;              /* '<S7>/Hold' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T greenFreqHighHz;       /* Variable: greenFreqHighHz
                                        * Referenced by: '<S9>/High'
                                        */
extern real32_T greenFreqLowHz;        /* Variable: greenFreqLowHz
                                        * Referenced by: '<S9>/Low'
                                        */
extern real32_T tauFast;               /* Variable: tauFast
                                        * Referenced by: '<S25>/TauFast'
                                        */
extern real32_T tauSlow;               /* Variable: tauSlow
                                        * Referenced by: '<S25>/TauSlow'
                                        */

/* Model entry point functions */
extern void HelloWorld2_coder_initialize(void);
extern void HelloWorld2_coder_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void HelloWorld2_coder_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void HelloWorld2_coder_step2(void);/* Sample time: [0.05s, 0.0s] */
extern void HelloWorld2_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_HelloWorld2_coder_T *const HelloWorld2_coder_M;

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
 * '<Root>' : 'HelloWorld2_coder'
 * '<S1>'   : 'HelloWorld2_coder/BlueLed'
 * '<S2>'   : 'HelloWorld2_coder/GreenLed'
 * '<S3>'   : 'HelloWorld2_coder/Heartbeat'
 * '<S4>'   : 'HelloWorld2_coder/RedLed'
 * '<S5>'   : 'HelloWorld2_coder/SquareWave'
 * '<S6>'   : 'HelloWorld2_coder/Sw1Filters'
 * '<S7>'   : 'HelloWorld2_coder/BlueLed/BlueAlgorithm'
 * '<S8>'   : 'HelloWorld2_coder/BlueLed/BlueAlgorithm/Hold'
 * '<S9>'   : 'HelloWorld2_coder/GreenLed/GreenAlgorithm'
 * '<S10>'  : 'HelloWorld2_coder/GreenLed/GreenAlgorithm/Blink'
 * '<S11>'  : 'HelloWorld2_coder/GreenLed/GreenAlgorithm/PotToFreq'
 * '<S12>'  : 'HelloWorld2_coder/Heartbeat/Counter'
 * '<S13>'  : 'HelloWorld2_coder/Heartbeat/PackHb'
 * '<S14>'  : 'HelloWorld2_coder/Heartbeat/Counter/Increment Real World'
 * '<S15>'  : 'HelloWorld2_coder/Heartbeat/Counter/Wrap To Zero'
 * '<S16>'  : 'HelloWorld2_coder/SquareWave/PackSq'
 * '<S17>'  : 'HelloWorld2_coder/SquareWave/SquareAlgorithm'
 * '<S18>'  : 'HelloWorld2_coder/SquareWave/SquareAlgorithm/High'
 * '<S19>'  : 'HelloWorld2_coder/SquareWave/SquareAlgorithm/Step'
 * '<S20>'  : 'HelloWorld2_coder/SquareWave/SquareAlgorithm/Step/Increment Real World'
 * '<S21>'  : 'HelloWorld2_coder/SquareWave/SquareAlgorithm/Step/Wrap To Zero'
 * '<S22>'  : 'HelloWorld2_coder/Sw1Filters/PackFast'
 * '<S23>'  : 'HelloWorld2_coder/Sw1Filters/PackRaw'
 * '<S24>'  : 'HelloWorld2_coder/Sw1Filters/PackSlow'
 * '<S25>'  : 'HelloWorld2_coder/Sw1Filters/Sw1Algorithm'
 * '<S26>'  : 'HelloWorld2_coder/Sw1Filters/Sw1Algorithm/CoefFast'
 * '<S27>'  : 'HelloWorld2_coder/Sw1Filters/Sw1Algorithm/CoefSlow'
 */
#endif                                 /* HelloWorld2_coder_h_ */
