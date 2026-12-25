/*
 * Purpose: MPC5744P peripheral base addresses and register offsets used by dk_hal_mpc5744p.c.
 * Rationale: One table keeps every hardware address in a single reviewable place.
 * Assumptions: Base addresses and register offsets are checked against NXP MPC5744P.h by
 *              tests/test_regs_map.c. Bit values and clock rates are checked per peripheral
 *              against MPC5744PRM Rev 6.1 as each driver is corrected.
 * Reference: Req: HW-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-05, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-06, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-07, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
#ifndef DK_MPC5744P_REGS_H
#define DK_MPC5744P_REGS_H

#include <stdint.h>

#define DK_REG32(a) (*(volatile uint32_t *)(a))
#define DK_REG8(a)  (*(volatile uint8_t *)(a))
#define DK_REG16(a) (*(volatile uint16_t *)(a))

/* SIUL2 */
#define DK_SIUL2_BASE      0xFFFC0000UL
#define DK_SIUL2_MSCR(n)   DK_REG32(DK_SIUL2_BASE + 0x240UL + (4UL * (uint32_t)(n)))
#define DK_SIUL2_IMCR(n)   DK_REG32(DK_SIUL2_BASE + 0xA40UL + (4UL * (uint32_t)(n)))
#define DK_SIUL2_GPDO(n)   DK_REG8(DK_SIUL2_BASE + 0x1300UL + (uint32_t)(n))
#define DK_SIUL2_GPDI(n)   DK_REG8(DK_SIUL2_BASE + 0x1500UL + (uint32_t)(n))
#define DK_MSCR_OBE        0x02000000UL
#define DK_MSCR_IBE        0x00080000UL
#define DK_MSCR_SRC_FULL   0x30000000UL   /* SRC = 3: full drive, no slew control */
#define DK_MSCR_PUE        0x00010000UL   /* bit 15 (RM SIUL2_MSCRn), Pull Enable */
#define DK_MSCR_PUS        0x00020000UL   /* bit 14, Pull Select: 1 = up, 0 = down */
/* Temperature sensor TSENS0 on ADC0 (MPC5744PRM Rev 6.1 Table 35-1 and chapter 37) */
#define DK_TSENS_ADC_MODULE 0U
#define DK_TSENS_ADC_CH     15U            /* TSENS0 */
#define DK_TSENS_BG_CH      10U            /* bandgap reference (PMC) */
#define DK_TSENS_K_ADDR     0x004000C0UL   /* UTEST flash: K1..K4, int16 each (RM Table 5-x) */
/* SWT_0 (MPC5744PRM Rev 6.1, chapter 43) */
#define DK_SWT0_BASE       0xFC050000UL
#define DK_SWT0_CR         DK_REG32(DK_SWT0_BASE + 0x00UL)
#define DK_SWT0_TO         DK_REG32(DK_SWT0_BASE + 0x08UL)
#define DK_SWT0_SR         DK_REG32(DK_SWT0_BASE + 0x10UL)
#define DK_SWT_CR_WEN      0x00000001UL
#define DK_SWT_CR_SLK      0x00000010UL
#define DK_SWT_KEY1        0x0000C520UL
#define DK_SWT_KEY2        0x0000D928UL
#define DK_SWT_SVC1        0x0000A602UL
#define DK_SWT_SVC2        0x0000B480UL
#define DK_SWT_CLK_PER_MS  16000UL   /* 16 MHz IRC */
/* FCCU (MPC5744PRM Addendum Rev 2, chapter 3) */
#define DK_FCCU_BASE       0xFBF58000UL
#define DK_FCCU_CTRL       DK_REG32(DK_FCCU_BASE + 0x00UL)
#define DK_FCCU_CTRLK      DK_REG32(DK_FCCU_BASE + 0x04UL)
#define DK_FCCU_NCFS_CFG0  DK_REG32(DK_FCCU_BASE + 0x4CUL)
#define DK_FCCU_TRANS_LOCK DK_REG32(DK_FCCU_BASE + 0xF0UL)
#define DK_FCCU_KEY_OP1    0x913756AFUL   /* CTRLK: unlock OP1 (enter CONFIG) */
#define DK_FCCU_KEY_OP2    0x825A132BUL   /* CTRLK: unlock OP2 (enter NORMAL) */
#define DK_FCCU_UNLOCK     0x000000BCUL   /* TRANS_LOCK: unlock configuration */
#define DK_FCCU_OPS_MASK   0x000000C0UL   /* CTRL OPS */
#define DK_FCCU_OPS_OK     0x000000C0UL   /* OPS = 11: operation successful */
#define DK_FCCU_NCF_SWT    14U            /* SWT_0 timeout is NCF[14] (RM 7.9.2) */
#define DK_FCCU_NCFS_SHORT 1UL            /* NCFSCx = 01: short functional reset */
/* MC_RGM (base and offsets UNVERIFIED against the reference manual) */
#define DK_RGM_BASE        0xFFFA8000UL
#define DK_RGM_DES         DK_REG32(DK_RGM_BASE + 0x000UL)
#define DK_RGM_FES         DK_REG32(DK_RGM_BASE + 0x300UL)
/* FlexPWM (offsets from MPC5744P.h FlexPWM_SUB_tag; clock per HW-04-2) */
#define DK_PWM_BASE0       0xFBC00000UL
#define DK_PWM_BASE1       0xFFC04000UL
#define DK_PWM_SUB_STRIDE  0x50UL
#define DK_PWM_INIT_OFF    0x02UL
#define DK_PWM_CTRL2_OFF   0x04UL
#define DK_PWM_CTRL1_OFF   0x06UL
#define DK_PWM_VAL1_OFF    0x0AUL
#define DK_PWM_VAL2_OFF    0x0CUL
#define DK_PWM_VAL3_OFF    0x0EUL
#define DK_PWM_VAL4_OFF    0x10UL
#define DK_PWM_VAL5_OFF    0x12UL
#define DK_PWM_DISMAP_OFF  0x22UL
#define DK_PWM_DTCNT0_OFF  0x24UL
#define DK_PWM_DTCNT1_OFF  0x26UL
#define DK_PWM_OUTEN_OFF   0x140UL
#define DK_PWM_MCTRL_OFF   0x148UL
#define DK_PWM_CTRL1_FULL  0x0400U
#define DK_PWM_CTRL1_PRSC_SHIFT 4U
#define DK_PWM_CTRL2_INDEP 0x2000U
#define DK_PWM_CLK_HZ      160000000UL
/* eTimer (MPC5744PRM Rev 6.1, chapter 39) */
#define DK_ETM_BASE0       0xFBC20000UL
#define DK_ETM_BASE1       0xFFC24000UL
#define DK_ETM_BASE2       0xFBC28000UL
#define DK_ETM_CH_STRIDE   0x20UL
#define DK_ETM_CAPT1_OFF   0x04UL
#define DK_ETM_CTRL1_OFF   0x0EUL
#define DK_ETM_STS_OFF     0x14UL
#define DK_ETM_CCCTRL_OFF  0x1CUL
#define DK_ETM_ENBL_OFF    0x10CUL
#define DK_ETM_CTRL1_CAPTURE 0x3800U /* CNTMODE 001, PRISRC 11000 (IP bus /1); add prescale<<8, SECSRC */
#define DK_ETM_CCCTRL_CPT1 0x0021U   /* CPT1MODE = 10 (rising edges, bits 5:4), ARM (bit 0); RM 39.3.15 */
#define DK_ETM_CCCTRL_CPT1_FALL 0x0011U   /* CPT1MODE = 01 (falling edges), ARM */
#define DK_ETM_STS_ICF1    0x0040U
#define DK_ETM_STS_ICF2    0x0080U
#define DK_ETM_CAPT2_OFF   0x06UL
#define DK_ETM_CCCTRL_CPT2_RISE 0x0080U   /* CPT2MODE = 10 (rising edges, bits 7:6) */
#define DK_ETM_CCCTRL_CPT2_FALL 0x0040U   /* CPT2MODE = 01 (falling edges) */
/* PWM output (HW-05-2). Channel offsets and CTRL2 bits: MPC5744PRM Rev 6, 39.3 (bit 0 is the MSB). */
#define DK_ETM_COMP1_OFF   0x00UL
#define DK_ETM_COMP2_OFF   0x02UL
#define DK_ETM_LOAD_OFF    0x08UL
#define DK_ETM_CNTR_OFF    0x0CUL
#define DK_ETM_CTRL2_OFF   0x10UL
#define DK_ETM_CMPLD1_OFF  0x18UL
#define DK_ETM_CMPLD2_OFF  0x1AUL
#define DK_ETM_CTRL1_PWM   0x3840U   /* CNTMODE 001, PRISRC 11000 (IP bus /1; add prescale<<8), LENGTH 1 */
#define DK_ETM_CTRL1_CASC  0xE040U   /* CNTMODE 111 cascaded, LENGTH 1; add (0x10+helper)<<8 for that counter output */
#define DK_ETM_CTRL2_TOGGLE 0x0003U  /* OUTMODE 0011: toggle OFLAG on COMP1 */
#define DK_ETM_CTRL2_OEN   0x8000U   /* drive OFLAG on the pin */
#define DK_ETM_CTRL2_VAL   0x1000U   /* OFLAG value a FORCE writes */
#define DK_ETM_CTRL2_FORCE 0x0800U   /* write OFLAG = VAL; only in OUTMODE 0000 */
#define DK_ETM_CTRL2_OPS   0x0020U   /* invert OFLAG at the pin */
#define DK_ETM_CTRL2_SOFT  0x0000U   /* OUTMODE 0000: software controlled */
#define DK_ETM_CTRL2_ALT   0x0004U   /* OUTMODE 0100: toggle OFLAG using alternating compare registers */
#define DK_ETM_CCCTRL_PWM  0xA800U   /* CLC2 101 (COMP2 <- CMPLD2 on COMP2), CLC1 010 (COMP1 <- CMPLD1 on COMP1) */
/* DSPI_0..3 (MPC5744PRM Rev 6.1 chapter 49; offsets checked by tests/test_regs_map.c) */
#define DK_SPI_BASE0       0xFFE70000UL
#define DK_SPI_BASE1       0xFFE74000UL
#define DK_SPI_BASE2       0xFBE70000UL
#define DK_SPI_BASE3       0xFBE74000UL
#define DK_SPI_MCR_OFF     0x00UL
#define DK_SPI_CTAR0_OFF   0x0CUL
#define DK_SPI_SR_OFF      0x2CUL
#define DK_SPI_PUSHR_OFF   0x34UL
#define DK_SPI_POPR_OFF    0x38UL
#define DK_SPI_MCR_MSTR    0x80000000UL
#define DK_SPI_MCR_PCSIS   0x00FF0000UL   /* all chip selects idle high */
#define DK_SPI_MCR_HALT    0x00000001UL
#define DK_SPI_MCR_CLR_TXF 0x00000800UL
#define DK_SPI_MCR_CLR_RXF 0x00000400UL
#define DK_SPI_SR_TCF      0x80000000UL
#define DK_SPI_SR_RFDF     0x00020000UL
#define DK_SPI_CTAR_FMSZ8  0x38000000UL
#define DK_SPI_CTAR_CPOL   0x04000000UL
#define DK_SPI_CTAR_CPHA   0x02000000UL
#define DK_SPI_CTAR_LSBFE  0x01000000UL
#define DK_SPI_CTAR_PBR_SHIFT 16U
#define DK_CLK_SPI_HZ      (DK_CLK_PBRIDGE_HZ)   /* PBRIDGEx_CLK (dk_clock.h, HW-12-2); DSPI has no own clock */
/* SRX_0 and SRX_1 SENT receivers (MPC5744PRM Rev 6.1 chapter 51 and memory map; offsets checked by
 * tests/test_regs_map.c). m = module, n = channel. */
#define DK_SRX_BASE(m)        (((m) == 0U) ? 0xFFE5C000UL : 0xFBE5C000UL)
#define DK_SRX_GBL_CTRL(m)    DK_REG32(DK_SRX_BASE(m) + 0x00UL)
#define DK_SRX_CHNL_EN(m)     DK_REG32(DK_SRX_BASE(m) + 0x04UL)
#define DK_SRX_FMSG_RDY(m)    DK_REG32(DK_SRX_BASE(m) + 0x0CUL)   /* F_RDY bit n = channel n */
#define DK_SRX_DATA_CTRL1(m)  DK_REG32(DK_SRX_BASE(m) + 0x18UL)
#define DK_SRX_CLK_CTRL(m, n) DK_REG32(DK_SRX_BASE(m) + 0x60UL + (0x10UL * (uint32_t)(n)))
#define DK_SRX_STATUS(m, n)   DK_REG32(DK_SRX_BASE(m) + 0x64UL + (0x10UL * (uint32_t)(n)))
#define DK_SRX_CONFIG(m, n)   DK_REG32(DK_SRX_BASE(m) + 0x68UL + (0x10UL * (uint32_t)(n)))
#define DK_SRX_DATA(m, n)     DK_REG32(DK_SRX_BASE(m) + 0x160UL + (0x18UL * (uint32_t)(n)))
#define DK_SRX_CRC(m, n)      DK_REG32(DK_SRX_BASE(m) + 0x164UL + (0x18UL * (uint32_t)(n)))
#define DK_SRX_TS(m, n)       DK_REG32(DK_SRX_BASE(m) + 0x168UL + (0x18UL * (uint32_t)(n)))
/* CHn_CONFIG fields (RM bit k = 2^(31-k)): FCRC_CHK_OFF 8, CAL_RNG 17, FCRC_TYPE 19, FCRC_SC_EN 20,
 * PAUSE_EN 22, SUCC_CAL_CHK 23 (reset 1), FIL_CNT 24-31 (reset 4). */
#define DK_SRX_CFG_FCRC_OFF   0x00800000UL
#define DK_SRX_CFG_CAL_RNG25  0x00004000UL
#define DK_SRX_CFG_FCRC_LEG   0x00001000UL
#define DK_SRX_CFG_FCRC_SC    0x00000800UL
#define DK_SRX_CFG_PAUSE_EN   0x00000200UL
#define DK_SRX_CFG_RESET      0x00000104UL   /* SUCC_CAL_CHK = 1 (option 1), FIL_CNT = 4 */
#define DK_SRX_GBL_SENT_EN 0x00000001UL
#define DK_SRX_GBL_DBG_FRZ 0x00000004UL
#define DK_SRX_GBL_FAST_CLR 0x00000010UL
#define DK_SRX_TSPRSC_1US  (79UL << 24)      /* 80 MHz / (79 + 1) = 1 MHz time stamp */
#define DK_SRX_COMP_EN     0x00008000UL
/* CH_STATUS fast-message errors: FMSG_OFLW, PP_DIAG, CAL_LEN, CAL_DIAG, NIB_VAL, FMSG_CRC, NUM_EDGES */
#define DK_SRX_ST_FMSG_ERR 0x017B0000UL
#define DK_CLK_SENT_HZ     80000000UL
/* eDMA (MPC5744PRM Rev 6.1, chapter 22; layout checked by tests/test_regs_map.c) */
#define DK_EDMA_BASE       0xFC0A0000UL
#define DK_EDMA_ERR        DK_REG32(DK_EDMA_BASE + 0x2CUL)
#define DK_EDMA_CERR       DK_REG8(DK_EDMA_BASE + 0x1DUL)   /* write channel: clear its ERR bit */
#define DK_EDMA_SSRT       DK_REG8(DK_EDMA_BASE + 0x1EUL)
#define DK_EDMA_CDNE       DK_REG8(DK_EDMA_BASE + 0x1FUL)
#define DK_EDMA_TCD(ch)    (DK_EDMA_BASE + 0x1000UL + (32UL * (uint32_t)(ch)))
#define DK_TCD_SADDR       0x00UL
#define DK_TCD_ATTR_SOFF   0x04UL   /* SMOD/SSIZE/DMOD/DSIZE (16) | SOFF (16) */
#define DK_TCD_NBYTES      0x08UL
#define DK_TCD_SLAST       0x0CUL
#define DK_TCD_DADDR       0x10UL
#define DK_TCD_CITER_DOFF  0x14UL
#define DK_TCD_DLAST       0x18UL
#define DK_TCD_BITER_CSR   0x1CUL
#define DK_TCD_CSR_DONE    0x00000080UL
/* SIUL2 external interrupts (offsets UNVERIFIED against the reference manual) */
#define DK_SIUL2_DISR0     DK_REG32(DK_SIUL2_BASE + 0x010UL)
#define DK_SIUL2_IREER0    DK_REG32(DK_SIUL2_BASE + 0x028UL)
#define DK_SIUL2_IFEER0    DK_REG32(DK_SIUL2_BASE + 0x030UL)

/* PIT */
#define DK_PIT_BASE        0xFFF84000UL
#define DK_PIT_MCR         DK_REG32(DK_PIT_BASE + 0x000UL)
#define DK_PIT_MCR_MDIS    0x00000002UL   /* module disable; FRZ is 0x1 */
#define DK_PIT_LDVAL(c)    DK_REG32(DK_PIT_BASE + 0x100UL + (0x10UL * (uint32_t)(c)))
#define DK_PIT_CVAL(c)     DK_REG32(DK_PIT_BASE + 0x104UL + (0x10UL * (uint32_t)(c)))
#define DK_PIT_TCTRL(c)    DK_REG32(DK_PIT_BASE + 0x108UL + (0x10UL * (uint32_t)(c)))
#define DK_PIT_TFLG(c)     DK_REG32(DK_PIT_BASE + 0x10CUL + (0x10UL * (uint32_t)(c)))

/* STM_0 */
#define DK_STM_BASE        0xFC068000UL
#define DK_STM_CR          DK_REG32(DK_STM_BASE + 0x00UL)
#define DK_STM_CNT         DK_REG32(DK_STM_BASE + 0x04UL)

/* SARADC_0..3, as NXP MPC5744P.h places them */
#define DK_ADC_BASE0       0xFBE00000UL
#define DK_ADC_BASE1       0xFFE04000UL
#define DK_ADC_BASE2       0xFBE08000UL
#define DK_ADC_BASE3       0xFFE0C000UL
#define DK_ADC_MCR_OFF     0x000UL
#define DK_ADC_MSR_OFF     0x004UL
#define DK_ADC_ISR_OFF     0x010UL
#define DK_ADC_NCMR0_OFF   0x0A4UL
#define DK_ADC_CDR_OFF(ch) (0x100UL + (4UL * (uint32_t)(ch)))
#define DK_ADC_MCR_PWDN    0x00000001UL
#define DK_ADC_MCR_NSTART  0x01000000UL
#define DK_ADC_ISR_ECH     0x00000001UL
#define DK_ADC_CDR_VALID   0x00080000UL
#define DK_ADC_CDR_DATA    0x00000FFFUL   /* CDATA right-aligned (MCR.WLSIDE = 0) */
#define DK_ADC_CDR_DATA_L  0x0000FFF0UL   /* CDATA left-aligned (WLSIDE = 1, RM 36.4.x CDR) */
#define DK_ADC_MCR_WLSIDE  0x40000000UL   /* RM ADC_MCR bit 1: 1 = left aligned */
#define DK_ADC_JCMR0_OFF   0x0B4UL        /* injected chain mask */
#define DK_ADC_MCR_JSTART  0x00100000UL
#define DK_ADC_ISR_JECH    0x00000004UL
#define DK_ADC_CTR0_OFF    0x094UL        /* conversion timing, channels 0..31 (RM 36.4.14) */
#define DK_ADC_CALBIST_OFF 0x3A0UL        /* CALBISTREG (RM 36.4.41) */
#define DK_ADC_MCR_ADCLKSEL 0x00000100UL  /* 1: AD_clk = ADC_CLK, 0: ADC_CLK / 2 */
#define DK_ADC_MSR_CALIBRTD 0x80000000UL
#define DK_ADC_CAL_TEST_EN 0x00000001UL
#define DK_ADC_CAL_TEST_FAIL 0x00000008UL
#define DK_ADC_CAL_BUSY    0x00008000UL   /* C_T_BUSY */
#define DK_ADC_INPSAMP_MAX 0xFFUL         /* longest sample phase: 255 AD_clk, for the
                                             high-impedance bandgap and temperature sources */
#define DK_MSCR_APC        0x00400000UL   /* analog pad switch (RM SIUL2_MSCRn bit 9) */

/* FlexCAN_0..2 */
#define DK_CAN_BASE0       0xFFEC0000UL
#define DK_CAN_BASE1       0xFFEC4000UL   /* as NXP MPC5744P.h places them */
#define DK_CAN_BASE2       0xFFEC8000UL
#define DK_CAN_MCR_OFF     0x000UL
#define DK_CAN_CTRL1_OFF   0x004UL
#define DK_CAN_ECR_OFF     0x01CUL   /* TXERRCNT 7..0, RXERRCNT 15..8 */
#define DK_CAN_ESR1_OFF    0x020UL
#define DK_CAN_ESR1_FLTCONF_BUSOFF 0x00000020UL   /* FLTCONF = 1x */
#define DK_CAN_IFLAG1_OFF  0x030UL
#define DK_CAN_RXIMR_OFF(n) (0x880UL + (4UL * (uint32_t)(n)))
#define DK_CAN_MB_OFF(n)   (0x080UL + (16UL * (uint32_t)(n)))
#define DK_CAN_MCR_MDIS    0x80000000UL
#define DK_CAN_MCR_FRZ     0x40000000UL
#define DK_CAN_MCR_HALT    0x10000000UL
#define DK_CAN_MCR_FRZACK  0x01000000UL
#define DK_CAN_MCR_NOTRDY  0x08000000UL
#define DK_CAN_CTRL1_CLKSRC 0x00002000UL   /* 0 = oscillator */
#define DK_CAN_CS_IDE      0x00200000UL
#define DK_CAN_CS_BUSY     0x01000000UL   /* CODE bit 0: mailbox being updated */
#define DK_CAN_MCR_SRXDIS  0x00020000UL
#define DK_CAN_MCR_IRMQ    0x00010000UL
#define DK_CAN_MCR_MAXMB   0x0000007FUL
#define DK_CAN_ESR1_BOFF   0x00000020UL  /* FLTCONF bit 1: bus off */

/* LINFlexD_0..1 */
#define DK_LIN_BASE0       0xFBE84000UL
#define DK_LIN_BASE1       0xFFE90000UL
#define DK_LIN_LINCR1_OFF  0x00UL
#define DK_LIN_LINSR_OFF   0x08UL
#define DK_LIN_UARTCR_OFF  0x10UL
#define DK_LIN_UARTSR_OFF  0x14UL
#define DK_LIN_LINIBRR_OFF 0x28UL
#define DK_LIN_LINFBRR_OFF 0x24UL
#define DK_LIN_BDRL_OFF    0x38UL
#define DK_LIN_LINCR2_OFF  0x30UL        /* LIN-mode bits as MPC5744P.h LINFlexD_LINCR1/LINCR2/LINSR/BIDR */
#define DK_LIN_BIDR_OFF    0x34UL
#define DK_LIN_LINESR_OFF  0x0CUL
#define DK_LIN_LINCR1_INIT 0x00000001UL
#define DK_LIN_LINCR1_MME  0x00000010UL
#define DK_LIN_LINCR2_HTRQ 0x00000100UL
#define DK_LIN_LINCR2_ABRQ 0x00000200UL
#define DK_LIN_LINCR1_MBL13 0x00000300UL  /* master break 13 bits */
#define DK_LIN_LINSR_RMB   0x00000200UL
#define DK_LIN_LINSR_LINS  0x0000F000UL
#define DK_LIN_LINS_INIT   0x00001000UL
#define DK_LIN_LINSR_HRF   0x00000001UL
#define DK_LIN_LINSR_DTF   0x00000002UL
#define DK_LIN_LINSR_DRF   0x00000004UL
#define DK_LIN_BIDR_DIR    0x00000200UL
#define DK_LIN_BIDR_DFL8   0x00001C00UL
#define DK_LIN_BIDR_CCS    0x00000100UL  /* classic checksum (LIN 1.3) */
#define DK_LIN_GCR_OFF     0x8CUL        /* 16 ID filters on both instances (RM Addendum 2.4.10, Table 52-17) */
#define DK_LIN_GCR_STOP    0x00000002UL  /* 2 stop bits */
#define DK_LIN_UARTCR_PCE  0x00000004UL  /* parity enable */
#define DK_LIN_UARTCR_PC0  0x00000008UL  /* with PC1 = 0: odd parity */
#define DK_LIN_BDRM_OFF    0x3CUL
#define DK_LIN_UARTSR_DTF  0x00000002UL
#define DK_LIN_UARTSR_DRF  0x00000004UL
#define DK_LIN_UARTSR_RMB  0x00000200UL
#define DK_LIN_UARTSR_BOF  0x00000080UL
#define DK_LIN_LINIER_OFF  0x04UL
#define DK_LIN_LINIER_DRIE 0x00000004UL  /* data reception complete interrupt (RM 52.4.2) */
#define DK_INTC_BASE       0xFC040000UL
#define DK_INTC_PSR(v)     DK_REG16(DK_INTC_BASE + 0x60UL + (2UL * (uint32_t)(v)))
#define DK_INTC_PSR_CPU0   0x8000U       /* route to processor 0 */
#define DK_INTC_SSCIR(n)   DK_REG8(DK_INTC_BASE + 0x40UL + (uint32_t)(n))   /* RM 21.5.5, n = 0..15 */
#define DK_INTC_SSCIR_SET  0x02U
#define DK_INTC_SSCIR_CLR  0x01U
#define DK_LIN_RXI_VEC0    376U          /* LINFlex_n RXI = 376 + 4n (RM Table 7-20) */
#define DK_UART_RX_PRIO    3U            /* above the FreeRTOS yield (1) and tick (2) */

/* LINFlexD baud clock: HALFSYS_CLK = system clock / 2 (dk_clock.h, HW-12-2; RM Figure 13-3). */
#define DK_CLK_LIN_HZ      (DK_CLK_HALFSYS_HZ)

#endif /* DK_MPC5744P_REGS_H */
