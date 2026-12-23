/*
 * HelloWorld_tlc.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld_tlc".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 00:33:04 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HelloWorld_tlc.h"
#include "xcp.h"
#include "rtwtypes.h"
#include <string.h>

/* Exported block parameters */
extern __typeof__(BlueEnable) XCP_CAL(BlueEnable);
boolean_T BlueEnable = true;           /* Variable: BlueEnable
                                        * Referenced by: '<S1>/Enable'
                                        */
extern __typeof__(RedEnable) XCP_CAL(RedEnable);
boolean_T RedEnable = true;            /* Variable: RedEnable
                                        * Referenced by: '<S6>/Enable'
                                        */

/* Block signals (default storage) */
B_HelloWorld_tlc_T HelloWorld_tlc_B;

/* Block states (default storage) */
DW_HelloWorld_tlc_T HelloWorld_tlc_DW;

/* Real-time model */
static RT_MODEL_HelloWorld_tlc_T HelloWorld_tlc_M_;
RT_MODEL_HelloWorld_tlc_T *const HelloWorld_tlc_M = &HelloWorld_tlc_M_;

/* Model step function for TID0 */
void HelloWorld_tlc_step0(void)        /* Sample time: [0.001s, 0.0s] */
{
  uint8_T rtb_FixPtSum1_i;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.1s, 0.0s]  */
  (HelloWorld_tlc_M->Timing.RateInteraction.TID0_2)++;
  if ((HelloWorld_tlc_M->Timing.RateInteraction.TID0_2) > 99) {
    HelloWorld_tlc_M->Timing.RateInteraction.TID0_2 = 0;
  }

  /* RateTransition generated from: '<S5>/Compare' */
  if (HelloWorld_tlc_M->Timing.RateInteraction.TID0_2 == 1) {
    /* RateTransition generated from: '<S5>/Compare' */
    HelloWorld_tlc_B.greenDuty = HelloWorld_tlc_DW.greenDuty_Buffer0;
  }

  /* End of RateTransition generated from: '<S5>/Compare' */

  /* RelationalOperator: '<S5>/Compare' incorporates:
   *  UnitDelay: '<S13>/Output'
   */
  HelloWorld_tlc_B.Compare = (HelloWorld_tlc_DW.Output_DSTATE_c <
    HelloWorld_tlc_B.greenDuty);

  /* S-Function (sfun_dk5744p_rgb_led): '<S5>/Green' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)1U, (uint8_t)HelloWorld_tlc_B.Compare, (uint8_t *)
                      &HelloWorld_tlc_B.Green);

  /* Sum: '<S14>/FixPt Sum1' incorporates:
   *  Constant: '<S14>/FixPt Constant'
   *  UnitDelay: '<S13>/Output'
   */
  rtb_FixPtSum1_i = (uint8_T)(HelloWorld_tlc_DW.Output_DSTATE_c +
    HelloWorld_tlc_P.FixPtConstant_Value_i);

  /* Switch: '<S15>/FixPt Switch' */
  if (rtb_FixPtSum1_i > HelloWorld_tlc_P.PwmCount_uplimit) {
    /* Update for UnitDelay: '<S13>/Output' incorporates:
     *  Constant: '<S15>/Constant'
     */
    HelloWorld_tlc_DW.Output_DSTATE_c = HelloWorld_tlc_P.Constant_Value_e;
  } else {
    /* Update for UnitDelay: '<S13>/Output' */
    HelloWorld_tlc_DW.Output_DSTATE_c = rtb_FixPtSum1_i;
  }

  /* End of Switch: '<S15>/FixPt Switch' */
}

/* Model step function for TID1 */
void HelloWorld_tlc_step1(void)        /* Sample time: [0.05s, 0.0s] */
{
  int32_T i;
  uint16_T rtb_FixPtSum1;

  /* S-Function (sfun_dk5744p_user_switch): '<S2>/SW2' */
  /* DK-0004 Board User Switch */
  dk_blk_user_switch_step((uint8_t)1U, (uint8_t *)&HelloWorld_tlc_B.SW2_o1,
    (uint8_t *)&HelloWorld_tlc_B.SW2_o2);

  /* DataTypeConversion: '<S2>/SW2Bool' */
  HelloWorld_tlc_B.sw2Pressed = HelloWorld_tlc_B.SW2_o1;

  /* S-Function (sfun_dk5744p_user_switch): '<S2>/SW1' */
  /* DK-0004 Board User Switch */
  dk_blk_user_switch_step((uint8_t)0U, (uint8_t *)&HelloWorld_tlc_B.SW1_o1,
    (uint8_t *)&HelloWorld_tlc_B.SW1_o2);

  /* DataTypeConversion: '<S2>/SW1Bool' */
  HelloWorld_tlc_B.sw1Pressed = HelloWorld_tlc_B.SW1_o1;

  /* Sum: '<S2>/Pack' incorporates:
   *  DataTypeConversion: '<S2>/SW1U8'
   *  DataTypeConversion: '<S2>/SW2U8'
   *  Gain: '<S2>/Bit1'
   */
  HelloWorld_tlc_B.buttonsPacked = (uint8_T)((uint32_T)
    HelloWorld_tlc_P.Bit1_Gain * HelloWorld_tlc_B.sw2Pressed +
    HelloWorld_tlc_B.sw1Pressed);

  /* DataTypeConversion: '<S2>/Byte' incorporates:
   *  Concatenate: '<S2>/Payload'
   */
  HelloWorld_tlc_B.Payload[0] = HelloWorld_tlc_B.buttonsPacked;

  /* Constant: '<S2>/Pad' */
  for (i = 0; i < 7; i++) {
    /* Concatenate: '<S2>/Payload' incorporates:
     *  Constant: '<S2>/Pad'
     */
    HelloWorld_tlc_B.Payload[i + 1] = HelloWorld_tlc_P.Pad_Value[i];
  }

  /* End of Constant: '<S2>/Pad' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S2>/CanTx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)0U, (uint32_t)500000U, (uint32_t)467U,
    (uint8_t)0U, (uint8_t)1U, (const uint8_t *)&HelloWorld_tlc_B.Payload[0],
    (uint8_t *)&HelloWorld_tlc_B.CanTx);

  /* UnitDelay: '<S7>/Output' */
  HelloWorld_tlc_B.counter50 = HelloWorld_tlc_DW.Output_DSTATE;

  /* DataTypeConversion: '<S3>/HiByte' incorporates:
   *  ArithShift: '<S3>/Hi'
   *  Concatenate: '<S3>/Payload'
   *  UnitDelay: '<S7>/Output'
   */
  HelloWorld_tlc_B.Payload_e[0] = (uint8_T)(HelloWorld_tlc_B.counter50 >> 8);

  /* DataTypeConversion: '<S3>/LoByte' incorporates:
   *  Concatenate: '<S3>/Payload'
   */
  HelloWorld_tlc_B.Payload_e[1] = (uint8_T)HelloWorld_tlc_B.counter50;

  /* Constant: '<S3>/Pad' */
  for (i = 0; i < 6; i++) {
    /* Concatenate: '<S3>/Payload' incorporates:
     *  Constant: '<S3>/Pad'
     */
    HelloWorld_tlc_B.Payload_e[i + 2] = HelloWorld_tlc_P.Pad_Value_m[i];
  }

  /* End of Constant: '<S3>/Pad' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S3>/CanTx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)0U, (uint32_t)500000U, (uint32_t)466U,
    (uint8_t)0U, (uint8_t)2U, (const uint8_t *)&HelloWorld_tlc_B.Payload_e[0],
    (uint8_t *)&HelloWorld_tlc_B.CanTx_j);

  /* Sum: '<S8>/FixPt Sum1' incorporates:
   *  Constant: '<S8>/FixPt Constant'
   */
  rtb_FixPtSum1 = (uint16_T)(HelloWorld_tlc_B.counter50 +
    HelloWorld_tlc_P.FixPtConstant_Value);

  /* Switch: '<S9>/FixPt Switch' */
  if (rtb_FixPtSum1 > HelloWorld_tlc_P.Counter_uplimit) {
    /* Update for UnitDelay: '<S7>/Output' incorporates:
     *  Constant: '<S9>/Constant'
     */
    HelloWorld_tlc_DW.Output_DSTATE = HelloWorld_tlc_P.Constant_Value;
  } else {
    /* Update for UnitDelay: '<S7>/Output' */
    HelloWorld_tlc_DW.Output_DSTATE = rtb_FixPtSum1;
  }

  /* End of Switch: '<S9>/FixPt Switch' */
}

/* Model step function for TID2 */
void HelloWorld_tlc_step2(void)        /* Sample time: [0.1s, 0.0s] */
{
  real_T tmp;
  int32_T i;

  /* S-Function (sfun_dk5744p_potentiometer): '<S5>/Pot' */
  /* DK-0005 Board Potentiometer */
  dk_blk_potentiometer_step((uint16_t *)&HelloWorld_tlc_B.potRaw, (uint8_t *)
    &HelloWorld_tlc_B.Pot_o2);

  /* DataTypeConversion: '<S5>/HiByte' incorporates:
   *  ArithShift: '<S5>/Hi'
   *  Concatenate: '<S5>/Payload'
   *  S-Function (sfun_dk5744p_potentiometer): '<S5>/Pot'
   */
  HelloWorld_tlc_B.Payload_j[0] = (uint8_T)(HelloWorld_tlc_B.potRaw >> 8);

  /* DataTypeConversion: '<S5>/LoByte' incorporates:
   *  Concatenate: '<S5>/Payload'
   */
  HelloWorld_tlc_B.Payload_j[1] = (uint8_T)HelloWorld_tlc_B.potRaw;

  /* Constant: '<S5>/Pad' */
  for (i = 0; i < 6; i++) {
    /* Concatenate: '<S5>/Payload' incorporates:
     *  Constant: '<S5>/Pad'
     */
    HelloWorld_tlc_B.Payload_j[i + 2] = HelloWorld_tlc_P.Pad_Value_mf[i];
  }

  /* End of Constant: '<S5>/Pad' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S5>/CanTx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)0U, (uint32_t)500000U, (uint32_t)464U,
    (uint8_t)0U, (uint8_t)2U, (const uint8_t *)&HelloWorld_tlc_B.Payload_j[0],
    (uint8_t *)&HelloWorld_tlc_B.CanTx_c);

  /* DataTypeConversion: '<S5>/Duty' incorporates:
   *  DataTypeConversion: '<S5>/ToDouble'
   *  Gain: '<S5>/Scale'
   */
  tmp = HelloWorld_tlc_P.Scale_Gain * (real_T)HelloWorld_tlc_B.potRaw;
  if (tmp < 256.0) {
    if (tmp >= 0.0) {
      /* DataTypeConversion: '<S5>/Duty' */
      HelloWorld_tlc_B.greenDuty_p = (uint8_T)tmp;
    } else {
      /* DataTypeConversion: '<S5>/Duty' */
      HelloWorld_tlc_B.greenDuty_p = 0U;
    }
  } else {
    /* DataTypeConversion: '<S5>/Duty' */
    HelloWorld_tlc_B.greenDuty_p = MAX_uint8_T;
  }

  /* End of DataTypeConversion: '<S5>/Duty' */

  /* RateTransition generated from: '<S5>/Compare' */
  HelloWorld_tlc_DW.greenDuty_Buffer0 = HelloWorld_tlc_B.greenDuty_p;
}

/* Model step function for TID3 */
void HelloWorld_tlc_step3(void)        /* Sample time: [0.25s, 0.0s] */
{
  boolean_T rtb_Toggle;

  /* Logic: '<S1>/Toggle' incorporates:
   *  UnitDelay: '<S1>/State'
   */
  rtb_Toggle = !HelloWorld_tlc_DW.State_DSTATE;

  /* Logic: '<S1>/Gate' incorporates:
   *  Constant: '<S1>/Enable'
   */
  HelloWorld_tlc_B.Gate = (rtb_Toggle && BlueEnable);

  /* S-Function (sfun_dk5744p_rgb_led): '<S1>/LED' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)2U, (uint8_t)HelloWorld_tlc_B.Gate, (uint8_t *)
                      &HelloWorld_tlc_B.LED);

  /* Update for UnitDelay: '<S1>/State' */
  HelloWorld_tlc_DW.State_DSTATE = rtb_Toggle;
}

/* Model step function for TID4 */
void HelloWorld_tlc_step4(void)        /* Sample time: [0.5s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_FixPtSum1;
  boolean_T rtb_Toggle;

  /* UnitDelay: '<S10>/Output' */
  HelloWorld_tlc_B.counter500 = HelloWorld_tlc_DW.Output_DSTATE_cc;

  /* DataTypeConversion: '<S4>/Byte' incorporates:
   *  Concatenate: '<S4>/Payload'
   */
  HelloWorld_tlc_B.Payload_f[0] = HelloWorld_tlc_B.counter500;

  /* Constant: '<S4>/Pad' */
  for (i = 0; i < 7; i++) {
    /* Concatenate: '<S4>/Payload' incorporates:
     *  Constant: '<S4>/Pad'
     */
    HelloWorld_tlc_B.Payload_f[i + 1] = HelloWorld_tlc_P.Pad_Value_b[i];
  }

  /* End of Constant: '<S4>/Pad' */

  /* S-Function (sfun_dk5744p_can_transmit): '<S4>/CanTx' */
  /* DK-0009 FlexCAN Transmit */
  dk_blk_can_transmit_step((uint8_t)0U, (uint32_t)500000U, (uint32_t)465U,
    (uint8_t)0U, (uint8_t)1U, (const uint8_t *)&HelloWorld_tlc_B.Payload_f[0],
    (uint8_t *)&HelloWorld_tlc_B.CanTx_a);

  /* Sum: '<S11>/FixPt Sum1' incorporates:
   *  Constant: '<S11>/FixPt Constant'
   */
  rtb_FixPtSum1 = (uint8_T)(HelloWorld_tlc_B.counter500 +
    HelloWorld_tlc_P.FixPtConstant_Value_p);

  /* Logic: '<S6>/Toggle' incorporates:
   *  UnitDelay: '<S6>/State'
   */
  rtb_Toggle = !HelloWorld_tlc_DW.State_DSTATE_d;

  /* Logic: '<S6>/Gate' incorporates:
   *  Constant: '<S6>/Enable'
   */
  HelloWorld_tlc_B.Gate_k = (rtb_Toggle && RedEnable);

  /* S-Function (sfun_dk5744p_rgb_led): '<S6>/LED' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)0U, (uint8_t)HelloWorld_tlc_B.Gate_k, (uint8_t *)
                      &HelloWorld_tlc_B.LED_k);

  /* Switch: '<S12>/FixPt Switch' */
  if (rtb_FixPtSum1 > HelloWorld_tlc_P.Counter_uplimit_c) {
    /* Update for UnitDelay: '<S10>/Output' incorporates:
     *  Constant: '<S12>/Constant'
     */
    HelloWorld_tlc_DW.Output_DSTATE_cc = HelloWorld_tlc_P.Constant_Value_d;
  } else {
    /* Update for UnitDelay: '<S10>/Output' */
    HelloWorld_tlc_DW.Output_DSTATE_cc = rtb_FixPtSum1;
  }

  /* End of Switch: '<S12>/FixPt Switch' */

  /* Update for UnitDelay: '<S6>/State' */
  HelloWorld_tlc_DW.State_DSTATE_d = rtb_Toggle;
}

/* Model initialize function */
void HelloWorld_tlc_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HelloWorld_tlc_M, 0,
                sizeof(RT_MODEL_HelloWorld_tlc_T));

  /* Set task counter limit used by the static main program */
  (HelloWorld_tlc_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HelloWorld_tlc_M)->Timing.TaskCounters.cLimit[1] = 50;
  (HelloWorld_tlc_M)->Timing.TaskCounters.cLimit[2] = 100;
  (HelloWorld_tlc_M)->Timing.TaskCounters.cLimit[3] = 250;
  (HelloWorld_tlc_M)->Timing.TaskCounters.cLimit[4] = 500;

  /* block I/O */
  (void) memset(((void *) &HelloWorld_tlc_B), 0,
                sizeof(B_HelloWorld_tlc_T));

  /* states (dwork) */
  (void) memset((void *)&HelloWorld_tlc_DW, 0,
                sizeof(DW_HelloWorld_tlc_T));

  /* Start for RateTransition generated from: '<S5>/Compare' */
  HelloWorld_tlc_B.greenDuty = HelloWorld_tlc_P.greenDuty_InitialCondition;

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S5>/Green' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_user_switch): '<S2>/SW2' */

  /* DK-0004 Board User Switch: initialize before the first output (DP-010) */
  (void)dk_blk_user_switch_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_user_switch): '<S2>/SW1' */

  /* DK-0004 Board User Switch: initialize before the first output (DP-010) */
  (void)dk_blk_user_switch_init((uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S2>/CanTx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)0U, (uint32_t)500000U, (uint32_t)467U,
    (uint8_t)0U, (uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S3>/CanTx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)0U, (uint32_t)500000U, (uint32_t)466U,
    (uint8_t)0U, (uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_potentiometer): '<S5>/Pot' */

  /* DK-0005 Board Potentiometer: initialize before the first output (DP-010) */
  (void)dk_blk_potentiometer_init();

  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S5>/CanTx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)0U, (uint32_t)500000U, (uint32_t)464U,
    (uint8_t)0U, (uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S1>/LED' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_can_transmit): '<S4>/CanTx' */

  /* DK-0009 FlexCAN Transmit: initialize before the first output (DP-010) */
  (void)dk_blk_can_transmit_init((uint8_t)0U, (uint32_t)500000U, (uint32_t)465U,
    (uint8_t)0U, (uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S6>/LED' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)0U);

  /* InitializeConditions for UnitDelay: '<S13>/Output' */
  HelloWorld_tlc_DW.Output_DSTATE_c = HelloWorld_tlc_P.Output_InitialCondition_c;

  /* InitializeConditions for RateTransition generated from: '<S5>/Compare' */
  HelloWorld_tlc_DW.greenDuty_Buffer0 =
    HelloWorld_tlc_P.greenDuty_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S7>/Output' */
  HelloWorld_tlc_DW.Output_DSTATE = HelloWorld_tlc_P.Output_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S1>/State' */
  HelloWorld_tlc_DW.State_DSTATE = HelloWorld_tlc_P.State_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S10>/Output' */
  HelloWorld_tlc_DW.Output_DSTATE_cc =
    HelloWorld_tlc_P.Output_InitialCondition_o;

  /* InitializeConditions for UnitDelay: '<S6>/State' */
  HelloWorld_tlc_DW.State_DSTATE_d = HelloWorld_tlc_P.State_InitialCondition_i;
}

/* Model terminate function */
void HelloWorld_tlc_terminate(void)
{
  /* (no terminate code required) */
}
