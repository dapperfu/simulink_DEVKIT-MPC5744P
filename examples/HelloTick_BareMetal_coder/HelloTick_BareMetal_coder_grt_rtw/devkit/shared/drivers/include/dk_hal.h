/*
 * Purpose: One driver C interface used by generated code on the host and on the MPC5744P.
 * Rationale: SIL substitutes drivers by linking a different implementation of this header,
 *            so generated algorithm code is identical between SIL and target builds.
 * Assumptions: Callers are single threaded per resource; buffers are owned by the caller.
 * Constraints: No heap use (DP-010-1); every call is bounded and returns a status.
 * Reference: Req: SIL-002-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: DP-010-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#ifndef DK_HAL_H
#define DK_HAL_H

#include <stdint.h>

#define DK_HAL_VERSION 1U

typedef enum {
    DK_OK = 0,
    DK_E_PARAM = 1,      /* argument out of range */
    DK_E_DIR = 2,        /* operation not valid for the pad direction */
    DK_E_TIMEOUT = 3,    /* bounded wait expired */
    DK_E_BUSY = 4,       /* no free mailbox or buffer */
    DK_E_OVERFLOW = 5,   /* receive data lost */
    DK_E_BUSOFF = 6,     /* CAN controller bus-off */
    DK_E_DEVICE = 7      /* peripheral reported an error */
} dk_status_t;

typedef enum { DK_DIR_IN = 0, DK_DIR_OUT = 1 } dk_dir_t;
typedef enum { DK_PULL_NONE = 0, DK_PULL_UP = 1, DK_PULL_DOWN = 2 } dk_pull_t;

#define DK_GPIO_PAD_MAX 143U   /* PA0..PJ15 index range on the 144LQFP package */
#define DK_ADC_MODULES 4U
#define DK_ADC_CHANNELS 16U
#define DK_PIT_CHANNELS 4U
#define DK_PIT_CH_TICK  0U   /* PIT_0 channel 0 is the base-rate tick (HW-05-1): not for blocks */
#define DK_STM_CHANNELS 4U
#define DK_CAN_MODULES 3U
#define DK_UART_INSTANCES 2U
#define DK_LIN_INSTANCE  0U   /* LINFlexD_0: LIN transceiver, LIN only (HW-07-1) */
#define DK_UART_INSTANCE 1U   /* LINFlexD_1: OpenSDA serial link to the PC, UART only */
#define DK_UART_BUF 64U
#define DK_EIRQ_MAX 31U
#define DK_PWM_MODULES 2U
#define DK_PWM_SUBMODULES 4U
#define DK_PWM_CHANNELS 2U
#define DK_PAD_NONE 0xFFFFU
#define DK_ETIMER_MODULES 3U
#define DK_ETIMER_CHANNELS 6U
#define DK_SPI_MODULES 4U
#define DK_SPI_CS 8U
#define DK_SENT_MODULES 2U
#define DK_SENT_CHANNELS 2U
#define DK_EDMA_CHANNELS 16U

/* SIUL2 digital I/O (HW-01) */
dk_status_t dk_gpio_init(uint16_t pad, dk_dir_t dir, dk_pull_t pull, uint8_t init_level);
dk_status_t dk_gpio_write(uint16_t pad, uint8_t level);
dk_status_t dk_gpio_read(uint16_t pad, uint8_t *level);

/* ADC (HW-03, HW-03-2): one-shot normal conversion with the ADC Config block's settings. raw is
 * 0..4095 right-aligned or 0..65520 (12 bits in 15:4) left-aligned. A module is initialized once;
 * calibration always runs at power-up. */
#define DK_ADC_CLK_80MHZ  0U
#define DK_ADC_CLK_40MHZ  1U
#define DK_ADC_SAMPLE_MIN 8U     /* RM 36.4.14: fewer cycles still sample for 8 */
#define DK_ADC_ALIGN_RIGHT 0U
#define DK_ADC_ALIGN_LEFT  1U
typedef struct {
    uint8_t clock;       /* DK_ADC_CLK_80MHZ or DK_ADC_CLK_40MHZ (AD_clk) */
    uint8_t sample;      /* sample phase, DK_ADC_SAMPLE_MIN..255 AD_clk cycles */
    uint8_t align;       /* DK_ADC_ALIGN_RIGHT or DK_ADC_ALIGN_LEFT */
} dk_adc_cfg_t;
dk_status_t dk_adc_init(uint8_t module, const dk_adc_cfg_t *cfg);
/* Validates (module, channel) against RM Table 35-1 and switches the channel's pad to analog. */
dk_status_t dk_adc_channel_init(uint8_t module, uint8_t channel);
dk_status_t dk_adc_read(uint8_t module, uint8_t channel, uint16_t *raw);

/* PIT and STM (HW-05): free-running counters */
dk_status_t dk_pit_init(uint8_t channel, uint32_t period_ticks);
dk_status_t dk_pit_read(uint8_t channel, uint32_t *elapsed);
dk_status_t dk_stm_init(void);
dk_status_t dk_stm_read(uint32_t *count);

/* FlexCAN (HW-06) */
dk_status_t dk_can_init(uint8_t module, uint32_t bitrate);
dk_status_t dk_can_tx(uint8_t module, uint32_t id, uint8_t extended, uint8_t dlc, const uint8_t data[8]);
/* Filters are registered at init (module in Freeze); the module starts on the first tx/rx. A new
 * filter after start returns DK_E_BUSY; a second bit rate on one module returns DK_E_PARAM. */
dk_status_t dk_can_rx_filter(uint8_t module, uint32_t id, uint32_t mask, uint8_t extended);
dk_status_t dk_can_rx(uint8_t module, uint32_t id, uint32_t mask, uint8_t extended, uint8_t data[8], uint8_t *dlc, uint8_t *fresh);

/* LINFlexD UART (HW-07). format packs the frame: parity (DK_UART_PARITY_*) in bits 0..1 and
 * 2 stop bits in bit 2; bit 3 (DK_UART_ALT_PINS) routes LINFlexD_1 to PF14 TX / PF15 RX
 * instead of PD9 / PD12; data is 8 bits. One baud and format per instance: a second init asking
 * for another returns DK_E_PARAM. */
#define DK_UART_PARITY_NONE 0U
#define DK_UART_PARITY_EVEN 1U
#define DK_UART_PARITY_ODD  2U
#define DK_UART_FORMAT(parity, stop_bits) ((uint8_t)((parity) | (((stop_bits) == 2U) ? 4U : 0U)))
#define DK_UART_ALT_PINS 8U
#define DK_UART_8N1 DK_UART_FORMAT(DK_UART_PARITY_NONE, 1U)
dk_status_t dk_uart_init(uint8_t instance, uint32_t baud, uint8_t format);
dk_status_t dk_uart_tx(uint8_t instance, const uint8_t *data, uint16_t len, uint16_t *sent);
dk_status_t dk_uart_rx(uint8_t instance, uint8_t *buf, uint16_t max, uint16_t *count);
/* LINFlexD_1 RX interrupt handler (INTC vector 380): moves received bytes into the ring that
 * dk_uart_rx drains (HW-07-2). Target only; listed in the INTC vector table. */
void dk_uart_rx_isr1(void);
#define DK_UART_RING 256U   /* bytes held per instance between dk_uart_rx calls */

/* INTC software-settable interrupts 1..15 (HW-11-2); channel 0 is the FreeRTOS yield. init routes
 * channel ch to core 0 at INTC priority prio (1..15) and records fn (may be 0), which the
 * channel's ISR runs after clearing SSCIRn and counting. raise sets SSCIRn. take returns and resets
 * the count of ISR runs since the last take. The host HAL runs the ISR at once inside raise. */
#define DK_SWI_FIRST 1U
#define DK_SWI_LAST  15U
typedef void (*dk_swi_fn_t)(void);
dk_status_t dk_swi_init(uint8_t ch, uint8_t prio, dk_swi_fn_t fn);
dk_status_t dk_swi_raise(uint8_t ch);
dk_status_t dk_swi_take(uint8_t ch, uint32_t *count);
void dk_swi_isr(uint8_t ch);   /* body of the per-channel handlers dk_swi_isr1..15 (target) */

/* SIUL2 external interrupt edge counter (HW-01, HW-01-3, C-0004). eirq is the REQ line; its pad is
 * fixed by the RM pin table and routed by the HAL. edge: 1 rising, 2 falling, 3 both. pull:
 * DK_PULL_NONE, DK_PULL_UP, DK_PULL_DOWN. The edge flag is latched by hardware and counted at the
 * block rate, so several edges between two steps count once. */
#define DK_PULL_NONE 0U
#define DK_PULL_UP   1U
#define DK_PULL_DOWN 2U
dk_status_t dk_eirq_init(uint8_t eirq, uint8_t edge, uint8_t pull);
dk_status_t dk_eirq_read(uint8_t eirq, uint32_t *count);

/* On-chip temperature sensor (HW-10, DK-0021): junction temperature in degrees Celsius. adc0 is
 * ADC_0's configuration, which the sensor shares with other ADC_0 blocks. */
dk_status_t dk_tsens_init(const dk_adc_cfg_t *adc0);
dk_status_t dk_tsens_read(float *degc);

/* Software watchdog SWT_0 (HW-13, DK-0024). Once started it cannot be stopped; a missed service
 * within timeout_ms resets the device. kick != 0 services it in this step. */
dk_status_t dk_swt_init(uint32_t timeout_ms);
dk_status_t dk_swt_service(uint8_t kick);

/* Reset cause from MC_RGM (HW-12, DK-0023): destructive flags in bits 31..16, functional in 15..0,
 * captured once at init and then cleared in hardware. */
dk_status_t dk_rgm_init(void);
/* cause: bits 31..16 = MC_RGM_DES, 15..0 = MC_RGM_FES; in each half bits 11..0 are the register
 * bits 11..0, bit 12 = temperature reset (register bit 23), bit 13 = voltage out of range (bit 24). */
dk_status_t dk_rgm_cause(uint32_t *cause);

/* ADC injected conversion (HW-03, DK-0014): when trigger != 0 converts channel ahead of the normal
 * chain and sets fresh; otherwise fresh is 0 and raw holds the last result. */
dk_status_t dk_adc_inject(uint8_t module, uint8_t channel, uint8_t trigger, uint16_t *raw, uint8_t *fresh);

/* FlexPWM edge-aligned output on channel A (0) or B (1) of one submodule (HW-04-2, DK-0015).
 * pad is the SIUL2 MSCR index from the pin table, or DK_PAD_NONE to leave the pads alone; a pad
 * that does not carry the channel is DK_E_PARAM. Both channels of a submodule share its
 * frequency. duty is a fraction clamped to 0..1, NaN rejected. dk_pwm_set_freq retunes the
 * submodule, keeping each channel's duty fraction. All writes apply at the next PWM reload. */
dk_status_t dk_pwm_init(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint32_t frequency_hz);
dk_status_t dk_pwm_set(uint8_t module, uint8_t submodule, uint8_t channel, float duty);
dk_status_t dk_pwm_set_freq(uint8_t module, uint8_t submodule, uint32_t frequency_hz);

/* eTimer input capture of the rising-edge period in timer ticks (HW-05, DK-0016). fresh is 1 when
 * a new period was captured since the last read; otherwise period holds the last value. */
/* pad: one of the pads RM routes to this channel (dk_periph_gen.h k_etm_in); prescale: IP bus / 2^n;
 * edge: DK_ETM_EDGE_RISING or DK_ETM_EDGE_FALLING. */
#define DK_ETM_EDGE_RISING  0U
#define DK_ETM_EDGE_FALLING 1U
dk_status_t dk_etimer_capture_init(uint8_t module, uint8_t channel, uint16_t pad, uint8_t prescale, uint8_t edge);
dk_status_t dk_etimer_capture_read(uint8_t module, uint8_t channel, uint32_t *period, uint8_t *fresh);
/* As dk_etimer_capture_read, and high is the time in ticks from the capture edge to the opposite
 * edge of the same pulse (capture 2), for duty = high / period. */
dk_status_t dk_etimer_capture_read_duty(uint8_t module, uint8_t channel, uint32_t *period, uint32_t *high, uint8_t *fresh);
/* eTimer PWM output (HW-05-2). out indexes k_etm_out (dk_periph_gen.h): one channel and the pad it
 * drives. frequency_hz: DK_ETM_PWM_MIN_HZ..DK_ETM_PWM_MAX_HZ; the driver picks the channel prescaler.
 * active_low inverts the pin. duty is a fraction clamped to 0..1, NaN rejected; 0 and 1 hold the
 * output steadily inactive and active. The output starts inactive. */
#define DK_ETM_PWM_MIN_HZ 1UL    /* below 20 Hz a spare channel is the 32-bit low word */
#define DK_ETM_PWM_MAX_HZ 100000UL
dk_status_t dk_etimer_pwm_init(uint8_t out, uint32_t frequency_hz, uint8_t active_low);
dk_status_t dk_etimer_pwm_set(uint8_t out, float duty);
/* Retune an initialized output to frequency_hz at run time, keeping its polarity and duty. Out of
 * range returns DK_E_PARAM and leaves the output unchanged. */
dk_status_t dk_etimer_pwm_set_freq(uint8_t out, uint32_t frequency_hz);

/* FlexCAN error state (HW-06, DK-0017): transmit and receive error counters and bus-off flag.
 * The module must be initialized by dk_can_init. */
dk_status_t dk_can_status(uint8_t module, uint8_t *tec, uint8_t *rec, uint8_t *bus_off);

/* LINFlexD LIN 2.x master (HW-07, DK-0018). One frame per call: the master sends the header for
 * frame_id (0..63); with publish != 0 it also sends data[8], otherwise it waits for an 8-byte slave
 * response into resp. classic != 0 selects the LIN 1.3 classic checksum, otherwise the LIN 2.x enhanced
 * checksum. One baud and checksum type per instance. An instance used for LIN cannot also be a UART. */
dk_status_t dk_lin_init(uint8_t instance, uint32_t baud, uint8_t classic);
dk_status_t dk_lin_frame(uint8_t instance, uint8_t frame_id, uint8_t publish, const uint8_t data[8], uint8_t resp[8]);

/* DSPI controller transfer (HW-08, DK-0019): len (0..8) 8-bit frames on chip select cs, full duplex;
 * rx receives the same number of bytes. baud must be exact (dk_spi_timing.h). format packs SPI mode
 * 0..3 (CPOL*2 + CPHA) in bits 0..1, LSB first in bit 2 and active-high chip selects in bit 3. One
 * baud and format per module: another returns DK_E_BUSY. */
#define DK_SPI_FORMAT(mode, lsb_first, cs_active_high) \
    ((uint8_t)(((mode) & 3U) | (((lsb_first) != 0U) ? 4U : 0U) | (((cs_active_high) != 0U) ? 8U : 0U)))
#define DK_SPI_MODE0 DK_SPI_FORMAT(0U, 0U, 0U)
dk_status_t dk_spi_init(uint8_t module, uint8_t cs, uint32_t baud, uint8_t format);
dk_status_t dk_spi_xfer(uint8_t module, uint8_t cs, const uint8_t tx[8], uint8_t len, uint8_t rx[8]);

/* SENT (SAE J2716) fast-channel receive (HW-09, HW-09-1, DK-0020) on SRX module 0 or 1, channel 0
 * or 1, with the SENT Config block's settings. nibbles[] holds the data nibbles of the latest frame
 * that passed the checks, unused ones 0; fresh is 1 when a new frame arrived since the last read. */
#define DK_SENT_CRC_REC      0U   /* recommended (J2716 2010+), data nibbles only */
#define DK_SENT_CRC_REC_SC   1U   /* recommended, status and data nibbles */
#define DK_SENT_CRC_LEGACY   2U   /* legacy, data nibbles only */
#define DK_SENT_CRC_LEGACY_SC 3U  /* legacy, status and data nibbles */
#define DK_SENT_CRC_OFF      4U
#define DK_SENT_TICK_MAX_US 90U
typedef struct {
    uint16_t pad;        /* input pad MSCR, one of k_sent_in for the channel */
    uint8_t tick_us;     /* nominal clock tick, 1..DK_SENT_TICK_MAX_US */
    uint8_t nibbles;     /* data nibbles per fast message, 1..6 */
    uint8_t crc;         /* DK_SENT_CRC_* */
    uint8_t pause;       /* 1: frames end with a pause pulse */
    uint8_t cal25;       /* 1: calibration pulse tolerance 25 %, 0: 20 % */
} dk_sent_cfg_t;
dk_status_t dk_sent_init(uint8_t module, uint8_t channel, const dk_sent_cfg_t *cfg);
dk_status_t dk_sent_read(uint8_t module, uint8_t channel, uint8_t nibbles[6], uint8_t *fresh);

/* eDMA memory-to-memory copy of 8 bytes (HW-11, DK-0022): with start != 0 copies src to dst by DMA
 * and waits for completion; done is 1 in that step. Without start, dst is left unchanged. */
dk_status_t dk_edma_init(uint8_t channel);
dk_status_t dk_edma_copy8(uint8_t channel, uint8_t start, const uint8_t src[8], uint8_t dst[8], uint8_t *done);

/* Runtime task profile (IRS011): task 0..5 = model rates, 6 = background (XCP). out[] =
 * response_us, response_max_us, deadline_miss, jitter_us, cpu_permille, stack_free_words. cpu_permille
 * is the share of time the task ran since the previous read of the same task. */
#define DK_RT_PROFILE_TASKS 7U
#define DK_RT_PROFILE_FIELDS 6U
dk_status_t dk_rt_profile_read(uint8_t task, uint32_t out[6]);

#endif /* DK_HAL_H */
