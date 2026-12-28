#define _POSIX_C_SOURCE 200112L
/*
 * Purpose: Unit test of dk_xcp: budget checks, CAN and UART servers side by side on the host drivers,
 *          and the host TCP link a calibration tool connects to.
 * Reference: Req: XCP-012, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-2, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-4, plans/20261222_154813_xcp-server-config-blocks.md
 * Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
 * Verification: test-xcp, test-xcp-link in shared/Makefile
 */
#include "dk_hal.h"
#include "dk_hal_host.h"
#include "dk_xcp.h"
#include "dk_echo.h"
#include "xcp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if !defined(DK_XCP_TARGET_LINK) && !defined(DK_XCP_HOST_LINK)
#define DK_XCP_HOST_LINK
#endif
#if defined(DK_XCP_HOST_LINK)
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#endif

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

#if !defined(DK_XCP_HOST_LINK)
static int trace_has(const char *path, const char *needle)
{
    char line[512];
    int hit = 0;
    FILE *f = fopen(path, "r");
    if (f == NULL) { return 0; }
    while (!hit && fgets(line, sizeof line, f) != NULL) { hit = strstr(line, needle) != NULL; }
    fclose(f);
    return hit;
}

/* Two rates with one measurement each: the channels follow the record order. */
static uint8_t XCP_MEAS(fast_val, "event_1ms");
static uint8_t XCP_MEAS(slow_val, "event_10ms-2");

static int sent;
static uint8_t sent_last;
static int preempt;
static int count_tx(void *ctx, uint8_t *pkt, uint16_t len)
{
    (void)ctx;
    sent++;
    sent_last = pkt[len - 1U];
    if (preempt != 0) {                 /* a faster rate ends its step while this DTO is being sent */
        preempt = 0;
        dk_rt_rate_done(0U, "event_1ms");
        CHECK(sent == 1);               /* deferred, not sent from inside */
        CHECK(dk_xcp_service(DK_XCP_CAN) == DK_OK);
    }
    return 0;
}

/* One running DAQ list with one 1-byte entry on event ch. */
static void daq_list(xcp_server_t *s, uint8_t n, uint16_t ch, uint8_t *var)
{
    s->entry[n].ptr = var;
    s->entry[n].size = 1U;
    s->odt[n].first_entry = n;
    s->odt[n].n_entries = 1U;
    s->daq[n].first_odt = n;
    s->daq[n].n_odt = 1U;
    s->daq[n].event = ch;
    s->daq[n].prescaler = 1U;
    s->daq[n].mode = 0x40U;             /* RUNNING */
    s->running++;
    s->n_daq++;
}

/* XCP-012-5: each rate samples its own event only, and an event raised inside the server is deferred. */
static void test_rate_events(void)
{
    xcp_server_t *s = dk_xcp_server(DK_XCP_CAN);
    int fast, slow;
    CHECK(s->n_events == 2U);
    if (s->n_events != 2U) { return; }
    fast = (strcmp(s->events[0].name, "event_1ms") == 0) ? 0 : 1;   /* the compiler may reorder the records */
    slow = 1 - fast;
    CHECK(strcmp(s->events[fast].name, "event_1ms") == 0 && strcmp(s->events[slow].name, "event_10ms-2") == 0);
    s->send = count_tx;
    daq_list(s, 0U, (uint16_t)fast, &fast_val);
    daq_list(s, 1U, (uint16_t)slow, &slow_val);
    fast_val = 0x11U;
    slow_val = 0x22U;

    dk_xcp_block_event(DK_XCP_CAN);                     /* no runtime yet: the block raises event 0 */
    CHECK(sent == 1);
    sent = 0;
    dk_rt_rate_done(1U, "event_10ms-2");
    CHECK(sent == 1 && sent_last == 0x22U);
    dk_xcp_block_event(DK_XCP_CAN);                     /* the runtime raises the events now */
    CHECK(sent == 1);
    dk_rt_rate_done(2U, "event_500ms");                 /* a rate without a record is not event 0 */
    CHECK(sent == 1);
    sent = 0;
    preempt = 1;
    dk_rt_rate_done(1U, "event_10ms-2");
    CHECK(sent == 2 && sent_last == 0x11U);             /* the deferred event follows */
    dk_rt_rate_done(0U, "event_1ms");
    CHECK(sent == 3);                                   /* and the server is free again */
}

int main(int argc, char **argv)
{
    const char *dir = (argc > 1) ? argv[1] : ".";
    char stim[512], tr[512];
    FILE *f;
    snprintf(stim, sizeof stim, "%s/xcp_stim.dkvec", dir);
    snprintf(tr, sizeof tr, "%s/xcp_trace.dkvec", dir);
    f = fopen(stim, "w");
    /* CONNECT on CAN CRO 0x7E0; CONNECT framed [LEN=2][CTR=0] on UART 1. */
    fputs("# dkvec v1\n0,can.0.rx,7E0:FF00\n0,uart.1.rx,02000000FF00\n1,uart.1.rx,\n", f);
    fclose(f);
    remove(tr);
    setenv("DK_HOST_STIM", stim, 1);
    setenv("DK_HOST_TRACE", tr, 1);
    dk_host_reset();
    dk_xcp_reset();

    CHECK(dk_xcp_can_init(0U, 500000U, 0x7E0U, 0x7E0U, 0U, 1U, 16U, "dk") == DK_E_PARAM);    /* CRO == DTO */
    CHECK(dk_xcp_can_init(0U, 500000U, 0x800U, 0x7E1U, 0U, 1U, 16U, "dk") == DK_E_PARAM);    /* 11-bit range */
    CHECK(dk_xcp_can_init(0U, 500000U, 0x7E0U, 0x7E1U, 0U, (uint16_t)(dk_xcp_limit_daq() + 1U), 16U, "dk") == DK_E_PARAM);
    CHECK(dk_xcp_can_init(0U, 500000U, 0x7E0U, 0x7E1U, 0U, 1U, (uint16_t)(dk_xcp_limit_odt_entry() + 1U), "dk") == DK_E_PARAM);
    CHECK(dk_xcp_can_init(0U, 500000U, 0x7E0U, 0x7E1U, 0U, 1U, 16U, "") == DK_E_PARAM);
    CHECK(dk_xcp_uart_init(1U, 115200U, DK_UART_8N1, 7U, 64U, 1U, 16U, "dk") == DK_E_PARAM);             /* CTO below 8 */
    CHECK(dk_xcp_uart_init(1U, 115200U, DK_UART_8N1, 64U, (uint16_t)(dk_xcp_limit_dto() + 1U), 1U, 16U, "dk") == DK_E_PARAM);
    CHECK(dk_xcp_service(DK_XCP_CAN) == DK_E_DEVICE);                                        /* not started */

    CHECK(dk_xcp_can_init(0U, 500000U, 0x7E0U, 0x7E1U, 0U, 4U, 64U, "dk_can") == DK_OK);
    CHECK(dk_xcp_uart_init(1U, 115200U, DK_UART_8N1, 64U, 64U, 4U, 64U, "dk_sxi") == DK_OK);
    CHECK(dk_xcp_connected(DK_XCP_CAN) == 0U && dk_xcp_connected(DK_XCP_UART) == 0U);

    CHECK(dk_xcp_service(DK_XCP_CAN) == DK_OK);
    CHECK(dk_xcp_connected(DK_XCP_CAN) == 1U && dk_xcp_connected(DK_XCP_UART) == 0U);
    CHECK(trace_has(tr, "w:can.0.tx,7E1:0:FF"));                                  /* positive CONNECT response */

    CHECK(dk_xcp_service(DK_XCP_UART) == DK_OK);
    CHECK(dk_xcp_connected(DK_XCP_UART) == 1U);
    CHECK(trace_has(tr, "w:uart.1.tx,08000000FF"));                               /* framed, LEN 8 CTR 0 */

    dk_xcp_event(DK_XCP_CAN, 0U);                                                 /* no DAQ running: no-op */
    test_rate_events();
    dk_xcp_reset();
    CHECK(dk_xcp_connected(DK_XCP_CAN) == 0U);
    {   /* HW-07-2 echo cancel: a full echo is dropped, a partial match is passed on unchanged */
        static dk_echo_t e;
        const uint8_t tx[4] = { 0x08U, 0x00U, 0x00U, 0x00U };
        const uint8_t echo_cmd[6] = { 0x08U, 0x00U, 0x00U, 0x00U, 0xFFU, 0x00U };
        const uint8_t part[3] = { 0x08U, 0x00U, 0x02U };
        uint8_t out[16];
        uint16_t m;
        dk_echo_reset(&e);
        dk_echo_sent(&e, tx, 4U);
        m = dk_echo_filter(&e, echo_cmd, 2U, out);          /* echo split over two reads */
        CHECK(m == 0U && e.held == 2U);
        m = dk_echo_filter(&e, &echo_cmd[2], 4U, out);       /* rest of echo, then a command */
        CHECK(m == 2U && out[0] == 0xFFU && out[1] == 0x00U && e.len == 0U);
        dk_echo_sent(&e, tx, 4U);
        m = dk_echo_filter(&e, part, 3U, out);              /* no echo on the link: nothing lost */
        CHECK(m == 3U && memcmp(out, part, 3U) == 0 && e.len == 0U);
        m = dk_echo_filter(&e, part, 3U, out);              /* nothing queued: passes through */
        CHECK(m == 3U);
        dk_echo_sent(&e, tx, 4U);
        dk_echo_lost(&e);                                    /* echo tail overwritten by 0x02 */
        m = dk_echo_filter(&e, part, 3U, out);
        CHECK(m == 1U && out[0] == 0x02U && e.len == 0U && e.lost == 0U);
    }
    printf("%s (%d failures)\n", fails ? "FAILED" : "PASSED", fails);
    return fails ? 1 : 0;
}
#else
int main(void)
{
    struct sockaddr_in a;
    uint8_t req[6] = { 2U, 0U, 0U, 0U, 0xFFU, 0x00U };
    uint8_t resp[64];
    ssize_t n = 0;
    int fd, i;
    setenv("DK_HOST_STIM", "", 1);
    setenv("DK_HOST_TRACE", "", 1);
    setenv("DK_XCP_TCP_PORT", "25555", 1);
    dk_host_reset();
    dk_xcp_reset();
    CHECK(dk_xcp_uart_init(1U, 115200U, DK_UART_8N1, 64U, 64U, 4U, 64U, "dk_sil") == DK_OK);
    fd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_port = htons(25555);
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    CHECK(connect(fd, (struct sockaddr *)&a, sizeof a) == 0);
    CHECK(dk_xcp_service(DK_XCP_UART) == DK_OK);                                  /* accept */
    CHECK(send(fd, req, sizeof req, 0) == (ssize_t)sizeof req);
    for (i = 0; (i < 100) && (dk_xcp_connected(DK_XCP_UART) == 0U); i++) {
        CHECK(dk_xcp_service(DK_XCP_UART) == DK_OK);
        { struct timespec ts = { 0, 1000000L }; nanosleep(&ts, NULL); }
    }
    CHECK(dk_xcp_connected(DK_XCP_UART) == 1U);
    n = recv(fd, resp, sizeof resp, 0);
    CHECK(n >= 12 && resp[0] == 8U && resp[4] == 0xFFU && resp[7] == 64U);      /* MAX_CTO 64 */
    close(fd);

    setenv("DK_XCP_CAN_IF", "dk_no_such_if", 1);                                   /* link fails: still starts */
    CHECK(dk_xcp_can_init(1U, 500000U, 0x7E0U, 0x7E1U, 0U, 4U, 64U, "dk_sil") == DK_OK);
    CHECK(dk_xcp_service(DK_XCP_CAN) == DK_OK && dk_xcp_connected(DK_XCP_CAN) == 0U);
    setenv("DK_XCP_HOST_LINK", "off", 1);                                          /* no link: still starts */
    CHECK(dk_xcp_can_init(1U, 500000U, 0x7E0U, 0x7E1U, 0U, 4U, 64U, "dk_sil") == DK_OK);
    CHECK(dk_xcp_service(DK_XCP_CAN) == DK_OK);
    dk_xcp_reset();
    printf("%s (%d failures)\n", fails ? "FAILED" : "PASSED", fails);
    return fails ? 1 : 0;
}
#endif
