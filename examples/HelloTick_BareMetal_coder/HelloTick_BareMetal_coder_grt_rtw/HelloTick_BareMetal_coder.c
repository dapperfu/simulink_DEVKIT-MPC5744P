/*
 * HelloTick_BareMetal_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloTick_BareMetal_coder".
 *
 * Model version              : 18.2
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Fri Dec 25 11:02:11 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HelloTick_BareMetal_coder.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <math.h>
#include <string.h>

/* Exported block signals */
real32_T XCP_MEAS(pot, "rate_1ms");                          /* '<S3>/Counts' */
real32_T XCP_MEAS(sine, "rate_1ms");                         /* '<S5>/Scale' */
real32_T XCP_MEAS(potFiltered, "rate_1ms");                  /* '<S3>/Lowpass' */
boolean_T XCP_MEAS(blueLed, "rate_1ms");                     /* '<S1>/Gate' */
boolean_T XCP_MEAS(greenLed, "rate_1ms");                    /* '<S2>/Gate' */
boolean_T XCP_MEAS(redLed, "rate_1ms");                      /* '<S4>/Gate' */

/* Exported block parameters */
extern __typeof__(sineAmp) XCP_CAL(sineAmp);
real32_T sineAmp = 1.0F;               /* Variable: sineAmp
                                        * Referenced by: '<S5>/Amp'
                                        */
extern __typeof__(sineFreqHz) XCP_CAL(sineFreqHz);
real32_T sineFreqHz = 1.0F;            /* Variable: sineFreqHz
                                        * Referenced by: '<S5>/Freq'
                                        */
extern __typeof__(tau) XCP_CAL(tau);
real32_T tau = 1.0F;                   /* Variable: tau
                                        * Referenced by: '<S3>/Tau'
                                        */
extern __typeof__(blueEnable) XCP_CAL(blueEnable);
boolean_T blueEnable = false;          /* Variable: blueEnable
                                        * Referenced by: '<S1>/Enable'
                                        */
extern __typeof__(greenEnable) XCP_CAL(greenEnable);
boolean_T greenEnable = false;         /* Variable: greenEnable
                                        * Referenced by: '<S2>/Enable'
                                        */
extern __typeof__(redEnable) XCP_CAL(redEnable);
boolean_T redEnable = false;           /* Variable: redEnable
                                        * Referenced by: '<S4>/Enable'
                                        */

/* Block states (default storage) */
DW_HelloTick_BareMetal_coder_T HelloTick_BareMetal_coder_DW;

/* Real-time model */
static RT_MODEL_HelloTick_BareMetal__T HelloTick_BareMetal_coder_M_;
RT_MODEL_HelloTick_BareMetal__T *const HelloTick_BareMetal_coder_M =
  &HelloTick_BareMetal_coder_M_;

/* Model step function for TID0 */
void HelloTick_BareMetal_coder_step0(void) /* Sample time: [5e-05s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_Toggle;

  /* Logic: '<S1>/Toggle' incorporates:
   *  UnitDelay: '<S1>/State'
   */
  rtb_Toggle = !HelloTick_BareMetal_coder_DW.State_DSTATE;

  /* Logic: '<S1>/Gate' incorporates:
   *  Constant: '<S1>/Enable'
   */
  blueLed = (rtb_Toggle && blueEnable);

  /* MATLABSystem: '<S1>/LED' */
  dk_blk_rgb_led_step(2, (uint8_T)blueLed, &c_status);

  /* Update for UnitDelay: '<S1>/State' */
  HelloTick_BareMetal_coder_DW.State_DSTATE = rtb_Toggle;
}

/* Model step function for TID1 */
void HelloTick_BareMetal_coder_step1(void) /* Sample time: [0.0005s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_Toggle;

  /* Logic: '<S2>/Toggle' incorporates:
   *  UnitDelay: '<S2>/State'
   */
  rtb_Toggle = !HelloTick_BareMetal_coder_DW.State_DSTATE_b;

  /* Logic: '<S2>/Gate' incorporates:
   *  Constant: '<S2>/Enable'
   */
  greenLed = (rtb_Toggle && greenEnable);

  /* MATLABSystem: '<S2>/LED' */
  dk_blk_rgb_led_step(1, (uint8_T)greenLed, &c_status);

  /* Update for UnitDelay: '<S2>/State' */
  HelloTick_BareMetal_coder_DW.State_DSTATE_b = rtb_Toggle;
}

/* Model step function for TID2 */
void HelloTick_BareMetal_coder_step2(void) /* Sample time: [0.005s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_Toggle;

  /* Logic: '<S4>/Toggle' incorporates:
   *  UnitDelay: '<S4>/State'
   */
  rtb_Toggle = !HelloTick_BareMetal_coder_DW.State_DSTATE_d;

  /* Logic: '<S4>/Gate' incorporates:
   *  Constant: '<S4>/Enable'
   */
  redLed = (rtb_Toggle && redEnable);

  /* MATLABSystem: '<S4>/LED' */
  dk_blk_rgb_led_step(0, (uint8_T)redLed, &c_status);

  /* Update for UnitDelay: '<S4>/State' */
  HelloTick_BareMetal_coder_DW.State_DSTATE_d = rtb_Toggle;
}

/* Model step function for TID3 */
void HelloTick_BareMetal_coder_step3(void) /* Sample time: [0.01s, 0.0s] */
{
  int32_T i;
  real32_T alpha;
  uint16_T c_raw;
  char_T b[10];
  uint8_T c_status;
  static const char_T b_0[10] = "HelloTick";

  /* MATLABSystem: '<S3>/Pot' */
  dk_blk_potentiometer_step(&c_raw, &c_status);

  /* DataTypeConversion: '<S3>/Counts' incorporates:
   *  MATLABSystem: '<S3>/Pot'
   * */
  pot = c_raw;

  /* MATLAB Function: '<S3>/Lowpass' incorporates:
   *  Constant: '<S3>/Tau'
   */
  if (!HelloTick_BareMetal_coder_DW.state_not_empty) {
    HelloTick_BareMetal_coder_DW.state = pot;
    HelloTick_BareMetal_coder_DW.state_not_empty = true;
  }

  if (tau <= 0.0F) {
    alpha = 1.0F;
  } else {
    alpha = 0.01F / (tau + 0.01F);
  }

  HelloTick_BareMetal_coder_DW.state += (pot -
    HelloTick_BareMetal_coder_DW.state) * alpha;
  potFiltered = HelloTick_BareMetal_coder_DW.state;

  /* End of MATLAB Function: '<S3>/Lowpass' */

  /* Product: '<S5>/Scale' incorporates:
   *  Constant: '<S5>/Amp'
   *  Constant: '<S5>/Freq'
   *  DataTypeConversion: '<S5>/FreqD'
   *  DataTypeConversion: '<S5>/SinS'
   *  DigitalClock: '<S5>/Time'
   *  Gain: '<S5>/TwoPi'
   *  Product: '<S5>/FT'
   *  Trigonometry: '<S5>/Sin'
   */
  sine = (real32_T)sin((((HelloTick_BareMetal_coder_M->Timing.clockTick3+
    HelloTick_BareMetal_coder_M->Timing.clockTickH3* 4294967296.0)) * 0.01) *
                       sineFreqHz * HelloTick_BareMetal_coder_P.TwoPi_Gain) *
    sineAmp;

  /* MATLABSystem: '<Root>/XcpCan' */
  for (i = 0; i < 10; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_can_step(0, 2016U, 2017U, 0, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpCan' */

  /* Update absolute time */
  /* The "clockTick3" counts the number of times the code of this task has
   * been executed. The resolution of this integer timer is 0.01, which is the step size
   * of the task. Size of "clockTick3" ensures timer will not overflow during the
   * application lifespan selected.
   * Timer of this task consists of two 32 bit unsigned integers.
   * The two integers represent the low bits Timing.clockTick3 and the high bits
   * Timing.clockTickH3. When the low bit overflows to 0, the high bits increment.
   */
  HelloTick_BareMetal_coder_M->Timing.clockTick3++;
  if (HelloTick_BareMetal_coder_M->Timing.clockTick3==0) {
    HelloTick_BareMetal_coder_M->Timing.clockTickH3++;
  }
}

/* Model initialize function */
void HelloTick_BareMetal_coder_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HelloTick_BareMetal_coder_M, 0,
                sizeof(RT_MODEL_HelloTick_BareMetal__T));

  /* Set task counter limit used by the static main program */
  (HelloTick_BareMetal_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HelloTick_BareMetal_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (HelloTick_BareMetal_coder_M)->Timing.TaskCounters.cLimit[2] = 100;
  (HelloTick_BareMetal_coder_M)->Timing.TaskCounters.cLimit[3] = 200;

  /* block I/O */

  /* exported global signals */
  pot = 0.0F;
  sine = 0.0F;
  potFiltered = 0.0F;
  blueLed = false;
  greenLed = false;
  redLed = false;

  /* states (dwork) */
  (void) memset((void *)&HelloTick_BareMetal_coder_DW, 0,
                sizeof(DW_HelloTick_BareMetal_coder_T));

  {
    int32_T i;
    char_T b[10];
    static const char_T b_0[10] = "HelloTick";

    /* InitializeConditions for UnitDelay: '<S1>/State' */
    HelloTick_BareMetal_coder_DW.State_DSTATE =
      HelloTick_BareMetal_coder_P.State_InitialCondition;

    /* InitializeConditions for UnitDelay: '<S2>/State' */
    HelloTick_BareMetal_coder_DW.State_DSTATE_b =
      HelloTick_BareMetal_coder_P.State_InitialCondition_b;

    /* InitializeConditions for UnitDelay: '<S4>/State' */
    HelloTick_BareMetal_coder_DW.State_DSTATE_d =
      HelloTick_BareMetal_coder_P.State_InitialCondition_i;

    /* SystemInitialize for MATLAB Function: '<S3>/Lowpass' */
    HelloTick_BareMetal_coder_DW.state_not_empty = false;

    /* Start for MATLABSystem: '<S1>/LED' */
    HelloTick_BareMetal_coder_DW.obj_g.matlabCodegenIsDeleted = false;
    HelloTick_BareMetal_coder_DW.objisempty_b = true;
    HelloTick_BareMetal_coder_DW.obj_g.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloTick_BareMetal_coder_DW.obj_g.InitStatus = dk_blk_rgb_led_init(2);
    HelloTick_BareMetal_coder_DW.obj_g.isSetupComplete = true;

    /* Start for MATLABSystem: '<S2>/LED' */
    HelloTick_BareMetal_coder_DW.obj_l.matlabCodegenIsDeleted = false;
    HelloTick_BareMetal_coder_DW.objisempty_f = true;
    HelloTick_BareMetal_coder_DW.obj_l.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloTick_BareMetal_coder_DW.obj_l.InitStatus = dk_blk_rgb_led_init(1);
    HelloTick_BareMetal_coder_DW.obj_l.isSetupComplete = true;

    /* Start for MATLABSystem: '<S4>/LED' */
    HelloTick_BareMetal_coder_DW.obj.matlabCodegenIsDeleted = false;
    HelloTick_BareMetal_coder_DW.objisempty_h = true;
    HelloTick_BareMetal_coder_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloTick_BareMetal_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    HelloTick_BareMetal_coder_DW.obj.isSetupComplete = true;

    /* Start for MATLABSystem: '<S3>/Pot' */
    HelloTick_BareMetal_coder_DW.obj_j.matlabCodegenIsDeleted = false;
    HelloTick_BareMetal_coder_DW.objisempty_k = true;
    HelloTick_BareMetal_coder_DW.obj_j.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    HelloTick_BareMetal_coder_DW.obj_j.InitStatus = dk_blk_potentiometer_init();
    HelloTick_BareMetal_coder_DW.obj_j.isSetupComplete = true;

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    HelloTick_BareMetal_coder_DW.obj_k.matlabCodegenIsDeleted = false;
    HelloTick_BareMetal_coder_DW.objisempty = true;
    HelloTick_BareMetal_coder_DW.obj_k.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 10; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 2016U, 2017U, 0, 8, 256, &b[0]);
    HelloTick_BareMetal_coder_DW.obj_k.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */
  }
}

/* Model terminate function */
void HelloTick_BareMetal_coder_terminate(void)
{
  /* Terminate for MATLABSystem: '<S1>/LED' */
  if (!HelloTick_BareMetal_coder_DW.obj_g.matlabCodegenIsDeleted) {
    HelloTick_BareMetal_coder_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((HelloTick_BareMetal_coder_DW.obj_g.isInitialized == 1) &&
        HelloTick_BareMetal_coder_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/LED' */

  /* Terminate for MATLABSystem: '<S2>/LED' */
  if (!HelloTick_BareMetal_coder_DW.obj_l.matlabCodegenIsDeleted) {
    HelloTick_BareMetal_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((HelloTick_BareMetal_coder_DW.obj_l.isInitialized == 1) &&
        HelloTick_BareMetal_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/LED' */

  /* Terminate for MATLABSystem: '<S4>/LED' */
  if (!HelloTick_BareMetal_coder_DW.obj.matlabCodegenIsDeleted) {
    HelloTick_BareMetal_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((HelloTick_BareMetal_coder_DW.obj.isInitialized == 1) &&
        HelloTick_BareMetal_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/LED' */

  /* Terminate for MATLABSystem: '<S3>/Pot' */
  if (!HelloTick_BareMetal_coder_DW.obj_j.matlabCodegenIsDeleted) {
    HelloTick_BareMetal_coder_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((HelloTick_BareMetal_coder_DW.obj_j.isInitialized == 1) &&
        HelloTick_BareMetal_coder_DW.obj_j.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/Pot' */

  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!HelloTick_BareMetal_coder_DW.obj_k.matlabCodegenIsDeleted) {
    HelloTick_BareMetal_coder_DW.obj_k.matlabCodegenIsDeleted = true;
    if ((HelloTick_BareMetal_coder_DW.obj_k.isInitialized == 1) &&
        HelloTick_BareMetal_coder_DW.obj_k.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */
}
