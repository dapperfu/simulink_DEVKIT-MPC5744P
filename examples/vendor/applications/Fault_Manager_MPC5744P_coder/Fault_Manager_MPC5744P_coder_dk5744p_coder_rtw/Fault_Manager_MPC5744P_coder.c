/*
 * Fault_Manager_MPC5744P_coder.c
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

#include "Fault_Manager_MPC5744P_coder.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <math.h>
#include <string.h>
#include "dtc_Sm95JTSs.h"
#include "num_8LT3ce43.h"

/* Exported block signals */
uint16_T XCP_MEAS(potentiometer, "xcp");                /* '<S4>/Raw' */
uint16_T XCP_MEAS(sensor_raw, "xcp");                   /* '<S1>/App' */
uint16_T XCP_MEAS(sensor_value, "xcp");                 /* '<S1>/App' */
uint16_T XCP_MEAS(dtc_low_timer_ms, "xcp");             /* '<S1>/App' */
uint16_T XCP_MEAS(dtc_high_timer_ms, "xcp");            /* '<S1>/App' */
uint16_T XCP_MEAS(heal_timer_ms, "xcp");                /* '<S1>/App' */
uint8_T XCP_MEAS(button1, "xcp");                       /* '<S4>/Debounce' */
uint8_T XCP_MEAS(button2, "xcp");                       /* '<S4>/Debounce' */
uint8_T XCP_MEAS(led_red, "xcp");                       /* '<S1>/App' */
uint8_T XCP_MEAS(led_green, "xcp");                     /* '<S1>/App' */
uint8_T XCP_MEAS(led_blue, "xcp");                      /* '<S1>/App' */
uint8_T XCP_MEAS(fault_state, "xcp");                   /* '<S1>/App' */
uint8_T XCP_MEAS(inject_open, "xcp");                   /* '<S1>/App' */
uint8_T XCP_MEAS(dtc_low_status, "xcp");                /* '<S1>/App' */
uint8_T XCP_MEAS(dtc_high_status, "xcp");               /* '<S1>/App' */
uint8_T XCP_MEAS(fault_count, "xcp");                   /* '<S1>/App' */

/* Exported block parameters */
extern __typeof__(cal_confirm_ms) XCP_CAL(cal_confirm_ms);
uint16_T cal_confirm_ms = 500U;        /* Variable: cal_confirm_ms
                                        * Referenced by: '<S1>/cal_confirm_ms'
                                        */
extern __typeof__(cal_heal_ms) XCP_CAL(cal_heal_ms);
uint16_T cal_heal_ms = 2000U;          /* Variable: cal_heal_ms
                                        * Referenced by: '<S1>/cal_heal_ms'
                                        */
extern __typeof__(cal_limit_high) XCP_CAL(cal_limit_high);
uint16_T cal_limit_high = 3900U;       /* Variable: cal_limit_high
                                        * Referenced by: '<S1>/cal_limit_high'
                                        */
extern __typeof__(cal_limit_low) XCP_CAL(cal_limit_low);
uint16_T cal_limit_low = 200U;         /* Variable: cal_limit_low
                                        * Referenced by: '<S1>/cal_limit_low'
                                        */
extern __typeof__(cal_substitute) XCP_CAL(cal_substitute);
uint16_T cal_substitute = 1000U;       /* Variable: cal_substitute
                                        * Referenced by: '<S1>/cal_substitute'
                                        */
extern __typeof__(sim_buttons) XCP_CAL(sim_buttons);
uint8_T sim_buttons = 0U;              /* Variable: sim_buttons
                                        * Referenced by: '<S4>/sim_buttons'
                                        */
extern __typeof__(sim_enable) XCP_CAL(sim_enable);
uint8_T sim_enable = 0U;               /* Variable: sim_enable
                                        * Referenced by: '<S4>/sim_enable'
                                        */

/* Block states (default storage) */
DW_Fault_Manager_MPC5744P_cod_T Fault_Manager_MPC5744P_coder_DW;

/* Real-time model */
static RT_MODEL_Fault_Manager_MPC574_T Fault_Manager_MPC5744P_coder_M_;
RT_MODEL_Fault_Manager_MPC574_T *const Fault_Manager_MPC5744P_coder_M =
  &Fault_Manager_MPC5744P_coder_M_;

/* Start for Simulink Function: '<Root>/uartWrite' */
void Fault_Manag_uartWrite_Start(void)
{
  /* Start for Iterator SubSystem: '<S5>/UART write' */
  /* Start for MATLABSystem: '<S10>/UART TX' */
  Fault_Manager_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted = false;
  Fault_Manager_MPC5744P_coder_DW.objisempty = true;
  Fault_Manager_MPC5744P_coder_DW.obj_no.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Fault_Manager_MPC5744P_coder_DW.obj_no.InitStatus = dk_blk_uart_transmit_init
    (1);
  Fault_Manager_MPC5744P_coder_DW.obj_no.isSetupComplete = true;

  /* End of Start for SubSystem: '<S5>/UART write' */
}

/* Output and update for Simulink Function: '<Root>/uartWrite' */
void Fault_Manager_MPC5744P_coder_uartWrite(const uint8_T rtu_text[128], uint8_T
  rtu_len, uint8_T rtu_chunks)
{
  int32_T i;
  int32_T s10_iter;
  int8_T y_data[8];
  uint8_T rtb_data[8];
  uint8_T c_sent;
  uint8_T c_status;

  /* Outputs for Iterator SubSystem: '<S5>/UART write' incorporates:
   *  ForIterator: '<S10>/For Iterator'
   */
  /* SignalConversion generated from: '<S5>/chunks' */
  for (s10_iter = 0; s10_iter < rtu_chunks; s10_iter++) {
    int32_T first;
    int32_T y_size_idx_1;
    uint8_T n;

    /* MATLAB Function: '<S10>/Chunk' incorporates:
     *  SignalConversion generated from: '<S5>/len'
     *  SignalConversion generated from: '<S5>/text'
     */
    first = s10_iter << 3;
    i = (int32_T)fmin(8.0, rtu_len - first);
    if (i >= 0) {
      n = (uint8_T)i;
    } else {
      n = 0U;
    }

    for (i = 0; i < 8; i++) {
      rtb_data[i] = 0U;
    }

    if (n < 1) {
      y_size_idx_1 = 0;
    } else {
      int32_T loop_ub;
      y_size_idx_1 = n;
      loop_ub = n;
      for (i = 0; i < loop_ub; i++) {
        y_data[i] = (int8_T)(i + 1);
      }
    }

    for (i = 0; i < y_size_idx_1; i++) {
      rtb_data[i] = rtu_text[(y_data[i] + first) - 1];
    }

    /* MATLABSystem: '<S10>/UART TX' incorporates:
     *  MATLAB Function: '<S10>/Chunk'
     */
    dk_blk_uart_transmit_step(1, &rtb_data[0], n, &c_sent, &c_status);
  }

  /* End of SignalConversion generated from: '<S5>/chunks' */
  /* End of Outputs for SubSystem: '<S5>/UART write' */
}

/* Termination for Simulink Function: '<Root>/uartWrite' */
void Fault_Manage_uartWrite_Term(void)
{
  /* Terminate for Iterator SubSystem: '<S5>/UART write' */
  /* Terminate for MATLABSystem: '<S10>/UART TX' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_no.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_no.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S10>/UART TX' */
  /* End of Terminate for SubSystem: '<S5>/UART write' */
}

/* Model step function for TID0 */
void Fault_Manager_MPC5744P_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  int32_T i;
  uint32_T tmp;
  char_T b[14];
  uint8_T c_pressed;
  uint8_T c_pressed_0;
  uint8_T c_status;
  boolean_T raw_idx_0;
  boolean_T raw_idx_1;
  static const char_T b_0[14] = "Fault_Manager";

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.01s, 0.0s]  */
  (Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_1)++;
  if ((Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_1) > 9) {
    Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_2)++;
  if ((Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_2) > 99) {
    Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_2 = 0;
  }

  /* Outputs for Atomic SubSystem: '<Root>/IO task 1 ms' */
  /* MATLABSystem: '<S4>/SW1' */
  dk_blk_user_switch_step(0, &c_pressed, &c_status);

  /* MATLABSystem: '<S4>/SW2' */
  dk_blk_user_switch_step(1, &c_pressed_0, &c_status);

  /* MATLAB Function: '<S4>/Debounce' incorporates:
   *  Constant: '<S4>/sim_buttons'
   *  Constant: '<S4>/sim_enable'
   *  MATLABSystem: '<S4>/SW1'
   *  MATLABSystem: '<S4>/SW2'
   * */
  if (sim_enable != 0) {
    raw_idx_0 = ((sim_buttons & 1U) != 0U);
    raw_idx_1 = ((sim_buttons & 2U) != 0U);
  } else {
    raw_idx_0 = (c_pressed != 0);
    raw_idx_1 = (c_pressed_0 != 0);
  }

  if (raw_idx_0 == Fault_Manager_MPC5744P_coder_DW.deb[0]) {
    Fault_Manager_MPC5744P_coder_DW.differ[0] = 0U;
  } else {
    tmp = Fault_Manager_MPC5744P_coder_DW.differ[0] + 1U;
    if (Fault_Manager_MPC5744P_coder_DW.differ[0] + 1U > 255U) {
      tmp = 255U;
    }

    Fault_Manager_MPC5744P_coder_DW.differ[0] = (uint8_T)tmp;
    if ((uint8_T)tmp >= 10) {
      Fault_Manager_MPC5744P_coder_DW.deb[0] =
        !Fault_Manager_MPC5744P_coder_DW.deb[0];
      Fault_Manager_MPC5744P_coder_DW.differ[0] = 0U;
    }
  }

  if (raw_idx_1 == Fault_Manager_MPC5744P_coder_DW.deb[1]) {
    Fault_Manager_MPC5744P_coder_DW.differ[1] = 0U;
  } else {
    tmp = Fault_Manager_MPC5744P_coder_DW.differ[1] + 1U;
    if (Fault_Manager_MPC5744P_coder_DW.differ[1] + 1U > 255U) {
      tmp = 255U;
    }

    Fault_Manager_MPC5744P_coder_DW.differ[1] = (uint8_T)tmp;
    if ((uint8_T)tmp >= 10) {
      Fault_Manager_MPC5744P_coder_DW.deb[1] =
        !Fault_Manager_MPC5744P_coder_DW.deb[1];
      Fault_Manager_MPC5744P_coder_DW.differ[1] = 0U;
    }
  }

  button1 = Fault_Manager_MPC5744P_coder_DW.deb[0];
  button2 = Fault_Manager_MPC5744P_coder_DW.deb[1];

  /* End of MATLAB Function: '<S4>/Debounce' */

  /* DataTypeConversion: '<S4>/Raw' incorporates:
   *  MATLABSystem: '<S4>/Pot'
   */
  dk_blk_potentiometer_step(&potentiometer, &c_status);

  /* End of Outputs for SubSystem: '<Root>/IO task 1 ms' */

  /* RateTransition generated from: '<Root>/Bus task 100 ms' */
  if (Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_2 == 1) {
    Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport1_Buf = button1;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf = button2;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf =
      potentiometer;
  }

  /* End of RateTransition generated from: '<Root>/Bus task 100 ms' */

  /* RateTransition generated from: '<Root>/App task 10 ms' */
  if (Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID0_1 == 1) {
    Fault_Manager_MPC5744P_coder_DW.b1_Buffer = button1;

    /* RateTransition generated from: '<Root>/App task 10 ms' */
    Fault_Manager_MPC5744P_coder_DW.b2_Buffer = button2;

    /* RateTransition generated from: '<Root>/App task 10 ms' */
    Fault_Manager_MPC5744P_coder_DW.potentiometer_Buffer = potentiometer;
  }

  /* End of RateTransition generated from: '<Root>/App task 10 ms' */

  /* MATLABSystem: '<Root>/XcpCan' */
  for (i = 0; i < 14; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_can_step(0, 2016U, 2017U, 0, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpCan' */
}

/* Model step function for TID1 */
void Fault_Manager_MPC5744P_coder_step1(void) /* Sample time: [0.01s, 0.0s] */
{
  uint32_T tmp;
  uint16_T raw;
  uint8_T c_status;
  boolean_T failed;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID1_2)++;
  if ((Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID1_2) > 9) {
    Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID1_2 = 0;
  }

  /* Outputs for Atomic SubSystem: '<Root>/App task 10 ms' */
  /* MATLAB Function: '<S1>/App' incorporates:
   *  Constant: '<S1>/cal_confirm_ms'
   *  Constant: '<S1>/cal_heal_ms'
   *  Constant: '<S1>/cal_limit_high'
   *  Constant: '<S1>/cal_limit_low'
   *  Constant: '<S1>/cal_substitute'
   *  RateTransition generated from: '<Root>/App task 10 ms'
   * */
  if ((Fault_Manager_MPC5744P_coder_DW.b1_Buffer != 0) &&
      (Fault_Manager_MPC5744P_coder_DW.l1 == 0)) {
    Fault_Manager_MPC5744P_coder_DW.ls = 0U;
    Fault_Manager_MPC5744P_coder_DW.hs = 0U;
    Fault_Manager_MPC5744P_coder_DW.lt = 0U;
    Fault_Manager_MPC5744P_coder_DW.ht = 0U;
    Fault_Manager_MPC5744P_coder_DW.hl = 0U;
    Fault_Manager_MPC5744P_coder_DW.cnt = 0U;
    Fault_Manager_MPC5744P_coder_DW.limp = false;
  }

  if ((Fault_Manager_MPC5744P_coder_DW.b2_Buffer != 0) &&
      (Fault_Manager_MPC5744P_coder_DW.l2 == 0)) {
    Fault_Manager_MPC5744P_coder_DW.inj = (uint8_T)
      (Fault_Manager_MPC5744P_coder_DW.inj == 0);
  }

  Fault_Manager_MPC5744P_coder_DW.l1 = (uint8_T)
    (Fault_Manager_MPC5744P_coder_DW.b1_Buffer != 0);
  Fault_Manager_MPC5744P_coder_DW.l2 = (uint8_T)
    (Fault_Manager_MPC5744P_coder_DW.b2_Buffer != 0);
  if (Fault_Manager_MPC5744P_coder_DW.inj != 0) {
    raw = 4095U;
  } else {
    raw = Fault_Manager_MPC5744P_coder_DW.potentiometer_Buffer;
  }

  dtc_Sm95JTSs(&Fault_Manager_MPC5744P_coder_DW.ls,
               &Fault_Manager_MPC5744P_coder_DW.lt,
               &Fault_Manager_MPC5744P_coder_DW.limp,
               &Fault_Manager_MPC5744P_coder_DW.cnt, (raw < cal_limit_low),
               cal_confirm_ms);
  dtc_Sm95JTSs(&Fault_Manager_MPC5744P_coder_DW.hs,
               &Fault_Manager_MPC5744P_coder_DW.ht,
               &Fault_Manager_MPC5744P_coder_DW.limp,
               &Fault_Manager_MPC5744P_coder_DW.cnt, (raw > cal_limit_high),
               cal_confirm_ms);
  failed = (((uint8_T)(Fault_Manager_MPC5744P_coder_DW.ls |
                       Fault_Manager_MPC5744P_coder_DW.hs) & 1U) != 0U);
  if (Fault_Manager_MPC5744P_coder_DW.limp && !failed) {
    tmp = Fault_Manager_MPC5744P_coder_DW.hl + 10U;
    if (Fault_Manager_MPC5744P_coder_DW.hl + 10U > 65535U) {
      tmp = 65535U;
    }

    Fault_Manager_MPC5744P_coder_DW.hl = (uint16_T)tmp;
    if (Fault_Manager_MPC5744P_coder_DW.hl >= cal_heal_ms) {
      Fault_Manager_MPC5744P_coder_DW.limp = false;
      Fault_Manager_MPC5744P_coder_DW.ls = (uint8_T)
        (Fault_Manager_MPC5744P_coder_DW.ls & 247);
      Fault_Manager_MPC5744P_coder_DW.hs = (uint8_T)
        (Fault_Manager_MPC5744P_coder_DW.hs & 247);
    }
  }

  if (!Fault_Manager_MPC5744P_coder_DW.limp || failed) {
    Fault_Manager_MPC5744P_coder_DW.hl = 0U;
  }

  if (Fault_Manager_MPC5744P_coder_DW.limp) {
    if (failed) {
      c_status = 2U;
    } else {
      c_status = 3U;
    }

    sensor_value = cal_substitute;
  } else {
    c_status = (uint8_T)((Fault_Manager_MPC5744P_coder_DW.lt != 0) ||
                         (Fault_Manager_MPC5744P_coder_DW.ht != 0));
    if (failed) {
      sensor_value = Fault_Manager_MPC5744P_coder_DW.good;
    } else {
      Fault_Manager_MPC5744P_coder_DW.good = raw;
      sensor_value = raw;
    }
  }

  led_red = (uint8_T)((c_status == 2) || (c_status == 3) || ((c_status == 0) &&
    (((uint8_T)(Fault_Manager_MPC5744P_coder_DW.ls |
                Fault_Manager_MPC5744P_coder_DW.hs) & 4U) != 0U)));
  led_green = (uint8_T)(c_status == 0);
  led_blue = (uint8_T)((c_status == 1) || (c_status == 3));
  inject_open = Fault_Manager_MPC5744P_coder_DW.inj;
  dtc_low_status = Fault_Manager_MPC5744P_coder_DW.ls;
  dtc_high_status = Fault_Manager_MPC5744P_coder_DW.hs;
  fault_count = Fault_Manager_MPC5744P_coder_DW.cnt;
  dtc_low_timer_ms = Fault_Manager_MPC5744P_coder_DW.lt;
  dtc_high_timer_ms = Fault_Manager_MPC5744P_coder_DW.ht;
  heal_timer_ms = Fault_Manager_MPC5744P_coder_DW.hl;
  fault_state = c_status;
  sensor_raw = raw;

  /* End of MATLAB Function: '<S1>/App' */

  /* MATLABSystem: '<S1>/Blue' */
  dk_blk_rgb_led_step(2, led_blue, &c_status);

  /* MATLABSystem: '<S1>/Green' */
  dk_blk_rgb_led_step(1, led_green, &c_status);

  /* MATLABSystem: '<S1>/Red' */
  dk_blk_rgb_led_step(0, led_red, &c_status);

  /* End of Outputs for SubSystem: '<Root>/App task 10 ms' */

  /* RateTransition generated from: '<Root>/Bus task 100 ms' */
  if (Fault_Manager_MPC5744P_coder_M->Timing.RateInteraction.TID1_2 == 1) {
    Fault_Manager_MPC5744P_coder_DW.blue_Buffer = led_blue;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.count_Buffer = fault_count;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.green_Buffer = led_green;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.highS_Buffer = dtc_high_status;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.inject_Buffer = inject_open;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.lowS_Buffer = dtc_low_status;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.raw_Buffer = sensor_raw;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.red_Buffer = led_red;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.state_Buffer = fault_state;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Fault_Manager_MPC5744P_coder_DW.value_Buffer = sensor_value;
  }

  /* End of RateTransition generated from: '<Root>/Bus task 100 ms' */
}

/* Model step function for TID2 */
void Fault_Manager_MPC5744P_coder_step2(void) /* Sample time: [0.1s, 0.0s] */
{
  int32_T i;
  uint32_T tmp;
  uint32_T tmp_0;
  uint8_T rtb_text_h[128];
  uint8_T rtb_io[8];
  uint8_T rtb_status[8];
  uint8_T c_status;
  static const uint8_T b[128] = { 115U, 119U, 49U, 61U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U };

  static const uint8_T c[5] = { 32U, 115U, 119U, 50U, 61U };

  static const uint8_T d[5] = { 32U, 112U, 111U, 116U, 61U };

  static const uint8_T e[5] = { 32U, 114U, 101U, 100U, 61U };

  static const uint8_T f[7] = { 32U, 103U, 114U, 101U, 101U, 110U, 61U };

  static const uint8_T g[6] = { 32U, 98U, 108U, 117U, 101U, 61U };

  static const uint8_T h[7] = { 32U, 115U, 116U, 97U, 116U, 101U, 61U };

  static const uint8_T k[8] = { 32U, 105U, 110U, 106U, 101U, 99U, 116U, 61U };

  static const uint8_T l[5] = { 32U, 114U, 97U, 119U, 61U };

  static const uint8_T m[7] = { 32U, 118U, 97U, 108U, 117U, 101U, 61U };

  static const uint8_T o[5] = { 32U, 108U, 111U, 119U, 61U };

  static const uint8_T p[6] = { 32U, 104U, 105U, 103U, 104U, 61U };

  static const uint8_T q[7] = { 32U, 99U, 111U, 117U, 110U, 116U, 61U };

  static const uint8_T r[7] = { 112U, 101U, 110U, 100U, 105U, 110U, 103U };

  static const uint8_T s[7] = { 104U, 101U, 97U, 108U, 105U, 110U, 103U };

  /* Outputs for Atomic SubSystem: '<Root>/Bus task 100 ms' */
  /* MATLAB Function: '<S3>/Pack' incorporates:
   *  RateTransition generated from: '<Root>/Bus task 100 ms'
   * */
  for (i = 0; i < 8; i++) {
    rtb_io[i] = 0U;
    rtb_status[i] = 0U;
  }

  if (Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf > 127) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)
      (Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf << 1);
  }

  tmp_0 = (uint32_T)
    Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport1_Buf + c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  if (Fault_Manager_MPC5744P_coder_DW.red_Buffer > 63) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.red_Buffer << 2);
  }

  tmp_0 += c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  if (Fault_Manager_MPC5744P_coder_DW.green_Buffer > 31) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.green_Buffer << 3);
  }

  tmp_0 += c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  if (Fault_Manager_MPC5744P_coder_DW.blue_Buffer > 15) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.blue_Buffer << 4);
  }

  tmp_0 += c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  rtb_io[0] = (uint8_T)tmp_0;
  rtb_io[1] = (uint8_T)
    (Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf >> 8);
  rtb_io[2] = (uint8_T)
    (Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf & 255U);
  if (Fault_Manager_MPC5744P_coder_DW.inject_Buffer > 63) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.inject_Buffer << 2);
  }

  tmp_0 = (uint32_T)Fault_Manager_MPC5744P_coder_DW.state_Buffer + c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  rtb_status[0] = (uint8_T)tmp_0;
  if (Fault_Manager_MPC5744P_coder_DW.highS_Buffer > 15) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.highS_Buffer << 4);
  }

  tmp_0 = (uint32_T)Fault_Manager_MPC5744P_coder_DW.lowS_Buffer + c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  rtb_status[1] = (uint8_T)tmp_0;
  rtb_status[2] = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.raw_Buffer >> 8);
  rtb_status[3] = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.raw_Buffer & 255U);
  rtb_status[4] = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.value_Buffer >> 8);
  rtb_status[5] = (uint8_T)(Fault_Manager_MPC5744P_coder_DW.value_Buffer & 255U);
  rtb_status[6] = Fault_Manager_MPC5744P_coder_DW.count_Buffer;
  memcpy(&rtb_text_h[0], &b[0], sizeof(uint8_T) << 7U);
  c_status = 4U;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport1_Buf);
  for (i = 0; i < 5; i++) {
    rtb_text_h[c_status + i] = c[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf);
  for (i = 0; i < 5; i++) {
    rtb_text_h[c_status + i] = d[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf);
  for (i = 0; i < 5; i++) {
    rtb_text_h[c_status + i] = e[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.red_Buffer);
  for (i = 0; i < 7; i++) {
    rtb_text_h[c_status + i] = f[i];
  }

  tmp_0 = c_status + 7U;
  if (c_status + 7U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.green_Buffer);
  for (i = 0; i < 6; i++) {
    rtb_text_h[c_status + i] = g[i];
  }

  tmp_0 = c_status + 6U;
  if (c_status + 6U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.blue_Buffer);
  for (i = 0; i < 7; i++) {
    rtb_text_h[c_status + i] = h[i];
  }

  tmp_0 = c_status + 7U;
  if (c_status + 7U > 255U) {
    tmp_0 = 255U;
  }

  switch ((uint8_T)(Fault_Manager_MPC5744P_coder_DW.state_Buffer & 3)) {
   case 0U:
    rtb_text_h[(uint8_T)tmp_0] = 111U;
    rtb_text_h[(uint8_T)tmp_0 + 1] = 107U;
    tmp = (uint8_T)tmp_0 + 2U;
    if ((uint8_T)tmp_0 + 2U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;

   case 1U:
    for (i = 0; i < 7; i++) {
      rtb_text_h[(uint8_T)tmp_0 + i] = r[i];
    }

    tmp = (uint8_T)tmp_0 + 7U;
    if ((uint8_T)tmp_0 + 7U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;

   case 2U:
    rtb_text_h[(uint8_T)tmp_0] = 108U;
    rtb_text_h[(uint8_T)tmp_0 + 1] = 105U;
    rtb_text_h[(uint8_T)tmp_0 + 2] = 109U;
    rtb_text_h[(uint8_T)tmp_0 + 3] = 112U;
    tmp = (uint8_T)tmp_0 + 4U;
    if ((uint8_T)tmp_0 + 4U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;

   default:
    for (i = 0; i < 7; i++) {
      rtb_text_h[(uint8_T)tmp_0 + i] = s[i];
    }

    tmp = (uint8_T)tmp_0 + 7U;
    if ((uint8_T)tmp_0 + 7U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;
  }

  for (i = 0; i < 8; i++) {
    rtb_text_h[c_status + i] = k[i];
  }

  tmp_0 = c_status + 8U;
  if (c_status + 8U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.inject_Buffer);
  for (i = 0; i < 5; i++) {
    rtb_text_h[c_status + i] = l[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.raw_Buffer);
  for (i = 0; i < 7; i++) {
    rtb_text_h[c_status + i] = m[i];
  }

  tmp_0 = c_status + 7U;
  if (c_status + 7U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.value_Buffer);
  for (i = 0; i < 5; i++) {
    rtb_text_h[c_status + i] = o[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.lowS_Buffer);
  for (i = 0; i < 6; i++) {
    rtb_text_h[c_status + i] = p[i];
  }

  tmp_0 = c_status + 6U;
  if (c_status + 6U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.highS_Buffer);
  for (i = 0; i < 7; i++) {
    rtb_text_h[c_status + i] = q[i];
  }

  tmp_0 = c_status + 7U;
  if (c_status + 7U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_h, &c_status, (uint32_T)
               Fault_Manager_MPC5744P_coder_DW.count_Buffer);
  rtb_text_h[c_status] = 13U;
  rtb_text_h[c_status + 1] = 10U;
  tmp_0 = c_status + 2U;
  if (c_status + 2U > 255U) {
    tmp_0 = 255U;
  }

  /* MATLABSystem: '<S3>/CAN 0x150' */
  dk_blk_can_transmit_step(0, 336U, 0, 3, &rtb_io[0], &c_status);

  /* MATLABSystem: '<S3>/CAN 0x151' */
  dk_blk_can_transmit_step(0, 337U, 0, 7, &rtb_status[0], &c_status);

  /* MATLAB Function: '<S3>/Pack' */
  tmp = (uint8_T)tmp_0 + 7U;
  if ((uint8_T)tmp_0 + 7U > 255U) {
    tmp = 255U;
  }

  /* FunctionCaller: '<S3>/UART write' incorporates:
   *  MATLAB Function: '<S3>/Pack'
   */
  Fault_Manager_MPC5744P_coder_uartWrite(rtb_text_h, (uint8_T)tmp_0, (uint8_T)
    ((int32_T)tmp >> 3));

  /* End of Outputs for SubSystem: '<Root>/Bus task 100 ms' */
}

/* Model initialize function */
void Fault_Manager_MPC5744P_coder_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)Fault_Manager_MPC5744P_coder_M, 0,
                sizeof(RT_MODEL_Fault_Manager_MPC574_T));

  /* Set task counter limit used by the static main program */
  (Fault_Manager_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (Fault_Manager_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (Fault_Manager_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[2] = 100;

  /* block I/O */

  /* exported global signals */
  potentiometer = 0U;
  sensor_raw = 0U;
  sensor_value = 0U;
  dtc_low_timer_ms = 0U;
  dtc_high_timer_ms = 0U;
  heal_timer_ms = 0U;
  button1 = 0U;
  button2 = 0U;
  led_red = 0U;
  led_green = 0U;
  led_blue = 0U;
  fault_state = 0U;
  inject_open = 0U;
  dtc_low_status = 0U;
  dtc_high_status = 0U;
  fault_count = 0U;

  /* states (dwork) */
  (void) memset((void *)&Fault_Manager_MPC5744P_coder_DW, 0,
                sizeof(DW_Fault_Manager_MPC5744P_cod_T));

  {
    int32_T i;
    char_T b[14];
    static const char_T b_0[14] = "Fault_Manager";

    /* Start for Atomic SubSystem: '<Root>/IO task 1 ms' */
    /* Start for MATLABSystem: '<S4>/SW1' */
    Fault_Manager_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_d = true;
    Fault_Manager_MPC5744P_coder_DW.obj_k.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj_k.InitStatus = dk_blk_user_switch_init(0);
    Fault_Manager_MPC5744P_coder_DW.obj_k.isSetupComplete = true;

    /* Start for MATLABSystem: '<S4>/SW2' */
    Fault_Manager_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_i = true;
    Fault_Manager_MPC5744P_coder_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj_h.InitStatus = dk_blk_user_switch_init(1);
    Fault_Manager_MPC5744P_coder_DW.obj_h.isSetupComplete = true;

    /* Start for MATLABSystem: '<S4>/Pot' */
    Fault_Manager_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_l = true;
    Fault_Manager_MPC5744P_coder_DW.obj_b.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj_b.InitStatus = dk_blk_potentiometer_init
      ();
    Fault_Manager_MPC5744P_coder_DW.obj_b.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/IO task 1 ms' */

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    Fault_Manager_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_g = true;
    Fault_Manager_MPC5744P_coder_DW.obj_h5.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 14; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 2016U, 2017U, 0, 8, 256, &b[0]);
    Fault_Manager_MPC5744P_coder_DW.obj_h5.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */

    /* Start for Atomic SubSystem: '<Root>/App task 10 ms' */
    /* Start for MATLABSystem: '<S1>/Blue' */
    Fault_Manager_MPC5744P_coder_DW.obj_m.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_o = true;
    Fault_Manager_MPC5744P_coder_DW.obj_m.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj_m.InitStatus = dk_blk_rgb_led_init(2);
    Fault_Manager_MPC5744P_coder_DW.obj_m.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Green' */
    Fault_Manager_MPC5744P_coder_DW.obj_c.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_m = true;
    Fault_Manager_MPC5744P_coder_DW.obj_c.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj_c.InitStatus = dk_blk_rgb_led_init(1);
    Fault_Manager_MPC5744P_coder_DW.obj_c.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Red' */
    Fault_Manager_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_gu = true;
    Fault_Manager_MPC5744P_coder_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    Fault_Manager_MPC5744P_coder_DW.obj.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/App task 10 ms' */

    /* Start for Atomic SubSystem: '<Root>/Bus task 100 ms' */
    /* Start for MATLABSystem: '<S3>/CAN 0x150' */
    Fault_Manager_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_h = true;
    Fault_Manager_MPC5744P_coder_DW.obj_n.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj_n.InitStatus = dk_blk_can_transmit_init
      (0, 336U, 0, 3);
    Fault_Manager_MPC5744P_coder_DW.obj_n.isSetupComplete = true;

    /* Start for MATLABSystem: '<S3>/CAN 0x151' */
    Fault_Manager_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted = false;
    Fault_Manager_MPC5744P_coder_DW.objisempty_k = true;
    Fault_Manager_MPC5744P_coder_DW.obj_l.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Fault_Manager_MPC5744P_coder_DW.obj_l.InitStatus = dk_blk_can_transmit_init
      (0, 337U, 0, 7);
    Fault_Manager_MPC5744P_coder_DW.obj_l.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/Bus task 100 ms' */

    /* Start for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' incorporates:
     *  SubSystem: '<Root>/uartWrite'
     */
    Fault_Manag_uartWrite_Start();

    /* End of Start for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' */
  }

  {
    uint8_T rtb_text_d[128];
    static const uint8_T b[71] = { 13U, 10U, 70U, 97U, 117U, 108U, 116U, 95U,
      77U, 97U, 110U, 97U, 103U, 101U, 114U, 95U, 77U, 80U, 67U, 53U, 55U, 52U,
      52U, 80U, 58U, 32U, 67U, 65U, 78U, 32U, 48U, 120U, 49U, 53U, 48U, 32U, 97U,
      110U, 100U, 32U, 48U, 120U, 49U, 53U, 49U, 44U, 32U, 88U, 67U, 80U, 32U,
      111U, 110U, 32U, 67U, 65U, 78U, 32U, 48U, 120U, 55U, 69U, 48U, 47U, 48U,
      120U, 55U, 69U, 49U, 13U, 10U };

    /* SystemInitialize for Atomic SubSystem: '<Root>/App task 10 ms' */
    /* SystemInitialize for MATLAB Function: '<S1>/App' */
    Fault_Manager_MPC5744P_coder_DW.inj = 0U;
    Fault_Manager_MPC5744P_coder_DW.ls = 0U;
    Fault_Manager_MPC5744P_coder_DW.hs = 0U;
    Fault_Manager_MPC5744P_coder_DW.lt = 0U;
    Fault_Manager_MPC5744P_coder_DW.ht = 0U;
    Fault_Manager_MPC5744P_coder_DW.hl = 0U;
    Fault_Manager_MPC5744P_coder_DW.cnt = 0U;
    Fault_Manager_MPC5744P_coder_DW.limp = false;
    Fault_Manager_MPC5744P_coder_DW.good = 0U;
    Fault_Manager_MPC5744P_coder_DW.l1 = 0U;
    Fault_Manager_MPC5744P_coder_DW.l2 = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/App task 10 ms' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/IO task 1 ms' */
    /* SystemInitialize for MATLAB Function: '<S4>/Debounce' */
    Fault_Manager_MPC5744P_coder_DW.deb[0] = false;
    Fault_Manager_MPC5744P_coder_DW.differ[0] = 0U;
    Fault_Manager_MPC5744P_coder_DW.deb[1] = false;
    Fault_Manager_MPC5744P_coder_DW.differ[1] = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/IO task 1 ms' */

    /* Outputs for Atomic SubSystem: '<Root>/Banner' */
    /* MATLAB Function: '<S2>/Text' */
    memset(&rtb_text_d[0], 0, sizeof(uint8_T) << 7U);
    memcpy(&rtb_text_d[0], &b[0], 71U * sizeof(uint8_T));

    /* FunctionCaller: '<S2>/UART write' incorporates:
     *  MATLAB Function: '<S2>/Text'
     */
    Fault_Manager_MPC5744P_coder_uartWrite(rtb_text_d, 71U, 9U);

    /* End of Outputs for SubSystem: '<Root>/Banner' */
  }
}

/* Model terminate function */
void Fault_Manager_MPC5744P_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/IO task 1 ms' */
  /* Terminate for MATLABSystem: '<S4>/SW1' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_k.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_k.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/SW1' */

  /* Terminate for MATLABSystem: '<S4>/SW2' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_h.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/SW2' */

  /* Terminate for MATLABSystem: '<S4>/Pot' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_b.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/Pot' */
  /* End of Terminate for SubSystem: '<Root>/IO task 1 ms' */

  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_h5.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_h5.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */

  /* Terminate for Atomic SubSystem: '<Root>/App task 10 ms' */
  /* Terminate for MATLABSystem: '<S1>/Blue' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_m.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_m.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_m.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_m.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Blue' */

  /* Terminate for MATLABSystem: '<S1>/Green' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_c.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_c.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_c.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_c.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Green' */

  /* Terminate for MATLABSystem: '<S1>/Red' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Red' */
  /* End of Terminate for SubSystem: '<Root>/App task 10 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Bus task 100 ms' */
  /* Terminate for MATLABSystem: '<S3>/CAN 0x150' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_n.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_n.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CAN 0x150' */

  /* Terminate for MATLABSystem: '<S3>/CAN 0x151' */
  if (!Fault_Manager_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted) {
    Fault_Manager_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((Fault_Manager_MPC5744P_coder_DW.obj_l.isInitialized == 1) &&
        Fault_Manager_MPC5744P_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CAN 0x151' */
  /* End of Terminate for SubSystem: '<Root>/Bus task 100 ms' */

  /* Terminate for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' incorporates:
   *  SubSystem: '<Root>/uartWrite'
   */
  Fault_Manage_uartWrite_Term();

  /* End of Terminate for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' */
}
