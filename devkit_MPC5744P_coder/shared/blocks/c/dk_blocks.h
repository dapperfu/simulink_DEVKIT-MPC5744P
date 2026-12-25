/*
 * Purpose: Block-level C entry points shared by Path A block TLC and Path B coder.ceval.
 * Rationale: Both paths call the same function per block so equivalent behavior (DP-004) does
 *            not depend on two hand-written copies; the functions call only dk_hal.h.
 * Assumptions: Parameters are validated by the mask and again here; status is dk_status_t.
 * Constraints: Stateless; no heap; bounded (DP-010-1).
 * Reference: Req: DP-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: DP-010, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#ifndef DK_BLOCKS_H
#define DK_BLOCKS_H

#include <stdint.h>
#include "dk_hal.h"

uint8_t dk_blk_digital_output_init(uint16_t pad, uint8_t init_level);
void dk_blk_digital_output_step(uint16_t pad, uint8_t init_level, uint8_t u, uint8_t *status);
uint8_t dk_blk_digital_input_init(uint16_t pad, uint8_t pull);
void dk_blk_digital_input_step(uint16_t pad, uint8_t pull, uint8_t *y, uint8_t *status);
uint8_t dk_blk_rgb_led_init(uint8_t color);
void dk_blk_rgb_led_step(uint8_t color, uint8_t on, uint8_t *status);
uint8_t dk_blk_user_switch_init(uint8_t sw);
void dk_blk_user_switch_step(uint8_t sw, uint8_t *pressed, uint8_t *status);
uint8_t dk_blk_potentiometer_init(void);
void dk_blk_potentiometer_step(uint16_t *raw, uint8_t *status);
uint8_t dk_blk_adc_read_init(uint8_t module, uint8_t channel);
void dk_blk_adc_read_step(uint8_t module, uint8_t channel, uint16_t *raw, uint8_t *status);
uint8_t dk_blk_pit_counter_init(uint8_t channel, uint32_t period_ticks);
void dk_blk_pit_counter_step(uint8_t channel, uint32_t period_ticks, uint32_t *elapsed, uint8_t *status);
uint8_t dk_blk_stm_counter_init(void);
void dk_blk_stm_counter_step(uint32_t *count, uint8_t *status);
/* FlexCAN blocks take the module's bit rate from its FlexCAN Config block (dk_cfg_gen.h, HW-01-6). */
uint8_t dk_blk_can_transmit_init(uint8_t module, uint32_t id, uint8_t extended, uint8_t dlc);
void dk_blk_can_transmit_step(uint8_t module, uint32_t id, uint8_t extended, uint8_t dlc,
                              const uint8_t data[8], uint8_t *status);
uint8_t dk_blk_can_receive_init(uint8_t module, uint32_t id, uint8_t extended, uint32_t mask);
void dk_blk_can_receive_step(uint8_t module, uint32_t id, uint8_t extended, uint32_t mask,
                             uint8_t data[8], uint8_t *dlc, uint8_t *fresh, uint8_t *status);
/* UART and LIN blocks take baud and frame format from their UART Config / LIN Config block (HW-01-6). */
uint8_t dk_blk_uart_transmit_init(uint8_t instance);
void dk_blk_uart_transmit_step(uint8_t instance, const uint8_t data[8], uint8_t len,
                               uint8_t *sent, uint8_t *status);
uint8_t dk_blk_uart_receive_init(uint8_t instance);
void dk_blk_uart_receive_step(uint8_t instance, uint8_t data[8], uint8_t *count, uint8_t *status);
uint8_t dk_blk_external_interrupt_init(uint8_t eirq, uint8_t edge, uint8_t pull);
void dk_blk_external_interrupt_step(uint8_t eirq, uint8_t edge, uint8_t pull, uint32_t *count, uint8_t *status);
uint8_t dk_blk_software_interrupt_trigger_init(uint8_t channel);
void dk_blk_software_interrupt_trigger_step(uint8_t channel, uint8_t u, uint8_t *status);
uint8_t dk_blk_software_interrupt_init(uint8_t channel, uint8_t priority);
void dk_blk_software_interrupt_step(uint8_t channel, uint8_t priority, uint32_t *count, uint8_t *status);
uint8_t dk_blk_temperature_sensor_init(void);
void dk_blk_temperature_sensor_step(float *temp, uint8_t *status);
uint8_t dk_blk_watchdog_init(uint32_t timeout_ms);
void dk_blk_watchdog_step(uint32_t timeout_ms, uint8_t kick, uint8_t *status);
uint8_t dk_blk_reset_cause_init(void);
void dk_blk_reset_cause_step(uint32_t *cause, uint8_t *status);
uint8_t dk_blk_flexpwm_output_init(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint32_t frequency_hz);
void dk_blk_flexpwm_output_step(uint8_t module, uint8_t submodule, uint8_t channel, uint16_t pad, uint32_t frequency_hz, float duty, uint32_t freq_in, uint8_t *status);
uint8_t dk_blk_etimer_pwm_init(uint8_t output, uint32_t frequency_hz, uint8_t active_low);
void dk_blk_etimer_pwm_step(uint8_t output, uint32_t frequency_hz, uint8_t active_low, float duty, uint32_t freq_hz, uint8_t *status);
uint8_t dk_blk_etimer_capture_init(uint8_t module, uint8_t channel);
void dk_blk_etimer_capture_step(uint8_t module, uint8_t channel, uint32_t *period, uint32_t *high, uint8_t *fresh, uint8_t *status);
uint8_t dk_blk_can_status_init(uint8_t module);
void dk_blk_can_status_step(uint8_t module, uint8_t *tx_err, uint8_t *rx_err, uint8_t *bus_off, uint8_t *status);
uint8_t dk_blk_lin_master_init(uint8_t instance, uint8_t frame_id, uint8_t publish);
void dk_blk_lin_master_step(uint8_t instance, uint8_t frame_id, uint8_t publish,
                            const uint8_t data[8], uint8_t response[8], uint8_t *status);
uint8_t dk_blk_spi_transfer_init(uint8_t module, uint8_t cs);
void dk_blk_spi_transfer_step(uint8_t module, uint8_t cs, const uint8_t tx[8], uint8_t len,
                              uint8_t rx[8], uint8_t *status);
uint8_t dk_blk_sent_receive_init(uint8_t module, uint8_t channel);
void dk_blk_sent_receive_step(uint8_t module, uint8_t channel, uint8_t nibbles[6], uint8_t *fresh, uint8_t *status);
uint8_t dk_blk_edma_transfer_init(uint8_t channel);
void dk_blk_edma_transfer_step(uint8_t channel, uint8_t start, const uint8_t data[8], uint8_t out[8],
                               uint8_t *done, uint8_t *status);
uint8_t dk_blk_adc_injected_init(uint8_t module, uint8_t channel);
void dk_blk_adc_injected_step(uint8_t module, uint8_t channel, uint8_t trigger, uint16_t *value, uint8_t *fresh, uint8_t *status);

uint8_t dk_blk_xcp_can_init(uint8_t module, uint32_t cro_id, uint32_t dto_id, uint8_t extended,
                            uint16_t max_daq, uint16_t max_odt_entries, const char *station_id);
void dk_blk_xcp_can_step(uint8_t module, uint32_t cro_id, uint32_t dto_id, uint8_t extended,
                         uint16_t max_daq, uint16_t max_odt_entries, const char *station_id);
uint8_t dk_blk_xcp_uart_init(uint8_t instance, uint16_t max_cto, uint16_t max_dto,
                             uint16_t max_daq, uint16_t max_odt_entries, const char *station_id);
void dk_blk_xcp_uart_step(uint8_t instance, uint16_t max_cto, uint16_t max_dto,
                          uint16_t max_daq, uint16_t max_odt_entries, const char *station_id);

uint8_t dk_blk_rt_profile_init(uint8_t task);
void dk_blk_rt_profile_step(uint8_t task, uint32_t profile[6], uint8_t *status);

#endif /* DK_BLOCKS_H */
