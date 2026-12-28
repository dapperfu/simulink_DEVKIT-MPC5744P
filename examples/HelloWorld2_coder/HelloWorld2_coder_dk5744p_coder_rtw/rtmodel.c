/*
 *  rtmodel.c:
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HelloWorld2_coder".
 *
 * Model version              : 2.8
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sun Dec 27 20:48:57 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "rtmodel.h"

/* Use this function only if you need to maintain compatibility with an existing static main program. */
void HelloWorld2_coder_step(int_T tid)
{
  switch (tid) {
   case 0 :
    HelloWorld2_coder_step0();
    break;

   case 1 :
    HelloWorld2_coder_step1();
    break;

   default :
    /* do nothing */
    break;
  }
}
