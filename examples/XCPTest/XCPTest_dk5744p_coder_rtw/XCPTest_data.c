/*
 * XCPTest_data.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "XCPTest".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:53:10 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "XCPTest.h"

/* Block parameters (default storage) */
P_XCPTest_T XCPTest_P = {
  /* Mask Parameter: High_const
   * Referenced by: '<S11>/Constant'
   */
  10U,

  /* Mask Parameter: Counter_uplimit
   * Referenced by: '<S9>/FixPt Switch'
   */
  255U,

  /* Mask Parameter: Step_uplimit
   * Referenced by: '<S14>/FixPt Switch'
   */
  19U,

  /* Computed Parameter: DutyLimit0_UpperSat
   * Referenced by: '<S15>/DutyLimit0'
   */
  1.0F,

  /* Computed Parameter: DutyLimit0_LowerSat
   * Referenced by: '<S15>/DutyLimit0'
   */
  0.0F,

  /* Computed Parameter: DutyLimit1_UpperSat
   * Referenced by: '<S15>/DutyLimit1'
   */
  1.0F,

  /* Computed Parameter: DutyLimit1_LowerSat
   * Referenced by: '<S15>/DutyLimit1'
   */
  0.0F,

  /* Computed Parameter: DutyLimit2_UpperSat
   * Referenced by: '<S15>/DutyLimit2'
   */
  1.0F,

  /* Computed Parameter: DutyLimit2_LowerSat
   * Referenced by: '<S15>/DutyLimit2'
   */
  0.0F,

  /* Expression: single(0)
   * Referenced by: '<S16>/PhaseDelay'
   */
  0.0F,

  /* Computed Parameter: FreqLimit0_UpperSat
   * Referenced by: '<S15>/FreqLimit0'
   */
  100000U,

  /* Computed Parameter: FreqLimit0_LowerSat
   * Referenced by: '<S15>/FreqLimit0'
   */
  10000U,

  /* Computed Parameter: FreqLimit1_UpperSat
   * Referenced by: '<S15>/FreqLimit1'
   */
  100000U,

  /* Computed Parameter: FreqLimit1_LowerSat
   * Referenced by: '<S15>/FreqLimit1'
   */
  10000U,

  /* Computed Parameter: FreqLimit2_UpperSat
   * Referenced by: '<S15>/FreqLimit2'
   */
  100000U,

  /* Computed Parameter: FreqLimit2_LowerSat
   * Referenced by: '<S15>/FreqLimit2'
   */
  10000U,

  /* Computed Parameter: Constant_Value
   * Referenced by: '<S9>/Constant'
   */
  0U,

  /* Computed Parameter: FixPtConstant_Value
   * Referenced by: '<S8>/FixPt Constant'
   */
  1U,

  /* Computed Parameter: Output_InitialCondition
   * Referenced by: '<S7>/Output'
   */
  0U,

  /* Computed Parameter: Constant_Value_j
   * Referenced by: '<S14>/Constant'
   */
  0U,

  /* Computed Parameter: Output_InitialCondition_g
   * Referenced by: '<S12>/Output'
   */
  0U,

  /* Computed Parameter: FixPtConstant_Value_c
   * Referenced by: '<S13>/FixPt Constant'
   */
  1U
};
