/*
 * LED_Blink_XCP_MPC5744P_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "LED_Blink_XCP_MPC5744P_coder".
 *
 * Model version              : 2.3
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:55:06 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "LED_Blink_XCP_MPC5744P_coder.h"
#include "xcp.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "rtwtypes.h"
#include <math.h>
#include <string.h>

/* Exported block signals */
uint16_T XCP_MEAS(potentiometer, "xcp");                /* '<S2>/Raw' */
boolean_T XCP_MEAS(button1, "xcp");                     /* '<S2>/Debounce' */
boolean_T XCP_MEAS(button2, "xcp");                     /* '<S2>/Debounce' */
boolean_T XCP_MEAS(blue_led, "xcp");                    /* '<S1>/Blink' */
boolean_T XCP_MEAS(green_led, "xcp");                   /* '<S1>/Blink' */
boolean_T XCP_MEAS(red_led, "xcp");                     /* '<S1>/Blink' */

/* Exported block parameters */
extern __typeof__(blue_rate) XCP_CAL(blue_rate);
uint32_T blue_rate = 1000U;            /* Variable: blue_rate
                                        * Referenced by: '<S1>/blue_rate'
                                        */
extern __typeof__(green_rate) XCP_CAL(green_rate);
uint32_T green_rate = 500U;            /* Variable: green_rate
                                        * Referenced by: '<S1>/green_rate'
                                        */
extern __typeof__(red_rate) XCP_CAL(red_rate);
uint32_T red_rate = 250U;              /* Variable: red_rate
                                        * Referenced by: '<S1>/red_rate'
                                        */
extern __typeof__(blue_enabled) XCP_CAL(blue_enabled);
boolean_T blue_enabled = true;         /* Variable: blue_enabled
                                        * Referenced by: '<S1>/blue_enabled'
                                        */
extern __typeof__(green_enabled) XCP_CAL(green_enabled);
boolean_T green_enabled = true;        /* Variable: green_enabled
                                        * Referenced by: '<S1>/green_enabled'
                                        */
extern __typeof__(red_enabled) XCP_CAL(red_enabled);
boolean_T red_enabled = true;          /* Variable: red_enabled
                                        * Referenced by: '<S1>/red_enabled'
                                        */

/* Block states (default storage) */
DW_LED_Blink_XCP_MPC5744P_cod_T LED_Blink_XCP_MPC5744P_coder_DW;

/* Real-time model */
static RT_MODEL_LED_Blink_XCP_MPC574_T LED_Blink_XCP_MPC5744P_coder_M_;
RT_MODEL_LED_Blink_XCP_MPC574_T *const LED_Blink_XCP_MPC5744P_coder_M =
  &LED_Blink_XCP_MPC5744P_coder_M_;

/* Model step function for TID0 */
void LED_Blink_XCP_MPC5744P_coder_step0(void) /* Sample time: [0.001s, 0.0s] */
{
  real_T b_r;
  uint32_T r;
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Blink task 1 ms' */
  /* MATLAB Function: '<S1>/Blink' incorporates:
   *  Constant: '<S1>/blue_enabled'
   *  Constant: '<S1>/blue_rate'
   *  Constant: '<S1>/green_enabled'
   *  Constant: '<S1>/green_rate'
   *  Constant: '<S1>/red_enabled'
   *  Constant: '<S1>/red_rate'
   *  SignalConversion generated from: '<S3>/ SFunction '
   */
  r = blue_rate;
  if (blue_rate == 0U) {
    r = 1U;
  }

  if (!blue_enabled) {
    LED_Blink_XCP_MPC5744P_coder_DW.color[0] = false;
    b_r = fmod((real_T)LED_Blink_XCP_MPC5744P_coder_DW.now - (real_T)r,
               4.294967296E+9);
    if (b_r == 0.0) {
      b_r = 0.0;
    } else if (b_r < 0.0) {
      b_r += 4.294967296E+9;
    }

    LED_Blink_XCP_MPC5744P_coder_DW.changed[0] = (uint32_T)b_r;
  } else {
    b_r = fmod((real_T)LED_Blink_XCP_MPC5744P_coder_DW.now - (real_T)
               LED_Blink_XCP_MPC5744P_coder_DW.changed[0], 4.294967296E+9);
    if (b_r == 0.0) {
      b_r = 0.0;
    } else if (b_r < 0.0) {
      b_r += 4.294967296E+9;
    }

    if ((uint32_T)b_r >= r) {
      LED_Blink_XCP_MPC5744P_coder_DW.color[0] =
        !LED_Blink_XCP_MPC5744P_coder_DW.color[0];
      LED_Blink_XCP_MPC5744P_coder_DW.changed[0] =
        LED_Blink_XCP_MPC5744P_coder_DW.now;
    }
  }

  r = green_rate;
  if (green_rate == 0U) {
    r = 1U;
  }

  if (!green_enabled) {
    LED_Blink_XCP_MPC5744P_coder_DW.color[1] = false;
    b_r = fmod((real_T)LED_Blink_XCP_MPC5744P_coder_DW.now - (real_T)r,
               4.294967296E+9);
    if (b_r == 0.0) {
      b_r = 0.0;
    } else if (b_r < 0.0) {
      b_r += 4.294967296E+9;
    }

    LED_Blink_XCP_MPC5744P_coder_DW.changed[1] = (uint32_T)b_r;
  } else {
    b_r = fmod((real_T)LED_Blink_XCP_MPC5744P_coder_DW.now - (real_T)
               LED_Blink_XCP_MPC5744P_coder_DW.changed[1], 4.294967296E+9);
    if (b_r == 0.0) {
      b_r = 0.0;
    } else if (b_r < 0.0) {
      b_r += 4.294967296E+9;
    }

    if ((uint32_T)b_r >= r) {
      LED_Blink_XCP_MPC5744P_coder_DW.color[1] =
        !LED_Blink_XCP_MPC5744P_coder_DW.color[1];
      LED_Blink_XCP_MPC5744P_coder_DW.changed[1] =
        LED_Blink_XCP_MPC5744P_coder_DW.now;
    }
  }

  r = red_rate;
  if (red_rate == 0U) {
    r = 1U;
  }

  if (!red_enabled) {
    LED_Blink_XCP_MPC5744P_coder_DW.color[2] = false;
    b_r = fmod((real_T)LED_Blink_XCP_MPC5744P_coder_DW.now - (real_T)r,
               4.294967296E+9);
    if (b_r == 0.0) {
      b_r = 0.0;
    } else if (b_r < 0.0) {
      b_r += 4.294967296E+9;
    }

    LED_Blink_XCP_MPC5744P_coder_DW.changed[2] = (uint32_T)b_r;
  } else {
    b_r = fmod((real_T)LED_Blink_XCP_MPC5744P_coder_DW.now - (real_T)
               LED_Blink_XCP_MPC5744P_coder_DW.changed[2], 4.294967296E+9);
    if (b_r == 0.0) {
      b_r = 0.0;
    } else if (b_r < 0.0) {
      b_r += 4.294967296E+9;
    }

    if ((uint32_T)b_r >= r) {
      LED_Blink_XCP_MPC5744P_coder_DW.color[2] =
        !LED_Blink_XCP_MPC5744P_coder_DW.color[2];
      LED_Blink_XCP_MPC5744P_coder_DW.changed[2] =
        LED_Blink_XCP_MPC5744P_coder_DW.now;
    }
  }

  blue_led = LED_Blink_XCP_MPC5744P_coder_DW.color[0];
  green_led = LED_Blink_XCP_MPC5744P_coder_DW.color[1];
  red_led = LED_Blink_XCP_MPC5744P_coder_DW.color[2];
  b_r = fmod((real_T)LED_Blink_XCP_MPC5744P_coder_DW.now + 1.0, 4.294967296E+9);
  if (b_r < 4.294967296E+9) {
    LED_Blink_XCP_MPC5744P_coder_DW.now = (uint32_T)b_r;
  } else {
    LED_Blink_XCP_MPC5744P_coder_DW.now = MAX_uint32_T;
  }

  /* End of MATLAB Function: '<S1>/Blink' */

  /* MATLABSystem: '<S1>/Blue' */
  dk_blk_rgb_led_step(2, (uint8_T)blue_led, &c_status);

  /* MATLABSystem: '<S1>/Green' */
  dk_blk_rgb_led_step(1, (uint8_T)green_led, &c_status);

  /* MATLABSystem: '<S1>/Red' */
  dk_blk_rgb_led_step(0, (uint8_T)red_led, &c_status);

  /* End of Outputs for SubSystem: '<Root>/Blink task 1 ms' */
}

/* Model step function for TID1 */
void LED_Blink_XCP_MPC5744P_coder_step1(void) /* Sample time: [0.01s, 0.0s] */
{
  int32_T i;
  uint32_T tmp;
  char_T b[14];
  uint8_T c_pressed;
  uint8_T c_pressed_0;
  uint8_T c_status;
  static const char_T b_0[14] = "LED_Blink_XCP";

  /* Outputs for Atomic SubSystem: '<Root>/XCP loop 10 ms' */
  /* MATLABSystem: '<S2>/SW1' */
  dk_blk_user_switch_step(0, &c_pressed, &c_status);

  /* MATLABSystem: '<S2>/SW2' */
  dk_blk_user_switch_step(1, &c_pressed_0, &c_status);

  /* MATLAB Function: '<S2>/Debounce' incorporates:
   *  MATLABSystem: '<S2>/SW1'
   *  MATLABSystem: '<S2>/SW2'
   * */
  if ((c_pressed != 0) == (int32_T)LED_Blink_XCP_MPC5744P_coder_DW.deb[0]) {
    LED_Blink_XCP_MPC5744P_coder_DW.differ[0] = 0U;
  } else {
    tmp = LED_Blink_XCP_MPC5744P_coder_DW.differ[0] + 1U;
    if (LED_Blink_XCP_MPC5744P_coder_DW.differ[0] + 1U > 255U) {
      tmp = 255U;
    }

    LED_Blink_XCP_MPC5744P_coder_DW.differ[0] = (uint8_T)tmp;
    if ((uint8_T)tmp >= 3) {
      LED_Blink_XCP_MPC5744P_coder_DW.deb[0] =
        !LED_Blink_XCP_MPC5744P_coder_DW.deb[0];
      LED_Blink_XCP_MPC5744P_coder_DW.differ[0] = 0U;
    }
  }

  if ((c_pressed_0 != 0) == (int32_T)LED_Blink_XCP_MPC5744P_coder_DW.deb[1]) {
    LED_Blink_XCP_MPC5744P_coder_DW.differ[1] = 0U;
  } else {
    tmp = LED_Blink_XCP_MPC5744P_coder_DW.differ[1] + 1U;
    if (LED_Blink_XCP_MPC5744P_coder_DW.differ[1] + 1U > 255U) {
      tmp = 255U;
    }

    LED_Blink_XCP_MPC5744P_coder_DW.differ[1] = (uint8_T)tmp;
    if ((uint8_T)tmp >= 3) {
      LED_Blink_XCP_MPC5744P_coder_DW.deb[1] =
        !LED_Blink_XCP_MPC5744P_coder_DW.deb[1];
      LED_Blink_XCP_MPC5744P_coder_DW.differ[1] = 0U;
    }
  }

  button1 = LED_Blink_XCP_MPC5744P_coder_DW.deb[0];
  button2 = LED_Blink_XCP_MPC5744P_coder_DW.deb[1];

  /* End of MATLAB Function: '<S2>/Debounce' */

  /* DataTypeConversion: '<S2>/Raw' incorporates:
   *  MATLABSystem: '<S2>/Pot'
   */
  dk_blk_potentiometer_step(&potentiometer, &c_status);

  /* End of Outputs for SubSystem: '<Root>/XCP loop 10 ms' */

  /* MATLABSystem: '<Root>/XcpCan' */
  for (i = 0; i < 14; i++) {
    b[i] = b_0[i];
  }

  dk_blk_xcp_can_step(0, 2016U, 2017U, 0, 8, 256, &b[0]);

  /* End of MATLABSystem: '<Root>/XcpCan' */
}

/* Model initialize function */
void LED_Blink_XCP_MPC5744P_coder_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (LED_Blink_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (LED_Blink_XCP_MPC5744P_coder_M)->Timing.TaskCounters.cLimit[1] = 10;

  /* initialize error status */
  rtmSetErrorStatus(LED_Blink_XCP_MPC5744P_coder_M, (NULL));

  /* block I/O */

  /* exported global signals */
  potentiometer = 0U;
  button1 = false;
  button2 = false;
  blue_led = false;
  green_led = false;
  red_led = false;

  /* states (dwork) */
  (void) memset((void *)&LED_Blink_XCP_MPC5744P_coder_DW, 0,
                sizeof(DW_LED_Blink_XCP_MPC5744P_cod_T));

  {
    int32_T i;
    char_T b[14];
    static const char_T b_0[14] = "LED_Blink_XCP";

    /* Start for Atomic SubSystem: '<Root>/Blink task 1 ms' */
    /* Start for MATLABSystem: '<S1>/Blue' */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted = false;
    LED_Blink_XCP_MPC5744P_coder_DW.objisempty_n = true;
    LED_Blink_XCP_MPC5744P_coder_DW.obj_k.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_k.InitStatus = dk_blk_rgb_led_init(2);
    LED_Blink_XCP_MPC5744P_coder_DW.obj_k.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Green' */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = false;
    LED_Blink_XCP_MPC5744P_coder_DW.objisempty_h = true;
    LED_Blink_XCP_MPC5744P_coder_DW.obj_e.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_e.InitStatus = dk_blk_rgb_led_init(1);
    LED_Blink_XCP_MPC5744P_coder_DW.obj_e.isSetupComplete = true;

    /* Start for MATLABSystem: '<S1>/Red' */
    LED_Blink_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = false;
    LED_Blink_XCP_MPC5744P_coder_DW.objisempty_b = true;
    LED_Blink_XCP_MPC5744P_coder_DW.obj.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    LED_Blink_XCP_MPC5744P_coder_DW.obj.InitStatus = dk_blk_rgb_led_init(0);
    LED_Blink_XCP_MPC5744P_coder_DW.obj.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/Blink task 1 ms' */

    /* Start for Atomic SubSystem: '<Root>/XCP loop 10 ms' */
    /* Start for MATLABSystem: '<S2>/SW1' */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = false;
    LED_Blink_XCP_MPC5744P_coder_DW.objisempty_e = true;
    LED_Blink_XCP_MPC5744P_coder_DW.obj_h.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_h.InitStatus = dk_blk_user_switch_init(0);
    LED_Blink_XCP_MPC5744P_coder_DW.obj_h.isSetupComplete = true;

    /* Start for MATLABSystem: '<S2>/SW2' */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted = false;
    LED_Blink_XCP_MPC5744P_coder_DW.objisempty_d = true;
    LED_Blink_XCP_MPC5744P_coder_DW.obj_l.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_l.InitStatus = dk_blk_user_switch_init(1);
    LED_Blink_XCP_MPC5744P_coder_DW.obj_l.isSetupComplete = true;

    /* Start for MATLABSystem: '<S2>/Pot' */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_c.matlabCodegenIsDeleted = false;
    LED_Blink_XCP_MPC5744P_coder_DW.objisempty_c = true;
    LED_Blink_XCP_MPC5744P_coder_DW.obj_c.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_c.InitStatus = dk_blk_potentiometer_init
      ();
    LED_Blink_XCP_MPC5744P_coder_DW.obj_c.isSetupComplete = true;

    /* End of Start for SubSystem: '<Root>/XCP loop 10 ms' */

    /* Start for MATLABSystem: '<Root>/XcpCan' */
    LED_Blink_XCP_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted = false;
    LED_Blink_XCP_MPC5744P_coder_DW.objisempty = true;
    LED_Blink_XCP_MPC5744P_coder_DW.obj_g.isInitialized = 1;

    /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
    for (i = 0; i < 14; i++) {
      b[i] = b_0[i];
    }

    dk_blk_xcp_can_init(0, 2016U, 2017U, 0, 8, 256, &b[0]);
    LED_Blink_XCP_MPC5744P_coder_DW.obj_g.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/XcpCan' */
  }

  /* SystemInitialize for Atomic SubSystem: '<Root>/Blink task 1 ms' */
  /* SystemInitialize for MATLAB Function: '<S1>/Blink' */
  LED_Blink_XCP_MPC5744P_coder_DW.now = 0U;
  LED_Blink_XCP_MPC5744P_coder_DW.changed[0] = 0U;
  LED_Blink_XCP_MPC5744P_coder_DW.color[0] = false;
  LED_Blink_XCP_MPC5744P_coder_DW.changed[1] = 0U;
  LED_Blink_XCP_MPC5744P_coder_DW.color[1] = false;
  LED_Blink_XCP_MPC5744P_coder_DW.changed[2] = 0U;
  LED_Blink_XCP_MPC5744P_coder_DW.color[2] = false;

  /* End of SystemInitialize for SubSystem: '<Root>/Blink task 1 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/XCP loop 10 ms' */
  /* SystemInitialize for MATLAB Function: '<S2>/Debounce' */
  LED_Blink_XCP_MPC5744P_coder_DW.deb[0] = false;
  LED_Blink_XCP_MPC5744P_coder_DW.differ[0] = 0U;
  LED_Blink_XCP_MPC5744P_coder_DW.deb[1] = false;
  LED_Blink_XCP_MPC5744P_coder_DW.differ[1] = 0U;

  /* End of SystemInitialize for SubSystem: '<Root>/XCP loop 10 ms' */
}

/* Model terminate function */
void LED_Blink_XCP_MPC5744P_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/Blink task 1 ms' */
  /* Terminate for MATLABSystem: '<S1>/Blue' */
  if (!LED_Blink_XCP_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted) {
    LED_Blink_XCP_MPC5744P_coder_DW.obj_k.matlabCodegenIsDeleted = true;
    if ((LED_Blink_XCP_MPC5744P_coder_DW.obj_k.isInitialized == 1) &&
        LED_Blink_XCP_MPC5744P_coder_DW.obj_k.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Blue' */

  /* Terminate for MATLABSystem: '<S1>/Green' */
  if (!LED_Blink_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted) {
    LED_Blink_XCP_MPC5744P_coder_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((LED_Blink_XCP_MPC5744P_coder_DW.obj_e.isInitialized == 1) &&
        LED_Blink_XCP_MPC5744P_coder_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Green' */

  /* Terminate for MATLABSystem: '<S1>/Red' */
  if (!LED_Blink_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted) {
    LED_Blink_XCP_MPC5744P_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((LED_Blink_XCP_MPC5744P_coder_DW.obj.isInitialized == 1) &&
        LED_Blink_XCP_MPC5744P_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Red' */
  /* End of Terminate for SubSystem: '<Root>/Blink task 1 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/XCP loop 10 ms' */
  /* Terminate for MATLABSystem: '<S2>/SW1' */
  if (!LED_Blink_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted) {
    LED_Blink_XCP_MPC5744P_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((LED_Blink_XCP_MPC5744P_coder_DW.obj_h.isInitialized == 1) &&
        LED_Blink_XCP_MPC5744P_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/SW1' */

  /* Terminate for MATLABSystem: '<S2>/SW2' */
  if (!LED_Blink_XCP_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted) {
    LED_Blink_XCP_MPC5744P_coder_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((LED_Blink_XCP_MPC5744P_coder_DW.obj_l.isInitialized == 1) &&
        LED_Blink_XCP_MPC5744P_coder_DW.obj_l.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/SW2' */

  /* Terminate for MATLABSystem: '<S2>/Pot' */
  if (!LED_Blink_XCP_MPC5744P_coder_DW.obj_c.matlabCodegenIsDeleted) {
    LED_Blink_XCP_MPC5744P_coder_DW.obj_c.matlabCodegenIsDeleted = true;
    if ((LED_Blink_XCP_MPC5744P_coder_DW.obj_c.isInitialized == 1) &&
        LED_Blink_XCP_MPC5744P_coder_DW.obj_c.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Pot' */
  /* End of Terminate for SubSystem: '<Root>/XCP loop 10 ms' */

  /* Terminate for MATLABSystem: '<Root>/XcpCan' */
  if (!LED_Blink_XCP_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted) {
    LED_Blink_XCP_MPC5744P_coder_DW.obj_g.matlabCodegenIsDeleted = true;
    if ((LED_Blink_XCP_MPC5744P_coder_DW.obj_g.isInitialized == 1) &&
        LED_Blink_XCP_MPC5744P_coder_DW.obj_g.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/XcpCan' */
}
