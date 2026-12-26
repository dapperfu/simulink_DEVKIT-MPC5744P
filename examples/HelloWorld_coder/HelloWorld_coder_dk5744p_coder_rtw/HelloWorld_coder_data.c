/*
 * HelloWorld_coder_data.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld_coder".
 *
 * Model version              : 18.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:52:33 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HelloWorld_coder.h"

/* Block parameters (default storage) */
P_HelloWorld_coder_T HelloWorld_coder_P = {
  /* Mask Parameter: Counter_uplimit
   * Referenced by: '<S9>/FixPt Switch'
   */
  65535U,

  /* Mask Parameter: PwmCount_uplimit
   * Referenced by: '<S15>/FixPt Switch'
   */
  9U,

  /* Mask Parameter: Counter_uplimit_c
   * Referenced by: '<S12>/FixPt Switch'
   */
  255U,

  /* Expression: 10/4096
   * Referenced by: '<S5>/Scale'
   */
  0.00244140625,

  /* Computed Parameter: Constant_Value
   * Referenced by: '<S9>/Constant'
   */
  0U,

  /* Computed Parameter: Output_InitialCondition
   * Referenced by: '<S7>/Output'
   */
  0U,

  /* Computed Parameter: FixPtConstant_Value
   * Referenced by: '<S8>/FixPt Constant'
   */
  1U,

  /* Expression: false
   * Referenced by: '<S1>/State'
   */
  false,

  /* Expression: false
   * Referenced by: '<S6>/State'
   */
  false,

  /* Computed Parameter: Constant_Value_d
   * Referenced by: '<S12>/Constant'
   */
  0U,

  /* Computed Parameter: Constant_Value_e
   * Referenced by: '<S15>/Constant'
   */
  0U,

  /* Computed Parameter: Output_InitialCondition_c
   * Referenced by: '<S13>/Output'
   */
  0U,

  /* Computed Parameter: greenDuty_InitialCondition
   * Referenced by:
   */
  0U,

  /* Computed Parameter: FixPtConstant_Value_i
   * Referenced by: '<S14>/FixPt Constant'
   */
  1U,

  /* Computed Parameter: Bit1_Gain
   * Referenced by: '<S2>/Bit1'
   */
  2U,

  /* Expression: zeros(7,1,'uint8')
   * Referenced by: '<S2>/Pad'
   */
  { 0U, 0U, 0U, 0U, 0U, 0U, 0U },

  /* Expression: zeros(6,1,'uint8')
   * Referenced by: '<S3>/Pad'
   */
  { 0U, 0U, 0U, 0U, 0U, 0U },

  /* Expression: zeros(6,1,'uint8')
   * Referenced by: '<S5>/Pad'
   */
  { 0U, 0U, 0U, 0U, 0U, 0U },

  /* Computed Parameter: Output_InitialCondition_o
   * Referenced by: '<S10>/Output'
   */
  0U,

  /* Expression: zeros(7,1,'uint8')
   * Referenced by: '<S4>/Pad'
   */
  { 0U, 0U, 0U, 0U, 0U, 0U, 0U },

  /* Computed Parameter: FixPtConstant_Value_p
   * Referenced by: '<S11>/FixPt Constant'
   */
  1U
};
