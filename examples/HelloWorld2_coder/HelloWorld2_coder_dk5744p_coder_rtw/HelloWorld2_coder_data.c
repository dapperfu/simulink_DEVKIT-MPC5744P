/*
 * HelloWorld2_coder_data.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld2_coder".
 *
 * Model version              : 2.9
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 02:43:24 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HelloWorld2_coder.h"

/* Block parameters (default storage) */
P_HelloWorld2_coder_T HelloWorld2_coder_P = {
  /* Mask Parameter: High_const
   * Referenced by: '<S18>/Constant'
   */
  5U,

  /* Mask Parameter: Step_uplimit
   * Referenced by: '<S21>/FixPt Switch'
   */
  9U,

  /* Mask Parameter: Counter_uplimit
   * Referenced by: '<S15>/FixPt Switch'
   */
  255U,

  /* Computed Parameter: ToFast_InitialCondition
   * Referenced by: '<S9>/ToFast'
   */
  0.0F,

  /* Expression: single(0)
   * Referenced by: '<S25>/StateFast'
   */
  0.0F,

  /* Expression: single(0)
   * Referenced by: '<S25>/StateSlow'
   */
  0.0F,

  /* Computed Parameter: Constant_Value
   * Referenced by: '<S15>/Constant'
   */
  0U,

  /* Computed Parameter: Constant_Value_g
   * Referenced by: '<S21>/Constant'
   */
  0U,

  /* Computed Parameter: Output_InitialCondition
   * Referenced by: '<S19>/Output'
   */
  0U,

  /* Computed Parameter: FixPtConstant_Value
   * Referenced by: '<S20>/FixPt Constant'
   */
  1U,

  /* Computed Parameter: FixPtConstant_Value_o
   * Referenced by: '<S14>/FixPt Constant'
   */
  1U,

  /* Computed Parameter: Output_InitialCondition_f
   * Referenced by: '<S12>/Output'
   */
  0U
};
