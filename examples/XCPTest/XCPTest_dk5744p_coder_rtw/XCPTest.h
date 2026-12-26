/*
 * XCPTest.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "XCPTest".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:53:10 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef XCPTest_h_
#define XCPTest_h_
#ifndef XCPTest_COMMON_INCLUDES_
#define XCPTest_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* XCPTest_COMMON_INCLUDES_ */

#include "XCPTest_types.h"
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
  devkit_MPC5744P_coder_CanTran_T obj; /* '<S1>/TxHb' */
  devkit_MPC5744P_coder_RgbLed__T obj_n;/* '<S2>/RedLed' */
  devkit_MPC5744P_coder_RgbLed__T obj_h;/* '<S2>/GreenLed' */
  devkit_MPC5744P_coder_RgbLed__T obj_h5;/* '<S2>/BlueLed' */
  devkit_MPC5744P_coder_Flexpwm_T obj_i;/* '<S3>/Pwm2Out' */
  devkit_MPC5744P_coder_Flexpwm_T obj_na;/* '<S3>/Pwm1Out' */
  devkit_MPC5744P_coder_Flexpwm_T obj_g;/* '<S3>/Pwm0Out' */
  devkit_MPC5744P_coder_XcpCan__T obj_b;/* '<Root>/XcpCan' */
  devkit_MPC5744P_coder_XcpUart_T obj_o;/* '<Root>/XcpUart' */
  real32_T PhaseDelay_DSTATE;          /* '<S16>/PhaseDelay' */
  uint8_T Output_DSTATE;               /* '<S12>/Output' */
  uint8_T Output_DSTATE_e;             /* '<S7>/Output' */
  boolean_T objisempty;                /* '<Root>/XcpUart' */
  boolean_T objisempty_d;              /* '<Root>/XcpCan' */
  boolean_T objisempty_c;              /* '<S3>/Pwm2Out' */
  boolean_T objisempty_o;              /* '<S3>/Pwm1Out' */
  boolean_T objisempty_g;              /* '<S3>/Pwm0Out' */
  boolean_T objisempty_b;              /* '<S2>/RedLed' */
  boolean_T objisempty_do;             /* '<S2>/GreenLed' */
  boolean_T objisempty_i;              /* '<S2>/BlueLed' */
  boolean_T objisempty_m;              /* '<S1>/TxHb' */
} DW_XCPTest_T;

/* Parameters (default storage) */
struct P_XCPTest_T_ {
  uint8_T High_const;                  /* Mask Parameter: High_const
                                        * Referenced by: '<S11>/Constant'
                                        */
  uint8_T Counter_uplimit;             /* Mask Parameter: Counter_uplimit
                                        * Referenced by: '<S9>/FixPt Switch'
                                        */
  uint8_T Step_uplimit;                /* Mask Parameter: Step_uplimit
                                        * Referenced by: '<S14>/FixPt Switch'
                                        */
  real32_T DutyLimit0_UpperSat;       /* Computed Parameter: DutyLimit0_UpperSat
                                       * Referenced by: '<S15>/DutyLimit0'
                                       */
  real32_T DutyLimit0_LowerSat;       /* Computed Parameter: DutyLimit0_LowerSat
                                       * Referenced by: '<S15>/DutyLimit0'
                                       */
  real32_T DutyLimit1_UpperSat;       /* Computed Parameter: DutyLimit1_UpperSat
                                       * Referenced by: '<S15>/DutyLimit1'
                                       */
  real32_T DutyLimit1_LowerSat;       /* Computed Parameter: DutyLimit1_LowerSat
                                       * Referenced by: '<S15>/DutyLimit1'
                                       */
  real32_T DutyLimit2_UpperSat;       /* Computed Parameter: DutyLimit2_UpperSat
                                       * Referenced by: '<S15>/DutyLimit2'
                                       */
  real32_T DutyLimit2_LowerSat;       /* Computed Parameter: DutyLimit2_LowerSat
                                       * Referenced by: '<S15>/DutyLimit2'
                                       */
  real32_T PhaseDelay_InitialCondition;/* Expression: single(0)
                                        * Referenced by: '<S16>/PhaseDelay'
                                        */
  uint32_T FreqLimit0_UpperSat;       /* Computed Parameter: FreqLimit0_UpperSat
                                       * Referenced by: '<S15>/FreqLimit0'
                                       */
  uint32_T FreqLimit0_LowerSat;       /* Computed Parameter: FreqLimit0_LowerSat
                                       * Referenced by: '<S15>/FreqLimit0'
                                       */
  uint32_T FreqLimit1_UpperSat;       /* Computed Parameter: FreqLimit1_UpperSat
                                       * Referenced by: '<S15>/FreqLimit1'
                                       */
  uint32_T FreqLimit1_LowerSat;       /* Computed Parameter: FreqLimit1_LowerSat
                                       * Referenced by: '<S15>/FreqLimit1'
                                       */
  uint32_T FreqLimit2_UpperSat;       /* Computed Parameter: FreqLimit2_UpperSat
                                       * Referenced by: '<S15>/FreqLimit2'
                                       */
  uint32_T FreqLimit2_LowerSat;       /* Computed Parameter: FreqLimit2_LowerSat
                                       * Referenced by: '<S15>/FreqLimit2'
                                       */
  uint8_T Constant_Value;              /* Computed Parameter: Constant_Value
                                        * Referenced by: '<S9>/Constant'
                                        */
  uint8_T FixPtConstant_Value;        /* Computed Parameter: FixPtConstant_Value
                                       * Referenced by: '<S8>/FixPt Constant'
                                       */
  uint8_T Output_InitialCondition;/* Computed Parameter: Output_InitialCondition
                                   * Referenced by: '<S7>/Output'
                                   */
  uint8_T Constant_Value_j;            /* Computed Parameter: Constant_Value_j
                                        * Referenced by: '<S14>/Constant'
                                        */
  uint8_T Output_InitialCondition_g;
                                /* Computed Parameter: Output_InitialCondition_g
                                 * Referenced by: '<S12>/Output'
                                 */
  uint8_T FixPtConstant_Value_c;    /* Computed Parameter: FixPtConstant_Value_c
                                     * Referenced by: '<S13>/FixPt Constant'
                                     */
};

/* Real-time Model Data Structure */
struct tag_RTM_XCPTest_T {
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
extern P_XCPTest_T XCPTest_P;

/* Block states (default storage) */
extern DW_XCPTest_T XCPTest_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T sineOut;               /* '<S16>/Scale' */
extern real32_T sinePhase;             /* '<S16>/PhaseStep' */
extern uint8_T pwm2Status;             /* '<S3>/Pwm2Out' */
extern uint8_T pwm1Status;             /* '<S3>/Pwm1Out' */
extern uint8_T pwm0Status;             /* '<S3>/Pwm0Out' */
extern uint8_T heartbeat;              /* '<S5>/ToU8' */
extern boolean_T greenLed;             /* '<S10>/Gate' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T pwm0Duty;              /* Variable: pwm0Duty
                                        * Referenced by: '<S3>/pwm0Duty'
                                        */
extern real32_T pwm1Duty;              /* Variable: pwm1Duty
                                        * Referenced by: '<S3>/pwm1Duty'
                                        */
extern real32_T pwm2Duty;              /* Variable: pwm2Duty
                                        * Referenced by: '<S3>/pwm2Duty'
                                        */
extern real32_T sineAmp;               /* Variable: sineAmp
                                        * Referenced by: '<S16>/Amp'
                                        */
extern real32_T sineFreqHz;            /* Variable: sineFreqHz
                                        * Referenced by: '<S16>/Freq'
                                        */
extern uint32_T pwm0FreqHz;            /* Variable: pwm0FreqHz
                                        * Referenced by: '<S3>/pwm0Freq'
                                        */
extern uint32_T pwm1FreqHz;            /* Variable: pwm1FreqHz
                                        * Referenced by: '<S3>/pwm1Freq'
                                        */
extern uint32_T pwm2FreqHz;            /* Variable: pwm2FreqHz
                                        * Referenced by: '<S3>/pwm2Freq'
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
extern void XCPTest_initialize(void);
extern void XCPTest_step0(void);       /* Sample time: [0.001s, 0.0s] */
extern void XCPTest_step1(void);       /* Sample time: [0.05s, 0.0s] */
extern void XCPTest_step2(void);       /* Sample time: [1.0s, 0.0s] */
extern void XCPTest_terminate(void);

/* Real-time Model object */
extern RT_MODEL_XCPTest_T *const XCPTest_M;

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
 * '<Root>' : 'XCPTest'
 * '<S1>'   : 'XCPTest/Heartbeat'
 * '<S2>'   : 'XCPTest/Leds'
 * '<S3>'   : 'XCPTest/Pwm'
 * '<S4>'   : 'XCPTest/Sine'
 * '<S5>'   : 'XCPTest/Heartbeat/HeartbeatAlgorithm'
 * '<S6>'   : 'XCPTest/Heartbeat/PackHb'
 * '<S7>'   : 'XCPTest/Heartbeat/HeartbeatAlgorithm/Counter'
 * '<S8>'   : 'XCPTest/Heartbeat/HeartbeatAlgorithm/Counter/Increment Real World'
 * '<S9>'   : 'XCPTest/Heartbeat/HeartbeatAlgorithm/Counter/Wrap To Zero'
 * '<S10>'  : 'XCPTest/Leds/GreenBlink'
 * '<S11>'  : 'XCPTest/Leds/GreenBlink/High'
 * '<S12>'  : 'XCPTest/Leds/GreenBlink/Step'
 * '<S13>'  : 'XCPTest/Leds/GreenBlink/Step/Increment Real World'
 * '<S14>'  : 'XCPTest/Leds/GreenBlink/Step/Wrap To Zero'
 * '<S15>'  : 'XCPTest/Pwm/PwmLimits'
 * '<S16>'  : 'XCPTest/Sine/SineAlgorithm'
 * '<S17>'  : 'XCPTest/Sine/SineAlgorithm/PhaseStep'
 */
#endif                                 /* XCPTest_h_ */
