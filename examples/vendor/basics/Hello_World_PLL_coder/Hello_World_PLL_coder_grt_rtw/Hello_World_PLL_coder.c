/*
 * Hello_World_PLL_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Hello_World_PLL_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Thu Dec 24 16:41:51 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Hello_World_PLL_coder.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <string.h>

/* Block states (default storage) */
DW_Hello_World_PLL_coder_T Hello_World_PLL_coder_DW;

/* Real-time model */
static RT_MODEL_Hello_World_PLL_code_T Hello_World_PLL_coder_M_;
RT_MODEL_Hello_World_PLL_code_T *const Hello_World_PLL_coder_M =
  &Hello_World_PLL_coder_M_;

/* Model step function for TID0 */
void Hello_World_PLL_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  /* (no output/update code required) */
}

/* Model step function for TID1 */
void Hello_World_PLL_coder_step1(void) /* Sample time: [1.0s, 0.0s] */
{
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Red LED on' */
  /* MATLABSystem: '<S1>/Red' incorporates:
   *  Constant: '<S1>/On'
   */
  dk_blk_rgb_led_step(0, (uint8_T)Hello_World_PLL_coder_P.On_Value, &c_status);

  /* End of Outputs for SubSystem: '<Root>/Red LED on' */
}

/* Model initialize function */
void Hello_World_PLL_coder_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (Hello_World_PLL_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (Hello_World_PLL_coder_M)->Timing.TaskCounters.cLimit[1] = 1000;

  /* initialize error status */
  rtmSetErrorStatus(Hello_World_PLL_coder_M, (NULL));

  /* states (dwork) */
  (void) memset((void *)&Hello_World_PLL_coder_DW, 0,
                sizeof(DW_Hello_World_PLL_coder_T));

  /* SystemInitialize for Atomic SubSystem: '<Root>/Red LED on' */
  /* Start for MATLABSystem: '<S1>/Red' */
  Hello_World_PLL_coder_DW.obj.matlabCodegenIsDeleted = false;
  Hello_World_PLL_coder_DW.objisempty = true;
  Hello_World_PLL_coder_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
  Hello_World_PLL_coder_DW.obj.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Red LED on' */
}

/* Model terminate function */
void Hello_World_PLL_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/Red LED on' */
  /* Terminate for MATLABSystem: '<S1>/Red' */
  if (!Hello_World_PLL_coder_DW.obj.matlabCodegenIsDeleted) {
    Hello_World_PLL_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_coder_DW.obj.isInitialized == 1) &&
        Hello_World_PLL_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Red' */
  /* End of Terminate for SubSystem: '<Root>/Red LED on' */
}
