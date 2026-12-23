/*
 * HelloWorld2_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld2_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Tue Dec 22 23:54:18 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HelloWorld2_coder.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <math.h>
#include <string.h>
#include <stddef.h>

/* Exported block signals */
real32_T XCP_MEAS(sw1Float, "xcp");                     /* '<S25>/ToSingle' */
real32_T XCP_MEAS(sw1Filt1s, "xcp");                    /* '<S25>/AccFast' */
real32_T XCP_MEAS(sw1Filt10s, "xcp");                   /* '<S25>/AccSlow' */
real32_T XCP_MEAS(greenFreqHz, "xcp");                  /* '<S9>/PotToFreq' */
uint16_T XCP_MEAS(potRaw, "xcp");                       /* '<S2>/Pot' */
uint8_T XCP_MEAS(heartbeat, "xcp");                     /* '<S3>/ToU8' */
uint8_T XCP_MEAS(sw1Raw, "xcp");                        /* '<S6>/Sw1Raw' */
uint8_T XCP_MEAS(squareWave, "xcp");                    /* '<S17>/ToU8' */
boolean_T XCP_MEAS(sw2Pressed, "xcp");                  /* '<S4>/Pressed' */
boolean_T XCP_MEAS(greenLed, "xcp");                    /* '<S9>/Blink' */
boolean_T XCP_MEAS(blueCmd, "xcp");                     /* '<S7>/Hold' */

/* Exported block parameters */
extern __typeof__(greenFreqHighHz) XCP_CAL(greenFreqHighHz);
real32_T greenFreqHighHz = 10.0F;      /* Variable: greenFreqHighHz
                                        * Referenced by: '<S9>/High'
                                        */
extern __typeof__(greenFreqLowHz) XCP_CAL(greenFreqLowHz);
real32_T greenFreqLowHz = 0.5F;        /* Variable: greenFreqLowHz
                                        * Referenced by: '<S9>/Low'
                                        */
extern __typeof__(tauFast) XCP_CAL(tauFast);
real32_T tauFast = 1.0F;               /* Variable: tauFast
                                        * Referenced by: '<S25>/TauFast'
                                        */
extern __typeof__(tauSlow) XCP_CAL(tauSlow);
real32_T tauSlow = 10.0F;              /* Variable: tauSlow
                                        * Referenced by: '<S25>/TauSlow'
                                        */

/* Block signals (default storage) */
B_HelloWorld2_coder_T HelloWorld2_coder_B;

/* Block states (default storage) */
DW_HelloWorld2_coder_T HelloWorld2_coder_DW;

/* Real-time model */
static RT_MODEL_HelloWorld2_coder_T HelloWorld2_coder_M_;
RT_MODEL_HelloWorld2_coder_T *const HelloWorld2_coder_M = &HelloWorld2_coder_M_;

/* Model step function for TID0 */
void HelloWorld2_coder_step0(void)     /* Sample time: [0.001s, 0.0s] */
{
  int32_T i;
  char_T b[12];
  uint8_T c_status;
  static const char_T b_0[12] = "HelloWorld2";

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.01s, 0.0s]  */
  (HelloWorld2_coder_M->Timing.RateInteraction.TID0_1)++;
  if ((HelloWorld2_coder_M->Timing.RateInteraction.TID0_1) > 9) {
    HelloWorld2_coder_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Outputs for Atomic SubSystem: '<S2>/GreenAlgorithm' */
  /* RateTransition: '<S9>/ToFast' */
  if (HelloWorld2_coder_M->Timing.RateInteraction.TID0_1 == 1) {
    /* RateTransition: '<S9>/ToFast' */
    HelloWorld2_coder_B.ToFast = HelloWorld2_coder_DW.ToFast_Buffer0;
  }

  /* End of RateTransition: '<S9>/ToFast' */

  /* MATLAB Function: '<S9>/Blink' */
  HelloWorld2_coder_DW.phase += 2.0F * HelloWorld2_coder_B.ToFast * 0.001F;
  if (HelloWorld2_coder_DW.phase >= 1.0F) {
    HelloWorld2_coder_DW.phase--;
    HelloWorld2_coder_DW.state = !HelloWorld2_coder_DW.state;
  }

  greenLed = HelloWorld2_coder_DW.state;

  /* End of MATLAB Function: '<S9>/Blink' */
  /* End of Outputs for SubSystem: '<S2>/GreenAlgorithm' */

  /* MATLABSystem: '<S2>/Green' */
  dk_blk_rgb_led_step(1, (uint8_T)greenLed, &c_status);

  /* MATLABSystem: '<Root>/XcpCan' */
  for (i = 0; i < 12; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_can_step(0, 500000U, 2016U, 2017U, 0, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpCan' */

  /* MATLABSystem: '<Root>/XcpUart' */
  for (i = 0; i < 12; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_uart_step(0, 115200U, 64, 64, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpUart' */
}

/* Model step function for TID1 */
void HelloWorld2_coder_step1(void)     /* Sample time: [0.01s, 0.0s] */
{
  uint16_T tmp;
  uint8_T rtb_d_k[8];
  uint8_T c_status;

  /* MATLABSystem: '<S2>/Pot' */
  dk_blk_potentiometer_step(&potRaw, &c_status);

  /* Outputs for Atomic SubSystem: '<S2>/GreenAlgorithm' */
  /* MATLAB Function: '<S9>/PotToFreq' incorporates:
   *  Constant: '<S9>/High'
   *  Constant: '<S9>/Low'
   */
  if (potRaw <= 4095) {
    tmp = potRaw;
  } else {
    tmp = 4095U;
  }

  greenFreqHz = (greenFreqHighHz - greenFreqLowHz) * (real32_T)tmp / 4095.0F +
    greenFreqLowHz;

  /* End of MATLAB Function: '<S9>/PotToFreq' */

  /* RateTransition: '<S9>/ToFast' */
  HelloWorld2_coder_DW.ToFast_Buffer0 = greenFreqHz;

  /* End of Outputs for SubSystem: '<S2>/GreenAlgorithm' */

  /* Outputs for Atomic SubSystem: '<S5>/SquareAlgorithm' */
  /* Sum: '<S20>/FixPt Sum1' incorporates:
   *  Constant: '<S20>/FixPt Constant'
   *  UnitDelay: '<S19>/Output'
   */
  c_status = (uint8_T)(HelloWorld2_coder_DW.Output_DSTATE_g +
                       HelloWorld2_coder_P.FixPtConstant_Value);

  /* DataTypeConversion: '<S17>/ToU8' incorporates:
   *  Constant: '<S18>/Constant'
   *  RelationalOperator: '<S18>/Compare'
   *  UnitDelay: '<S19>/Output'
   */
  squareWave = (uint8_T)(HelloWorld2_coder_DW.Output_DSTATE_g <
    HelloWorld2_coder_P.High_const);

  /* Switch: '<S21>/FixPt Switch' */
  if (c_status > HelloWorld2_coder_P.Step_uplimit) {
    /* Update for UnitDelay: '<S19>/Output' incorporates:
     *  Constant: '<S21>/Constant'
     */
    HelloWorld2_coder_DW.Output_DSTATE_g = HelloWorld2_coder_P.Constant_Value_g;
  } else {
    /* Update for UnitDelay: '<S19>/Output' */
    HelloWorld2_coder_DW.Output_DSTATE_g = c_status;
  }

  /* End of Switch: '<S21>/FixPt Switch' */
  /* End of Outputs for SubSystem: '<S5>/SquareAlgorithm' */

  /* MATLAB Function: '<S5>/PackSq' */
  rtb_d_k[0] = squareWave;
  rtb_d_k[1] = 0U;
  rtb_d_k[2] = 0U;
  rtb_d_k[3] = 0U;
  rtb_d_k[4] = 0U;
  rtb_d_k[5] = 0U;
  rtb_d_k[6] = 0U;
  rtb_d_k[7] = 0U;

  /* MATLABSystem: '<S5>/TxSq' */
  dk_blk_can_transmit_step(0, 500000U, 178U, 0, 1, &rtb_d_k[0], &c_status);
}

/* Model step function for TID2 */
void HelloWorld2_coder_step2(void)     /* Sample time: [0.05s, 0.0s] */
{
  uint32_T u;
  uint8_T rtb_d[8];
  uint8_T rtb_d_f[8];
  uint8_T rtb_d_g[8];
  uint8_T c_dlc;
  uint8_T c_fresh;
  uint8_T c_status;

  /* MATLABSystem: '<S1>/CanRx' */
  dk_blk_can_receive_step(0, 500000U, 192U, 2047U, &rtb_d_g[0], &c_dlc, &c_fresh,
    &c_status);

  /* Outputs for Atomic SubSystem: '<S1>/BlueAlgorithm' */
  /* MATLAB Function: '<S7>/Hold' incorporates:
   *  MATLABSystem: '<S1>/CanRx'
   * */
  if (c_fresh != 0) {
    HelloWorld2_coder_DW.last = ((rtb_d_g[0] & 1U) != 0U);
  }

  blueCmd = HelloWorld2_coder_DW.last;

  /* End of MATLAB Function: '<S7>/Hold' */
  /* End of Outputs for SubSystem: '<S1>/BlueAlgorithm' */

  /* MATLABSystem: '<S1>/Blue' */
  dk_blk_rgb_led_step(2, (uint8_T)blueCmd, &c_status);

  /* Sum: '<S14>/FixPt Sum1' incorporates:
   *  Constant: '<S14>/FixPt Constant'
   *  UnitDelay: '<S12>/Output'
   */
  c_dlc = (uint8_T)(HelloWorld2_coder_DW.Output_DSTATE +
                    HelloWorld2_coder_P.FixPtConstant_Value_o);

  /* DataTypeConversion: '<S3>/ToU8' incorporates:
   *  UnitDelay: '<S12>/Output'
   */
  heartbeat = HelloWorld2_coder_DW.Output_DSTATE;

  /* MATLAB Function: '<S3>/PackHb' */
  rtb_d_g[0] = heartbeat;
  rtb_d_g[1] = 0U;
  rtb_d_g[2] = 0U;
  rtb_d_g[3] = 0U;
  rtb_d_g[4] = 0U;
  rtb_d_g[5] = 0U;
  rtb_d_g[6] = 0U;
  rtb_d_g[7] = 0U;

  /* MATLABSystem: '<S3>/TxHb' */
  dk_blk_can_transmit_step(0, 500000U, 177U, 0, 1, &rtb_d_g[0], &c_status);

  /* MATLABSystem: '<S4>/SW2' */
  dk_blk_user_switch_step(1, &c_fresh, &c_status);

  /* DataTypeConversion: '<S4>/Pressed' incorporates:
   *  MATLABSystem: '<S4>/SW2'
   * */
  sw2Pressed = (c_fresh != 0);

  /* MATLABSystem: '<S4>/Red' */
  dk_blk_rgb_led_step(0, (uint8_T)sw2Pressed, &c_status);

  /* MATLABSystem: '<S6>/SW1' */
  dk_blk_user_switch_step(0, &c_fresh, &c_status);

  /* DataTypeConversion: '<S6>/Sw1Raw' incorporates:
   *  MATLABSystem: '<S6>/SW1'
   * */
  sw1Raw = (uint8_T)(c_fresh != 0);

  /* Outputs for Atomic SubSystem: '<S6>/Sw1Algorithm' */
  /* DataTypeConversion: '<S25>/ToSingle' */
  sw1Float = sw1Raw;

  /* Sum: '<S25>/AccFast' incorporates:
   *  Constant: '<S25>/TauFast'
   *  MATLAB Function: '<S25>/CoefFast'
   *  Product: '<S25>/StepFast'
   *  Sum: '<S25>/ErrFast'
   *  UnitDelay: '<S25>/StateFast'
   */
  sw1Filt1s = (1.0F - expf(-0.05F / fmaxf(tauFast, 0.05F))) * (sw1Float -
    HelloWorld2_coder_DW.StateFast_DSTATE) +
    HelloWorld2_coder_DW.StateFast_DSTATE;

  /* Sum: '<S25>/AccSlow' incorporates:
   *  Constant: '<S25>/TauSlow'
   *  MATLAB Function: '<S25>/CoefSlow'
   *  Product: '<S25>/StepSlow'
   *  Sum: '<S25>/ErrSlow'
   *  UnitDelay: '<S25>/StateSlow'
   */
  sw1Filt10s = (1.0F - expf(-0.05F / fmaxf(tauSlow, 0.05F))) * (sw1Float -
    HelloWorld2_coder_DW.StateSlow_DSTATE) +
    HelloWorld2_coder_DW.StateSlow_DSTATE;

  /* Update for UnitDelay: '<S25>/StateFast' */
  HelloWorld2_coder_DW.StateFast_DSTATE = sw1Filt1s;

  /* Update for UnitDelay: '<S25>/StateSlow' */
  HelloWorld2_coder_DW.StateSlow_DSTATE = sw1Filt10s;

  /* End of Outputs for SubSystem: '<S6>/Sw1Algorithm' */

  /* MATLAB Function: '<S6>/PackFast' */
  memcpy((void *)&u, (void *)&sw1Filt1s, (size_t)1 * sizeof(uint32_T));
  rtb_d_g[0] = (uint8_T)(u >> 24);
  rtb_d_g[1] = (uint8_T)(u >> 16 & 255U);
  rtb_d_g[2] = (uint8_T)(u >> 8 & 255U);
  rtb_d_g[3] = (uint8_T)(u & 255U);
  rtb_d_g[4] = 0U;
  rtb_d_g[5] = 0U;
  rtb_d_g[6] = 0U;
  rtb_d_g[7] = 0U;

  /* MATLAB Function: '<S6>/PackRaw' */
  rtb_d_f[0] = sw1Raw;
  rtb_d_f[1] = 0U;
  rtb_d_f[2] = 0U;
  rtb_d_f[3] = 0U;
  rtb_d_f[4] = 0U;
  rtb_d_f[5] = 0U;
  rtb_d_f[6] = 0U;
  rtb_d_f[7] = 0U;

  /* MATLAB Function: '<S6>/PackSlow' */
  memcpy((void *)&u, (void *)&sw1Filt10s, (size_t)1 * sizeof(uint32_T));
  rtb_d[0] = (uint8_T)(u >> 24);
  rtb_d[1] = (uint8_T)(u >> 16 & 255U);
  rtb_d[2] = (uint8_T)(u >> 8 & 255U);
  rtb_d[3] = (uint8_T)(u & 255U);
  rtb_d[4] = 0U;
  rtb_d[5] = 0U;
  rtb_d[6] = 0U;
  rtb_d[7] = 0U;

  /* MATLABSystem: '<S6>/TxFast' */
  dk_blk_can_transmit_step(0, 500000U, 161U, 0, 4, &rtb_d_g[0], &c_status);

  /* MATLABSystem: '<S6>/TxRaw' */
  dk_blk_can_transmit_step(0, 500000U, 160U, 0, 1, &rtb_d_f[0], &c_status);

  /* MATLABSystem: '<S6>/TxSlow' */
  dk_blk_can_transmit_step(0, 500000U, 162U, 0, 4, &rtb_d[0], &c_status);

  /* Switch: '<S15>/FixPt Switch' */
  if (c_dlc > HelloWorld2_coder_P.Counter_uplimit) {
    /* Update for UnitDelay: '<S12>/Output' incorporates:
     *  Constant: '<S15>/Constant'
     */
    HelloWorld2_coder_DW.Output_DSTATE = HelloWorld2_coder_P.Constant_Value;
  } else {
    /* Update for UnitDelay: '<S12>/Output' */
    HelloWorld2_coder_DW.Output_DSTATE = c_dlc;
  }

  /* End of Switch: '<S15>/FixPt Switch' */
}

/* Model initialize function */
void HelloWorld2_coder_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HelloWorld2_coder_M, 0,
                sizeof(RT_MODEL_HelloWorld2_coder_T));

  /* Set task counter limit used by the static main program */
  (HelloWorld2_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HelloWorld2_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (HelloWorld2_coder_M)->Timing.TaskCounters.cLimit[2] = 50;

  /* block I/O */
  (void) memset(((void *) &HelloWorld2_coder_B), 0,
                sizeof(B_HelloWorld2_coder_T));

  /* exported global signals */
  sw1Float = 0.0F;
  sw1Filt1s = 0.0F;
  sw1Filt10s = 0.0F;
  greenFreqHz = 0.0F;
  potRaw = 0U;
  heartbeat = 0U;
  sw1Raw = 0U;
  squareWave = 0U;
  sw2Pressed = false;
  greenLed = false;
  blueCmd = false;

  /* states (dwork) */
  (void) memset((void *)&HelloWorld2_coder_DW, 0,
                sizeof(DW_HelloWorld2_coder_T));

  {
    int32_T i;
    char_T b[12];
    static const char_T b_0[12] = "HelloWorld2";

    /* InitializeConditions for UnitDelay: '<S12>/Output' */
    HelloWorld2_coder_DW.Output_DSTATE =
      HelloWorld2_coder_P.Output_InitialCondition_f;

    /* SystemInitialize for Atomic SubSystem: '<S1>/BlueAlgorithm' */
    /* SystemInitialize for MATLAB Function: '<S7>/Hold' */
    HelloWorld2_coder_DW.last = false;

    /* End of SystemInitialize for SubSystem: '<S1>/BlueAlgorithm' */

    /* SystemInitialize for Atomic SubSystem: '<S2>/GreenAlgorithm' */
    /* Start for RateTransition: '<S9>/ToFast' */
    HelloWorld2_coder_B.ToFast = HelloWorld2_coder_P.ToFast_InitialCondition;

    /* InitializeConditions for RateTransition: '<S9>/ToFast' */
    HelloWorld2_coder_DW.ToFast_Buffer0 =
      HelloWorld2_coder_P.ToFast_InitialCondition;

    /* SystemInitialize for MATLAB Function: '<S9>/Blink' */
    HelloWorld2_coder_DW.phase = 0.0F;
    HelloWorld2_coder_DW.state = false;

    /* End of SystemInitialize for SubSystem: '<S2>/GreenAlgorithm' */

    /* SystemInitialize for Atomic SubSystem: '<S5>/SquareAlgorithm' */
    /* InitializeConditions for UnitDelay: '<S19>/Output' */
    HelloWorld2_coder_DW.Output_DSTATE_g =
      HelloWorld2_coder_P.Output_InitialCondition;

    /* End of SystemInitialize for SubSystem: '<S5>/SquareAlgorithm' */

    /* SystemInitialize for Atomic SubSystem: '<S6>/Sw1Algorithm' */
    /* InitializeConditions for UnitDelay: '<S25>/StateFast' */
    HelloWorld2_coder_DW.StateFast_DSTATE =
      HelloWorld2_coder_P.StateFast_InitialCondition;

    /* InitializeConditions for UnitDelay: '<S25>/StateSlow' */
    HelloWorld2_coder_DW.StateSlow_DSTATE =
      HelloWorld2_coder_P.StateSlow_InitialCondition;

    /* End of SystemInitialize for SubSystem: '<S6>/Sw1Algorithm' */

    /* Start for MATLABSystem: '<S2>/Green' */
    HelloWorld2_coder_DW.obj_d.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_p = true;
    HelloWorld2_coder_DW.obj_d.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_d.InitStatus = dk_blk_rgb_led_init(1);
    HelloWorld2_coder_DW.obj_d.isSetupComplete = true;

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    HelloWorld2_coder_DW.obj_m.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_f = true;
    HelloWorld2_coder_DW.obj_m.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 12; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 500000U, 2016U, 2017U, 0, 8, 256, &b[0]);
    HelloWorld2_coder_DW.obj_m.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */

    /* Start for MATLABSystem: '<Root>/XcpUart' */
    HelloWorld2_coder_DW.obj_km.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty = true;
    HelloWorld2_coder_DW.obj_km.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 12; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_uart_init(0, 115200U, 64, 64, 8, 256, &b[0]);
    HelloWorld2_coder_DW.obj_km.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpUart' */

    /* Start for MATLABSystem: '<S2>/Pot' */
    HelloWorld2_coder_DW.obj_g.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_gu = true;
    HelloWorld2_coder_DW.obj_g.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_g.InitStatus = dk_blk_potentiometer_init();
    HelloWorld2_coder_DW.obj_g.isSetupComplete = true;

    /* Start for MATLABSystem: '<S5>/TxSq' */
    HelloWorld2_coder_DW.obj_dl.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_j = true;
    HelloWorld2_coder_DW.obj_dl.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_dl.InitStatus = dk_blk_can_transmit_init(0, 500000U,
      178U, 0, 1);
    HelloWorld2_coder_DW.obj_dl.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/CanRx' */
    HelloWorld2_coder_DW.obj_n.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_jn = true;
    HelloWorld2_coder_DW.obj_n.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_n.InitStatus = dk_blk_can_receive_init(0, 500000U,
      192U, 2047U);
    HelloWorld2_coder_DW.obj_n.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Blue' */
    HelloWorld2_coder_DW.obj_f.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_fk = true;
    HelloWorld2_coder_DW.obj_f.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_f.InitStatus = dk_blk_rgb_led_init(2);
    HelloWorld2_coder_DW.obj_f.isSetupComplete = true;

    /* Start for MATLABSystem: '<S3>/TxHb' */
    HelloWorld2_coder_DW.obj_ds.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_fr = true;
    HelloWorld2_coder_DW.obj_ds.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_ds.InitStatus = dk_blk_can_transmit_init(0, 500000U,
      177U, 0, 1);
    HelloWorld2_coder_DW.obj_ds.isSetupComplete = true;

    /* Start for MATLABSystem: '<S4>/SW2' */
    HelloWorld2_coder_DW.obj_e.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_c = true;
    HelloWorld2_coder_DW.obj_e.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_e.InitStatus = dk_blk_user_switch_init(1);
    HelloWorld2_coder_DW.obj_e.isSetupComplete = true;

    /* Start for MATLABSystem: '<S4>/Red' */
    HelloWorld2_coder_DW.obj.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_b = true;
    HelloWorld2_coder_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    HelloWorld2_coder_DW.obj.isSetupComplete = true;

    /* Start for MATLABSystem: '<S6>/SW1' */
    HelloWorld2_coder_DW.obj_h.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_g = true;
    HelloWorld2_coder_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_h.InitStatus = dk_blk_user_switch_init(0);
    HelloWorld2_coder_DW.obj_h.isSetupComplete = true;

    /* Start for MATLABSystem: '<S6>/TxFast' */
    HelloWorld2_coder_DW.obj_k.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_d = true;
    HelloWorld2_coder_DW.obj_k.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_k.InitStatus = dk_blk_can_transmit_init(0, 500000U,
      161U, 0, 4);
    HelloWorld2_coder_DW.obj_k.isSetupComplete = true;

    /* Start for MATLABSystem: '<S6>/TxRaw' */
    HelloWorld2_coder_DW.obj_o.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_h = true;
    HelloWorld2_coder_DW.obj_o.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_o.InitStatus = dk_blk_can_transmit_init(0, 500000U,
      160U, 0, 1);
    HelloWorld2_coder_DW.obj_o.isSetupComplete = true;

    /* Start for MATLABSystem: '<S6>/TxSlow' */
    HelloWorld2_coder_DW.obj_b.matlabCodegenIsDeleted = false;
    HelloWorld2_coder_DW.objisempty_o = true;
    HelloWorld2_coder_DW.obj_b.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloWorld2_coder_DW.obj_b.InitStatus = dk_blk_can_transmit_init(0, 500000U,
      162U, 0, 4);
    HelloWorld2_coder_DW.obj_b.isSetupComplete = true;
  }
}

/* Model terminate function */
void HelloWorld2_coder_terminate(void)
{
  /* Terminate for MATLABSystem: '<S2>/Green' */
  if (!HelloWorld2_coder_DW.obj_d.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_d.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_d.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_d.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Green' */

  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!HelloWorld2_coder_DW.obj_m.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_m.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_m.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_m.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */

  /* Terminate for MATLABSystem: '<Root>/XcpUart' */
  if (!HelloWorld2_coder_DW.obj_km.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_km.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_km.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_km.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpUart' */

  /* Terminate for MATLABSystem: '<S2>/Pot' */
  if (!HelloWorld2_coder_DW.obj_g.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_g.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Pot' */

  /* Terminate for MATLABSystem: '<S5>/TxSq' */
  if (!HelloWorld2_coder_DW.obj_dl.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_dl.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_dl.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_dl.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/TxSq' */

  /* Terminate for MATLABSystem: '<S1>/CanRx' */
  if (!HelloWorld2_coder_DW.obj_n.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_n.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_n.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/CanRx' */

  /* Terminate for MATLABSystem: '<S1>/Blue' */
  if (!HelloWorld2_coder_DW.obj_f.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_f.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_f.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_f.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Blue' */

  /* Terminate for MATLABSystem: '<S3>/TxHb' */
  if (!HelloWorld2_coder_DW.obj_ds.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_ds.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_ds.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_ds.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/TxHb' */

  /* Terminate for MATLABSystem: '<S4>/SW2' */
  if (!HelloWorld2_coder_DW.obj_e.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_e.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/SW2' */

  /* Terminate for MATLABSystem: '<S4>/Red' */
  if (!HelloWorld2_coder_DW.obj.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/Red' */

  /* Terminate for MATLABSystem: '<S6>/SW1' */
  if (!HelloWorld2_coder_DW.obj_h.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_h.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/SW1' */

  /* Terminate for MATLABSystem: '<S6>/TxFast' */
  if (!HelloWorld2_coder_DW.obj_k.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_k.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_k.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_k.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/TxFast' */

  /* Terminate for MATLABSystem: '<S6>/TxRaw' */
  if (!HelloWorld2_coder_DW.obj_o.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_o.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_o.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_o.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/TxRaw' */

  /* Terminate for MATLABSystem: '<S6>/TxSlow' */
  if (!HelloWorld2_coder_DW.obj_b.matlabCodegenIsDeleted) {
    HelloWorld2_coder_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((HelloWorld2_coder_DW.obj_b.isInitialized == 1) &&
        HelloWorld2_coder_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/TxSlow' */
}
