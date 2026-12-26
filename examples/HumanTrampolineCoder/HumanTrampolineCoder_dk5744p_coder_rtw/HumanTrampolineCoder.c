/*
 * HumanTrampolineCoder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HumanTrampolineCoder".
 *
 * Model version              : 1.4
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 14:21:25 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HumanTrampolineCoder.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "HumanTrampolineCoder_private.h"
#include "rtwtypes.h"
#include <string.h>
#include <math.h>

/* Block signals (default storage) */
B_HumanTrampolineCoder_T HumanTrampolineCoder_B;

/* Block states (default storage) */
DW_HumanTrampolineCoder_T HumanTrampolineCoder_DW;

/* Real-time model */
static RT_MODEL_HumanTrampolineCoder_T HumanTrampolineCoder_M_;
RT_MODEL_HumanTrampolineCoder_T *const HumanTrampolineCoder_M =
  &HumanTrampolineCoder_M_;
real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

/* Model step function for TID0 */
void HumanTrampolineCoder_step0(void)  /* Sample time: [0.01s, 0.0s] */
{
  real_T tmp;
  uint8_T c_status;
  uint8_T tmp_0;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [0.2s, 0.0s]  */
  (HumanTrampolineCoder_M->Timing.RateInteraction.TID0_1)++;
  if ((HumanTrampolineCoder_M->Timing.RateInteraction.TID0_1) > 19) {
    HumanTrampolineCoder_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (HumanTrampolineCoder_M->Timing.RateInteraction.TID0_2)++;
  if ((HumanTrampolineCoder_M->Timing.RateInteraction.TID0_2) > 99) {
    HumanTrampolineCoder_M->Timing.RateInteraction.TID0_2 = 0;
  }

  /* RateTransition: '<Root>/RT1' */
  if (HumanTrampolineCoder_M->Timing.RateInteraction.TID0_1 == 1) {
    /* RateTransition: '<Root>/RT1' */
    HumanTrampolineCoder_B.RT1 = HumanTrampolineCoder_DW.RT1_Buffer0;
  }

  /* End of RateTransition: '<Root>/RT1' */

  /* MATLABSystem: '<Root>/Board RGB LED Channel' */
  tmp = rt_roundd_snf(HumanTrampolineCoder_B.RT1);
  if (tmp < 256.0) {
    if (tmp >= 0.0) {
      tmp_0 = (uint8_T)tmp;
    } else {
      tmp_0 = 0U;
    }
  } else {
    tmp_0 = MAX_uint8_T;
  }

  dk_blk_rgb_led_step(0, tmp_0, &c_status);

  /* End of MATLABSystem: '<Root>/Board RGB LED Channel' */

  /* RateTransition: '<Root>/RT' */
  if (HumanTrampolineCoder_M->Timing.RateInteraction.TID0_2 == 1) {
    /* RateTransition: '<Root>/RT' */
    HumanTrampolineCoder_B.RT_g = HumanTrampolineCoder_DW.RT_Buffer0;
  }

  /* End of RateTransition: '<Root>/RT' */

  /* MATLABSystem: '<Root>/Board RGB LED Channel1' */
  tmp = rt_roundd_snf(HumanTrampolineCoder_B.RT_g);
  if (tmp < 256.0) {
    if (tmp >= 0.0) {
      tmp_0 = (uint8_T)tmp;
    } else {
      tmp_0 = 0U;
    }
  } else {
    tmp_0 = MAX_uint8_T;
  }

  dk_blk_rgb_led_step(1, tmp_0, &c_status);

  /* End of MATLABSystem: '<Root>/Board RGB LED Channel1' */
}

/* Model step function for TID1 */
void HumanTrampolineCoder_step1(void)  /* Sample time: [0.2s, 0.0s] */
{
  real_T rtb_PulseGenerator;

  /* DiscretePulseGenerator: '<Root>/Pulse Generator' */
  rtb_PulseGenerator = (HumanTrampolineCoder_DW.clockTickCounter <
                        HumanTrampolineCoder_P.PulseGenerator_Duty) &&
    (HumanTrampolineCoder_DW.clockTickCounter >= 0) ?
    HumanTrampolineCoder_P.PulseGenerator_Amp : 0.0;

  /* RateTransition: '<Root>/RT1' */
  HumanTrampolineCoder_DW.RT1_Buffer0 = rtb_PulseGenerator;

  /* Update for DiscretePulseGenerator: '<Root>/Pulse Generator' */
  if (HumanTrampolineCoder_DW.clockTickCounter >=
      HumanTrampolineCoder_P.PulseGenerator_Period - 1.0) {
    HumanTrampolineCoder_DW.clockTickCounter = 0;
  } else {
    HumanTrampolineCoder_DW.clockTickCounter++;
  }

  /* End of Update for DiscretePulseGenerator: '<Root>/Pulse Generator' */
}

/* Model step function for TID2 */
void HumanTrampolineCoder_step2(void)  /* Sample time: [1.0s, 0.0s] */
{
  real_T rtb_PulseGenerator1;

  /* DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  rtb_PulseGenerator1 = (HumanTrampolineCoder_DW.clockTickCounter_c <
    HumanTrampolineCoder_P.PulseGenerator1_Duty) &&
    (HumanTrampolineCoder_DW.clockTickCounter_c >= 0) ?
    HumanTrampolineCoder_P.PulseGenerator1_Amp : 0.0;

  /* RateTransition: '<Root>/RT' */
  HumanTrampolineCoder_DW.RT_Buffer0 = rtb_PulseGenerator1;

  /* Update for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  if (HumanTrampolineCoder_DW.clockTickCounter_c >=
      HumanTrampolineCoder_P.PulseGenerator1_Period - 1.0) {
    HumanTrampolineCoder_DW.clockTickCounter_c = 0;
  } else {
    HumanTrampolineCoder_DW.clockTickCounter_c++;
  }

  /* End of Update for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
}

/* Model initialize function */
void HumanTrampolineCoder_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HumanTrampolineCoder_M, 0,
                sizeof(RT_MODEL_HumanTrampolineCoder_T));

  /* Set task counter limit used by the static main program */
  (HumanTrampolineCoder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HumanTrampolineCoder_M)->Timing.TaskCounters.cLimit[1] = 20;
  (HumanTrampolineCoder_M)->Timing.TaskCounters.cLimit[2] = 100;

  /* block I/O */
  (void) memset(((void *) &HumanTrampolineCoder_B), 0,
                sizeof(B_HumanTrampolineCoder_T));

  /* states (dwork) */
  (void) memset((void *)&HumanTrampolineCoder_DW, 0,
                sizeof(DW_HumanTrampolineCoder_T));

  /* Start for RateTransition: '<Root>/RT1' */
  HumanTrampolineCoder_B.RT1 = HumanTrampolineCoder_P.RT1_InitialCondition;

  /* Start for MATLABSystem: '<Root>/Board RGB LED Channel' */
  HumanTrampolineCoder_DW.obj_i.matlabCodegenIsDeleted = false;
  HumanTrampolineCoder_DW.objisempty_g = true;
  HumanTrampolineCoder_DW.obj_i.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HumanTrampolineCoder_DW.obj_i.InitStatus = dk_blk_rgb_led_init(0);
  HumanTrampolineCoder_DW.obj_i.isSetupComplete = true;

  /* Start for RateTransition: '<Root>/RT' */
  HumanTrampolineCoder_B.RT_g = HumanTrampolineCoder_P.RT_InitialCondition;

  /* Start for MATLABSystem: '<Root>/Board RGB LED Channel1' */
  HumanTrampolineCoder_DW.obj.matlabCodegenIsDeleted = false;
  HumanTrampolineCoder_DW.objisempty = true;
  HumanTrampolineCoder_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HumanTrampolineCoder_DW.obj.InitStatus = dk_blk_rgb_led_init(1);
  HumanTrampolineCoder_DW.obj.isSetupComplete = true;

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator' */
  HumanTrampolineCoder_DW.clockTickCounter = 0;

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  HumanTrampolineCoder_DW.clockTickCounter_c = 0;

  /* InitializeConditions for RateTransition: '<Root>/RT1' */
  HumanTrampolineCoder_DW.RT1_Buffer0 =
    HumanTrampolineCoder_P.RT1_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT' */
  HumanTrampolineCoder_DW.RT_Buffer0 =
    HumanTrampolineCoder_P.RT_InitialCondition;
}

/* Model terminate function */
void HumanTrampolineCoder_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/Board RGB LED Channel' */
  if (!HumanTrampolineCoder_DW.obj_i.matlabCodegenIsDeleted) {
    HumanTrampolineCoder_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((HumanTrampolineCoder_DW.obj_i.isInitialized == 1) &&
        HumanTrampolineCoder_DW.obj_i.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Board RGB LED Channel' */

  /* Terminate for MATLABSystem: '<Root>/Board RGB LED Channel1' */
  if (!HumanTrampolineCoder_DW.obj.matlabCodegenIsDeleted) {
    HumanTrampolineCoder_DW.obj.matlabCodegenIsDeleted = true;
    if ((HumanTrampolineCoder_DW.obj.isInitialized == 1) &&
        HumanTrampolineCoder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Board RGB LED Channel1' */
}
