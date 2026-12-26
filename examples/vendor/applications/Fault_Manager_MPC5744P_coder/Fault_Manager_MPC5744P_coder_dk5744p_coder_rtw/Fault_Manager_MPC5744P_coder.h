/*
 * Fault_Manager_MPC5744P_coder.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Fault_Manager_MPC5744P_coder".
 *
 * Model version              : 2.4
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:53:53 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Fault_Manager_MPC5744P_coder_h_
#define Fault_Manager_MPC5744P_coder_h_
#ifndef Fault_Manager_MPC5744P_coder_COMMON_INCLUDES_
#define Fault_Manager_MPC5744P_coder_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                       /* Fault_Manager_MPC5744P_coder_COMMON_INCLUDES_ */

#include "Fault_Manager_MPC5744P_coder_types.h"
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
  devkit_MPC5744P_coder_RgbLed__T obj_c;/* '<S1>/Green' */
  devkit_MPC5744P_coder_RgbLed__T obj_m;/* '<S1>/Blue' */
  devkit_MPC5744P_coder_CanTran_T obj_l;/* '<S3>/CAN 0x151' */
  devkit_MPC5744P_coder_CanTran_T obj_n;/* '<S3>/CAN 0x150' */
  devkit_MPC5744P_coder_Potenti_T obj_b;/* '<S4>/Pot' */
  devkit_MPC5744P_coder_UserSwi_T obj_h;/* '<S4>/SW2' */
  devkit_MPC5744P_coder_UserSwi_T obj_k;/* '<S4>/SW1' */
  devkit_MPC5744P_coder_XcpCan__T obj_h5;/* '<Root>/XcpCan' */
  devkit_MPC5744P_coder_UartTra_T obj_no;/* '<S10>/UART TX' */
  uint16_T TmpRTBAtBustask100msInport3_Buf;/* synthesized block */
  uint16_T potentiometer_Buffer;       /* synthesized block */
  uint16_T raw_Buffer;                 /* synthesized block */
  uint16_T value_Buffer;               /* synthesized block */
  uint16_T lt;                         /* '<S1>/App' */
  uint16_T ht;                         /* '<S1>/App' */
  uint16_T hl;                         /* '<S1>/App' */
  uint16_T good;                       /* '<S1>/App' */
  uint8_T TmpRTBAtBustask100msInport1_Buf;/* synthesized block */
  uint8_T TmpRTBAtBustask100msInport2_Buf;/* synthesized block */
  uint8_T b1_Buffer;                   /* synthesized block */
  uint8_T b2_Buffer;                   /* synthesized block */
  uint8_T blue_Buffer;                 /* synthesized block */
  uint8_T count_Buffer;                /* synthesized block */
  uint8_T green_Buffer;                /* synthesized block */
  uint8_T highS_Buffer;                /* synthesized block */
  uint8_T inject_Buffer;               /* synthesized block */
  uint8_T lowS_Buffer;                 /* synthesized block */
  uint8_T red_Buffer;                  /* synthesized block */
  uint8_T state_Buffer;                /* synthesized block */
  uint8_T differ[2];                   /* '<S4>/Debounce' */
  uint8_T inj;                         /* '<S1>/App' */
  uint8_T ls;                          /* '<S1>/App' */
  uint8_T hs;                          /* '<S1>/App' */
  uint8_T cnt;                         /* '<S1>/App' */
  uint8_T l1;                          /* '<S1>/App' */
  uint8_T l2;                          /* '<S1>/App' */
  boolean_T objisempty;                /* '<S10>/UART TX' */
  boolean_T objisempty_g;              /* '<Root>/XcpCan' */
  boolean_T objisempty_i;              /* '<S4>/SW2' */
  boolean_T objisempty_d;              /* '<S4>/SW1' */
  boolean_T objisempty_l;              /* '<S4>/Pot' */
  boolean_T deb[2];                    /* '<S4>/Debounce' */
  boolean_T objisempty_k;              /* '<S3>/CAN 0x151' */
  boolean_T objisempty_h;              /* '<S3>/CAN 0x150' */
  boolean_T objisempty_gu;             /* '<S1>/Red' */
  boolean_T objisempty_m;              /* '<S1>/Green' */
  boolean_T objisempty_o;              /* '<S1>/Blue' */
  boolean_T limp;                      /* '<S1>/App' */
} DW_Fault_Manager_MPC5744P_cod_T;

/* Real-time Model Data Structure */
struct tag_RTM_Fault_Manager_MPC5744_T {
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
      uint8_T TID0_2;
      uint8_T TID1_2;
    } RateInteraction;
  } Timing;
};

/* Block states (default storage) */
extern DW_Fault_Manager_MPC5744P_cod_T Fault_Manager_MPC5744P_coder_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern uint16_T potentiometer;         /* '<S4>/Raw' */
extern uint16_T sensor_raw;            /* '<S1>/App' */
extern uint16_T sensor_value;          /* '<S1>/App' */
extern uint16_T dtc_low_timer_ms;      /* '<S1>/App' */
extern uint16_T dtc_high_timer_ms;     /* '<S1>/App' */
extern uint16_T heal_timer_ms;         /* '<S1>/App' */
extern uint8_T button1;                /* '<S4>/Debounce' */
extern uint8_T button2;                /* '<S4>/Debounce' */
extern uint8_T led_red;                /* '<S1>/App' */
extern uint8_T led_green;              /* '<S1>/App' */
extern uint8_T led_blue;               /* '<S1>/App' */
extern uint8_T fault_state;            /* '<S1>/App' */
extern uint8_T inject_open;            /* '<S1>/App' */
extern uint8_T dtc_low_status;         /* '<S1>/App' */
extern uint8_T dtc_high_status;        /* '<S1>/App' */
extern uint8_T fault_count;            /* '<S1>/App' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern uint16_T cal_confirm_ms;        /* Variable: cal_confirm_ms
                                        * Referenced by: '<S1>/cal_confirm_ms'
                                        */
extern uint16_T cal_heal_ms;           /* Variable: cal_heal_ms
                                        * Referenced by: '<S1>/cal_heal_ms'
                                        */
extern uint16_T cal_limit_high;        /* Variable: cal_limit_high
                                        * Referenced by: '<S1>/cal_limit_high'
                                        */
extern uint16_T cal_limit_low;         /* Variable: cal_limit_low
                                        * Referenced by: '<S1>/cal_limit_low'
                                        */
extern uint16_T cal_substitute;        /* Variable: cal_substitute
                                        * Referenced by: '<S1>/cal_substitute'
                                        */
extern uint8_T sim_buttons;            /* Variable: sim_buttons
                                        * Referenced by: '<S4>/sim_buttons'
                                        */
extern uint8_T sim_enable;             /* Variable: sim_enable
                                        * Referenced by: '<S4>/sim_enable'
                                        */

/* Model entry point functions */
extern void Fault_Manager_MPC5744P_coder_initialize(void);
extern void Fault_Manager_MPC5744P_coder_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void Fault_Manager_MPC5744P_coder_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void Fault_Manager_MPC5744P_coder_step2(void);/* Sample time: [0.1s, 0.0s] */
extern void Fault_Manager_MPC5744P_coder_terminate(void);
extern void Fault_Manag_uartWrite_Start(void);
extern void Fault_Manager_MPC5744P_coder_uartWrite(const uint8_T rtu_text[128],
  uint8_T rtu_len, uint8_T rtu_chunks);
extern void Fault_Manage_uartWrite_Term(void);

/* Real-time Model object */
extern RT_MODEL_Fault_Manager_MPC574_T *const Fault_Manager_MPC5744P_coder_M;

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
 * '<Root>' : 'Fault_Manager_MPC5744P_coder'
 * '<S1>'   : 'Fault_Manager_MPC5744P_coder/App task 10 ms'
 * '<S2>'   : 'Fault_Manager_MPC5744P_coder/Banner'
 * '<S3>'   : 'Fault_Manager_MPC5744P_coder/Bus task 100 ms'
 * '<S4>'   : 'Fault_Manager_MPC5744P_coder/IO task 1 ms'
 * '<S5>'   : 'Fault_Manager_MPC5744P_coder/uartWrite'
 * '<S6>'   : 'Fault_Manager_MPC5744P_coder/App task 10 ms/App'
 * '<S7>'   : 'Fault_Manager_MPC5744P_coder/Banner/Text'
 * '<S8>'   : 'Fault_Manager_MPC5744P_coder/Bus task 100 ms/Pack'
 * '<S9>'   : 'Fault_Manager_MPC5744P_coder/IO task 1 ms/Debounce'
 * '<S10>'  : 'Fault_Manager_MPC5744P_coder/uartWrite/UART write'
 * '<S11>'  : 'Fault_Manager_MPC5744P_coder/uartWrite/UART write/Chunk'
 */
#endif                                 /* Fault_Manager_MPC5744P_coder_h_ */
