/*
 * Hello_World_PLL_Interrupt_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Hello_World_PLL_Interrupt_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:58:55 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Hello_World_PLL_Interrupt_coder_h_
#define Hello_World_PLL_Interrupt_coder_h_
#ifndef Hello_World_PLL_Interrupt_coder_COMMON_INCLUDES_
#define Hello_World_PLL_Interrupt_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                    /* Hello_World_PLL_Interrupt_coder_COMMON_INCLUDES_ */

#include "Hello_World_PLL_Interrupt_coder_types.h"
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

#define Hello_World_PLL_Interrupt_coder_M (Hello_World_PLL_Interrupt_co_M)

/* Block states (default storage) for system '<Root>' */
typedef struct {
  devkit_MPC5744P_coder_Digital_T obj; /* '<S9>/PA[0]' */
  devkit_MPC5744P_coder_Digital_T obj_e;/* '<S1>/PC[14]' */
  devkit_MPC5744P_coder_Digital_T obj_ec;/* '<S1>/PC[10]' */
  devkit_MPC5744P_coder_RgbLed__T obj_j;/* '<S5>/Blue' */
  devkit_MPC5744P_coder_RgbLed__T obj_i;/* '<S4>/Green' */
  devkit_MPC5744P_coder_RgbLed__T obj_b;/* '<S2>/Red' */
  devkit_MPC5744P_coder_Softwar_T obj_g;/* '<S3>/Raise SWI 1' */
  devkit_MPC5744P_coder_Softw_p_T obj_k;/* '<S6>/SWI 1' */
  boolean_T Phase_DSTATE;              /* '<S9>/Phase' */
  boolean_T Phase_DSTATE_d;            /* '<S5>/Phase' */
  boolean_T Phase_DSTATE_c;            /* '<S4>/Phase' */
  boolean_T Phase_DSTATE_j;            /* '<S2>/Phase' */
  uint8_T n;                           /* '<S3>/Every 4th' */
  boolean_T objisempty;                /* '<S9>/PA[0]' */
  boolean_T objisempty_d;              /* '<S6>/SWI 1' */
  boolean_T objisempty_b;              /* '<S5>/Blue' */
  boolean_T objisempty_g;              /* '<S4>/Green' */
  boolean_T objisempty_bj;             /* '<S3>/Raise SWI 1' */
  boolean_T objisempty_m;              /* '<S2>/Red' */
  boolean_T objisempty_p;              /* '<S1>/PC[14]' */
  boolean_T objisempty_e;              /* '<S1>/PC[10]' */
} DW_Hello_World_PLL_Interrupt__T;

/* Parameters (default storage) */
struct P_Hello_World_PLL_Interrupt_c_T_ {
  uint32_T Constant_Value;             /* Computed Parameter: Constant_Value
                                        * Referenced by: '<S8>/Constant'
                                        */
  boolean_T Low_Value;                 /* Expression: false
                                        * Referenced by: '<S1>/Low'
                                        */
  boolean_T Phase_InitialCondition;    /* Expression: false
                                        * Referenced by: '<S2>/Phase'
                                        */
  boolean_T Phase_InitialCondition_e;  /* Expression: false
                                        * Referenced by: '<S4>/Phase'
                                        */
  boolean_T Phase_InitialCondition_p;  /* Expression: false
                                        * Referenced by: '<S5>/Phase'
                                        */
  boolean_T Phase_InitialCondition_f;  /* Expression: false
                                        * Referenced by: '<S9>/Phase'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Hello_World_PLL_Inter_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint16_T TID[4];
      uint16_T cLimit[4];
    } TaskCounters;
  } Timing;
};

/* Block parameters (default storage) */
extern P_Hello_World_PLL_Interrupt_c_T Hello_World_PLL_Interrupt_cod_P;

/* Block states (default storage) */
extern DW_Hello_World_PLL_Interrupt__T Hello_World_PLL_Interrupt_co_DW;

/* Model entry point functions */
extern void Hello_World_PLL_Interrupt_coder_initialize(void);
extern void Hello_World_PLL_Interrupt_coder_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void Hello_World_PLL_Interrupt_coder_step1(void);/* Sample time: [0.25s, 0.0s] */
extern void Hello_World_PLL_Interrupt_coder_step2(void);/* Sample time: [0.5s, 0.0s] */
extern void Hello_World_PLL_Interrupt_coder_step3(void);/* Sample time: [1.0s, 0.0s] */
extern void Hello_World_PLL_Interrupt_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Hello_World_PLL_Inte_T *const Hello_World_PLL_Interrupt_co_M;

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
 * '<Root>' : 'Hello_World_PLL_Interrupt_coder'
 * '<S1>'   : 'Hello_World_PLL_Interrupt_coder/PC10 and PC14 low'
 * '<S2>'   : 'Hello_World_PLL_Interrupt_coder/PIT0 handler 1000 ms'
 * '<S3>'   : 'Hello_World_PLL_Interrupt_coder/PIT0 raises SWI 1 every 4th'
 * '<S4>'   : 'Hello_World_PLL_Interrupt_coder/PIT1 handler 500 ms'
 * '<S5>'   : 'Hello_World_PLL_Interrupt_coder/PIT2 handler 250 ms'
 * '<S6>'   : 'Hello_World_PLL_Interrupt_coder/SW_INT_1 handler'
 * '<S7>'   : 'Hello_World_PLL_Interrupt_coder/PIT0 raises SWI 1 every 4th/Every 4th'
 * '<S8>'   : 'Hello_World_PLL_Interrupt_coder/SW_INT_1 handler/Taken'
 * '<S9>'   : 'Hello_World_PLL_Interrupt_coder/SW_INT_1 handler/Toggle PA0'
 */
#endif                                 /* Hello_World_PLL_Interrupt_coder_h_ */
