/*
 * XCPTest_data.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "XCPTest".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 01:28:32 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "XCPTest.h"

/* Block parameters (default storage) */
P_XCPTest_T XCPTest_P = {
  /* Mask Parameter: Counter_uplimit
   * Referenced by: '<S9>/FixPt Switch'
   */
  255U,

  /* Computed Parameter: DutyLimit0_UpperSat
   * Referenced by: '<S10>/DutyLimit0'
   */
  1.0F,

  /* Computed Parameter: DutyLimit0_LowerSat
   * Referenced by: '<S10>/DutyLimit0'
   */
  0.0F,

  /* Computed Parameter: DutyLimit1_UpperSat
   * Referenced by: '<S10>/DutyLimit1'
   */
  1.0F,

  /* Computed Parameter: DutyLimit1_LowerSat
   * Referenced by: '<S10>/DutyLimit1'
   */
  0.0F,

  /* Computed Parameter: DutyLimit2_UpperSat
   * Referenced by: '<S10>/DutyLimit2'
   */
  1.0F,

  /* Computed Parameter: DutyLimit2_LowerSat
   * Referenced by: '<S10>/DutyLimit2'
   */
  0.0F,

  /* Expression: single(0)
   * Referenced by: '<S11>/PhaseDelay'
   */
  0.0F,

  /* Computed Parameter: FreqLimit0_UpperSat
   * Referenced by: '<S10>/FreqLimit0'
   */
  100000U,

  /* Computed Parameter: FreqLimit0_LowerSat
   * Referenced by: '<S10>/FreqLimit0'
   */
  10000U,

  /* Computed Parameter: FreqLimit1_UpperSat
   * Referenced by: '<S10>/FreqLimit1'
   */
  100000U,

  /* Computed Parameter: FreqLimit1_LowerSat
   * Referenced by: '<S10>/FreqLimit1'
   */
  10000U,

  /* Computed Parameter: FreqLimit2_UpperSat
   * Referenced by: '<S10>/FreqLimit2'
   */
  100000U,

  /* Computed Parameter: FreqLimit2_LowerSat
   * Referenced by: '<S10>/FreqLimit2'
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
  0U
};
