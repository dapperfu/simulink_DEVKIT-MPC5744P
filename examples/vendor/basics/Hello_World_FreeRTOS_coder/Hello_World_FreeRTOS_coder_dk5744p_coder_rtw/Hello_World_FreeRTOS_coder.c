/*
 * Hello_World_FreeRTOS_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Hello_World_FreeRTOS_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:58:22 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Hello_World_FreeRTOS_coder.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <string.h>

/* Block states (default storage) */
DW_Hello_World_FreeRTOS_coder_T Hello_World_FreeRTOS_coder_DW;

/* Real-time model */
static RT_MODEL_Hello_World_FreeRTOS_T Hello_World_FreeRTOS_coder_M_;
RT_MODEL_Hello_World_FreeRTOS_T *const Hello_World_FreeRTOS_coder_M =
  &Hello_World_FreeRTOS_coder_M_;

/* Model step function for TID0 */
void Hello_World_FreeRTOS_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  /* (no output/update code required) */
}

/* Model step function for TID1 */
void Hello_World_FreeRTOS_coder_step1(void) /* Sample time: [1.0s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_Toggle_p;

  /* Outputs for Atomic SubSystem: '<Root>/Green task 1000 ms' */
  /* Logic: '<S2>/Toggle' incorporates:
   *  UnitDelay: '<S2>/Phase'
   */
  rtb_Toggle_p = !Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_p;

  /* MATLABSystem: '<S2>/Green' */
  dk_blk_rgb_led_step(1, (uint8_T)rtb_Toggle_p, &c_status);

  /* MATLABSystem: '<S2>/PA[1]' incorporates:
   *  UnitDelay: '<S2>/Phase'
   */
  dk_blk_digital_output_step(1, 1, (uint8_T)
    Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_p, &c_status);

  /* Update for UnitDelay: '<S2>/Phase' */
  Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_p = rtb_Toggle_p;

  /* End of Outputs for SubSystem: '<Root>/Green task 1000 ms' */
}

/* Model step function for TID2 */
void Hello_World_FreeRTOS_coder_step2(void) /* Sample time: [2.0s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_Toggle;

  /* Outputs for Atomic SubSystem: '<Root>/Red task 2000 ms' */
  /* MATLABSystem: '<S3>/PA[0]' incorporates:
   *  UnitDelay: '<S3>/Phase'
   */
  dk_blk_digital_output_step(0, 1, (uint8_T)
    Hello_World_FreeRTOS_coder_DW.Phase_DSTATE, &c_status);

  /* Logic: '<S3>/Toggle' incorporates:
   *  UnitDelay: '<S3>/Phase'
   */
  rtb_Toggle = !Hello_World_FreeRTOS_coder_DW.Phase_DSTATE;

  /* MATLABSystem: '<S3>/Red' */
  dk_blk_rgb_led_step(0, (uint8_T)rtb_Toggle, &c_status);

  /* Update for UnitDelay: '<S3>/Phase' */
  Hello_World_FreeRTOS_coder_DW.Phase_DSTATE = rtb_Toggle;

  /* End of Outputs for SubSystem: '<Root>/Red task 2000 ms' */
}

/* Model step function for TID3 */
void Hello_World_FreeRTOS_coder_step3(void) /* Sample time: [4.0s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_Toggle;

  /* Outputs for Atomic SubSystem: '<Root>/Blue task 4000 ms' */
  /* Logic: '<S1>/Toggle' incorporates:
   *  UnitDelay: '<S1>/Phase'
   */
  rtb_Toggle = !Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_c;

  /* MATLABSystem: '<S1>/Blue' */
  dk_blk_rgb_led_step(2, (uint8_T)rtb_Toggle, &c_status);

  /* MATLABSystem: '<S1>/PA[2]' incorporates:
   *  UnitDelay: '<S1>/Phase'
   */
  dk_blk_digital_output_step(2, 1, (uint8_T)
    Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_c, &c_status);

  /* Update for UnitDelay: '<S1>/Phase' */
  Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_c = rtb_Toggle;

  /* End of Outputs for SubSystem: '<Root>/Blue task 4000 ms' */
}

/* Model initialize function */
void Hello_World_FreeRTOS_coder_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (Hello_World_FreeRTOS_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (Hello_World_FreeRTOS_coder_M)->Timing.TaskCounters.cLimit[1] = 1000;
  (Hello_World_FreeRTOS_coder_M)->Timing.TaskCounters.cLimit[2] = 2000;
  (Hello_World_FreeRTOS_coder_M)->Timing.TaskCounters.cLimit[3] = 4000;

  /* initialize error status */
  rtmSetErrorStatus(Hello_World_FreeRTOS_coder_M, (NULL));

  /* states (dwork) */
  (void) memset((void *)&Hello_World_FreeRTOS_coder_DW, 0,
                sizeof(DW_Hello_World_FreeRTOS_coder_T));

  /* Start for Atomic SubSystem: '<Root>/Green task 1000 ms' */
  /* Start for MATLABSystem: '<S2>/Green' */
  Hello_World_FreeRTOS_coder_DW.obj_l.matlabCodegenIsDeleted = false;
  Hello_World_FreeRTOS_coder_DW.objisempty_d = true;
  Hello_World_FreeRTOS_coder_DW.obj_l.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_FreeRTOS_coder_DW.obj_l.InitStatus = dk_blk_rgb_led_init(1);
  Hello_World_FreeRTOS_coder_DW.obj_l.isSetupComplete = true;

  /* Start for MATLABSystem: '<S2>/PA[1]' */
  Hello_World_FreeRTOS_coder_DW.obj_l5.matlabCodegenIsDeleted = false;
  Hello_World_FreeRTOS_coder_DW.objisempty_f = true;
  Hello_World_FreeRTOS_coder_DW.obj_l5.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_FreeRTOS_coder_DW.obj_l5.InitStatus = dk_blk_digital_output_init(1,
    1);
  Hello_World_FreeRTOS_coder_DW.obj_l5.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Green task 1000 ms' */

  /* Start for Atomic SubSystem: '<Root>/Red task 2000 ms' */
  /* Start for MATLABSystem: '<S3>/PA[0]' */
  Hello_World_FreeRTOS_coder_DW.obj_i.matlabCodegenIsDeleted = false;
  Hello_World_FreeRTOS_coder_DW.objisempty_h = true;
  Hello_World_FreeRTOS_coder_DW.obj_i.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_FreeRTOS_coder_DW.obj_i.InitStatus = dk_blk_digital_output_init(0,
    1);
  Hello_World_FreeRTOS_coder_DW.obj_i.isSetupComplete = true;

  /* Start for MATLABSystem: '<S3>/Red' */
  Hello_World_FreeRTOS_coder_DW.obj.matlabCodegenIsDeleted = false;
  Hello_World_FreeRTOS_coder_DW.objisempty = true;
  Hello_World_FreeRTOS_coder_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_FreeRTOS_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
  Hello_World_FreeRTOS_coder_DW.obj.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Red task 2000 ms' */

  /* Start for Atomic SubSystem: '<Root>/Blue task 4000 ms' */
  /* Start for MATLABSystem: '<S1>/Blue' */
  Hello_World_FreeRTOS_coder_DW.obj_o.matlabCodegenIsDeleted = false;
  Hello_World_FreeRTOS_coder_DW.objisempty_g = true;
  Hello_World_FreeRTOS_coder_DW.obj_o.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_FreeRTOS_coder_DW.obj_o.InitStatus = dk_blk_rgb_led_init(2);
  Hello_World_FreeRTOS_coder_DW.obj_o.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/PA[2]' */
  Hello_World_FreeRTOS_coder_DW.obj_g.matlabCodegenIsDeleted = false;
  Hello_World_FreeRTOS_coder_DW.objisempty_b = true;
  Hello_World_FreeRTOS_coder_DW.obj_g.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_FreeRTOS_coder_DW.obj_g.InitStatus = dk_blk_digital_output_init(2,
    1);
  Hello_World_FreeRTOS_coder_DW.obj_g.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/Blue task 4000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Blue task 4000 ms' */
  /* InitializeConditions for UnitDelay: '<S1>/Phase' */
  Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_c =
    Hello_World_FreeRTOS_coder_P.Phase_InitialCondition;

  /* End of SystemInitialize for SubSystem: '<Root>/Blue task 4000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Green task 1000 ms' */
  /* InitializeConditions for UnitDelay: '<S2>/Phase' */
  Hello_World_FreeRTOS_coder_DW.Phase_DSTATE_p =
    Hello_World_FreeRTOS_coder_P.Phase_InitialCondition_b;

  /* End of SystemInitialize for SubSystem: '<Root>/Green task 1000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Red task 2000 ms' */
  /* InitializeConditions for UnitDelay: '<S3>/Phase' */
  Hello_World_FreeRTOS_coder_DW.Phase_DSTATE =
    Hello_World_FreeRTOS_coder_P.Phase_InitialCondition_i;

  /* End of SystemInitialize for SubSystem: '<Root>/Red task 2000 ms' */
}

/* Model terminate function */
void Hello_World_FreeRTOS_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/Green task 1000 ms' */
  /* Terminate for MATLABSystem: '<S2>/Green' */
  if (!Hello_World_FreeRTOS_coder_DW.obj_l.matlabCodegenIsDeleted) {
    Hello_World_FreeRTOS_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((Hello_World_FreeRTOS_coder_DW.obj_l.isInitialized == 1) &&
        Hello_World_FreeRTOS_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Green' */

  /* Terminate for MATLABSystem: '<S2>/PA[1]' */
  if (!Hello_World_FreeRTOS_coder_DW.obj_l5.matlabCodegenIsDeleted) {
    Hello_World_FreeRTOS_coder_DW.obj_l5.matlabCodegenIsDeleted = true;
    if ((Hello_World_FreeRTOS_coder_DW.obj_l5.isInitialized == 1) &&
        Hello_World_FreeRTOS_coder_DW.obj_l5.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/PA[1]' */
  /* End of Terminate for SubSystem: '<Root>/Green task 1000 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Red task 2000 ms' */
  /* Terminate for MATLABSystem: '<S3>/PA[0]' */
  if (!Hello_World_FreeRTOS_coder_DW.obj_i.matlabCodegenIsDeleted) {
    Hello_World_FreeRTOS_coder_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((Hello_World_FreeRTOS_coder_DW.obj_i.isInitialized == 1) &&
        Hello_World_FreeRTOS_coder_DW.obj_i.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/PA[0]' */

  /* Terminate for MATLABSystem: '<S3>/Red' */
  if (!Hello_World_FreeRTOS_coder_DW.obj.matlabCodegenIsDeleted) {
    Hello_World_FreeRTOS_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((Hello_World_FreeRTOS_coder_DW.obj.isInitialized == 1) &&
        Hello_World_FreeRTOS_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/Red' */
  /* End of Terminate for SubSystem: '<Root>/Red task 2000 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Blue task 4000 ms' */
  /* Terminate for MATLABSystem: '<S1>/Blue' */
  if (!Hello_World_FreeRTOS_coder_DW.obj_o.matlabCodegenIsDeleted) {
    Hello_World_FreeRTOS_coder_DW.obj_o.matlabCodegenIsDeleted = true;
    if ((Hello_World_FreeRTOS_coder_DW.obj_o.isInitialized == 1) &&
        Hello_World_FreeRTOS_coder_DW.obj_o.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Blue' */

  /* Terminate for MATLABSystem: '<S1>/PA[2]' */
  if (!Hello_World_FreeRTOS_coder_DW.obj_g.matlabCodegenIsDeleted) {
    Hello_World_FreeRTOS_coder_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((Hello_World_FreeRTOS_coder_DW.obj_g.isInitialized == 1) &&
        Hello_World_FreeRTOS_coder_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PA[2]' */
  /* End of Terminate for SubSystem: '<Root>/Blue task 4000 ms' */
}
