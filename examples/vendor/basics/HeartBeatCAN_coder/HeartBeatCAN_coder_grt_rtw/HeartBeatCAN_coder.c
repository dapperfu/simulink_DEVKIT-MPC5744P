/*
 * HeartBeatCAN_coder.c
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "HeartBeatCAN_coder".
 *
 * Model version              : 1.0
 * Simulink Coder version : 26.2 (R2026b) 22-May-2026
 * C source code generated on : Wed Dec 23 13:33:44 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Freescale->32-bit PowerPC
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HeartBeatCAN_coder.h"
#include "dk_blocks.h"
#include "dk_coder_release.h"
#include "multiword_types.h"
#include "rtwtypes.h"
#include <math.h>
#include "HeartBeatCAN_coder_private.h"
#include <string.h>

/* Block signals (default storage) */
B_HeartBeatCAN_coder_T HeartBeatCAN_coder_B;

/* Block states (default storage) */
DW_HeartBeatCAN_coder_T HeartBeatCAN_coder_DW;

/* Real-time model */
static RT_MODEL_HeartBeatCAN_coder_T HeartBeatCAN_coder_M_;
RT_MODEL_HeartBeatCAN_coder_T *const HeartBeatCAN_coder_M =
  &HeartBeatCAN_coder_M_;
void uMultiWordDivZero(const uint32_T u1[], int32_T n1, const uint32_T u2[],
  int32_T n2, uint32_T y1[], int32_T m1, uint32_T y2[], int32_T m2, uint32_T t1[],
  int32_T l1, uint32_T t2[], int32_T l2)
{
  uMultiWord2MultiWord(u1, n1, t1, l1);
  uMultiWord2MultiWord(u2, n2, t2, l2);
  if (uMultiWordDiv(t1, l1, t2, l2, y1, m1, y2, m2) < 0) {
    MultiWordSetUnsignedMax(y1, m1);
  }
}

void uMultiWord2MultiWord(const uint32_T u1[], int32_T n1, uint32_T y[], int32_T
  n)
{
  int32_T i;
  int32_T nm;
  nm = n1 < n ? n1 : n;
  for (i = 0; i < nm; i++) {
    y[i] = u1[i];
  }

  if (n > n1) {
    for (i = nm; i < n; i++) {
      y[i] = 0U;
    }
  }
}

void MultiWordSetUnsignedMax(uint32_T y[], int32_T n)
{
  int32_T i;
  for (i = 0; i < n; i++) {
    y[i] = MAX_uint32_T;
  }
}

int32_T uMultiWordDiv(uint32_T a[], int32_T na, uint32_T b[], int32_T nb,
                      uint32_T q[], int32_T nq, uint32_T r[], int32_T nr)
{
  int32_T ka;
  int32_T kr;
  int32_T nzb;
  int32_T tpi;
  int32_T y;
  nzb = nb;
  tpi = nb - 1;
  while ((nzb > 0) && (b[tpi] == 0U)) {
    nzb--;
    tpi--;
  }

  if (nzb > 0) {
    int32_T nza;
    nza = na;
    for (tpi = 0; tpi < nq; tpi++) {
      q[tpi] = 0U;
    }

    tpi = na - 1;
    while ((nza > 0) && (a[tpi] == 0U)) {
      nza--;
      tpi--;
    }

    if ((nza > 0) && (nza >= nzb)) {
      int32_T na1;
      int32_T nb1;
      nb1 = nzb - 1;
      na1 = nza - 1;
      for (kr = 0; kr < nr; kr++) {
        r[kr] = 0U;
      }

      /* Quick return if dividend and divisor fit into single word. */
      if (nza == 1) {
        uint32_T ak;
        uint32_T bk;
        uint32_T kba;
        ak = a[0];
        bk = b[0];
        kba = ak / bk;
        q[0] = kba;
        r[0] = ak - kba * bk;
        y = 7;
      } else {
        uint32_T kba;
        uint32_T kbb;
        uint32_T t;

        /* Remove leading zeros from both, dividend and divisor. */
        kbb = 1U;
        t = b[nzb - 1] >> 1U;
        while (t != 0U) {
          kbb++;
          t >>= 1U;
        }

        kba = 1U;
        t = a[nza - 1] >> 1U;
        while (t != 0U) {
          kba++;
          t >>= 1U;
        }

        /* Quick return if quotient is zero. */
        if ((nza > nzb) || (kba >= kbb)) {
          uint32_T ak;
          uint32_T bk;
          uint32_T mask;
          uint32_T nba;
          uint32_T nbb;
          uint32_T tnb;
          nba = ((uint32_T)(nza - 1) << 5) + kba;
          nbb = ((uint32_T)(nzb - 1) << 5) + kbb;

          /* Normalize b. */
          if (kbb != 32U) {
            bk = b[nzb - 1];
            for (kr = nzb - 1; kr > 0; kr--) {
              t = bk << (32U - kbb);
              bk = b[kr - 1];
              t |= bk >> kbb;
              b[kr] = t;
            }

            b[kr] = bk << (32U - kbb);
            mask = ~((1U << (32U - kbb)) - 1U);
          } else {
            mask = MAX_uint32_T;
          }

          /* Initialize quotient to zero. */
          tnb = 0U;
          y = 0;

          /* Until exit conditions have been met, do */
          do {
            /* Normalize a */
            if (kba != 32U) {
              tnb = (tnb - kba) + 32U;
              ak = a[na1];
              for (ka = na1; ka > 0; ka--) {
                t = ak << (32U - kba);
                ak = a[ka - 1];
                t |= ak >> kba;
                a[ka] = t;
              }

              a[ka] = ak << (32U - kba);
            }

            /* Compare b against the a. */
            ak = a[na1];
            bk = b[nzb - 1];
            if (((nzb - 1 == 0 ? mask : MAX_uint32_T) & ak) == bk) {
              tpi = 0;
              ka = na1;
              kr = nzb - 1;
              while ((tpi == 0) && (kr > 0)) {
                ka--;
                ak = a[ka];
                kr--;
                bk = b[kr];
                if (((kr == 0 ? mask : MAX_uint32_T) & ak) != bk) {
                  tpi = ak > bk ? 1 : -1;
                }
              }
            } else {
              tpi = ak > bk ? 1 : -1;
            }

            /* If the remainder in a is still greater or equal to b, subtract normalized divisor from a. */
            if ((tpi >= 0) || (nba > nbb)) {
              uint32_T nbq;
              nbq = nba - nbb;

              /* If the remainder and the divisor are equal, set remainder to zero. */
              if (tpi == 0) {
                ka = na1;
                for (kr = nzb - 1; kr > 0; kr--) {
                  a[ka] = 0U;
                  ka--;
                }

                a[ka] -= b[kr];
              } else {
                uint32_T bb;

                /* Otherwise, subtract the divisor from the remainder */
                if (tpi < 0) {
                  ak = a[na1];
                  kba = 31U;
                  for (ka = na1; ka > 0; ka--) {
                    t = ak << 1U;
                    ak = a[ka - 1];
                    t |= ak >> 31U;
                    a[ka] = t;
                  }

                  a[ka] = ak << 1U;
                  tnb++;
                  nbq--;
                }

                bb = 0U;
                ka = (na1 - nzb) + 1;
                for (kr = 0; kr < nzb; kr++) {
                  bk = b[kr];
                  t = a[ka];
                  ak = (t - bk) - bb;
                  bb = bb != 0U ? (uint32_T)(ak >= t) : (uint32_T)(ak > t);
                  a[ka] = ak;
                  ka++;
                }
              }

              /* Update the quotient. */
              tpi = (int32_T)(nbq >> 5);
              q[tpi] |= 1U << (nbq - ((uint32_T)tpi << 5));

              /* Remove leading zeros from the remainder and check whether the exit conditions have been met. */
              tpi = na1;
              while ((nza > 0) && (a[tpi] == 0U)) {
                nza--;
                tpi--;
              }

              if (nza >= nzb) {
                na1 = nza - 1;
                kba = 1U;
                t = a[nza - 1] >> 1U;
                while (t != 0U) {
                  kba++;
                  t >>= 1U;
                }

                nba = (((uint32_T)(nza - 1) << 5) + kba) - tnb;
                if (nba < nbb) {
                  y = 2;
                }
              } else if (nza == 0) {
                y = 1;
              } else {
                na1 = nza - 1;
                y = 4;
              }
            } else {
              y = 3;
            }
          } while (y == 0);

          /* Return the remainder. */
          if (y == 1) {
            r[0] = a[0];
          } else {
            tpi = (int32_T)(tnb >> 5);
            kba = tnb - ((uint32_T)tpi << 5);
            if (kba == 0U) {
              ka = tpi;
              for (kr = 0; kr <= nb1; kr++) {
                r[kr] = a[ka];
                ka++;
              }
            } else {
              ak = a[tpi];
              kr = 0;
              for (ka = tpi + 1; ka <= na1; ka++) {
                t = ak >> kba;
                ak = a[ka];
                t |= ak << (32U - kba);
                r[kr] = t;
                kr++;
              }

              r[kr] = ak >> kba;
            }
          }

          /* Restore b. */
          if (kbb != 32U) {
            bk = b[0];
            for (kr = 0; kr < nb1; kr++) {
              t = bk >> (32U - kbb);
              bk = b[kr + 1];
              t |= bk << kbb;
              b[kr] = t;
            }

            b[kr] = bk >> (32U - kbb);
          }
        } else {
          for (kr = 0; kr < nr; kr++) {
            r[kr] = a[kr];
          }

          y = 6;
        }
      }
    } else {
      for (kr = 0; kr < nr; kr++) {
        r[kr] = a[kr];
      }

      y = 5;
    }
  } else {
    y = -1;
  }

  return y;
}

void uMultiWord2uMultiWordSat(const uint32_T u1[], int32_T n1, uint32_T y[],
  int32_T n)
{
  int32_T i;
  boolean_T doSaturation = false;
  i = n1 - 1;
  while (!doSaturation && (i >= n)) {
    doSaturation = (u1[i] != 0U);
    i--;
  }

  if (doSaturation) {
    for (i = 0; i < n; i++) {
      y[i] = MAX_uint32_T;
    }
  } else {
    int32_T nc;
    nc = n1 < n ? n1 : n;
    for (i = 0; i < nc; i++) {
      y[i] = u1[i];
    }

    while (i < n) {
      y[i] = 0U;
      i++;
    }
  }
}

void uMultiWordShl(const uint32_T u1[], int32_T n1, uint32_T n2, uint32_T y[],
                   int32_T n)
{
  int32_T i;
  int32_T nb;
  int32_T nc;
  uint32_T u1i;
  uint32_T ys;
  nb = (int32_T)(n2 >> 5);
  ys = (u1[n1 - 1] & 2147483648U) != 0U ? MAX_uint32_T : 0U;
  nc = nb > n ? n : nb;
  u1i = 0U;
  for (i = 0; i < nc; i++) {
    y[i] = 0U;
  }

  if (nb < n) {
    uint32_T nl;
    nl = n2 - ((uint32_T)nb << 5);
    nb += n1;
    if (nb > n) {
      nb = n;
    }

    nb -= i;
    if (nl > 0U) {
      for (nc = 0; nc < nb; nc++) {
        uint32_T yi;
        yi = u1i >> (32U - nl);
        u1i = u1[nc];
        y[i] = u1i << nl | yi;
        i++;
      }

      if (i < n) {
        y[i] = u1i >> (32U - nl) | ys << nl;
        i++;
      }
    } else {
      for (nc = 0; nc < nb; nc++) {
        y[i] = u1[nc];
        i++;
      }
    }
  }

  while (i < n) {
    y[i] = ys;
    i++;
  }
}

void uMultiWordMul(const uint32_T u1[], int32_T n1, const uint32_T u2[], int32_T
                   n2, uint32_T y[], int32_T n)
{
  int32_T i;
  int32_T j;
  int32_T k;

  /* Initialize output to zero */
  for (k = 0; k < n; k++) {
    y[k] = 0U;
  }

  for (i = 0; i < n1; i++) {
    int32_T ni;
    uint32_T a0;
    uint32_T a1;
    uint32_T cb;
    uint32_T u1i;
    cb = 0U;
    u1i = u1[i];
    a1 = u1i >> 16U;
    a0 = u1i & 65535U;
    ni = n - i;
    ni = n2 <= ni ? n2 : ni;
    k = i;
    for (j = 0; j < ni; j++) {
      uint32_T b1;
      uint32_T w01;
      uint32_T w10;
      uint32_T yk;
      u1i = u2[j];
      b1 = u1i >> 16U;
      u1i &= 65535U;
      w10 = a1 * u1i;
      w01 = a0 * b1;
      yk = y[k] + cb;
      cb = (uint32_T)(yk < cb);
      u1i *= a0;
      yk += u1i;
      cb += (uint32_T)(yk < u1i);
      u1i = w10 << 16U;
      yk += u1i;
      cb += (uint32_T)(yk < u1i);
      u1i = w01 << 16U;
      yk += u1i;
      cb += (uint32_T)(yk < u1i);
      y[k] = yk;
      cb += w10 >> 16U;
      cb += w01 >> 16U;
      cb += a1 * b1;
      k++;
    }

    if (k < n) {
      y[k] = cb;
    }
  }
}

void uLong2MultiWord(uint32_T u, uint32_T y[], int32_T n)
{
  int32_T i;
  y[0] = u;
  for (i = 1; i < n; i++) {
    y[i] = 0U;
  }
}

void MultiWordAdd(const uint32_T u1[], const uint32_T u2[], uint32_T y[],
                  int32_T n)
{
  int32_T i;
  uint32_T carry = 0U;
  for (i = 0; i < n; i++) {
    uint32_T u1i;
    uint32_T yi;
    u1i = u1[i];
    yi = (u1i + u2[i]) + carry;
    y[i] = yi;
    carry = carry != 0U ? (uint32_T)(yi <= u1i) : (uint32_T)(yi < u1i);
  }
}

void MultiWordSub(const uint32_T u1[], const uint32_T u2[], uint32_T y[],
                  int32_T n)
{
  int32_T i;
  uint32_T borrow = 0U;
  for (i = 0; i < n; i++) {
    uint32_T u1i;
    uint32_T yi;
    u1i = u1[i];
    yi = (u1i - u2[i]) - borrow;
    y[i] = yi;
    borrow = borrow != 0U ? (uint32_T)(yi >= u1i) : (uint32_T)(yi > u1i);
  }
}

uint32_T uMultiWord2uLongSat(const uint32_T u1[], int32_T n1)
{
  uint32_T ret;
  uMultiWord2uMultiWordSat(u1, n1, &ret, 1);
  return ret;
}

/* Model step function for TID0 */
void HeartBeatCAN_coder_step0(void)    /* Sample time: [0.002s, 0.0s] */
{
  uint64m_T tmp;
  uint64m_T tmp_2;
  uint64m_T tmp_4;
  uint64m_T tmp_5;
  uint64m_T tmp_6;
  uint64m_T tmp_9;
  uint64m_T tmp_a;
  uint64m_T x;
  uint96m_T tmp_0;
  uint96m_T tmp_1;
  uint96m_T tmp_3;
  uint96m_T tmp_7;
  uint96m_T tmp_8;
  uint8_T c_status;
  static const uint64m_T tmp_b = { { 80000U, 0U }/* chunks */
  };

  static const uint64m_T tmp_c = { { 40000000U, 0U }/* chunks */
  };

  static const uint64m_T tmp_d = { { 0U, 1U }/* chunks */
  };

  static const uint16_T b[256] = { 0U, 3U, 8U, 15U, 24U, 36U, 51U, 68U, 87U,
    108U, 132U, 158U, 187U, 218U, 251U, 286U, 324U, 363U, 405U, 449U, 496U, 544U,
    595U, 647U, 702U, 758U, 817U, 877U, 939U, 1003U, 1069U, 1137U, 1206U, 1278U,
    1350U, 1425U, 1501U, 1578U, 1657U, 1737U, 1819U, 1902U, 1986U, 2071U, 2158U,
    2246U, 2334U, 2424U, 2515U, 2606U, 2699U, 2792U, 2886U, 2981U, 3076U, 3172U,
    3268U, 3365U, 3462U, 3559U, 3657U, 3755U, 3853U, 3951U, 4049U, 4147U, 4245U,
    4343U, 4441U, 4538U, 4635U, 4732U, 4828U, 4924U, 5019U, 5114U, 5208U, 5301U,
    5394U, 5485U, 5576U, 5666U, 5754U, 5842U, 5929U, 6014U, 6098U, 6181U, 6263U,
    6343U, 6422U, 6499U, 6575U, 6650U, 6722U, 6794U, 6863U, 6931U, 6997U, 7061U,
    7123U, 7183U, 7242U, 7298U, 7353U, 7405U, 7456U, 7504U, 7551U, 7595U, 7637U,
    7676U, 7714U, 7749U, 7782U, 7813U, 7842U, 7868U, 7892U, 7913U, 7932U, 7949U,
    7964U, 7976U, 7985U, 7992U, 7997U, 8000U, 8000U, 7997U, 7992U, 7985U, 7976U,
    7964U, 7949U, 7932U, 7913U, 7892U, 7868U, 7842U, 7813U, 7782U, 7749U, 7714U,
    7676U, 7637U, 7595U, 7551U, 7504U, 7456U, 7405U, 7353U, 7298U, 7242U, 7183U,
    7123U, 7061U, 6997U, 6931U, 6863U, 6794U, 6722U, 6650U, 6575U, 6499U, 6422U,
    6343U, 6263U, 6181U, 6098U, 6014U, 5929U, 5842U, 5754U, 5666U, 5576U, 5485U,
    5394U, 5301U, 5208U, 5114U, 5019U, 4924U, 4828U, 4732U, 4635U, 4538U, 4441U,
    4343U, 4245U, 4147U, 4049U, 3951U, 3853U, 3755U, 3657U, 3559U, 3462U, 3365U,
    3268U, 3172U, 3076U, 2981U, 2886U, 2792U, 2699U, 2606U, 2515U, 2424U, 2334U,
    2246U, 2158U, 2071U, 1986U, 1902U, 1819U, 1737U, 1657U, 1578U, 1501U, 1425U,
    1350U, 1278U, 1206U, 1137U, 1069U, 1003U, 939U, 877U, 817U, 758U, 702U, 647U,
    595U, 544U, 496U, 449U, 405U, 363U, 324U, 286U, 251U, 218U, 187U, 158U, 132U,
    108U, 87U, 68U, 51U, 36U, 24U, 15U, 8U, 3U, 0U };

  /* Update the flag to indicate when data transfers from
   *  Sample time: [0.002s, 0.0s] to Sample time: [0.02s, 0.0s]  */
  (HeartBeatCAN_coder_M->Timing.RateInteraction.TID0_1)++;
  if ((HeartBeatCAN_coder_M->Timing.RateInteraction.TID0_1) > 9) {
    HeartBeatCAN_coder_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* RateTransition generated from: '<Root>/Pot task 20 ms' */
  if (HeartBeatCAN_coder_M->Timing.RateInteraction.TID0_1 == 1) {
    /* RateTransition generated from: '<Root>/Pot task 20 ms' */
    HeartBeatCAN_coder_B.TmpRTBAtPottask20msOutport1 =
      HeartBeatCAN_coder_DW.TmpRTBAtPottask20msOutport1_Buf;
  }

  /* End of RateTransition generated from: '<Root>/Pot task 20 ms' */

  /* Outputs for Atomic SubSystem: '<Root>/LED task 2 ms' */
  /* MATLAB Function: '<S5>/Breath' */
  uLong2MultiWord(HeartBeatCAN_coder_B.TmpRTBAtPottask20msOutport1,
                  &tmp_4.chunks[0U], 2);
  tmp_5 = tmp_b;
  uMultiWordMul(&tmp_4.chunks[0U], 2, &tmp_b.chunks[0U], 2, &tmp_3.chunks[0U], 3);
  uMultiWord2MultiWord(&tmp_3.chunks[0U], 3, &tmp_2.chunks[0U], 2);
  uMultiWord2MultiWord(&tmp_2.chunks[0U], 2, &tmp_1.chunks[0U], 3);
  uMultiWordShl(&tmp_1.chunks[0U], 3, 16U, &tmp_0.chunks[0U], 3);
  uMultiWord2uMultiWordSat(&tmp_0.chunks[0U], 3, &tmp.chunks[0U], 2);
  tmp_2 = tmp_c;
  uMultiWordDivZero(&tmp.chunks[0U], 2, &tmp_c.chunks[0U], 2, &x.chunks[0U], 2,
                    &tmp_4.chunks[0U], 2, &tmp_5.chunks[0U], 2, &tmp_6.chunks[0U],
                    2);
  uLong2MultiWord(HeartBeatCAN_coder_DW.phase, &tmp.chunks[0U], 2);
  uMultiWord2MultiWord(&tmp.chunks[0U], 2, &tmp_1.chunks[0U], 3);
  uMultiWordDivZero(&x.chunks[0U], 2, &tmp_d.chunks[0U], 2, &tmp_4.chunks[0U], 2,
                    &tmp_6.chunks[0U], 2, &tmp_9.chunks[0U], 2, &tmp_a.chunks[0U],
                    2);
  uMultiWord2MultiWord(&tmp_4.chunks[0U], 2, &tmp_8.chunks[0U], 3);
  uMultiWordShl(&tmp_8.chunks[0U], 3, 32U, &tmp_7.chunks[0U], 3);
  uMultiWord2MultiWord(&tmp_7.chunks[0U], 3, &tmp_2.chunks[0U], 2);
  MultiWordSub(&x.chunks[0U], &tmp_2.chunks[0U], &tmp.chunks[0U], 2);
  uMultiWord2MultiWord(&tmp.chunks[0U], 2, &tmp_3.chunks[0U], 3);
  MultiWordAdd(&tmp_1.chunks[0U], &tmp_3.chunks[0U], &tmp_0.chunks[0U], 3);
  uMultiWord2uMultiWordSat(&tmp_0.chunks[0U], 3, &x.chunks[0U], 2);
  uMultiWordDivZero(&x.chunks[0U], 2, &tmp_d.chunks[0U], 2, &tmp_4.chunks[0U], 2,
                    &tmp_6.chunks[0U], 2, &tmp_9.chunks[0U], 2, &tmp_a.chunks[0U],
                    2);
  uMultiWord2MultiWord(&tmp_4.chunks[0U], 2, &tmp_1.chunks[0U], 3);
  uMultiWordShl(&tmp_1.chunks[0U], 3, 32U, &tmp_0.chunks[0U], 3);
  uMultiWord2MultiWord(&tmp_0.chunks[0U], 3, &tmp_2.chunks[0U], 2);
  MultiWordSub(&x.chunks[0U], &tmp_2.chunks[0U], &tmp.chunks[0U], 2);
  HeartBeatCAN_coder_DW.phase = uMultiWord2uLongSat(&tmp.chunks[0U], 2);

  /* MATLABSystem: '<S5>/Green PWM' incorporates:
   *  MATLAB Function: '<S5>/Breath'
   */
  dk_blk_etimer_pwm_step(6, 20000U, 1, (real32_T)b[(int32_T)
    (HeartBeatCAN_coder_DW.phase >> 24)] / 8000.0F, &c_status);

  /* End of Outputs for SubSystem: '<Root>/LED task 2 ms' */
}

/* Model step function for TID1 */
void HeartBeatCAN_coder_step1(void)    /* Sample time: [0.02s, 0.0s] */
{
  uint32_T q0;
  uint32_T qY;
  uint16_T c_raw;
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Pot task 20 ms' */
  /* MATLABSystem: '<S6>/Pot' */
  dk_blk_potentiometer_step(&c_raw, &c_status);

  /* MATLAB Function: '<S6>/Rate' incorporates:
   *  MATLABSystem: '<S6>/Pot'
   * */
  HeartBeatCAN_coder_DW.history[(int32_T)HeartBeatCAN_coder_DW.index - 1] =
    c_raw;
  q0 = HeartBeatCAN_coder_DW.index - ((HeartBeatCAN_coder_DW.index >> 2) << 2);
  HeartBeatCAN_coder_DW.index = q0 + 1U;
  if (q0 + 1U < q0) {
    HeartBeatCAN_coder_DW.index = MAX_uint32_T;
  }

  q0 = HeartBeatCAN_coder_DW.count + 1U;
  if (HeartBeatCAN_coder_DW.count + 1U < HeartBeatCAN_coder_DW.count) {
    q0 = MAX_uint32_T;
  }

  if (q0 <= 4U) {
    HeartBeatCAN_coder_DW.count = q0;
  } else {
    HeartBeatCAN_coder_DW.count = 4U;
  }

  q0 = HeartBeatCAN_coder_DW.history[0] + HeartBeatCAN_coder_DW.history[1];
  if (q0 < HeartBeatCAN_coder_DW.history[0]) {
    q0 = MAX_uint32_T;
  }

  qY = q0 + HeartBeatCAN_coder_DW.history[2];
  if (qY < q0) {
    qY = MAX_uint32_T;
  }

  q0 = qY + HeartBeatCAN_coder_DW.history[3];
  if (q0 < qY) {
    q0 = MAX_uint32_T;
  }

  if (HeartBeatCAN_coder_DW.count == 0U) {
    q0 = MAX_uint32_T;

    /* Divide by zero handler */
  } else {
    q0 /= HeartBeatCAN_coder_DW.count;
  }

  if (q0 >= 4095U) {
    /* RateTransition generated from: '<Root>/Pot task 20 ms' */
    HeartBeatCAN_coder_DW.TmpRTBAtPottask20msOutport1_Buf = 655360U;
  } else {
    /* RateTransition generated from: '<Root>/Pot task 20 ms' */
    HeartBeatCAN_coder_DW.TmpRTBAtPottask20msOutport1_Buf = (q0 << 16) / 4095U *
      9U + 65536U;
  }

  /* End of MATLAB Function: '<S6>/Rate' */
  /* End of Outputs for SubSystem: '<Root>/Pot task 20 ms' */
}

/* Model step function for TID2 */
void HeartBeatCAN_coder_step2(void)    /* Sample time: [0.05s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data_p[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U16_Dec 50 ms' */
  /* MATLAB Function: '<S1>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data_p[i] = 0U;
  }

  rtb_data_p[0] = (uint8_T)(HeartBeatCAN_coder_DW.c_l & 255U);
  rtb_data_p[1] = (uint8_T)((uint32_T)HeartBeatCAN_coder_DW.c_l >> 8);
  i = (int32_T)fmod((real_T)HeartBeatCAN_coder_DW.c_l - 1.0, 65536.0);
  if ((i != 0) && (i < 0)) {
    i = 65535;
  }

  HeartBeatCAN_coder_DW.c_l = (uint16_T)i;

  /* End of MATLAB Function: '<S1>/Counter' */

  /* MATLABSystem: '<S1>/CAN TX' */
  dk_blk_can_transmit_step(0, 259U, 0, 2, &rtb_data_p[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U16_Dec 50 ms' */
}

/* Model step function for TID3 */
void HeartBeatCAN_coder_step3(void)    /* Sample time: [0.1s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data_h[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
  /* MATLAB Function: '<S2>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data_h[i] = 0U;
  }

  rtb_data_h[0] = (uint8_T)(HeartBeatCAN_coder_DW.c & 255U);
  rtb_data_h[1] = (uint8_T)((uint32_T)HeartBeatCAN_coder_DW.c >> 8);
  i = (int32_T)fmod((real_T)HeartBeatCAN_coder_DW.c + 1.0, 65536.0);
  if (i < 65536) {
    HeartBeatCAN_coder_DW.c = (uint16_T)i;
  } else {
    HeartBeatCAN_coder_DW.c = MAX_uint16_T;
  }

  /* End of MATLAB Function: '<S2>/Counter' */

  /* MATLABSystem: '<S2>/CAN TX' */
  dk_blk_can_transmit_step(0, 258U, 0, 2, &rtb_data_h[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
}

/* Model step function for TID4 */
void HeartBeatCAN_coder_step4(void)    /* Sample time: [0.5s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data_f[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U8_Dec 500 ms' */
  /* MATLAB Function: '<S3>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data_f[i] = 0U;
  }

  rtb_data_f[0] = HeartBeatCAN_coder_DW.c_a;
  i = (int32_T)fmod((real_T)HeartBeatCAN_coder_DW.c_a - 1.0, 256.0);
  if ((i != 0) && (i < 0)) {
    i = 255;
  }

  HeartBeatCAN_coder_DW.c_a = (uint8_T)i;

  /* End of MATLAB Function: '<S3>/Counter' */

  /* MATLABSystem: '<S3>/CAN TX' */
  dk_blk_can_transmit_step(0, 257U, 0, 1, &rtb_data_f[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U8_Dec 500 ms' */
}

/* Model step function for TID5 */
void HeartBeatCAN_coder_step5(void)    /* Sample time: [1.0s, 0.0s] */
{
  int32_T i;
  uint8_T rtb_data[8];
  uint8_T c_status;

  /* Outputs for Atomic SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
  /* MATLAB Function: '<S4>/Counter' */
  for (i = 0; i < 8; i++) {
    rtb_data[i] = 0U;
  }

  rtb_data[0] = HeartBeatCAN_coder_DW.c_e;
  i = (int32_T)fmod((real_T)HeartBeatCAN_coder_DW.c_e + 1.0, 256.0);
  if (i < 256) {
    HeartBeatCAN_coder_DW.c_e = (uint8_T)i;
  } else {
    HeartBeatCAN_coder_DW.c_e = MAX_uint8_T;
  }

  /* End of MATLAB Function: '<S4>/Counter' */

  /* MATLABSystem: '<S4>/CAN TX' */
  dk_blk_can_transmit_step(0, 256U, 0, 1, &rtb_data[0], &c_status);

  /* End of Outputs for SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */

  /* Outputs for Atomic SubSystem: '<Root>/Red and blue off' */
  /* MATLABSystem: '<S7>/Blue' incorporates:
   *  Constant: '<S7>/Off'
   */
  dk_blk_rgb_led_step(2, (uint8_T)HeartBeatCAN_coder_P.Off_Value, &c_status);

  /* MATLABSystem: '<S7>/Red' incorporates:
   *  Constant: '<S7>/Off'
   */
  dk_blk_rgb_led_step(0, (uint8_T)HeartBeatCAN_coder_P.Off_Value, &c_status);

  /* End of Outputs for SubSystem: '<Root>/Red and blue off' */
}

/* Model initialize function */
void HeartBeatCAN_coder_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)HeartBeatCAN_coder_M, 0,
                sizeof(RT_MODEL_HeartBeatCAN_coder_T));

  /* Set task counter limit used by the static main program */
  (HeartBeatCAN_coder_M)->Timing.TaskCounters.cLimit[0] = 1;
  (HeartBeatCAN_coder_M)->Timing.TaskCounters.cLimit[1] = 10;
  (HeartBeatCAN_coder_M)->Timing.TaskCounters.cLimit[2] = 25;
  (HeartBeatCAN_coder_M)->Timing.TaskCounters.cLimit[3] = 50;
  (HeartBeatCAN_coder_M)->Timing.TaskCounters.cLimit[4] = 250;
  (HeartBeatCAN_coder_M)->Timing.TaskCounters.cLimit[5] = 500;

  /* block I/O */
  (void) memset(((void *) &HeartBeatCAN_coder_B), 0,
                sizeof(B_HeartBeatCAN_coder_T));

  /* states (dwork) */
  (void) memset((void *)&HeartBeatCAN_coder_DW, 0,
                sizeof(DW_HeartBeatCAN_coder_T));

  /* Start for RateTransition generated from: '<Root>/Pot task 20 ms' */
  HeartBeatCAN_coder_B.TmpRTBAtPottask20msOutport1 =
    HeartBeatCAN_coder_P.TmpRTBAtPottask20msOutport1_Ini;

  /* InitializeConditions for RateTransition generated from: '<Root>/Pot task 20 ms' */
  HeartBeatCAN_coder_DW.TmpRTBAtPottask20msOutport1_Buf =
    HeartBeatCAN_coder_P.TmpRTBAtPottask20msOutport1_Ini;

  /* SystemInitialize for Atomic SubSystem: '<Root>/LED task 2 ms' */
  /* SystemInitialize for MATLAB Function: '<S5>/Breath' */
  HeartBeatCAN_coder_DW.phase = 0U;

  /* Start for MATLABSystem: '<S5>/Green PWM' */
  HeartBeatCAN_coder_DW.obj_a.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty_n = true;
  HeartBeatCAN_coder_DW.obj_a.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj_a.InitStatus = dk_blk_etimer_pwm_init(6, 20000U, 1);
  HeartBeatCAN_coder_DW.obj_a.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/LED task 2 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Pot task 20 ms' */
  /* SystemInitialize for MATLAB Function: '<S6>/Rate' */
  HeartBeatCAN_coder_DW.history[0] = 0U;
  HeartBeatCAN_coder_DW.history[1] = 0U;
  HeartBeatCAN_coder_DW.history[2] = 0U;
  HeartBeatCAN_coder_DW.history[3] = 0U;
  HeartBeatCAN_coder_DW.count = 0U;
  HeartBeatCAN_coder_DW.index = 1U;

  /* Start for MATLABSystem: '<S6>/Pot' */
  HeartBeatCAN_coder_DW.obj_c.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty_c = true;
  HeartBeatCAN_coder_DW.obj_c.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj_c.InitStatus = dk_blk_potentiometer_init();
  HeartBeatCAN_coder_DW.obj_c.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Pot task 20 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U16_Dec 50 ms' */
  /* SystemInitialize for MATLAB Function: '<S1>/Counter' */
  HeartBeatCAN_coder_DW.c_l = MAX_uint16_T;

  /* Start for MATLABSystem: '<S1>/CAN TX' */
  HeartBeatCAN_coder_DW.obj_h.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty_ed = true;
  HeartBeatCAN_coder_DW.obj_h.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj_h.InitStatus = dk_blk_can_transmit_init(0, 259U, 0,
    2);
  HeartBeatCAN_coder_DW.obj_h.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U16_Dec 50 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
  /* SystemInitialize for MATLAB Function: '<S2>/Counter' */
  HeartBeatCAN_coder_DW.c = 0U;

  /* Start for MATLABSystem: '<S2>/CAN TX' */
  HeartBeatCAN_coder_DW.obj_n.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty_bi = true;
  HeartBeatCAN_coder_DW.obj_n.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj_n.InitStatus = dk_blk_can_transmit_init(0, 258U, 0,
    2);
  HeartBeatCAN_coder_DW.obj_n.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U8_Dec 500 ms' */
  /* SystemInitialize for MATLAB Function: '<S3>/Counter' */
  HeartBeatCAN_coder_DW.c_a = MAX_uint8_T;

  /* Start for MATLABSystem: '<S3>/CAN TX' */
  HeartBeatCAN_coder_DW.obj_i.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty_g = true;
  HeartBeatCAN_coder_DW.obj_i.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj_i.InitStatus = dk_blk_can_transmit_init(0, 257U, 0,
    1);
  HeartBeatCAN_coder_DW.obj_i.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U8_Dec 500 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
  /* SystemInitialize for MATLAB Function: '<S4>/Counter' */
  HeartBeatCAN_coder_DW.c_e = 0U;

  /* Start for MATLABSystem: '<S4>/CAN TX' */
  HeartBeatCAN_coder_DW.obj.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty_b = true;
  HeartBeatCAN_coder_DW.obj.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj.InitStatus = dk_blk_can_transmit_init(0, 256U, 0, 1);
  HeartBeatCAN_coder_DW.obj.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Red and blue off' */
  /* Start for MATLABSystem: '<S7>/Blue' */
  HeartBeatCAN_coder_DW.obj_e.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty_e = true;
  HeartBeatCAN_coder_DW.obj_e.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj_e.InitStatus = dk_blk_rgb_led_init(2);
  HeartBeatCAN_coder_DW.obj_e.isSetupComplete = true;

  /* Start for MATLABSystem: '<S7>/Red' */
  HeartBeatCAN_coder_DW.obj_h0.matlabCodegenIsDeleted = false;
  HeartBeatCAN_coder_DW.objisempty = true;
  HeartBeatCAN_coder_DW.obj_h0.isInitialized = 1;

  /*  Interpreted MATLAB has no driver model; refuse instead of faking I/O. */
  HeartBeatCAN_coder_DW.obj_h0.InitStatus = dk_blk_rgb_led_init(0);
  HeartBeatCAN_coder_DW.obj_h0.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Red and blue off' */
}

/* Model terminate function */
void HeartBeatCAN_coder_terminate(void)
{
  /* Terminate for Atomic SubSystem: '<Root>/LED task 2 ms' */
  /* Terminate for MATLABSystem: '<S5>/Green PWM' */
  if (!HeartBeatCAN_coder_DW.obj_a.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj_a.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj_a.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj_a.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/Green PWM' */
  /* End of Terminate for SubSystem: '<Root>/LED task 2 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Pot task 20 ms' */
  /* Terminate for MATLABSystem: '<S6>/Pot' */
  if (!HeartBeatCAN_coder_DW.obj_c.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj_c.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj_c.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj_c.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/Pot' */
  /* End of Terminate for SubSystem: '<Root>/Pot task 20 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U16_Dec 50 ms' */
  /* Terminate for MATLABSystem: '<S1>/CAN TX' */
  if (!HeartBeatCAN_coder_DW.obj_h.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj_h.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj_h.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj_h.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U16_Dec 50 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */
  /* Terminate for MATLABSystem: '<S2>/CAN TX' */
  if (!HeartBeatCAN_coder_DW.obj_n.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj_n.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj_n.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U16_Inc 100 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U8_Dec 500 ms' */
  /* Terminate for MATLABSystem: '<S3>/CAN TX' */
  if (!HeartBeatCAN_coder_DW.obj_i.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj_i.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj_i.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U8_Dec 500 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */
  /* Terminate for MATLABSystem: '<S4>/CAN TX' */
  if (!HeartBeatCAN_coder_DW.obj.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/CAN TX' */
  /* End of Terminate for SubSystem: '<Root>/Heartbeat_U8_Inc 1000 ms' */

  /* Terminate for Atomic SubSystem: '<Root>/Red and blue off' */
  /* Terminate for MATLABSystem: '<S7>/Blue' */
  if (!HeartBeatCAN_coder_DW.obj_e.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj_e.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj_e.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj_e.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S7>/Blue' */

  /* Terminate for MATLABSystem: '<S7>/Red' */
  if (!HeartBeatCAN_coder_DW.obj_h0.matlabCodegenIsDeleted) {
    HeartBeatCAN_coder_DW.obj_h0.matlabCodegenIsDeleted = true;
    if ((HeartBeatCAN_coder_DW.obj_h0.isInitialized == 1) &&
        HeartBeatCAN_coder_DW.obj_h0.isSetupComplete) {
      dk_coder_release();
    }
  }

  /* End of Terminate for MATLABSystem: '<S7>/Red' */
  /* End of Terminate for SubSystem: '<Root>/Red and blue off' */
}
