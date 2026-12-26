/*
 * Blink5_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Blink5_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:56:31 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Blink5_coder_h_
#define Blink5_coder_h_
#ifndef Blink5_coder_COMMON_INCLUDES_
#define Blink5_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                                 /* Blink5_coder_COMMON_INCLUDES_ */

#include "Blink5_coder_types.h"
#include <stddef.h>
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  devkit_MPC5744P_coder_Digital_T obj; /* '<S1>/PB[6]' */
  devkit_MPC5744P_coder_Digital_T obj_i;/* '<S1>/PA[8]' */
  devkit_MPC5744P_coder_Digital_T obj_j;/* '<S1>/PA[7]' */
  devkit_MPC5744P_coder_Digital_T obj_ix;/* '<S1>/PA[6]' */
  devkit_MPC5744P_coder_Digital_T obj_l;/* '<S1>/PA[5]' */
  devkit_MPC5744P_coder_Digital_T obj_jv;/* '<S1>/PA[4]' */
  devkit_MPC5744P_coder_RgbLed__T obj_o;/* '<S2>/Red' */
  devkit_MPC5744P_coder_RgbLed__T obj_g;/* '<S2>/Blue' */
  devkit_MPC5744P_coder_Potenti_T obj_lf;/* '<S2>/Pot' */
  uint32_T ms;                         /* '<S2>/Heart' */
  uint32_T duty;                       /* '<S2>/Heart' */
  uint32_T ms_j;                       /* '<S1>/Phases' */
  boolean_T objisempty;                /* '<S2>/Red' */
  boolean_T objisempty_m;              /* '<S2>/Pot' */
  boolean_T objisempty_b;              /* '<S2>/Blue' */
  boolean_T objisempty_n;              /* '<S1>/PB[6]' */
  boolean_T objisempty_g;              /* '<S1>/PA[8]' */
  boolean_T objisempty_j;              /* '<S1>/PA[7]' */
  boolean_T objisempty_bb;             /* '<S1>/PA[6]' */
  boolean_T objisempty_bs;             /* '<S1>/PA[5]' */
  boolean_T objisempty_a;              /* '<S1>/PA[4]' */
} DW_Blink5_coder_T;

/* Parameters (default storage) */
struct P_Blink5_coder_T_ {
  boolean_T Low_Value;                 /* Expression: false
                                        * Referenced by: '<S1>/Low'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Blink5_coder_T {
  const char_T *errorStatus;
};

/* Block parameters (default storage) */
extern P_Blink5_coder_T Blink5_coder_P;

/* Block states (default storage) */
extern DW_Blink5_coder_T Blink5_coder_DW;

/* Model entry point functions */
extern void Blink5_coder_initialize(void);
extern void Blink5_coder_step(void);
extern void Blink5_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Blink5_coder_T *const Blink5_coder_M;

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
 * '<Root>' : 'Blink5_coder'
 * '<S1>'   : 'Blink5_coder/Blink tasks'
 * '<S2>'   : 'Blink5_coder/Heart task 1 ms'
 * '<S3>'   : 'Blink5_coder/Blink tasks/Phases'
 * '<S4>'   : 'Blink5_coder/Heart task 1 ms/Heart'
 */
#endif                                 /* Blink5_coder_h_ */
