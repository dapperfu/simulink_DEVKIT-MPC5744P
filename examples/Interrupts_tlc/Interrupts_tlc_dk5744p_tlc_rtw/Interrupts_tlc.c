/*
 * Interrupts_tlc.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Interrupts_tlc".
 *
 * Model version              : 1.1
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 11:27:41 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Interrupts_tlc.h"
#include "Interrupts_tlc_private.h"
#include "rtwtypes.h"
#include <string.h>

/* Block signals (default storage) */
B_Interrupts_tlc_T Interrupts_tlc_B;

/* Block states (default storage) */
DW_Interrupts_tlc_T Interrupts_tlc_DW;

/* Real-time model */
static RT_MODEL_Interrupts_tlc_T Interrupts_tlc_M_;
RT_MODEL_Interrupts_tlc_T *const Interrupts_tlc_M = &Interrupts_tlc_M_;
static void dk_swi_handler1(void);

/* DK-0030 Software Interrupt: runs from INTC vector 1 after the ISR clears SSCIR1 (HW-11-2) */
static void dk_swi_handler1(void)
{
  /* Output and update for function-call system: '<Root>/Toggle red LED' */

  /* Logic: '<S1>/Not' incorporates:
   *  UnitDelay: '<S1>/Last'
   */
  Interrupts_tlc_B.Not = !Interrupts_tlc_DW.Last_DSTATE;

  /* S-Function (sfun_dk5744p_rgb_led): '<S1>/Red' */
  /* DK-0003 Board RGB LED Channel */
  dk_blk_rgb_led_step((uint8_t)0U, (uint8_t)Interrupts_tlc_B.Not, (uint8_t *)
                      &Interrupts_tlc_B.Red);

  /* Update for UnitDelay: '<S1>/Last' */
  Interrupts_tlc_DW.Last_DSTATE = Interrupts_tlc_B.Not;
}

/* Model step function */
void Interrupts_tlc_step(void)
{
  /* DataTypeConversion: '<Root>/To boolean' incorporates:
   *  DiscretePulseGenerator: '<Root>/Every 500 ms'
   */
  Interrupts_tlc_B.Toboolean = (((Interrupts_tlc_DW.clockTickCounter <
    Interrupts_tlc_P.Every500ms_Duty) && (Interrupts_tlc_DW.clockTickCounter >=
    0) ? Interrupts_tlc_P.Every500ms_Amp : 0.0) != 0.0);

  /* S-Function (sfun_dk5744p_software_interrupt_trigger): '<Root>/Raise SWI 1' */
  /* DK-0029 Software Interrupt Trigger */
  dk_blk_software_interrupt_trigger_step((uint8_t)1U, (uint8_t)
    Interrupts_tlc_B.Toboolean, (uint8_t *)&Interrupts_tlc_B.RaiseSWI1);

  /* Update for DiscretePulseGenerator: '<Root>/Every 500 ms' */
  if (Interrupts_tlc_DW.clockTickCounter >= Interrupts_tlc_P.Every500ms_Period -
      1.0) {
    Interrupts_tlc_DW.clockTickCounter = 0;
  } else {
    Interrupts_tlc_DW.clockTickCounter++;
  }

  /* End of Update for DiscretePulseGenerator: '<Root>/Every 500 ms' */
}

/* Model initialize function */
void Interrupts_tlc_initialize(void)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatus(Interrupts_tlc_M, (NULL));

  /* block I/O */
  (void) memset(((void *) &Interrupts_tlc_B), 0,
                sizeof(B_Interrupts_tlc_T));

  /* states (dwork) */
  (void) memset((void *)&Interrupts_tlc_DW, 0,
                sizeof(DW_Interrupts_tlc_T));

  /* Start for S-Function (sfun_dk5744p_software_interrupt_trigger): '<Root>/Raise SWI 1' */

  /* DK-0029 Software Interrupt Trigger: initialize before the first output (DP-010) */
  (void)dk_blk_software_interrupt_trigger_init((uint8_t)1U);

  /* Start for S-Function (sfun_dk5744p_software_interrupt): '<Root>/SWI 1 handler' incorporates:
   *  SubSystem: '<Root>/Toggle red LED'
   */

  /* Start for function-call system: '<Root>/Toggle red LED' */

  /* Start for S-Function (sfun_dk5744p_rgb_led): '<S1>/Red' */

  /* DK-0003 Board RGB LED Channel: initialize before the first output (DP-010) */
  (void)dk_blk_rgb_led_init((uint8_t)0U);

  /* DK-0030 Software Interrupt: register the handler before the scheduler starts (DP-010) */
  (void)dk_swi_init(1U, 4U, dk_swi_handler1);

  /* End of Start for S-Function (sfun_dk5744p_software_interrupt): '<Root>/SWI 1 handler' */

  /* InitializeConditions for DiscretePulseGenerator: '<Root>/Every 500 ms' */
  Interrupts_tlc_DW.clockTickCounter = 0;

  /* SystemInitialize for S-Function (sfun_dk5744p_software_interrupt): '<Root>/SWI 1 handler' incorporates:
   *  SubSystem: '<Root>/Toggle red LED'
   */

  /* System initialize for function-call system: '<Root>/Toggle red LED' */

  /* InitializeConditions for UnitDelay: '<S1>/Last' */
  Interrupts_tlc_DW.Last_DSTATE = Interrupts_tlc_P.Last_InitialCondition;

  /* End of SystemInitialize for S-Function (sfun_dk5744p_software_interrupt): '<Root>/SWI 1 handler' */
}

/* Model terminate function */
void Interrupts_tlc_terminate(void)
{
  /* (no terminate code required) */
}
