/*
 * Heartbeat_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Heartbeat_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:57:56 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Heartbeat_coder.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include <math.h>
#include "rtwtypes.h"
#include <string.h>

/* Block states (default storage) */
DW_Heartbeat_coder_T Heartbeat_coder_DW;

/* Real-time model */
static RT_MODEL_Heartbeat_coder_T Heartbeat_coder_M_;
RT_MODEL_Heartbeat_coder_T *const Heartbeat_coder_M = &Heartbeat_coder_M_;

/* Model step function for TID0 */
void Heartbeat_coder_step0(void)       /* Sample time: [0.005s, 0.0s] */
{
  /* (no output/update code required) */
}

/* Model step function for TID1 */
void Heartbeat_coder_step1(void)       /* Sample time: [0.01s, 0.0s] */
{
  real_T tmp;
  int32_T i;
  uint8_T rtb_data_g[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */
  /* MATLAB Function: '<S2>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data_g[i] = 0U;
  }

  rtb_data_g[0] = (uint8_T)(Heartbeat_coder_DW.c >> 24);
  rtb_data_g[1] = (uint8_T)(Heartbeat_coder_DW.c >> 16 & 255U);
  rtb_data_g[2] = (uint8_T)(Heartbeat_coder_DW.c >> 8 & 255U);
  rtb_data_g[3] = (uint8_T)(Heartbeat_coder_DW.c & 255U);
  tmp = fmod((real_T)Heartbeat_coder_DW.c + 1.0, 4.294967296E+9);
  if (tmp < 4.294967296E+9) {
    Heartbeat_coder_DW.c = (uint32_T)tmp;
  } else {
    Heartbeat_coder_DW.c = MAX_uint32_T;
  }

  /* End of MATLAB Function: '<S2>/Counter' */

  /* MATLABSystem: '<S2>/CAN TX' */
  dk_blk_can_transmit_step(0, 257U, 0, 4, &rtb_data_g[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */
}

/* Model step function for TID2 */
void Heartbeat_coder_step2(void)       /* Sample time: [0.1s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data_i[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
  /* MATLAB Function: '<S1>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data_i[i] = 0U;
  }

  rtb_data_i[0] = (uint8_T)((uint32_T)Heartbeat_coder_DW.c_c >> 8);
  rtb_data_i[1] = (uint8_T)(Heartbeat_coder_DW.c_c & 255U);
  i = (int32_T)fmod((real_T)Heartbeat_coder_DW.c_c + 1.0, 65536.0);
  if (i < 65536) {
    Heartbeat_coder_DW.c_c = (uint16_T)i;
  } else {
    Heartbeat_coder_DW.c_c = MAX_uint16_T;
  }

  /* End of MATLAB Function: '<S1>/Counter' */

  /* MATLABSystem: '<S1>/CAN TX' */
  dk_blk_can_transmit_step(0, 258U, 0, 2, &rtb_data_i[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
}

/* Model step function for TID3 */
void Heartbeat_coder_step3(void)       /* Sample time: [0.125s, 0.0s] */
{
  uint32_T tmp;
  uint8_T c_status;
  boolean_T rtb_blue;
  boolean_T rtb_green;
  boolean_T rtb_red;

  /* Outputs for Atomic SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */
  /* MATLAB Function: '<S5>/Phases' */
  rtb_blue = ((Heartbeat_coder_DW.k & 1U) == 0U);
  rtb_green = ((Heartbeat_coder_DW.k & 2U) == 0U);
  rtb_red = ((Heartbeat_coder_DW.k & 4U) == 0U);
  tmp = Heartbeat_coder_DW.k + 1U;
  if (Heartbeat_coder_DW.k + 1U > 255U) {
    tmp = 255U;
  }

  Heartbeat_coder_DW.k = (uint8_T)(tmp & 7U);

  /* End of MATLAB Function: '<S5>/Phases' */

  /* MATLABSystem: '<S5>/Blue' */
  dk_blk_rgb_led_step(2, (uint8_T)rtb_blue, &c_status);

  /* MATLABSystem: '<S5>/Green' */
  dk_blk_rgb_led_step(1, (uint8_T)rtb_green, &c_status);

  /* MATLABSystem: '<S5>/Red' */
  dk_blk_rgb_led_step(0, (uint8_T)rtb_red, &c_status);

  /* End of Outputs for SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */
}

/* Model step function for TID4 */
void Heartbeat_coder_step4(void)       /* Sample time: [1.0s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
  /* MATLAB Function: '<S4>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data[i] = 0U;
  }

  rtb_data[0] = Heartbeat_coder_DW.c_i;
  i = (int32_T)fmod((real_T)Heartbeat_coder_DW.c_i + 1.0, 256.0);
  if (i < 256) {
    Heartbeat_coder_DW.c_i = (uint8_T)i;
  } else {
    Heartbeat_coder_DW.c_i = MAX_uint8_T;
  }

  /* End of MATLAB Function: '<S4>/Counter' */

  /* MATLABSystem: '<S4>/CAN TX' */
  dk_blk_can_transmit_step(0, 260U, 0, 1, &rtb_data[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
}

/* Model step function for TID5 */
void Heartbeat_coder_step5(void)       /* Sample time: [2.0s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */
  /* MATLAB Function: '<S3>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data[i] = 0U;
  }

  rtb_data[0] = Heartbeat_coder_DW.c_j;
  i = (int32_T)fmod((real_T)Heartbeat_coder_DW.c_j - 1.0, 256.0);
  if ((i != 0) && (i < 0)) {
    i = 255;
  }

  Heartbeat_coder_DW.c_j = (uint8_T)i;

  /* End of MATLAB Function: '<S3>/Counter' */

  /* MATLABSystem: '<S3>/CAN TX' */
  dk_blk_can_transmit_step(0, 261U, 0, 1, &rtb_data[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */
}

/* Model initialize function */
void Heartbeat_coder_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (Heartbeat_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (Heartbeat_coder_M)->Timing.TaskCounters.cLimit[1] = 2;
  (Heartbeat_coder_M)->Timing.TaskCounters.cLimit[2] = 20;
  (Heartbeat_coder_M)->Timing.TaskCounters.cLimit[3] = 25;
  (Heartbeat_coder_M)->Timing.TaskCounters.cLimit[4] = 200;
  (Heartbeat_coder_M)->Timing.TaskCounters.cLimit[5] = 400;

  /* initialize error status */
  rtmSetErrorStatus(Heartbeat_coder_M, (NULL));

  /* states (dwork) */
  (void) memset((void *)&Heartbeat_coder_DW, 0,
                sizeof(DW_Heartbeat_coder_T));

  /* Start for Atomic SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */
  /* Start for MATLABSystem: '<S2>/CAN TX' */
  Heartbeat_coder_DW.obj_k.matlabCodegenIsDeleted = false;
  Heartbeat_coder_DW.objisempty_n = true;
  Heartbeat_coder_DW.obj_k.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Heartbeat_coder_DW.obj_k.InitStatus = dk_blk_can_transmit_init(0, 257U, 0, 4);
  Heartbeat_coder_DW.obj_k.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */

  /* Start for Atomic SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
  /* Start for MATLABSystem: '<S1>/CAN TX' */
  Heartbeat_coder_DW.obj_h.matlabCodegenIsDeleted = false;
  Heartbeat_coder_DW.objisempty_d = true;
  Heartbeat_coder_DW.obj_h.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Heartbeat_coder_DW.obj_h.InitStatus = dk_blk_can_transmit_init(0, 258U, 0, 2);
  Heartbeat_coder_DW.obj_h.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */

  /* Start for Atomic SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */
  /* Start for MATLABSystem: '<S5>/Blue' */
  Heartbeat_coder_DW.obj_i.matlabCodegenIsDeleted = false;
  Heartbeat_coder_DW.objisempty_bb = true;
  Heartbeat_coder_DW.obj_i.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Heartbeat_coder_DW.obj_i.InitStatus = dk_blk_rgb_led_init(2);
  Heartbeat_coder_DW.obj_i.isSetupComplete = true;

  /* Start for MATLABSystem: '<S5>/Green' */
  Heartbeat_coder_DW.obj_l.matlabCodegenIsDeleted = false;
  Heartbeat_coder_DW.objisempty_b = true;
  Heartbeat_coder_DW.obj_l.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Heartbeat_coder_DW.obj_l.InitStatus = dk_blk_rgb_led_init(1);
  Heartbeat_coder_DW.obj_l.isSetupComplete = true;

  /* Start for MATLABSystem: '<S5>/Red' */
  Heartbeat_coder_DW.obj_j.matlabCodegenIsDeleted = false;
  Heartbeat_coder_DW.objisempty = true;
  Heartbeat_coder_DW.obj_j.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Heartbeat_coder_DW.obj_j.InitStatus = dk_blk_rgb_led_init(0);
  Heartbeat_coder_DW.obj_j.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */

  /* Start for Atomic SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
  /* Start for MATLABSystem: '<S4>/CAN TX' */
  Heartbeat_coder_DW.obj.matlabCodegenIsDeleted = false;
  Heartbeat_coder_DW.objisempty_h = true;
  Heartbeat_coder_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Heartbeat_coder_DW.obj.InitStatus = dk_blk_can_transmit_init(0, 260U, 0, 1);
  Heartbeat_coder_DW.obj.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */

  /* Start for Atomic SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */
  /* Start for MATLABSystem: '<S3>/CAN TX' */
  Heartbeat_coder_DW.obj_b.matlabCodegenIsDeleted = false;
  Heartbeat_coder_DW.objisempty_o = true;
  Heartbeat_coder_DW.obj_b.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Heartbeat_coder_DW.obj_b.InitStatus = dk_blk_can_transmit_init(0, 261U, 0, 1);
  Heartbeat_coder_DW.obj_b.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
  /* SystemInitialize for MATLAB Function: '<S1>/Counter' */
  Heartbeat_coder_DW.c_c = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */
  /* SystemInitialize for MATLAB Function: '<S2>/Counter' */
  Heartbeat_coder_DW.c = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */
  /* SystemInitialize for MATLAB Function: '<S3>/Counter' */
  Heartbeat_coder_DW.c_j = MAX_uint8_T;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
  /* SystemInitialize for MATLAB Function: '<S4>/Counter' */
  Heartbeat_coder_DW.c_i = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */
  /* SystemInitialize for MATLAB Function: '<S5>/Phases' */
  Heartbeat_coder_DW.k = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */
}

/* Model terminate function */
void Heartbeat_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */
  /* Terminate for MATLABSystem: '<S2>/CAN TX' */
  if (!Heartbeat_coder_DW.obj_k.matlabCodegenIsDeleted) {
    Heartbeat_coder_DW.obj_k.matlabCodegenIsDeleted = true;
    if ((Heartbeat_coder_DW.obj_k.isInitialized == 1) &&
        Heartbeat_coder_DW.obj_k.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U32_Inc 10 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
  /* Terminate for MATLABSystem: '<S1>/CAN TX' */
  if (!Heartbeat_coder_DW.obj_h.matlabCodegenIsDeleted) {
    Heartbeat_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((Heartbeat_coder_DW.obj_h.isInitialized == 1) &&
        Heartbeat_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */
  /* Terminate for MATLABSystem: '<S5>/Blue' */
  if (!Heartbeat_coder_DW.obj_i.matlabCodegenIsDeleted) {
    Heartbeat_coder_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((Heartbeat_coder_DW.obj_i.isInitialized == 1) &&
        Heartbeat_coder_DW.obj_i.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Blue' */

  /* Terminate for MATLABSystem: '<S5>/Green' */
  if (!Heartbeat_coder_DW.obj_l.matlabCodegenIsDeleted) {
    Heartbeat_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((Heartbeat_coder_DW.obj_l.isInitialized == 1) &&
        Heartbeat_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Green' */

  /* Terminate for MATLABSystem: '<S5>/Red' */
  if (!Heartbeat_coder_DW.obj_j.matlabCodegenIsDeleted) {
    Heartbeat_coder_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((Heartbeat_coder_DW.obj_j.isInitialized == 1) &&
        Heartbeat_coder_DW.obj_j.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Red' */
  /* End of Terminate for SubSystem: '<Root>/LED tasks 125, 250, 500 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
  /* Terminate for MATLABSystem: '<S4>/CAN TX' */
  if (!Heartbeat_coder_DW.obj.matlabCodegenIsDeleted) {
    Heartbeat_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((Heartbeat_coder_DW.obj.isInitialized == 1) &&
        Heartbeat_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */
  /* Terminate for MATLABSystem: '<S3>/CAN TX' */
  if (!Heartbeat_coder_DW.obj_b.matlabCodegenIsDeleted) {
    Heartbeat_coder_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((Heartbeat_coder_DW.obj_b.isInitialized == 1) &&
        Heartbeat_coder_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U8_Dec 2000 ms' */
}
