/*
 * HumanTrampoline.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HumanTrampoline".
 *
 * Model version              : 1.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 03:14:11 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HumanTrampoline.h"
#include "rtwtypes.h"
#include <string.h>

/* Block signals (default storage) */
B_HumanTrampoline_T HumanTrampoline_B;

/* Block states (default storage) */
DW_HumanTrampoline_T HumanTrampoline_DW;

/* Real-time model */
static RT_MODEL_HumanTrampoline_T HumanTrampoline_M_;
RT_MODEL_HumanTrampoline_T *const HumanTrampoline_M = &HumanTrampoline_M_;

/* Model step function for TID0 */
void HumanTrampoline_step0(void)       /* Sample time: [0.01s, 0.0s] */
{
  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [0.2s, 0.0s]  */
  (HumanTrampoline_M->Timing.RateInteraction.TID0_1)++;
  if ((HumanTrampoline_M->Timing.RateInteraction.TID0_1) > 19) {
    HumanTrampoline_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.01s, 0.0s] to Sample time: [1.0s, 0.0s]  */
  (HumanTrampoline_M->Timing.RateInteraction.TID0_2)++;
  if ((HumanTrampoline_M->Timing.RateInteraction.TID0_2) > 99) {
    HumanTrampoline_M->Timing.RateInteraction.TID0_2 = 0;
  }

  /* RateTransition: '<Root>/RT1' */
  if (HumanTrampoline_M->Timing.RateInteraction.TID0_1 == 1) {
    /* RateTransition: '<Root>/RT1' */
    HumanTrampoline_B.RT1 = HumanTrampoline_DW.RT1_Buffer0;
  }

  /* End of RateTransition: '<Root>/RT1' */

  /* S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)0U, (uint8_t)HumanTrampoline_B.RT1, (uint8_t *)
                      &HumanTrampoline_B.BoardRGBLEDChannel);

  /* RateTransition: '<Root>/RT' */
  if (HumanTrampoline_M->Timing.RateInteraction.TID0_2 == 1) {
    /* RateTransition: '<Root>/RT' */
    HumanTrampoline_B.RT_g = HumanTrampoline_DW.RT_Buffer0;
  }

  /* End of RateTransition: '<Root>/RT' */

  /* S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel1' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)1U, (uint8_t)HumanTrampoline_B.RT_g, (uint8_t *)
                      &HumanTrampoline_B.BoardRGBLEDChannel1);
}

/* Model step function for TID1 */
void HumanTrampoline_step1(void)       /* Sample time: [0.2s, 0.0s] */
{
  boolean_T rtb_DataTypeConversion1;

  /* DataTypeConversion: '<Root>/Data Type Conversion1' incorporates:
   *  DiscretePulseGenerator: '<Root>/Pulse Generator'
   */
  rtb_DataTypeConversion1 = (((HumanTrampoline_DW.clockTickCounter <
    HumanTrampoline_P.PulseGenerator_Duty) &&
    (HumanTrampoline_DW.clockTickCounter >= 0) ?
    HumanTrampoline_P.PulseGenerator_Amp : 0.0) != 0.0);

  /* RateTransition: '<Root>/RT1' */
  HumanTrampoline_DW.RT1_Buffer0 = rtb_DataTypeConversion1;

  /* Update for DiscretePulseGenerator: '<Root>/Pulse Generator' */
  if (HumanTrampoline_DW.clockTickCounter >=
      HumanTrampoline_P.PulseGenerator_Period - 1.0) {
    HumanTrampoline_DW.clockTickCounter = 0;
  } else {
    HumanTrampoline_DW.clockTickCounter++;
  }

  /* End of Update for DiscretePulseGenerator: '<Root>/Pulse Generator' */
}

/* Model step function for TID2 */
void HumanTrampoline_step2(void)       /* Sample time: [1.0s, 0.0s] */
{
  boolean_T rtb_DataTypeConversion;

  /* DataTypeConversion: '<Root>/Data Type Conversion' incorporates:
   *  DiscretePulseGenerator: '<Root>/Pulse Generator1'
   */
  rtb_DataTypeConversion = (((HumanTrampoline_DW.clockTickCounter_c <
    HumanTrampoline_P.PulseGenerator1_Duty) &&
    (HumanTrampoline_DW.clockTickCounter_c >= 0) ?
    HumanTrampoline_P.PulseGenerator1_Amp : 0.0) != 0.0);

  /* RateTransition: '<Root>/RT' */
  HumanTrampoline_DW.RT_Buffer0 = rtb_DataTypeConversion;

  /* Update for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  if (HumanTrampoline_DW.clockTickCounter_c >=
      HumanTrampoline_P.PulseGenerator1_Period - 1.0) {
    HumanTrampoline_DW.clockTickCounter_c = 0;
  } else {
    HumanTrampoline_DW.clockTickCounter_c++;
  }

  /* End of Update for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
}

/* Model initialize function */
void HumanTrampoline_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HumanTrampoline_M, 0,
                sizeof(RT_MODEL_HumanTrampoline_T));

  /* Set task counter limit used by the static main program */
  (HumanTrampoline_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HumanTrampoline_M)->Timing.TaskCounters.cLimit[1] = 20;
  (HumanTrampoline_M)->Timing.TaskCounters.cLimit[2] = 100;

  /* block I/O */
  (void) memset(((void *) &HumanTrampoline_B), 0,
                sizeof(B_HumanTrampoline_T));

  /* states (dwork) */
  (void) memset((void *)&HumanTrampoline_DW, 0,
                sizeof(DW_HumanTrampoline_T));

  /* Start for RateTransition: '<Root>/RT1' */
  HumanTrampoline_B.RT1 = HumanTrampoline_P.RT1_InitialCondition;

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)0U);

  /* Start for RateTransition: '<Root>/RT' */
  HumanTrampoline_B.RT_g = HumanTrampoline_P.RT_InitialCondition;

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<Root>/Board RGB LED Channel1' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)1U);

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator' */
  HumanTrampoline_DW.clockTickCounter = 0;

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  HumanTrampoline_DW.clockTickCounter_c = 0;

  /* InitializeConditions for RateTransition: '<Root>/RT1' */
  HumanTrampoline_DW.RT1_Buffer0 = HumanTrampoline_P.RT1_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT' */
  HumanTrampoline_DW.RT_Buffer0 = HumanTrampoline_P.RT_InitialCondition;
}

/* Model terminate function */
void HumanTrampoline_terminate(void)
{
  /* (no terminate code required) */
}
