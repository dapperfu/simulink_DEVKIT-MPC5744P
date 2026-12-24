/*
 * num_8LT3ce43.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "Fault_Manager_MPC5744P_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Thu Dec 24 17:02:13 2026
 * Created for block: Fault_Manager_MPC5744P_coder
 */

#include "rtwtypes.h"
#include "num_8LT3ce43.h"

/* Function for MATLAB Function: '<S3>/Pack' */
void num_8LT3ce43(uint8_T text[128], uint8_T *n, uint32_T v)
{
  real_T k;
  int32_T b;
  int32_T i;
  uint32_T q;
  uint32_T u;
  uint8_T d[5];
  u = v;
  for (i = 0; i < 5; i++) {
    d[i] = 0U;
  }

  k = 0.0;
  uint32_T qY;
  do {
    q = u / 10U;
    k++;
    qY = u - q * 10U;
    if (qY > u) {
      qY = 0U;
    }

    u = qY + 48U;
    if (qY + 48U < qY) {
      u = MAX_uint32_T;
    }

    if (u > 255U) {
      u = 255U;
    }

    d[(int32_T)k - 1] = (uint8_T)u;
    u = q;
  } while ((q != 0U) && !(k == 5.0));

  b = (int32_T)-((-1.0 - k) + 1.0);
  for (i = 0; i < b; i++) {
    q = *n + 1U;
    if (*n + 1U > 255U) {
      q = 255U;
    }

    *n = (uint8_T)q;
    text[*n - 1] = d[(int32_T)(k - (real_T)i) - 1];
  }
}
