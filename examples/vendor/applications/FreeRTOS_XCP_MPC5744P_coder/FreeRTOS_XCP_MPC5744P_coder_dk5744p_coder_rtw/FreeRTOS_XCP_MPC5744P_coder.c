/*
 * FreeRTOS_XCP_MPC5744P_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "FreeRTOS_XCP_MPC5744P_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:54:33 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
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
#include <math.h>
#include <string.h>

/* Exported block signals */
uint16_T XCP_MEAS(adc_raw, "xcp");                      /* '<S5>/Raw' */
uint8_T XCP_MEAS(counter, "xcp");                       /* '<S3>/Counter' */
uint8_T XCP_MEAS(led_color, "xcp");                     /* '<S5>/Colour' */

/* Exported block parameters */
extern __typeof__(led_blue_enable) XCP_CAL(led_blue_enable);
uint8_T led_blue_enable = 1U;          /* Variable: led_blue_enable
                                        * Referenced by: '<S5>/led_blue_enable'
                                        */
extern __typeof__(led_green_enable) XCP_CAL(led_green_enable);
uint8_T led_green_enable = 1U;         /* Variable: led_green_enable
                                        * Referenced by: '<S5>/led_green_enable'
                                        */
extern __typeof__(led_red_enable) XCP_CAL(led_red_enable);
uint8_T led_red_enable = 1U;           /* Variable: led_red_enable
                                        * Referenced by: '<S5>/led_red_enable'
                                        */

/* Block states (default storage) */
DW_FreeRTOS_XCP_MPC5744P_code_T FreeRTOS_XCP_MPC5744P_coder_DW;

/* Real-time model */
static RT_MODEL_FreeRTOS_XCP_MPC5744_T FreeRTOS_XCP_MPC5744P_coder_M_;
RT_MODEL_FreeRTOS_XCP_MPC5744_T *const FreeRTOS_XCP_MPC5744P_coder_M =
  &FreeRTOS_XCP_MPC5744P_coder_M_;

/* Start for Simulink Function: '<Root>/uartWrite' */
void FreeRTOS_XC_uartWrite_Start(void)
{
  /* Start for Iterator SubSystem: '<S4>/UART write' */
  /* Start for MATLABSystem: '<S10>/UART TX' */
  FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted = false;
  FreeRTOS_XCP_MPC5744P_coder_DW.objisempty = true;
  FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.InitStatus = dk_blk_uart_transmit_init(1);
  FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.isSetupComplete = true;

  /* End of Start for SubSystem: '<S4>/UART write' */
}

/* Output and update for Simulink Function: '<Root>/uartWrite' */
void FreeRTOS_XCP_MPC5744P_coder_uartWrite(const uint8_T rtu_text[128], uint8_T
  rtu_len, uint8_T rtu_chunks)
{
  int32_T i;
  int32_T s10_iter;
  int8_T y_data[8];
  uint8_T rtb_data[8];
  uint8_T c_sent;
  uint8_T c_status;

  /* Outputs for Iterator SubSystem: '<S4>/UART write' incorporates:
   *  ForIterator: '<S10>/For Iterator'
   */
  /* SignalConversion generated from: '<S4>/chunks' */
  for (s10_iter = 0; s10_iter < rtu_chunks; s10_iter++) {
    int32_T first;
    int32_T y_size_idx_1;
    uint8_T n;

    /* MATLAB Function: '<S10>/Chunk' incorporates:
     *  SignalConversion generated from: '<S4>/len'
     *  SignalConversion generated from: '<S4>/text'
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

  /* End of SignalConversion generated from: '<S4>/chunks' */
  /* End of Outputs for SubSystem: '<S4>/UART write' */
}

/* Termination for Simulink Function: '<Root>/uartWrite' */
void FreeRTOS_XCP_uartWrite_Term(void)
{
  /* Terminate for Iterator SubSystem: '<S4>/UART write' */
  /* Terminate for MATLABSystem: '<S10>/UART TX' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_no.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S10>/UART TX' */
  /* End of Terminate for SubSystem: '<S4>/UART write' */
}

/* Model step function for TID0 */
void FreeRTOS_XCP_MPC5744P_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data[8];
  uint8_T c_status;
  uint8_T color;
  boolean_T rtb_go;

  /* Outputs for Atomic SubSystem: '<Root>/ADC task 100 ms' */
  /* MATLAB Function: '<S1>/Phase' */
  rtb_go = (FreeRTOS_XCP_MPC5744P_coder_DW.k == 5);
  FreeRTOS_XCP_MPC5744P_coder_DW.k = (uint8_T)fmod((real_T)
    FreeRTOS_XCP_MPC5744P_coder_DW.k + 1.0, 100.0);

  /* Outputs for Enabled SubSystem: '<S1>/Every 100 ms' incorporates:
   *  EnablePort: '<S5>/Enable'
   */
  if (rtb_go) {
    /* DataTypeConversion: '<S5>/Raw' incorporates:
     *  MATLABSystem: '<S5>/Pot'
     */
    dk_blk_potentiometer_step(&adc_raw, &c_status);

    /* MATLAB Function: '<S5>/Colour' incorporates:
     *  Constant: '<S5>/led_blue_enable'
     *  Constant: '<S5>/led_green_enable'
     *  Constant: '<S5>/led_red_enable'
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
      rtb_data[i] = 0U;
    }

    rtb_data[0] = color;
    rtb_data[1] = (uint8_T)(adc_raw >> 8);
    rtb_data[2] = (uint8_T)(adc_raw & 255U);
    led_color = color;

    /* MATLABSystem: '<S5>/Blue' incorporates:
     *  MATLAB Function: '<S5>/Colour'
     */
    dk_blk_rgb_led_step(2, (uint8_T)((color & 4U) != 0U), &c_status);

    /* MATLABSystem: '<S5>/CAN 0x101' */
    dk_blk_can_transmit_step(0, 257U, 0, 3, &rtb_data[0], &c_status);

    /* MATLABSystem: '<S5>/Green' incorporates:
     *  MATLAB Function: '<S5>/Colour'
     */
    dk_blk_rgb_led_step(1, (uint8_T)((color & 2U) != 0U), &c_status);

    /* MATLABSystem: '<S5>/Red' incorporates:
     *  MATLAB Function: '<S5>/Colour'
     */
    dk_blk_rgb_led_step(0, (uint8_T)((color & 1U) != 0U), &c_status);
  }

  /* End of Outputs for SubSystem: '<S1>/Every 100 ms' */
  /* End of Outputs for SubSystem: '<Root>/ADC task 100 ms' */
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
void FreeRTOS_XCP_MPC5744P_coder_step2(void) /* Sample time: [1.0s, 0.0s] */
{
  int32_T i;
  int32_T n;
  uint8_T rtb_text_g[128];
  uint8_T rtb_data[8];
  uint8_T c_status;
  static const uint8_T b[8] = { 99U, 111U, 117U, 110U, 116U, 101U, 114U, 61U };

  /* Outputs for Atomic SubSystem: '<Root>/Counter task 1 s' */
  /* MATLAB Function: '<S3>/Counter' */
  memset(&rtb_text_g[0], 0, sizeof(uint8_T) << 7U);
  for (i = 0; i < 8; i++) {
    rtb_text_g[i] = b[i];
  }

  n = 8;
  if (FreeRTOS_XCP_MPC5744P_coder_DW.v >= 100) {
    n = 9;
    rtb_text_g[8] = (uint8_T)((int32_T)floor((real_T)
      FreeRTOS_XCP_MPC5744P_coder_DW.v / 100.0) + 48);
  }

  if (FreeRTOS_XCP_MPC5744P_coder_DW.v >= 10) {
    n++;
    rtb_text_g[n - 1] = (uint8_T)(fmod(floor((real_T)
      FreeRTOS_XCP_MPC5744P_coder_DW.v / 10.0), 10.0) + 48.0);
  }

  rtb_text_g[n] = (uint8_T)(fmod(FreeRTOS_XCP_MPC5744P_coder_DW.v, 10.0) + 48.0);
  rtb_text_g[n + 1] = 13U;
  rtb_text_g[n + 2] = 10U;
  counter = FreeRTOS_XCP_MPC5744P_coder_DW.v;
  for (i = 0; i < 8; i++) {
    rtb_data[i] = 0U;
  }

  rtb_data[0] = FreeRTOS_XCP_MPC5744P_coder_DW.v;
  i = (int32_T)fmod((real_T)FreeRTOS_XCP_MPC5744P_coder_DW.v + 1.0, 256.0);
  if (i < 256) {
    FreeRTOS_XCP_MPC5744P_coder_DW.v = (uint8_T)i;
  } else {
    FreeRTOS_XCP_MPC5744P_coder_DW.v = MAX_uint8_T;
  }

  /* FunctionCaller: '<S3>/UART write' incorporates:
   *  MATLAB Function: '<S3>/Counter'
   */
  FreeRTOS_XCP_MPC5744P_coder_uartWrite(rtb_text_g, (uint8_T)(n + 3), 2U);

  /* MATLABSystem: '<S3>/CAN 0x100' */
  dk_blk_can_transmit_step(0, 256U, 0, 1, &rtb_data[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Counter task 1 s' */
}

/* Model initialize function */
void FreeRTOS_XCP_MPC5744P_coder_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (FreeRTOS_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (FreeRTOS_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (FreeRTOS_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[2] = 1000;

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

    /* Start for Atomic SubSystem: '<Root>/ADC task 100 ms' */
    /* Start for Enabled SubSystem: '<S1>/Every 100 ms' */
    /* Start for MATLABSystem: '<S5>/Pot' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_k = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.InitStatus = dk_blk_potentiometer_init();
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isSetupComplete = true;

    /* Start for MATLABSystem: '<S5>/Blue' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_j = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.InitStatus = dk_blk_rgb_led_init(2);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.isSetupComplete = true;

    /* Start for MATLABSystem: '<S5>/CAN 0x101' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_cd = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.InitStatus = dk_blk_can_transmit_init(0,
      257U, 0, 3);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.isSetupComplete = true;

    /* Start for MATLABSystem: '<S5>/Green' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_o = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.InitStatus = dk_blk_rgb_led_init(1);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isSetupComplete = true;

    /* Start for MATLABSystem: '<S5>/Red' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_c = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.isSetupComplete = true;

    /* End of Start for SubSystem: '<S1>/Every 100 ms' */
    /* End of Start for SubSystem: '<Root>/ADC task 100 ms' */

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_g = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h5.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 13; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 2016U, 2017U, 0, 8, 256, &b[0]);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h5.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */

    /* Start for Atomic SubSystem: '<Root>/Counter task 1 s' */
    /* Start for MATLABSystem: '<S3>/CAN 0x100' */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = false;
    FreeRTOS_XCP_MPC5744P_coder_DW.objisempty_i = true;
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.InitStatus = dk_blk_can_transmit_init(0,
      256U, 0, 1);
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/Counter task 1 s' */

    /* Start for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' incorporates:
     *  SubSystem: '<Root>/uartWrite'
     */
    FreeRTOS_XC_uartWrite_Start();

    /* End of Start for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' */
  }

  {
    uint8_T rtb_text_d[128];
    static const uint8_T b[98] = { 13U, 10U, 70U, 114U, 101U, 101U, 82U, 84U,
      79U, 83U, 95U, 88U, 67U, 80U, 95U, 77U, 80U, 67U, 53U, 55U, 52U, 52U, 80U,
      58U, 32U, 99U, 111U, 117U, 110U, 116U, 101U, 114U, 32U, 111U, 110U, 32U,
      85U, 65U, 82U, 84U, 32U, 97U, 110U, 100U, 32U, 67U, 65U, 78U, 32U, 48U,
      120U, 49U, 48U, 48U, 44U, 32U, 65U, 68U, 67U, 32U, 111U, 110U, 32U, 67U,
      65U, 78U, 32U, 48U, 120U, 49U, 48U, 49U, 44U, 32U, 88U, 67U, 80U, 32U,
      111U, 110U, 32U, 67U, 65U, 78U, 32U, 48U, 120U, 55U, 69U, 48U, 47U, 48U,
      120U, 55U, 69U, 49U, 13U, 10U };

    /* SystemInitialize for Atomic SubSystem: '<Root>/Counter task 1 s' */
    /* SystemInitialize for MATLAB Function: '<S3>/Counter' */
    FreeRTOS_XCP_MPC5744P_coder_DW.v = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/Counter task 1 s' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/ADC task 100 ms' */
    /* SystemInitialize for MATLAB Function: '<S1>/Phase' */
    FreeRTOS_XCP_MPC5744P_coder_DW.k = 0U;

    /* End of SystemInitialize for SubSystem: '<Root>/ADC task 100 ms' */

    /* Outputs for Atomic SubSystem: '<Root>/Banner' */
    /* MATLAB Function: '<S2>/Text' */
    memset(&rtb_text_d[0], 0, sizeof(uint8_T) << 7U);
    memcpy(&rtb_text_d[0], &b[0], 98U * sizeof(uint8_T));

    /* FunctionCaller: '<S2>/UART write' incorporates:
     *  MATLAB Function: '<S2>/Text'
     */
    FreeRTOS_XCP_MPC5744P_coder_uartWrite(rtb_text_d, 98U, 13U);

    /* End of Outputs for SubSystem: '<Root>/Banner' */
  }
}

/* Model terminate function */
void FreeRTOS_XCP_MPC5744P_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/ADC task 100 ms' */
  /* Terminate for Enabled SubSystem: '<S1>/Every 100 ms' */
  /* Terminate for MATLABSystem: '<S5>/Pot' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_j.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Pot' */

  /* Terminate for MATLABSystem: '<S5>/Blue' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_d.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Blue' */

  /* Terminate for MATLABSystem: '<S5>/CAN 0x101' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_n.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/CAN 0x101' */

  /* Terminate for MATLABSystem: '<S5>/Green' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Green' */

  /* Terminate for MATLABSystem: '<S5>/Red' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Red' */
  /* End of Terminate for SubSystem: '<S1>/Every 100 ms' */
  /* End of Terminate for SubSystem: '<Root>/ADC task 100 ms' */

  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h5.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_h5.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_h5.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */

  /* Terminate for Atomic SubSystem: '<Root>/Counter task 1 s' */
  /* Terminate for MATLABSystem: '<S3>/CAN 0x100' */
  if (!FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted) {
    FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isInitialized == 1) &&
        FreeRTOS_XCP_MPC5744P_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CAN 0x100' */
  /* End of Terminate for SubSystem: '<Root>/Counter task 1 s' */

  /* Terminate for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' incorporates:
   *  SubSystem: '<Root>/uartWrite'
   */
  FreeRTOS_XCP_uartWrite_Term();

  /* End of Terminate for S-Function (sfun_private_function_caller) generated from: '<Root>/uartWrite' */
}
