/*
 *  rtmodel.c:
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HumanTrampolineTLC".
 *
 * Model version              : 1.4
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 14:19:10 2026
 *
 * Target selection: devkit_MPC5744P_tlc.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "rtmodel.h"

/* Use this function only if you need to maintain compatibility with an existing static main program. */
void HumanTrampolineTLC_step(int_T tid)
{
  switch (tid) {
   case 0 :
    HumanTrampolineTLC_step0();
    break;

   case 1 :
    HumanTrampolineTLC_step1();
    break;

   case 2 :
    HumanTrampolineTLC_step2();
    break;

   default :
    /* do nothing */
    break;
  }
}
