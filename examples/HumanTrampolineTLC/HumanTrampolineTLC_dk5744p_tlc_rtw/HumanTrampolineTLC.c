/*
 * HumanTrampolineTLC.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HumanTrampolineTLC".
 *
 * Model version              : 1.4
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 14:19:10 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HumanTrampolineTLC.h"
#include "rtwtypes.h"
#include <string.h>

/* Block signals (default storage) */
B_HumanTrampolineTLC_T HumanTrampolineTLC_B;

/* Block states (default storage) */
DW_HumanTrampolineTLC_T HumanTrampolineTLC_DW;

/* Real-time model */
static RT_MODEL_HumanTrampolineTLC_T HumanTrampolineTLC_M_;
RT_MODEL_HumanTrampolineTLC_T *const HumanTrampolineTLC_M =
  &HumanTrampolineTLC_M_;

/* Model step function for TID0 */
void HumanTrampolineTLC_step0(void)    /* Sample time: [0.01s, 0.0s] */
{
  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [0.2s, 0.0s]  */
  (HumanTrampolineTLC_M->Timing.RateInteraction.TID0_1)++;
  if ((HumanTrampolineTLC_M->Timing.RateInteraction.TID0_1) > 19) {
    HumanTrampolineTLC_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (HumanTrampolineTLC_M->Timing.RateInteraction.TID0_2)++;
  if ((HumanTrampolineTLC_M->Timing.RateInteraction.TID0_2) > 99) {
    HumanTrampolineTLC_M->Timing.RateInteraction.TID0_2 = 0;
  }

  /* RateTransition: '<Root>/RT1' */
  if (HumanTrampolineTLC_M->Timing.RateInteraction.TID0_1 == 1) {
    /* RateTransition: '<Root>/RT1' */
    HumanTrampolineTLC_B.RT1 = HumanTrampolineTLC_DW.RT1_Buffer0;
  }

  /* End of RateTransition: '<Root>/RT1' */

  /* S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)0U, (uint8_t)HumanTrampolineTLC_B.RT1, (uint8_t *)
                      &HumanTrampolineTLC_B.BoardRGBLEDChannel);

  /* RateTransition: '<Root>/RT' */
  if (HumanTrampolineTLC_M->Timing.RateInteraction.TID0_2 == 1) {
    /* RateTransition: '<Root>/RT' */
    HumanTrampolineTLC_B.RT_g = HumanTrampolineTLC_DW.RT_Buffer0;
  }

  /* End of RateTransition: '<Root>/RT' */

  /* S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel1' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)1U, (uint8_t)HumanTrampolineTLC_B.RT_g, (uint8_t *)
                      &HumanTrampolineTLC_B.BoardRGBLEDChannel1);
}

/* Model step function for TID1 */
void HumanTrampolineTLC_step1(void)    /* Sample time: [0.2s, 0.0s] */
{
  boolean_T rtb_DataTypeConversion1;

  /* DataTypeConversion: '<Root>/Data Type Conversion1' incorporates:
   *  DiscretePulseGenerator: '<Root>/Pulse Generator'
   */
  rtb_DataTypeConversion1 = (((HumanTrampolineTLC_DW.clockTickCounter <
    HumanTrampolineTLC_P.PulseGenerator_Duty) &&
    (HumanTrampolineTLC_DW.clockTickCounter >= 0) ?
    HumanTrampolineTLC_P.PulseGenerator_Amp : 0.0) != 0.0);

  /* RateTransition: '<Root>/RT1' */
  HumanTrampolineTLC_DW.RT1_Buffer0 = rtb_DataTypeConversion1;

  /* Update for DiscretePulseGenerator: '<Root>/Pulse Generator' */
  if (HumanTrampolineTLC_DW.clockTickCounter >=
      HumanTrampolineTLC_P.PulseGenerator_Period - 1.0) {
    HumanTrampolineTLC_DW.clockTickCounter = 0;
  } else {
    HumanTrampolineTLC_DW.clockTickCounter++;
  }

  /* End of Update for DiscretePulseGenerator: '<Root>/Pulse Generator' */
}

/* Model step function for TID2 */
void HumanTrampolineTLC_step2(void)    /* Sample time: [1.0s, 0.0s] */
{
  boolean_T rtb_DataTypeConversion;

  /* DataTypeConversion: '<Root>/Data Type Conversion' incorporates:
   *  DiscretePulseGenerator: '<Root>/Pulse Generator1'
   */
  rtb_DataTypeConversion = (((HumanTrampolineTLC_DW.clockTickCounter_c <
    HumanTrampolineTLC_P.PulseGenerator1_Duty) &&
    (HumanTrampolineTLC_DW.clockTickCounter_c >= 0) ?
    HumanTrampolineTLC_P.PulseGenerator1_Amp : 0.0) != 0.0);

  /* RateTransition: '<Root>/RT' */
  HumanTrampolineTLC_DW.RT_Buffer0 = rtb_DataTypeConversion;

  /* Update for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  if (HumanTrampolineTLC_DW.clockTickCounter_c >=
      HumanTrampolineTLC_P.PulseGenerator1_Period - 1.0) {
    HumanTrampolineTLC_DW.clockTickCounter_c = 0;
  } else {
    HumanTrampolineTLC_DW.clockTickCounter_c++;
  }

  /* End of Update for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
}

/* Model initialize function */
void HumanTrampolineTLC_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HumanTrampolineTLC_M, 0,
                sizeof(RT_MODEL_HumanTrampolineTLC_T));

  /* Set task counter limit used by the static main program */
  (HumanTrampolineTLC_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HumanTrampolineTLC_M)->Timing.TaskCounters.cLimit[1] = 20;
  (HumanTrampolineTLC_M)->Timing.TaskCounters.cLimit[2] = 100;

  /* block I/O */
  (void) memset(((void *) &HumanTrampolineTLC_B), 0,
                sizeof(B_HumanTrampolineTLC_T));

  /* states (dwork) */
  (void) memset((void *)&HumanTrampolineTLC_DW, 0,
                sizeof(DW_HumanTrampolineTLC_T));

  /* Start for RateTransition: '<Root>/RT1' */
  HumanTrampolineTLC_B.RT1 = HumanTrampolineTLC_P.RT1_InitialCondition;

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)0U);

  /* Start for RateTransition: '<Root>/RT' */
  HumanTrampolineTLC_B.RT_g = HumanTrampolineTLC_P.RT_InitialCondition;

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel1' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)1U);

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator' */
  HumanTrampolineTLC_DW.clockTickCounter = 0;

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  HumanTrampolineTLC_DW.clockTickCounter_c = 0;

  /* InitializeConditions for RateTransition: '<Root>/RT1' */
  HumanTrampolineTLC_DW.RT1_Buffer0 = HumanTrampolineTLC_P.RT1_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT' */
  HumanTrampolineTLC_DW.RT_Buffer0 = HumanTrampolineTLC_P.RT_InitialCondition;
}

/* Model terminate function */
void HumanTrampolineTLC_terminate(void)
{
  /* (no terminate code required) */
}
