/*
 * Purpose: One C driver interface for every DEVKIT-MPC5744P peripheral block.
 * Rationale: Generated code calls only these functions. The host model and the
 *   MPC5744P register implementation both provide them, so SIL swaps drivers
 *   at link time without changing generated algorithm code.
 * Constraints: Static allocation only. No function blocks longer than its
 *   documented bound. All functions are safe to call from one task context.
 * Reference: Req: SIL-002-1, DP-003, DP-010, DP-010-1, plans/20261222_125823_path-b-system-object-target.md
 */
#ifndef DK_DRIVERS_H
#define DK_DRIVERS_H

#include <stdint.h>

#define DK_OK        ((uint8_t)0U)
#define DK_BUSY      ((uint8_t)1U)
#define DK_TIMEOUT   ((uint8_t)2U)
#define DK_OVERFLOW  ((uint8_t)3U)
#define DK_BUS_OFF   ((uint8_t)4U)
#define DK_ERROR     ((uint8_t)5U)
#define DK_NO_DATA   ((uint8_t)6U)

#define DK_DIR_INPUT   ((uint8_t)0U)
#define DK_DIR_OUTPUT  ((uint8_t)1U)
#define DK_PULL_NONE   ((uint8_t)0U)
#define DK_PULL_UP     ((uint8_t)1U)
#define DK_PULL_DOWN   ((uint8_t)2U)

#define DK_CAN_MAX_DLC   8U
#define DK_UART_MAX_LEN  64U

/* SIUL2 GPIO. pad is the MSCR index: port * 16 + pin (PA0 = 0). */
void    dk_gpio_init(uint16_t pad, uint8_t dir, uint8_t pull, uint8_t initial);
void    dk_gpio_write(uint16_t pad, uint8_t value);
uint8_t dk_gpio_read(uint16_t pad);
void    dk_gpio_deinit(uint16_t pad);

/* SARADC, 12-bit result. */
void     dk_adc_init(uint8_t module, uint8_t channel);
uint16_t dk_adc_read(uint8_t module, uint8_t channel);
void     dk_adc_deinit(uint8_t module, uint8_t channel);

/* PIT down counter. step_ticks is the expected clock ticks between reads;
 * the target ignores it, the host model uses it to advance time. */
void     dk_pit_init(uint8_t channel, uint32_t load, uint32_t step_ticks);
uint32_t dk_pit_read(uint8_t channel);
void     dk_pit_deinit(uint8_t channel);

/* STM free-running up counter. */
void     dk_stm_init(uint8_t module, uint16_t prescaler, uint32_t step_ticks);
uint32_t dk_stm_read(uint8_t module);
void     dk_stm_deinit(uint8_t module);

/* FlexCAN, classical frames. */
void    dk_can_init(uint8_t module, uint32_t bit_rate);
void    dk_can_tx_config(uint8_t module, uint8_t mailbox, uint32_t id, uint8_t extended);
uint8_t dk_can_send(uint8_t module, uint8_t mailbox, const uint8_t *data, uint8_t len);
void    dk_can_rx_config(uint8_t module, uint8_t mailbox, uint32_t id, uint32_t mask, uint8_t extended);
uint8_t dk_can_receive(uint8_t module, uint8_t mailbox, uint8_t *data, uint8_t *len, uint32_t *id);
void    dk_can_deinit(uint8_t module);

/* LINFlexD in UART mode, 8N1. */
void    dk_uart_init(uint8_t instance, uint32_t baud_rate);
uint8_t dk_uart_write(uint8_t instance, const uint8_t *data, uint8_t len);
uint8_t dk_uart_read(uint8_t instance, uint8_t *data, uint8_t max_len, uint8_t *len);
void    dk_uart_deinit(uint8_t instance);

#endif /* DK_DRIVERS_H */
