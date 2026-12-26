/*
 * Purpose: DSPI SCK divider search shared by the target driver and the host model.
 * Rationale: SCK = f_DSPI / PBR / BR (CTAR.DBR = 0). Only an exact rate is accepted, so the rate a
 *            model asks for is the rate on the wire; the DSPI Config block lists only rates this
 *            search finds (HW-01-7). The smallest PBR that divides exactly is kept.
 * Assumptions: f_DSPI = PBRIDGE clock (DK_CLK_SPI_HZ, RM Table 2-27): 40 MHz, 8 MHz at 16 MHz IRC.
 * Reference: Req: HW-01-7, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 49 (DSPI), CTAR PBR and BR fields
 */
#ifndef DK_SPI_TIMING_H
#define DK_SPI_TIMING_H

#include <stdint.h>

#ifndef DK_CLK_SPI_HZ
#include "dk_clock.h"
#define DK_CLK_SPI_HZ DK_CLK_PBRIDGE_HZ   /* 40 MHz, or 8 MHz at 16 MHz IRC (HW-12-2) */
#endif

/* Returns 1 and the CTAR PBR code (0..3) and BR code (0..15) when baud is exact, else 0. */
static inline int dk_spi_divider(uint32_t baud, uint32_t *pbr_code, uint32_t *br_code)
{
    static const uint32_t pbr[4] = { 2UL, 3UL, 5UL, 7UL };
    static const uint32_t br[16] = { 2UL, 4UL, 6UL, 8UL, 16UL, 32UL, 64UL, 128UL, 256UL, 512UL, 1024UL,
                                     2048UL, 4096UL, 8192UL, 16384UL, 32768UL };
    uint32_t p;
    uint32_t b;
    if ((baud == 0UL) || ((DK_CLK_SPI_HZ % baud) != 0UL)) { return 0; }
    for (p = 0UL; p < 4UL; p++) {
        for (b = 0UL; b < 16UL; b++) {
            if ((pbr[p] * br[b]) == (DK_CLK_SPI_HZ / baud)) {
                *pbr_code = p;
                *br_code = b;
                return 1;
            }
        }
    }
    return 0;
}

#endif /* DK_SPI_TIMING_H */
