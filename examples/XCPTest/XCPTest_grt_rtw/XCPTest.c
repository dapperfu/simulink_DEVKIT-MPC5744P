/*
 * XCPTest.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "XCPTest".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 01:45:42 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "XCPTest.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Exported block signals */
real32_T XCP_MEAS(sineOut, "xcp");                      /* '<S16>/Scale' */
real32_T XCP_MEAS(sinePhase, "xcp");                    /* '<S16>/PhaseStep' */
uint8_T XCP_MEAS(pwm2Status, "xcp");                    /* '<S3>/Pwm2Out' */
uint8_T XCP_MEAS(pwm1Status, "xcp");                    /* '<S3>/Pwm1Out' */
uint8_T XCP_MEAS(pwm0Status, "xcp");                    /* '<S3>/Pwm0Out' */
uint8_T XCP_MEAS(heartbeat, "xcp");                     /* '<S5>/ToU8' */
boolean_T XCP_MEAS(greenLed, "xcp");                    /* '<S10>/Gate' */

/* Exported block parameters */
extern __typeof__(pwm0Duty) XCP_CAL(pwm0Duty);
real32_T pwm0Duty = 0.5F;              /* Variable: pwm0Duty
                                        * Referenced by: '<S3>/pwm0Duty'
                                        */
extern __typeof__(pwm1Duty) XCP_CAL(pwm1Duty);
real32_T pwm1Duty = 0.5F;              /* Variable: pwm1Duty
                                        * Referenced by: '<S3>/pwm1Duty'
                                        */
extern __typeof__(pwm2Duty) XCP_CAL(pwm2Duty);
real32_T pwm2Duty = 0.5F;              /* Variable: pwm2Duty
                                        * Referenced by: '<S3>/pwm2Duty'
                                        */
extern __typeof__(sineAmp) XCP_CAL(sineAmp);
real32_T sineAmp = 1.0F;               /* Variable: sineAmp
                                        * Referenced by: '<S16>/Amp'
                                        */
extern __typeof__(sineFreqHz) XCP_CAL(sineFreqHz);
real32_T sineFreqHz = 1.0F;            /* Variable: sineFreqHz
                                        * Referenced by: '<S16>/Freq'
                                        */
extern __typeof__(pwm0FreqHz) XCP_CAL(pwm0FreqHz);
uint32_T pwm0FreqHz = 10000U;          /* Variable: pwm0FreqHz
                                        * Referenced by: '<S3>/pwm0Freq'
                                        */
extern __typeof__(pwm1FreqHz) XCP_CAL(pwm1FreqHz);
uint32_T pwm1FreqHz = 50000U;          /* Variable: pwm1FreqHz
                                        * Referenced by: '<S3>/pwm1Freq'
                                        */
extern __typeof__(pwm2FreqHz) XCP_CAL(pwm2FreqHz);
uint32_T pwm2FreqHz = 100000U;         /* Variable: pwm2FreqHz
                                        * Referenced by: '<S3>/pwm2Freq'
                                        */
extern __typeof__(blueLedOn) XCP_CAL(blueLedOn);
boolean_T blueLedOn = false;           /* Variable: blueLedOn
                                        * Referenced by: '<S2>/BlueOn'
                                        */
extern __typeof__(greenLedOn) XCP_CAL(greenLedOn);
boolean_T greenLedOn = true;           /* Variable: greenLedOn
                                        * Referenced by: '<S2>/GreenOn'
                                        */
extern __typeof__(redLedOn) XCP_CAL(redLedOn);
boolean_T redLedOn = false;            /* Variable: redLedOn
                                        * Referenced by: '<S2>/RedOn'
                                        */

/* Block states (default storage) */
DW_XCPTest_T XCPTest_DW;

/* Real-time model */
static RT_MODEL_XCPTest_T XCPTest_M_;
RT_MODEL_XCPTest_T *const XCPTest_M = &XCPTest_M_;

/* Model step function for TID0 */
void XCPTest_step0(void)               /* Sample time: [0.001s, 0.0s] */
{
  int32_T i;
  char_T b[8];
  static const char_T b_0[8] = "XCPTest";

  /* MATLABSystem: '<Root>/XcpCan' */
  for (i = 0; i < 8; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_can_step(0, 500000U, 1760U, 1761U, 0, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpCan' */

  /* MATLABSystem: '<Root>/XcpUart' */
  for (i = 0; i < 8; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_uart_step(1, 115200U, 64, 64, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpUart' */
}

/* Model step function for TID1 */
void XCPTest_step1(void)               /* Sample time: [0.05s, 0.0s] */
{
  real32_T x;
  uint32_T tmp;
  uint8_T c_status;

  /* MATLABSystem: '<S2>/BlueLed' incorporates:
   *  Constant: '<S2>/BlueOn'
   */
  dk_blk_rgb_led_step(2, (uint8_T)blueLedOn, &c_status);

  /* Outputs for Atomic SubSystem: '<S2>/GreenBlink' */
  /* Logic: '<S10>/Gate' incorporates:
   *  Constant: '<S11>/Constant'
   *  Constant: '<S2>/GreenOn'
   *  RelationalOperator: '<S11>/Compare'
   *  UnitDelay: '<S12>/Output'
   */
  greenLed = (greenLedOn && (XCPTest_DW.Output_DSTATE < XCPTest_P.High_const));

  /* Sum: '<S13>/FixPt Sum1' incorporates:
   *  Constant: '<S13>/FixPt Constant'
   *  UnitDelay: '<S12>/Output'
   */
  c_status = (uint8_T)(XCPTest_DW.Output_DSTATE +
                       XCPTest_P.FixPtConstant_Value_c);

  /* Switch: '<S14>/FixPt Switch' */
  if (c_status > XCPTest_P.Step_uplimit) {
    /* Update for UnitDelay: '<S12>/Output' incorporates:
     *  Constant: '<S14>/Constant'
     */
    XCPTest_DW.Output_DSTATE = XCPTest_P.Constant_Value_j;
  } else {
    /* Update for UnitDelay: '<S12>/Output' */
    XCPTest_DW.Output_DSTATE = c_status;
  }

  /* End of Switch: '<S14>/FixPt Switch' */
  /* End of Outputs for SubSystem: '<S2>/GreenBlink' */

  /* MATLABSystem: '<S2>/GreenLed' */
  dk_blk_rgb_led_step(1, (uint8_T)greenLed, &c_status);

  /* MATLABSystem: '<S2>/RedLed' incorporates:
   *  Constant: '<S2>/RedOn'
   */
  dk_blk_rgb_led_step(0, (uint8_T)redLedOn, &c_status);

  /* Outputs for Atomic SubSystem: '<S3>/PwmLimits' */
  /* Saturate: '<S15>/DutyLimit0' incorporates:
   *  Constant: '<S3>/pwm0Duty'
   */
  if (pwm0Duty > XCPTest_P.DutyLimit0_UpperSat) {
    x = XCPTest_P.DutyLimit0_UpperSat;
  } else if (pwm0Duty < XCPTest_P.DutyLimit0_LowerSat) {
    x = XCPTest_P.DutyLimit0_LowerSat;
  } else {
    x = pwm0Duty;
  }

  /* Saturate: '<S15>/FreqLimit0' incorporates:
   *  Constant: '<S3>/pwm0Freq'
   */
  if (pwm0FreqHz > XCPTest_P.FreqLimit0_UpperSat) {
    tmp = XCPTest_P.FreqLimit0_UpperSat;
  } else if (pwm0FreqHz < XCPTest_P.FreqLimit0_LowerSat) {
    tmp = XCPTest_P.FreqLimit0_LowerSat;
  } else {
    tmp = pwm0FreqHz;
  }

  /* MATLABSystem: '<S3>/Pwm0Out' incorporates:
   *  Saturate: '<S15>/DutyLimit0'
   *  Saturate: '<S15>/FreqLimit0'
   */
  dk_blk_flexpwm_output_step(0, 0, 0, 11, 10000U, x, tmp, &pwm0Status);

  /* End of Outputs for SubSystem: '<S3>/PwmLimits' */

  /* MATLABSystem: '<S3>/Pwm0Out' */
  if (XCPTest_DW.obj_g.InitStatus != 0) {
    /* MATLABSystem: '<S3>/Pwm0Out' */
    pwm0Status = XCPTest_DW.obj_g.InitStatus;
  }

  /* Outputs for Atomic SubSystem: '<S3>/PwmLimits' */
  /* Saturate: '<S15>/DutyLimit1' incorporates:
   *  Constant: '<S3>/pwm1Duty'
   */
  if (pwm1Duty > XCPTest_P.DutyLimit1_UpperSat) {
    x = XCPTest_P.DutyLimit1_UpperSat;
  } else if (pwm1Duty < XCPTest_P.DutyLimit1_LowerSat) {
    x = XCPTest_P.DutyLimit1_LowerSat;
  } else {
    x = pwm1Duty;
  }

  /* Saturate: '<S15>/FreqLimit1' incorporates:
   *  Constant: '<S3>/pwm1Freq'
   */
  if (pwm1FreqHz > XCPTest_P.FreqLimit1_UpperSat) {
    tmp = XCPTest_P.FreqLimit1_UpperSat;
  } else if (pwm1FreqHz < XCPTest_P.FreqLimit1_LowerSat) {
    tmp = XCPTest_P.FreqLimit1_LowerSat;
  } else {
    tmp = pwm1FreqHz;
  }

  /* MATLABSystem: '<S3>/Pwm1Out' incorporates:
   *  Saturate: '<S15>/DutyLimit1'
   *  Saturate: '<S15>/FreqLimit1'
   */
  dk_blk_flexpwm_output_step(0, 3, 1, 3, 50000U, x, tmp, &pwm1Status);

  /* End of Outputs for SubSystem: '<S3>/PwmLimits' */

  /* MATLABSystem: '<S3>/Pwm1Out' */
  if (XCPTest_DW.obj_na.InitStatus != 0) {
    /* MATLABSystem: '<S3>/Pwm1Out' */
    pwm1Status = XCPTest_DW.obj_na.InitStatus;
  }

  /* Outputs for Atomic SubSystem: '<S3>/PwmLimits' */
  /* Saturate: '<S15>/DutyLimit2' incorporates:
   *  Constant: '<S3>/pwm2Duty'
   */
  if (pwm2Duty > XCPTest_P.DutyLimit2_UpperSat) {
    x = XCPTest_P.DutyLimit2_UpperSat;
  } else if (pwm2Duty < XCPTest_P.DutyLimit2_LowerSat) {
    x = XCPTest_P.DutyLimit2_LowerSat;
  } else {
    x = pwm2Duty;
  }

  /* Saturate: '<S15>/FreqLimit2' incorporates:
   *  Constant: '<S3>/pwm2Freq'
   */
  if (pwm2FreqHz > XCPTest_P.FreqLimit2_UpperSat) {
    tmp = XCPTest_P.FreqLimit2_UpperSat;
  } else if (pwm2FreqHz < XCPTest_P.FreqLimit2_LowerSat) {
    tmp = XCPTest_P.FreqLimit2_LowerSat;
  } else {
    tmp = pwm2FreqHz;
  }

  /* MATLABSystem: '<S3>/Pwm2Out' incorporates:
   *  Saturate: '<S15>/DutyLimit2'
   *  Saturate: '<S15>/FreqLimit2'
   */
  dk_blk_flexpwm_output_step(1, 2, 0, 4, 100000U, x, tmp, &pwm2Status);

  /* End of Outputs for SubSystem: '<S3>/PwmLimits' */

  /* MATLABSystem: '<S3>/Pwm2Out' */
  if (XCPTest_DW.obj_i.InitStatus != 0) {
    /* MATLABSystem: '<S3>/Pwm2Out' */
    pwm2Status = XCPTest_DW.obj_i.InitStatus;
  }

  /* Outputs for Atomic SubSystem: '<S4>/SineAlgorithm' */
  /* MATLAB Function: '<S16>/PhaseStep' incorporates:
   *  Constant: '<S16>/Freq'
   *  UnitDelay: '<S16>/PhaseDelay'
   */
  x = 6.2831855F * sineFreqHz * 0.05F + XCPTest_DW.PhaseDelay_DSTATE;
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

  /* End of MATLAB Function: '<S16>/PhaseStep' */

  /* Product: '<S16>/Scale' incorporates:
   *  Constant: '<S16>/Amp'
   *  Trigonometry: '<S16>/Sin'
   */
  sineOut = sinf(sinePhase) * sineAmp;

  /* Update for UnitDelay: '<S16>/PhaseDelay' */
  XCPTest_DW.PhaseDelay_DSTATE = sinePhase;

  /* End of Outputs for SubSystem: '<S4>/SineAlgorithm' */
}

/* Model step function for TID2 */
void XCPTest_step2(void)               /* Sample time: [1.0s, 0.0s] */
{
  uint8_T rtb_d[8];
  uint8_T rtb_FixPtSum1;

  /* Outputs for Atomic SubSystem: '<S1>/HeartbeatAlgorithm' */
  /* Sum: '<S8>/FixPt Sum1' incorporates:
   *  Constant: '<S8>/FixPt Constant'
   *  UnitDelay: '<S7>/Output'
   */
  rtb_FixPtSum1 = (uint8_T)(XCPTest_DW.Output_DSTATE_e +
    XCPTest_P.FixPtConstant_Value);

  /* DataTypeConversion: '<S5>/ToU8' incorporates:
   *  UnitDelay: '<S7>/Output'
   */
  heartbeat = XCPTest_DW.Output_DSTATE_e;

  /* Switch: '<S9>/FixPt Switch' */
  if (rtb_FixPtSum1 > XCPTest_P.Counter_uplimit) {
    /* Update for UnitDelay: '<S7>/Output' incorporates:
     *  Constant: '<S9>/Constant'
     */
    XCPTest_DW.Output_DSTATE_e = XCPTest_P.Constant_Value;
  } else {
    /* Update for UnitDelay: '<S7>/Output' */
    XCPTest_DW.Output_DSTATE_e = rtb_FixPtSum1;
  }

  /* End of Switch: '<S9>/FixPt Switch' */
  /* End of Outputs for SubSystem: '<S1>/HeartbeatAlgorithm' */

  /* MATLAB Function: '<S1>/PackHb' */
  rtb_d[0] = heartbeat;
  rtb_d[1] = 0U;
  rtb_d[2] = 0U;
  rtb_d[3] = 0U;
  rtb_d[4] = 0U;
  rtb_d[5] = 0U;
  rtb_d[6] = 0U;
  rtb_d[7] = 0U;

  /* MATLABSystem: '<S1>/TxHb' */
  dk_blk_can_transmit_step(0, 500000U, 417U, 0, 1, &rtb_d[0], &rtb_FixPtSum1);
}

/* Model initialize function */
void XCPTest_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (XCPTest_M)->Timing.TaskCounters.cLimit[0] = 1;
  (XCPTest_M)->Timing.TaskCounters.cLimit[1] = 50;
  (XCPTest_M)->Timing.TaskCounters.cLimit[2] = 1000;

  /* initialize error status */
  rtmSetErrorStatus(XCPTest_M, (NULL));

  /* block I/O */

  /* exported global signals */
  sineOut = 0.0F;
  sinePhase = 0.0F;
  pwm2Status = 0U;
  pwm1Status = 0U;
  pwm0Status = 0U;
  heartbeat = 0U;
  greenLed = false;

  /* states (dwork) */
  (void) memset((void *)&XCPTest_DW, 0,
                sizeof(DW_XCPTest_T));

  {
    int32_T i;
    char_T b[8];
    static const char_T b_0[8] = "XCPTest";

    /* SystemInitialize for Atomic SubSystem: '<S1>/HeartbeatAlgorithm' */
    /* InitializeConditions for UnitDelay: '<S7>/Output' */
    XCPTest_DW.Output_DSTATE_e = XCPTest_P.Output_InitialCondition;

    /* End of SystemInitialize for SubSystem: '<S1>/HeartbeatAlgorithm' */

    /* SystemInitialize for Atomic SubSystem: '<S2>/GreenBlink' */
    /* InitializeConditions for UnitDelay: '<S12>/Output' */
    XCPTest_DW.Output_DSTATE = XCPTest_P.Output_InitialCondition_g;

    /* End of SystemInitialize for SubSystem: '<S2>/GreenBlink' */

    /* SystemInitialize for Atomic SubSystem: '<S4>/SineAlgorithm' */
    /* InitializeConditions for UnitDelay: '<S16>/PhaseDelay' */
    XCPTest_DW.PhaseDelay_DSTATE = XCPTest_P.PhaseDelay_InitialCondition;

    /* End of SystemInitialize for SubSystem: '<S4>/SineAlgorithm' */

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    XCPTest_DW.obj_b.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_d = true;
    XCPTest_DW.obj_b.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 8; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 500000U, 1760U, 1761U, 0, 8, 256, &b[0]);
    XCPTest_DW.obj_b.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */

    /* Start for MATLABSystem: '<Root>/XcpUart' */
    XCPTest_DW.obj_o.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty = true;
    XCPTest_DW.obj_o.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 8; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_uart_init(1, 115200U, 64, 64, 8, 256, &b[0]);
    XCPTest_DW.obj_o.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpUart' */

    /* Start for MATLABSystem: '<S2>/BlueLed' */
    XCPTest_DW.obj_h5.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_i = true;
    XCPTest_DW.obj_h5.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    XCPTest_DW.obj_h5.InitStatus = dk_blk_rgb_led_init(2);
    XCPTest_DW.obj_h5.isSetupComplete = true;

    /* Start for MATLABSystem: '<S2>/GreenLed' */
    XCPTest_DW.obj_h.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_do = true;
    XCPTest_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    XCPTest_DW.obj_h.InitStatus = dk_blk_rgb_led_init(1);
    XCPTest_DW.obj_h.isSetupComplete = true;

    /* Start for MATLABSystem: '<S2>/RedLed' */
    XCPTest_DW.obj_n.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_b = true;
    XCPTest_DW.obj_n.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    XCPTest_DW.obj_n.InitStatus = dk_blk_rgb_led_init(0);
    XCPTest_DW.obj_n.isSetupComplete = true;

    /* Start for MATLABSystem: '<S3>/Pwm0Out' */
    XCPTest_DW.obj_g.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_g = true;
    XCPTest_DW.obj_g.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    XCPTest_DW.obj_g.InitStatus = dk_blk_flexpwm_output_init(0, 0, 0, 11, 10000U);
    XCPTest_DW.obj_g.isSetupComplete = true;

    /* Start for MATLABSystem: '<S3>/Pwm1Out' */
    XCPTest_DW.obj_na.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_o = true;
    XCPTest_DW.obj_na.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    XCPTest_DW.obj_na.InitStatus = dk_blk_flexpwm_output_init(0, 3, 1, 3, 50000U);
    XCPTest_DW.obj_na.isSetupComplete = true;

    /* Start for MATLABSystem: '<S3>/Pwm2Out' */
    XCPTest_DW.obj_i.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_c = true;
    XCPTest_DW.obj_i.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    XCPTest_DW.obj_i.InitStatus = dk_blk_flexpwm_output_init(1, 2, 0, 4, 100000U);
    XCPTest_DW.obj_i.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/TxHb' */
    XCPTest_DW.obj.matlabCodegenIsDeleted = false;
    XCPTest_DW.objisempty_m = true;
    XCPTest_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    XCPTest_DW.obj.InitStatus = dk_blk_can_transmit_init(0, 500000U, 417U, 0, 1);
    XCPTest_DW.obj.isSetupComplete = true;
  }
}

/* Model terminate function */
void XCPTest_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!XCPTest_DW.obj_b.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_b.isInitialized == 1) &&
        XCPTest_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */

  /* Terminate for MATLABSystem: '<Root>/XcpUart' */
  if (!XCPTest_DW.obj_o.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_o.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_o.isInitialized == 1) &&
        XCPTest_DW.obj_o.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpUart' */

  /* Terminate for MATLABSystem: '<S2>/BlueLed' */
  if (!XCPTest_DW.obj_h5.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_h5.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_h5.isInitialized == 1) &&
        XCPTest_DW.obj_h5.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/BlueLed' */

  /* Terminate for MATLABSystem: '<S2>/GreenLed' */
  if (!XCPTest_DW.obj_h.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_h.isInitialized == 1) &&
        XCPTest_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/GreenLed' */

  /* Terminate for MATLABSystem: '<S2>/RedLed' */
  if (!XCPTest_DW.obj_n.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_n.isInitialized == 1) &&
        XCPTest_DW.obj_n.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/RedLed' */

  /* Terminate for MATLABSystem: '<S3>/Pwm0Out' */
  if (!XCPTest_DW.obj_g.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_g.isInitialized == 1) &&
        XCPTest_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/Pwm0Out' */

  /* Terminate for MATLABSystem: '<S3>/Pwm1Out' */
  if (!XCPTest_DW.obj_na.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_na.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_na.isInitialized == 1) &&
        XCPTest_DW.obj_na.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/Pwm1Out' */

  /* Terminate for MATLABSystem: '<S3>/Pwm2Out' */
  if (!XCPTest_DW.obj_i.matlabCodegenIsDeleted) {
    XCPTest_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj_i.isInitialized == 1) &&
        XCPTest_DW.obj_i.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/Pwm2Out' */

  /* Terminate for MATLABSystem: '<S1>/TxHb' */
  if (!XCPTest_DW.obj.matlabCodegenIsDeleted) {
    XCPTest_DW.obj.matlabCodegenIsDeleted = true;
    if ((XCPTest_DW.obj.isInitialized == 1) && XCPTest_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/TxHb' */
}
