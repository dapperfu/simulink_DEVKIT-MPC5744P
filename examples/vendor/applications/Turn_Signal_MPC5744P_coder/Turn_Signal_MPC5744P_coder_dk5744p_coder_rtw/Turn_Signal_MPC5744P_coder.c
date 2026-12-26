/*
 * Turn_Signal_MPC5744P_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Turn_Signal_MPC5744P_coder".
 *
 * Model version              : 2.5
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:55:48 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Turn_Signal_MPC5744P_coder.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <math.h>
#include <string.h>
#include "num_8LT3ce43.h"

/* Exported block signals */
uint16_T XCP_MEAS(potentiometer, "xcp");                /* '<S4>/Raw' */
uint16_T XCP_MEAS(flash_period_ms, "xcp");              /* '<S1>/App' */
uint16_T XCP_MEAS(flash_timer_ms, "xcp");               /* '<S1>/App' */
uint8_T XCP_MEAS(button1, "xcp");                       /* '<S4>/Debounce' */
uint8_T XCP_MEAS(button2, "xcp");                       /* '<S4>/Debounce' */
uint8_T XCP_MEAS(led_red, "xcp");                       /* '<S1>/App' */
uint8_T XCP_MEAS(led_green, "xcp");                     /* '<S1>/App' */
uint8_T XCP_MEAS(led_blue, "xcp");                      /* '<S1>/App' */
uint8_T XCP_MEAS(turn_mode, "xcp");                     /* '<S1>/App' */
uint8_T XCP_MEAS(lane_change, "xcp");                   /* '<S1>/App' */
uint8_T XCP_MEAS(flashes_left, "xcp");                  /* '<S1>/App' */
uint8_T XCP_MEAS(flash_count, "xcp");                   /* '<S1>/App' */

/* Exported block parameters */
extern __typeof__(cal_period_fast_ms) XCP_CAL(cal_period_fast_ms);
uint16_T cal_period_fast_ms = 500U;    /* Variable: cal_period_fast_ms
                                        * Referenced by: '<S1>/cal_period_fast_ms'
                                        */
extern __typeof__(cal_period_slow_ms) XCP_CAL(cal_period_slow_ms);
uint16_T cal_period_slow_ms = 1000U;   /* Variable: cal_period_slow_ms
                                        * Referenced by: '<S1>/cal_period_slow_ms'
                                        */
extern __typeof__(cal_tap_ms) XCP_CAL(cal_tap_ms);
uint16_T cal_tap_ms = 300U;            /* Variable: cal_tap_ms
                                        * Referenced by: '<S1>/cal_tap_ms'
                                        */
extern __typeof__(cal_lane_change_flashes) XCP_CAL(cal_lane_change_flashes);
uint8_T cal_lane_change_flashes = 3U;  /* Variable: cal_lane_change_flashes
                                        * Referenced by: '<S1>/cal_lane_change_flashes'
                                        */
extern __typeof__(cal_on_percent) XCP_CAL(cal_on_percent);
uint8_T cal_on_percent = 50U;          /* Variable: cal_on_percent
                                        * Referenced by: '<S1>/cal_on_percent'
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
DW_Turn_Signal_MPC5744P_coder_T Turn_Signal_MPC5744P_coder_DW;

/* Real-time model */
static RT_MODEL_Turn_Signal_MPC5744P_T Turn_Signal_MPC5744P_coder_M_;
RT_MODEL_Turn_Signal_MPC5744P_T *const Turn_Signal_MPC5744P_coder_M =
  &Turn_Signal_MPC5744P_coder_M_;

/* Start for Simulink Function: '<Root>/uartWrite' */
void Turn_Signal_uartWrite_Start(void)
{
  /* Start for Iterator SubSystem: '<S5>/UART write' */
  /* Start for MATLABSystem: '<S10>/UART TX' */
  Turn_Signal_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted = false;
  Turn_Signal_MPC5744P_coder_DW.objisempty = true;
  Turn_Signal_MPC5744P_coder_DW.obj_no.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Turn_Signal_MPC5744P_coder_DW.obj_no.InitStatus = dk_blk_uart_transmit_init(1);
  Turn_Signal_MPC5744P_coder_DW.obj_no.isSetupComplete = true;

  /* End of Start for SubSystem: '<S5>/UART write' */
}

/* Output and update for Simulink Function: '<Root>/uartWrite' */
void Turn_Signal_MPC5744P_coder_uartWrite(const uint8_T rtu_text[128], uint8_T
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
void Turn_Signal__uartWrite_Term(void)
{
  /* Terminate for Iterator SubSystem: '<S5>/UART write' */
  /* Terminate for MATLABSystem: '<S10>/UART TX' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_no.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_no.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S10>/UART TX' */
  /* End of Terminate for SubSystem: '<S5>/UART write' */
}

/* Model step function for TID0 */
void Turn_Signal_MPC5744P_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  int32_T i;
  uint32_T tmp;
  char_T b[12];
  uint8_T c_pressed;
  uint8_T c_pressed_0;
  uint8_T c_status;
  boolean_T raw_idx_0;
  boolean_T raw_idx_1;
  static const char_T b_0[12] = "Turn_Signal";

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.01s, 0.0s]  */
  (Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_1)++;
  if ((Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_1) > 9) {
    Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_2)++;
  if ((Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_2) > 99) {
    Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_2 = 0;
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

  if (raw_idx_0 == Turn_Signal_MPC5744P_coder_DW.deb[0]) {
    Turn_Signal_MPC5744P_coder_DW.differ[0] = 0U;
  } else {
    tmp = Turn_Signal_MPC5744P_coder_DW.differ[0] + 1U;
    if (Turn_Signal_MPC5744P_coder_DW.differ[0] + 1U > 255U) {
      tmp = 255U;
    }

    Turn_Signal_MPC5744P_coder_DW.differ[0] = (uint8_T)tmp;
    if ((uint8_T)tmp >= 10) {
      Turn_Signal_MPC5744P_coder_DW.deb[0] = !Turn_Signal_MPC5744P_coder_DW.deb
        [0];
      Turn_Signal_MPC5744P_coder_DW.differ[0] = 0U;
    }
  }

  if (raw_idx_1 == Turn_Signal_MPC5744P_coder_DW.deb[1]) {
    Turn_Signal_MPC5744P_coder_DW.differ[1] = 0U;
  } else {
    tmp = Turn_Signal_MPC5744P_coder_DW.differ[1] + 1U;
    if (Turn_Signal_MPC5744P_coder_DW.differ[1] + 1U > 255U) {
      tmp = 255U;
    }

    Turn_Signal_MPC5744P_coder_DW.differ[1] = (uint8_T)tmp;
    if ((uint8_T)tmp >= 10) {
      Turn_Signal_MPC5744P_coder_DW.deb[1] = !Turn_Signal_MPC5744P_coder_DW.deb
        [1];
      Turn_Signal_MPC5744P_coder_DW.differ[1] = 0U;
    }
  }

  button1 = Turn_Signal_MPC5744P_coder_DW.deb[0];
  button2 = Turn_Signal_MPC5744P_coder_DW.deb[1];

  /* End of MATLAB Function: '<S4>/Debounce' */

  /* DataTypeConversion: '<S4>/Raw' incorporates:
   *  MATLABSystem: '<S4>/Pot'
   */
  dk_blk_potentiometer_step(&potentiometer, &c_status);

  /* End of Outputs for SubSystem: '<Root>/IO task 1 ms' */

  /* RateTransition generated from: '<Root>/Bus task 100 ms' */
  if (Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_2 == 1) {
    Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport1_Buf = button1;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf = button2;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf =
      potentiometer;
  }

  /* End of RateTransition generated from: '<Root>/Bus task 100 ms' */

  /* RateTransition generated from: '<Root>/App task 10 ms' */
  if (Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID0_1 == 1) {
    Turn_Signal_MPC5744P_coder_DW.b1_Buffer = button1;

    /* RateTransition generated from: '<Root>/App task 10 ms' */
    Turn_Signal_MPC5744P_coder_DW.b2_Buffer = button2;

    /* RateTransition generated from: '<Root>/App task 10 ms' */
    Turn_Signal_MPC5744P_coder_DW.potentiometer_Buffer = potentiometer;
  }

  /* End of RateTransition generated from: '<Root>/App task 10 ms' */

  /* MATLABSystem: '<Root>/XcpCan' */
  for (i = 0; i < 12; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_can_step(0, 2016U, 2017U, 0, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpCan' */
}

/* Model step function for TID1 */
void Turn_Signal_MPC5744P_coder_step1(void) /* Sample time: [0.01s, 0.0s] */
{
  uint32_T p32;
  uint32_T qY;
  int8_T start;
  uint8_T side;
  boolean_T guard1;
  boolean_T lit;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID1_2)++;
  if ((Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID1_2) > 9) {
    Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID1_2 = 0;
  }

  /* Outputs for Atomic SubSystem: '<Root>/App task 10 ms' */
  /* MATLAB Function: '<S1>/App' incorporates:
   *  Constant: '<S1>/cal_lane_change_flashes'
   *  Constant: '<S1>/cal_on_percent'
   *  Constant: '<S1>/cal_period_fast_ms'
   *  Constant: '<S1>/cal_period_slow_ms'
   *  Constant: '<S1>/cal_tap_ms'
   *  RateTransition generated from: '<Root>/App task 10 ms'
   * */
  guard1 = false;
  if ((Turn_Signal_MPC5744P_coder_DW.b1_Buffer != 0) &&
      (Turn_Signal_MPC5744P_coder_DW.b2_Buffer != 0)) {
    if ((Turn_Signal_MPC5744P_coder_DW.l1 == 0) ||
        (Turn_Signal_MPC5744P_coder_DW.l2 == 0)) {
      if (Turn_Signal_MPC5744P_coder_DW.tm_l == 3) {
        start = 0;
      } else {
        start = 3;
      }

      Turn_Signal_MPC5744P_coder_DW.hs = 0U;
      guard1 = true;
    }
  } else {
    side = 0U;
    if ((Turn_Signal_MPC5744P_coder_DW.b1_Buffer != 0) &&
        (Turn_Signal_MPC5744P_coder_DW.l1 == 0)) {
      side = 1U;
    } else if ((Turn_Signal_MPC5744P_coder_DW.b2_Buffer != 0) &&
               (Turn_Signal_MPC5744P_coder_DW.l2 == 0)) {
      side = 2U;
    }

    if ((side != 0) && (Turn_Signal_MPC5744P_coder_DW.tm_l != 3)) {
      if (Turn_Signal_MPC5744P_coder_DW.tm_l == side) {
        start = 0;
        Turn_Signal_MPC5744P_coder_DW.hs = 0U;
      } else {
        start = (int8_T)side;
        Turn_Signal_MPC5744P_coder_DW.hs = side;
        Turn_Signal_MPC5744P_coder_DW.hms = 0U;
      }

      guard1 = true;
    }
  }

  if (guard1) {
    Turn_Signal_MPC5744P_coder_DW.tm_l = (uint8_T)start;
    Turn_Signal_MPC5744P_coder_DW.ln = 0U;
    Turn_Signal_MPC5744P_coder_DW.fd = 0U;
    Turn_Signal_MPC5744P_coder_DW.ft = 0U;
  }

  if (Turn_Signal_MPC5744P_coder_DW.hs != 0) {
    if (Turn_Signal_MPC5744P_coder_DW.hs == 1) {
      lit = (Turn_Signal_MPC5744P_coder_DW.b1_Buffer != 0);
    } else {
      lit = (Turn_Signal_MPC5744P_coder_DW.b2_Buffer != 0);
    }

    if (lit) {
      if (Turn_Signal_MPC5744P_coder_DW.hms < 65525) {
        Turn_Signal_MPC5744P_coder_DW.hms = (uint16_T)
          (Turn_Signal_MPC5744P_coder_DW.hms + 10);
      }
    } else {
      if ((Turn_Signal_MPC5744P_coder_DW.tm_l ==
           Turn_Signal_MPC5744P_coder_DW.hs) &&
          (Turn_Signal_MPC5744P_coder_DW.hms < cal_tap_ms)) {
        Turn_Signal_MPC5744P_coder_DW.ln = 1U;
      }

      Turn_Signal_MPC5744P_coder_DW.hs = 0U;
    }
  }

  Turn_Signal_MPC5744P_coder_DW.l1 = (uint8_T)
    (Turn_Signal_MPC5744P_coder_DW.b1_Buffer != 0);
  Turn_Signal_MPC5744P_coder_DW.l2 = (uint8_T)
    (Turn_Signal_MPC5744P_coder_DW.b2_Buffer != 0);
  if (cal_period_fast_ms <= cal_period_slow_ms) {
    qY = cal_period_fast_ms;
  } else {
    qY = cal_period_slow_ms;
  }

  qY = cal_period_slow_ms - qY;
  if (qY > cal_period_slow_ms) {
    qY = 0U;
  }

  p32 = cal_period_slow_ms - qY *
    Turn_Signal_MPC5744P_coder_DW.potentiometer_Buffer / 4095U;
  if (p32 > cal_period_slow_ms) {
    p32 = 0U;
  }

  if (p32 < 100U) {
    p32 = 100U;
  }

  lit = false;
  if (Turn_Signal_MPC5744P_coder_DW.tm_l == 0) {
    Turn_Signal_MPC5744P_coder_DW.ft = 0U;
    flashes_left = 0U;
  } else {
    if (cal_on_percent <= 100) {
      qY = cal_on_percent;
    } else {
      qY = 100U;
    }

    lit = (Turn_Signal_MPC5744P_coder_DW.ft < p32 * qY / 100U);
    qY = Turn_Signal_MPC5744P_coder_DW.ft + 10U;
    if (Turn_Signal_MPC5744P_coder_DW.ft + 10U > 65535U) {
      qY = 65535U;
    }

    Turn_Signal_MPC5744P_coder_DW.ft = (uint16_T)qY;
    if ((uint16_T)qY >= (int32_T)p32) {
      Turn_Signal_MPC5744P_coder_DW.ft = 0U;
      if (Turn_Signal_MPC5744P_coder_DW.fc == 255) {
        Turn_Signal_MPC5744P_coder_DW.fc = 0U;
      } else {
        Turn_Signal_MPC5744P_coder_DW.fc++;
      }

      if (Turn_Signal_MPC5744P_coder_DW.fd < 255) {
        Turn_Signal_MPC5744P_coder_DW.fd++;
      }
    }

    flashes_left = 0U;
    if (Turn_Signal_MPC5744P_coder_DW.ln != 0) {
      if (Turn_Signal_MPC5744P_coder_DW.fd >= cal_lane_change_flashes) {
        Turn_Signal_MPC5744P_coder_DW.tm_l = 0U;
        Turn_Signal_MPC5744P_coder_DW.ln = 0U;
        Turn_Signal_MPC5744P_coder_DW.fd = 0U;
        Turn_Signal_MPC5744P_coder_DW.ft = 0U;
        lit = false;
      } else {
        qY = (uint32_T)cal_lane_change_flashes -
          Turn_Signal_MPC5744P_coder_DW.fd;
        if (qY > cal_lane_change_flashes) {
          qY = 0U;
        }

        flashes_left = (uint8_T)qY;
      }
    }
  }

  lit = ((Turn_Signal_MPC5744P_coder_DW.tm_l != 0) && lit);
  led_red = (uint8_T)(lit && (Turn_Signal_MPC5744P_coder_DW.tm_l != 2));
  led_green = (uint8_T)(Turn_Signal_MPC5744P_coder_DW.tm_l == 0);
  led_blue = (uint8_T)(lit && (Turn_Signal_MPC5744P_coder_DW.tm_l != 1));
  turn_mode = Turn_Signal_MPC5744P_coder_DW.tm_l;
  lane_change = Turn_Signal_MPC5744P_coder_DW.ln;
  flash_count = Turn_Signal_MPC5744P_coder_DW.fc;
  flash_timer_ms = Turn_Signal_MPC5744P_coder_DW.ft;
  flash_period_ms = (uint16_T)p32;

  /* End of MATLAB Function: '<S1>/App' */

  /* MATLABSystem: '<S1>/Blue' */
  dk_blk_rgb_led_step(2, led_blue, &side);

  /* MATLABSystem: '<S1>/Green' */
  dk_blk_rgb_led_step(1, led_green, &side);

  /* MATLABSystem: '<S1>/Red' */
  dk_blk_rgb_led_step(0, led_red, &side);

  /* End of Outputs for SubSystem: '<Root>/App task 10 ms' */

  /* RateTransition generated from: '<Root>/Bus task 100 ms' */
  if (Turn_Signal_MPC5744P_coder_M->Timing.RateInteraction.TID1_2 == 1) {
    Turn_Signal_MPC5744P_coder_DW.blue_Buffer = led_blue;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.count_Buffer = flash_count;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.green_Buffer = led_green;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.lane_Buffer = lane_change;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.left_Buffer = flashes_left;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.mode_Buffer = turn_mode;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.period_Buffer = flash_period_ms;

    /* RateTransition generated from: '<Root>/Bus task 100 ms' */
    Turn_Signal_MPC5744P_coder_DW.red_Buffer = led_red;
  }

  /* End of RateTransition generated from: '<Root>/Bus task 100 ms' */
}

/* Model step function for TID2 */
void Turn_Signal_MPC5744P_coder_step2(void) /* Sample time: [0.1s, 0.0s] */
{
  int32_T i;
  uint32_T tmp;
  uint32_T tmp_0;
  uint8_T rtb_text_g[128];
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

  static const uint8_T h[6] = { 32U, 109U, 111U, 100U, 101U, 61U };

  static const uint8_T j[5] = { 114U, 105U, 103U, 104U, 116U };

  static const uint8_T k[6] = { 32U, 108U, 97U, 110U, 101U, 61U };

  static const uint8_T l[6] = { 32U, 108U, 101U, 102U, 116U, 61U };

  static const uint8_T m[8] = { 32U, 112U, 101U, 114U, 105U, 111U, 100U, 61U };

  static const uint8_T o[7] = { 32U, 99U, 111U, 117U, 110U, 116U, 61U };

  static const uint8_T r[6] = { 104U, 97U, 122U, 97U, 114U, 100U };

  /* Outputs for Atomic SubSystem: '<Root>/Bus task 100 ms' */
  /* MATLAB Function: '<S3>/Pack' incorporates:
   *  RateTransition generated from: '<Root>/Bus task 100 ms'
   * */
  for (i = 0; i < 8; i++) {
    rtb_io[i] = 0U;
    rtb_status[i] = 0U;
  }

  if (Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf > 127) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)
      (Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf << 1);
  }

  tmp_0 = (uint32_T)
    Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport1_Buf + c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  if (Turn_Signal_MPC5744P_coder_DW.red_Buffer > 63) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Turn_Signal_MPC5744P_coder_DW.red_Buffer << 2);
  }

  tmp_0 += c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  if (Turn_Signal_MPC5744P_coder_DW.green_Buffer > 31) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Turn_Signal_MPC5744P_coder_DW.green_Buffer << 3);
  }

  tmp_0 += c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  if (Turn_Signal_MPC5744P_coder_DW.blue_Buffer > 15) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Turn_Signal_MPC5744P_coder_DW.blue_Buffer << 4);
  }

  tmp_0 += c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  rtb_io[0] = (uint8_T)tmp_0;
  rtb_io[1] = (uint8_T)
    (Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf >> 8);
  rtb_io[2] = (uint8_T)
    (Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf & 255U);
  if (Turn_Signal_MPC5744P_coder_DW.lane_Buffer > 63) {
    c_status = MAX_uint8_T;
  } else {
    c_status = (uint8_T)(Turn_Signal_MPC5744P_coder_DW.lane_Buffer << 2);
  }

  tmp_0 = (uint32_T)Turn_Signal_MPC5744P_coder_DW.mode_Buffer + c_status;
  if (tmp_0 > 255U) {
    tmp_0 = 255U;
  }

  rtb_status[0] = (uint8_T)tmp_0;
  rtb_status[1] = Turn_Signal_MPC5744P_coder_DW.left_Buffer;
  rtb_status[2] = (uint8_T)(Turn_Signal_MPC5744P_coder_DW.period_Buffer >> 8);
  rtb_status[3] = (uint8_T)(Turn_Signal_MPC5744P_coder_DW.period_Buffer & 255U);
  rtb_status[4] = Turn_Signal_MPC5744P_coder_DW.count_Buffer;
  memcpy(&rtb_text_g[0], &b[0], sizeof(uint8_T) << 7U);
  c_status = 4U;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport1_Buf);
  for (i = 0; i < 5; i++) {
    rtb_text_g[c_status + i] = c[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport2_Buf);
  for (i = 0; i < 5; i++) {
    rtb_text_g[c_status + i] = d[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.TmpRTBAtBustask100msInport3_Buf);
  for (i = 0; i < 5; i++) {
    rtb_text_g[c_status + i] = e[i];
  }

  tmp_0 = c_status + 5U;
  if (c_status + 5U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.red_Buffer);
  for (i = 0; i < 7; i++) {
    rtb_text_g[c_status + i] = f[i];
  }

  tmp_0 = c_status + 7U;
  if (c_status + 7U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.green_Buffer);
  for (i = 0; i < 6; i++) {
    rtb_text_g[c_status + i] = g[i];
  }

  tmp_0 = c_status + 6U;
  if (c_status + 6U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.blue_Buffer);
  for (i = 0; i < 6; i++) {
    rtb_text_g[c_status + i] = h[i];
  }

  tmp_0 = c_status + 6U;
  if (c_status + 6U > 255U) {
    tmp_0 = 255U;
  }

  switch ((uint8_T)(Turn_Signal_MPC5744P_coder_DW.mode_Buffer & 3)) {
   case 0U:
    rtb_text_g[(uint8_T)tmp_0] = 111U;
    rtb_text_g[(uint8_T)tmp_0 + 1] = 102U;
    rtb_text_g[(uint8_T)tmp_0 + 2] = 102U;
    tmp = (uint8_T)tmp_0 + 3U;
    if ((uint8_T)tmp_0 + 3U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;

   case 1U:
    rtb_text_g[(uint8_T)tmp_0] = 108U;
    rtb_text_g[(uint8_T)tmp_0 + 1] = 101U;
    rtb_text_g[(uint8_T)tmp_0 + 2] = 102U;
    rtb_text_g[(uint8_T)tmp_0 + 3] = 116U;
    tmp = (uint8_T)tmp_0 + 4U;
    if ((uint8_T)tmp_0 + 4U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;

   case 2U:
    for (i = 0; i < 5; i++) {
      rtb_text_g[(uint8_T)tmp_0 + i] = j[i];
    }

    tmp = (uint8_T)tmp_0 + 5U;
    if ((uint8_T)tmp_0 + 5U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;

   default:
    for (i = 0; i < 6; i++) {
      rtb_text_g[(uint8_T)tmp_0 + i] = r[i];
    }

    tmp = (uint8_T)tmp_0 + 6U;
    if ((uint8_T)tmp_0 + 6U > 255U) {
      tmp = 255U;
    }

    c_status = (uint8_T)tmp;
    break;
  }

  for (i = 0; i < 6; i++) {
    rtb_text_g[c_status + i] = k[i];
  }

  tmp_0 = c_status + 6U;
  if (c_status + 6U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.lane_Buffer);
  for (i = 0; i < 6; i++) {
    rtb_text_g[c_status + i] = l[i];
  }

  tmp_0 = c_status + 6U;
  if (c_status + 6U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.left_Buffer);
  for (i = 0; i < 8; i++) {
    rtb_text_g[c_status + i] = m[i];
  }

  tmp_0 = c_status + 8U;
  if (c_status + 8U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.period_Buffer);
  for (i = 0; i < 7; i++) {
    rtb_text_g[c_status + i] = o[i];
  }

  tmp_0 = c_status + 7U;
  if (c_status + 7U > 255U) {
    tmp_0 = 255U;
  }

  c_status = (uint8_T)tmp_0;
  num_8LT3ce43(rtb_text_g, &c_status, (uint32_T)
               Turn_Signal_MPC5744P_coder_DW.count_Buffer);
  rtb_text_g[c_status] = 13U;
  rtb_text_g[c_status + 1] = 10U;
  tmp_0 = c_status + 2U;
  if (c_status + 2U > 255U) {
    tmp_0 = 255U;
  }

  /* MATLABSystem: '<S3>/CAN 0x140' */
  dk_blk_can_transmit_step(0, 320U, 0, 3, &rtb_io[0], &c_status);

  /* MATLABSystem: '<S3>/CAN 0x141' */
  dk_blk_can_transmit_step(0, 321U, 0, 5, &rtb_status[0], &c_status);

  /* MATLAB Function: '<S3>/Pack' */
  tmp = (uint8_T)tmp_0 + 7U;
  if ((uint8_T)tmp_0 + 7U > 255U) {
    tmp = 255U;
  }

  /* FunctionCaller: '<S3>/UART write' incorporates:
   *  MATLAB Function: '<S3>/Pack'
   */
  Turn_Signal_MPC5744P_coder_uartWrite(rtb_text_g, (uint8_T)tmp_0, (uint8_T)
    ((int32_T)tmp >> 3));

  /* End of Outputs for SubSystem: '<Root>/Bus task 100 ms' */
}

/* Model initialize function */
void Turn_Signal_MPC5744P_coder_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)Turn_Signal_MPC5744P_coder_M, 0,
                sizeof(RT_MODEL_Turn_Signal_MPC5744P_T));

  /* Set task counter limit used by the static main program */
  (Turn_Signal_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (Turn_Signal_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (Turn_Signal_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[2] = 100;

  /* block I/O */

  /* exported global signals */
  potentiometer = 0U;
  flash_period_ms = 0U;
  flash_timer_ms = 0U;
  button1 = 0U;
  button2 = 0U;
  led_red = 0U;
  led_green = 0U;
  led_blue = 0U;
  turn_mode = 0U;
  lane_change = 0U;
  flashes_left = 0U;
  flash_count = 0U;

  /* states (dwork) */
  (void) memset((void *)&Turn_Signal_MPC5744P_coder_DW, 0,
                sizeof(DW_Turn_Signal_MPC5744P_coder_T));

  {
    int32_T i;
    char_T b[12];
    static const char_T b_0[12] = "Turn_Signal";

    /* Start for Atomic SubSystem: '<Root>/IO task 1 ms' */
    /* Start for MATLABSystem: '<S4>/SW1' */
    Turn_Signal_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_d = true;
    Turn_Signal_MPC5744P_coder_DW.obj_k.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj_k.InitStatus = dk_blk_user_switch_init(0);
    Turn_Signal_MPC5744P_coder_DW.obj_k.isSetupComplete = true;

    /* Start for MATLABSystem: '<S4>/SW2' */
    Turn_Signal_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_i = true;
    Turn_Signal_MPC5744P_coder_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj_h.InitStatus = dk_blk_user_switch_init(1);
    Turn_Signal_MPC5744P_coder_DW.obj_h.isSetupComplete = true;

    /* Start for MATLABSystem: '<S4>/Pot' */
    Turn_Signal_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_l = true;
    Turn_Signal_MPC5744P_coder_DW.obj_b.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj_b.InitStatus = dk_blk_potentiometer_init();
    Turn_Signal_MPC5744P_coder_DW.obj_b.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/IO task 1 ms' */

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    Turn_Signal_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_g = true;
    Turn_Signal_MPC5744P_coder_DW.obj_h5.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 12; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 2016U, 2017U, 0, 8, 256, &b[0]);
    Turn_Signal_MPC5744P_coder_DW.obj_h5.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */

    /* Start for Atomic SubSystem: '<Root>/App task 10 ms' */
    /* Start for MATLABSystem: '<S1>/Blue' */
    Turn_Signal_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_gu = true;
    Turn_Signal_MPC5744P_coder_DW.obj_g.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj_g.InitStatus = dk_blk_rgb_led_init(2);
    Turn_Signal_MPC5744P_coder_DW.obj_g.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Green' */
    Turn_Signal_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_h = true;
    Turn_Signal_MPC5744P_coder_DW.obj_e.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj_e.InitStatus = dk_blk_rgb_led_init(1);
    Turn_Signal_MPC5744P_coder_DW.obj_e.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Red' */
    Turn_Signal_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_b = true;
    Turn_Signal_MPC5744P_coder_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    Turn_Signal_MPC5744P_coder_DW.obj.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/App task 10 ms' */

    /* Start for Atomic SubSystem: '<Root>/Bus task 100 ms' */
    /* Start for MATLABSystem: '<S3>/CAN 0x140' */
    Turn_Signal_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_f = true;
    Turn_Signal_MPC5744P_coder_DW.obj_l.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj_l.InitStatus = dk_blk_can_transmit_init(0,
      320U, 0, 3);
    Turn_Signal_MPC5744P_coder_DW.obj_l.isSetupComplete = true;

    /* Start for MATLABSystem: '<S3>/CAN 0x141' */
    Turn_Signal_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted = false;
    Turn_Signal_MPC5744P_coder_DW.objisempty_j = true;
    Turn_Signal_MPC5744P_coder_DW.obj_n.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    Turn_Signal_MPC5744P_coder_DW.obj_n.InitStatus = dk_blk_can_transmit_init(0,
      321U, 0, 5);
    Turn_Signal_MPC5744P_coder_DW.obj_n.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/Bus task 100 ms' */

    /* Start for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' incorporates:
     *  SubSystem: '<Root>/uartWrite'
     */
    Turn_Signal_uartWrite_Start();

    /* End of Start for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' */
  }

  {
    uint8_T rtb_text_d[128];
    static const uint8_T b[69] = { 13U, 10U, 84U, 117U, 114U, 110U, 95U, 83U,
      105U, 103U, 110U, 97U, 108U, 95U, 77U, 80U, 67U, 53U, 55U, 52U, 52U, 80U,
      58U, 32U, 67U, 65U, 78U, 32U, 48U, 120U, 49U, 52U, 48U, 32U, 97U, 110U,
      100U, 32U, 48U, 120U, 49U, 52U, 49U, 44U, 32U, 88U, 67U, 80U, 32U, 111U,
      110U, 32U, 67U, 65U, 78U, 32U, 48U, 120U, 55U, 69U, 48U, 47U, 48U, 120U,
      55U, 69U, 49U, 13U, 10U };

    /* SystemInitialize for Atomic SubSystem: '<Root>/App task 10 ms' */
    /* SystemInitialize for MATLAB Function: '<S1>/App' */
    Turn_Signal_MPC5744P_coder_DW.tm_l = 0U;
    Turn_Signal_MPC5744P_coder_DW.ln = 0U;
    Turn_Signal_MPC5744P_coder_DW.fd = 0U;
    Turn_Signal_MPC5744P_coder_DW.ft = 0U;
    Turn_Signal_MPC5744P_coder_DW.hs = 0U;
    Turn_Signal_MPC5744P_coder_DW.hms = 0U;
    Turn_Signal_MPC5744P_coder_DW.l1 = 0U;
    Turn_Signal_MPC5744P_coder_DW.l2 = 0U;
    Turn_Signal_MPC5744P_coder_DW.fc = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/App task 10 ms' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/IO task 1 ms' */
    /* SystemInitialize for MATLAB Function: '<S4>/Debounce' */
    Turn_Signal_MPC5744P_coder_DW.deb[0] = false;
    Turn_Signal_MPC5744P_coder_DW.differ[0] = 0U;
    Turn_Signal_MPC5744P_coder_DW.deb[1] = false;
    Turn_Signal_MPC5744P_coder_DW.differ[1] = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/IO task 1 ms' */

    /* Outputs for Atomic SubSystem: '<Root>/Banner' */
    /* MATLAB Function: '<S2>/Text' */
    memset(&rtb_text_d[0], 0, sizeof(uint8_T) << 7U);
    memcpy(&rtb_text_d[0], &b[0], 69U * sizeof(uint8_T));

    /* FunctionCaller: '<S2>/UART write' incorporates:
     *  MATLAB Function: '<S2>/Text'
     */
    Turn_Signal_MPC5744P_coder_uartWrite(rtb_text_d, 69U, 9U);

    /* End of Outputs for SubSystem: '<Root>/Banner' */
  }
}

/* Model terminate function */
void Turn_Signal_MPC5744P_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/IO task 1 ms' */
  /* Terminate for MATLABSystem: '<S4>/SW1' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_k.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_k.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/SW1' */

  /* Terminate for MATLABSystem: '<S4>/SW2' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_h.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/SW2' */

  /* Terminate for MATLABSystem: '<S4>/Pot' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_b.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/Pot' */
  /* End of Terminate for SubSystem: '<Root>/IO task 1 ms' */

  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_h5.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_h5.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */

  /* Terminate for Atomic SubSystem: '<Root>/App task 10 ms' */
  /* Terminate for MATLABSystem: '<S1>/Blue' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_g.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Blue' */

  /* Terminate for MATLABSystem: '<S1>/Green' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_e.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Green' */

  /* Terminate for MATLABSystem: '<S1>/Red' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Red' */
  /* End of Terminate for SubSystem: '<Root>/App task 10 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Bus task 100 ms' */
  /* Terminate for MATLABSystem: '<S3>/CAN 0x140' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_l.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CAN 0x140' */

  /* Terminate for MATLABSystem: '<S3>/CAN 0x141' */
  if (!Turn_Signal_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted) {
    Turn_Signal_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((Turn_Signal_MPC5744P_coder_DW.obj_n.isInitialized == 1) &&
        Turn_Signal_MPC5744P_coder_DW.obj_n.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CAN 0x141' */
  /* End of Terminate for SubSystem: '<Root>/Bus task 100 ms' */

  /* Terminate for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' incorporates:
   *  SubSystem: '<Root>/uartWrite'
   */
  Turn_Signal__uartWrite_Term();

  /* End of Terminate for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' */
}
