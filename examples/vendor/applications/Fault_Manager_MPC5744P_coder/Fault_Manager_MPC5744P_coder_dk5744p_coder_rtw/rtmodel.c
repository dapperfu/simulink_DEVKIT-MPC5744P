/*
 *  rtmodel.c:
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Fault_Manager_MPC5744P_coder".
 *
 * Model version              : 2.4
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Sat Dec 26 01:53:53 2026
 *
 * Target selection: devkit_MPC5744P_coder.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "rtmodel.h"

/* Use this function only if you need to maintain compatibility with an existing static main program. */
void Fault_Manager_MPC5744P_coder_step(int_T tid)
{
  switch (tid) {
   case 0 :
    Fault_Manager_MPC5744P_coder_step0();
    break;

   case 1 :
    Fault_Manager_MPC5744P_coder_step1();
    break;

   case 2 :
    Fault_Manager_MPC5744P_coder_step2();
    break;

   default :
    /* do nothing */
    break;
  }
}
