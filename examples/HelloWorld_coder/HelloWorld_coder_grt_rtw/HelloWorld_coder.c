/*
 * HelloWorld_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 00:29:42 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HelloWorld_coder.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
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
B_HelloWorld_coder_T HelloWorld_coder_B;

/* Block states (default storage) */
DW_HelloWorld_coder_T HelloWorld_coder_DW;

/* Real-time model */
static RT_MODEL_HelloWorld_coder_T HelloWorld_coder_M_;
RT_MODEL_HelloWorld_coder_T *const HelloWorld_coder_M = &HelloWorld_coder_M_;

/* Model step function for TID0 */
void HelloWorld_coder_step0(void)      /* Sample time: [0.001s, 0.0s] */
{
  uint8_T c_status;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.001s, 0.0s] to Sample time: [0.01s, 0.0s]  */
  (HelloWorld_coder_M->Timing.RateInteraction.TID0_1)++;
  if ((HelloWorld_coder_M->Timing.RateInteraction.TID0_1) > 9) {
    HelloWorld_coder_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* RateTransition generated from: '<S5>/Compare' */
  if (HelloWorld_coder_M->Timing.RateInteraction.TID0_1 == 1) {
    /* RateTransition generated from: '<S5>/Compare' */
    HelloWorld_coder_B.greenDuty = HelloWorld_coder_DW.greenDuty_Buffer0;
  }

  /* End of RateTransition generated from: '<S5>/Compare' */

  /* MATLABSystem: '<S5>/Green' incorporates:
   *  RelationalOperator: '<S5>/Compare'
   *  UnitDelay: '<S13>/Output'
   */
  dk_blk_rgb_led_step(1, (uint8_T)(HelloWorld_coder_DW.Output_DSTATE_c <
    HelloWorld_coder_B.greenDuty), &c_status);

  /* Sum: '<S14>/FixPt Sum1' incorporates:
   *  Constant: '<S14>/FixPt Constant'
   *  UnitDelay: '<S13>/Output'
   */
  c_status = (uint8_T)(HelloWorld_coder_DW.Output_DSTATE_c +
                       HelloWorld_coder_P.FixPtConstant_Value_i);

  /* Switch: '<S15>/FixPt Switch' */
  if (c_status > HelloWorld_coder_P.PwmCount_uplimit) {
    /* Update for UnitDelay: '<S13>/Output' incorporates:
     *  Constant: '<S15>/Constant'
     */
    HelloWorld_coder_DW.Output_DSTATE_c = HelloWorld_coder_P.Constant_Value_e;
  } else {
    /* Update for UnitDelay: '<S13>/Output' */
    HelloWorld_coder_DW.Output_DSTATE_c = c_status;
  }

  /* End of Switch: '<S15>/FixPt Switch' */
}

/* Model step function for TID1 */
void HelloWorld_coder_step1(void)      /* Sample time: [0.01s, 0.0s] */
{
  real_T tmp;
  int32_T i;
  uint8_T rtb_Payload[8];
  uint8_T c_status;

  /* MATLABSystem: '<S5>/Pot' */
  dk_blk_potentiometer_step(&HelloWorld_coder_B.potRaw, &c_status);

  /* DataTypeConversion: '<S5>/HiByte' incorporates:
   *  ArithShift: '<S5>/Hi'
   *  MATLABSystem: '<S5>/Pot'
   */
  rtb_Payload[0] = (uint8_T)(HelloWorld_coder_B.potRaw >> 8);

  /* DataTypeConversion: '<S5>/LoByte' */
  rtb_Payload[1] = (uint8_T)HelloWorld_coder_B.potRaw;

  /* Constant: '<S5>/Pad' */
  for (i = 0; i < 6; i++) {
    /* Constant: '<S5>/Pad' */
    rtb_Payload[i + 2] = HelloWorld_coder_P.Pad_Value[i];
  }

  /* End of Constant: '<S5>/Pad' */

  /* MATLABSystem: '<S5>/CanTx' */
  dk_blk_can_transmit_step(0, 500000U, 464U, 0, 2, &rtb_Payload[0], &c_status);

  /* DataTypeConversion: '<S5>/Duty' incorporates:
   *  DataTypeConversion: '<S5>/ToDouble'
   *  Gain: '<S5>/Scale'
   */
  tmp = HelloWorld_coder_P.Scale_Gain * (real_T)HelloWorld_coder_B.potRaw;
  if (tmp < 256.0) {
    if (tmp >= 0.0) {
      /* DataTypeConversion: '<S5>/Duty' */
      HelloWorld_coder_B.greenDuty_p = (uint8_T)tmp;
    } else {
      /* DataTypeConversion: '<S5>/Duty' */
      HelloWorld_coder_B.greenDuty_p = 0U;
    }
  } else {
    /* DataTypeConversion: '<S5>/Duty' */
    HelloWorld_coder_B.greenDuty_p = MAX_uint8_T;
  }

  /* End of DataTypeConversion: '<S5>/Duty' */

  /* RateTransition generated from: '<S5>/Compare' */
  HelloWorld_coder_DW.greenDuty_Buffer0 = HelloWorld_coder_B.greenDuty_p;
}

/* Model step function for TID2 */
void HelloWorld_coder_step2(void)      /* Sample time: [0.05s, 0.0s] */
{
  int32_T i;
  uint16_T rtb_FixPtSum1;
  uint8_T rtb_Payload[8];
  uint8_T c_pressed;
  uint8_T c_status;

  /* MATLABSystem: '<S2>/SW2' */
  dk_blk_user_switch_step(1, &c_pressed, &c_status);

  /* DataTypeConversion: '<S2>/SW2Bool' incorporates:
   *  MATLABSystem: '<S2>/SW2'
   * */
  HelloWorld_coder_B.sw2Pressed = (c_pressed != 0);

  /* MATLABSystem: '<S2>/SW1' */
  dk_blk_user_switch_step(0, &c_pressed, &c_status);

  /* DataTypeConversion: '<S2>/SW1Bool' incorporates:
   *  MATLABSystem: '<S2>/SW1'
   * */
  HelloWorld_coder_B.sw1Pressed = (c_pressed != 0);

  /* Sum: '<S2>/Pack' incorporates:
   *  DataTypeConversion: '<S2>/SW1U8'
   *  DataTypeConversion: '<S2>/SW2U8'
   *  Gain: '<S2>/Bit1'
   */
  HelloWorld_coder_B.buttonsPacked = (uint8_T)((uint32_T)
    HelloWorld_coder_P.Bit1_Gain * HelloWorld_coder_B.sw2Pressed +
    HelloWorld_coder_B.sw1Pressed);

  /* DataTypeConversion: '<S2>/Byte' */
  rtb_Payload[0] = HelloWorld_coder_B.buttonsPacked;

  /* Constant: '<S2>/Pad' */
  for (i = 0; i < 7; i++) {
    /* Constant: '<S2>/Pad' */
    rtb_Payload[i + 1] = HelloWorld_coder_P.Pad_Value_m[i];
  }

  /* End of Constant: '<S2>/Pad' */

  /* MATLABSystem: '<S2>/CanTx' */
  dk_blk_can_transmit_step(0, 500000U, 467U, 0, 1, &rtb_Payload[0], &c_status);

  /* UnitDelay: '<S7>/Output' */
  HelloWorld_coder_B.counter50 = HelloWorld_coder_DW.Output_DSTATE;

  /* DataTypeConversion: '<S3>/HiByte' incorporates:
   *  ArithShift: '<S3>/Hi'
   *  UnitDelay: '<S7>/Output'
   */
  rtb_Payload[0] = (uint8_T)(HelloWorld_coder_B.counter50 >> 8);

  /* DataTypeConversion: '<S3>/LoByte' */
  rtb_Payload[1] = (uint8_T)HelloWorld_coder_B.counter50;

  /* Constant: '<S3>/Pad' */
  for (i = 0; i < 6; i++) {
    /* Constant: '<S3>/Pad' */
    rtb_Payload[i + 2] = HelloWorld_coder_P.Pad_Value_mj[i];
  }

  /* End of Constant: '<S3>/Pad' */

  /* MATLABSystem: '<S3>/CanTx' */
  dk_blk_can_transmit_step(0, 500000U, 466U, 0, 2, &rtb_Payload[0], &c_status);

  /* Sum: '<S8>/FixPt Sum1' incorporates:
   *  Constant: '<S8>/FixPt Constant'
   */
  rtb_FixPtSum1 = (uint16_T)(HelloWorld_coder_B.counter50 +
    HelloWorld_coder_P.FixPtConstant_Value);

  /* Switch: '<S9>/FixPt Switch' */
  if (rtb_FixPtSum1 > HelloWorld_coder_P.Counter_uplimit) {
    /* Update for UnitDelay: '<S7>/Output' incorporates:
     *  Constant: '<S9>/Constant'
     */
    HelloWorld_coder_DW.Output_DSTATE = HelloWorld_coder_P.Constant_Value;
  } else {
    /* Update for UnitDelay: '<S7>/Output' */
    HelloWorld_coder_DW.Output_DSTATE = rtb_FixPtSum1;
  }

  /* End of Switch: '<S9>/FixPt Switch' */
}

/* Model step function for TID3 */
void HelloWorld_coder_step3(void)      /* Sample time: [0.25s, 0.0s] */
{
  uint8_T c_status;
  boolean_T rtb_Toggle;

  /* Logic: '<S1>/Toggle' incorporates:
   *  UnitDelay: '<S1>/State'
   */
  rtb_Toggle = !HelloWorld_coder_DW.State_DSTATE;

  /* MATLABSystem: '<S1>/LED' incorporates:
   *  Constant: '<S1>/Enable'
   *  Logic: '<S1>/Gate'
   */
  dk_blk_rgb_led_step(2, (uint8_T)(rtb_Toggle && BlueEnable), &c_status);

  /* Update for UnitDelay: '<S1>/State' */
  HelloWorld_coder_DW.State_DSTATE = rtb_Toggle;
}

/* Model step function for TID4 */
void HelloWorld_coder_step4(void)      /* Sample time: [0.5s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_Payload[8];
  uint8_T c_status;
  uint8_T rtb_FixPtSum1;
  boolean_T rtb_Toggle;

  /* UnitDelay: '<S10>/Output' */
  HelloWorld_coder_B.counter500 = HelloWorld_coder_DW.Output_DSTATE_cc;

  /* DataTypeConversion: '<S4>/Byte' */
  rtb_Payload[0] = HelloWorld_coder_B.counter500;

  /* Constant: '<S4>/Pad' */
  for (i = 0; i < 7; i++) {
    /* Constant: '<S4>/Pad' */
    rtb_Payload[i + 1] = HelloWorld_coder_P.Pad_Value_b[i];
  }

  /* End of Constant: '<S4>/Pad' */

  /* MATLABSystem: '<S4>/CanTx' */
  dk_blk_can_transmit_step(0, 500000U, 465U, 0, 1, &rtb_Payload[0], &c_status);

  /* Sum: '<S11>/FixPt Sum1' incorporates:
   *  Constant: '<S11>/FixPt Constant'
   */
  rtb_FixPtSum1 = (uint8_T)(HelloWorld_coder_B.counter500 +
    HelloWorld_coder_P.FixPtConstant_Value_p);

  /* Logic: '<S6>/Toggle' incorporates:
   *  UnitDelay: '<S6>/State'
   */
  rtb_Toggle = !HelloWorld_coder_DW.State_DSTATE_d;

  /* MATLABSystem: '<S6>/LED' incorporates:
   *  Constant: '<S6>/Enable'
   *  Logic: '<S6>/Gate'
   */
  dk_blk_rgb_led_step(0, (uint8_T)(rtb_Toggle && RedEnable), &c_status);

  /* Switch: '<S12>/FixPt Switch' */
  if (rtb_FixPtSum1 > HelloWorld_coder_P.Counter_uplimit_c) {
    /* Update for UnitDelay: '<S10>/Output' incorporates:
     *  Constant: '<S12>/Constant'
     */
    HelloWorld_coder_DW.Output_DSTATE_cc = HelloWorld_coder_P.Constant_Value_d;
  } else {
    /* Update for UnitDelay: '<S10>/Output' */
    HelloWorld_coder_DW.Output_DSTATE_cc = rtb_FixPtSum1;
  }

  /* End of Switch: '<S12>/FixPt Switch' */

  /* Update for UnitDelay: '<S6>/State' */
  HelloWorld_coder_DW.State_DSTATE_d = rtb_Toggle;
}

/* Model initialize function */
void HelloWorld_coder_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HelloWorld_coder_M, 0,
                sizeof(RT_MODEL_HelloWorld_coder_T));

  /* Set task counter limit used by the static main program */
  (HelloWorld_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HelloWorld_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (HelloWorld_coder_M)->Timing.TaskCounters.cLimit[2] = 50;
  (HelloWorld_coder_M)->Timing.TaskCounters.cLimit[3] = 250;
  (HelloWorld_coder_M)->Timing.TaskCounters.cLimit[4] = 500;

  /* block I/O */
  (void) memset(((void *) &HelloWorld_coder_B), 0,
                sizeof(B_HelloWorld_coder_T));

  /* states (dwork) */
  (void) memset((void *)&HelloWorld_coder_DW, 0,
                sizeof(DW_HelloWorld_coder_T));

  /* Start for RateTransition generated from: '<S5>/Compare' */
  HelloWorld_coder_B.greenDuty = HelloWorld_coder_P.greenDuty_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S13>/Output' */
  HelloWorld_coder_DW.Output_DSTATE_c =
    HelloWorld_coder_P.Output_InitialCondition_c;

  /* InitializeConditions for RateTransition generated from: '<S5>/Compare' */
  HelloWorld_coder_DW.greenDuty_Buffer0 =
    HelloWorld_coder_P.greenDuty_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S7>/Output' */
  HelloWorld_coder_DW.Output_DSTATE = HelloWorld_coder_P.Output_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S1>/State' */
  HelloWorld_coder_DW.State_DSTATE = HelloWorld_coder_P.State_InitialCondition;

  /* InitializeConditions for UnitDelay: '<S10>/Output' */
  HelloWorld_coder_DW.Output_DSTATE_cc =
    HelloWorld_coder_P.Output_InitialCondition_o;

  /* InitializeConditions for UnitDelay: '<S6>/State' */
  HelloWorld_coder_DW.State_DSTATE_d =
    HelloWorld_coder_P.State_InitialCondition_i;

  /* Start for MATLABSystem: '<S5>/Green' */
  HelloWorld_coder_DW.obj_c.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_c = true;
  HelloWorld_coder_DW.obj_c.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_c.InitStatus = dk_blk_rgb_led_init(1);
  HelloWorld_coder_DW.obj_c.isSetupComplete = true;

  /* Start for MATLABSystem: '<S5>/Pot' */
  HelloWorld_coder_DW.obj_h.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_d = true;
  HelloWorld_coder_DW.obj_h.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_h.InitStatus = dk_blk_potentiometer_init();
  HelloWorld_coder_DW.obj_h.isSetupComplete = true;

  /* Start for MATLABSystem: '<S5>/CanTx' */
  HelloWorld_coder_DW.obj_b.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_l = true;
  HelloWorld_coder_DW.obj_b.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_b.InitStatus = dk_blk_can_transmit_init(0, 500000U,
    464U, 0, 2);
  HelloWorld_coder_DW.obj_b.isSetupComplete = true;

  /* Start for MATLABSystem: '<S2>/SW2' */
  HelloWorld_coder_DW.obj_n.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_a = true;
  HelloWorld_coder_DW.obj_n.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_n.InitStatus = dk_blk_user_switch_init(1);
  HelloWorld_coder_DW.obj_n.isSetupComplete = true;

  /* Start for MATLABSystem: '<S2>/SW1' */
  HelloWorld_coder_DW.obj_lo.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_b = true;
  HelloWorld_coder_DW.obj_lo.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_lo.InitStatus = dk_blk_user_switch_init(0);
  HelloWorld_coder_DW.obj_lo.isSetupComplete = true;

  /* Start for MATLABSystem: '<S2>/CanTx' */
  HelloWorld_coder_DW.obj_ep.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_m = true;
  HelloWorld_coder_DW.obj_ep.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_ep.InitStatus = dk_blk_can_transmit_init(0, 500000U,
    467U, 0, 1);
  HelloWorld_coder_DW.obj_ep.isSetupComplete = true;

  /* Start for MATLABSystem: '<S3>/CanTx' */
  HelloWorld_coder_DW.obj_f.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_p = true;
  HelloWorld_coder_DW.obj_f.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_f.InitStatus = dk_blk_can_transmit_init(0, 500000U,
    466U, 0, 2);
  HelloWorld_coder_DW.obj_f.isSetupComplete = true;

  /* Start for MATLABSystem: '<S1>/LED' */
  HelloWorld_coder_DW.obj_l.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_f = true;
  HelloWorld_coder_DW.obj_l.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_l.InitStatus = dk_blk_rgb_led_init(2);
  HelloWorld_coder_DW.obj_l.isSetupComplete = true;

  /* Start for MATLABSystem: '<S4>/CanTx' */
  HelloWorld_coder_DW.obj_e.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty_e = true;
  HelloWorld_coder_DW.obj_e.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj_e.InitStatus = dk_blk_can_transmit_init(0, 500000U,
    465U, 0, 1);
  HelloWorld_coder_DW.obj_e.isSetupComplete = true;

  /* Start for MATLABSystem: '<S6>/LED' */
  HelloWorld_coder_DW.obj.matlabCodegenIsDeleted = false;
  HelloWorld_coder_DW.objisempty = true;
  HelloWorld_coder_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HelloWorld_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
  HelloWorld_coder_DW.obj.isSetupComplete = true;
}

/* Model terminate function */
void HelloWorld_coder_terminate(void)
{
  /* Terminate for MATLABSystem: '<S5>/Green' */
  if (!HelloWorld_coder_DW.obj_c.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_c.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_c.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_c.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Green' */

  /* Terminate for MATLABSystem: '<S5>/Pot' */
  if (!HelloWorld_coder_DW.obj_h.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_h.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Pot' */

  /* Terminate for MATLABSystem: '<S5>/CanTx' */
  if (!HelloWorld_coder_DW.obj_b.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_b.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_b.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/CanTx' */

  /* Terminate for MATLABSystem: '<S2>/SW2' */
  if (!HelloWorld_coder_DW.obj_n.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_n.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_n.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/SW2' */

  /* Terminate for MATLABSystem: '<S2>/SW1' */
  if (!HelloWorld_coder_DW.obj_lo.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_lo.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_lo.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_lo.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/SW1' */

  /* Terminate for MATLABSystem: '<S2>/CanTx' */
  if (!HelloWorld_coder_DW.obj_ep.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_ep.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_ep.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_ep.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/CanTx' */

  /* Terminate for MATLABSystem: '<S3>/CanTx' */
  if (!HelloWorld_coder_DW.obj_f.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_f.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_f.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_f.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CanTx' */

  /* Terminate for MATLABSystem: '<S1>/LED' */
  if (!HelloWorld_coder_DW.obj_l.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_l.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/LED' */

  /* Terminate for MATLABSystem: '<S4>/CanTx' */
  if (!HelloWorld_coder_DW.obj_e.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj_e.isInitialized == 1) &&
        HelloWorld_coder_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/CanTx' */

  /* Terminate for MATLABSystem: '<S6>/LED' */
  if (!HelloWorld_coder_DW.obj.matlabCodegenIsDeleted) {
    HelloWorld_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((HelloWorld_coder_DW.obj.isInitialized == 1) &&
        HelloWorld_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/LED' */
}
