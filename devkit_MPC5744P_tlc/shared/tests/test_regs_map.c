/*
 * Purpose: Check every base address and register offset in dk_mpc5744p_regs.h against the NXP
 *          MPC5744P.h device header (module instance addresses and struct member offsets).
 * Rationale: The HAL addresses were typed by hand; the device header is the reference. Comparing
 *            them on the host catches a wrong address before it reaches a board.
 * Assumptions: Built with a host compiler; only addresses are taken, no register is accessed.
 * Reference: Req: HW-01-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "MPC5744P.h"
#include "dk_mpc5744p_regs.h"

static int g_fail;

static void check(const char *name, uintptr_t got, uintptr_t want)
{
    if (got != want) {
        printf("FAIL %-28s 0x%08lX, header 0x%08lX\n", name, (unsigned long)got, (unsigned long)want);
        g_fail++;
    }
}

#define ADDR(lv)          ((uintptr_t)&(lv))
#define BASE(dk, mod)     check(#dk, (uintptr_t)(dk), ADDR(mod))
#define OFF(dk, tag, mem) check(#dk, (uintptr_t)(dk), (uintptr_t)offsetof(struct tag, mem))
#define REG(dk, lv)       check(#dk, ADDR(dk), ADDR(lv))

int main(void)
{
    /* INTC software set/clear and priority (HW-11-2) */
    BASE(DK_INTC_BASE, INTC_0);
    REG(DK_INTC_SSCIR(1), INTC_0.SSCIR[1]);
    REG(DK_INTC_SSCIR(15), INTC_0.SSCIR[15]);
    REG(DK_INTC_PSR(15), INTC_0.PSR[15]);
    /* SIUL2 */
    BASE(DK_SIUL2_BASE, SIUL2);
    REG(DK_SIUL2_MSCR(0), SIUL2.MSCR[0]);
    REG(DK_SIUL2_MSCR(76), SIUL2.MSCR[76]);
    REG(DK_SIUL2_IMCR(0), SIUL2.IMCR[0]);
    REG(DK_SIUL2_IMCR(173), SIUL2.IMCR[173]);
    REG(DK_SIUL2_GPDO(43), SIUL2.GPDO[43]);
    REG(DK_SIUL2_GPDI(92), SIUL2.GPDI[92]);
    REG(DK_SIUL2_DISR0, SIUL2.DISR0);
    REG(DK_SIUL2_IREER0, SIUL2.IREER0);
    REG(DK_SIUL2_IFEER0, SIUL2.IFEER0);
    /* SWT_0, MC_RGM */
    BASE(DK_SWT0_BASE, SWT_0);
    REG(DK_SWT0_CR, SWT_0.CR);
    REG(DK_SWT0_TO, SWT_0.TO);
    REG(DK_SWT0_SR, SWT_0.SR);
    BASE(DK_FCCU_BASE, FCCU);
    REG(DK_FCCU_CTRL, FCCU.CTRL);
    REG(DK_FCCU_CTRLK, FCCU.CTRLK);
    REG(DK_FCCU_NCFS_CFG0, FCCU.NCFS_CFG[0]);
    REG(DK_FCCU_TRANS_LOCK, FCCU.TRANS_LOCK);
    BASE(DK_RGM_BASE, MC_RGM);
    REG(DK_RGM_DES, MC_RGM.DES);
    REG(DK_RGM_FES, MC_RGM.FES);
    /* FlexPWM */
    BASE(DK_PWM_BASE0, FlexPWM_0);
    BASE(DK_PWM_BASE1, FlexPWM_1);
    OFF(DK_PWM_SUB_STRIDE, FlexPWM_tag, SUB[1]);
    OFF(DK_PWM_INIT_OFF, FlexPWM_tag, SUB[0].INIT);
    OFF(DK_PWM_CTRL1_OFF, FlexPWM_tag, SUB[0].CTRL1);
    OFF(DK_PWM_VAL1_OFF, FlexPWM_tag, SUB[0].VAL1);
    OFF(DK_PWM_CTRL2_OFF, FlexPWM_tag, SUB[0].CTRL2);
    OFF(DK_PWM_VAL2_OFF, FlexPWM_tag, SUB[0].VAL2);
    OFF(DK_PWM_VAL3_OFF, FlexPWM_tag, SUB[0].VAL3);
    OFF(DK_PWM_VAL4_OFF, FlexPWM_tag, SUB[0].VAL4);
    OFF(DK_PWM_VAL5_OFF, FlexPWM_tag, SUB[0].VAL5);
    OFF(DK_PWM_DISMAP_OFF, FlexPWM_tag, SUB[0].DISMAP);
    OFF(DK_PWM_DTCNT0_OFF, FlexPWM_tag, SUB[0].DTCNT0);
    OFF(DK_PWM_DTCNT1_OFF, FlexPWM_tag, SUB[0].DTCNT1);
    OFF(DK_PWM_VAL2_OFF, FlexPWM_tag, SUB[0].VAL2);
    OFF(DK_PWM_VAL3_OFF, FlexPWM_tag, SUB[0].VAL3);
    OFF(DK_PWM_OUTEN_OFF, FlexPWM_tag, OUTEN);
    OFF(DK_PWM_MCTRL_OFF, FlexPWM_tag, MCTRL);
    /* eTimer */
    BASE(DK_ETM_BASE0, ETIMER_0);
    BASE(DK_ETM_BASE1, ETIMER_1);
    BASE(DK_ETM_BASE2, ETIMER_2);
    OFF(DK_ETM_CH_STRIDE, ETIMER_tag, CH[1]);
    OFF(DK_ETM_CAPT1_OFF, ETIMER_tag, CH[0].CAPT1);
    OFF(DK_ETM_CTRL1_OFF, ETIMER_tag, CH[0].CTRL1);
    OFF(DK_ETM_STS_OFF, ETIMER_tag, CH[0].STS);
    OFF(DK_ETM_CCCTRL_OFF, ETIMER_tag, CH[0].CCCTRL);
    OFF(DK_ETM_ENBL_OFF, ETIMER_tag, ENBL);
    OFF(DK_ETM_COMP1_OFF, ETIMER_tag, CH[0].COMP1);
    OFF(DK_ETM_COMP2_OFF, ETIMER_tag, CH[0].COMP2);
    OFF(DK_ETM_LOAD_OFF, ETIMER_tag, CH[0].LOAD);
    OFF(DK_ETM_CNTR_OFF, ETIMER_tag, CH[0].CNTR);
    OFF(DK_ETM_CTRL2_OFF, ETIMER_tag, CH[0].CTRL2);
    OFF(DK_ETM_CMPLD1_OFF, ETIMER_tag, CH[0].CMPLD1);
    OFF(DK_ETM_CMPLD2_OFF, ETIMER_tag, CH[0].CMPLD2);
    /* DSPI */
    BASE(DK_SPI_BASE0, SPI_0);
    BASE(DK_SPI_BASE1, SPI_1);
    BASE(DK_SPI_BASE2, SPI_2);
    BASE(DK_SPI_BASE3, SPI_3);
    OFF(DK_SPI_MCR_OFF, SPI_tag, MCR);
    OFF(DK_SPI_CTAR0_OFF, SPI_tag, MODE.CTAR[0]);
    OFF(DK_SPI_SR_OFF, SPI_tag, SR);
    OFF(DK_SPI_PUSHR_OFF, SPI_tag, PUSHR);
    OFF(DK_SPI_POPR_OFF, SPI_tag, POPR);
    /* SRX_0 and SRX_1 */
    BASE(DK_SRX_BASE(0U), SRX_0);
    BASE(DK_SRX_BASE(1U), SRX_1);
    REG(DK_SRX_GBL_CTRL(0U), SRX_0.GBL_CTRL);
    REG(DK_SRX_CHNL_EN(1U), SRX_1.CHNL_EN);
    REG(DK_SRX_FMSG_RDY(0U), SRX_0.FMSG_RDY);
    REG(DK_SRX_DATA_CTRL1(1U), SRX_1.DATA_CTRL1);
    REG(DK_SRX_CLK_CTRL(0U, 0U), SRX_0.CH[0].CLK_CTRL);
    REG(DK_SRX_CLK_CTRL(1U, 1U), SRX_1.CH[1].CLK_CTRL);
    REG(DK_SRX_STATUS(0U, 1U), SRX_0.CH[1].STATUS);
    REG(DK_SRX_CONFIG(0U, 0U), SRX_0.CH[0].CONFIG);
    REG(DK_SRX_CONFIG(1U, 1U), SRX_1.CH[1].CONFIG);
    REG(DK_SRX_DATA(0U, 0U), SRX_0.CHANNEL[0].FMSG_DATA);
    REG(DK_SRX_DATA(1U, 1U), SRX_1.CHANNEL[1].FMSG_DATA);
    REG(DK_SRX_CRC(0U, 1U), SRX_0.CHANNEL[1].FMSG_CRC);
    REG(DK_SRX_TS(1U, 1U), SRX_1.CHANNEL[1].FMSG_TS);
    /* eDMA */
    BASE(DK_EDMA_BASE, DMA_0);
    REG(DK_EDMA_ERR, DMA_0.ERR);
    REG(DK_EDMA_CERR, DMA_0.CERR);
    REG(DK_EDMA_SSRT, DMA_0.SSRT);
    REG(DK_EDMA_CDNE, DMA_0.CDNE);
    check("DK_EDMA_TCD(0)", DK_EDMA_TCD(0), ADDR(DMA_0.TCD[0]));
    check("DK_EDMA_TCD(5)", DK_EDMA_TCD(5), ADDR(DMA_0.TCD[5]));
    /* PIT, STM */
    BASE(DK_PIT_BASE, PIT_0);
    REG(DK_PIT_MCR, PIT_0.MCR);
    REG(DK_PIT_LDVAL(2), PIT_0.TIMER[2].LDVAL);
    REG(DK_PIT_CVAL(2), PIT_0.TIMER[2].CVAL);
    REG(DK_PIT_TCTRL(2), PIT_0.TIMER[2].TCTRL);
    REG(DK_PIT_TFLG(2), PIT_0.TIMER[2].TFLG);
    BASE(DK_STM_BASE, STM_0);
    REG(DK_STM_CR, STM_0.CR);
    REG(DK_STM_CNT, STM_0.CNT);
    /* SAR ADC */
    BASE(DK_ADC_BASE0, ADC_0);
    BASE(DK_ADC_BASE1, ADC_1);
    BASE(DK_ADC_BASE2, ADC_2);
    BASE(DK_ADC_BASE3, ADC_3);
    OFF(DK_ADC_MCR_OFF, ADC_tag, MCR);
    OFF(DK_ADC_MSR_OFF, ADC_tag, MSR);
    OFF(DK_ADC_ISR_OFF, ADC_tag, ISR);
    OFF(DK_ADC_NCMR0_OFF, ADC_tag, NCMR0);
    OFF(DK_ADC_JCMR0_OFF, ADC_tag, JCMR0);
    OFF(DK_ADC_CTR0_OFF, ADC_tag, CTR0);
    OFF(DK_ADC_CALBIST_OFF, ADC_tag, CALBISTREG);
    OFF(DK_ADC_CDR_OFF(0), ADC_tag, CDR[0]);
    OFF(DK_ADC_CDR_OFF(15), ADC_tag, CDR[15]);
    /* FlexCAN */
    BASE(DK_CAN_BASE0, CAN_0);
    BASE(DK_CAN_BASE1, CAN_1);
    BASE(DK_CAN_BASE2, CAN_2);
    OFF(DK_CAN_MCR_OFF, CAN_tag, MCR);
    OFF(DK_CAN_CTRL1_OFF, CAN_tag, CTRL1);
    OFF(DK_CAN_ECR_OFF, CAN_tag, ECR);
    OFF(DK_CAN_ESR1_OFF, CAN_tag, ESR1);
    OFF(DK_CAN_IFLAG1_OFF, CAN_tag, IFLAG1);
    OFF(DK_CAN_MB_OFF(0), CAN_tag, MB[0]);
    OFF(DK_CAN_MB_OFF(31), CAN_tag, MB[31]);
    OFF(DK_CAN_RXIMR_OFF(16), CAN_tag, RXIMR[16]);
    /* LINFlexD */
    BASE(DK_LIN_BASE0, LINFlexD_0);
    BASE(DK_LIN_BASE1, LINFlexD_1);
    OFF(DK_LIN_LINCR1_OFF, LINFlexD_tag, LINCR1);
    OFF(DK_LIN_LINSR_OFF, LINFlexD_tag, LINSR);
    OFF(DK_LIN_LINESR_OFF, LINFlexD_tag, LINESR);
    OFF(DK_LIN_UARTCR_OFF, LINFlexD_tag, UARTCR);
    OFF(DK_LIN_UARTSR_OFF, LINFlexD_tag, UARTSR);
    OFF(DK_LIN_LINFBRR_OFF, LINFlexD_tag, LINFBRR);
    OFF(DK_LIN_LINIBRR_OFF, LINFlexD_tag, LINIBRR);
    OFF(DK_LIN_LINCR2_OFF, LINFlexD_tag, LINCR2);
    OFF(DK_LIN_BIDR_OFF, LINFlexD_tag, BIDR);
    OFF(DK_LIN_BDRL_OFF, LINFlexD_tag, BDRL);
    OFF(DK_LIN_BDRM_OFF, LINFlexD_tag, BDRM);
    OFF(DK_LIN_GCR_OFF, LINFlexD_tag, GCR);

    printf("%s: %d register map mismatch(es)\n", (g_fail == 0) ? "PASS" : "FAIL", g_fail);
    return (g_fail == 0) ? 0 : 1;
}
