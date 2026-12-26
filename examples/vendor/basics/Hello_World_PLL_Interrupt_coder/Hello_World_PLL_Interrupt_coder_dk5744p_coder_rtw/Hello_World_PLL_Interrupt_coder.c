/*
 * Hello_World_PLL_Interrupt_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Hello_World_PLL_Interrupt_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:58:55 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Hello_World_PLL_Interrupt_coder.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <string.h>

/* Block states (default storage) */
DW_Hello_World_PLL_Interrupt__T Hello_World_PLL_Interrupt_co_DW;

/* Real-time model */
static RT_MODEL_Hello_World_PLL_Inte_T Hello_World_PLL_Interrupt_co_M_;
RT_MODEL_Hello_World_PLL_Inte_T *const Hello_World_PLL_Interrupt_co_M =
  &Hello_World_PLL_Interrupt_co_M_;

/* Model step function for TID0 */
void Hello_World_PLL_Interrupt_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  uint32_t c_count;
  uint32_T b_varargout_1;
  uint8_T c_status;
  boolean_T rtb_Toggle;

  /* Outputs for Atomic SubSystem: '<Root>/SW_INT_1 handler' */
  /* MATLABSystem: '<S6>/SWI 1' */
  dk_blk_software_interrupt_step(1, 15, &c_count, &c_status);
  b_varargout_1 = (uint32_T)(c_count);

  /* Outputs for Enabled SubSystem: '<S6>/Toggle PA0' incorporates:
   *  EnablePort: '<S9>/Enable'
   */
  /* RelationalOperator: '<S8>/Compare' incorporates:
   *  Constant: '<S8>/Constant'
   *  MATLABSystem: '<S6>/SWI 1'
   * */
  if (b_varargout_1 > Hello_World_PLL_Interrupt_cod_P.Constant_Value) {
    /* Logic: '<S9>/Toggle' incorporates:
     *  UnitDelay: '<S9>/Phase'
     */
    rtb_Toggle = !Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE;

    /* MATLABSystem: '<S9>/PA[0]' incorporates:
     *  Logic: '<S9>/Level'
     */
    dk_blk_digital_output_step(0, 1, (uint8_T)!rtb_Toggle, &c_status);

    /* Update for UnitDelay: '<S9>/Phase' */
    Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE = rtb_Toggle;
  }

  /* End of RelationalOperator: '<S8>/Compare' */
  /* End of Outputs for SubSystem: '<S6>/Toggle PA0' */
  /* End of Outputs for SubSystem: '<Root>/SW_INT_1 handler' */
}

/* Model step function for TID1 */
void Hello_World_PLL_Interrupt_coder_step1(void) /* Sample time: [0.25s, 0.0s] */
{
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/PIT2 handler 250 ms' */
  /* MATLABSystem: '<S5>/Blue' incorporates:
   *  UnitDelay: '<S5>/Phase'
   */
  dk_blk_rgb_led_step(2, (uint8_T)Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_d,
                      &c_status);

  /* Update for UnitDelay: '<S5>/Phase' incorporates:
   *  Logic: '<S5>/Toggle'
   */
  Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_d =
    !Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_d;

  /* End of Outputs for SubSystem: '<Root>/PIT2 handler 250 ms' */
}

/* Model step function for TID2 */
void Hello_World_PLL_Interrupt_coder_step2(void) /* Sample time: [0.5s, 0.0s] */
{
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/PIT1 handler 500 ms' */
  /* MATLABSystem: '<S4>/Green' incorporates:
   *  UnitDelay: '<S4>/Phase'
   */
  dk_blk_rgb_led_step(1, (uint8_T)Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_c,
                      &c_status);

  /* Update for UnitDelay: '<S4>/Phase' incorporates:
   *  Logic: '<S4>/Toggle'
   */
  Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_c =
    !Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_c;

  /* End of Outputs for SubSystem: '<Root>/PIT1 handler 500 ms' */
}

/* Model step function for TID3 */
void Hello_World_PLL_Interrupt_coder_step3(void) /* Sample time: [1.0s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_raise;

  /* Outputs for Atomic SubSystem: '<Root>/PC10 and PC14 low' */
  /* MATLABSystem: '<S1>/PC[10]' incorporates:
   *  Constant: '<S1>/Low'
   */
  dk_blk_digital_output_step(42, 0, (uint8_T)
    Hello_World_PLL_Interrupt_cod_P.Low_Value, &c_status);

  /* MATLABSystem: '<S1>/PC[14]' incorporates:
   *  Constant: '<S1>/Low'
   */
  dk_blk_digital_output_step(46, 0, (uint8_T)
    Hello_World_PLL_Interrupt_cod_P.Low_Value, &c_status);

  /* End of Outputs for SubSystem: '<Root>/PC10 and PC14 low' */

  /* Outputs for Atomic SubSystem: '<Root>/PIT0 handler 1000 ms' */
  /* MATLABSystem: '<S2>/Red' incorporates:
   *  UnitDelay: '<S2>/Phase'
   */
  dk_blk_rgb_led_step(0, (uint8_T)Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_j,
                      &c_status);

  /* Update for UnitDelay: '<S2>/Phase' incorporates:
   *  Logic: '<S2>/Toggle'
   */
  Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_j =
    !Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_j;

  /* End of Outputs for SubSystem: '<Root>/PIT0 handler 1000 ms' */

  /* Outputs for Atomic SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */
  /* MATLAB Function: '<S3>/Every 4th' */
  rtb_raise = (Hello_World_PLL_Interrupt_co_DW.n == 4);
  if (Hello_World_PLL_Interrupt_co_DW.n == 4) {
    Hello_World_PLL_Interrupt_co_DW.n = 1U;
  } else {
    uint32_T tmp;
    tmp = Hello_World_PLL_Interrupt_co_DW.n + 1U;
    if (Hello_World_PLL_Interrupt_co_DW.n + 1U > 255U) {
      tmp = 255U;
    }

    Hello_World_PLL_Interrupt_co_DW.n = (uint8_T)tmp;
  }

  /* End of MATLAB Function: '<S3>/Every 4th' */

  /* MATLABSystem: '<S3>/Raise SWI 1' */
  dk_blk_software_interrupt_trigger_step(1, (uint8_T)rtb_raise, &c_status);

  /* End of Outputs for SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */
}

/* Model initialize function */
void Hello_World_PLL_Interrupt_coder_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (Hello_World_PLL_Interrupt_co_M)->Timing.TaskCounters.cLimit[0] = 1;
  (Hello_World_PLL_Interrupt_co_M)->Timing.TaskCounters.cLimit[1] = 250;
  (Hello_World_PLL_Interrupt_co_M)->Timing.TaskCounters.cLimit[2] = 500;
  (Hello_World_PLL_Interrupt_co_M)->Timing.TaskCounters.cLimit[3] = 1000;

  /* initialize error status */
  rtmSetErrorStatus(Hello_World_PLL_Interrupt_co_M, (NULL));

  /* states (dwork) */
  (void) memset((void *)&Hello_World_PLL_Interrupt_co_DW, 0,
                sizeof(DW_Hello_World_PLL_Interrupt__T));

  /* Start for Atomic SubSystem: '<Root>/SW_INT_1 handler' */
  /* Start for MATLABSystem: '<S6>/SWI 1' */
  Hello_World_PLL_Interrupt_co_DW.obj_k.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty_d = true;
  Hello_World_PLL_Interrupt_co_DW.obj_k.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj_k.InitStatus =
    dk_blk_software_interrupt_init(1, 15);
  Hello_World_PLL_Interrupt_co_DW.obj_k.isSetupComplete = true;

  /* Start for Enabled SubSystem: '<S6>/Toggle PA0' */
  /* Start for MATLABSystem: '<S9>/PA[0]' */
  Hello_World_PLL_Interrupt_co_DW.obj.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty = true;
  Hello_World_PLL_Interrupt_co_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj.InitStatus = dk_blk_digital_output_init(0,
    1);
  Hello_World_PLL_Interrupt_co_DW.obj.isSetupComplete = true;

  /* End of Start for SubSystem: '<S6>/Toggle PA0' */
  /* End of Start for SubSystem: '<Root>/SW_INT_1 handler' */

  /* Start for Atomic SubSystem: '<Root>/PIT2 handler 250 ms' */
  /* Start for MATLABSystem: '<S5>/Blue' */
  Hello_World_PLL_Interrupt_co_DW.obj_j.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty_b = true;
  Hello_World_PLL_Interrupt_co_DW.obj_j.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj_j.InitStatus = dk_blk_rgb_led_init(2);
  Hello_World_PLL_Interrupt_co_DW.obj_j.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/PIT2 handler 250 ms' */

  /* Start for Atomic SubSystem: '<Root>/PIT1 handler 500 ms' */
  /* Start for MATLABSystem: '<S4>/Green' */
  Hello_World_PLL_Interrupt_co_DW.obj_i.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty_g = true;
  Hello_World_PLL_Interrupt_co_DW.obj_i.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj_i.InitStatus = dk_blk_rgb_led_init(1);
  Hello_World_PLL_Interrupt_co_DW.obj_i.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/PIT1 handler 500 ms' */

  /* Start for Atomic SubSystem: '<Root>/PC10 and PC14 low' */
  /* Start for MATLABSystem: '<S1>/PC[10]' */
  Hello_World_PLL_Interrupt_co_DW.obj_ec.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty_e = true;
  Hello_World_PLL_Interrupt_co_DW.obj_ec.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj_ec.InitStatus = dk_blk_digital_output_init
    (42, 0);
  Hello_World_PLL_Interrupt_co_DW.obj_ec.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/PC[14]' */
  Hello_World_PLL_Interrupt_co_DW.obj_e.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty_p = true;
  Hello_World_PLL_Interrupt_co_DW.obj_e.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj_e.InitStatus = dk_blk_digital_output_init
    (46, 0);
  Hello_World_PLL_Interrupt_co_DW.obj_e.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/PC10 and PC14 low' */

  /* Start for Atomic SubSystem: '<Root>/PIT0 handler 1000 ms' */
  /* Start for MATLABSystem: '<S2>/Red' */
  Hello_World_PLL_Interrupt_co_DW.obj_b.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty_m = true;
  Hello_World_PLL_Interrupt_co_DW.obj_b.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj_b.InitStatus = dk_blk_rgb_led_init(0);
  Hello_World_PLL_Interrupt_co_DW.obj_b.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/PIT0 handler 1000 ms' */

  /* Start for Atomic SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */
  /* Start for MATLABSystem: '<S3>/Raise SWI 1' */
  Hello_World_PLL_Interrupt_co_DW.obj_g.matlabCodegenIsDeleted = false;
  Hello_World_PLL_Interrupt_co_DW.objisempty_bj = true;
  Hello_World_PLL_Interrupt_co_DW.obj_g.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  Hello_World_PLL_Interrupt_co_DW.obj_g.InitStatus =
    dk_blk_software_interrupt_trigger_init(1);
  Hello_World_PLL_Interrupt_co_DW.obj_g.isSetupComplete = true;

  /* End of Start for SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/PIT0 handler 1000 ms' */
  /* InitializeConditions for UnitDelay: '<S2>/Phase' */
  Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_j =
    Hello_World_PLL_Interrupt_cod_P.Phase_InitialCondition;

  /* End of SystemInitialize for SubSystem: '<Root>/PIT0 handler 1000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */
  /* SystemInitialize for MATLAB Function: '<S3>/Every 4th' */
  Hello_World_PLL_Interrupt_co_DW.n = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/PIT1 handler 500 ms' */
  /* InitializeConditions for UnitDelay: '<S4>/Phase' */
  Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_c =
    Hello_World_PLL_Interrupt_cod_P.Phase_InitialCondition_e;

  /* End of SystemInitialize for SubSystem: '<Root>/PIT1 handler 500 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/PIT2 handler 250 ms' */
  /* InitializeConditions for UnitDelay: '<S5>/Phase' */
  Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE_d =
    Hello_World_PLL_Interrupt_cod_P.Phase_InitialCondition_p;

  /* End of SystemInitialize for SubSystem: '<Root>/PIT2 handler 250 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/SW_INT_1 handler' */
  /* SystemInitialize for Enabled SubSystem: '<S6>/Toggle PA0' */
  /* InitializeConditions for UnitDelay: '<S9>/Phase' */
  Hello_World_PLL_Interrupt_co_DW.Phase_DSTATE =
    Hello_World_PLL_Interrupt_cod_P.Phase_InitialCondition_f;

  /* End of SystemInitialize for SubSystem: '<S6>/Toggle PA0' */
  /* End of SystemInitialize for SubSystem: '<Root>/SW_INT_1 handler' */
}

/* Model terminate function */
void Hello_World_PLL_Interrupt_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/SW_INT_1 handler' */
  /* Terminate for MATLABSystem: '<S6>/SWI 1' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj_k.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj_k.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj_k.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj_k.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/SWI 1' */

  /* Terminate for Enabled SubSystem: '<S6>/Toggle PA0' */
  /* Terminate for MATLABSystem: '<S9>/PA[0]' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S9>/PA[0]' */
  /* End of Terminate for SubSystem: '<S6>/Toggle PA0' */
  /* End of Terminate for SubSystem: '<Root>/SW_INT_1 handler' */

  /* Terminate for Atomic SubSystem: '<Root>/PIT2 handler 250 ms' */
  /* Terminate for MATLABSystem: '<S5>/Blue' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj_j.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj_j.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj_j.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Blue' */
  /* End of Terminate for SubSystem: '<Root>/PIT2 handler 250 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/PIT1 handler 500 ms' */
  /* Terminate for MATLABSystem: '<S4>/Green' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj_i.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj_i.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj_i.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/Green' */
  /* End of Terminate for SubSystem: '<Root>/PIT1 handler 500 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/PC10 and PC14 low' */
  /* Terminate for MATLABSystem: '<S1>/PC[10]' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj_ec.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj_ec.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj_ec.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj_ec.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PC[10]' */

  /* Terminate for MATLABSystem: '<S1>/PC[14]' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj_e.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj_e.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/PC[14]' */
  /* End of Terminate for SubSystem: '<Root>/PC10 and PC14 low' */

  /* Terminate for Atomic SubSystem: '<Root>/PIT0 handler 1000 ms' */
  /* Terminate for MATLABSystem: '<S2>/Red' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj_b.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj_b.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Red' */
  /* End of Terminate for SubSystem: '<Root>/PIT0 handler 1000 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */
  /* Terminate for MATLABSystem: '<S3>/Raise SWI 1' */
  if (!Hello_World_PLL_Interrupt_co_DW.obj_g.matlabCodegenIsDeleted) {
    Hello_World_PLL_Interrupt_co_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((Hello_World_PLL_Interrupt_co_DW.obj_g.isInitialized == 1) &&
        Hello_World_PLL_Interrupt_co_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/Raise SWI 1' */
  /* End of Terminate for SubSystem: '<Root>/PIT0 raises SWI 1 every 4th' */
}
