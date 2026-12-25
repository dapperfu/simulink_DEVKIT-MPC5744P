/*
 * Purpose: MPC5744P implementation of dk_hal.h for target builds (polling mode).
 * Rationale: Same C interface as the host model so generated code links unchanged (SIL-002-1).
 *            Every wait is bounded by DK_SPIN_MAX iterations and returns DK_E_TIMEOUT (DP-010).
 * Assumptions: Clocks, modes and pad muxing for CAN/LIN are set by startup code (HW-12, open).
 *              Register addresses are UNVERIFIED (dk_mpc5744p_regs.h, OI-04).
 * Constraints: No heap; static state only (DP-010-1). Interrupt and DMA modes are open (HW-11).
 * Reference: Req: HW-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-05, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-06, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-07, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: DP-010, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: DP-010-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Verification: PENDING
 */
#include "dk_hal.h"
#include "dk_clock.h"
#include "dk_mpc5744p_regs.h"
#include "dk_pins_gen.h"
#include "dk_adc_gen.h"
#include "dk_periph_gen.h"
#include "dk_can_timing.h"
#include "dk_spi_timing.h"

#define DK_SPIN_MAX 100000UL
#define DK_CAN_TX_MB0 8U
#define DK_CAN_TX_MBS 8U
#define DK_CAN_RX_MB0 16U
#define DK_CAN_RX_MBS 16U

static uint8_t g_dir[DK_GPIO_PAD_MAX + 1U];
static uint8_t g_cfg[DK_GPIO_PAD_MAX + 1U];
static uint8_t g_adc_on[DK_ADC_MODULES];
static uint8_t g_can_on[DK_CAN_MODULES];
static uint8_t g_uart_on[DK_UART_INSTANCES];
static uint8_t g_lin_on[DK_UART_INSTANCES];
static uint32_t g_pit_period[DK_PIT_CHANNELS];
static uint32_t g_can_rx_id[DK_CAN_MODULES][DK_CAN_RX_MBS];
static uint32_t g_can_rx_mask[DK_CAN_MODULES][DK_CAN_RX_MBS];
static uint8_t g_can_rx_ext[DK_CAN_MODULES][DK_CAN_RX_MBS];
static uint8_t g_can_rx_used[DK_CAN_MODULES];
static uint8_t g_can_run[DK_CAN_MODULES];
static uint32_t g_can_rate[DK_CAN_MODULES];

static const uint32_t k_adc[DK_ADC_MODULES] = { DK_ADC_BASE0, DK_ADC_BASE1, DK_ADC_BASE2, DK_ADC_BASE3 };
static const uint32_t k_can[DK_CAN_MODULES] = { DK_CAN_BASE0, DK_CAN_BASE1, DK_CAN_BASE2 };
/* FlexCAN and LINFlexD TX/RX pads: k_can_pins and k_lin_pins in dk_periph_gen.h, generated from
 * the RM pin table with the board's choice of pads, the same data the pin interlock checks (HW-01-4). */
static const uint32_t k_lin[DK_UART_INSTANCES] = { DK_LIN_BASE0, DK_LIN_BASE1 };
static uint32_t g_lin_baud[DK_UART_INSTANCES];
static uint8_t g_lin_fmt[DK_UART_INSTANCES];   /* UART format, or LIN classic flag */

/* Route one LINFlexD instance's TXD/RXD pads (HW-01-2). */
/*
 * Purpose: Route LINFlexD TX/RX pads, optionally to the alternate LINFlexD_1 pads PF14/PF15.
 * Rationale: The design pin map (IRS001) puts the UART on J3-14 (PF14) and J3-16 (PF15), not on
 *            the OpenSDA pads PD9/PD12. PF14 MSCR SSS 1 = LIN1_TXD; PF15 is LIN1_RXD through
 *            IMCR 166 SSS 3 (shared/blocks/pins.json).
 * Reference: Req: IRS001, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
static const dk_txrx_pins_t k_lin1_alt_pins = { 94U, 1U, 95U, 166U, 3U };   /* TX PF14, RX PF15 */

static void lin_route(uint8_t instance, uint8_t alt)
{
    const dk_txrx_pins_t *p = ((alt != 0U) && (instance == 1U)) ? &k_lin1_alt_pins : &k_lin_pins[instance];
    DK_SIUL2_MSCR(p->tx_pad) = DK_MSCR_SRC_FULL | DK_MSCR_OBE | p->tx_sss;
    DK_SIUL2_MSCR(p->rx_pad) = DK_MSCR_IBE;
    DK_SIUL2_IMCR(p->rx_imcr) = p->rx_sss;
}

dk_status_t dk_gpio_init(uint16_t pad, dk_dir_t dir, dk_pull_t pull, uint8_t init_level)
{
    uint32_t mscr = 0UL;
    if ((pad > DK_GPIO_PAD_MAX) || (pull > DK_PULL_DOWN) || (dir > DK_DIR_OUT)) { return DK_E_PARAM; }
    if (dir == DK_DIR_OUT) {
        DK_SIUL2_GPDO(pad) = (uint8_t)(init_level != 0U);   /* defined level before enabling the driver */
        mscr = DK_MSCR_OBE | DK_MSCR_IBE;
    } else {
        mscr = DK_MSCR_IBE;
        if (pull == DK_PULL_UP) { mscr |= DK_MSCR_PUE | DK_MSCR_PUS; }
        if (pull == DK_PULL_DOWN) { mscr |= DK_MSCR_PUE; }
    }
    DK_SIUL2_MSCR(pad) = mscr;
    g_dir[pad] = (uint8_t)dir;
    g_cfg[pad] = 1U;
    return DK_OK;
}

dk_status_t dk_gpio_write(uint16_t pad, uint8_t level)
{
    if (pad > DK_GPIO_PAD_MAX) { return DK_E_PARAM; }
    if ((g_cfg[pad] == 0U) || (g_dir[pad] != (uint8_t)DK_DIR_OUT)) { return DK_E_DIR; }
    DK_SIUL2_GPDO(pad) = (uint8_t)(level != 0U);
    return DK_OK;
}

dk_status_t dk_gpio_read(uint16_t pad, uint8_t *level)
{
    if ((pad > DK_GPIO_PAD_MAX) || (level == 0)) { return DK_E_PARAM; }
    if (g_cfg[pad] == 0U) { return DK_E_DIR; }
    *level = (uint8_t)(DK_SIUL2_GPDI(pad) & 1U);
    return DK_OK;
}

/*
 * Purpose: Power up one SAR ADC, calibrate it, then set it up as its ADC Config block says.
 * Rationale: RM 36.5.10.1: calibrate after every power-up at AD_clk = 40 MHz (ADCLKSEL = 0 halves
 *            the 80 MHz ADC_CLK). Then, powered down again as MCR requires for these fields, set
 *            ADCLKSEL (AD_clk 80 or 40 MHz), WLSIDE (result alignment) and CTR0.INPSAMP (sample
 *            phase) from the configuration (HW-03-2), and power up.
 * Assumptions: ADC_CLK is 80 MHz (dk_rt_board.c). CTR0 times channels 0..31 (RM 36.4.14).
 * Constraints: A failed calibration returns DK_E_DEVICE and leaves the module off. The module is
 *              set up once; its one Config block gives every user the same settings.
 * Reference: Req: HW-03-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: Req: HW-03-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, 36.4.1 ADC_MCR (WLSIDE, ADCLKSEL), 36.4.14 CTR0, 36.5.11
 */
static uint8_t g_adc_left[DK_ADC_MODULES];

static dk_status_t adc_wait(uint32_t addr, uint32_t mask)
{
    uint32_t spin = 0UL;
    while (((DK_REG32(addr) & mask) != 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
    return (spin < DK_SPIN_MAX) ? DK_OK : DK_E_TIMEOUT;
}

dk_status_t dk_adc_init(uint8_t module, const dk_adc_cfg_t *cfg)
{
    uint32_t b;
    if ((module >= DK_ADC_MODULES) || (cfg == 0)) { return DK_E_PARAM; }
    if ((cfg->clock > DK_ADC_CLK_40MHZ) || (cfg->sample < DK_ADC_SAMPLE_MIN) || (cfg->align > DK_ADC_ALIGN_LEFT)) { return DK_E_PARAM; }
    if (g_adc_on[module] != 0U) { return DK_OK; }          /* shared module initialized once (DP-009) */
    b = k_adc[module];
    DK_REG32(b + DK_ADC_MCR_OFF) |= DK_ADC_MCR_PWDN;          /* calibration at 40 MHz */
    DK_REG32(b + DK_ADC_MCR_OFF) &= ~DK_ADC_MCR_ADCLKSEL;
    DK_REG32(b + DK_ADC_MCR_OFF) &= ~DK_ADC_MCR_PWDN;
    DK_REG32(b + DK_ADC_CALBIST_OFF) |= DK_ADC_CAL_TEST_EN;
    if (adc_wait(b + DK_ADC_CALBIST_OFF, DK_ADC_CAL_BUSY) != DK_OK) { return DK_E_TIMEOUT; }
    if ((DK_REG32(b + DK_ADC_MSR_OFF) & DK_ADC_MSR_CALIBRTD) == 0UL) { return DK_E_DEVICE; }
    DK_REG32(b + DK_ADC_MCR_OFF) |= DK_ADC_MCR_PWDN;          /* configured settings */
    if (cfg->clock == DK_ADC_CLK_80MHZ) { DK_REG32(b + DK_ADC_MCR_OFF) |= DK_ADC_MCR_ADCLKSEL; }
    if (cfg->align == DK_ADC_ALIGN_LEFT) { DK_REG32(b + DK_ADC_MCR_OFF) |= DK_ADC_MCR_WLSIDE; }
    else { DK_REG32(b + DK_ADC_MCR_OFF) &= ~DK_ADC_MCR_WLSIDE; }
    DK_REG32(b + DK_ADC_CTR0_OFF) = cfg->sample;
    DK_REG32(b + DK_ADC_MCR_OFF) &= ~DK_ADC_MCR_PWDN;
    if (adc_wait(b + DK_ADC_MSR_OFF, 0x7UL) != DK_OK) { return DK_E_TIMEOUT; }   /* ADCSTATUS idle */
    g_adc_left[module] = (uint8_t)(cfg->align == DK_ADC_ALIGN_LEFT);
    g_adc_on[module] = 1U;
    return DK_OK;
}

/* The result as configured: CDATA right-aligned in 11:0 or left-aligned in 15:4 (RM CDR). */
static uint16_t adc_data(uint8_t module, uint32_t cdr)
{
    return (uint16_t)(cdr & ((g_adc_left[module] != 0U) ? DK_ADC_CDR_DATA_L : DK_ADC_CDR_DATA));
}

/*
 * Purpose: Accept only channels that exist on this ADC module and switch their pad to analog.
 * Rationale: RM Table 35-1 lists the usable channels; an external channel's pad needs MSCR[APC]
 *            set before it can be sampled. The table is generated from the RM (dk_adc_gen.h).
 * Reference: Req: HW-03-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
dk_status_t dk_adc_channel_init(uint8_t module, uint8_t channel)
{
    uint16_t pad;
    if ((module >= DK_ADC_MODULES) || (channel >= DK_ADC_CHANNELS)) { return DK_E_PARAM; }
    pad = k_adc_pad[module][channel];
    if (pad == DK_ADC_PAD_NONE) { return DK_E_PARAM; }
    if (pad != DK_ADC_PAD_INTERNAL) { DK_SIUL2_MSCR(pad) = DK_MSCR_APC; }
    return DK_OK;
}

static dk_status_t adc_convert(uint8_t module, uint8_t channel, uint32_t *cdr)
{
    uint32_t b = k_adc[module];
    uint32_t spin = 0UL;
    DK_REG32(b + DK_ADC_NCMR0_OFF) = (1UL << channel);
    DK_REG32(b + DK_ADC_ISR_OFF) = DK_ADC_ISR_ECH;
    DK_REG32(b + DK_ADC_MCR_OFF) |= DK_ADC_MCR_NSTART;
    while (((DK_REG32(b + DK_ADC_ISR_OFF) & DK_ADC_ISR_ECH) == 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
    if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
    *cdr = DK_REG32(b + DK_ADC_CDR_OFF(channel));
    return ((*cdr & DK_ADC_CDR_VALID) != 0UL) ? DK_OK : DK_E_DEVICE;
}

dk_status_t dk_adc_read(uint8_t module, uint8_t channel, uint16_t *raw)
{
    uint32_t cdr = 0UL;
    dk_status_t s;
    if ((module >= DK_ADC_MODULES) || (channel >= DK_ADC_CHANNELS) || (raw == 0)) { return DK_E_PARAM; }
    if (g_adc_on[module] == 0U) { return DK_E_DEVICE; }
    s = adc_convert(module, channel, &cdr);
    if (s == DK_OK) { *raw = adc_data(module, cdr); }
    return s;
}

/*
 * Purpose: Free-running PIT_0 channel for the PIT Counter block.
 * Rationale: Channel 0 drives the base-rate tick (dk_rt_baremetal.c, FreeRTOS port), so it is
 *            refused; PIT_MCR is changed read-modify-write so the runtime's FRZ (stop in debug)
 *            stays set.
 * Reference: Req: HW-05-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
dk_status_t dk_pit_init(uint8_t channel, uint32_t period_ticks)
{
    if ((channel == DK_PIT_CH_TICK) || (channel >= DK_PIT_CHANNELS) || (period_ticks == 0U)) { return DK_E_PARAM; }
    DK_PIT_MCR &= ~DK_PIT_MCR_MDIS;                         /* module on; keep FRZ */
    DK_PIT_TCTRL(channel) = 0UL;
    DK_PIT_LDVAL(channel) = period_ticks - 1UL;
    DK_PIT_TCTRL(channel) = 1UL;                            /* TEN */
    g_pit_period[channel] = period_ticks;
    return DK_OK;
}

dk_status_t dk_pit_read(uint8_t channel, uint32_t *elapsed)
{
    if ((channel == DK_PIT_CH_TICK) || (channel >= DK_PIT_CHANNELS) || (elapsed == 0)) { return DK_E_PARAM; }
    if (g_pit_period[channel] == 0U) { return DK_E_DEVICE; }
    *elapsed = (g_pit_period[channel] - 1UL) - DK_PIT_CVAL(channel); /* down counter */
    return DK_OK;
}

dk_status_t dk_stm_init(void)
{
    DK_STM_CR = 0x00000001UL;                               /* TEN, prescale 1 */
    return DK_OK;
}

dk_status_t dk_stm_read(uint32_t *count)
{
    if (count == 0) { return DK_E_PARAM; }
    *count = DK_STM_CNT;
    return DK_OK;
}

static uint32_t can_id_word(uint32_t id, uint8_t ext)
{
    return (ext != 0U) ? (id & 0x1FFFFFFFUL) : ((id & 0x7FFUL) << 18);
}

static uint32_t can_id_mask(uint32_t mask, uint8_t ext)
{
    return (ext != 0U) ? (mask & 0x1FFFFFFFUL) : ((mask & 0x7FFUL) << 18);
}

/*
 * Purpose: Configure a FlexCAN module and leave it in Freeze until its first transfer.
 * Rationale: RXIMR and RX mailbox filters may only be written in Freeze (RM 45.3.19), so every
 *            block registers its filter in its init step (dk_can_rx_filter) and the module leaves
 *            Freeze on the first dk_can_tx/dk_can_rx, after all init steps have run. A second
 *            block asking for a different bit rate on the same module is refused.
 * Assumptions: CTRL1.CLKSRC = 0 (40 MHz oscillator) is written while the module is still disabled.
 * Reference: Req: HW-06-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 45 (FlexCAN): MCR, RXIMRn and Freeze mode
 */
dk_status_t dk_can_init(uint8_t module, uint32_t bitrate)
{
    uint32_t b;
    uint32_t ctrl1 = 0UL;
    uint32_t spin = 0UL;
    uint32_t i;
    if (module >= DK_CAN_MODULES) { return DK_E_PARAM; }
    if (dk_can_bit_timing(bitrate, &ctrl1) != 0) { return DK_E_PARAM; }
    if (g_can_on[module] != 0U) { return (g_can_rate[module] == bitrate) ? DK_OK : DK_E_PARAM; }
    b = k_can[module];
    DK_REG32(b + DK_CAN_CTRL1_OFF) &= ~DK_CAN_CTRL1_CLKSRC;          /* MDIS=1 at reset */
    DK_REG32(b + DK_CAN_MCR_OFF) &= ~DK_CAN_MCR_MDIS;
    DK_REG32(b + DK_CAN_MCR_OFF) |= DK_CAN_MCR_FRZ | DK_CAN_MCR_HALT;
    while (((DK_REG32(b + DK_CAN_MCR_OFF) & DK_CAN_MCR_FRZACK) == 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
    if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
    DK_REG32(b + DK_CAN_CTRL1_OFF) = ctrl1;
    for (i = 0UL; i < 32UL; i++) {
        DK_REG32(b + DK_CAN_MB_OFF(i)) = 0UL;
        DK_REG32(b + DK_CAN_MB_OFF(i) + 4UL) = 0UL;
        DK_REG32(b + DK_CAN_RXIMR_OFF(i)) = 0xFFFFFFFFUL;
    }
    DK_REG32(b + DK_CAN_MCR_OFF) = (DK_REG32(b + DK_CAN_MCR_OFF) & ~DK_CAN_MCR_MAXMB) | DK_CAN_MCR_IRMQ | DK_CAN_MCR_SRXDIS | 31UL;
    if (k_can_pins[module].tx_pad != 0xFFFFU) {                        /* route TX/RX to the pads */
        DK_SIUL2_MSCR(k_can_pins[module].tx_pad) = DK_MSCR_SRC_FULL | DK_MSCR_OBE | k_can_pins[module].tx_sss;
        DK_SIUL2_MSCR(k_can_pins[module].rx_pad) = DK_MSCR_IBE;
        DK_SIUL2_IMCR(k_can_pins[module].rx_imcr) = k_can_pins[module].rx_sss;
    }
    g_can_on[module] = 1U;
    g_can_run[module] = 0U;
    g_can_rate[module] = bitrate;
    g_can_rx_used[module] = 0U;
    return DK_OK;
}

/* Leave Freeze; FRZACK and NOTRDY clear once the module has synchronized to the bus. */
static dk_status_t can_start(uint8_t module)
{
    uint32_t b = k_can[module];
    uint32_t spin = 0UL;
    if (g_can_run[module] != 0U) { return DK_OK; }
    DK_REG32(b + DK_CAN_MCR_OFF) &= ~(DK_CAN_MCR_FRZ | DK_CAN_MCR_HALT);
    while (((DK_REG32(b + DK_CAN_MCR_OFF) & (DK_CAN_MCR_FRZACK | DK_CAN_MCR_NOTRDY)) != 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
    if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
    g_can_run[module] = 1U;
    return DK_OK;
}

/*
 * Purpose: Register one RX mailbox filter (id, mask, standard or extended) while in Freeze.
 * Rationale: Blocks with the same (id, mask, ext) share one mailbox; a new filter after the module
 *            has started returns DK_E_BUSY instead of writing RXIMR outside Freeze.
 * Reference: Req: HW-06-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static uint8_t can_slot(uint8_t module, uint32_t id, uint32_t mask, uint8_t ext)
{
    uint8_t i;
    for (i = 0U; i < g_can_rx_used[module]; i++) {
        if ((g_can_rx_id[module][i] == id) && (g_can_rx_mask[module][i] == mask) && (g_can_rx_ext[module][i] == ext)) { return i; }
    }
    return 0xFFU;
}

dk_status_t dk_can_rx_filter(uint8_t module, uint32_t id, uint32_t mask, uint8_t extended)
{
    uint32_t b;
    uint32_t mb;
    uint8_t slot;
    uint32_t idmax = (extended != 0U) ? 0x1FFFFFFFUL : 0x7FFUL;
    if ((module >= DK_CAN_MODULES) || (id > idmax) || (mask > idmax)) { return DK_E_PARAM; }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    if (can_slot(module, id, mask, extended) != 0xFFU) { return DK_OK; }
    if (g_can_run[module] != 0U) { return DK_E_BUSY; }                 /* RXIMR only in Freeze */
    if (g_can_rx_used[module] >= DK_CAN_RX_MBS) { return DK_E_BUSY; }
    b = k_can[module];
    slot = g_can_rx_used[module]++;
    g_can_rx_id[module][slot] = id;
    g_can_rx_mask[module][slot] = mask;
    g_can_rx_ext[module][slot] = extended;
    mb = b + DK_CAN_MB_OFF(DK_CAN_RX_MB0 + slot);
    /* RXIMR covers the ID bits; with CTRL2.EACEN = 0 (reset) IDE is always compared (RM 45.4.10) */
    DK_REG32(b + DK_CAN_RXIMR_OFF(DK_CAN_RX_MB0 + slot)) = can_id_mask(mask, extended);
    DK_REG32(mb + 4UL) = can_id_word(id, extended);
    DK_REG32(mb) = (0x04UL << 24) | ((extended != 0U) ? DK_CAN_CS_IDE : 0UL);   /* RX EMPTY */
    return DK_OK;
}


/*
 * Purpose: Claim a free FlexCAN TX mailbox (MB 8..15) for one frame.
 * Rationale: Several blocks, and the XCP server's DTO, transmit on one module in the same step;
 *            with a single mailbox every frame after the first was rejected as busy.
 * Constraints: Rate tasks can preempt each other, so the scan and the claim run with external
 *              interrupts masked (MSR[EE]); the window is a few register accesses.
 * Reference: Req: XCP-012-2, plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md
 */
static uint32_t can_tx_claim(uint32_t b)
{
    uint32_t msr;
    uint32_t i;
    uint32_t mb = 0UL;
    __asm__ volatile ("mfmsr %0" : "=r" (msr));
    __asm__ volatile ("wrteei 0" ::: "memory");
    for (i = 0UL; (i < DK_CAN_TX_MBS) && (mb == 0UL); i++) {
        uint32_t m = b + DK_CAN_MB_OFF(DK_CAN_TX_MB0 + i);
        if (((DK_REG32(m) >> 24) & 0xFUL) != 0xCUL) {                  /* not TX DATA (pending) */
            DK_REG32(m) = 0x08UL << 24;                                /* TX INACTIVE: claimed */
            mb = m;
        }
    }
    __asm__ volatile ("wrtee %0" :: "r" (msr) : "memory");
    return mb;
}

dk_status_t dk_can_tx(uint8_t module, uint32_t id, uint8_t extended, uint8_t dlc, const uint8_t data[8])
{
    uint32_t b;
    uint32_t mb;
    uint32_t cs;
    if ((module >= DK_CAN_MODULES) || (dlc > 8U) || (data == 0) || (id > ((extended != 0U) ? 0x1FFFFFFFUL : 0x7FFUL))) {
        return DK_E_PARAM;
    }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    if (can_start(module) != DK_OK) { return DK_E_TIMEOUT; }
    b = k_can[module];
    if ((DK_REG32(b + DK_CAN_ESR1_OFF) & DK_CAN_ESR1_BOFF) != 0UL) { return DK_E_BUSOFF; }
    mb = can_tx_claim(b);
    if (mb == 0UL) { return DK_E_BUSY; }                               /* all TX mailboxes pending */
    DK_REG32(mb + 4UL) = can_id_word(id, extended);
    DK_REG32(mb + 8UL) = ((uint32_t)data[0] << 24) | ((uint32_t)data[1] << 16) | ((uint32_t)data[2] << 8) | data[3];
    DK_REG32(mb + 12UL) = ((uint32_t)data[4] << 24) | ((uint32_t)data[5] << 16) | ((uint32_t)data[6] << 8) | data[7];
    cs = (0x0CUL << 24) | ((uint32_t)dlc << 16);
    if (extended != 0U) { cs |= (1UL << 21) | (1UL << 22); }           /* IDE, SRR */
    DK_REG32(mb) = cs;
    return DK_OK;
}

/*
 * Purpose: Read the newest frame of one RX filter.
 * Rationale: A filter not registered yet is registered here while the module is still in Freeze
 *            (first step and XCP); afterwards it must have been registered at init. The
 *            mailbox is read only when its CODE is not BUSY, and the TIMER read releases the lock.
 * Reference: Req: HW-06-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 45 (FlexCAN): receive process and RX mailbox codes
 */
dk_status_t dk_can_rx(uint8_t module, uint32_t id, uint32_t mask, uint8_t extended, uint8_t data[8], uint8_t *dlc, uint8_t *fresh)
{
    uint32_t b;
    uint32_t mb;
    uint32_t cs;
    uint32_t spin = 0UL;
    uint8_t slot;
    dk_status_t s;
    if ((module >= DK_CAN_MODULES) || (data == 0) || (dlc == 0) || (fresh == 0)) { return DK_E_PARAM; }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    *fresh = 0U;
    slot = can_slot(module, id, mask, extended);
    if (slot == 0xFFU) {
        s = dk_can_rx_filter(module, id, mask, extended);
        if (s != DK_OK) { return s; }
        slot = can_slot(module, id, mask, extended);
    }
    if (can_start(module) != DK_OK) { return DK_E_TIMEOUT; }
    b = k_can[module];
    mb = b + DK_CAN_MB_OFF(DK_CAN_RX_MB0 + slot);
    if ((DK_REG32(b + DK_CAN_IFLAG1_OFF) & (1UL << (DK_CAN_RX_MB0 + slot))) == 0UL) {
        return ((DK_REG32(b + DK_CAN_ESR1_OFF) & DK_CAN_ESR1_BOFF) != 0UL) ? DK_E_BUSOFF : DK_OK;
    }
    cs = DK_REG32(mb);
    while (((cs & DK_CAN_CS_BUSY) != 0UL) && (spin < DK_SPIN_MAX)) { cs = DK_REG32(mb); spin++; }  /* being filled */
    if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
    *dlc = (uint8_t)((cs >> 16) & 0xFUL);
    if (*dlc > 8U) { *dlc = 8U; }
    {
        uint32_t w0 = DK_REG32(mb + 8UL);
        uint32_t w1 = DK_REG32(mb + 12UL);
        data[0] = (uint8_t)(w0 >> 24); data[1] = (uint8_t)(w0 >> 16); data[2] = (uint8_t)(w0 >> 8); data[3] = (uint8_t)w0;
        data[4] = (uint8_t)(w1 >> 24); data[5] = (uint8_t)(w1 >> 16); data[6] = (uint8_t)(w1 >> 8); data[7] = (uint8_t)w1;
    }
    (void)DK_REG32(b + 0x08UL);                                        /* TIMER read unlocks the mailbox */
    DK_REG32(b + DK_CAN_IFLAG1_OFF) = 1UL << (DK_CAN_RX_MB0 + slot);
    *fresh = 1U;                                                       /* FULL or OVERRUN both carry data */
    return (((cs >> 24) & 0xFUL) == 0x6UL) ? DK_E_OVERFLOW : DK_OK;
}

/* UART receive ring per instance (HW-07-2); filled and drained below dk_uart_tx */
typedef struct {
    uint8_t data[DK_UART_RING];
    volatile uint8_t head;      /* written by the producer */
    volatile uint8_t tail;      /* written by the consumer */
    volatile uint32_t lost;     /* bytes dropped by the producer (ring full or BOF) */
    uint32_t lost_seen;
} dk_uart_ring_t;
static dk_uart_ring_t g_uart_ring[DK_UART_INSTANCES];
static void uart_fill_masked(uint8_t instance);

/*
 * Purpose: LINFlexD_1 as a UART to the PC (OpenSDA): 8 data bits, parity and stop bits from the
 *          UART Config block.
 * Rationale: LINFlexD_0 drives the LIN transceiver and is LIN only; the vendor examples use
 *            LINFlexD_1 on PD9/PD12 for the PC link. One baud and format per instance: a second
 *            block asking for another is refused instead of silently retiming the first. With
 *            parity, WL = 01 gives 8 data bits plus the parity bit (RM Table UARTCR WL1/WL0).
 * Assumptions: Baud clock HALFSYS_CLK = 80 MHz (RM Figure 2-8 with the 160 MHz system clock);
 *              UARTCR/UARTSR bits as MPC5744P.h LINFlexD_UARTCR/UARTSR.
 * Reference: Req: HW-07-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 48 (LINFlexD), UART mode
 */
dk_status_t dk_uart_init(uint8_t instance, uint32_t baud, uint8_t format)
{
    uint32_t b;
    uint32_t div16;
    uint32_t cr;
    uint32_t spin = 0UL;
    uint8_t parity = (uint8_t)(format & 3U);
    if ((instance != DK_UART_INSTANCE) || (baud < 1200U) || (baud > 2000000U) ||
        (parity > DK_UART_PARITY_ODD) || ((format & 0xF0U) != 0U)) { return DK_E_PARAM; }
    if (g_uart_on[instance] != 0U) {
        return ((g_lin_baud[instance] == baud) && (g_lin_fmt[instance] == format)) ? DK_OK : DK_E_PARAM;
    }
    lin_route(instance, (uint8_t)((format & DK_UART_ALT_PINS) != 0U));
    b = k_lin[instance];
    DK_REG32(b + DK_LIN_LINCR1_OFF) = 0x00000001UL;                  /* INIT */
    while ((((DK_REG32(b + DK_LIN_LINSR_OFF) >> 12) & 0xFUL) != 1UL) && (spin < DK_SPIN_MAX)) { spin++; }
    if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
    DK_REG32(b + DK_LIN_GCR_OFF) = ((format & 4U) != 0U) ? DK_LIN_GCR_STOP : 0UL;   /* INIT mode only */
    DK_REG32(b + DK_LIN_UARTCR_OFF) = 0x00000001UL;                  /* UART mode first */
    cr = 0x00000001UL | 0x00000002UL | 0x00000010UL | 0x00000020UL;  /* UART, WL0 (8 bits), TX, RX */
    if (parity != DK_UART_PARITY_NONE) { cr |= DK_LIN_UARTCR_PCE; }
    if (parity == DK_UART_PARITY_ODD) { cr |= DK_LIN_UARTCR_PC0; }
    DK_REG32(b + DK_LIN_UARTCR_OFF) = cr;
    div16 = (DK_CLK_LIN_HZ + (baud / 2UL)) / baud;                    /* 16 x fractional divider */
    DK_REG32(b + DK_LIN_LINIBRR_OFF) = div16 / 16UL;
    DK_REG32(b + DK_LIN_LINFBRR_OFF) = div16 % 16UL;
    DK_REG32(b + DK_LIN_LINCR1_OFF) = 0UL;                            /* leave INIT */
    g_uart_ring[instance].head = 0U;
    g_uart_ring[instance].tail = 0U;
    g_uart_ring[instance].lost_seen = g_uart_ring[instance].lost;
    /* HW-07-2: each received byte raises LINFlex_n RXI; dk_uart_rx_isr1 fills the ring */
    DK_INTC_PSR(DK_LIN_RXI_VEC0 + (4U * (uint32_t)instance)) = (uint16_t)(DK_INTC_PSR_CPU0 | DK_UART_RX_PRIO);
    DK_REG32(b + DK_LIN_LINIER_OFF) = DK_LIN_LINIER_DRIE;
    g_uart_on[instance] = 1U;
    g_lin_baud[instance] = baud;
    g_lin_fmt[instance] = format;
    return DK_OK;
}

dk_status_t dk_uart_tx(uint8_t instance, const uint8_t *data, uint16_t len, uint16_t *sent)
{
    uint32_t b;
    uint16_t i;
    if ((instance >= DK_UART_INSTANCES) || (data == 0) || (sent == 0) || (len > DK_UART_BUF)) { return DK_E_PARAM; }
    if (g_uart_on[instance] == 0U) { return DK_E_DEVICE; }
    b = k_lin[instance];
    *sent = 0U;
    for (i = 0U; i < len; i++) {
        uint32_t spin = 0UL;
        DK_REG32(b + DK_LIN_BDRL_OFF) = data[i];
        while (((DK_REG32(b + DK_LIN_UARTSR_OFF) & DK_LIN_UARTSR_DTF) == 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
        if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
        DK_REG32(b + DK_LIN_UARTSR_OFF) = DK_LIN_UARTSR_DTF;
        uart_fill_masked(instance);
        *sent = (uint16_t)(i + 1U);
    }
    return DK_OK;
}

/*
 * Purpose: Receive ring per UART instance, filled by the LINFlexD RX interrupt and drained by
 *          dk_uart_rx, so bytes arriving between model steps are kept (87 us per byte at 115200
 *          baud against a 1 ms step).
 * Rationale: One producer (the ISR, or dk_uart_rx itself while MSR[EE] is clear) and one
 *            consumer; 8-bit indices wrap with the 256-byte ring, and an overflow is a counter
 *            the reader compares, so neither side needs a critical section. RX depth stays one
 *            byte (RDFL = 0): buffer mode sets DRF only after RDFL + 1 bytes and has no receive
 *            timeout, so a deeper buffer would strand the last bytes of a frame.
 * Assumptions: Handlers run with interrupts disabled (FreeRTOS port, IVOR4); single core.
 * Constraints: The bare-metal runtime keeps external interrupts off; there dk_uart_rx moves the
 *              hardware buffer itself and the old one-byte-per-poll limit remains.
 * Reference: Req: HW-07-2, reqs/srs/SRS-002_hardware_capability.sdoc
 * Reference: MPC5744PRM Rev 6.1, chapter 48 (LINFlexD), UART buffer mode, LINIER[DRIE]
 */

static void uart_fill(uint8_t instance)
{
    uint32_t b = k_lin[instance];
    dk_uart_ring_t *r = &g_uart_ring[instance];
    while ((DK_REG32(b + DK_LIN_UARTSR_OFF) & DK_LIN_UARTSR_DRF) != 0UL) {
        uint32_t sr = DK_REG32(b + DK_LIN_UARTSR_OFF);
        uint8_t byte = (uint8_t)DK_REG32(b + DK_LIN_BDRM_OFF);
        uint8_t next = (uint8_t)(r->head + 1U);
        DK_REG32(b + DK_LIN_UARTSR_OFF) = DK_LIN_UARTSR_DRF | DK_LIN_UARTSR_RMB | DK_LIN_UARTSR_BOF;
        if ((sr & DK_LIN_UARTSR_BOF) != 0UL) { r->lost++; }
        if (next == r->tail) {
            r->lost++;
        } else {
            r->data[r->head] = byte;
            r->head = next;
        }
    }
}

/*
 * Purpose: Move received bytes into the ring from task context after each transmitted byte.
 * Rationale: A LIN transceiver (DEVKIT J175) echoes every TXD byte. The next byte can go out
 *            before the RX interrupt has run, and its echo then overruns the one still in the
 *            buffer. With MSR[EE] cleared around the fill, this code and the ISR are never the
 *            producer at the same time (single core; handlers run with EE clear).
 * Reference: Req: HW-07-2, reqs/srs/SRS-002_hardware_capability.sdoc
 */
static void uart_fill_masked(uint8_t instance)
{
    uint32_t msr;
    __asm__ volatile ("mfmsr %0" : "=r" (msr));
    __asm__ volatile ("wrteei 0" ::: "memory");
    uart_fill(instance);
    __asm__ volatile ("wrtee %0" :: "r" (msr) : "memory");
}

void dk_uart_rx_isr1(void)
{
    uart_fill(1U);
}

static uint32_t uart_msr(void)
{
    uint32_t msr;
    __asm__ volatile ("mfmsr %0" : "=r" (msr));
    return msr;
}

dk_status_t dk_uart_rx(uint8_t instance, uint8_t *buf, uint16_t max, uint16_t *count)
{
    dk_uart_ring_t *r;
    uint32_t lost;
    if ((instance >= DK_UART_INSTANCES) || (buf == 0) || (count == 0)) { return DK_E_PARAM; }
    if (g_uart_on[instance] == 0U) { return DK_E_DEVICE; }
    r = &g_uart_ring[instance];
    if ((uart_msr() & 0x00008000UL) == 0UL) { uart_fill(instance); }   /* MSR[EE] clear: no ISR */
    *count = 0U;
    while ((r->tail != r->head) && (*count < max)) {
        buf[*count] = r->data[r->tail];
        r->tail = (uint8_t)(r->tail + 1U);
        (*count)++;
    }
    lost = r->lost;
    if (lost != r->lost_seen) {
        r->lost_seen = lost;
        return DK_E_OVERFLOW;
    }
    return DK_OK;
}

/*
 * Purpose: SIUL2 external interrupt edge counter on the MPC5744P.
 * Rationale: Polls the latched DISR flag at block rate; no ISR, so generated code stays free of
 *            interrupt configuration. Several edges between two steps count once. The block names
 *            only the REQ line; its one pad comes from the RM pin table (k_eirq_route) and the HAL
 *            sets that pad's input buffer and the pull the block selects (HW-01-3).
 * Assumptions: Each REQ line has exactly one pad (RM pin table); IMCR[173+n] selects it.
 * Reference: Req: HW-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-3, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static uint32_t g_eirq_count[DK_EIRQ_MAX + 1U];
static uint8_t g_eirq_on[DK_EIRQ_MAX + 1U];

dk_status_t dk_eirq_init(uint8_t eirq, uint8_t edge, uint8_t pull)
{
    uint32_t bit;
    uint32_t mscr = DK_MSCR_IBE;
    uint16_t pad;
    if ((eirq > DK_EIRQ_MAX) || (edge < 1U) || (edge > 3U) || (pull > DK_PULL_DOWN)) { return DK_E_PARAM; }
    pad = k_eirq_route[eirq].pad;
    if (pad == DK_ROUTE_NONE) { return DK_E_PARAM; }                 /* line has no pad */
    if (pull == DK_PULL_UP) { mscr |= DK_MSCR_PUE | DK_MSCR_PUS; }
    if (pull == DK_PULL_DOWN) { mscr |= DK_MSCR_PUE; }
    bit = 1UL << eirq;
    DK_SIUL2_MSCR(pad) = mscr;
    DK_SIUL2_IMCR(DK_EIRQ_IMCR0 + eirq) = k_eirq_route[eirq].sss;
    if ((edge & 1U) != 0U) { DK_SIUL2_IREER0 |= bit; } else { DK_SIUL2_IREER0 &= ~bit; }
    if ((edge & 2U) != 0U) { DK_SIUL2_IFEER0 |= bit; } else { DK_SIUL2_IFEER0 &= ~bit; }
    DK_SIUL2_DISR0 = bit;                                   /* write 1 to clear a stale flag */
    g_eirq_count[eirq] = 0UL;
    g_eirq_on[eirq] = 1U;
    return DK_OK;
}

dk_status_t dk_eirq_read(uint8_t eirq, uint32_t *count)
{
    uint32_t bit;
    if ((eirq > DK_EIRQ_MAX) || (count == 0)) { return DK_E_PARAM; }
    if (g_eirq_on[eirq] == 0U) { return DK_E_DEVICE; }
    bit = 1UL << eirq;
    if ((DK_SIUL2_DISR0 & bit) != 0UL) {
        DK_SIUL2_DISR0 = bit;
        g_eirq_count[eirq]++;
    }
    *count = g_eirq_count[eirq];
    return DK_OK;
}

/*
 * Purpose: Junction temperature of TSENS0 by the reference-manual method.
 * Rationale: RM 37.3/37.4 (Figure 37-2): T[K] * 4 = (K1*VBG/2 + K2*VTS*8) / ((K3*VBG*4 + K4*VTS) / 1024),
 *            with VBG and VTS the 12-bit ADC0 codes of the bandgap (ch10) and TSENS0 (ch15) taken
 *            against the same reference, so the result does not depend on Vref. K1..K4 are the
 *            factory constants. Check: the vendor TSENS example's K1..K4 = 429, -5785, -12800, 45 with
 *            VBG = 1502 and VTS = 2002 give 34.6 degC, as the example states.
 * Assumptions: Numerator and denominator fit int32 for 12-bit codes and int16 constants (RM note).
 * Reference: Req: HW-10-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: Req: HW-03-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, sections 37.3 and 37.4; UTEST map at 0x004000C0
 */
dk_status_t dk_tsens_init(const dk_adc_cfg_t *adc0)
{
    dk_status_t s = dk_adc_channel_init(DK_TSENS_ADC_MODULE, DK_TSENS_ADC_CH);
    if (s == DK_OK) { s = dk_adc_channel_init(DK_TSENS_ADC_MODULE, DK_TSENS_BG_CH); }
    if (s != DK_OK) { return s; }
    return dk_adc_init(DK_TSENS_ADC_MODULE, adc0);
}

/* A 12-bit right-aligned code taken with the longest sample phase, as the bandgap needs (RM
 * 36.4.14 note); the configured CTR0 is restored for the other ADC_0 blocks (HW-03-2). */
static dk_status_t tsens_code(uint8_t channel, uint16_t *code)
{
    uint32_t b = k_adc[DK_TSENS_ADC_MODULE];
    uint32_t ctr0 = DK_REG32(b + DK_ADC_CTR0_OFF);
    uint32_t cdr = 0UL;
    dk_status_t s;
    DK_REG32(b + DK_ADC_CTR0_OFF) = DK_ADC_INPSAMP_MAX;
    s = adc_convert(DK_TSENS_ADC_MODULE, channel, &cdr);
    DK_REG32(b + DK_ADC_CTR0_OFF) = ctr0;
    *code = (g_adc_left[DK_TSENS_ADC_MODULE] != 0U) ? (uint16_t)((cdr & DK_ADC_CDR_DATA_L) >> 4) : (uint16_t)(cdr & DK_ADC_CDR_DATA);
    return s;
}

dk_status_t dk_tsens_read(float *degc)
{
    const volatile int16_t *k = (const volatile int16_t *)DK_TSENS_K_ADDR;
    uint16_t vts = 0U;
    uint16_t vbg = 0U;
    int32_t num;
    int32_t den;
    dk_status_t s;
    if (degc == 0) { return DK_E_PARAM; }
    if (g_adc_on[DK_TSENS_ADC_MODULE] == 0U) { return DK_E_DEVICE; }
    s = tsens_code(DK_TSENS_BG_CH, &vbg);
    if (s == DK_OK) { s = tsens_code(DK_TSENS_ADC_CH, &vts); }
    if (s != DK_OK) { return s; }
    num = (((int32_t)k[0] * (int32_t)vbg) / 2) + ((int32_t)k[1] * (int32_t)vts * 8);
    den = ((int32_t)k[2] * (int32_t)vbg * 4) + ((int32_t)k[3] * (int32_t)vts);
    if (den == 0) { return DK_E_DEVICE; }                  /* blank UTEST constants */
    *degc = (((float)num * 1024.0f) / (float)den) / 4.0f - 273.15f;
    return DK_OK;
}

/*
 * Purpose: Make a SWT_0 timeout reset the device.
 * Rationale: On the MPC5744P a SWT timeout only raises FCCU NCF[14]; FCCU_NCFS_CFG0 resets to
 *            "no reset reaction", so without this the watchdog never resets the chip.
 * Assumptions: Sequence from MPC5744PRM Addendum Rev 2, 3.5.4/3.5.5/3.6.3: TRANS_LOCK unlock,
 *              OP1 to CONFIG, set the reaction, OP2 back to NORMAL; NCF[14] is enabled at reset.
 * Constraints: Must finish inside the 4 ms CONFIG timeout (FCCU_CFG_TO reset value).
 * Reference: Req: HW-13-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, section 7.9.2
 */
static dk_status_t fccu_op(uint32_t key, uint32_t op)
{
    uint32_t spin = 0UL;
    DK_FCCU_CTRLK = key;                                   /* key and op on consecutive writes */
    DK_FCCU_CTRL = op;
    while (((DK_FCCU_CTRL & DK_FCCU_OPS_MASK) != DK_FCCU_OPS_OK) && (spin < DK_SPIN_MAX)) { spin++; }
    return (spin < DK_SPIN_MAX) ? DK_OK : DK_E_TIMEOUT;
}

static dk_status_t fccu_swt_reset(void)
{
    dk_status_t st;
    DK_FCCU_TRANS_LOCK = DK_FCCU_UNLOCK;
    st = fccu_op(DK_FCCU_KEY_OP1, 1UL);
    if (st != DK_OK) { return st; }
    DK_FCCU_NCFS_CFG0 = (DK_FCCU_NCFS_CFG0 & ~(3UL << (2U * DK_FCCU_NCF_SWT)))
                      | (DK_FCCU_NCFS_SHORT << (2U * DK_FCCU_NCF_SWT));
    return fccu_op(DK_FCCU_KEY_OP2, 2UL);
}

/*
 * Purpose: SWT_0 watchdog: set the timeout, enable and soft-lock, then service by key sequence.
 * Assumptions: Clocked from the 16 MHz IRC; startup.S leaves it unlocked and disabled.
 * Constraints: Started once; later init calls return DK_E_BUSY rather than reprogram it.
 * Reference: Req: HW-13, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-13-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static uint8_t g_swt_on;

dk_status_t dk_swt_init(uint32_t timeout_ms)
{
    if ((timeout_ms < 1UL) || (timeout_ms > 10000UL)) { return DK_E_PARAM; }
    if (g_swt_on != 0U) { return DK_E_BUSY; }
    if (fccu_swt_reset() != DK_OK) { return DK_E_DEVICE; }
    DK_SWT0_SR = DK_SWT_KEY1;                       /* clear soft lock */
    DK_SWT0_SR = DK_SWT_KEY2;
    DK_SWT0_TO = timeout_ms * DK_SWT_CLK_PER_MS;
    DK_SWT0_CR |= (DK_SWT_CR_WEN | DK_SWT_CR_SLK);
    g_swt_on = 1U;
    return DK_OK;
}

dk_status_t dk_swt_service(uint8_t kick)
{
    if (g_swt_on == 0U) { return DK_E_DEVICE; }
    if (kick != 0U) {
        DK_SWT0_SR = DK_SWT_SVC1;
        DK_SWT0_SR = DK_SWT_SVC2;
    }
    return DK_OK;
}

/*
 * Purpose: Capture and clear the MC_RGM destructive and functional reset flags once at init.
 * Rationale: Each 16-bit half keeps register bits 11..0 and moves the voltage-out-of-range (bit
 *            24) and temperature (bit 23) flags down to bits 13 and 12, so no flag is lost.
 * Assumptions: Flags are write-1-to-clear (MPC5744PRM Rev 6.1, MC_RGM_DES and MC_RGM_FES).
 * Reference: Req: HW-12, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static uint8_t g_rgm_on;
static uint32_t g_rgm_cause;

static uint32_t rgm_pack(uint32_t r)
{
    return (r & 0x0FFFUL) | ((r >> 11) & 0x1000UL) | ((r >> 11) & 0x2000UL);
}

dk_status_t dk_rgm_init(void)
{
    uint32_t des;
    uint32_t fes;
    if (g_rgm_on != 0U) { return DK_OK; }
    des = DK_RGM_DES;
    fes = DK_RGM_FES;
    g_rgm_cause = (rgm_pack(des) << 16) | rgm_pack(fes);   /* DES high, FES low */
    DK_RGM_DES = des;
    DK_RGM_FES = fes;
    g_rgm_on = 1U;
    return DK_OK;
}

dk_status_t dk_rgm_cause(uint32_t *cause)
{
    if (cause == 0) { return DK_E_PARAM; }
    if (g_rgm_on == 0U) { return DK_E_DEVICE; }
    *cause = g_rgm_cause;
    return DK_OK;
}

/*
 * Purpose: ADC injected conversion of one channel, started by software trigger.
 * Assumptions: JCMR0, JSTART and JECH offsets UNVERIFIED; wait bounded by DK_SPIN_MAX.
 * Reference: Req: HW-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
static uint16_t g_adc_inj[DK_ADC_MODULES][DK_ADC_CHANNELS];

dk_status_t dk_adc_inject(uint8_t module, uint8_t channel, uint8_t trigger, uint16_t *raw, uint8_t *fresh)
{
    uint32_t b;
    uint32_t cdr;
    uint32_t spin = 0UL;
    if ((module >= DK_ADC_MODULES) || (channel >= DK_ADC_CHANNELS) || (raw == 0) || (fresh == 0)) { return DK_E_PARAM; }
    if (g_adc_on[module] == 0U) { return DK_E_DEVICE; }
    *fresh = 0U;
    if (trigger != 0U) {
        b = k_adc[module];
        DK_REG32(b + DK_ADC_JCMR0_OFF) = (1UL << channel);
        DK_REG32(b + DK_ADC_ISR_OFF) = DK_ADC_ISR_JECH;
        DK_REG32(b + DK_ADC_MCR_OFF) |= DK_ADC_MCR_JSTART;
        while (((DK_REG32(b + DK_ADC_ISR_OFF) & DK_ADC_ISR_JECH) == 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
        if (spin >= DK_SPIN_MAX) { *raw = g_adc_inj[module][channel]; return DK_E_TIMEOUT; }
        cdr = DK_REG32(b + DK_ADC_CDR_OFF(channel));
        if ((cdr & DK_ADC_CDR_VALID) == 0UL) { *raw = g_adc_inj[module][channel]; return DK_E_DEVICE; }
        g_adc_inj[module][channel] = adc_data(module, cdr);
        *fresh = 1U;
    }
    *raw = g_adc_inj[module][channel];
    return DK_OK;
}

/*
 * Purpose: FlexPWM edge-aligned output on channel A (edge in VAL3) or B (edge in VAL5) of one
 *          submodule, in independent mode with zero deadtime; period in VAL1, buffered reload.
 * Rationale: A and B share the submodule counter, so frequency is per submodule and duty is per
 *            channel. A frequency change rescales both edges to their stored duty, so the duty
 *            fraction is kept (HW-04-2).
 * Assumptions: CTRL1.PRSC is a buffered field loaded with VAL1 on LDOK (RM FlexPWM CTRL1), so a
 *              retune lands at one reload; a one-cycle glitch is accepted.
 * Constraints: Period counts fit 16 bits with PRSC 0..7, so frequency_hz >= 160 MHz/128/65535
 *              (about 19 Hz) and <= DK_PWM_CLK_HZ / 2.
 * Reference: Req: HW-04-2, plans/20261223_011024_xcptest-example-tunable-flexpwm.md
 */
static const uint32_t k_pwm[DK_PWM_MODULES] = { DK_PWM_BASE0, DK_PWM_BASE1 };
static uint16_t g_pwm_period[DK_PWM_MODULES][DK_PWM_SUBMODULES];
static uint16_t g_pwm_prsc[DK_PWM_MODULES][DK_PWM_SUBMODULES];
static uint8_t g_pwm_ch_on[DK_PWM_MODULES][DK_PWM_SUBMODULES];
static float g_pwm_duty[DK_PWM_MODULES][DK_PWM_SUBMODULES][DK_PWM_CHANNELS];

static dk_status_t pwm_period(uint32_t frequency_hz, uint16_t *period, uint16_t *prsc)
{
    uint32_t ps;
    uint32_t p = 0UL;
    if ((frequency_hz < 1UL) || (frequency_hz > 1000000UL)) { return DK_E_PARAM; }
    for (ps = 0UL; ps < 8UL; ps++) {
        p = (DK_PWM_CLK_HZ >> ps) / frequency_hz;
        if (p <= 65535UL) { break; }
    }
    if ((ps >= 8UL) || (p < 2UL)) { return DK_E_PARAM; }
    *period = (uint16_t)p;
    *prsc = (uint16_t)ps;
    return DK_OK;
}

static void pwm_edge(uint8_t module, uint8_t submodule, uint8_t channel)
{
    uint32_t sub = k_pwm[module] + (DK_PWM_SUB_STRIDE * (uint32_t)submodule);
    uint16_t v = (uint16_t)(g_pwm_duty[module][submodule][channel] * (float)g_pwm_period[module][submodule]);
    DK_REG16(sub + ((channel == 0U) ? DK_PWM_VAL3_OFF : DK_PWM_VAL5_OFF)) = v;
}

static uint8_t pwm_route(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint8_t *sss)
{
    uint32_t i;
    for (i = 0UL; i < DK_PWM_ROUTES; i++) {
        if ((k_pwm_route[i].pad == pad) && (k_pwm_route[i].module == module) &&
            (k_pwm_route[i].submodule == submodule) && (k_pwm_route[i].channel == channel)) {
            *sss = k_pwm_route[i].sss;
            return 1U;
        }
    }
    return 0U;
}

dk_status_t dk_pwm_init(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint32_t frequency_hz)
{
    uint32_t sub;
    uint16_t period;
    uint16_t prsc;
    uint8_t sss = 0U;
    if ((module >= DK_PWM_MODULES) || (submodule >= DK_PWM_SUBMODULES) || (channel >= DK_PWM_CHANNELS)) { return DK_E_PARAM; }
    if ((pad != DK_PAD_NONE) && (pwm_route(module, submodule, channel, pad, &sss) == 0U)) { return DK_E_PARAM; }
    if (pwm_period(frequency_hz, &period, &prsc) != DK_OK) { return DK_E_PARAM; }
    sub = k_pwm[module] + (DK_PWM_SUB_STRIDE * (uint32_t)submodule);
    if (g_pwm_period[module][submodule] == 0U) {            /* first channel sets up the submodule */
        DK_REG16(sub + DK_PWM_CTRL2_OFF) = DK_PWM_CTRL2_INDEP;
        DK_REG16(sub + DK_PWM_CTRL1_OFF) = (uint16_t)(DK_PWM_CTRL1_FULL | ((uint32_t)prsc << DK_PWM_CTRL1_PRSC_SHIFT));
        DK_REG16(sub + DK_PWM_INIT_OFF) = 0U;
        DK_REG16(sub + DK_PWM_VAL1_OFF) = (uint16_t)(period - 1U);
        DK_REG16(sub + DK_PWM_VAL2_OFF) = 0U;
        DK_REG16(sub + DK_PWM_VAL3_OFF) = 0U;
        DK_REG16(sub + DK_PWM_VAL4_OFF) = 0U;
        DK_REG16(sub + DK_PWM_VAL5_OFF) = 0U;
        DK_REG16(sub + DK_PWM_DISMAP_OFF) = 0U;
        DK_REG16(sub + DK_PWM_DTCNT0_OFF) = 0U;
        DK_REG16(sub + DK_PWM_DTCNT1_OFF) = 0U;
        g_pwm_period[module][submodule] = period;
        g_pwm_prsc[module][submodule] = prsc;
        DK_REG16(k_pwm[module] + DK_PWM_MCTRL_OFF) |= (uint16_t)((0x100U | 0x1U) << submodule); /* RUN, LDOK */
    } else if ((g_pwm_period[module][submodule] != period) || (g_pwm_prsc[module][submodule] != prsc)) {
        return DK_E_PARAM;                                  /* A and B share one counter */
    } else {
        /* submodule already running at this frequency */
    }
    g_pwm_duty[module][submodule][channel] = 0.0f;
    g_pwm_ch_on[module][submodule] |= (uint8_t)(1U << channel);
    DK_REG16(k_pwm[module] + DK_PWM_OUTEN_OFF) |= (uint16_t)(((channel == 0U) ? 0x100U : 0x10U) << submodule); /* PWMA_EN / PWMB_EN */
    if (pad != DK_PAD_NONE) {
        DK_SIUL2_MSCR(pad) = DK_MSCR_SRC_FULL | DK_MSCR_OBE | (uint32_t)sss;
    }
    return DK_OK;
}

dk_status_t dk_pwm_set(uint8_t module, uint8_t submodule, uint8_t channel, float duty)
{
    float d = duty;
    if ((module >= DK_PWM_MODULES) || (submodule >= DK_PWM_SUBMODULES) || (channel >= DK_PWM_CHANNELS) || (d != d)) { return DK_E_PARAM; }
    if ((g_pwm_ch_on[module][submodule] & (uint8_t)(1U << channel)) == 0U) { return DK_E_DEVICE; }
    d = (d < 0.0f) ? 0.0f : ((d > 1.0f) ? 1.0f : d);
    g_pwm_duty[module][submodule][channel] = d;
    pwm_edge(module, submodule, channel);
    DK_REG16(k_pwm[module] + DK_PWM_MCTRL_OFF) |= (uint16_t)(0x1U << submodule);             /* LDOK */
    return DK_OK;
}

dk_status_t dk_pwm_set_freq(uint8_t module, uint8_t submodule, uint32_t frequency_hz)
{
    uint32_t sub;
    uint16_t period;
    uint16_t prsc;
    if ((module >= DK_PWM_MODULES) || (submodule >= DK_PWM_SUBMODULES)) { return DK_E_PARAM; }
    if (g_pwm_period[module][submodule] == 0U) { return DK_E_DEVICE; }
    if (pwm_period(frequency_hz, &period, &prsc) != DK_OK) { return DK_E_PARAM; }
    if ((period == g_pwm_period[module][submodule]) && (prsc == g_pwm_prsc[module][submodule])) { return DK_OK; }
    sub = k_pwm[module] + (DK_PWM_SUB_STRIDE * (uint32_t)submodule);
    g_pwm_period[module][submodule] = period;
    g_pwm_prsc[module][submodule] = prsc;
    DK_REG16(sub + DK_PWM_CTRL1_OFF) = (uint16_t)(DK_PWM_CTRL1_FULL | ((uint32_t)prsc << DK_PWM_CTRL1_PRSC_SHIFT));
    DK_REG16(sub + DK_PWM_VAL1_OFF) = (uint16_t)(period - 1U);
    pwm_edge(module, submodule, 0U);
    pwm_edge(module, submodule, 1U);
    DK_REG16(k_pwm[module] + DK_PWM_MCTRL_OFF) |= (uint16_t)(0x1U << submodule);             /* LDOK */
    return DK_OK;
}

/*
 * Purpose: eTimer channel capturing the counter on each rising (or falling) input edge; the period
 *          is the 16-bit difference between successive captures. Pad, counter clock and edge come
 *          from the module's eTimer Config block (HW-01-6).
 * Rationale: CTRL1 = CNTMODE 001 (count rising edges of the primary source) | PRISRC 11000+prescale
 *            (IP bus clock / 2^prescale) | SECSRC = this channel's input pin; CCCTRL = CPT1MODE 01
 *            (capture 1 on rising edge) | ARM. Field layout: MPC5744PRM Rev 6.1, 39.3.4 and 39.3.15.
 * Assumptions: The eTimer IP bus clock is MOTC_CLK, 160 MHz (RM Figure 2-8, dk_rt_board.c). The pad
 *              must be one that RM's pin table routes to this channel (k_etm_in, generated).
 * Constraints: Periods longer than 65535 counts wrap: at /1 that is 409.6 us.
 * Reference: Req: HW-05, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static const uint32_t k_etm[DK_ETIMER_MODULES] = { DK_ETM_BASE0, DK_ETM_BASE1, DK_ETM_BASE2 };
static uint8_t g_etm_on[DK_ETIMER_MODULES][DK_ETIMER_CHANNELS];
static uint16_t g_etm_last[DK_ETIMER_MODULES][DK_ETIMER_CHANNELS];
static uint32_t g_etm_period[DK_ETIMER_MODULES][DK_ETIMER_CHANNELS];
static uint32_t g_etm_high[DK_ETIMER_MODULES][DK_ETIMER_CHANNELS];
static uint16_t g_etmpwm_period[DK_ETM_OUTS];   /* counts per period; 0 = not initialized */
static uint8_t g_etmpwm_helper[DK_ETM_OUTS];    /* spare channel used as the 32-bit low word */
static uint8_t etm_ch_busy(uint8_t module, uint8_t channel, uint8_t except_out);

dk_status_t dk_etimer_capture_init(uint8_t module, uint8_t channel, uint16_t pad, uint8_t prescale, uint8_t edge)
{
    uint32_t ch;
    uint8_t i;
    uint8_t sss = 0U;
    uint16_t bit;
    if ((module >= DK_ETIMER_MODULES) || (channel >= DK_ETIMER_CHANNELS) || (prescale > 7U) ||
        (edge > DK_ETM_EDGE_FALLING)) { return DK_E_PARAM; }
    for (i = 0U; i < DK_ETM_PADS; i++) {
        if ((pad != DK_ROUTE_NONE) && (k_etm_in[module][channel][i].pad == pad)) { sss = k_etm_in[module][channel][i].sss; }
    }
    if (sss == 0U) { return DK_E_PARAM; }                        /* pad cannot drive this channel */
    if (etm_ch_busy(module, channel, DK_ETM_OUTS) != 0U) { return DK_E_BUSY; }
    ch = k_etm[module] + (DK_ETM_CH_STRIDE * (uint32_t)channel);
    bit = (uint16_t)(1U << channel);
    DK_REG16(k_etm[module] + DK_ETM_ENBL_OFF) &= (uint16_t)~bit;    /* stop before reconfiguring */
    DK_SIUL2_MSCR(pad) |= DK_MSCR_IBE;
    DK_SIUL2_IMCR(DK_ETM_IMCR0 + (6U * (uint32_t)module) + channel) = sss;
    DK_REG16(ch + DK_ETM_CTRL1_OFF) = (uint16_t)(DK_ETM_CTRL1_CAPTURE | ((uint32_t)prescale << 8) | (uint32_t)channel);
    /* capture 2 on the opposite edge gives the pulse width for duty (IRS011 capture_permille) */
    DK_REG16(ch + DK_ETM_CCCTRL_OFF) = (edge == DK_ETM_EDGE_FALLING) ?
        (uint16_t)(DK_ETM_CCCTRL_CPT1_FALL | DK_ETM_CCCTRL_CPT2_RISE) : (uint16_t)(DK_ETM_CCCTRL_CPT1 | DK_ETM_CCCTRL_CPT2_FALL);
    DK_REG16(ch + DK_ETM_STS_OFF) = (uint16_t)(DK_ETM_STS_ICF1 | DK_ETM_STS_ICF2);
    DK_REG16(k_etm[module] + DK_ETM_ENBL_OFF) |= bit;
    g_etm_on[module][channel] = 1U;
    g_etm_last[module][channel] = 0U;
    g_etm_period[module][channel] = 0UL;
    g_etm_high[module][channel] = 0UL;
    return DK_OK;
}

dk_status_t dk_etimer_capture_read(uint8_t module, uint8_t channel, uint32_t *period, uint8_t *fresh)
{
    uint32_t high;
    return dk_etimer_capture_read_duty(module, channel, period, &high, fresh);
}

/*
 * Purpose: Period and pulse width of a captured input, for capture_hz and capture_permille.
 * Rationale: Capture 1 latches the configured edge and capture 2 the opposite edge; the width is
 *            the 16-bit distance from the last capture-1 edge to the capture-2 edge that follows it,
 *            reduced modulo the period when the FIFOs hold edges of different pulses.
 * Constraints: UNVERIFIED on hardware; widths and periods over 65535 counts wrap.
 * Reference: Req: IRS011, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
dk_status_t dk_etimer_capture_read_duty(uint8_t module, uint8_t channel, uint32_t *period, uint32_t *high, uint8_t *fresh)
{
    uint32_t ch;
    uint16_t c;
    uint16_t c2;
    uint32_t w;
    if (high == 0) { return DK_E_PARAM; }
    if ((module >= DK_ETIMER_MODULES) || (channel >= DK_ETIMER_CHANNELS) || (period == 0) || (fresh == 0)) { return DK_E_PARAM; }
    if (g_etm_on[module][channel] == 0U) { return DK_E_DEVICE; }
    ch = k_etm[module] + (DK_ETM_CH_STRIDE * (uint32_t)channel);
    *fresh = 0U;
    if ((DK_REG16(ch + DK_ETM_STS_OFF) & DK_ETM_STS_ICF1) != 0U) {
        c = DK_REG16(ch + DK_ETM_CAPT1_OFF);
        DK_REG16(ch + DK_ETM_STS_OFF) = DK_ETM_STS_ICF1;
        g_etm_period[module][channel] = (uint32_t)(uint16_t)(c - g_etm_last[module][channel]);
        g_etm_last[module][channel] = c;
        *fresh = 1U;
    }
    if ((DK_REG16(ch + DK_ETM_STS_OFF) & DK_ETM_STS_ICF2) != 0U) {
        c2 = DK_REG16(ch + DK_ETM_CAPT2_OFF);
        DK_REG16(ch + DK_ETM_STS_OFF) = DK_ETM_STS_ICF2;
        w = (uint32_t)(uint16_t)(c2 - g_etm_last[module][channel]);
        if (g_etm_period[module][channel] != 0UL) { w %= g_etm_period[module][channel]; }
        g_etm_high[module][channel] = w;
    }
    *period = g_etm_period[module][channel];
    *high = g_etm_high[module][channel];
    return DK_OK;
}

/*
 * Purpose: eTimer channel PWM output on one routed pad (HW-05-2).
 * Rationale: Variable-frequency PWM mode (RM 39.4.2.12): CTRL1 CNTMODE 001 | LENGTH 1 and CTRL2
 *            OUTMODE 0100. The counter counts to COMP1 while OFLAG is 0, toggles OFLAG and restarts,
 *            then counts to COMP2 and toggles back, so OFLAG is low for COMP1 + 1 and high for
 *            COMP2 + 1 counts. CCCTRL CLC1 010 and CLC2 101 reload each compare from its CMPLD at
 *            its own match (RM 39.3.15), so a new duty takes effect without a glitch. Mode 0100 needs
 *            at least one count in each phase, so duty 0 and 1 switch to OUTMODE 0000 and FORCE the
 *            level. OPS inverts the pin for active-low loads. The prescaler (PRISRC 11000 + n, IP bus
 *            / 2^n) is the smallest that fits the period in 16 bits, for the finest duty steps.
 *            Below 20 Hz even /128 leaves more than 65535 counts, so a free channel on the same
 *            eTimer counts the IP bus and the PWM channel runs in cascaded mode from that counter
 *            output (RM 39.4.2.9). Cascade-with-previous is not used: COMPARE1 is channel 4 and
 *            would steal COMPARE0 on channel 3. A channel may cascade with any other channel.
 * Assumptions: The eTimer IP bus clock is MOTC_CLK, 160 MHz (dk_rt_board.c). The pad and its MSCR
 *              source select come from the RM pin table (k_etm_out, generated).
 * Constraints: The vendor HeartBeatCAN driver used OUTMODE 1000 with the period in COMP1 and the
 *              duty in COMP2; with LENGTH 1 the counter restarts on either compare (RM 39.3.8), so
 *              that period never reaches COMP1. This driver does not copy it.
 *              Two COMPARE outputs at 1 Hz each need their own helper; eTimer_2 channels 0, 1, 2
 *              and 5 are free while COMPARE0/1 use 3 and 4.
 * Reference: Req: HW-05-2, plans/20261223_025308_vendor-example-coder-remakes.md
 * Reference: Req: IRS012, plans/20261225_014957_library-tofix-closeout.md
 * Reference: MPC5744PRM Rev. 6, 39.3.8, 39.3.9, 39.3.15, 39.4.2.9, 39.4.2.12
 */
#define DK_ETM_MOTC_HZ 160000000UL
#define DK_ETM_PWM_16_MIN_HZ 20UL
#define DK_ETM_HELPER_NONE 0xFFU
static uint16_t g_etmpwm_ctrl2[DK_ETM_OUTS];    /* OEN | OPS for this output */
static uint8_t g_etmpwm_alt[DK_ETM_OUTS];       /* 1 while in OUTMODE 0100 */
static uint32_t g_etmpwm_hz[DK_ETM_OUTS];       /* frequency the output runs at */
static uint8_t g_etmpwm_low[DK_ETM_OUTS];       /* active_low of the last init */
static float g_etmpwm_duty[DK_ETM_OUTS];        /* last duty applied */

static uint32_t etmpwm_ch(uint8_t out)
{
    return k_etm[k_etm_out[out].module] + (DK_ETM_CH_STRIDE * (uint32_t)k_etm_out[out].channel);
}

static uint32_t etm_ch_addr(uint8_t module, uint8_t channel)
{
    return k_etm[module] + (DK_ETM_CH_STRIDE * (uint32_t)channel);
}

static uint8_t etm_ch_busy(uint8_t module, uint8_t channel, uint8_t except_out)
{
    uint8_t i;
    if (g_etm_on[module][channel] != 0U) { return 1U; }
    for (i = 0U; i < DK_ETM_OUTS; i++) {
        if ((i == except_out) || (g_etmpwm_period[i] == 0U)) { continue; }
        if ((k_etm_out[i].module == module) && (k_etm_out[i].channel == channel)) { return 1U; }
        if ((k_etm_out[i].module == module) && (g_etmpwm_helper[i] == channel)) { return 1U; }
    }
    return 0U;
}

static void etmpwm_release_helper(uint8_t out)
{
    uint8_t m;
    uint8_t h;
    uint16_t bit;
    h = g_etmpwm_helper[out];
    if (h == DK_ETM_HELPER_NONE) { return; }
    m = k_etm_out[out].module;
    bit = (uint16_t)(1U << h);
    DK_REG16(k_etm[m] + DK_ETM_ENBL_OFF) &= (uint16_t)~bit;
    DK_REG16(etm_ch_addr(m, h) + DK_ETM_CTRL1_OFF) = 0U;
    g_etmpwm_helper[out] = DK_ETM_HELPER_NONE;
}

static uint8_t etmpwm_pick_helper(uint8_t out)
{
    static const uint8_t order[DK_ETIMER_CHANNELS] = { 0U, 1U, 2U, 5U, 3U, 4U };
    uint8_t i;
    uint8_t m = k_etm_out[out].module;
    uint8_t self = k_etm_out[out].channel;
    if ((g_etmpwm_helper[out] != DK_ETM_HELPER_NONE) &&
        (etm_ch_busy(m, g_etmpwm_helper[out], out) == 0U)) {
        return g_etmpwm_helper[out];
    }
    for (i = 0U; i < DK_ETIMER_CHANNELS; i++) {
        if ((order[i] != self) && (etm_ch_busy(m, order[i], out) == 0U)) { return order[i]; }
    }
    return DK_ETM_HELPER_NONE;
}

static uint8_t etmpwm_split(uint32_t total, uint16_t *low, uint16_t *high)
{
    uint32_t h;
    uint32_t min_low;
    uint32_t best_err = 0xFFFFFFFFUL;
    uint16_t best_low = 0U;
    uint16_t best_high = 0U;
    if (total < 4UL) { return 0U; }
    min_low = (total + 65534UL) / 65535UL;
    if (min_low < 2UL) { min_low = 2UL; }
    for (h = min_low; h <= 65535UL; h++) {
        uint32_t hi = (total + (h / 2UL)) / h;
        uint32_t prod;
        uint32_t err;
        if ((hi < 2UL) || (hi > 65535UL)) { continue; }
        prod = h * hi;
        err = (prod > total) ? (prod - total) : (total - prod);
        if (err < best_err) {
            best_err = err;
            best_low = (uint16_t)h;
            best_high = (uint16_t)hi;
            if (err == 0UL) { break; }
        }
    }
    if (best_high == 0U) { return 0U; }
    *low = best_low;
    *high = best_high;
    return 1U;
}

static void etmpwm_force(uint8_t out, uint8_t active)
{
    uint32_t ch = etmpwm_ch(out);
    uint16_t base = (uint16_t)(g_etmpwm_ctrl2[out] | DK_ETM_CTRL2_SOFT);
    if (active != 0U) { base |= DK_ETM_CTRL2_VAL; }
    DK_REG16(ch + DK_ETM_CTRL2_OFF) = base;
    DK_REG16(ch + DK_ETM_CTRL2_OFF) = (uint16_t)(base | DK_ETM_CTRL2_FORCE);
    g_etmpwm_alt[out] = 0U;
}

dk_status_t dk_etimer_pwm_init(uint8_t out, uint32_t frequency_hz, uint8_t active_low)
{
    uint32_t ch;
    uint32_t counts = 0UL;
    uint32_t total;
    uint8_t n;
    uint8_t m;
    uint8_t helper = DK_ETM_HELPER_NONE;
    uint8_t i;
    uint16_t bit;
    uint16_t low = 0U;
    uint16_t high = 0U;
    uint16_t ctrl1;
    static uint8_t helpers_ready;
    if (helpers_ready == 0U) {
        for (i = 0U; i < DK_ETM_OUTS; i++) { g_etmpwm_helper[i] = DK_ETM_HELPER_NONE; }
        helpers_ready = 1U;
    }
    if ((out >= DK_ETM_OUTS) || (frequency_hz < DK_ETM_PWM_MIN_HZ) || (frequency_hz > DK_ETM_PWM_MAX_HZ) ||
        (active_low > 1U)) { return DK_E_PARAM; }
    m = k_etm_out[out].module;
    if (g_etm_on[m][k_etm_out[out].channel] != 0U) { return DK_E_BUSY; }
    for (n = 0U; n < 8U; n++) {
        counts = ((DK_ETM_MOTC_HZ >> n) + (frequency_hz / 2UL)) / frequency_hz;
        if (counts <= 0xFFFFUL) { break; }
    }
    if ((n == 8U) || (counts < 2UL) || (frequency_hz < DK_ETM_PWM_16_MIN_HZ)) {
        if (frequency_hz >= DK_ETM_PWM_16_MIN_HZ) { return DK_E_PARAM; }
        total = (DK_ETM_MOTC_HZ + (frequency_hz / 2UL)) / frequency_hz;
        if (etmpwm_split(total, &low, &high) == 0U) { return DK_E_PARAM; }
        counts = high;
        helper = etmpwm_pick_helper(out);
        if (helper == DK_ETM_HELPER_NONE) { return DK_E_BUSY; }
        n = 0U;
    }
    ch = etmpwm_ch(out);
    bit = (uint16_t)(1U << k_etm_out[out].channel);
    DK_REG16(k_etm[m] + DK_ETM_ENBL_OFF) &= (uint16_t)~bit;       /* stop before reconfiguring */
    if ((helper == DK_ETM_HELPER_NONE) && (g_etmpwm_helper[out] != DK_ETM_HELPER_NONE)) {
        etmpwm_release_helper(out);
    }
    DK_REG16(ch + DK_ETM_CTRL1_OFF) = 0U;
    g_etmpwm_period[out] = (uint16_t)counts;
    g_etmpwm_ctrl2[out] = (uint16_t)(DK_ETM_CTRL2_OEN | ((active_low != 0U) ? DK_ETM_CTRL2_OPS : 0U));
    etmpwm_force(out, 0U);                                          /* inactive until the first duty */
    DK_REG16(ch + DK_ETM_LOAD_OFF) = 0U;
    DK_REG16(ch + DK_ETM_CNTR_OFF) = 0U;
    DK_REG16(ch + DK_ETM_CCCTRL_OFF) = DK_ETM_CCCTRL_PWM;
    if (helper != DK_ETM_HELPER_NONE) {
        uint32_t hch = etm_ch_addr(m, helper);
        uint16_t hbit = (uint16_t)(1U << helper);
        if ((g_etmpwm_helper[out] != DK_ETM_HELPER_NONE) && (g_etmpwm_helper[out] != helper)) {
            etmpwm_release_helper(out);
        }
        DK_REG16(k_etm[m] + DK_ETM_ENBL_OFF) &= (uint16_t)~hbit;
        DK_REG16(hch + DK_ETM_CTRL1_OFF) = 0U;
        DK_REG16(hch + DK_ETM_LOAD_OFF) = 0U;
        DK_REG16(hch + DK_ETM_CNTR_OFF) = 0U;
        DK_REG16(hch + DK_ETM_COMP1_OFF) = (uint16_t)(low - 1U);
        DK_REG16(hch + DK_ETM_CTRL2_OFF) = 0U;                      /* helper does not drive a pad */
        DK_REG16(hch + DK_ETM_CTRL1_OFF) = DK_ETM_CTRL1_PWM;        /* IP bus /1, LENGTH 1 */
        DK_REG16(k_etm[m] + DK_ETM_ENBL_OFF) |= hbit;
        g_etmpwm_helper[out] = helper;
        ctrl1 = (uint16_t)(DK_ETM_CTRL1_CASC | ((uint32_t)(0x10U + helper) << 8));
    } else {
        ctrl1 = (uint16_t)(DK_ETM_CTRL1_PWM | ((uint32_t)n << 8));
    }
    DK_REG16(ch + DK_ETM_CTRL1_OFF) = ctrl1;
    DK_SIUL2_MSCR(k_etm_out[out].pad) = DK_MSCR_SRC_FULL | DK_MSCR_OBE | (uint32_t)k_etm_out[out].sss;
    DK_REG16(k_etm[m] + DK_ETM_ENBL_OFF) |= bit;
    g_etmpwm_hz[out] = frequency_hz;
    g_etmpwm_low[out] = active_low;
    g_etmpwm_duty[out] = 0.0f;
    return DK_OK;
}

/*
 * Purpose: Run-time frequency of an eTimer PWM output (IRS012 compare_hz).
 * Rationale: The prescaler can change with the frequency, and CTRL1 may only be rewritten with the
 *            channel stopped, so the output is set up again and its last duty re-applied.
 * Constraints: Called at most once per step; a retune restarts the period (one shortened cycle).
 * Reference: Req: IRS012, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
dk_status_t dk_etimer_pwm_set_freq(uint8_t out, uint32_t frequency_hz)
{
    float duty;
    dk_status_t s;
    if (out >= DK_ETM_OUTS) { return DK_E_PARAM; }
    if (g_etmpwm_period[out] == 0U) { return DK_E_DEVICE; }
    if (frequency_hz == g_etmpwm_hz[out]) { return DK_OK; }
    duty = g_etmpwm_duty[out];
    s = dk_etimer_pwm_init(out, frequency_hz, g_etmpwm_low[out]);
    if (s != DK_OK) { return s; }
    return dk_etimer_pwm_set(out, duty);
}

dk_status_t dk_etimer_pwm_set(uint8_t out, float duty)
{
    uint32_t ch;
    uint32_t p;
    uint32_t high;
    float d = duty;
    if ((out >= DK_ETM_OUTS) || (d != d)) { return DK_E_PARAM; }
    p = g_etmpwm_period[out];
    if (p == 0UL) { return DK_E_DEVICE; }
    d = (d < 0.0f) ? 0.0f : ((d > 1.0f) ? 1.0f : d);
    g_etmpwm_duty[out] = d;
    high = (uint32_t)((d * (float)p) + 0.5f);
    if ((high == 0UL) || (high >= p)) {
        etmpwm_force(out, (uint8_t)(high != 0UL));
        return DK_OK;
    }
    ch = etmpwm_ch(out);
    DK_REG16(ch + DK_ETM_CMPLD1_OFF) = (uint16_t)(p - high - 1UL);   /* low phase */
    DK_REG16(ch + DK_ETM_CMPLD2_OFF) = (uint16_t)(high - 1UL);       /* high phase */
    if (g_etmpwm_alt[out] == 0U) {                                   /* start from a low phase at count 0 */
        etmpwm_force(out, 0U);
        DK_REG16(ch + DK_ETM_COMP1_OFF) = (uint16_t)(p - high - 1UL);
        DK_REG16(ch + DK_ETM_COMP2_OFF) = (uint16_t)(high - 1UL);
        DK_REG16(ch + DK_ETM_CNTR_OFF) = 0U;
        DK_REG16(ch + DK_ETM_CTRL2_OFF) = (uint16_t)(g_etmpwm_ctrl2[out] | DK_ETM_CTRL2_ALT);
        g_etmpwm_alt[out] = 1U;
    }
    return DK_OK;
}

/*
 * Purpose: Read the FlexCAN error counters and fault confinement state.
 * Assumptions: ECR TXERRCNT 7..0, RXERRCNT 15..8; ESR1 FLTCONF 5..4, bus off = 1x (MPC5744P.h).
 * Reference: Req: HW-06, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
dk_status_t dk_can_status(uint8_t module, uint8_t *tec, uint8_t *rec, uint8_t *bus_off)
{
    uint32_t ecr;
    if ((module >= DK_CAN_MODULES) || (tec == 0) || (rec == 0) || (bus_off == 0)) { return DK_E_PARAM; }
    if (g_can_on[module] == 0U) { return DK_E_DEVICE; }
    ecr = DK_REG32(k_can[module] + DK_CAN_ECR_OFF);
    *tec = (uint8_t)(ecr & 0xFFUL);
    *rec = (uint8_t)((ecr >> 8) & 0xFFUL);
    *bus_off = (uint8_t)((DK_REG32(k_can[module] + DK_CAN_ESR1_OFF) & DK_CAN_ESR1_FLTCONF_BUSOFF) != 0UL);
    return DK_OK;
}

/*
 * Purpose: LINFlexD in LIN master mode: one header plus 8-byte response per call, enhanced or classic
 *          checksum from the LIN Config block (BIDR.CCS), polled with bounded waits.
 * Rationale: LINFlexD_0 is the LIN transceiver's instance and LIN only. The break is 13 bits
 *            (LINCR1.MBL = 3; the LIN 2.x minimum, the reset value gives 10). The divider is written
 *            only once LINSR reports INIT state. After a subscribe the receive buffer is released
 *            (LINSR.RMB), else every later frame reports an error; a frame that times out is
 *            aborted (LINCR2.ABRQ) so the next header can start.
 * Assumptions: Baud clock HALFSYS_CLK = 80 MHz; bit layout from MPC5744P.h (checked offsets in
 *              tests/test_regs_map.c).
 * Reference: Req: HW-07, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-07-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 48 (LINFlexD), LIN master mode
 */
dk_status_t dk_lin_init(uint8_t instance, uint32_t baud, uint8_t classic)
{
    uint32_t b;
    uint32_t div;
    uint32_t spin = 0UL;
    uint8_t ccs = (classic != 0U) ? 1U : 0U;
    if ((instance != DK_LIN_INSTANCE) || (baud < 1000UL) || (baud > 20000UL)) { return DK_E_PARAM; }
    if (g_lin_on[instance] != 0U) {
        return ((g_lin_baud[instance] == baud) && (g_lin_fmt[instance] == ccs)) ? DK_OK : DK_E_PARAM;
    }
    lin_route(instance, 0U);
    b = k_lin[instance];
    div = (DK_CLK_LIN_HZ * 4UL) / baud;                     /* 16x oversampling, 4-bit fraction */
    DK_REG32(b + DK_LIN_LINCR1_OFF) = DK_LIN_LINCR1_INIT | DK_LIN_LINCR1_MME | DK_LIN_LINCR1_MBL13;
    while (((DK_REG32(b + DK_LIN_LINSR_OFF) & DK_LIN_LINSR_LINS) != DK_LIN_LINS_INIT) && (spin < DK_SPIN_MAX)) { spin++; }
    if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
    DK_REG32(b + DK_LIN_LINIBRR_OFF) = div >> 6;
    DK_REG32(b + DK_LIN_LINFBRR_OFF) = (div >> 2) & 0xFUL;
    DK_REG32(b + DK_LIN_LINCR1_OFF) = DK_LIN_LINCR1_MME | DK_LIN_LINCR1_MBL13;   /* leave INIT */
    g_lin_on[instance] = 1U;
    g_lin_baud[instance] = baud;
    g_lin_fmt[instance] = ccs;
    return DK_OK;
}

dk_status_t dk_lin_frame(uint8_t instance, uint8_t frame_id, uint8_t publish, const uint8_t data[8], uint8_t resp[8])
{
    uint32_t b;
    uint32_t lo;
    uint32_t hi;
    uint32_t done;
    uint32_t spin = 0UL;
    uint8_t i;
    if ((instance != DK_LIN_INSTANCE) || (frame_id > 63U) || (data == 0) || (resp == 0)) { return DK_E_PARAM; }
    if (g_lin_on[instance] == 0U) { return DK_E_DEVICE; }
    b = k_lin[instance];
    DK_REG32(b + DK_LIN_LINSR_OFF) = DK_LIN_LINSR_DTF | DK_LIN_LINSR_DRF | DK_LIN_LINSR_RMB;
    DK_REG32(b + DK_LIN_BIDR_OFF) = DK_LIN_BIDR_DFL8 | ((publish != 0U) ? DK_LIN_BIDR_DIR : 0UL) |
                                    ((g_lin_fmt[instance] != 0U) ? DK_LIN_BIDR_CCS : 0UL) | (uint32_t)frame_id;
    if (publish != 0U) {
        lo = 0UL; hi = 0UL;
        for (i = 0U; i < 4U; i++) {
            lo |= (uint32_t)data[i] << (8U * i);
            hi |= (uint32_t)data[i + 4U] << (8U * i);
        }
        DK_REG32(b + DK_LIN_BDRL_OFF) = lo;
        DK_REG32(b + DK_LIN_BDRM_OFF) = hi;
    }
    DK_REG32(b + DK_LIN_LINCR2_OFF) |= DK_LIN_LINCR2_HTRQ;
    done = (publish != 0U) ? DK_LIN_LINSR_DTF : DK_LIN_LINSR_DRF;
    while (((DK_REG32(b + DK_LIN_LINSR_OFF) & done) == 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
    if (spin >= DK_SPIN_MAX) {
        DK_REG32(b + DK_LIN_LINCR2_OFF) |= DK_LIN_LINCR2_ABRQ;      /* no slave answered: abort */
        return DK_E_TIMEOUT;
    }
    if (DK_REG32(b + DK_LIN_LINESR_OFF) != 0UL) {
        DK_REG32(b + DK_LIN_LINSR_OFF) = DK_LIN_LINSR_DRF | DK_LIN_LINSR_RMB;
        DK_REG32(b + DK_LIN_LINESR_OFF) = 0xFFFFFFFFUL;
        return DK_E_DEVICE;                                 /* checksum, framing or bit error */
    }
    if (publish == 0U) {
        lo = DK_REG32(b + DK_LIN_BDRL_OFF);
        hi = DK_REG32(b + DK_LIN_BDRM_OFF);
        for (i = 0U; i < 4U; i++) {
            resp[i] = (uint8_t)(lo >> (8U * i));
            resp[i + 4U] = (uint8_t)(hi >> (8U * i));
        }
        DK_REG32(b + DK_LIN_LINSR_OFF) = DK_LIN_LINSR_DRF | DK_LIN_LINSR_RMB;   /* release buffer */
    }
    return DK_OK;
}

/*
 * Purpose: DSPI master transfer of up to 8 bytes, one PUSHR/POPR pair per byte, chip select held
 *          between bytes (CONT) and released after the last.
 * Rationale: SCK = PBRIDGEx_CLK (40 MHz) / (PBR 2 * BR scaler), rounded down to the next rate at or
 *            below the request, so the block's 10 MHz upper limit is reachable. The driver routes
 *            SCK, SOUT, SIN and each chip select it is asked for (default pads from the RM pin table,
 *            k_spi_pins); DSPI_2/3 have only CS0..CS3. The FIFOs are cleared while halted.
 * Assumptions: CTAR0: FMSZ = 7 (8-bit), CPOL = CPHA = 0, minimum delays (MPC5744P.h SPI_CTAR).
 * Reference: Req: HW-08, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 49 (DSPI) and Table 2-27 (clocks)
 */
static const uint32_t k_spi[DK_SPI_MODULES] = { DK_SPI_BASE0, DK_SPI_BASE1, DK_SPI_BASE2, DK_SPI_BASE3 };
static uint32_t g_spi_baud[DK_SPI_MODULES];
static uint8_t g_spi_fmt[DK_SPI_MODULES];
static uint8_t g_spi_cs_routed[DK_SPI_MODULES];

static void spi_route_out(dk_in_route_t r)
{
    DK_SIUL2_MSCR(r.pad) = DK_MSCR_SRC_FULL | DK_MSCR_OBE | r.sss;
}
/*
 * Purpose: Set up a DSPI module as master once, from its DSPI Config block: exact SCK rate, SPI
 *          mode, bit order and chip-select polarity; route each chip select on first use.
 * Rationale: CTAR0 = FMSZ 7 | CPOL | CPHA | LSBFE | PBR | BR with the divider pair from
 *            dk_spi_divider; MCR.PCSIS gives the idle level of every chip select (1 = idle high,
 *            for active-low selects). Module-wide settings cannot differ between blocks.
 * Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 49 (DSPI), MCR and CTAR (master mode)
 */
dk_status_t dk_spi_init(uint8_t module, uint8_t cs, uint32_t baud, uint8_t format)
{
    uint32_t pbr = 0UL;
    uint32_t br = 0UL;
    uint32_t ctar;
    uint32_t pcsis;
    const dk_spi_pins_t *p;
    if ((module >= DK_SPI_MODULES) || ((format & 0xF0U) != 0U) || (dk_spi_divider(baud, &pbr, &br) == 0)) {
        return DK_E_PARAM;
    }
    p = &k_spi_pins[module];
    if (cs >= p->ncs) { return DK_E_PARAM; }                           /* DSPI_2/3: CS0..CS3 only */
    if (g_spi_baud[module] != 0UL) {
        if ((g_spi_baud[module] != baud) || (g_spi_fmt[module] != format)) { return DK_E_BUSY; }
    } else {
        ctar = DK_SPI_CTAR_FMSZ8 | (pbr << DK_SPI_CTAR_PBR_SHIFT) | br;
        if ((format & 2U) != 0U) { ctar |= DK_SPI_CTAR_CPOL; }
        if ((format & 1U) != 0U) { ctar |= DK_SPI_CTAR_CPHA; }
        if ((format & 4U) != 0U) { ctar |= DK_SPI_CTAR_LSBFE; }
        pcsis = ((format & 8U) != 0U) ? 0UL : DK_SPI_MCR_PCSIS;
        spi_route_out(p->sck);
        spi_route_out(p->sout);
        DK_SIUL2_MSCR(p->sin.pad) = DK_MSCR_IBE;
        DK_SIUL2_IMCR(p->sin_imcr) = p->sin.sss;
        DK_REG32(k_spi[module] + DK_SPI_MCR_OFF) = DK_SPI_MCR_MSTR | pcsis | DK_SPI_MCR_HALT;
        DK_REG32(k_spi[module] + DK_SPI_CTAR0_OFF) = ctar;
        DK_REG32(k_spi[module] + DK_SPI_MCR_OFF) = DK_SPI_MCR_MSTR | pcsis | DK_SPI_MCR_HALT |
                                                   DK_SPI_MCR_CLR_TXF | DK_SPI_MCR_CLR_RXF;
        DK_REG32(k_spi[module] + DK_SPI_MCR_OFF) = DK_SPI_MCR_MSTR | pcsis;
        g_spi_baud[module] = baud;
        g_spi_fmt[module] = format;
    }
    if ((g_spi_cs_routed[module] & (1U << cs)) == 0U) {
        spi_route_out(p->cs[cs]);
        g_spi_cs_routed[module] |= (uint8_t)(1U << cs);
    }
    return DK_OK;
}

dk_status_t dk_spi_xfer(uint8_t module, uint8_t cs, const uint8_t tx[8], uint8_t len, uint8_t rx[8])
{
    uint32_t b;
    uint32_t spin;
    uint8_t i;
    if ((module >= DK_SPI_MODULES) || (cs >= k_spi_pins[module].ncs) || (tx == 0) || (rx == 0) || (len > 8U)) { return DK_E_PARAM; }
    if ((g_spi_baud[module] == 0UL) || ((g_spi_cs_routed[module] & (1U << cs)) == 0U)) { return DK_E_DEVICE; }
    b = k_spi[module];
    for (i = 0U; i < 8U; i++) { rx[i] = 0U; }
    for (i = 0U; i < len; i++) {
        uint32_t cont = (i + 1U < len) ? 0x80000000UL : 0UL;
        DK_REG32(b + DK_SPI_SR_OFF) = DK_SPI_SR_TCF | DK_SPI_SR_RFDF;
        DK_REG32(b + DK_SPI_PUSHR_OFF) = cont | (0x10000UL << cs) | (uint32_t)tx[i];
        spin = 0UL;
        while (((DK_REG32(b + DK_SPI_SR_OFF) & DK_SPI_SR_RFDF) == 0UL) && (spin < DK_SPIN_MAX)) { spin++; }
        if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
        rx[i] = (uint8_t)(DK_REG32(b + DK_SPI_POPR_OFF) & 0xFFUL);
    }
    return DK_OK;
}

/*
 * Purpose: SENT (SAE J2716) fast-message receive on SRX_0 or SRX_1, channel 0 or 1, polled.
 * Rationale: The channel is set up before it is enabled, as RM 51.4.1 requires: input pad routed
 *            (IMCR k_sent_imcr[m]+n, from the pin table), data nibble count (DATA_CTRL1), receive
 *            tick prescaler = tick * SENT_CLK with clock compensation on, and CHn_CONFIG (CRC type,
 *            status nibble in CRC, CRC check off, pause pulse, calibration tolerance), all from the
 *            SENT Config block (HW-09-1). SENT_EN is set last, after the time stamp prescaler,
 *            when the module is first used (RM 51.3.1). Fast clear: reading DATA, CRC and TS
 *            releases the message. Errors are taken from CH_STATUS and cleared (w1c); F_RDY is
 *            only set for messages that pass the enabled checks. Data nibbles past the configured
 *            count are returned as 0 (RM 51.3.20: they are to be ignored).
 * Assumptions: SENT_CLK = 80 MHz for both modules (AC1_DC1, dk_rt_board.c). SUCC_CAL_CHK keeps its
 *              reset value (option 1, the SAE preferred check) and FIL_CNT its reset 4.
 * Reference: Req: HW-09-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: MPC5744PRM Rev 6.1, chapter 51 (SRX): 51.3.1 GBL_CTRL, DATA_CTRL1, CHn_CLK_CTRL,
 *            CHn_CONFIG, 51.3.20 CHn_FMSG_DATA, 51.4.1
 */
static uint8_t g_sent_on[DK_SENT_MODULES][DK_SENT_CHANNELS];
static uint8_t g_sent_count[DK_SENT_MODULES][DK_SENT_CHANNELS];
static uint8_t g_sent_nib[DK_SENT_MODULES][DK_SENT_CHANNELS][6];

static uint32_t sent_config(const dk_sent_cfg_t *cfg)
{
    uint32_t v = DK_SRX_CFG_RESET;
    if (cfg->crc == DK_SENT_CRC_OFF) { v |= DK_SRX_CFG_FCRC_OFF; }
    if ((cfg->crc == DK_SENT_CRC_LEGACY) || (cfg->crc == DK_SENT_CRC_LEGACY_SC)) { v |= DK_SRX_CFG_FCRC_LEG; }
    if ((cfg->crc == DK_SENT_CRC_REC_SC) || (cfg->crc == DK_SENT_CRC_LEGACY_SC)) { v |= DK_SRX_CFG_FCRC_SC; }
    if (cfg->pause != 0U) { v |= DK_SRX_CFG_PAUSE_EN; }
    if (cfg->cal25 != 0U) { v |= DK_SRX_CFG_CAL_RNG25; }
    return v;
}

dk_status_t dk_sent_init(uint8_t module, uint8_t channel, const dk_sent_cfg_t *cfg)
{
    uint32_t bit;
    uint32_t sh;
    uint8_t k;
    uint8_t sss = 0U;
    if ((module >= DK_SENT_MODULES) || (channel >= DK_SENT_CHANNELS) || (cfg == 0)) { return DK_E_PARAM; }
    if ((cfg->tick_us < 1U) || (cfg->tick_us > DK_SENT_TICK_MAX_US) || (cfg->nibbles < 1U) || (cfg->nibbles > 6U)
        || (cfg->crc > DK_SENT_CRC_OFF) || (cfg->pause > 1U) || (cfg->cal25 > 1U)) { return DK_E_PARAM; }
    for (k = 0U; k < DK_SENT_PADS; k++) {
        if ((cfg->pad != DK_ROUTE_NONE) && (k_sent_in[module][channel][k].pad == cfg->pad)) { sss = k_sent_in[module][channel][k].sss; }
    }
    if (sss == 0U) { return DK_E_PARAM; }                           /* pad cannot drive this channel */
    if (g_sent_on[module][channel] != 0U) { return DK_OK; }
    bit = 1UL << channel;
    sh = 28U - (4U * channel);
    DK_SRX_CHNL_EN(module) &= ~bit;                                  /* channel settings only while off */
    if ((DK_SRX_GBL_CTRL(module) & DK_SRX_GBL_SENT_EN) == 0UL) {
        DK_SRX_GBL_CTRL(module) = DK_SRX_TSPRSC_1US | DK_SRX_GBL_FAST_CLR | DK_SRX_GBL_DBG_FRZ;
    }
    DK_SIUL2_MSCR(cfg->pad) = DK_MSCR_IBE;
    DK_SIUL2_IMCR(k_sent_imcr[module] + channel) = sss;
    DK_SRX_DATA_CTRL1(module) = (DK_SRX_DATA_CTRL1(module) & ~(0x7UL << sh)) | ((uint32_t)cfg->nibbles << sh);
    DK_SRX_CLK_CTRL(module, channel) = (DK_CLK_SENT_HZ / 1000000UL) * (uint32_t)cfg->tick_us;
    DK_SRX_CLK_CTRL(module, channel) |= DK_SRX_COMP_EN;              /* after PRSC (RM) */
    DK_SRX_CONFIG(module, channel) = sent_config(cfg);
    DK_SRX_STATUS(module, channel) = 0xFFFFFFFFUL;
    DK_SRX_GBL_CTRL(module) |= DK_SRX_GBL_SENT_EN;                   /* last module setting (RM 51.3.1) */
    DK_SRX_CHNL_EN(module) |= bit;
    g_sent_count[module][channel] = cfg->nibbles;
    g_sent_on[module][channel] = 1U;
    return DK_OK;
}

dk_status_t dk_sent_read(uint8_t module, uint8_t channel, uint8_t nibbles[6], uint8_t *fresh)
{
    uint32_t data;
    uint32_t st;
    uint8_t i;
    dk_status_t s = DK_OK;
    if ((module >= DK_SENT_MODULES) || (channel >= DK_SENT_CHANNELS) || (nibbles == 0) || (fresh == 0)) { return DK_E_PARAM; }
    if (g_sent_on[module][channel] == 0U) { return DK_E_DEVICE; }
    *fresh = 0U;
    st = DK_SRX_STATUS(module, channel) & DK_SRX_ST_FMSG_ERR;
    if (st != 0UL) {
        DK_SRX_STATUS(module, channel) = st;                         /* w1c */
        s = DK_E_DEVICE;                                             /* CRC, nibble, pulse or overflow */
    }
    if ((DK_SRX_FMSG_RDY(module) & (1UL << channel)) != 0UL) {
        data = DK_SRX_DATA(module, channel);
        (void)DK_SRX_CRC(module, channel);
        (void)DK_SRX_TS(module, channel);                            /* third read releases (FAST_CLR) */
        for (i = 0U; i < 6U; i++) {
            g_sent_nib[module][channel][i] = (i < g_sent_count[module][channel])
                ? (uint8_t)((data >> (20U - (4U * i))) & 0xFUL) : 0U;
        }
        *fresh = 1U;
    }
    for (i = 0U; i < 6U; i++) { nibbles[i] = g_sent_nib[module][channel][i]; }
    return s;
}

/*
 * Purpose: eDMA copy of 8 bytes with one major iteration, software-started and polled to DONE.
 * Rationale: A previous error is cleared (CERR) and DONE cleared (CDNE) before the TCD is rewritten,
 *            so one failed transfer does not make the channel report an error forever.
 * Assumptions: 32-bit system addresses; the data cache is off (startup.S DCACHE_ENABLE 0), so the
 *              block buffers need no cache maintenance. Register layout: tests/test_regs_map.c.
 * Reference: Req: HW-11, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static uint8_t g_edma_on[DK_EDMA_CHANNELS];

dk_status_t dk_edma_init(uint8_t channel)
{
    if (channel >= DK_EDMA_CHANNELS) { return DK_E_PARAM; }
    g_edma_on[channel] = 1U;
    return DK_OK;
}

dk_status_t dk_edma_copy8(uint8_t channel, uint8_t start, const uint8_t src[8], uint8_t dst[8], uint8_t *done)
{
    uint32_t t;
    uint32_t spin = 0UL;
    if ((channel >= DK_EDMA_CHANNELS) || (src == 0) || (dst == 0) || (done == 0)) { return DK_E_PARAM; }
    if (g_edma_on[channel] == 0U) { return DK_E_DEVICE; }
    *done = 0U;
    if (start == 0U) { return DK_OK; }
    t = DK_EDMA_TCD(channel);
    DK_EDMA_CERR = channel;
    DK_EDMA_CDNE = channel;
    DK_REG32(t + DK_TCD_SADDR) = (uint32_t)(uintptr_t)src;
    DK_REG32(t + DK_TCD_ATTR_SOFF) = 0x00000001UL;          /* 8-bit transfers, SOFF 1 */
    DK_REG32(t + DK_TCD_NBYTES) = 8UL;
    DK_REG32(t + DK_TCD_SLAST) = 0UL;
    DK_REG32(t + DK_TCD_DADDR) = (uint32_t)(uintptr_t)dst;
    DK_REG32(t + DK_TCD_CITER_DOFF) = 0x00010001UL;         /* CITER 1, DOFF 1 */
    DK_REG32(t + DK_TCD_DLAST) = 0UL;
    DK_REG32(t + DK_TCD_BITER_CSR) = 0x00010000UL;          /* BITER 1 */
    DK_EDMA_SSRT = channel;
    while (((DK_REG32(t + DK_TCD_BITER_CSR) & DK_TCD_CSR_DONE) == 0UL) && (spin < DK_SPIN_MAX)) {
        if ((DK_EDMA_ERR & (1UL << channel)) != 0UL) { return DK_E_DEVICE; }   /* channel halted */
        spin++;
    }
    if (spin >= DK_SPIN_MAX) { return DK_E_TIMEOUT; }
    DK_EDMA_CDNE = channel;
    if ((DK_EDMA_ERR & (1UL << channel)) != 0UL) { return DK_E_DEVICE; }
    *done = 1U;
    return DK_OK;
}

/*
 * Purpose: INTC software-settable interrupts 1..15 for the Software Interrupt blocks.
 * Rationale: The ISR clears SSCIRn first (RM 21.5.5: the request stays asserted until CLR is
 *            written), counts, then runs the handler the Path A block registered, so a raise from
 *            inside the handler is not lost. Path B reads the count with dk_swi_take.
 * Assumptions: Channel 0 is the FreeRTOS yield (vPortYieldISR) and is never initialized here.
 *              Handlers run with MSR[EE] clear, so take only masks interrupts around its read. With
 *              MSR[EE] clear (bare-metal runtime) no ISR runs; take then polls SSCIRn (CLR reads as
 *              the pending flag, RM 21.5.5) so the count still advances, once per step at most.
 * Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
 * Reference: MPC5744PRM Rev 6.1, sections 21.5.5 (INTC_SSCIRn) and 21.5.6 (INTC_PSRn)
 */
static dk_swi_fn_t g_swi_fn[DK_SWI_LAST + 1U];
static volatile uint32_t g_swi_count[DK_SWI_LAST + 1U];

static int swi_bad(uint8_t ch)
{
    return (ch < DK_SWI_FIRST) || (ch > DK_SWI_LAST);
}

dk_status_t dk_swi_init(uint8_t ch, uint8_t prio, dk_swi_fn_t fn)
{
    if (swi_bad(ch) || (prio < 1U) || (prio > 15U)) { return DK_E_PARAM; }
    g_swi_fn[ch] = fn;
    g_swi_count[ch] = 0UL;
    DK_INTC_SSCIR(ch) = DK_INTC_SSCIR_CLR;
    DK_INTC_PSR(ch) = (uint16_t)(DK_INTC_PSR_CPU0 | prio);
    return DK_OK;
}

dk_status_t dk_swi_raise(uint8_t ch)
{
    if (swi_bad(ch)) { return DK_E_PARAM; }
    DK_INTC_SSCIR(ch) = DK_INTC_SSCIR_SET;
    return DK_OK;
}

dk_status_t dk_swi_take(uint8_t ch, uint32_t *count)
{
    uint32_t msr;
    if (swi_bad(ch) || (count == 0)) { return DK_E_PARAM; }
    __asm__ volatile ("mfmsr %0" : "=r" (msr));
    __asm__ volatile ("wrteei 0" ::: "memory");
    if (((msr & 0x00008000UL) == 0UL) && ((DK_INTC_SSCIR(ch) & DK_INTC_SSCIR_CLR) != 0U)) {
        dk_swi_isr(ch);   /* MSR[EE] clear (bare-metal runtime): no ISR runs, so poll the flag */
    }
    *count = g_swi_count[ch];
    g_swi_count[ch] = 0UL;
    __asm__ volatile ("wrtee %0" :: "r" (msr) : "memory");
    return DK_OK;
}

void dk_swi_isr(uint8_t ch)
{
    DK_INTC_SSCIR(ch) = DK_INTC_SSCIR_CLR;
    g_swi_count[ch]++;
    if (g_swi_fn[ch] != 0) { g_swi_fn[ch](); }
}

/* One vector per channel (INTC vectors 1..15 in intc_SW_mode_isr_vectors_MPC5744P.c). */
#define DK_SWI_VECTOR(n) void dk_swi_isr##n(void); void dk_swi_isr##n(void) { dk_swi_isr((uint8_t)(n)); }
DK_SWI_VECTOR(1) DK_SWI_VECTOR(2) DK_SWI_VECTOR(3) DK_SWI_VECTOR(4) DK_SWI_VECTOR(5)
DK_SWI_VECTOR(6) DK_SWI_VECTOR(7) DK_SWI_VECTOR(8) DK_SWI_VECTOR(9) DK_SWI_VECTOR(10)
DK_SWI_VECTOR(11) DK_SWI_VECTOR(12) DK_SWI_VECTOR(13) DK_SWI_VECTOR(14) DK_SWI_VECTOR(15)
