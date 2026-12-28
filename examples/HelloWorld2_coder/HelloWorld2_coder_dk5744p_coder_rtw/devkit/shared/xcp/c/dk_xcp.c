/*
 * Purpose: Bind one xcp-c server per transport to the dk_hal FlexCAN/LINFlexD drivers or, on the host,
 *          to SocketCAN and TCP so an XCP tool can connect to a simulation.
 * Rationale: The server and its checks are the same C on host and target; only the link differs,
 *            selected at compile time: a Linux/macOS build uses the host link unless DK_XCP_TARGET_LINK is
 *            defined (host unit test of the target link); other builds use the dk_hal link.
 * Assumptions: dk_can_init/dk_uart_init own the peripheral; the build has already rejected a
 *              second block on the same FlexCAN or LINFlexD instance.
 * Constraints: A host link that cannot open is a warning, not an init failure. No heap; service drains at most DK_XCP_MAX_RX packets per call to bound the step time.
 * Reference: Req: XCP-012, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-2, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-3, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-4, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
 */
#if !defined(DK_XCP_HOST_LINK) && !defined(DK_XCP_TARGET_LINK) && (defined(__linux__) || defined(__APPLE__))
#  define DK_XCP_HOST_LINK
#endif
#if defined(DK_XCP_HOST_LINK) && !defined(_DEFAULT_SOURCE)
#  define _DEFAULT_SOURCE
#endif
#include <string.h>
#include "dk_xcp.h"
#include "xcp.h"
#include "dk_echo.h"

#if defined(DK_XCP_HOST_LINK)
#include <stdio.h>
#include <stdlib.h>
#endif

#define DK_XCP_MAX_RX 8U
#define DK_XCP_ID_LEN 32U

typedef struct {
    uint8_t on;
    volatile uint8_t busy;      /* one step is inside the server */
    volatile uint32_t pending;  /* event channels raised while busy, one bit each */
    uint8_t inst;
    uint32_t cro_id;
    uint8_t extended;
    char station[DK_XCP_ID_LEN];
    xcp_server_t srv;
#if defined(DK_XCP_HOST_LINK)
    uint8_t linked;
    xcp_socketcan_t can_link;
    xcp_posix_t tcp_link;
#else
    xcp_can_t can;
    xcp_deframer_t rx;
    uint16_t tx_ctr;
    dk_echo_t echo;     /* HW-07-2: LIN transceiver echo of our UART frames */
#endif
} dk_xcp_t;

static dk_xcp_t g_xcp[DK_XCP_TRANSPORTS];
static uint8_t g_rate_events;                   /* the runtime raises one event per rate */
static uint8_t g_rate_channel[XCP_MAX_EVENT];   /* per rate: 0 not looked up, else event channel + 1 */
#if !defined(DK_XCP_HOST_LINK)
static uint8_t g_xcp_rx_clean[DK_ECHO_MAX + DK_UART_BUF];   /* UART bytes left after dk_echo_filter */
#endif

uint16_t dk_xcp_limit_daq(void) { return (uint16_t)XCP_MAX_DAQ; }
uint16_t dk_xcp_limit_odt_entry(void) { return (uint16_t)XCP_MAX_ODT_ENTRY; }
uint16_t dk_xcp_limit_cto(void) { return (uint16_t)XCP_MAX_CTO; }
uint16_t dk_xcp_limit_dto(void) { return (uint16_t)XCP_MAX_DTO; }

/* Mask external interrupts and return the old MSR; the host is single threaded. */
static uint32_t dk_xcp_mask(void)
{
    uint32_t msr = 0U;
#if defined(__PPC__) || defined(__powerpc__)
    __asm__ volatile ("mfmsr %0" : "=r" (msr));
    __asm__ volatile ("wrteei 0" ::: "memory");
#endif
    return msr;
}

static void dk_xcp_unmask(uint32_t msr)
{
#if defined(__PPC__) || defined(__powerpc__)
    __asm__ volatile ("wrtee %0" :: "r" (msr) : "memory");
#else
    (void)msr;
#endif
}

/*
 * Purpose: Let one step at a time into a server; an event raised meanwhile is left for the holder.
 * Rationale: Each rate raises its own event, so a faster rate can preempt a slower one inside the server
 *            and would overwrite its DTO buffer. A UART DTO takes milliseconds to send, so interrupts
 *            cannot stay masked for it, and the tick interrupt cannot wait for an RTOS lock. Deferring
 *            works the same on every runtime and masks interrupts for a few instructions only.
 * Constraints: dk_xcp_leave sends one batch, so a slow rate is never held here by faster ones; an event
 *              raised during that batch goes out when the server is left next. The same event raised twice
 *              before that is sent once. A deferred event is sampled by the slower rate, so a faster step
 *              can run between two of its values.
 * Reference: Req: XCP-012-3, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
 */
static uint8_t dk_xcp_enter(dk_xcp_t *x, uint32_t event_bit)
{
    uint32_t msr = dk_xcp_mask();
    uint8_t entered = (x->busy == 0U) ? 1U : 0U;
    if (entered != 0U) { x->busy = 1U; } else { x->pending |= event_bit; }
    dk_xcp_unmask(msr);
    return entered;
}

static void dk_xcp_leave(dk_xcp_t *x)
{
    uint32_t msr = dk_xcp_mask();
    uint32_t due = x->pending;
    uint16_t ch;
    x->pending = 0U;
    dk_xcp_unmask(msr);
    for (ch = 0U; due != 0U; ch++) {
        if ((due & 1U) != 0U) { xcp_server_event(&x->srv, ch); }
        due >>= 1;
    }
    x->busy = 0U;
}

/* Give the server the event names of the XCP_MEAS records, in the order xcp-a2l numbers them. */
static void dk_xcp_name_events(dk_xcp_t *x)
{
    const xcp_server_t *records = xcp_server_default();   /* filled by xcp_symbols_bind */
    xcp_server_set_events(&x->srv, records->events, records->n_events);
}

static dk_status_t dk_xcp_budget(uint16_t max_daq, uint16_t max_odt_entry, const char *station_id)
{
    if ((max_daq == 0U) || (max_daq > (uint16_t)XCP_MAX_DAQ)) { return DK_E_PARAM; }
    if ((max_odt_entry == 0U) || (max_odt_entry > (uint16_t)XCP_MAX_ODT_ENTRY)) { return DK_E_PARAM; }
    if ((station_id == NULL) || (station_id[0] == '\0') || (strlen(station_id) >= DK_XCP_ID_LEN)) { return DK_E_PARAM; }
    return DK_OK;
}

/* A second init of a live transport is a new simulation in the same MEX: close the old link first. */
static void dk_xcp_close(uint8_t transport)
{
#if defined(DK_XCP_HOST_LINK)
    dk_xcp_t *x = &g_xcp[transport];
    if (x->linked != 0U) {
        if (transport == DK_XCP_CAN) { xcp_socketcan_shutdown(&x->can_link); }
        else { xcp_posix_shutdown(&x->tcp_link); }
    }
#endif
    (void)memset(&g_xcp[transport], 0, sizeof(g_xcp[transport]));
}

static void dk_xcp_station(dk_xcp_t *x, const char *station_id)
{
    (void)strncpy(x->station, station_id, DK_XCP_ID_LEN - 1U);
    x->station[DK_XCP_ID_LEN - 1U] = '\0';
}

#if !defined(DK_XCP_HOST_LINK)
static int dk_xcp_can_tx(void *ctx, uint32_t id, const uint8_t *data, uint8_t dlc)
{
    dk_xcp_t *x = (dk_xcp_t *)ctx;
    uint8_t buf[8] = { 0U };
    (void)memcpy(buf, data, dlc);
    return (dk_can_tx(x->inst, id, x->extended, dlc, buf) == DK_OK) ? 0 : -1;
}

static int dk_xcp_uart_tx(void *ctx, uint8_t *pkt, uint16_t len)
{
    dk_xcp_t *x = (dk_xcp_t *)ctx;
    uint8_t *f = xcp_frame(pkt, len, &x->tx_ctr);
    uint16_t n = (uint16_t)(len + XCP_TL_HEADROOM);
    uint16_t sent = 0U;
    while (n > 0U) {
        uint16_t chunk = (n > (uint16_t)DK_UART_BUF) ? (uint16_t)DK_UART_BUF : n;
        dk_status_t st = dk_uart_tx(x->inst, f, chunk, &sent);
        dk_echo_sent(&x->echo, f, sent);
        if ((st != DK_OK) || (sent == 0U)) { return -1; }
        f += sent;
        n = (uint16_t)(n - sent);
    }
    return 0;
}
#else
/*
 * Purpose: Tell the user why no XCP tool can connect, without stopping the simulation.
 * Rationale: Machines without vcan0 or with the port in use (CI, a second simulation) must still simulate;
 *            the warning names the link and the variable that changes it.
 */
static void dk_xcp_no_link(const char *transport, const char *where)
{
    fprintf(stderr, "devkit_MPC5744P: XCP on %s has no host link (%s); the server runs without one. "
            "Set DK_XCP_CAN_IF / DK_XCP_TCP_PORT, or DK_XCP_HOST_LINK=off to silence this.\n", transport, where);
}

/* Host link on/off: DK_XCP_HOST_LINK=off skips the link and its warning. */
static int dk_xcp_host_link_wanted(void)
{
    const char *v = getenv("DK_XCP_HOST_LINK");
    return (v == NULL) || (strcmp(v, "off") != 0);
}
#endif

dk_status_t dk_xcp_can_init(uint8_t module, uint32_t bitrate, uint32_t cro_id, uint32_t dto_id,
                            uint8_t extended, uint16_t max_daq, uint16_t max_odt_entry,
                            const char *station_id)
{
    dk_xcp_t *x = &g_xcp[DK_XCP_CAN];
    uint32_t idmax = (extended != 0U) ? 0x1FFFFFFFU : 0x7FFU;
    dk_status_t st;
    if ((module >= DK_CAN_MODULES) || (cro_id > idmax) || (dto_id > idmax) || (cro_id == dto_id)) { return DK_E_PARAM; }
    st = dk_xcp_budget(max_daq, max_odt_entry, station_id);
    if (st != DK_OK) { return st; }
    dk_xcp_close(DK_XCP_CAN);
    st = dk_can_init(module, bitrate);
    if (st != DK_OK) { return st; }
    st = dk_can_rx_filter(module, cro_id, (extended != 0U) ? 0x1FFFFFFFU : 0x7FFU, extended);   /* in Freeze */
    if (st != DK_OK) { return st; }
    x->inst = module;
    x->cro_id = cro_id;
    x->extended = extended;
    dk_xcp_station(x, station_id);
#if defined(DK_XCP_HOST_LINK)
    {
        char ifname[16];
        const char *env = getenv("DK_XCP_CAN_IF");
        xcp_socketcan_t init = XCP_SOCKETCAN_INIT;
        uint32_t flag = (extended != 0U) ? 0x80000000U : 0U;   /* CAN_EFF_FLAG */
        x->can_link = init;
        (void)snprintf(ifname, sizeof(ifname), "%s", (env != NULL) ? env : "vcan0");
        x->linked = 0U;
        if (dk_xcp_host_link_wanted() != 0) {
            if (xcp_socketcan_open(&x->can_link, &x->srv, ifname, cro_id | flag, dto_id | flag, x->station) == 0) {
                x->linked = 1U;
            } else {
                dk_xcp_no_link("CAN", ifname);
            }
        }
        if ((x->linked == 0U) && (xcp_server_init(&x->srv, NULL, NULL, 8U, 8U, x->station) != 0)) {
            return DK_E_DEVICE;
        }
    }
#else
    if (xcp_can_attach(&x->can, &x->srv, dk_xcp_can_tx, x, dto_id, x->station) != 0) { return DK_E_DEVICE; }
#endif
    dk_xcp_name_events(x);
    x->on = 1U;
    return DK_OK;
}

dk_status_t dk_xcp_uart_init(uint8_t instance, uint32_t baud, uint8_t format, uint16_t max_cto, uint16_t max_dto,
                             uint16_t max_daq, uint16_t max_odt_entry, const char *station_id)
{
    dk_xcp_t *x = &g_xcp[DK_XCP_UART];
    dk_status_t st;
    if ((instance >= DK_UART_INSTANCES) || (max_cto < 8U) || (max_cto > (uint16_t)XCP_MAX_CTO) ||
        (max_dto < 8U) || (max_dto > (uint16_t)XCP_MAX_DTO)) { return DK_E_PARAM; }
    st = dk_xcp_budget(max_daq, max_odt_entry, station_id);
    if (st != DK_OK) { return st; }
    dk_xcp_close(DK_XCP_UART);
    st = dk_uart_init(instance, baud, format);
    if (st != DK_OK) { return st; }
    x->inst = instance;
    dk_xcp_station(x, station_id);
#if defined(DK_XCP_HOST_LINK)
    {
        const char *env = getenv("DK_XCP_TCP_PORT");
        xcp_posix_t init = XCP_POSIX_INIT;
        long port = (env != NULL) ? strtol(env, NULL, 10) : (5555L + (long)instance);
        x->tcp_link = init;
        x->linked = 0U;
        if ((port <= 0L) || (port > 65535L)) { return DK_E_PARAM; }
        if (dk_xcp_host_link_wanted() != 0) {
            char where[16];
            (void)snprintf(where, sizeof(where), "TCP %ld", port);
            if (xcp_posix_open(&x->tcp_link, &x->srv, (uint16_t)port, (uint8_t)max_cto, max_dto, x->station) == 0) {
                x->linked = 1U;
            } else {
                dk_xcp_no_link("UART", where);
            }
        }
        if ((x->linked == 0U) && (xcp_server_init(&x->srv, NULL, NULL, (uint8_t)max_cto, max_dto, x->station) != 0)) {
            return DK_E_DEVICE;
        }
    }
#else
    (void)memset(&x->rx, 0, sizeof(x->rx));
    x->rx.srv = &x->srv;
    x->tx_ctr = 0U;
    if (xcp_server_init(&x->srv, dk_xcp_uart_tx, x, (uint8_t)max_cto, max_dto, x->station) != 0) { return DK_E_DEVICE; }
#endif
    dk_xcp_name_events(x);
    x->on = 1U;
    return DK_OK;
}

/* Receive and answer the pending commands of a server the caller has entered. */
static dk_status_t dk_xcp_poll(uint8_t transport, dk_xcp_t *x)
{
#if defined(DK_XCP_HOST_LINK)
    if (x->linked == 0U) { return DK_OK; }
    if (transport == DK_XCP_CAN) {
        return (xcp_socketcan_service(&x->can_link, 0) == 0) ? DK_OK : DK_E_DEVICE;
    }
    return (xcp_posix_service(&x->tcp_link, 0) == 0) ? DK_OK : DK_E_DEVICE;
#else
    {
        uint32_t i;
        if (transport == DK_XCP_CAN) {
            uint32_t mask = (x->extended != 0U) ? 0x1FFFFFFFU : 0x7FFU;
            for (i = 0U; i < DK_XCP_MAX_RX; i++) {
                uint8_t data[8];
                uint8_t dlc = 0U;
                uint8_t fresh = 0U;
                dk_status_t st = dk_can_rx(x->inst, x->cro_id, mask, x->extended, data, &dlc, &fresh);
                /* OVERRUN still delivers the newest CRO; an older one was lost and the master retries */
                if ((st != DK_OK) && (st != DK_E_OVERFLOW)) { return st; }
                if (fresh == 0U) { break; }
                xcp_can_frame_rx(&x->can, data, dlc);
            }
        } else {
            for (i = 0U; i < DK_XCP_MAX_RX; i++) {
                uint8_t buf[DK_UART_BUF];
                uint16_t n = 0U;
                dk_status_t st = dk_uart_rx(x->inst, buf, (uint16_t)sizeof(buf), &n);
                /*
                 * Purpose: Feed what was read before acting on the status.
                 * Rationale: OVERFLOW still returns the held bytes; the lost ones fail one frame and the master retries.
                 * Reference: Req: HW-07-2, reqs/srs/SRS-002_hardware_capability.sdoc
                 */
                if (st == DK_E_OVERFLOW) { dk_echo_lost(&x->echo); }
                if (n != 0U) {
                    uint16_t m = dk_echo_filter(&x->echo, buf, n, g_xcp_rx_clean);
                    if (m != 0U) { xcp_deframer_feed(&x->rx, g_xcp_rx_clean, m); }
                }
                if ((st != DK_OK) && (st != DK_E_OVERFLOW)) { return st; }
                if (n == 0U) { break; }
            }
        }
    }
    return DK_OK;
#endif
}

dk_status_t dk_xcp_service(uint8_t transport)
{
    dk_xcp_t *x;
    dk_status_t st;
    if (transport >= DK_XCP_TRANSPORTS) { return DK_E_PARAM; }
    x = &g_xcp[transport];
    if (x->on == 0U) { return DK_E_DEVICE; }
    if (dk_xcp_enter(x, 0U) == 0U) { return DK_OK; }
    st = dk_xcp_poll(transport, x);
    dk_xcp_leave(x);
    return st;
}

void dk_xcp_event(uint8_t transport, uint16_t channel)
{
    dk_xcp_t *x;
    if ((transport >= DK_XCP_TRANSPORTS) || (channel > 31U)) { return; }
    x = &g_xcp[transport];
    if ((x->on == 0U) || (xcp_server_daq_running(&x->srv) == 0U)) { return; }
    if (dk_xcp_enter(x, (uint32_t)1U << channel) != 0U) {
        xcp_server_event(&x->srv, channel);
        dk_xcp_leave(x);
    }
}

void dk_xcp_block_event(uint8_t transport)
{
    if (g_rate_events == 0U) { dk_xcp_event(transport, 0U); }
}

/*
 * Purpose: Raise the DAQ event of a model rate at the end of that rate's step.
 * Rationale: The channel is found by name, because channels follow the order of the linked XCP_MEAS
 *            records. It is looked up once per rate; a sub-millisecond step has no time for a string search.
 * Assumptions: Every server has the same event names (dk_xcp_name_events).
 * Constraints: A rate whose event has no record raises nothing.
 * Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
 */
void dk_rt_rate_done(uint32_t idx, const char *event)
{
    uint8_t t;
    g_rate_events = 1U;
    if ((idx >= (uint32_t)XCP_MAX_EVENT) || (event == NULL)) { return; }
    for (t = 0U; t < DK_XCP_TRANSPORTS; t++) {
        dk_xcp_t *x = &g_xcp[t];
        if ((x->on == 0U) || (xcp_server_daq_running(&x->srv) == 0U)) { continue; }
        if (g_rate_channel[idx] == 0U) {
            uint8_t i;
            for (i = 0U; i < x->srv.n_events; i++) {
                if (strcmp(x->srv.events[i].name, event) == 0) { g_rate_channel[idx] = (uint8_t)(i + 1U); break; }
            }
        }
        if (g_rate_channel[idx] != 0U) { dk_xcp_event(t, (uint16_t)(g_rate_channel[idx] - 1U)); }
    }
}

uint8_t dk_xcp_connected(uint8_t transport)
{
    if ((transport >= DK_XCP_TRANSPORTS) || (g_xcp[transport].on == 0U)) { return 0U; }
    return xcp_server_is_connected(&g_xcp[transport].srv);
}

void dk_xcp_reset(void)
{
    dk_xcp_close(DK_XCP_CAN);
    dk_xcp_close(DK_XCP_UART);
    g_rate_events = 0U;
    (void)memset(g_rate_channel, 0, sizeof(g_rate_channel));
}

struct xcp_server *dk_xcp_server(uint8_t transport)
{
    return (transport < DK_XCP_TRANSPORTS) ? &g_xcp[transport].srv : NULL;
}
