/*
 * HeartBeatCAN_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HeartBeatCAN_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 23:19:17 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef HeartBeatCAN_coder_h_
#define HeartBeatCAN_coder_h_
#ifndef HeartBeatCAN_coder_COMMON_INCLUDES_
#define HeartBeatCAN_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                                 /* HeartBeatCAN_coder_COMMON_INCLUDES_ */

#include "HeartBeatCAN_coder_types.h"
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
  uint32_T Rate20msto2ms;              /* '<Root>/Rate 20 ms to 2 ms' */
} B_HeartBeatCAN_coder_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  devkit_MPC5744P_coder_CanTran_T obj; /* '<S4>/CAN TX' */
  devkit_MPC5744P_coder_CanTran_T obj_i;/* '<S3>/CAN TX' */
  devkit_MPC5744P_coder_CanTran_T obj_n;/* '<S2>/CAN TX' */
  devkit_MPC5744P_coder_CanTran_T obj_h;/* '<S1>/CAN TX' */
  devkit_MPC5744P_coder_EtimerP_T obj_a;/* '<S5>/Green PWM' */
  devkit_MPC5744P_coder_Potenti_T obj_c;/* '<S6>/Pot' */
  devkit_MPC5744P_coder_RgbLed__T obj_nv;/* '<S7>/Red' */
  devkit_MPC5744P_coder_RgbLed__T obj_g;/* '<S7>/Blue' */
  uint32_T Rate20msto2ms_Buffer0;      /* '<Root>/Rate 20 ms to 2 ms' */
  uint32_T history[4];                 /* '<S6>/Rate' */
  uint32_T count;                      /* '<S6>/Rate' */
  uint32_T index;                      /* '<S6>/Rate' */
  uint32_T phase;                      /* '<S5>/Breath' */
  uint16_T c;                          /* '<S2>/Counter' */
  uint16_T c_l;                        /* '<S1>/Counter' */
  uint8_T c_e;                         /* '<S4>/Counter' */
  uint8_T c_a;                         /* '<S3>/Counter' */
  boolean_T objisempty;                /* '<S7>/Red' */
  boolean_T objisempty_l;              /* '<S7>/Blue' */
  boolean_T objisempty_c;              /* '<S6>/Pot' */
  boolean_T objisempty_n;              /* '<S5>/Green PWM' */
  boolean_T objisempty_b;              /* '<S4>/CAN TX' */
  boolean_T objisempty_g;              /* '<S3>/CAN TX' */
  boolean_T objisempty_bi;             /* '<S2>/CAN TX' */
  boolean_T objisempty_e;              /* '<S1>/CAN TX' */
} DW_HeartBeatCAN_coder_T;

/* Parameters (default storage) */
struct P_HeartBeatCAN_coder_T_ {
  uint32_T Rate20msto2ms_InitialCondition;/* Expression: uint32(65536)
                                           * Referenced by: '<Root>/Rate 20 ms to 2 ms'
                                           */
  boolean_T Off_Value;                 /* Expression: false
                                        * Referenced by: '<S7>/Off'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_HeartBeatCAN_coder_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint16_T TID[6];
      uint16_T cLimit[6];
    } TaskCounters;

    struct {
      uint16_T TID0_1;
    } RateInteraction;
  } Timing;
};

/* Block parameters (default storage) */
extern P_HeartBeatCAN_coder_T HeartBeatCAN_coder_P;

/* Block signals (default storage) */
extern B_HeartBeatCAN_coder_T HeartBeatCAN_coder_B;

/* Block states (default storage) */
extern DW_HeartBeatCAN_coder_T HeartBeatCAN_coder_DW;

/* Model entry point functions */
extern void HeartBeatCAN_coder_initialize(void);
extern void HeartBeatCAN_coder_step0(void);/* Sample time: [0.002s, 0.0s] */
extern void HeartBeatCAN_coder_step1(void);/* Sample time: [0.02s, 0.0s] */
extern void HeartBeatCAN_coder_step2(void);/* Sample time: [0.05s, 0.0s] */
extern void HeartBeatCAN_coder_step3(void);/* Sample time: [0.1s, 0.0s] */
extern void HeartBeatCAN_coder_step4(void);/* Sample time: [0.5s, 0.0s] */
extern void HeartBeatCAN_coder_step5(void);/* Sample time: [1.0s, 0.0s] */
extern void HeartBeatCAN_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_HeartBeatCAN_coder_T *const HeartBeatCAN_coder_M;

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
 * '<Root>' : 'HeartBeatCAN_coder'
 * '<S1>'   : 'HeartBeatCAN_coder/Heartbeat_U16_Dec 50 ms'
 * '<S2>'   : 'HeartBeatCAN_coder/Heartbeat_U16_Inc 100 ms'
 * '<S3>'   : 'HeartBeatCAN_coder/Heartbeat_U8_Dec 500 ms'
 * '<S4>'   : 'HeartBeatCAN_coder/Heartbeat_U8_Inc 1000 ms'
 * '<S5>'   : 'HeartBeatCAN_coder/LED task 2 ms'
 * '<S6>'   : 'HeartBeatCAN_coder/Pot task 20 ms'
 * '<S7>'   : 'HeartBeatCAN_coder/Red and blue off'
 * '<S8>'   : 'HeartBeatCAN_coder/Heartbeat_U16_Dec 50 ms/Counter'
 * '<S9>'   : 'HeartBeatCAN_coder/Heartbeat_U16_Inc 100 ms/Counter'
 * '<S10>'  : 'HeartBeatCAN_coder/Heartbeat_U8_Dec 500 ms/Counter'
 * '<S11>'  : 'HeartBeatCAN_coder/Heartbeat_U8_Inc 1000 ms/Counter'
 * '<S12>'  : 'HeartBeatCAN_coder/LED task 2 ms/Breath'
 * '<S13>'  : 'HeartBeatCAN_coder/Pot task 20 ms/Rate'
 */
#endif                                 /* HeartBeatCAN_coder_h_ */
