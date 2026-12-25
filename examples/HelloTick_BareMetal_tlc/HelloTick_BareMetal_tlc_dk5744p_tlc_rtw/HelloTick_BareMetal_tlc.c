/*
 * HelloTick_BareMetal_tlc.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloTick_BareMetal_tlc".
 *
 * Model version              : 18.2
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Fri Dec 25 11:02:33 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HelloTick_BareMetal_tlc.h"
#include "xcp.h"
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

/* Block signals (default storage) */
B_HelloTick_BareMetal_tlc_T HelloTick_BareMetal_tlc_B;

/* Block states (default storage) */
DW_HelloTick_BareMetal_tlc_T HelloTick_BareMetal_tlc_DW;

/* Real-time model */
static RT_MODEL_HelloTick_BareMetal__T HelloTick_BareMetal_tlc_M_;
RT_MODEL_HelloTick_BareMetal__T *const HelloTick_BareMetal_tlc_M =
  &HelloTick_BareMetal_tlc_M_;

/* Model step function for TID0 */
void HelloTick_BareMetal_tlc_step0(void) /* Sample time: [5e-05s, 0.0s] */
{
  boolean_T rtb_Toggle;

  /* Logic: '<S1>/Toggle' incorporates:
   *  UnitDelay: '<S1>/State'
   */
  rtb_Toggle = !HelloTick_BareMetal_tlc_DW.State_DSTATE;

  /* Logic: '<S1>/Gate' incorporates:
   *  Constant: '<S1>/Enable'
   */
  blueLed = (rtb_Toggle && blueEnable);

  /* S-Function (sfun_dk5744p_rgb_led): '<S1>/LED' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)2U, (uint8_t)blueLed, (uint8_t *)
                      &HelloTick_BareMetal_tlc_B.LED);

  /* Update for UnitDelay: '<S1>/State' */
  HelloTick_BareMetal_tlc_DW.State_DSTATE = rtb_Toggle;
}

/* Model step function for TID1 */
void HelloTick_BareMetal_tlc_step1(void) /* Sample time: [0.0005s, 0.0s] */
{
  boolean_T rtb_Toggle;

  /* Logic: '<S2>/Toggle' incorporates:
   *  UnitDelay: '<S2>/State'
   */
  rtb_Toggle = !HelloTick_BareMetal_tlc_DW.State_DSTATE_b;

  /* Logic: '<S2>/Gate' incorporates:
   *  Constant: '<S2>/Enable'
   */
  greenLed = (rtb_Toggle && greenEnable);

  /* S-Function (sfun_dk5744p_rgb_led): '<S2>/LED' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)1U, (uint8_t)greenLed, (uint8_t *)
                      &HelloTick_BareMetal_tlc_B.LED_f);

  /* Update for UnitDelay: '<S2>/State' */
  HelloTick_BareMetal_tlc_DW.State_DSTATE_b = rtb_Toggle;
}

/* Model step function for TID2 */
void HelloTick_BareMetal_tlc_step2(void) /* Sample time: [0.005s, 0.0s] */
{
  boolean_T rtb_Toggle;

  /* Logic: '<S4>/Toggle' incorporates:
   *  UnitDelay: '<S4>/State'
   */
  rtb_Toggle = !HelloTick_BareMetal_tlc_DW.State_DSTATE_d;

  /* Logic: '<S4>/Gate' incorporates:
   *  Constant: '<S4>/Enable'
   */
  redLed = (rtb_Toggle && redEnable);

  /* S-Function (sfun_dk5744p_rgb_led): '<S4>/LED' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)0U, (uint8_t)redLed, (uint8_t *)
                      &HelloTick_BareMetal_tlc_B.LED_k);

  /* Update for UnitDelay: '<S4>/State' */
  HelloTick_BareMetal_tlc_DW.State_DSTATE_d = rtb_Toggle;
}

/* Model step function for TID3 */
void HelloTick_BareMetal_tlc_step3(void) /* Sample time: [0.01s, 0.0s] */
{
  real32_T alpha;

  /* S-Function (sfun_dk5744p_potentiometer): '<S3>/Pot' */
  /* DK-0005 Board Potentiometer */
  dk_blk_potentiometer_step((uint16_t *)&HelloTick_BareMetal_tlc_B.Pot_o1,
    (uint8_t *)&HelloTick_BareMetal_tlc_B.Pot_o2);

  /* DataTypeConversion: '<S3>/Counts' */
  pot = HelloTick_BareMetal_tlc_B.Pot_o1;

  /* MATLAB Function: '<S3>/Lowpass' incorporates:
   *  Constant: '<S3>/Tau'
   */
  if (!HelloTick_BareMetal_tlc_DW.state_not_empty) {
    HelloTick_BareMetal_tlc_DW.state = pot;
    HelloTick_BareMetal_tlc_DW.state_not_empty = true;
  }

  if (tau <= 0.0F) {
    alpha = 1.0F;
  } else {
    alpha = 0.01F / (tau + 0.01F);
  }

  HelloTick_BareMetal_tlc_DW.state += (pot - HelloTick_BareMetal_tlc_DW.state) *
    alpha;
  potFiltered = HelloTick_BareMetal_tlc_DW.state;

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
  sine = (real32_T)sin((((HelloTick_BareMetal_tlc_M->Timing.clockTick3+
    HelloTick_BareMetal_tlc_M->Timing.clockTickH3* 4294967296.0)) * 0.01) *
                       sineFreqHz * HelloTick_BareMetal_tlc_P.TwoPi_Gain) *
    sineAmp;

  /* S-Function (sfun_dk5744p_xcp_can): '<Root>/XcpCan' */
  /* DK-0027 XCP Server on CAN */
  dk_blk_xcp_can_step((uint8_t)0U, (uint32_t)2016U, (uint32_t)2017U, (uint8_t)0U,
                      (uint16_t)8U, (uint16_t)256U, "HelloTick");

  /* Update absolute time */
  /* The "clockTick3" counts the number of times the code of this task has
   * been executed. The resolution of this integer timer is 0.01, which is the step size
   * of the task. Size of "clockTick3" ensures timer will not overflow during the
   * application lifespan selected.
   * Timer of this task consists of two 32 bit unsigned integers.
   * The two integers represent the low bits Timing.clockTick3 and the high bits
   * Timing.clockTickH3. When the low bit overflows to 0, the high bits increment.
   */
  HelloTick_BareMetal_tlc_M->Timing.clockTick3++;
  if (HelloTick_BareMetal_tlc_M->Timing.clockTick3==0) {
    HelloTick_BareMetal_tlc_M->Timing.clockTickH3++;
  }
}

/* Model initialize function */
void HelloTick_BareMetal_tlc_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HelloTick_BareMetal_tlc_M, 0,
                sizeof(RT_MODEL_HelloTick_BareMetal__T));

  /* Set task counter limit used by the static main program */
  (HelloTick_BareMetal_tlc_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HelloTick_BareMetal_tlc_M)->Timing.TaskCounters.cLimit[1] = 10;
  (HelloTick_BareMetal_tlc_M)->Timing.TaskCounters.cLimit[2] = 100;
  (HelloTick_BareMetal_tlc_M)->Timing.TaskCounters.cLimit[3] = 200;

  /* block I/O */
  (void) memset(((void *) &HelloTick_BareMetal_tlc_B), 0,
                sizeof(B_HelloTick_BareMetal_tlc_T));

  /* exported global signals */
  pot = 0.0F;
  sine = 0.0F;
  potFiltered = 0.0F;
  blueLed = false;
  greenLed = false;
  redLed = false;

  /* states (dwork) */
  (void) memset((void *)&HelloTick_BareMetal_tlc_DW, 0,
                sizeof(DW_HelloTick_BareMetal_tlc_T));

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S1>/LED' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)2U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S2>/LED' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S4>/LED' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)0U);

  /* Start for S-Function (sfun_dk5744p_potentiometer): '<S3>/Pot' */

  /* DK-0005 Board Potentiometer: initialize before the first output (DP-010) */
  (void)dk_blk_potentiometer_init();

  /* Start for S-Function (sfun_dk5744p_xcp_can): '<Root>/XcpCan' */

  /* DK-0027 XCP Server on CAN: initialize before the first output (DP-010) */
  (void)dk_blk_xcp_can_init((uint8_t)0U, (uint32_t)2016U, (uint32_t)2017U,
    (uint8_t)0U, (uint16_t)8U, (uint16_t)256U, "HelloTick");

  /* InitializeConditions for UnitDelay: '<S1>/State' */
  HelloTick_BareMetal_tlc_DW.State_DSTATE =
    HelloTick_BareMetal_tlc_P.State_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S2>/State' */
  HelloTick_BareMetal_tlc_DW.State_DSTATE_b =
    HelloTick_BareMetal_tlc_P.State_InitialCondition_b;

  /* InitializeConditions for UnitDelay: '<S4>/State' */
  HelloTick_BareMetal_tlc_DW.State_DSTATE_d =
    HelloTick_BareMetal_tlc_P.State_InitialCondition_i;

  /* SystemInitialize for MATLAB Function: '<S3>/Lowpass' */
  HelloTick_BareMetal_tlc_DW.state_not_empty = false;
}

/* Model terminate function */
void HelloTick_BareMetal_tlc_terminate(void)
{
  /* (no terminate code required) */
}
