/*
 * dtc_Sm95JTSs.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Fault_Manager_MPC5744P_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Thu Dec 24 00:39:52 2026
 * Created for block: Fault_Manager_MPC5744P_coder
 */

#include "rtwtypes.h"
#include "dtc_Sm95JTSs.h"

/* Function for MATLAB Function: '<S1>/App' */
void dtc_Sm95JTSs(uint8_T *status, uint16_T *timer, boolean_T *limp, uint8_T
                  *cnt, boolean_T failed, uint16_T confirm)
{
  if (failed) {
    uint32_T qY;
    *status |= 1;
    if (*timer < confirm) {
      qY = *timer + 10U;
      if (*timer + 10U > 65535U) {
        qY = 65535U;
      }

      *timer = (uint16_T)qY;
    }

    if (*timer >= confirm) {
      *timer = confirm;
      if ((*status & 8U) == 0U) {
        *status = (uint8_T)(*status | 12);
        if (!*limp && (*cnt < 255)) {
          qY = *cnt + 1U;
          if (*cnt + 1U > 255U) {
            qY = 255U;
          }

          *cnt = (uint8_T)qY;
        }

        *limp = true;
      }
    }
  } else {
    *status = (uint8_T)(*status & 254);
    if (*timer > 10) {
      uint32_T qY;
      qY = *timer - 10U;
      if (*timer - 10U > *timer) {
        qY = 0U;
      }

      *timer = (uint16_T)qY;
    } else {
      *timer = 0U;
    }
  }

  if ((*timer != 0) && ((*status & 8U) == 0U)) {
    *status = (uint8_T)(*status | 2);
  } else {
    *status = (uint8_T)(*status & 253);
  }
}
