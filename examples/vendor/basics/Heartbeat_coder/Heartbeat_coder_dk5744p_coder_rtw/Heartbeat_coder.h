/*
 * Heartbeat_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Heartbeat_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:57:56 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Heartbeat_coder_h_
#define Heartbeat_coder_h_
#ifndef Heartbeat_coder_COMMON_INCLUDES_
#define Heartbeat_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                                 /* Heartbeat_coder_COMMON_INCLUDES_ */

#include "Heartbeat_coder_types.h"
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
  devkit_MPC5744P_coder_CanTran_T obj; /* '<S4>/CAN TX' */
  devkit_MPC5744P_coder_CanTran_T obj_b;/* '<S3>/CAN TX' */
  devkit_MPC5744P_coder_CanTran_T obj_k;/* '<S2>/CAN TX' */
  devkit_MPC5744P_coder_CanTran_T obj_h;/* '<S1>/CAN TX' */
  devkit_MPC5744P_coder_RgbLed__T obj_j;/* '<S5>/Red' */
  devkit_MPC5744P_coder_RgbLed__T obj_l;/* '<S5>/Green' */
  devkit_MPC5744P_coder_RgbLed__T obj_i;/* '<S5>/Blue' */
  uint32_T c;                          /* '<S2>/Counter' */
  uint16_T c_c;                        /* '<S1>/Counter' */
  uint8_T k;                           /* '<S5>/Phases' */
  uint8_T c_i;                         /* '<S4>/Counter' */
  uint8_T c_j;                         /* '<S3>/Counter' */
  boolean_T objisempty;                /* '<S5>/Red' */
  boolean_T objisempty_b;              /* '<S5>/Green' */
  boolean_T objisempty_bb;             /* '<S5>/Blue' */
  boolean_T objisempty_h;              /* '<S4>/CAN TX' */
  boolean_T objisempty_o;              /* '<S3>/CAN TX' */
  boolean_T objisempty_n;              /* '<S2>/CAN TX' */
  boolean_T objisempty_d;              /* '<S1>/CAN TX' */
} DW_Heartbeat_coder_T;

/* Real-time Model Data Structure */
struct tag_RTM_Heartbeat_coder_T {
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
  } Timing;
};

/* Block states (default storage) */
extern DW_Heartbeat_coder_T Heartbeat_coder_DW;

/* Model entry point functions */
extern void Heartbeat_coder_initialize(void);
extern void Heartbeat_coder_step0(void);/* Sample time: [0.005s, 0.0s] */
extern void Heartbeat_coder_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void Heartbeat_coder_step2(void);/* Sample time: [0.1s, 0.0s] */
extern void Heartbeat_coder_step3(void);/* Sample time: [0.125s, 0.0s] */
extern void Heartbeat_coder_step4(void);/* Sample time: [1.0s, 0.0s] */
extern void Heartbeat_coder_step5(void);/* Sample time: [2.0s, 0.0s] */
extern void Heartbeat_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Heartbeat_coder_T *const Heartbeat_coder_M;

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
 * '<Root>' : 'Heartbeat_coder'
 * '<S1>'   : 'Heartbeat_coder/Heartbeat_U16_Inc 100 ms'
 * '<S2>'   : 'Heartbeat_coder/Heartbeat_U32_Inc 10 ms'
 * '<S3>'   : 'Heartbeat_coder/Heartbeat_U8_Dec 2000 ms'
 * '<S4>'   : 'Heartbeat_coder/Heartbeat_U8_Inc 1000 ms'
 * '<S5>'   : 'Heartbeat_coder/LED tasks 125, 250, 500 ms'
 * '<S6>'   : 'Heartbeat_coder/Heartbeat_U16_Inc 100 ms/Counter'
 * '<S7>'   : 'Heartbeat_coder/Heartbeat_U32_Inc 10 ms/Counter'
 * '<S8>'   : 'Heartbeat_coder/Heartbeat_U8_Dec 2000 ms/Counter'
 * '<S9>'   : 'Heartbeat_coder/Heartbeat_U8_Inc 1000 ms/Counter'
 * '<S10>'  : 'Heartbeat_coder/LED tasks 125, 250, 500 ms/Phases'
 */
#endif                                 /* Heartbeat_coder_h_ */
