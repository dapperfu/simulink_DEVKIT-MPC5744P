/*
 * Blink5_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Blink5_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:56:31 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Blink5_coder.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <string.h>

/* Block states (default storage) */
DW_Blink5_coder_T Blink5_coder_DW;

/* Real-time model */
static RT_MODEL_Blink5_coder_T Blink5_coder_M_;
RT_MODEL_Blink5_coder_T *const Blink5_coder_M = &Blink5_coder_M_;

/* Model step function */
void Blink5_coder_step(void)
{
  uint32_T q;
  uint32_T qY;
  uint32_T tmp;
  uint16_T c_raw;
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Blink tasks' */
  /* MATLABSystem: '<S1>/PB[6]' incorporates:
   *  Constant: '<S1>/Low'
   */
  dk_blk_digital_output_step(22, 0, (uint8_T)Blink5_coder_P.Low_Value, &c_status);

  /* MATLAB Function: '<S1>/Phases' */
  if (Blink5_coder_DW.ms_j > 536870911U) {
    tmp = MAX_uint32_T;
  } else {
    tmp = Blink5_coder_DW.ms_j << 3;
  }

  q = tmp / 125U;
  qY = Blink5_coder_DW.ms_j + 1U;
  if (Blink5_coder_DW.ms_j + 1U < Blink5_coder_DW.ms_j) {
    qY = MAX_uint32_T;
  }

  Blink5_coder_DW.ms_j = qY - qY / 250000U * 250000U;

  /* MATLABSystem: '<S1>/PA[4]' incorporates:
   *  MATLAB Function: '<S1>/Phases'
   */
  dk_blk_digital_output_step(4, 0, (uint8_T)((q & 1U) != 0U), &c_status);

  /* MATLABSystem: '<S1>/PA[5]' incorporates:
   *  MATLAB Function: '<S1>/Phases'
   */
  dk_blk_digital_output_step(5, 0, (uint8_T)((q & 2U) != 0U), &c_status);

  /* MATLABSystem: '<S1>/PA[6]' incorporates:
   *  MATLAB Function: '<S1>/Phases'
   */
  dk_blk_digital_output_step(6, 0, (uint8_T)((q & 4U) != 0U), &c_status);

  /* MATLABSystem: '<S1>/PA[7]' incorporates:
   *  MATLAB Function: '<S1>/Phases'
   */
  dk_blk_digital_output_step(7, 0, (uint8_T)((q & 8U) != 0U), &c_status);

  /* MATLABSystem: '<S1>/PA[8]' incorporates:
   *  MATLAB Function: '<S1>/Phases'
   */
  dk_blk_digital_output_step(8, 0, (uint8_T)((q & 16U) != 0U), &c_status);

  /* End of Outputs for SubSystem: '<Root>/Blink tasks' */

  /* Outputs for Atomic SubSystem: '<Root>/Heart task 1 ms' */
  /* MATLABSystem: '<S2>/Pot' */
  dk_blk_potentiometer_step(&c_raw, &c_status);

  /* MATLAB Function: '<S2>/Heart' incorporates:
   *  MATLABSystem: '<S2>/Pot'
   * */
  q = Blink5_coder_DW.ms - Blink5_coder_DW.ms / 1000U * 1000U;
  tmp = Blink5_coder_DW.ms - Blink5_coder_DW.ms / 10U * 10U;
  if (tmp == 0U) {
    if (c_raw <= 4095) {
      qY = c_raw;
    } else {
      qY = 4095U;
    }

    qY = qY * 10U + 2047U;
    Blink5_coder_DW.duty = qY / 4095U;
    if (qY - Blink5_coder_DW.duty * 4095U >= 2048U) {
      Blink5_coder_DW.duty++;
    }
  }

  qY = Blink5_coder_DW.ms + 1U;
  if (Blink5_coder_DW.ms + 1U < Blink5_coder_DW.ms) {
    qY = MAX_uint32_T;
  }

  Blink5_coder_DW.ms = qY;

  /* MATLABSystem: '<S2>/Blue' incorporates:
   *  MATLAB Function: '<S2>/Heart'
   */
  dk_blk_rgb_led_step(2, (uint8_T)(tmp < Blink5_coder_DW.duty), &c_status);

  /* MATLABSystem: '<S2>/Red' incorporates:
   *  MATLAB Function: '<S2>/Heart'
   */
  dk_blk_rgb_led_step(0, (uint8_T)((q < 70U) || ((q >= 250U) && (q < 320U))),
                      &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heart task 1 ms' */
}

/* Model initialize function */
void Blink5_coder_initialize(void)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatus(Blink5_coder_M, (NULL));

  /* states (dwork) */
  (void) memset((void *)&Blink5_coder_DW, 0,
                sizeof(DW_Blink5_coder_T));

  /* Start for Atomic SubSystem: '<Root>/Blink tasks' */
  /* Start for MATLABSystem: '<S1>/PB[6]' */
  Blink5_coder_DW.obj.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_n = true;
  Blink5_coder_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj.InitStatus = dk_blk_digital_output_init(22, 0);
  Blink5_coder_DW.obj.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/PA[4]' */
  Blink5_coder_DW.obj_jv.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_a = true;
  Blink5_coder_DW.obj_jv.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_jv.InitStatus = dk_blk_digital_output_init(4, 0);
  Blink5_coder_DW.obj_jv.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/PA[5]' */
  Blink5_coder_DW.obj_l.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_bs = true;
  Blink5_coder_DW.obj_l.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_l.InitStatus = dk_blk_digital_output_init(5, 0);
  Blink5_coder_DW.obj_l.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/PA[6]' */
  Blink5_coder_DW.obj_ix.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_bb = true;
  Blink5_coder_DW.obj_ix.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_ix.InitStatus = dk_blk_digital_output_init(6, 0);
  Blink5_coder_DW.obj_ix.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/PA[7]' */
  Blink5_coder_DW.obj_j.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_j = true;
  Blink5_coder_DW.obj_j.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_j.InitStatus = dk_blk_digital_output_init(7, 0);
  Blink5_coder_DW.obj_j.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/PA[8]' */
  Blink5_coder_DW.obj_i.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_g = true;
  Blink5_coder_DW.obj_i.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_i.InitStatus = dk_blk_digital_output_init(8, 0);
  Blink5_coder_DW.obj_i.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Blink tasks' */

  /* Start for Atomic SubSystem: '<Root>/Heart task 1 ms' */
  /* Start for MATLABSystem: '<S2>/Pot' */
  Blink5_coder_DW.obj_lf.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_m = true;
  Blink5_coder_DW.obj_lf.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_lf.InitStatus = dk_blk_potentiometer_init();
  Blink5_coder_DW.obj_lf.isSetupComplete = true;

  /* Start for MATLABSystem: '<S2>/Blue' */
  Blink5_coder_DW.obj_g.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty_b = true;
  Blink5_coder_DW.obj_g.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_g.InitStatus = dk_blk_rgb_led_init(2);
  Blink5_coder_DW.obj_g.isSetupComplete = true;

  /* Start for MATLABSystem: '<S2>/Red' */
  Blink5_coder_DW.obj_o.matlabCodegenIsDeleted = false;
  Blink5_coder_DW.objisempty = true;
  Blink5_coder_DW.obj_o.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Blink5_coder_DW.obj_o.InitStatus = dk_blk_rgb_led_init(0);
  Blink5_coder_DW.obj_o.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Heart task 1 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Blink tasks' */
  /* SystemInitialize for MATLAB Function: '<S1>/Phases' */
  Blink5_coder_DW.ms_j = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Blink tasks' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heart task 1 ms' */
  /* SystemInitialize for MATLAB Function: '<S2>/Heart' */
  Blink5_coder_DW.ms = 0U;
  Blink5_coder_DW.duty = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/Heart task 1 ms' */
}

/* Model terminate function */
void Blink5_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/Blink tasks' */
  /* Terminate for MATLABSystem: '<S1>/PB[6]' */
  if (!Blink5_coder_DW.obj.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj.isInitialized == 1) &&
        Blink5_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PB[6]' */

  /* Terminate for MATLABSystem: '<S1>/PA[4]' */
  if (!Blink5_coder_DW.obj_jv.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_jv.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_jv.isInitialized == 1) &&
        Blink5_coder_DW.obj_jv.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PA[4]' */

  /* Terminate for MATLABSystem: '<S1>/PA[5]' */
  if (!Blink5_coder_DW.obj_l.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_l.isInitialized == 1) &&
        Blink5_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PA[5]' */

  /* Terminate for MATLABSystem: '<S1>/PA[6]' */
  if (!Blink5_coder_DW.obj_ix.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_ix.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_ix.isInitialized == 1) &&
        Blink5_coder_DW.obj_ix.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PA[6]' */

  /* Terminate for MATLABSystem: '<S1>/PA[7]' */
  if (!Blink5_coder_DW.obj_j.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_j.isInitialized == 1) &&
        Blink5_coder_DW.obj_j.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PA[7]' */

  /* Terminate for MATLABSystem: '<S1>/PA[8]' */
  if (!Blink5_coder_DW.obj_i.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_i.isInitialized == 1) &&
        Blink5_coder_DW.obj_i.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PA[8]' */
  /* End of Terminate for SubSystem: '<Root>/Blink tasks' */

  /* Terminate for Atomic SubSystem: '<Root>/Heart task 1 ms' */
  /* Terminate for MATLABSystem: '<S2>/Pot' */
  if (!Blink5_coder_DW.obj_lf.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_lf.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_lf.isInitialized == 1) &&
        Blink5_coder_DW.obj_lf.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Pot' */

  /* Terminate for MATLABSystem: '<S2>/Blue' */
  if (!Blink5_coder_DW.obj_g.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_g.isInitialized == 1) &&
        Blink5_coder_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Blue' */

  /* Terminate for MATLABSystem: '<S2>/Red' */
  if (!Blink5_coder_DW.obj_o.matlabCodegenIsDeleted) {
    Blink5_coder_DW.obj_o.matlabCodegenIsDeleted = true;
    if ((Blink5_coder_DW.obj_o.isInitialized == 1) &&
        Blink5_coder_DW.obj_o.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Red' */
  /* End of Terminate for SubSystem: '<Root>/Heart task 1 ms' */
}
