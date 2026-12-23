/*
 * Interrupts_tlc.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Interrupts_tlc".
 *
 * Model version              : 1.1
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 11:27:41 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Interrupts_tlc_h_
#define Interrupts_tlc_h_
#ifndef Interrupts_tlc_COMMON_INCLUDES_
#define Interrupts_tlc_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#include "dk_blocks.h"
#include "dk_hal.h"
#endif                                 /* Interrupts_tlc_COMMON_INCLUDES_ */

#include "Interrupts_tlc_types.h"
#include <stddef.h>
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block signals (default storage) */
typedef struct {
  uint8_T RaiseSWI1;                   /* '<Root>/Raise SWI 1' */
  uint8_T Red;                         /* '<S1>/Red' */
  boolean_T Toboolean;                 /* '<Root>/To boolean' */
  boolean_T Not;                       /* '<S1>/Not' */
} B_Interrupts_tlc_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  int32_T clockTickCounter;            /* '<Root>/Every 500 ms' */
  boolean_T Last_DSTATE;               /* '<S1>/Last' */
} DW_Interrupts_tlc_T;

/* Parameters (default storage) */
struct P_Interrupts_tlc_T_ {
  real_T Every500ms_Amp;               /* Expression: 1
                                        * Referenced by: '<Root>/Every 500 ms'
                                        */
  real_T Every500ms_Period;            /* Expression: 50
                                        * Referenced by: '<Root>/Every 500 ms'
                                        */
  real_T Every500ms_Duty;              /* Expression: 1
                                        * Referenced by: '<Root>/Every 500 ms'
                                        */
  real_T Every500ms_PhaseDelay;        /* Expression: 0
                                        * Referenced by: '<Root>/Every 500 ms'
                                        */
  boolean_T Last_InitialCondition;     /* Expression: false
                                        * Referenced by: '<S1>/Last'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Interrupts_tlc_T {
  const char_T *errorStatus;
};

/* Block parameters (default storage) */
extern P_Interrupts_tlc_T Interrupts_tlc_P;

/* Block signals (default storage) */
extern B_Interrupts_tlc_T Interrupts_tlc_B;

/* Block states (default storage) */
extern DW_Interrupts_tlc_T Interrupts_tlc_DW;

/* Model entry point functions */
extern void Interrupts_tlc_initialize(void);
extern void Interrupts_tlc_step(void);
extern void Interrupts_tlc_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Interrupts_tlc_T *const Interrupts_tlc_M;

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
 * '<Root>' : 'Interrupts_tlc'
 * '<S1>'   : 'Interrupts_tlc/Toggle red LED'
 */
#endif                                 /* Interrupts_tlc_h_ */
