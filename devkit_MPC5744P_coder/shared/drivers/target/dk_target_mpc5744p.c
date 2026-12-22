/*
 * Purpose: MPC5744P register implementation of the dk_drivers.h interface.
 * Rationale: Path B target builds link this file. All drivers poll with
 *   bounded loops, so no interrupt vector or DMA channel is claimed and no
 *   step blocks longer than DK_SPIN_MAX iterations.
 * Assumptions: Startup code has configured clocks and MC_ME peripheral run
 *   modes so SIUL2, ADC, PIT, STM, FlexCAN and LINFlexD are clocked. The
 *   FlexCAN protocol clock is the 40 MHz oscillator and the LINFlexD clock is
 *   DK_LIN_CLK_HZ.
 * Constraints: Register addresses and bit positions below were written from
 *   the MPC5744P reference manual without a header file in this repository.
 *   They are not yet checked on hardware and must be verified on the bench.
 * Reference: Req: HW-01, HW-03, HW-05, HW-06, HW-07, DP-010, DP-010-1, plans/20261222_125823_path-b-system-object-target.md
 * Verification: PENDING (VT-03 bench)
 */
#include "dk_drivers.h"

#include <stddef.h>

#ifndef DK_LIN_CLK_HZ
#define DK_LIN_CLK_HZ   80000000UL
#endif
#ifndef DK_CAN_CLK_HZ
#define DK_CAN_CLK_HZ   40000000UL
#endif
#define DK_SPIN_MAX     10000UL

#define DK_REG32(a)  (*(volatile uint32_t *)(a))
#define DK_REG8(a)   (*(volatile uint8_t *)(a))

/* SIUL2 */
#define SIUL2_BASE        0xFFFC0000UL
#define SIUL2_MSCR(n)     DK_REG32(SIUL2_BASE + 0x240UL + (4UL * (uint32_t)(n)))
#define SIUL2_GPDO(n)     DK_REG8(SIUL2_BASE + 0x1300UL + (uint32_t)(n))
#define SIUL2_GPDI(n)     DK_REG8(SIUL2_BASE + 0x1500UL + (uint32_t)(n))
#define MSCR_OBE          0x02000000UL
#define MSCR_IBE          0x00080000UL
#define MSCR_PUS          0x00020000UL
#define MSCR_PUE          0x00010000UL

/* SARADC */
static const uint32_t k_adc_base[4] = { 0xFFE00000UL, 0xFFE04000UL, 0xFBE00000UL, 0xFBE04000UL };
#define ADC_MCR(b)        DK_REG32((b) + 0x000UL)
#define ADC_ISR(b)        DK_REG32((b) + 0x010UL)
#define ADC_NCMR0(b)      DK_REG32((b) + 0x0A4UL)
#define ADC_CDR(b, c)     DK_REG32((b) + 0x100UL + (4UL * (uint32_t)(c)))
#define ADC_MCR_PWDN      0x00000001UL
#define ADC_MCR_NSTART    0x01000000UL
#define ADC_ISR_ECH       0x00000001UL
#define ADC_CDR_VALID     0x00080000UL

/* PIT and STM */
#define PIT_BASE          0xFFF84000UL
#define PIT_MCR           DK_REG32(PIT_BASE)
#define PIT_LDVAL(c)      DK_REG32(PIT_BASE + 0x100UL + (0x10UL * (uint32_t)(c)))
#define PIT_CVAL(c)       DK_REG32(PIT_BASE + 0x104UL + (0x10UL * (uint32_t)(c)))
#define PIT_TCTRL(c)      DK_REG32(PIT_BASE + 0x108UL + (0x10UL * (uint32_t)(c)))
#define STM_BASE          0xFC068000UL
#define STM_CR            DK_REG32(STM_BASE)
#define STM_CNT           DK_REG32(STM_BASE + 0x4UL)

/* FlexCAN */
static const uint32_t k_can_base[3] = { 0xFFEC0000UL, 0xFBEC0000UL, 0xFFEC8000UL };
#define CAN_MCR(b)        DK_REG32((b) + 0x000UL)
#define CAN_CTRL1(b)      DK_REG32((b) + 0x004UL)
#define CAN_ESR1(b)       DK_REG32((b) + 0x020UL)
#define CAN_IFLAG1(b)     DK_REG32((b) + 0x030UL)
#define CAN_MB_CS(b, m)   DK_REG32((b) + 0x080UL + (16UL * (uint32_t)(m)))
#define CAN_MB_ID(b, m)   DK_REG32((b) + 0x084UL + (16UL * (uint32_t)(m)))
#define CAN_MB_D0(b, m)   DK_REG32((b) + 0x088UL + (16UL * (uint32_t)(m)))
#define CAN_MB_D1(b, m)   DK_REG32((b) + 0x08CUL + (16UL * (uint32_t)(m)))
#define CAN_RXIMR(b, m)   DK_REG32((b) + 0x880UL + (4UL * (uint32_t)(m)))
#define CAN_MCR_MDIS      0x80000000UL
#define CAN_MCR_FRZ       0x40000000UL
#define CAN_MCR_HALT      0x10000000UL
#define CAN_MCR_FRZACK    0x01000000UL
#define CAN_MCR_SRXDIS    0x00020000UL
#define CAN_MCR_IRMQ      0x00010000UL
#define CAN_ESR1_BUSOFF   0x00000020UL
#define CAN_CS_IDE        0x00200000UL
#define CAN_CS_SRR        0x00400000UL
#define CAN_CODE(cs)      (((cs) >> 24) & 0xFUL)
#define CAN_CODE_RX_EMPTY 0x4UL
#define CAN_CODE_RX_FULL  0x2UL
#define CAN_CODE_RX_OVR   0x6UL
#define CAN_CODE_TX_INACT 0x8UL
#define CAN_CODE_TX_DATA  0xCUL

/* LINFlexD */
static const uint32_t k_lin_base[2] = { 0xFFE8C000UL, 0xFBE8C000UL };
#define LIN_LINCR1(b)     DK_REG32((b) + 0x00UL)
#define LIN_UARTCR(b)     DK_REG32((b) + 0x10UL)
#define LIN_UARTSR(b)     DK_REG32((b) + 0x14UL)
#define LIN_LINFBRR(b)    DK_REG32((b) + 0x24UL)
#define LIN_LINIBRR(b)    DK_REG32((b) + 0x28UL)
#define LIN_BDRL(b)       DK_REG32((b) + 0x38UL)
#define LIN_BDRM(b)       DK_REG32((b) + 0x3CUL)
#define LIN_UARTSR_DTF    0x00000002UL
#define LIN_UARTSR_DRF    0x00000004UL
#define LIN_UARTSR_BOF    0x00000080UL
#define LIN_UARTSR_RMB    0x00000200UL

static uint32_t g_can_ext_mask[3][2];  /* tx extended flags, mailboxes 0..63 */

/* ---------------- GPIO ---------------- */

void dk_gpio_init(uint16_t pad, uint8_t dir, uint8_t pull, uint8_t initial)
{
    uint32_t mscr = 0UL;
    if (dir == DK_DIR_OUTPUT) {
        /* Defined output state before the output buffer is enabled (DP-010). */
        SIUL2_GPDO(pad) = (uint8_t)(initial != 0U);
        mscr |= MSCR_OBE;
    } else {
        mscr |= MSCR_IBE;
        if (pull == DK_PULL_UP) {
            mscr |= MSCR_PUE | MSCR_PUS;
        } else if (pull == DK_PULL_DOWN) {
            mscr |= MSCR_PUE;
        } else {
            /* No pull. */
        }
    }
    SIUL2_MSCR(pad) = mscr;
}

void dk_gpio_write(uint16_t pad, uint8_t value)
{
    SIUL2_GPDO(pad) = (uint8_t)(value != 0U);
}

uint8_t dk_gpio_read(uint16_t pad)
{
    return (uint8_t)(SIUL2_GPDI(pad) & 1U);
}

void dk_gpio_deinit(uint16_t pad)
{
    /* Safe state: output buffer off, input off, no pull. */
    SIUL2_MSCR(pad) = 0UL;
}

/* ---------------- ADC ---------------- */

void dk_adc_init(uint8_t module, uint8_t channel)
{
    uint32_t b = k_adc_base[module & 3U];
    ADC_MCR(b) &= ~ADC_MCR_PWDN;
    ADC_NCMR0(b) |= (1UL << channel);
}

uint16_t dk_adc_read(uint8_t module, uint8_t channel)
{
    uint32_t b = k_adc_base[module & 3U];
    uint32_t spin = 0UL;
    uint32_t cdr;
    ADC_ISR(b) = ADC_ISR_ECH;
    ADC_MCR(b) |= ADC_MCR_NSTART;
    while (((ADC_ISR(b) & ADC_ISR_ECH) == 0UL) && (spin < DK_SPIN_MAX)) {
        spin++;
    }
    cdr = ADC_CDR(b, channel);
    if ((cdr & ADC_CDR_VALID) == 0UL) {
        return 0U;
    }
    return (uint16_t)(cdr & 0x0FFFUL);
}

void dk_adc_deinit(uint8_t module, uint8_t channel)
{
    uint32_t b = k_adc_base[module & 3U];
    ADC_NCMR0(b) &= ~(1UL << channel);
}

/* ---------------- PIT and STM ---------------- */

void dk_pit_init(uint8_t channel, uint32_t load, uint32_t step_ticks)
{
    (void)step_ticks;
    PIT_MCR = 0x1UL; /* module enabled (MDIS clear), frozen in debug */
    PIT_TCTRL(channel) = 0UL;
    PIT_LDVAL(channel) = load;
    PIT_TCTRL(channel) = 0x1UL; /* TEN */
}

uint32_t dk_pit_read(uint8_t channel)
{
    return PIT_CVAL(channel);
}

void dk_pit_deinit(uint8_t channel)
{
    PIT_TCTRL(channel) = 0UL;
}

void dk_stm_init(uint8_t module, uint16_t prescaler, uint32_t step_ticks)
{
    (void)module;
    (void)step_ticks;
    STM_CR = ((((uint32_t)prescaler - 1UL) & 0xFFUL) << 8) | 0x2UL | 0x1UL;
}

uint32_t dk_stm_read(uint8_t module)
{
    (void)module;
    return STM_CNT;
}

void dk_stm_deinit(uint8_t module)
{
    (void)module;
    STM_CR = 0UL;
}

/* ---------------- FlexCAN ---------------- */

static void dk_can_freeze(uint32_t b, uint8_t on)
{
    uint32_t spin = 0UL;
    if (on != 0U) {
        CAN_MCR(b) |= CAN_MCR_FRZ | CAN_MCR_HALT;
        while (((CAN_MCR(b) & CAN_MCR_FRZACK) == 0UL) && (spin < DK_SPIN_MAX)) {
            spin++;
        }
    } else {
        CAN_MCR(b) &= ~(CAN_MCR_FRZ | CAN_MCR_HALT);
        while (((CAN_MCR(b) & CAN_MCR_FRZACK) != 0UL) && (spin < DK_SPIN_MAX)) {
            spin++;
        }
    }
}

void dk_can_init(uint8_t module, uint32_t bit_rate)
{
    uint32_t b = k_can_base[module % 3U];
    uint32_t m;
    /* 16 time quanta: sync 1, PROPSEG 7, PSEG1 4, PSEG2 4, sample point 75 %. */
    uint32_t presdiv = (DK_CAN_CLK_HZ / (bit_rate * 16UL)) - 1UL;
    CAN_MCR(b) &= ~CAN_MCR_MDIS;
    dk_can_freeze(b, 1U);
    CAN_CTRL1(b) = ((presdiv & 0xFFUL) << 24) | (3UL << 22) | (3UL << 19) | (3UL << 16) | 6UL;
    CAN_MCR(b) = (CAN_MCR(b) & ~0x7FUL) | CAN_MCR_SRXDIS | CAN_MCR_IRMQ | 63UL;
    for (m = 0UL; m < 64UL; m++) {
        CAN_MB_CS(b, m) = 0UL;
        CAN_RXIMR(b, m) = 0xFFFFFFFFUL;
    }
    g_can_ext_mask[module % 3U][0] = 0UL;
    g_can_ext_mask[module % 3U][1] = 0UL;
    dk_can_freeze(b, 0U);
}

void dk_can_tx_config(uint8_t module, uint8_t mailbox, uint32_t id, uint8_t extended)
{
    uint32_t b = k_can_base[module % 3U];
    uint32_t w = (uint32_t)mailbox >> 5;
    uint32_t bit = 1UL << ((uint32_t)mailbox & 31UL);
    CAN_MB_CS(b, mailbox) = CAN_CODE_TX_INACT << 24;
    CAN_MB_ID(b, mailbox) = (extended != 0U) ? (id & 0x1FFFFFFFUL) : ((id & 0x7FFUL) << 18);
    if (extended != 0U) {
        g_can_ext_mask[module % 3U][w] |= bit;
    } else {
        g_can_ext_mask[module % 3U][w] &= ~bit;
    }
}

uint8_t dk_can_send(uint8_t module, uint8_t mailbox, const uint8_t *data, uint8_t len)
{
    uint32_t b = k_can_base[module % 3U];
    uint32_t code;
    uint32_t cs;
    uint32_t ext = g_can_ext_mask[module % 3U][(uint32_t)mailbox >> 5] & (1UL << ((uint32_t)mailbox & 31UL));
    uint8_t d[8] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };
    uint8_t i;
    if (len > DK_CAN_MAX_DLC) {
        return DK_ERROR;
    }
    if ((CAN_ESR1(b) & CAN_ESR1_BUSOFF) != 0UL) {
        return DK_BUS_OFF;
    }
    code = CAN_CODE(CAN_MB_CS(b, mailbox));
    if (code == CAN_CODE_TX_DATA) {
        return DK_BUSY;
    }
    for (i = 0U; i < len; i++) {
        d[i] = data[i];
    }
    CAN_IFLAG1(b) = (mailbox < 32U) ? (1UL << mailbox) : 0UL;
    CAN_MB_D0(b, mailbox) = ((uint32_t)d[0] << 24) | ((uint32_t)d[1] << 16) | ((uint32_t)d[2] << 8) | (uint32_t)d[3];
    CAN_MB_D1(b, mailbox) = ((uint32_t)d[4] << 24) | ((uint32_t)d[5] << 16) | ((uint32_t)d[6] << 8) | (uint32_t)d[7];
    cs = (CAN_CODE_TX_DATA << 24) | ((uint32_t)len << 16);
    if (ext != 0UL) {
        cs |= CAN_CS_IDE | CAN_CS_SRR;
    }
    CAN_MB_CS(b, mailbox) = cs;
    return DK_OK;
}

void dk_can_rx_config(uint8_t module, uint8_t mailbox, uint32_t id, uint32_t mask, uint8_t extended)
{
    uint32_t b = k_can_base[module % 3U];
    dk_can_freeze(b, 1U);
    CAN_RXIMR(b, mailbox) = (extended != 0U) ? (mask & 0x1FFFFFFFUL) : ((mask & 0x7FFUL) << 18);
    dk_can_freeze(b, 0U);
    CAN_MB_CS(b, mailbox) = 0UL;
    CAN_MB_ID(b, mailbox) = (extended != 0U) ? (id & 0x1FFFFFFFUL) : ((id & 0x7FFUL) << 18);
    CAN_MB_CS(b, mailbox) = (CAN_CODE_RX_EMPTY << 24) | ((extended != 0U) ? CAN_CS_IDE : 0UL);
}

uint8_t dk_can_receive(uint8_t module, uint8_t mailbox, uint8_t *data, uint8_t *len, uint32_t *id)
{
    uint32_t b = k_can_base[module % 3U];
    uint32_t cs;
    uint32_t code;
    uint32_t raw;
    uint32_t d0;
    uint32_t d1;
    uint8_t st = DK_OK;
    if ((CAN_ESR1(b) & CAN_ESR1_BUSOFF) != 0UL) {
        return DK_BUS_OFF;
    }
    cs = CAN_MB_CS(b, mailbox); /* reading CS locks the mailbox */
    code = CAN_CODE(cs);
    if ((code != CAN_CODE_RX_FULL) && (code != CAN_CODE_RX_OVR)) {
        (void)DK_REG32(b + 0x008UL); /* TIMER read releases the mailbox lock */
        return DK_NO_DATA;
    }
    if (code == CAN_CODE_RX_OVR) {
        st = DK_OVERFLOW;
    }
    raw = CAN_MB_ID(b, mailbox);
    *id = ((cs & CAN_CS_IDE) != 0UL) ? (raw & 0x1FFFFFFFUL) : ((raw >> 18) & 0x7FFUL);
    *len = (uint8_t)((cs >> 16) & 0xFUL);
    if (*len > DK_CAN_MAX_DLC) {
        *len = (uint8_t)DK_CAN_MAX_DLC;
    }
    d0 = CAN_MB_D0(b, mailbox);
    d1 = CAN_MB_D1(b, mailbox);
    data[0] = (uint8_t)(d0 >> 24);
    data[1] = (uint8_t)(d0 >> 16);
    data[2] = (uint8_t)(d0 >> 8);
    data[3] = (uint8_t)d0;
    data[4] = (uint8_t)(d1 >> 24);
    data[5] = (uint8_t)(d1 >> 16);
    data[6] = (uint8_t)(d1 >> 8);
    data[7] = (uint8_t)d1;
    CAN_MB_CS(b, mailbox) = (CAN_CODE_RX_EMPTY << 24) | (cs & CAN_CS_IDE);
    if (mailbox < 32U) {
        CAN_IFLAG1(b) = 1UL << mailbox;
    }
    (void)DK_REG32(b + 0x008UL); /* TIMER read releases the mailbox lock */
    return st;
}

void dk_can_deinit(uint8_t module)
{
    uint32_t b = k_can_base[module % 3U];
    dk_can_freeze(b, 1U);
    CAN_MCR(b) |= CAN_MCR_MDIS;
}

/* ---------------- LINFlexD UART ---------------- */

void dk_uart_init(uint8_t instance, uint32_t baud_rate)
{
    uint32_t b = k_lin_base[instance & 1U];
    uint32_t div16 = (DK_LIN_CLK_HZ + (baud_rate / 2UL)) / baud_rate; /* clk / baud = 16 * (IBR + FBR/16) */
    LIN_LINCR1(b) = 0x1UL;                      /* INIT, leave SLEEP */
    LIN_UARTCR(b) = 0x1UL;                      /* UART mode first */
    LIN_UARTCR(b) = 0x1UL | 0x2UL | 0x10UL | 0x20UL; /* 8 bit, no parity, TX and RX enabled */
    LIN_LINIBRR(b) = div16 >> 4;
    LIN_LINFBRR(b) = div16 & 0xFUL;
    LIN_LINCR1(b) = 0UL;                        /* leave INIT */
}

uint8_t dk_uart_write(uint8_t instance, const uint8_t *data, uint8_t len)
{
    uint32_t b = k_lin_base[instance & 1U];
    uint8_t i;
    if (len > DK_UART_MAX_LEN) {
        return DK_ERROR;
    }
    for (i = 0U; i < len; i++) {
        uint32_t spin = 0UL;
        LIN_BDRL(b) = (uint32_t)data[i];
        while (((LIN_UARTSR(b) & LIN_UARTSR_DTF) == 0UL) && (spin < DK_SPIN_MAX)) {
            spin++;
        }
        if (spin >= DK_SPIN_MAX) {
            return DK_TIMEOUT;
        }
        LIN_UARTSR(b) = LIN_UARTSR_DTF;
    }
    return DK_OK;
}

uint8_t dk_uart_read(uint8_t instance, uint8_t *data, uint8_t max_len, uint8_t *len)
{
    uint32_t b = k_lin_base[instance & 1U];
    uint8_t n = 0U;
    uint8_t st;
    uint8_t i;
    while ((n < max_len) && ((LIN_UARTSR(b) & LIN_UARTSR_DRF) != 0UL)) {
        data[n] = (uint8_t)(LIN_BDRM(b) & 0xFFUL);
        LIN_UARTSR(b) = LIN_UARTSR_DRF | LIN_UARTSR_RMB;
        n++;
    }
    for (i = n; i < max_len; i++) {
        data[i] = 0U;
    }
    *len = n;
    st = (n > 0U) ? DK_OK : DK_NO_DATA;
    if ((LIN_UARTSR(b) & LIN_UARTSR_BOF) != 0UL) {
        LIN_UARTSR(b) = LIN_UARTSR_BOF;
        st = DK_OVERFLOW;
    }
    return st;
}

void dk_uart_deinit(uint8_t instance)
{
    uint32_t b = k_lin_base[instance & 1U];
    LIN_LINCR1(b) = 0x1UL;
    LIN_UARTCR(b) = 0x1UL;
}
