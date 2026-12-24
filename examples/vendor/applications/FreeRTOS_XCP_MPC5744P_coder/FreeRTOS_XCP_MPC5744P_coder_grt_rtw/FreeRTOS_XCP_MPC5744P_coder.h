/*
 * FreeRTOS_XCP_MPC5744P_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "FreeRTOS_XCP_MPC5744P_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 18:54:35 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef FreeRTOS_XCP_MPC5744P_coder_h_
#define FreeRTOS_XCP_MPC5744P_coder_h_
#ifndef FreeRTOS_XCP_MPC5744P_coder_COMMON_INCLUDES_
#define FreeRTOS_XCP_MPC5744P_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                        /* FreeRTOS_XCP_MPC5744P_coder_COMMON_INCLUDES_ */

#include "FreeRTOS_XCP_MPC5744P_coder_types.h"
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
  devkit_MPC5744P_coder_RgbLed__T obj; /* '<S1>/Red' */
  devkit_MPC5744P_coder_RgbLed__T obj_e;/* '<S1>/Green' */
  devkit_MPC5744P_coder_RgbLed__T obj_b;/* '<S1>/Blue' */
  devkit_MPC5744P_coder_CanTran_T obj_j;/* '<S2>/CAN 0x100' */
  devkit_MPC5744P_coder_CanTran_T obj_a;/* '<S1>/CAN 0x101' */
  devkit_MPC5744P_coder_Potenti_T obj_g;/* '<S1>/Pot' */
  devkit_MPC5744P_coder_UartTra_T obj_jv;/* '<S5>/UART TX' */
  devkit_MPC5744P_coder_XcpCan__T obj_h;/* '<Root>/XcpCan' */
  uint8_T v;                           /* '<S2>/Counter' */
  boolean_T objisempty;                /* '<Root>/XcpCan' */
  boolean_T objisempty_b;              /* '<S5>/UART TX' */
  boolean_T first;                     /* '<S2>/Counter' */
  boolean_T objisempty_j;              /* '<S2>/CAN 0x100' */
  boolean_T objisempty_o;              /* '<S1>/Red' */
  boolean_T objisempty_bj;             /* '<S1>/Pot' */
  boolean_T objisempty_g;              /* '<S1>/Green' */
  boolean_T objisempty_d;              /* '<S1>/CAN 0x101' */
  boolean_T objisempty_l;              /* '<S1>/Blue' */
} DW_FreeRTOS_XCP_MPC5744P_code_T;

/* Real-time Model Data Structure */
struct tag_RTM_FreeRTOS_XCP_MPC5744P_T {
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

/* Block states (default storage) */
extern DW_FreeRTOS_XCP_MPC5744P_code_T FreeRTOS_XCP_MPC5744P_coder_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern uint16_T adc_raw;               /* '<S1>/Raw' */
extern uint8_T counter;                /* '<S2>/Counter' */
extern uint8_T led_color;              /* '<S1>/Colour' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern uint8_T led_blue_enable;        /* Variable: led_blue_enable
                                        * Referenced by: '<S1>/led_blue_enable'
                                        */
extern uint8_T led_green_enable;       /* Variable: led_green_enable
                                        * Referenced by: '<S1>/led_green_enable'
                                        */
extern uint8_T led_red_enable;         /* Variable: led_red_enable
                                        * Referenced by: '<S1>/led_red_enable'
                                        */

/* Model entry point functions */
extern void FreeRTOS_XCP_MPC5744P_coder_initialize(void);
extern void FreeRTOS_XCP_MPC5744P_coder_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void FreeRTOS_XCP_MPC5744P_coder_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void FreeRTOS_XCP_MPC5744P_coder_step2(void);/* Sample time: [0.1s, 0.0s] */
extern void FreeRTOS_XCP_MPC5744P_coder_step3(void);/* Sample time: [1.0s, 0.0s] */
extern void FreeRTOS_XCP_MPC5744P_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_FreeRTOS_XCP_MPC5744_T *const FreeRTOS_XCP_MPC5744P_coder_M;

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
 * '<Root>' : 'FreeRTOS_XCP_MPC5744P_coder'
 * '<S1>'   : 'FreeRTOS_XCP_MPC5744P_coder/ADC task 100 ms'
 * '<S2>'   : 'FreeRTOS_XCP_MPC5744P_coder/Counter task 1 s'
 * '<S3>'   : 'FreeRTOS_XCP_MPC5744P_coder/ADC task 100 ms/Colour'
 * '<S4>'   : 'FreeRTOS_XCP_MPC5744P_coder/Counter task 1 s/Counter'
 * '<S5>'   : 'FreeRTOS_XCP_MPC5744P_coder/Counter task 1 s/UART write'
 * '<S6>'   : 'FreeRTOS_XCP_MPC5744P_coder/Counter task 1 s/UART write/Chunk'
 */
#endif                                 /* FreeRTOS_XCP_MPC5744P_coder_h_ */
