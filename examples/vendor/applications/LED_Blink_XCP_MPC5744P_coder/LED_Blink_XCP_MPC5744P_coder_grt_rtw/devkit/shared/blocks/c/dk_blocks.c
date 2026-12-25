/*
 * Purpose: Block behavior shared by both paths: init establishes output state before enable,
 *          step performs one bounded driver transaction and reports dk_status_t.
 * Rationale: Keeping the behavior in C called by both paths makes DP-004 equivalence structural.
 * Assumptions: init runs once per block before the first step (DP-010 order: outputs defined first).
 * Constraints: Outputs hold their last valid value semantics are the caller's; on error the
 *              data outputs are set to their reset value so a fault is never mistaken for data.
 * Reference: Req: DP-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: DP-010, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-02, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-05, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-06, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-07, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#include "dk_blocks.h"
#include "dk_board.h"
#include "dk_periph_gen.h"
#include "dk_cfg_gen.h"
#include "dk_xcp.h"
#include "dk_xcp_transport.h"

static const uint16_t k_led_pad[3] = { DK_BOARD_LED_RED_PAD, DK_BOARD_LED_GREEN_PAD, DK_BOARD_LED_BLUE_PAD };
static const uint16_t k_sw_pad[2] = { DK_BOARD_SW1_PAD, DK_BOARD_SW2_PAD };

uint8_t dk_blk_digital_output_init(uint16_t pad, uint8_t init_level)
{
    return (uint8_t)dk_gpio_init(pad, DK_DIR_OUT, DK_PULL_NONE, init_level);
}

void dk_blk_digital_output_step(uint16_t pad, uint8_t init_level, uint8_t u, uint8_t *status)
{
    (void)init_level;
    *status = (uint8_t)dk_gpio_write(pad, (uint8_t)(u != 0U));
}

uint8_t dk_blk_digital_input_init(uint16_t pad, uint8_t pull)
{
    return (uint8_t)dk_gpio_init(pad, DK_DIR_IN, (dk_pull_t)pull, 0U);
}

void dk_blk_digital_input_step(uint16_t pad, uint8_t pull, uint8_t *y, uint8_t *status)
{
    uint8_t v = 0U;
    dk_status_t s = dk_gpio_read(pad, &v);
    (void)pull;
    *y = (s == DK_OK) ? v : 0U;
    *status = (uint8_t)s;
}

uint8_t dk_blk_rgb_led_init(uint8_t color)
{
    if (color > 2U) { return (uint8_t)DK_E_PARAM; }
    /* LED off at reset: off level is high when active low. */
    return (uint8_t)dk_gpio_init(k_led_pad[color], DK_DIR_OUT, DK_PULL_NONE, DK_BOARD_LED_ACTIVE_LOW);
}

void dk_blk_rgb_led_step(uint8_t color, uint8_t on, uint8_t *status)
{
    uint8_t level = (uint8_t)((on != 0U) ? 1U : 0U);
    if (color > 2U) { *status = (uint8_t)DK_E_PARAM; return; }
    if (DK_BOARD_LED_ACTIVE_LOW != 0U) { level = (uint8_t)(level ^ 1U); }
    *status = (uint8_t)dk_gpio_write(k_led_pad[color], level);
}

uint8_t dk_blk_user_switch_init(uint8_t sw)
{
    if (sw > 1U) { return (uint8_t)DK_E_PARAM; }
    return (uint8_t)dk_gpio_init(k_sw_pad[sw], DK_DIR_IN, DK_PULL_NONE, 0U);
}

void dk_blk_user_switch_step(uint8_t sw, uint8_t *pressed, uint8_t *status)
{
    uint8_t v = 0U;
    dk_status_t s;
    if (sw > 1U) { *pressed = 0U; *status = (uint8_t)DK_E_PARAM; return; }
    s = dk_gpio_read(k_sw_pad[sw], &v);
    if (DK_BOARD_SW_ACTIVE_LOW != 0U) { v = (uint8_t)(v ^ 1U); }
    *pressed = (s == DK_OK) ? v : 0U;
    *status = (uint8_t)s;
}

/*
 * Purpose: Start an ADC module with its ADC Config block's settings (dk_cfg_adc_*).
 * Rationale: Clock, sample phase and alignment are module settings (HW-01-6, HW-03-2), so every
 *            ADC user (ADC Read, ADC Injected, potentiometer, temperature sensor) takes them from
 *            the same tables. In a model build the build check has required the Config block.
 * Reference: Req: HW-03-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static dk_status_t adc_start(uint8_t module)
{
    dk_adc_cfg_t cfg;
    if (module >= DK_ADC_MODULES) { return DK_E_PARAM; }
#ifdef DK_CFG_MODEL
    if (dk_cfg_adc_used[module] == 0U) { return DK_E_PARAM; }   /* build check missed a config block */
#endif
    cfg.clock = dk_cfg_adc_clock[module];
    cfg.sample = dk_cfg_adc_sample[module];
    cfg.align = dk_cfg_adc_align[module];
    return dk_adc_init(module, &cfg);
}

uint8_t dk_blk_potentiometer_init(void)
{
    return dk_blk_adc_read_init(DK_BOARD_POT_ADC_MODULE, DK_BOARD_POT_ADC_CH);
}

void dk_blk_potentiometer_step(uint16_t *raw, uint8_t *status)
{
    dk_blk_adc_read_step(DK_BOARD_POT_ADC_MODULE, DK_BOARD_POT_ADC_CH, raw, status);
}

uint8_t dk_blk_adc_read_init(uint8_t module, uint8_t channel)
{
    dk_status_t s = dk_adc_channel_init(module, channel);   /* HW-03-1: channel exists, pad analog */
    if (s != DK_OK) { return (uint8_t)s; }
    return (uint8_t)adc_start(module);
}

void dk_blk_adc_read_step(uint8_t module, uint8_t channel, uint16_t *raw, uint8_t *status)
{
    uint16_t v = 0U;
    dk_status_t s = dk_adc_read(module, channel, &v);
    *raw = (s == DK_OK) ? v : 0U;
    *status = (uint8_t)s;
}

uint8_t dk_blk_pit_counter_init(uint8_t channel, uint32_t period_ticks)
{
    return (uint8_t)dk_pit_init(channel, period_ticks);
}

void dk_blk_pit_counter_step(uint8_t channel, uint32_t period_ticks, uint32_t *elapsed, uint8_t *status)
{
    uint32_t v = 0U;
    dk_status_t s = dk_pit_read(channel, &v);
    (void)period_ticks;
    *elapsed = (s == DK_OK) ? v : 0U;
    *status = (uint8_t)s;
}

uint8_t dk_blk_stm_counter_init(void)
{
    return (uint8_t)dk_stm_init();
}

void dk_blk_stm_counter_step(uint32_t *count, uint8_t *status)
{
    uint32_t v = 0U;
    dk_status_t s = dk_stm_read(&v);
    *count = (s == DK_OK) ? v : 0U;
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0009 FlexCAN Transmit and DK-0010 FlexCAN Receive glue.
 * Rationale: The bit rate is module-wide, so it comes from the module's FlexCAN Config block
 *            (dk_cfg_can_bitrate) instead of each I/O block; the receive filter is registered at
 *            init while the module is still in Freeze (HW-06-1).
 * Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static dk_status_t can_module_init(uint8_t module)
{
    if (module >= DK_CAN_MODULES) { return DK_E_PARAM; }
#ifdef DK_CFG_MODEL
    if (dk_cfg_can_used[module] == 0U) { return DK_E_PARAM; }   /* build check missed a config block */
#endif
    return dk_can_init(module, dk_cfg_can_bitrate[module]);
}

uint8_t dk_blk_can_transmit_init(uint8_t module, uint32_t id, uint8_t extended, uint8_t dlc)
{
    if ((dlc > 8U) || (id > ((extended != 0U) ? 0x1FFFFFFFU : 0x7FFU))) { return (uint8_t)DK_E_PARAM; }
    return (uint8_t)can_module_init(module);
}

void dk_blk_can_transmit_step(uint8_t module, uint32_t id, uint8_t extended, uint8_t dlc,
                              const uint8_t data[8], uint8_t *status)
{
    *status = (uint8_t)dk_can_tx(module, id, extended, dlc, data);
}

uint8_t dk_blk_can_receive_init(uint8_t module, uint32_t id, uint8_t extended, uint32_t mask)
{
    dk_status_t s = can_module_init(module);
    if (s != DK_OK) { return (uint8_t)s; }
    return (uint8_t)dk_can_rx_filter(module, id, mask, extended);
}

void dk_blk_can_receive_step(uint8_t module, uint32_t id, uint8_t extended, uint32_t mask,
                             uint8_t data[8], uint8_t *dlc, uint8_t *fresh, uint8_t *status)
{
    dk_status_t s = dk_can_rx(module, id, mask, extended, data, dlc, fresh);
    /* OVERRUN still delivers the newest frame: only a frame lost, not this one. */
    if ((s != DK_OK) && (s != DK_E_OVERFLOW)) { *fresh = 0U; }
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0011 UART Transmit and DK-0012 UART Receive glue.
 * Rationale: Baud, parity and stop bits are instance-wide, so they come from the instance's UART
 *            Config block (dk_cfg_uart_*); the I/O blocks only pick the instance (HW-01-6).
 * Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
 * Reference: Req: HW-07-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
static dk_status_t uart_instance_init(uint8_t instance)
{
    if (instance >= DK_UART_INSTANCES) { return DK_E_PARAM; }
#ifdef DK_CFG_MODEL
    if (dk_cfg_uart_used[instance] == 0U) { return DK_E_PARAM; }   /* build check missed a config block */
#endif
    return dk_uart_init(instance, dk_cfg_uart_baud[instance],
                        (uint8_t)(DK_UART_FORMAT(dk_cfg_uart_parity[instance], dk_cfg_uart_stop_bits[instance]) | ((dk_cfg_uart_pins[instance] != 0U) ? DK_UART_ALT_PINS : 0U)));
}

uint8_t dk_blk_uart_transmit_init(uint8_t instance)
{
    return (uint8_t)uart_instance_init(instance);
}

void dk_blk_uart_transmit_step(uint8_t instance, const uint8_t data[8], uint8_t len,
                               uint8_t *sent, uint8_t *status)
{
    uint16_t n = 0U;
    if (len > 8U) { *sent = 0U; *status = (uint8_t)DK_E_PARAM; return; }
    *status = (uint8_t)dk_uart_tx(instance, data, (uint16_t)len, &n);
    *sent = (uint8_t)n;
}

uint8_t dk_blk_uart_receive_init(uint8_t instance)
{
    return (uint8_t)uart_instance_init(instance);
}

void dk_blk_uart_receive_step(uint8_t instance, uint8_t data[8], uint8_t *count, uint8_t *status)
{
    uint16_t n = 0U;
    *status = (uint8_t)dk_uart_rx(instance, data, 8U, &n);
    *count = (uint8_t)n;
}

/*
 * Purpose: DK-0013 SIUL2 External Interrupt block: edge count since start.
 * Rationale: The block names the REQ line (its pin dropdown) and the pull; the HAL routes the
 *            line's one pad (HW-01-3).
 * Reference: Req: HW-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-3, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
uint8_t dk_blk_external_interrupt_init(uint8_t eirq, uint8_t edge, uint8_t pull)
{
    return (uint8_t)dk_eirq_init(eirq, edge, pull);
}

void dk_blk_external_interrupt_step(uint8_t eirq, uint8_t edge, uint8_t pull, uint32_t *count, uint8_t *status)
{
    uint32_t c = 0U;
    dk_status_t s = dk_eirq_read(eirq, &c);
    (void)edge; (void)pull;
    *count = (s == DK_OK) ? c : 0U;
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0029 Software Interrupt Trigger: raise INTC software interrupt channel on each rising
 *          edge of u.
 * Rationale: Edge, not level, so a held input raises once, as the vendor PIT handler does.
 * Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
 */
static uint8_t g_swi_prev[DK_SWI_LAST + 1U];

uint8_t dk_blk_software_interrupt_trigger_init(uint8_t channel)
{
    if ((channel < DK_SWI_FIRST) || (channel > DK_SWI_LAST)) { return (uint8_t)DK_E_PARAM; }
    g_swi_prev[channel] = 0U;
    return (uint8_t)DK_OK;
}

void dk_blk_software_interrupt_trigger_step(uint8_t channel, uint8_t u, uint8_t *status)
{
    dk_status_t s = DK_OK;
    if ((channel < DK_SWI_FIRST) || (channel > DK_SWI_LAST)) {
        s = DK_E_PARAM;
    } else {
        if ((u != 0U) && (g_swi_prev[channel] == 0U)) { s = dk_swi_raise(channel); }
        g_swi_prev[channel] = (u != 0U) ? 1U : 0U;
    }
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0030 Software Interrupt, Path B form: interrupts taken since the last step.
 * Rationale: System objects cannot emit a function call, so the ISR only counts (HW-11-2); the
 *            Path A block registers its subsystem with dk_swi_init from its own TLC instead.
 * Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
 */
uint8_t dk_blk_software_interrupt_init(uint8_t channel, uint8_t priority)
{
    return (uint8_t)dk_swi_init(channel, priority, 0);
}

void dk_blk_software_interrupt_step(uint8_t channel, uint8_t priority, uint32_t *count, uint8_t *status)
{
    uint32_t c = 0U;
    dk_status_t s = dk_swi_take(channel, &c);
    (void)priority;
    *count = c;
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0021 Temperature Sensor block.
 * Reference: Req: HW-10, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-03-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
uint8_t dk_blk_temperature_sensor_init(void)
{
    dk_adc_cfg_t cfg;   /* ADC_0's Config block settings (HW-03-2) */
#ifdef DK_CFG_MODEL
    if (dk_cfg_adc_used[0] == 0U) { return (uint8_t)DK_E_PARAM; }
#endif
    cfg.clock = dk_cfg_adc_clock[0];
    cfg.sample = dk_cfg_adc_sample[0];
    cfg.align = dk_cfg_adc_align[0];
    return (uint8_t)dk_tsens_init(&cfg);
}

void dk_blk_temperature_sensor_step(float *temp, uint8_t *status)
{
    float t = 0.0f;
    dk_status_t s = dk_tsens_read(&t);
    *temp = (s == DK_OK) ? t : 0.0f;
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0024 SWT Watchdog block: services the watchdog in steps where kick is true.
 * Reference: Req: HW-13, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
uint8_t dk_blk_watchdog_init(uint32_t timeout_ms)
{
    return (uint8_t)dk_swt_init(timeout_ms);
}

void dk_blk_watchdog_step(uint32_t timeout_ms, uint8_t kick, uint8_t *status)
{
    (void)timeout_ms;
    *status = (uint8_t)dk_swt_service(kick);
}

/*
 * Purpose: DK-0023 Reset Cause block.
 * Reference: Req: HW-12, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
uint8_t dk_blk_reset_cause_init(void)
{
    return (uint8_t)dk_rgm_init();
}

void dk_blk_reset_cause_step(uint32_t *cause, uint8_t *status)
{
    uint32_t c = 0U;
    dk_status_t s = dk_rgm_cause(&c);
    *cause = (s == DK_OK) ? c : 0U;
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0014 ADC Injected Conversion block.
 * Reference: Req: HW-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
uint8_t dk_blk_adc_injected_init(uint8_t module, uint8_t channel)
{
    dk_status_t s = dk_adc_channel_init(module, channel);   /* HW-03-1: channel exists, pad analog */
    if (s != DK_OK) { return (uint8_t)s; }
    return (uint8_t)adc_start(module);
}

void dk_blk_adc_injected_step(uint8_t module, uint8_t channel, uint8_t trigger, uint16_t *value, uint8_t *fresh, uint8_t *status)
{
    *status = (uint8_t)dk_adc_inject(module, channel, trigger, value, fresh);
}

/*
 * Purpose: DK-0015 FlexPWM Output block.
 * Reference: Req: HW-04, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
uint8_t dk_blk_flexpwm_output_init(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint32_t frequency_hz)
{
    return (uint8_t)dk_pwm_init(module, submodule, channel, pad, frequency_hz);
}

/* Reference: Req: HW-04-2, plans/20261223_011024_xcptest-example-tunable-flexpwm.md */
void dk_blk_flexpwm_output_step(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint32_t frequency_hz, float duty, uint32_t freq_in, uint8_t *status)
{
    dk_status_t st = DK_OK;
    (void)pad;
    (void)frequency_hz;
    if (freq_in != 0UL) {                  /* 0 keeps the current frequency */
        st = dk_pwm_set_freq(module, submodule, freq_in);
    }
    if (st == DK_OK) {
        st = dk_pwm_set(module, submodule, channel, duty);
    }
    *status = (uint8_t)st;
}

/*
 * Purpose: DK-0031 eTimer PWM Output block (HW-05-2).
 * Rationale: The output dropdown value indexes k_etm_out, so channel and pin are one choice; the
 *            driver starts the output inactive and each step applies the duty.
 * Reference: Req: HW-05-2, plans/20261223_025308_vendor-example-coder-remakes.md
 */
uint8_t dk_blk_etimer_pwm_init(uint8_t output, uint32_t frequency_hz, uint8_t active_low)
{
    return (uint8_t)dk_etimer_pwm_init(output, frequency_hz, active_low);
}

/*
 * Purpose: DK-0031 step: freq_hz retunes the output at run time; 0 keeps the frequency parameter.
 * Reference: Req: IRS012, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
void dk_blk_etimer_pwm_step(uint8_t output, uint32_t frequency_hz, uint8_t active_low, float duty, uint32_t freq_hz,
                            uint8_t *status)
{
    dk_status_t s;
    (void)active_low;
    s = dk_etimer_pwm_set_freq(output, (freq_hz == 0UL) ? frequency_hz : freq_hz);
    if (s == DK_OK) { s = dk_etimer_pwm_set(output, duty); }
    *status = (uint8_t)s;
}

/*
 * Purpose: DK-0016 eTimer Capture block.
 * Rationale: Input pin, counter clock and edge come from the module's eTimer_m Config block
 *            (dk_cfg_etm_*, HW-01-6). A simulation build has no config header, so a channel left
 *            at "Not used" there falls back to its first routable pad; the host model ignores pads.
 * Reference: Req: HW-05, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
uint8_t dk_blk_etimer_capture_init(uint8_t module, uint8_t channel)
{
    static const uint16_t *const pads[DK_ETIMER_CHANNELS] = {
        dk_cfg_etm_pad_ch0, dk_cfg_etm_pad_ch1, dk_cfg_etm_pad_ch2,
        dk_cfg_etm_pad_ch3, dk_cfg_etm_pad_ch4, dk_cfg_etm_pad_ch5 };
    uint16_t pad;
    if ((module >= DK_ETIMER_MODULES) || (channel >= DK_ETIMER_CHANNELS)) { return (uint8_t)DK_E_PARAM; }
    pad = pads[channel][module];
#ifdef DK_CFG_MODEL
    if (dk_cfg_etm_used[module] == 0U) { return (uint8_t)DK_E_PARAM; }   /* build check missed a config block */
#else
    if (pad == DK_ROUTE_NONE) { pad = k_etm_in[module][channel][0].pad; }
#endif
    return (uint8_t)dk_etimer_capture_init(module, channel, pad, dk_cfg_etm_prescale[module], dk_cfg_etm_edge[module]);
}

/*
 * Purpose: DK-0016 step with the pulse width as a second output (IRS011 capture_permille).
 * Reference: Req: IRS011, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
void dk_blk_etimer_capture_step(uint8_t module, uint8_t channel, uint32_t *period, uint32_t *high, uint8_t *fresh,
                                uint8_t *status)
{
    *status = (uint8_t)dk_etimer_capture_read_duty(module, channel, period, high, fresh);
}

/*
 * Purpose: DK-0017 FlexCAN Status block. It reads a module that a CAN transmit or receive block
 *          initialized, so init only checks the module index.
 * Reference: Req: HW-06, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
uint8_t dk_blk_can_status_init(uint8_t module)
{
    return (uint8_t)((module < DK_CAN_MODULES) ? DK_OK : DK_E_PARAM);
}

void dk_blk_can_status_step(uint8_t module, uint8_t *tx_err, uint8_t *rx_err, uint8_t *bus_off, uint8_t *status)
{
    *status = (uint8_t)dk_can_status(module, tx_err, rx_err, bus_off);
}

/*
 * Purpose: DK-0018 LIN Master block: one frame per step.
 * Rationale: Baud and checksum type come from the LIN Config block (dk_cfg_lin_*, HW-01-6).
 * Reference: Req: HW-07, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
uint8_t dk_blk_lin_master_init(uint8_t instance, uint8_t frame_id, uint8_t publish)
{
    (void)publish;
    if ((frame_id > 63U) || (instance != DK_LIN_INSTANCE)) { return (uint8_t)DK_E_PARAM; }
#ifdef DK_CFG_MODEL
    if (dk_cfg_lin_used[instance] == 0U) { return (uint8_t)DK_E_PARAM; }
#endif
    return (uint8_t)dk_lin_init(instance, dk_cfg_lin_baud[instance], dk_cfg_lin_checksum[instance]);
}

void dk_blk_lin_master_step(uint8_t instance, uint8_t frame_id, uint8_t publish,
                            const uint8_t data[8], uint8_t response[8], uint8_t *status)
{
    *status = (uint8_t)dk_lin_frame(instance, frame_id, publish, data, response);
}

/*
 * Purpose: DK-0019 DSPI Transfer block: one transfer of len bytes per step.
 * Rationale: SCK rate, SPI mode, bit order and chip-select polarity come from the module's DSPI
 *            Config block (dk_cfg_spi_*, HW-01-6); the block picks module and chip select.
 * Reference: Req: HW-08, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
uint8_t dk_blk_spi_transfer_init(uint8_t module, uint8_t cs)
{
    if (module >= DK_SPI_MODULES) { return (uint8_t)DK_E_PARAM; }
#ifdef DK_CFG_MODEL
    if (dk_cfg_spi_used[module] == 0U) { return (uint8_t)DK_E_PARAM; }
#endif
    return (uint8_t)dk_spi_init(module, cs, dk_cfg_spi_baud[module],
                                DK_SPI_FORMAT(dk_cfg_spi_mode[module], dk_cfg_spi_bit_order[module],
                                              dk_cfg_spi_cs_polarity[module]));
}

void dk_blk_spi_transfer_step(uint8_t module, uint8_t cs, const uint8_t tx[8], uint8_t len,
                              uint8_t rx[8], uint8_t *status)
{
    *status = (uint8_t)dk_spi_xfer(module, cs, tx, len, rx);
}

/*
 * Purpose: DK-0020 SENT Receive block on SRX module m, channel c.
 * Rationale: Pin, tick, nibble count, CRC, pause pulse and calibration tolerance come from the
 *            module's SENT Config block (dk_cfg_snt_*, HW-01-6, HW-09-1). In a model build the
 *            build check has already required that block and a pin for the channel; in simulation
 *            without a config block the channel's first routable pad stands in.
 * Reference: Req: HW-09, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: HW-09-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
 */
uint8_t dk_blk_sent_receive_init(uint8_t module, uint8_t channel)
{
    dk_sent_cfg_t cfg;
    if ((module >= DK_SENT_MODULES) || (channel >= DK_SENT_CHANNELS)) { return (uint8_t)DK_E_PARAM; }
    cfg.pad = (channel == 0U) ? dk_cfg_snt_pad_ch0[module] : dk_cfg_snt_pad_ch1[module];
    cfg.tick_us = (channel == 0U) ? dk_cfg_snt_tick_ch0[module] : dk_cfg_snt_tick_ch1[module];
    cfg.nibbles = (channel == 0U) ? dk_cfg_snt_nibbles_ch0[module] : dk_cfg_snt_nibbles_ch1[module];
    cfg.crc = (channel == 0U) ? dk_cfg_snt_crc_ch0[module] : dk_cfg_snt_crc_ch1[module];
    cfg.pause = (channel == 0U) ? dk_cfg_snt_pause_ch0[module] : dk_cfg_snt_pause_ch1[module];
    cfg.cal25 = (channel == 0U) ? dk_cfg_snt_calrng_ch0[module] : dk_cfg_snt_calrng_ch1[module];
#ifdef DK_CFG_MODEL
    if (dk_cfg_snt_used[module] == 0U) { return (uint8_t)DK_E_PARAM; }   /* build check missed a config block */
#else
    if (cfg.pad == DK_ROUTE_NONE) { cfg.pad = k_sent_in[module][channel][0].pad; }
#endif
    return (uint8_t)dk_sent_init(module, channel, &cfg);
}

void dk_blk_sent_receive_step(uint8_t module, uint8_t channel, uint8_t nibbles[6], uint8_t *fresh, uint8_t *status)
{
    *status = (uint8_t)dk_sent_read(module, channel, nibbles, fresh);
}

/*
 * Purpose: DK-0022 eDMA Transfer block: copies data to out by DMA in steps where start is true and
 *          holds out otherwise.
 * Reference: Req: HW-11, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
uint8_t dk_blk_edma_transfer_init(uint8_t channel)
{
    return (uint8_t)dk_edma_init(channel);
}

void dk_blk_edma_transfer_step(uint8_t channel, uint8_t start, const uint8_t data[8], uint8_t out[8],
                               uint8_t *done, uint8_t *status)
{
    *status = (uint8_t)dk_edma_copy8(channel, start, data, out, done);
}

/*
 * Purpose: DK-0027/DK-0028 XCP Server blocks: start the transport's server, then per step process
 *          pending commands. Target DAQ events fire from the runtime after each rate step.
 * Rationale: The block has no ports; its presence in the model is what enables the server (XCP-012).
 *            Host MEX simulation has no rate tasks, so that build samples every bound event here.
 * Constraints: Target event fire is not this block's job (SRS012 per-rate events).
 * Reference: Req: SRS012, plans/20261225_014957_library-tofix-closeout.md
 * Reference: Req: XCP-012, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-3, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-014-1, plans/20261224_112643_a2l-transport-from-elf.md
 * Assumptions: When the build has a dk_xcp_transport_cfg record for the transport, its values win over
 *              the call's arguments, so the server runs with what xcp-a2l puts in the A2L. Builds without
 *              the record (host simulation) use the arguments and the config tables.
 */
uint8_t dk_blk_xcp_can_init(uint8_t module, uint32_t cro_id, uint32_t dto_id, uint8_t extended,
                            uint16_t max_daq, uint16_t max_odt_entries, const char *station_id)
{
    const dk_xcp_transport_t *t = dk_xcp_transport_find(DK_XCP_TRANSPORT_KIND_CAN, module);
    uint32_t bitrate;
    if (module >= DK_CAN_MODULES) { return (uint8_t)DK_E_PARAM; }
    bitrate = dk_cfg_can_bitrate[module];
    if (t != (const dk_xcp_transport_t *)0) { bitrate = t->rate; cro_id = t->cro_id; dto_id = t->dto_id; extended = t->extended; }
    return (uint8_t)dk_xcp_can_init(module, bitrate, cro_id, dto_id, extended, max_daq,
                                    max_odt_entries, station_id);
}

void dk_blk_xcp_can_step(uint8_t module, uint32_t cro_id, uint32_t dto_id, uint8_t extended,
                         uint16_t max_daq, uint16_t max_odt_entries, const char *station_id)
{
    (void)module; (void)cro_id; (void)dto_id; (void)extended;
    (void)max_daq; (void)max_odt_entries; (void)station_id;
    (void)dk_xcp_service(DK_XCP_CAN);
#if defined(MATLAB_MEX_FILE)
    dk_xcp_event_all(DK_XCP_CAN);
#endif
}

uint8_t dk_blk_xcp_uart_init(uint8_t instance, uint16_t max_cto, uint16_t max_dto,
                             uint16_t max_daq, uint16_t max_odt_entries, const char *station_id)
{
    if (instance >= DK_UART_INSTANCES) { return (uint8_t)DK_E_PARAM; }
#ifdef DK_CFG_MODEL
    if (dk_cfg_uart_used[instance] == 0U) { return (uint8_t)DK_E_PARAM; }
#endif
    {
        const dk_xcp_transport_t *t = dk_xcp_transport_find(DK_XCP_TRANSPORT_KIND_UART, instance);
        uint32_t baud = dk_cfg_uart_baud[instance];
        uint8_t format = (uint8_t)(DK_UART_FORMAT(dk_cfg_uart_parity[instance], dk_cfg_uart_stop_bits[instance]) | ((dk_cfg_uart_pins[instance] != 0U) ? DK_UART_ALT_PINS : 0U));
        if (t != (const dk_xcp_transport_t *)0) { baud = t->rate; format = t->format; max_cto = t->max_cto; max_dto = t->max_dto; }
        return (uint8_t)dk_xcp_uart_init(instance, baud, format, max_cto, max_dto, max_daq, max_odt_entries,
                                         station_id);
    }
}

void dk_blk_xcp_uart_step(uint8_t instance, uint16_t max_cto, uint16_t max_dto,
                          uint16_t max_daq, uint16_t max_odt_entries, const char *station_id)
{
    (void)instance; (void)max_cto; (void)max_dto;
    (void)max_daq; (void)max_odt_entries; (void)station_id;
    (void)dk_xcp_service(DK_XCP_UART);
#if defined(MATLAB_MEX_FILE)
    dk_xcp_event_all(DK_XCP_UART);
#endif
}

/*
 * Purpose: DK-0032 Runtime Task Profile block: per-task timing for XCP (IRS011, SRS013).
 * Reference: Req: IRS011, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
 */
uint8_t dk_blk_rt_profile_init(uint8_t task)
{
    return (uint8_t)((task < DK_RT_PROFILE_TASKS) ? DK_OK : DK_E_PARAM);
}

void dk_blk_rt_profile_step(uint8_t task, uint32_t profile[6], uint8_t *status)
{
    *status = (uint8_t)dk_rt_profile_read(task, profile);
}
