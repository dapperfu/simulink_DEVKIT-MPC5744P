/*
 * Purpose: Bind the target rtiostream to LINFlexD or FlexCAN through the shared dk_hal drivers.
 * Rationale: Transport choice is a build define written from the PIL settings, so the model and
 *   the generated algorithm code do not change between CAN and UART (PIL-002). The PIL channel
 *   uses its own identifiers or UART instance, reserved by the resource check (PIL-007).
 * Assumptions: The build defines DK_PIL_TRANSPORT_CAN or DK_PIL_TRANSPORT_UART, the instance,
 *   rate and identifiers, DK_PIL_IDENTITY (16 characters) and DK_PIL_IFACE_HASH.
 * Constraints: Polled; the PIL route must not be a peripheral under test (PIL-007).
 * Reference: Req: PIL-002, PIL-004, PIL-005, PIL-007, plans/20261222_125823_path-b-system-object-target.md
 */
#include "dk_rtiostream_target.h"
#include "dk_hal.h"

#ifndef DK_PIL_IDENTITY
#define DK_PIL_IDENTITY "dk-unset-ident00"
#endif
#ifndef DK_PIL_IFACE_HASH
#define DK_PIL_IFACE_HASH 0U
#endif
#ifndef DK_PIL_CAN_MODULE
#define DK_PIL_CAN_MODULE 0U
#endif
#ifndef DK_PIL_CAN_BITRATE
#define DK_PIL_CAN_BITRATE 500000U
#endif
#ifndef DK_PIL_REQ_ID
#define DK_PIL_REQ_ID 0x7F0U
#endif
#ifndef DK_PIL_RSP_ID
#define DK_PIL_RSP_ID 0x7F1U
#endif
#ifndef DK_PIL_UART_INSTANCE
#define DK_PIL_UART_INSTANCE 0U
#endif
#ifndef DK_PIL_UART_BAUD
#define DK_PIL_UART_BAUD 115200U
#endif

static uint32_t stm_clock(void)
{
    uint32_t c = 0U;
    (void)dk_stm_read(&c);
    return c;
}

#if defined(DK_PIL_TRANSPORT_CAN)
static int can_read(uint8_t data[8], uint8_t *dlc)
{
    uint8_t fresh = 0U;
    return ((dk_can_rx(DK_PIL_CAN_MODULE, DK_PIL_REQ_ID, 0x7FFU, data, dlc, &fresh) == DK_OK) && (fresh != 0U)) ? 1 : 0;
}

static void can_write(const uint8_t data[8], uint8_t dlc)
{
    while (dk_can_tx(DK_PIL_CAN_MODULE, DK_PIL_RSP_ID, 0U, dlc, data) == DK_E_BUSY) { }
}
#else
static uint16_t uart_read(uint8_t *buf, uint16_t max)
{
    uint16_t n = 0U;
    return (dk_uart_rx(DK_PIL_UART_INSTANCE, buf, max, &n) == DK_OK) ? n : 0U;
}

static void uart_write(const uint8_t *buf, uint16_t n)
{
    uint16_t done = 0U;
    while (done < n) {
        uint16_t sent = 0U;
        (void)dk_uart_tx(DK_PIL_UART_INSTANCE, &buf[done], (uint16_t)(n - done), &sent);
        done = (uint16_t)(done + sent);
    }
}
#endif

/* Called by the PIL main before rtIOStreamOpen. Returns 0 when the transport initialized. */
int dk_rtio_port_init(void)
{
    static const char ident[] = DK_PIL_IDENTITY;
    dk_rtio_port_t p = { 0 };
    uint32_t i;
    for (i = 0U; (i < 16U) && (ident[i] != '\0'); i++) { p.identity[i] = (uint8_t)ident[i]; }
    p.iface_hash = DK_PIL_IFACE_HASH;
    p.clock = stm_clock;
    if (dk_stm_init() != DK_OK) { return -1; }
#if defined(DK_PIL_TRANSPORT_CAN)
    p.is_can = 1;
    p.can_read = can_read;
    p.can_write = can_write;
    if (dk_can_init(DK_PIL_CAN_MODULE, DK_PIL_CAN_BITRATE) != DK_OK) { return -1; }
#else
    p.read = uart_read;
    p.write = uart_write;
    if (dk_uart_init(DK_PIL_UART_INSTANCE, DK_PIL_UART_BAUD) != DK_OK) { return -1; }
#endif
    dk_rtio_target_bind(&p);
    return 0;
}
