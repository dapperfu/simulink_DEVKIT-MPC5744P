/*
 * xcpUart_data.c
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

/* Block parameters (default storage) */
P_xcpUart_T xcpUart_P = {
  /* Mask Parameter: Count_uplimit
   * Referenced by: '<S7>/FixPt Switch'
   */
  255U,

  /* Expression: single(0)
   * Referenced by: '<S8>/PhaseDelay'
   */
  0.0F,

  /* Computed Parameter: Constant_Value
   * Referenced by: '<S7>/Constant'
   */
  0U,

  /* Computed Parameter: FixPtConstant_Value
   * Referenced by: '<S6>/FixPt Constant'
   */
  1U,

  /* Computed Parameter: Output_InitialCondition
   * Referenced by: '<S5>/Output'
   */
  0U
};
