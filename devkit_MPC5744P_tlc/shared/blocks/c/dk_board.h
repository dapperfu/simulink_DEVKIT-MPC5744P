/*
 * Purpose: Board aliases for DEVKIT-MPC5744P Rev E user I/O (RGB LED, switches, potentiometer).
 * Rationale: Blocks address board functions by alias; this table resolves the alias to the
 *            underlying pad or ADC channel so the resource check sees one resource (HW-02-1).
 * Assumptions: UNVERIFIED against the Rev E schematic. Values are from the NXP quick-start
 *              material as remembered and must be checked before any bench test (open item OI-05).
 * Reference: Req: HW-02, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-02-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: DP-007-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#ifndef DK_BOARD_H
#define DK_BOARD_H

#define DK_BOARD_REVISION "RevE"

/* Pad index = 16 * port + pin (PA=0, PB=1, PC=2 ...). */
#define DK_BOARD_LED_RED_PAD    43U   /* PC11, UNVERIFIED */
#define DK_BOARD_LED_GREEN_PAD  44U   /* PC12, UNVERIFIED */
#define DK_BOARD_LED_BLUE_PAD   45U   /* PC13, UNVERIFIED */
#define DK_BOARD_LED_ACTIVE_LOW 1U    /* UNVERIFIED */
#define DK_BOARD_SW1_PAD        92U   /* PF12, UNVERIFIED */
#define DK_BOARD_SW2_PAD        93U   /* PF13, UNVERIFIED */
#define DK_BOARD_SW_ACTIVE_LOW  0U    /* UNVERIFIED */
#define DK_BOARD_POT_ADC_MODULE 1U    /* ADC_1, as ADC_MPC5744P reads it */
#define DK_BOARD_POT_ADC_CH     6U    /* RV1 on ADC_1 AN6, as ADC_MPC5744P reads it */

#endif /* DK_BOARD_H */
