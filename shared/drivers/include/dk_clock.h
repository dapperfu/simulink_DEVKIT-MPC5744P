/*
 * Purpose: Clock rates of the model's Clock Config block, for every driver and runtime file that
 *   derives a divider or a time base from them.
 * Rationale: The system clock is 160 MHz from PLL0 or 16 MHz from the IRC (HW-12-2). The bridge
 *   clock (PIT, STM, DSPI) is SYS / (SC_DC0.DIV + 1) and SC_DC0 must divide by an even factor, so
 *   it is 40 MHz (DIV 3) or 8 MHz (DIV 1); the LINFlexD baud clock is HALFSYS_CLK = SYS / 2. One
 *   header keeps those rates in step with the setup in dk_rt_board.c. CAN runs from the 40 MHz
 *   crystal and does not change.
 * Assumptions: DK_CFG_MODEL is defined in model builds, where dkConfigEmit writes dk_cfg_model.h;
 *   elsewhere (host tests, simulation) the defaults apply: 160 MHz, CLKOUT0 off.
 * Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
 * Reference: MPC5744PRM Rev 6.1, sections 27.3.12 (SC_DC0) and 13.3 (Figure 13-3)
 */
#ifndef DK_CLOCK_H
#define DK_CLOCK_H

#ifdef DK_CFG_MODEL
#include "dk_cfg_model.h"
#endif

#ifndef DK_CFG_CLK0_SYSCLK
#define DK_CFG_CLK0_SYSCLK 0U   /* 0 = 160 MHz PLL0, 1 = 16 MHz IRC */
#endif
#ifndef DK_CFG_CLK0_CLKOUT
#define DK_CFG_CLK0_CLKOUT 0U   /* 0 = off, else source * 1000 + divider (0 IRC, 1 XOSC, 2 PLL0) */
#endif

#if DK_CFG_CLK0_SYSCLK == 1U
#define DK_CLK_SYS_HZ       16000000UL
#define DK_CLK_PBRIDGE_DIV  1UL          /* SC_DC0.DIV: 16 MHz / 2 */
#else
#define DK_CLK_SYS_HZ       160000000UL
#define DK_CLK_PBRIDGE_DIV  3UL          /* SC_DC0.DIV: 160 MHz / 4 */
#endif
#define DK_CLK_PBRIDGE_HZ   (DK_CLK_SYS_HZ / (DK_CLK_PBRIDGE_DIV + 1UL))
#define DK_CLK_HALFSYS_HZ   (DK_CLK_SYS_HZ / 2UL)

#define DK_CLK_CLKOUT_SEL   ((uint32_t)(DK_CFG_CLK0_CLKOUT) / 1000UL)   /* AC6_SC.SELCTL */
#define DK_CLK_CLKOUT_DIV   ((uint32_t)(DK_CFG_CLK0_CLKOUT) % 1000UL)   /* divide by */
#define DK_CLK_CLKOUT_PAD   22U                                         /* PB6, CLK_OUT is SSS 1 */

#endif /* DK_CLOCK_H */
