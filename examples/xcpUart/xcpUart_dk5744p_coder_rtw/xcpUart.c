/*
 * xcpUart.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "xcpUart".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:59:55 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "xcpUart.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Exported block signals */
real32_T XCP_MEAS(sineOut, "xcp");                      /* '<S8>/Scale' */
real32_T XCP_MEAS(sinePhase, "xcp");                    /* '<S8>/PhaseStep' */
uint8_T XCP_MEAS(counter, "xcp");                       /* '<S4>/ToU8' */

/* Exported block parameters */
extern __typeof__(sineAmp) XCP_CAL(sineAmp);
real32_T sineAmp = 1.0F;               /* Variable: sineAmp
                                        * Referenced by: '<S8>/Amp'
                                        */
extern __typeof__(sineFreqHz) XCP_CAL(sineFreqHz);
real32_T sineFreqHz = 1.0F;            /* Variable: sineFreqHz
                                        * Referenced by: '<S8>/Freq'
                                        */
extern __typeof__(blueLedOn) XCP_CAL(blueLedOn);
boolean_T blueLedOn = false;           /* Variable: blueLedOn
                                        * Referenced by: '<S2>/BlueOn'
                                        */
extern __typeof__(greenLedOn) XCP_CAL(greenLedOn);
boolean_T greenLedOn = false;          /* Variable: greenLedOn
                                        * Referenced by: '<S2>/GreenOn'
                                        */
extern __typeof__(redLedOn) XCP_CAL(redLedOn);
boolean_T redLedOn = false;            /* Variable: redLedOn
                                        * Referenced by: '<S2>/RedOn'
                                        */

/* Block states (default storage) */
DW_xcpUart_T xcpUart_DW;

/* Real-time model */
static RT_MODEL_xcpUart_T xcpUart_M_;
RT_MODEL_xcpUart_T *const xcpUart_M = &xcpUart_M_;

/* Model step function for TID0 */
void xcpUart_step0(void)               /* Sample time: [0.001s, 0.0s] */
{
  int32_T i;
  char_T b[8];
  static const char_T b_0[8] = "xcpUart";

  /* MATLABSystem: '<Root>/XcpUart' */
  for (i = 0; i < 8; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_uart_step(1, 64, 64, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpUart' */
}

/* Model step function for TID1 */
void xcpUart_step1(void)               /* Sample time: [0.05s, 0.0s] */
{
  real32_T x;
  uint8_T c_status;

  /* MATLABSystem: '<S2>/BlueLed' incorporates:
   *  Constant: '<S2>/BlueOn'
   */
  dk_blk_rgb_led_step(2, (uint8_T)blueLedOn, &c_status);

  /* MATLABSystem: '<S2>/GreenLed' incorporates:
   *  Constant: '<S2>/GreenOn'
   */
  dk_blk_rgb_led_step(1, (uint8_T)greenLedOn, &c_status);

  /* MATLABSystem: '<S2>/RedLed' incorporates:
   *  Constant: '<S2>/RedOn'
   */
  dk_blk_rgb_led_step(0, (uint8_T)redLedOn, &c_status);

  /* Outputs for Atomic SubSystem: '<S3>/SineAlgorithm' */
  /* MATLAB Function: '<S8>/PhaseStep' incorporates:
   *  Constant: '<S8>/Freq'
   *  UnitDelay: '<S8>/PhaseDelay'
   */
  x = 6.2831855F * sineFreqHz * 0.05F + xcpUart_DW.PhaseDelay_DSTATE;
  if (rtIsNaNF(x) || rtIsInfF(x)) {
    sinePhase = (rtNaNF);
  } else {
    real32_T q;
    q = fabsf(x / 6.2831855F);
    if (fabsf(q - floorf(q + 0.5F)) > 1.1920929E-7F * q) {
      sinePhase = fmodf(x, 6.2831855F);
    } else {
      sinePhase = 0.0F;
    }

    if (sinePhase == 0.0F) {
      sinePhase = 0.0F;
    } else if (sinePhase < 0.0F) {
      sinePhase += 6.2831855F;
    }
  }

  /* End of MATLAB Function: '<S8>/PhaseStep' */

  /* Product: '<S8>/Scale' incorporates:
   *  Constant: '<S8>/Amp'
   *  Trigonometry: '<S8>/Sin'
   */
  sineOut = sinf(sinePhase) * sineAmp;

  /* Update for UnitDelay: '<S8>/PhaseDelay' */
  xcpUart_DW.PhaseDelay_DSTATE = sinePhase;

  /* End of Outputs for SubSystem: '<S3>/SineAlgorithm' */
}

/* Model step function for TID2 */
void xcpUart_step2(void)               /* Sample time: [1.0s, 0.0s] */
{
  uint8_T rtb_FixPtSum1;

  /* Outputs for Atomic SubSystem: '<S1>/CounterAlgorithm' */
  /* Sum: '<S6>/FixPt Sum1' incorporates:
   *  Constant: '<S6>/FixPt Constant'
   *  UnitDelay: '<S5>/Output'
   */
  rtb_FixPtSum1 = (uint8_T)(xcpUart_DW.Output_DSTATE +
    xcpUart_P.FixPtConstant_Value);

  /* DataTypeConversion: '<S4>/ToU8' incorporates:
   *  UnitDelay: '<S5>/Output'
   */
  counter = xcpUart_DW.Output_DSTATE;

  /* Switch: '<S7>/FixPt Switch' */
  if (rtb_FixPtSum1 > xcpUart_P.Count_uplimit) {
    /* Update for UnitDelay: '<S5>/Output' incorporates:
     *  Constant: '<S7>/Constant'
     */
    xcpUart_DW.Output_DSTATE = xcpUart_P.Constant_Value;
  } else {
    /* Update for UnitDelay: '<S5>/Output' */
    xcpUart_DW.Output_DSTATE = rtb_FixPtSum1;
  }

  /* End of Switch: '<S7>/FixPt Switch' */
  /* End of Outputs for SubSystem: '<S1>/CounterAlgorithm' */
}

/* Model initialize function */
void xcpUart_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (xcpUart_M)->Timing.TaskCounters.cLimit[0] = 1;
  (xcpUart_M)->Timing.TaskCounters.cLimit[1] = 50;
  (xcpUart_M)->Timing.TaskCounters.cLimit[2] = 1000;

  /* initialize error status */
  rtmSetErrorStatus(xcpUart_M, (NULL));

  /* block I/O */

  /* exported global signals */
  sineOut = 0.0F;
  sinePhase = 0.0F;
  counter = 0U;

  /* states (dwork) */
  (void) memset((void *)&xcpUart_DW, 0,
                sizeof(DW_xcpUart_T));

  {
    int32_T i;
    char_T b[8];
    static const char_T b_0[8] = "xcpUart";

    /* Start for MATLABSystem: '<Root>/XcpUart' */
    xcpUart_DW.obj_d.matlabCodegenIsDeleted = false;
    xcpUart_DW.objisempty = true;
    xcpUart_DW.obj_d.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 8; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_uart_init(1, 64, 64, 8, 256, &b[0]);
    xcpUart_DW.obj_d.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpUart' */

    /* Start for MATLABSystem: '<S2>/BlueLed' */
    xcpUart_DW.obj_hb.matlabCodegenIsDeleted = false;
    xcpUart_DW.objisempty_e = true;
    xcpUart_DW.obj_hb.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    xcpUart_DW.obj_hb.InitStatus = dk_blk_rgb_led_init(2);
    xcpUart_DW.obj_hb.isSetupComplete = true;

    /* Start for MATLABSystem: '<S2>/GreenLed' */
    xcpUart_DW.obj_h.matlabCodegenIsDeleted = false;
    xcpUart_DW.objisempty_d = true;
    xcpUart_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    xcpUart_DW.obj_h.InitStatus = dk_blk_rgb_led_init(1);
    xcpUart_DW.obj_h.isSetupComplete = true;

    /* Start for MATLABSystem: '<S2>/RedLed' */
    xcpUart_DW.obj.matlabCodegenIsDeleted = false;
    xcpUart_DW.objisempty_b = true;
    xcpUart_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    xcpUart_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    xcpUart_DW.obj.isSetupComplete = true;
  }

  /* SystemInitialize for Atomic SubSystem: '<S1>/CounterAlgorithm' */
  /* InitializeConditions for UnitDelay: '<S5>/Output' */
  xcpUart_DW.Output_DSTATE = xcpUart_P.Output_InitialCondition;

  /* End of SystemInitialize for SubSystem: '<S1>/CounterAlgorithm' */

  /* SystemInitialize for Atomic SubSystem: '<S3>/SineAlgorithm' */
  /* InitializeConditions for UnitDelay: '<S8>/PhaseDelay' */
  xcpUart_DW.PhaseDelay_DSTATE = xcpUart_P.PhaseDelay_InitialCondition;

  /* End of SystemInitialize for SubSystem: '<S3>/SineAlgorithm' */
}

/* Model terminate function */
void xcpUart_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/XcpUart' */
  if (!xcpUart_DW.obj_d.matlabCodegenIsDeleted) {
    xcpUart_DW.obj_d.matlabCodegenIsDeleted = true;
    if ((xcpUart_DW.obj_d.isInitialized == 1) &&
        xcpUart_DW.obj_d.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpUart' */

  /* Terminate for MATLABSystem: '<S2>/BlueLed' */
  if (!xcpUart_DW.obj_hb.matlabCodegenIsDeleted) {
    xcpUart_DW.obj_hb.matlabCodegenIsDeleted = true;
    if ((xcpUart_DW.obj_hb.isInitialized == 1) &&
        xcpUart_DW.obj_hb.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/BlueLed' */

  /* Terminate for MATLABSystem: '<S2>/GreenLed' */
  if (!xcpUart_DW.obj_h.matlabCodegenIsDeleted) {
    xcpUart_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((xcpUart_DW.obj_h.isInitialized == 1) &&
        xcpUart_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/GreenLed' */

  /* Terminate for MATLABSystem: '<S2>/RedLed' */
  if (!xcpUart_DW.obj.matlabCodegenIsDeleted) {
    xcpUart_DW.obj.matlabCodegenIsDeleted = true;
    if ((xcpUart_DW.obj.isInitialized == 1) && xcpUart_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/RedLed' */
}
