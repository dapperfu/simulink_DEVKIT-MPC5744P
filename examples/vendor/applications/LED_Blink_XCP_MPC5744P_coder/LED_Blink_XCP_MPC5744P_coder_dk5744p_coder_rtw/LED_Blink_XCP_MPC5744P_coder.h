/*
 * LED_Blink_XCP_MPC5744P_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "LED_Blink_XCP_MPC5744P_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:55:06 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef LED_Blink_XCP_MPC5744P_coder_h_
#define LED_Blink_XCP_MPC5744P_coder_h_
#ifndef LED_Blink_XCP_MPC5744P_coder_COMMON_INCLUDES_
#define LED_Blink_XCP_MPC5744P_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                       /* LED_Blink_XCP_MPC5744P_coder_COMMON_INCLUDES_ */

#include "LED_Blink_XCP_MPC5744P_coder_types.h"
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
  devkit_MPC5744P_coder_RgbLed__T obj_k;/* '<S1>/Blue' */
  devkit_MPC5744P_coder_Potenti_T obj_c;/* '<S2>/Pot' */
  devkit_MPC5744P_coder_UserSwi_T obj_l;/* '<S2>/SW2' */
  devkit_MPC5744P_coder_UserSwi_T obj_h;/* '<S2>/SW1' */
  devkit_MPC5744P_coder_XcpCan__T obj_g;/* '<Root>/XcpCan' */
  uint32_T now;                        /* '<S1>/Blink' */
  uint32_T changed[3];                 /* '<S1>/Blink' */
  uint8_T differ[2];                   /* '<S2>/Debounce' */
  boolean_T objisempty;                /* '<Root>/XcpCan' */
  boolean_T objisempty_d;              /* '<S2>/SW2' */
  boolean_T objisempty_e;              /* '<S2>/SW1' */
  boolean_T objisempty_c;              /* '<S2>/Pot' */
  boolean_T deb[2];                    /* '<S2>/Debounce' */
  boolean_T objisempty_b;              /* '<S1>/Red' */
  boolean_T objisempty_h;              /* '<S1>/Green' */
  boolean_T objisempty_n;              /* '<S1>/Blue' */
  boolean_T color[3];                  /* '<S1>/Blink' */
} DW_LED_Blink_XCP_MPC5744P_cod_T;

/* Real-time Model Data Structure */
struct tag_RTM_LED_Blink_XCP_MPC5744_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint8_T TID[2];
      uint8_T cLimit[2];
    } TaskCounters;
  } Timing;
};

/* Block states (default storage) */
extern DW_LED_Blink_XCP_MPC5744P_cod_T LED_Blink_XCP_MPC5744P_coder_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern uint16_T potentiometer;         /* '<S2>/Raw' */
extern boolean_T button1;              /* '<S2>/Debounce' */
extern boolean_T button2;              /* '<S2>/Debounce' */
extern boolean_T blue_led;             /* '<S1>/Blink' */
extern boolean_T green_led;            /* '<S1>/Blink' */
extern boolean_T red_led;              /* '<S1>/Blink' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern uint32_T blue_rate;             /* Variable: blue_rate
                                        * Referenced by: '<S1>/blue_rate'
                                        */
extern uint32_T green_rate;            /* Variable: green_rate
                                        * Referenced by: '<S1>/green_rate'
                                        */
extern uint32_T red_rate;              /* Variable: red_rate
                                        * Referenced by: '<S1>/red_rate'
                                        */
extern boolean_T blue_enabled;         /* Variable: blue_enabled
                                        * Referenced by: '<S1>/blue_enabled'
                                        */
extern boolean_T green_enabled;        /* Variable: green_enabled
                                        * Referenced by: '<S1>/green_enabled'
                                        */
extern boolean_T red_enabled;          /* Variable: red_enabled
                                        * Referenced by: '<S1>/red_enabled'
                                        */

/* Model entry point functions */
extern void LED_Blink_XCP_MPC5744P_coder_initialize(void);
extern void LED_Blink_XCP_MPC5744P_coder_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void LED_Blink_XCP_MPC5744P_coder_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void LED_Blink_XCP_MPC5744P_coder_terminate(void);

/* Real-time Model object */
extern RT_MODEL_LED_Blink_XCP_MPC574_T *const LED_Blink_XCP_MPC5744P_coder_M;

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
 * '<Root>' : 'LED_Blink_XCP_MPC5744P_coder'
 * '<S1>'   : 'LED_Blink_XCP_MPC5744P_coder/Blink task 1 ms'
 * '<S2>'   : 'LED_Blink_XCP_MPC5744P_coder/XCP loop 10 ms'
 * '<S3>'   : 'LED_Blink_XCP_MPC5744P_coder/Blink task 1 ms/Blink'
 * '<S4>'   : 'LED_Blink_XCP_MPC5744P_coder/XCP loop 10 ms/Debounce'
 */
#endif                                 /* LED_Blink_XCP_MPC5744P_coder_h_ */
