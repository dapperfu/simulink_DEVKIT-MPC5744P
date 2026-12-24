/*
 * FreeRTOS_XCP_MPC5744P_coder.c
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

#include "FreeRTOS_XCP_MPC5744P_coder.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <string.h>
#include <math.h>

/* Exported block signals */
uint16_T XCP_MEAS(adc_raw, "xcp");                      /* '<S1>/Raw' */
uint8_T XCP_MEAS(counter, "xcp");                       /* '<S2>/Counter' */
uint8_T XCP_MEAS(led_color, "xcp");                     /* '<S1>/Colour' */

/* Exported block parameters */
extern __typeof__(led_blue_enable) XCP_CAL(led_blue_enable);
uint8_T led_blue_enable = 1U;          /* Variable: led_blue_enable
                                        * Referenced by: '<S1>/led_blue_enable'
                                        */
extern __typeof__(led_green_enable) XCP_CAL(led_green_enable);
uint8_T led_green_enable = 1U;         /* Variable: led_green_enable
                                        * Referenced by: '<S1>/led_green_enable'
                                        */
extern __typeof__(led_red_enable) XCP_CAL(led_red_enable);
uint8_T led_red_enable = 1U;           /* Variable: led_red_enable
                                        * Referenced by: '<S1>/led_red_enable'
                                        */

/* Block states (default storage) */
DW_FreeRTOS_XCP_MPC5744P_code_T FreeRTOS_XCP_MPC5744P_coder_DW;

/* Real-time model */
static RT_MODEL_FreeRTOS_XCP_MPC5744_T FreeRTOS_XCP_MPC5744P_coder_M_;
RT_MODEL_FreeRTOS_XCP_MPC5744_T *const FreeRTOS_XCP_MPC5744P_coder_M =
  &FreeRTOS_XCP_MPC5744P_coder_M_;

/* Model step function for TID0 */
void FreeRTOS_XCP_MPC5744P_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  /* (no output/update code required) */
}

/* Model step function for TID1 */
void FreeRTOS_XCP_MPC5744P_coder_step1(void) /* Sample time: [0.01s, 0.0s] */
{
  int32_T i;
  char_T b[13];
  static const char_T b_0[13] = "FreeRTOS_XCP";

  /* MATLABSystem: '<Root>/XcpCan' */
  for (i = 0; i < 13; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_can_step(0, 2016U, 2017U, 0, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpCan' */
}

/* Model step function for TID2 */
void FreeRTOS_XCP_MPC5744P_coder_step2(void) /* Sample time: [0.1s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data_o[8];
  uint8_T c_status;
  uint8_T color;

  /* Outputs for Atomic SubSystem: '<Root>/ADC task 100 ms' */
  /* DataTypeConversion: '<S1>/Raw' incorporates:
   *  MATLABSystem: '<S1>/Pot'
   */
  dk_blk_potentiometer_step(&adc_raw, &c_status);

  /* MATLAB Function: '<S1>/Colour' incorporates:
   *  Constant: '<S1>/led_blue_enable'
   *  Constant: '<S1>/led_green_enable'
   *  Constant: '<S1>/led_red_enable'
   */
  color = (uint8_T)(adc_raw >> 9);
  if (led_red_enable == 0) {
    color = (uint8_T)(color & 254);
  }

  if (led_green_enable == 0) {
    color = (uint8_T)(color & 253);
  }

  if (led_blue_enable == 0) {
    color = (uint8_T)(color & 251);
  }

  for (i = 0; i < 8; i++) {
    rtb_data_o[i] = 0U;
  }

  rtb_data_o[0] = color;
  rtb_data_o[1] = (uint8_T)(adc_raw >> 8);
  rtb_data_o[2] = (uint8_T)(adc_raw & 255U);
  led_color = color;

  /* MATLABSystem: '<S1>/Blue' incorporates:
   *  MATLAB Function: '<S1>/Colour'
   */
  dk_blk_rgb_led_step(2, (uint8_T)((color & 4U) != 0U), &c_status);

  /* MATLABSystem: '<S1>/CAN 0x101' */
  dk_blk_can_transmit_step(0, 257U, 0, 3, &rtb_data_o[0], &c_status);

  /* MATLABSystem: '<S1>/Green' incorporates:
   *  MATLAB Function: '<S1>/Colour'
   */
  dk_blk_rgb_led_step(1, (uint8_T)((color & 2U) != 0U), &c_status);

  /* MATLABSystem: '<S1>/Red' incorporates:
   *  MATLAB Function: '<S1>/Colour'
   */
  dk_blk_rgb_led_step(0, (uint8_T)((color & 1U) != 0U), &c_status);

  /* End of Outputs for SubSystem: '<Root>/ADC task 100 ms' */
}

/* Model step function for TID3 */
void FreeRTOS_XCP_MPC5744P_coder_step3(void) /* Sample time: [1.0s, 0.0s] */
{
  int32_T i;
  int32_T i_0;
  int32_T n;
  int32_T s5_iter;
  int8_T y_data[8];
  uint8_T rtb_text[128];
  uint8_T rtb_data[8];
  uint8_T rtb_data_p[8];
  uint8_T c_sent;
  uint8_T c_status;
  static const uint8_T b[98] = { 13U, 10U, 70U, 114U, 101U, 101U, 82U, 84U, 79U,
    83U, 95U, 88U, 67U, 80U, 95U, 77U, 80U, 67U, 53U, 55U, 52U, 52U, 80U, 58U,
    32U, 99U, 111U, 117U, 110U, 116U, 101U, 114U, 32U, 111U, 110U, 32U, 85U, 65U,
    82U, 84U, 32U, 97U, 110U, 100U, 32U, 67U, 65U, 78U, 32U, 48U, 120U, 49U, 48U,
    48U, 44U, 32U, 65U, 68U, 67U, 32U, 111U, 110U, 32U, 67U, 65U, 78U, 32U, 48U,
    120U, 49U, 48U, 49U, 44U, 32U, 88U, 67U, 80U, 32U, 111U, 110U, 32U, 67U, 65U,
    78U, 32U, 48U, 120U, 55U, 69U, 48U, 47U, 48U, 120U, 55U, 69U, 49U, 13U, 10U
  };

  static const uint8_T c[8] = { 99U, 111U, 117U, 110U, 116U, 101U, 114U, 61U };

  /* Outputs for Atomic SubSystem: '<Root>/Counter task 1 s' */
  /* MATLAB Function: '<S2>/Counter' */
  memset(&rtb_text[0], 0, sizeof(uint8_T) << 7U);
  n = 0;
  if (FreeRTOS_XCP_MPC5744P_coder_DW.first) {
    memcpy(&rtb_text[0], &b[0], 98U * sizeof(uint8_T));
    n = 98;
    FreeRTOS_XCP_MPC5744P_coder_DW.first = false;
  }

  for (i_0 = 0; i_0 < 8; i_0++) {
    rtb_text[i_0 + n] = c[i_0];
  }

  n += 8;
  if (FreeRTOS_XCP_MPC5744P_coder_DW.v >= 100) {
    n++;
    rtb_text[n - 1] = (uint8_T)((int32_T)floor((real_T)
      FreeRTOS_XCP_MPC5744P_coder_DW.v / 100.0) + 48);
  }

  if (FreeRTOS_XCP_MPC5744P_coder_DW.v >= 10) {
    n++;
    rtb_text[n - 1] = (uint8_T)(fmod(floor((real_T)
      FreeRTOS_XCP_MPC5744P_coder_DW.v / 10.0), 10.0) + 48.0);
  }

  rtb_text[n] = (uint8_T)(fmod(FreeRTOS_XCP_MPC5744P_coder_DW.v, 10.0) + 48.0);
  rtb_text[n + 1] = 13U;
  rtb_text[n + 2] = 10U;
  counter = FreeRTOS_XCP_MPC5744P_coder_DW.v;
  for (i = 0; i < 8; i++) {
    rtb_data_p[i] = 0U;
  }

  rtb_data_p[0] = FreeRTOS_XCP_MPC5744P_coder_DW.v;
  i_0 = (int32_T)fmod((real_T)FreeRTOS_XCP_MPC5744P_coder_DW.v + 1.0, 256.0);
  if (i_0 < 256) {
    FreeRTOS_XCP_MPC5744P_coder_DW.v = (uint8_T)i_0;
  } else {
    FreeRTOS_XCP_MPC5744P_coder_DW.v = MAX_uint8_T;
  }

  /* Outputs for Iterator SubSystem: '<S2>/UART write' incorporates:
   *  ForIterator: '<S5>/For Iterator'
   */
  i_0 = (int32_T)ceil(((real_T)n + 3.0) / 8.0);
  for (s5_iter = 0; s5_iter < i_0; s5_iter++) {
    int32_T first;
    int32_T y_size_idx_1;
    uint8_T n_0;

    /* MATLAB Function: '<S5>/Chunk' incorporates:
     *  MATLAB Function: '<S2>/Counter'
     */
    first = s5_iter << 3;
    i = (int32_T)fmin(8.0, (real_T)(n - first) + 3.0);
    if (i >= 0) {
      n_0 = (uint8_T)i;
    } else {
      n_0 = 0U;
    }

    for (i = 0; i < 8; i++) {
      rtb_data[i] = 0U;
    }

    if (n_0 < 1) {
      y_size_idx_1 = 0;
    } else {
      int32_T loop_ub;
      y_size_idx_1 = n_0;
      loop_ub = n_0;
      for (i = 0; i < loop_ub; i++) {
        y_data[i] = (int8_T)(i + 1);
      }
    }

    for (i = 0; i < y_size_idx_1; i++) {
      rtb_data[i] = rtb_text[(y_data[i] + first) - 1];
    }

    /* MATLABSystem: '<S5>/UART TX' incorporates:
     *  MATLAB Function: '<S5>/Chunk'
     */
    dk_blk_uart_transmit_step(1, &rtb_data[0], n_0, &c_sent, &c_status);
  }

  /* End of Outputs for SubSystem: '<S2>/UART write' */

  /* MATLABSystem: '<S2>/CAN 0x100' */
  dk_blk_can_transmit_step(0, 256U, 0, 1, &rtb_data_p[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Counter task 1 s' */
}

/* Model initialize function */
void FreeRTOS_XCP_MPC5744P_coder_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (FreeRTOS_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (FreeRTOS_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (FreeRTOS_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[2] = 100;
  (FreeRTOS_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[3] = 1000;

  /* initialize error status */
  rtmSetErrorStatus(FreeRTOS_XCP_MPC5744P_coder_M, (NULL));

  /* block I/O */

  /* exported global signals */
  adc_raw = 0U;
  counter = 0U;
  led_color = 0U;

  /* states (dwork) */
  (void) memset((void *)&FreeRTOS_XCP_MPC5744P_coder_DW, 0,
                sizeof(DW_FreeRTOS_XCP_MPC5744P_code_T));

  {
    int32_T i;
    char_T b[13];
    static const char_T b_0[13] = "FreeRTOS_XCP";

    /* SystemInitialize for Atomic SubSystem: '<Root>/ADC task 100 ms' */
    /* Start for MATLABSystem: '<S1>/Pot' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_bj = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.InitStatus = dk_blk_potentiometer_init();
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Blue' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_l = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.InitStatus = dk_blk_rgb_led_init(2);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/CAN 0x101' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_d = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.InitStatus = dk_blk_can_transmit_init(0,
      257U, 0, 3);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Green' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_g = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.InitStatus = dk_blk_rgb_led_init(1);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Red' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_o = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.isSetupComplete = true;

    /* End of SystemInitialize for SubSystem: '<Root>/ADC task 100 ms' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/Counter task 1 s' */
    /* SystemInitialize for Iterator SubSystem: '<S2>/UART write' */
    /* Start for MATLABSystem: '<S5>/UART TX' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_b = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.InitStatus = dk_blk_uart_transmit_init
      (1);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.isSetupComplete = true;

    /* End of SystemInitialize for SubSystem: '<S2>/UART write' */

    /* SystemInitialize for MATLAB Function: '<S2>/Counter' */
    FreeRTOS_XCP_MPC5744P_coder_DW.v = 0U;
    FreeRTOS_XCP_MPC5744P_coder_DW.first = true;

    /* Start for MATLABSystem: '<S2>/CAN 0x100' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_j = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.InitStatus = dk_blk_can_transmit_init(0,
      256U, 0, 1);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isSetupComplete = true;

    /* End of SystemInitialize for SubSystem: '<Root>/Counter task 1 s' */

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 13; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 2016U, 2017U, 0, 8, 256, &b[0]);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */
  }
}

/* Model terminate function */
void FreeRTOS_XCP_MPC5744P_coder_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */

  /* Terminate for Atomic SubSystem: '<Root>/ADC task 100 ms' */
  /* Terminate for MATLABSystem: '<S1>/Pot' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Pot' */

  /* Terminate for MATLABSystem: '<S1>/Blue' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Blue' */

  /* Terminate for MATLABSystem: '<S1>/CAN 0x101' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_a.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/CAN 0x101' */

  /* Terminate for MATLABSystem: '<S1>/Green' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Green' */

  /* Terminate for MATLABSystem: '<S1>/Red' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Red' */
  /* End of Terminate for SubSystem: '<Root>/ADC task 100 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Counter task 1 s' */
  /* Terminate for Iterator SubSystem: '<S2>/UART write' */
  /* Terminate for MATLABSystem: '<S5>/UART TX' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_jv.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/UART TX' */
  /* End of Terminate for SubSystem: '<S2>/UART write' */

  /* Terminate for MATLABSystem: '<S2>/CAN 0x100' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/CAN 0x100' */
  /* End of Terminate for SubSystem: '<Root>/Counter task 1 s' */
}
