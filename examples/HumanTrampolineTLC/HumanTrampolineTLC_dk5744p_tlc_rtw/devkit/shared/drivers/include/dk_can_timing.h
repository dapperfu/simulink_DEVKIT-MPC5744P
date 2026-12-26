/*
 * Purpose: FlexCAN bit timing for a requested bit rate, shared by the target HAL and its host model
 *          so both accept and reject the same rates.
 * Rationale: Picks the largest time-quantum count (8..25) that divides the CAN clock exactly and
 *            gives a sample point near 80 %, within PROPSEG, PSEG1 and PSEG2 of 1..8 tq each
 *            (PSEG2 >= 2) and RJW = min(PSEG2, 4). A fixed 16 tq could not reach 1 Mbit/s from
 *            40 MHz (40 tq per bit does not fit; 20 tq does).
 * Assumptions: CAN engine clock is the 40 MHz oscillator (CTRL1.CLKSRC = 0, DEVKIT XOSC).
 * Constraints: PRESDIV 1..256. Rates that leave a remainder are rejected rather than rounded.
 * Reference: Req: HW-06-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 45 (FlexCAN): CTRL1 and protocol timing
 */
#ifndef DK_CAN_TIMING_H
#define DK_CAN_TIMING_H

#include <stdint.h>

#define DK_CAN_CLK_HZ 40000000UL

/* Returns 0 and the CTRL1 timing fields (PRESDIV, RJW, PSEG1, PSEG2, PROPSEG) or -1. */
static inline int dk_can_bit_timing(uint32_t bitrate, uint32_t *ctrl1)
{
    uint32_t tq;
    if ((bitrate == 0UL) || (bitrate > 1000000UL)) { return -1; }
    for (tq = 25UL; tq >= 8UL; tq--) {
        uint32_t presdiv;
        uint32_t pseg2;
        uint32_t rest;
        uint32_t pseg1;
        uint32_t prop;
        uint32_t rjw;
        if ((DK_CAN_CLK_HZ % (bitrate * tq)) != 0UL) { continue; }
        presdiv = DK_CAN_CLK_HZ / (bitrate * tq);
        if ((presdiv < 1UL) || (presdiv > 256UL)) { continue; }
        pseg2 = tq - (((tq * 8UL) + 5UL) / 10UL);         /* sample point ~80 % */
        if (pseg2 < 2UL) { pseg2 = 2UL; }
        if (pseg2 > 8UL) { continue; }
        rest = tq - 1UL - pseg2;                          /* PROPSEG + PSEG1 */
        if ((rest < 2UL) || (rest > 16UL)) { continue; }
        pseg1 = rest / 2UL;
        prop = rest - pseg1;
        rjw = (pseg2 < 4UL) ? pseg2 : 4UL;
        if (ctrl1 != 0) {
            *ctrl1 = ((presdiv - 1UL) << 24) | ((rjw - 1UL) << 22) | ((pseg1 - 1UL) << 19) |
                     ((pseg2 - 1UL) << 16) | (prop - 1UL);
        }
        return 0;
    }
    return -1;
}

#endif /* DK_CAN_TIMING_H */
