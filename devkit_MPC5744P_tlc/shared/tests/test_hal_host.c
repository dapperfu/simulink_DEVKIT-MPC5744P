#define _POSIX_C_SOURCE 200112L
/*
 * Purpose: Unit test of the deterministic host drivers: stimulus hold, fault injection, trace.
 * Reference: Req: DP-011, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: ST-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "dk_hal.h"
#include "dk_periph_gen.h"
#include "dk_hal_host.h"
#include "dk_spi_timing.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;
static int swi_runs;
static void swi_handler(void) { swi_runs++; }
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

int main(int argc, char **argv)
{
    const char *dir = (argc > 1) ? argv[1] : ".";
    char stim[512], tr[512];
    FILE *f;
    uint8_t lv = 9U, d[8], dlc = 0U, fresh = 0U, ub[4];
    uint16_t raw = 0U, n = 0U;
    snprintf(stim, sizeof stim, "%s/stim.dkvec", dir);
    snprintf(tr, sizeof tr, "%s/trace.dkvec", dir);
    f = fopen(stim, "w");
    fputs("# dkvec v1\n0,gpio.5,1\n2,gpio.5,0\n0,adc.0.3,5000\n1,adc.0.3,100\n0,adc.2.4,100\n1,fault.adc.0.3,3\n"
          "1,can.0.rx,123:0102\n0,uart.1.rx,AABBCCDDEE\n"
          "3,uart.1.rx,000102030405060708090A0B0C0D0E0F101112131415161718191A1B1C1D1E1F202122232425262728292A2B2C2D2E2F303132333435363738393A3B3C3D3E3F\n4,uart.1.rx,000102030405060708090A0B0C0D0E0F101112131415161718191A1B1C1D1E1F202122232425262728292A2B2C2D2E2F303132333435363738393A3B3C3D3E3F\n5,uart.1.rx,000102030405060708090A0B0C0D0E0F101112131415161718191A1B1C1D1E1F202122232425262728292A2B2C2D2E2F303132333435363738393A3B3C3D3E3F\n6,uart.1.rx,000102030405060708090A0B0C0D0E0F101112131415161718191A1B1C1D1E1F202122232425262728292A2B2C2D2E2F303132333435363738393A3B3C3D3E3F\n7,uart.1.rx,FAFBFCFD\n"
          "1,fault.edma.3,3\n1,sent.0.1,1A2B3C\n3,fault.sent.0.1,3\n2,sent.1.0,123456\n0,spi.2.1,A5\n1,lin.0.17,0102030405060708\n1,can.0.err,96:12\n2,can.0.err,300:4\n0,etimer.2.5,0\n1,etimer.2.5,1000\n2,etimer.2.5,0\n3,fault.etimer.2.5,3\n1,fault.pwm.1.2,3\n0,adc.0.3.inj,700\n1,adc.0.3.inj,9000\n2,fault.adc.0.3.inj,3\n0,rgm.0,00010004\n1,fault.swt.0,3\n0,tsens.0,30.5\n2,tsens.0,200\n1,fault.tsens.0,3\n0,eirq.30,0\n1,eirq.30,1\n3,eirq.30,0\n4,eirq.30,1\n0,eirq.31,0\n1,eirq.31,1\n2,eirq.31,0\n", f);
    fclose(f);
    remove(tr);
    setenv("DK_HOST_STIM", stim, 1);
    setenv("DK_HOST_TRACE", tr, 1);
    dk_host_reset();
    CHECK(dk_gpio_read(5U, &lv) == DK_E_DIR);           /* unconfigured pad rejected */
    CHECK(dk_gpio_init(5U, DK_DIR_IN, DK_PULL_UP, 0U) == DK_OK);
    CHECK(dk_gpio_write(5U, 1U) == DK_E_DIR);           /* invalid direction rejected */
    CHECK(dk_gpio_read(5U, &lv) == DK_OK && lv == 1U);
    CHECK(dk_gpio_read(5U, &lv) == DK_OK && lv == 1U);  /* held */
    CHECK(dk_gpio_read(5U, &lv) == DK_OK && lv == 0U);
    CHECK(dk_gpio_init(200U, DK_DIR_OUT, DK_PULL_NONE, 0U) == DK_E_PARAM);
    CHECK(dk_adc_read(0U, 3U, &raw) == DK_E_DEVICE);    /* not initialized */
    {   /* HW-03-2: config checks, then ADC_2 left-aligned puts the 12-bit code in 15:4 */
        dk_adc_cfg_t bad = { DK_ADC_CLK_80MHZ, 7U, DK_ADC_ALIGN_RIGHT };
        dk_adc_cfg_t left = { DK_ADC_CLK_40MHZ, 20U, DK_ADC_ALIGN_LEFT };
        uint16_t lr = 0U;
        CHECK(dk_adc_init(0U, NULL) == DK_E_PARAM);
        CHECK(dk_adc_init(0U, &bad) == DK_E_PARAM);                 /* below 8 cycles */
        bad.sample = 8U; bad.clock = 2U;  CHECK(dk_adc_init(0U, &bad) == DK_E_PARAM);
        bad.clock = 0U;  bad.align = 2U;  CHECK(dk_adc_init(0U, &bad) == DK_E_PARAM);
        CHECK(dk_adc_init(4U, &left) == DK_E_PARAM);
        CHECK(dk_adc_init(2U, &left) == DK_OK);
        CHECK(dk_adc_read(2U, 4U, &lr) == DK_OK && lr == 1600U);
    }
    {
        dk_adc_cfg_t right = { DK_ADC_CLK_80MHZ, 255U, DK_ADC_ALIGN_RIGHT };
        CHECK(dk_adc_init(0U, &right) == DK_OK);
    }
    CHECK(dk_adc_channel_init(1U, 6U) == DK_OK);        /* potentiometer PE12 */
    CHECK(dk_adc_channel_init(0U, 15U) == DK_OK);       /* TSENS0, internal */
    CHECK(dk_adc_channel_init(0U, 9U) == DK_E_PARAM);   /* reserved (RM Table 35-1) */
    CHECK(dk_adc_channel_init(2U, 0U) == DK_E_PARAM);   /* BGA-only pad */
    CHECK(dk_pit_init(0U, 1000U) == DK_E_PARAM);         /* channel 0 is the base-rate tick */
    CHECK(dk_pit_init(4U, 1000U) == DK_E_PARAM);
    CHECK(dk_pit_init(1U, 1000U) == DK_OK);
    CHECK(dk_adc_read(0U, 3U, &raw) == DK_OK && raw == 4095U);   /* clamp to 12 bit */
    CHECK(dk_adc_read(0U, 3U, &raw) == DK_E_TIMEOUT);            /* injected fault */
    CHECK(dk_adc_read(0U, 3U, &raw) == DK_OK && raw == 100U);    /* recovery */
    CHECK(dk_can_init(0U, 83333U) == DK_E_PARAM);       /* no exact timing from 40 MHz */
    CHECK(dk_can_init(2U, 1000000U) == DK_OK);          /* 1 Mbit/s: 20 tq, presdiv 2 */
    CHECK(dk_can_init(0U, 500000U) == DK_OK);
    CHECK(dk_can_init(0U, 250000U) == DK_E_PARAM);      /* second rate on one module */
    CHECK(dk_can_rx_filter(0U, 0x123U, 0x7FFU, 0U) == DK_OK);
    CHECK(dk_can_rx_filter(0U, 0x800U, 0x7FFU, 0U) == DK_E_PARAM);   /* not a standard ID */
    CHECK(dk_can_rx_filter(0U, 0x18FF0001U, 0x1FFFFFFFU, 1U) == DK_OK);
    CHECK(dk_can_rx(0U, 0x123U, 0x7FFU, 0U, d, &dlc, &fresh) == DK_OK && fresh == 0U);
    CHECK(dk_can_rx_filter(0U, 0x124U, 0x7FFU, 0U) == DK_E_BUSY);    /* module started */
    CHECK(dk_can_rx(0U, 0x123U, 0x7FFU, 0U, d, &dlc, &fresh) == DK_OK && fresh == 1U && dlc == 2U && d[1] == 2U);
    CHECK(dk_can_rx(0U, 0x123U, 0x7FFU, 0U, d, &dlc, &fresh) == DK_OK && fresh == 0U);
    CHECK(dk_can_tx(0U, 0x800U, 0U, 1U, d) == DK_E_PARAM); /* 11-bit range */
    CHECK(dk_uart_init(0U, 115200U, DK_UART_8N1) == DK_E_PARAM);     /* LINFlexD_0 is LIN only */
    CHECK(dk_uart_init(1U, 115200U, 3U) == DK_E_PARAM);              /* parity code 3 invalid */
    CHECK(dk_uart_init(1U, 115200U, 16U) == DK_E_PARAM);             /* unknown format bits (bit 3 = DK_UART_ALT_PINS) */
    CHECK(dk_uart_init(1U, 115200U, DK_UART_8N1) == DK_OK);
    CHECK(dk_uart_init(1U, 115200U, DK_UART_8N1) == DK_OK);          /* same settings: shared */
    CHECK(dk_uart_init(1U, 9600U, DK_UART_8N1) == DK_E_PARAM);       /* second rate on one instance */
    CHECK(dk_uart_init(1U, 115200U, DK_UART_FORMAT(DK_UART_PARITY_EVEN, 2U)) == DK_E_PARAM); /* second format */
    /* HW-07-2: bytes beyond max wait in the ring for the next read instead of being lost */
    CHECK(dk_uart_rx(1U, ub, 4U, &n) == DK_OK && n == 4U && ub[0] == 0xAAU && ub[3] == 0xDDU);
    CHECK(dk_uart_rx(1U, ub, 4U, &n) == DK_OK && n == 1U && ub[0] == 0xEEU);
    CHECK(dk_uart_rx(1U, ub, 4U, &n) == DK_OK && n == 0U);
    /* reads 3..6 bring 4 x 64 bytes plus 4 more: the ring holds 256, reports the overflow once
     * and still hands back what it holds */
    CHECK(dk_uart_rx(1U, ub, 0U, &n) == DK_OK && n == 0U);
    CHECK(dk_uart_rx(1U, ub, 0U, &n) == DK_OK);
    CHECK(dk_uart_rx(1U, ub, 0U, &n) == DK_OK);
    CHECK(dk_uart_rx(1U, ub, 0U, &n) == DK_OK);
    CHECK(dk_uart_rx(1U, ub, 4U, &n) == DK_E_OVERFLOW && n == 4U && ub[0] == 0x00U && ub[1] == 0x01U);
    CHECK(dk_uart_rx(1U, ub, 4U, &n) == DK_OK && n == 4U && ub[0] == 0x04U);
    CHECK(dk_gpio_init(7U, DK_DIR_OUT, DK_PULL_NONE, 1U) == DK_OK);
    CHECK(dk_gpio_write(7U, 0U) == DK_OK);
    {   /* DK-0013: eirq.30 rising only over 0,1,1,0,1; eirq.31 both edges over 0,1,0 */
        uint32_t ec = 0U;
        CHECK(dk_eirq_read(30U, &ec) == DK_E_DEVICE);
        CHECK(dk_eirq_init(30U, 0U, DK_PULL_NONE) == DK_E_PARAM);   /* no edge */
        CHECK(dk_eirq_init(32U, 1U, DK_PULL_NONE) == DK_E_PARAM);   /* no REQ32 */
        CHECK(dk_eirq_init(30U, 1U, 3U) == DK_E_PARAM);             /* no such pull */
        CHECK(dk_eirq_init(30U, 1U, DK_PULL_UP) == DK_OK);          /* PF12 = REQ30 (RM pin table) */
        CHECK(dk_eirq_init(31U, 3U, DK_PULL_DOWN) == DK_OK);        /* PF13 = REQ31 */
        CHECK(dk_eirq_read(30U, &ec) == DK_OK && ec == 0U);
        CHECK(dk_eirq_read(30U, &ec) == DK_OK && ec == 1U);
        CHECK(dk_eirq_read(30U, &ec) == DK_OK && ec == 1U);
        CHECK(dk_eirq_read(30U, &ec) == DK_OK && ec == 1U);
        CHECK(dk_eirq_read(30U, &ec) == DK_OK && ec == 2U);
        CHECK(dk_eirq_read(31U, &ec) == DK_OK && ec == 0U);
        CHECK(dk_eirq_read(31U, &ec) == DK_OK && ec == 1U);
        CHECK(dk_eirq_read(31U, &ec) == DK_OK && ec == 2U);
    }
    {   /* DK-0021: value, injected fault, clamp to 150 */
        float tc = 0.0f;
        CHECK(dk_tsens_read(&tc) == DK_E_DEVICE);
        dk_adc_cfg_t a0 = { DK_ADC_CLK_80MHZ, 255U, DK_ADC_ALIGN_RIGHT };
        CHECK(dk_tsens_init(&a0) == DK_OK);
        CHECK(dk_tsens_read(&tc) == DK_OK && tc > 30.4f && tc < 30.6f);
        CHECK(dk_tsens_read(&tc) == DK_E_TIMEOUT);
        CHECK(dk_tsens_read(&tc) == DK_OK && tc > 149.9f);
    }
    {   /* DK-0024: range, service, injected expiry, trace of kicks */
        CHECK(dk_swt_service(1U) == DK_E_DEVICE);
        CHECK(dk_swt_init(0U) == DK_E_PARAM);
        CHECK(dk_swt_init(100U) == DK_OK);
        CHECK(dk_swt_service(1U) == DK_OK);
        CHECK(dk_swt_service(0U) == DK_E_TIMEOUT);
        CHECK(dk_swt_service(1U) == DK_OK);
    }
    {   /* DK-0023: captured once, held */
        uint32_t rc = 0U;
        CHECK(dk_rgm_cause(&rc) == DK_E_DEVICE);
        CHECK(dk_rgm_init() == DK_OK);
        CHECK(dk_rgm_cause(&rc) == DK_OK && rc == 0x00010004U);
        CHECK(dk_rgm_cause(&rc) == DK_OK && rc == 0x00010004U);
    }
    {   /* DK-0014: untriggered holds, triggered converts, clamp, fault keeps last value */
        uint16_t iv = 1U; uint8_t fr = 9U;
        CHECK(dk_adc_inject(0U, 3U, 0U, &iv, &fr) == DK_OK && fr == 0U && iv == 0U);
        CHECK(dk_adc_inject(0U, 3U, 1U, &iv, &fr) == DK_OK && fr == 1U && iv == 700U);
        CHECK(dk_adc_inject(0U, 3U, 0U, &iv, &fr) == DK_OK && fr == 0U && iv == 700U);
        CHECK(dk_adc_inject(0U, 3U, 1U, &iv, &fr) == DK_OK && fr == 1U && iv == 4095U);
        CHECK(dk_adc_inject(0U, 3U, 1U, &iv, &fr) == DK_E_TIMEOUT && fr == 0U && iv == 4095U);
        CHECK(dk_adc_inject(1U, 3U, 1U, &iv, &fr) == DK_E_DEVICE);
    }
    {   /* DK-0015: range, clamp in trace, fault */
        CHECK(dk_pwm_set(1U, 2U, 0U, 0.5f) == DK_E_DEVICE);
        CHECK(dk_pwm_init(1U, 4U, 0U, DK_PAD_NONE, 20000U) == DK_E_PARAM);
        CHECK(dk_pwm_init(1U, 2U, 2U, DK_PAD_NONE, 20000U) == DK_E_PARAM);   /* no X channel */
        CHECK(dk_pwm_init(1U, 2U, 0U, 3U, 20000U) == DK_E_PARAM);            /* PA3 is PWM0_B3 */
        CHECK(dk_pwm_init(1U, 2U, 0U, 4U, 10U) == DK_E_PARAM);               /* below PRSC range */
        CHECK(dk_pwm_init(1U, 2U, 0U, 4U, 20000U) == DK_OK);                 /* PA4 PWM1_A2 */
        CHECK(dk_pwm_init(1U, 2U, 1U, DK_PAD_NONE, 30000U) == DK_E_PARAM);   /* shared counter */
        CHECK(dk_pwm_init(0U, 3U, 1U, 3U, 50000U) == DK_OK);                 /* PA3 PWM0_B3 */
        CHECK(dk_pwm_set(0U, 3U, 0U, 0.5f) == DK_E_DEVICE);                  /* A not enabled */
        CHECK(dk_pwm_set(0U, 3U, 1U, 0.0f / 0.0f) == DK_E_PARAM);            /* NaN */
        CHECK(dk_pwm_set_freq(0U, 1U, 50000U) == DK_E_DEVICE);
        CHECK(dk_pwm_set_freq(0U, 3U, 100000U) == DK_OK);
        CHECK(dk_pwm_set_freq(0U, 3U, 2000000U) == DK_E_PARAM);
        CHECK(dk_pwm_set(1U, 2U, 0U, 1.5f) == DK_OK);
        CHECK(dk_pwm_set(1U, 2U, 0U, 0.25f) == DK_E_TIMEOUT);
        CHECK(dk_pwm_set(1U, 2U, 0U, 0.25f) == DK_OK);
    }
    {   /* DK-0031 eTimer PWM (HW-05-2): range, not started, clamp, NaN */
        CHECK(dk_etimer_pwm_set(6U, 0.5f) == DK_E_DEVICE);                  /* out 6 = eTimer_0 ETC5 on PC12 */
        CHECK(k_etm_out[6].module == 0U && k_etm_out[6].channel == 5U && k_etm_out[6].pad == 44U && k_etm_out[6].sss == 1U);
        CHECK(dk_etimer_pwm_init(DK_ETM_OUTS, 20000U, 1U) == DK_E_PARAM);
        CHECK(dk_etimer_pwm_init(6U, 0U, 1U) == DK_E_PARAM);
        CHECK(dk_etimer_pwm_init(6U, 19U, 1U) == DK_OK);                     /* 32-bit period below 20 Hz */
        CHECK(dk_etimer_pwm_init(6U, 1U, 1U) == DK_OK);
        CHECK(dk_etimer_pwm_init(6U, 100001U, 1U) == DK_E_PARAM);
        CHECK(dk_etimer_pwm_init(6U, 20000U, 2U) == DK_E_PARAM);
        CHECK(dk_etimer_pwm_init(6U, 50U, 1U) == DK_OK);                     /* /64: 50000 counts */
        CHECK(dk_etimer_pwm_init(6U, 20000U, 1U) == DK_OK);                  /* /1: 8000 counts */
        CHECK(k_etm_out[28].pad == 7U && k_etm_out[29].pad == 8U);
        CHECK(dk_etimer_pwm_init(28U, 1U, 0U) == DK_OK);                     /* COMPARE0 PA7 */
        CHECK(dk_etimer_pwm_init(29U, 1U, 0U) == DK_OK);                     /* COMPARE1 PA8 */
        CHECK(dk_etimer_pwm_set(6U, 0.0f / 0.0f) == DK_E_PARAM);
        CHECK(dk_etimer_pwm_set(6U, -1.0f) == DK_OK);
        CHECK(dk_etimer_pwm_set(6U, 2.0f) == DK_OK);
        CHECK(dk_etimer_pwm_set(6U, 0.25f) == DK_OK);
    }
    {   /* DK-0016: no capture, capture, hold, fault keeps the period */
        uint32_t pe = 7U; uint8_t fr = 9U;
        CHECK(dk_etimer_capture_read(2U, 5U, &pe, &fr) == DK_E_DEVICE);
        CHECK(dk_etimer_capture_init(2U, 6U, 9U, 0U, DK_ETM_EDGE_RISING) == DK_E_PARAM);    /* no channel 6 */
        CHECK(dk_etimer_capture_init(2U, 5U, 8U, 0U, DK_ETM_EDGE_RISING) == DK_E_PARAM);    /* PA8 is ETC4, not ETC5 */
        CHECK(dk_etimer_capture_init(2U, 0U, 116U, 0U, DK_ETM_EDGE_RISING) == DK_E_PARAM);  /* PH4 not on 144 LQFP */
        CHECK(dk_etimer_capture_init(2U, 5U, 9U, 0U, 2U) == DK_E_PARAM);  /* edge code 2 invalid */
        CHECK(dk_etimer_capture_init(2U, 5U, 9U, 0U, DK_ETM_EDGE_RISING) == DK_OK);   /* PA9 = eTimer_2 ETC5 */
        CHECK(dk_etimer_capture_read(2U, 5U, &pe, &fr) == DK_OK && fr == 0U && pe == 0U);
        CHECK(dk_etimer_capture_read(2U, 5U, &pe, &fr) == DK_OK && fr == 1U && pe == 1000U);
        CHECK(dk_etimer_capture_read(2U, 5U, &pe, &fr) == DK_OK && fr == 0U && pe == 1000U);
        CHECK(dk_etimer_capture_read(2U, 5U, &pe, &fr) == DK_E_TIMEOUT && fr == 0U && pe == 1000U);
    }
    {   /* DK-0017: idle, error passive counts, bus-off saturates */
        uint8_t te = 9U, re = 9U, bo = 9U;
        CHECK(dk_can_status(1U, &te, &re, &bo) == DK_E_DEVICE);
        CHECK(dk_can_status(0U, &te, &re, &bo) == DK_OK && te == 0U && re == 0U && bo == 0U);
        CHECK(dk_can_status(0U, &te, &re, &bo) == DK_OK && te == 96U && re == 12U && bo == 0U);
        CHECK(dk_can_status(0U, &te, &re, &bo) == DK_OK && te == 255U && re == 4U && bo == 1U);
    }
    {   /* DK-0018: UART conflict, subscribe timeout and response, publish trace */
        uint8_t ld[8] = { 0xA0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U };
        uint8_t lr[8] = { 0U };
        CHECK(dk_lin_init(1U, 19200U, 0U) == DK_E_PARAM);       /* LINFlexD_1 is the UART */
        CHECK(dk_lin_init(0U, 50000U, 0U) == DK_E_PARAM);
        CHECK(dk_lin_init(0U, 19200U, 0U) == DK_OK);
        CHECK(dk_lin_init(0U, 19200U, 1U) == DK_E_PARAM);       /* second checksum type */
        CHECK(dk_lin_init(0U, 9600U, 0U) == DK_E_PARAM);        /* second rate */
        CHECK(dk_uart_init(0U, 115200U, DK_UART_8N1) == DK_E_PARAM);
        CHECK(dk_lin_frame(0U, 17U, 0U, ld, lr) == DK_E_TIMEOUT);
        CHECK(dk_lin_frame(0U, 17U, 0U, ld, lr) == DK_OK && lr[0] == 1U && lr[7] == 8U);
        CHECK(dk_lin_frame(0U, 5U, 1U, ld, lr) == DK_OK);
        CHECK(dk_lin_frame(0U, 64U, 1U, ld, lr) == DK_E_PARAM);
    }
    {   /* DSPI Config rates (DK-0104): every listed rate has an exact PBR x BR pair */
        static const uint32_t rates[12] = { 31250U, 62500U, 125000U, 250000U, 500000U, 1000000U, 1250000U,
                                            2000000U, 2500000U, 4000000U, 5000000U, 10000000U };
        uint32_t pc = 9U, bc = 99U, k;
        for (k = 0U; k < 12U; k++) { CHECK(dk_spi_divider(rates[k], &pc, &bc) == 1); }
        CHECK(dk_spi_divider(1000000U, &pc, &bc) == 1 && pc == 2U && bc == 3U);    /* 40 MHz / 5 / 8 */
        CHECK(dk_spi_divider(10000000U, &pc, &bc) == 1 && pc == 0U && bc == 0U);   /* 40 MHz / 2 / 2 */
        CHECK(dk_spi_divider(0U, &pc, &bc) == 0);
    }
    {   /* DK-0019: baud conflict, short response padded with 0xFF, trace of sent bytes */
        uint8_t st[8] = { 0x9FU, 0U, 0U, 0U, 0U, 0U, 0U, 0U };
        uint8_t sr[8];
        CHECK(dk_spi_xfer(2U, 1U, st, 3U, sr) == DK_E_DEVICE);
        CHECK(dk_spi_init(2U, 1U, 100000U, DK_SPI_MODE0) == DK_E_PARAM);   /* 400 = no PBR x BR pair */
        CHECK(dk_spi_init(2U, 1U, 3000000U, DK_SPI_MODE0) == DK_E_PARAM);  /* not a divisor of 40 MHz */
        CHECK(dk_spi_init(2U, 1U, 1000000U, 0x10U) == DK_E_PARAM);         /* unknown format bits */
        CHECK(dk_spi_init(2U, 1U, 1000000U, DK_SPI_MODE0) == DK_OK);
        CHECK(dk_spi_init(2U, 2U, 2000000U, DK_SPI_MODE0) == DK_E_BUSY);
        CHECK(dk_spi_init(2U, 2U, 1000000U, DK_SPI_FORMAT(3U, 0U, 0U)) == DK_E_BUSY);   /* second mode */
        CHECK(dk_spi_init(2U, 4U, 1000000U, DK_SPI_MODE0) == DK_E_PARAM);  /* DSPI_2 has CS0..CS3 */
        CHECK(dk_spi_init(0U, 7U, 10000000U, DK_SPI_FORMAT(1U, 1U, 1U)) == DK_OK);
        CHECK(dk_spi_xfer(2U, 1U, st, 9U, sr) == DK_E_PARAM);
        CHECK(dk_spi_xfer(2U, 1U, st, 3U, sr) == DK_OK && sr[0] == 0xA5U && sr[1] == 0xFFU && sr[2] == 0xFFU && sr[3] == 0U);
    }
    {   /* DK-0020: config checks, no frame, frame, hold without fresh, CRC fault keeps last frame,
         * SENT_1 with 3 nibbles drops the rest */
        uint8_t nb[6] = { 9U, 9U, 9U, 9U, 9U, 9U }; uint8_t fr = 9U;
        dk_sent_cfg_t c01 = { 9U, 3U, 6U, DK_SENT_CRC_REC, 0U, 1U };   /* SENT_0 RX1 on PA9 */
        dk_sent_cfg_t c10 = { 55U, 90U, 3U, DK_SENT_CRC_LEGACY_SC, 1U, 0U };   /* SENT_1 RX0 on PD7 */
        dk_sent_cfg_t bad = c01;
        CHECK(dk_sent_read(0U, 1U, nb, &fr) == DK_E_DEVICE);
        CHECK(dk_sent_init(2U, 0U, &c01) == DK_E_PARAM);
        CHECK(dk_sent_init(0U, 2U, &c01) == DK_E_PARAM);
        CHECK(dk_sent_init(0U, 1U, NULL) == DK_E_PARAM);
        bad.pad = 53U;  CHECK(dk_sent_init(0U, 1U, &bad) == DK_E_PARAM);   /* PD5 is SENT_0 RX0 */
        bad.pad = 0xFFFFU; CHECK(dk_sent_init(0U, 1U, &bad) == DK_E_PARAM);
        bad = c01; bad.tick_us = 0U;  CHECK(dk_sent_init(0U, 1U, &bad) == DK_E_PARAM);
        bad = c01; bad.tick_us = 91U; CHECK(dk_sent_init(0U, 1U, &bad) == DK_E_PARAM);
        bad = c01; bad.nibbles = 7U;  CHECK(dk_sent_init(0U, 1U, &bad) == DK_E_PARAM);
        bad = c01; bad.crc = 5U;      CHECK(dk_sent_init(0U, 1U, &bad) == DK_E_PARAM);
        CHECK(dk_sent_init(0U, 1U, &c01) == DK_OK);
        CHECK(dk_sent_init(1U, 0U, &c10) == DK_OK);
        CHECK(dk_sent_read(0U, 1U, nb, &fr) == DK_OK && fr == 0U && nb[0] == 0U);
        CHECK(dk_sent_read(0U, 1U, nb, &fr) == DK_OK && fr == 1U && nb[0] == 1U && nb[1] == 0xAU && nb[5] == 0xCU);
        CHECK(dk_sent_read(0U, 1U, nb, &fr) == DK_OK && fr == 0U && nb[5] == 0xCU);
        CHECK(dk_sent_read(0U, 1U, nb, &fr) == DK_E_TIMEOUT && fr == 0U && nb[5] == 0xCU);
        CHECK(dk_sent_read(1U, 0U, nb, &fr) == DK_OK && fr == 0U);
        CHECK(dk_sent_read(1U, 0U, nb, &fr) == DK_OK && fr == 0U);
        CHECK(dk_sent_read(1U, 0U, nb, &fr) == DK_OK && fr == 1U && nb[0] == 1U && nb[2] == 3U && nb[3] == 0U && nb[5] == 0U);
    }
    {   /* DK-0022: no start leaves dst, start copies, fault, trace */
        uint8_t es[8] = { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U };
        uint8_t ed[8] = { 0U };
        uint8_t dn = 9U;
        CHECK(dk_edma_copy8(3U, 1U, es, ed, &dn) == DK_E_DEVICE);
        CHECK(dk_edma_init(16U) == DK_E_PARAM);
        CHECK(dk_edma_init(3U) == DK_OK);
        CHECK(dk_edma_copy8(3U, 0U, es, ed, &dn) == DK_OK && dn == 0U && ed[0] == 0U);
        CHECK(dk_edma_copy8(3U, 1U, es, ed, &dn) == DK_OK && dn == 1U && ed[7] == 8U);
        CHECK(dk_edma_copy8(3U, 1U, es, ed, &dn) == DK_E_TIMEOUT && dn == 0U);
    }
    f = fopen(tr, "r");
    CHECK(f != NULL);
    if (f != NULL) {
        char buf[4096]; size_t m = fread(buf, 1, sizeof buf - 1, f); buf[m] = '\0'; fclose(f);
        CHECK(strstr(buf, "0,w:gpio.7,0") != NULL);
        CHECK(strstr(buf, "2,r:gpio.5,0") != NULL);
        CHECK(strstr(buf, "2,w:swt.0,1") != NULL);
        CHECK(strstr(buf, "0,w:pwm.1.2,1.0000") != NULL);
        CHECK(strstr(buf, "0,w:lin.0.5,A001020304050607") != NULL);
        CHECK(strstr(buf, "0,w:spi.2.1,9F0000") != NULL);
        CHECK(strstr(buf, "0,w:edma.3,0102030405060708") != NULL);
        CHECK(strstr(buf, "2,w:pwm.1.2,0.2500") != NULL);
    }
    printf("%s (%d failures)\n", fails ? "FAILED" : "PASSED", fails);
    {   /* HW-11-2: software interrupts 1..15; raise runs the handler at once on the host */
        uint32_t sc = 9U;
        CHECK(dk_swi_init(0U, 4U, NULL) == DK_E_PARAM);      /* channel 0 is the FreeRTOS yield */
        CHECK(dk_swi_init(16U, 4U, NULL) == DK_E_PARAM);
        CHECK(dk_swi_init(1U, 0U, NULL) == DK_E_PARAM);
        CHECK(dk_swi_init(1U, 4U, swi_handler) == DK_OK);
        CHECK(dk_swi_raise(1U) == DK_OK && dk_swi_raise(1U) == DK_OK && swi_runs == 2);
        CHECK(dk_swi_take(1U, &sc) == DK_OK && sc == 2U);
        CHECK(dk_swi_take(1U, &sc) == DK_OK && sc == 0U);
        CHECK(dk_swi_init(15U, 15U, NULL) == DK_OK && dk_swi_raise(15U) == DK_OK && swi_runs == 2);
        CHECK(dk_swi_take(15U, &sc) == DK_OK && sc == 1U);
        CHECK(dk_swi_raise(0U) == DK_E_PARAM && dk_swi_take(1U, NULL) == DK_E_PARAM);
    }
    return fails ? 1 : 0;
}
