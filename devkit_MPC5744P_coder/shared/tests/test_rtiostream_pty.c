/*
 * Purpose: Exercise the host rtiostream library over a pseudo-terminal against a simulated target
 *          running the shared stream: identity check, mismatch rejection, echo traffic, disconnect.
 * Rationale: Proves the host side of PIL-A-UART without a board; physical PIL stays PENDING.
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PT-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#define _DEFAULT_SOURCE
#include "rtiostream.h"
#include "dk_pil_host_link.h"
#include "dk_pil_stream.h"
#include <pty.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)
static const uint8_t ID[DK_PIL_ID_LEN + 1] = "fw-rtio-target01";

static void target(int fd)
{
    static dk_pil_serial_t s;
    static dk_pil_stream_t st;
    uint8_t buf[512];
    memset(&s, 0, sizeof s); s.fd = fd; dk_pil_rx_init(&s.rx);
    dk_pil_stream_init(&st, dk_pil_serial_link(&s), 200U, 3U);
    st.identity = ID; st.iface_hash = 0xABCU;
    for (;;) {
        uint32_t got = 0U, sent;
        st.aborted = 0U;
        (void)dk_pil_stream_recv(&st, buf, sizeof buf, &got, 1000U);
        if (got > 0U) {                                   /* echo with every byte incremented */
            uint32_t i;
            for (i = 0U; i < got; i++) { buf[i]++; }
            (void)dk_pil_stream_send(&st, buf, got, &sent);
        }
    }
}

int main(void)
{
    int master, slave;
    char name[128];
    struct termios tio;
    pid_t pid;
    uint8_t out[300], in[300];
    size_t n, total;
    int i;
    char *good[] = { "-transport", "uart", "-device", name, "-baud", "115200", "-identity",
                     "66772d7274696f2d7461726765743031", "-iface", "ABC", "-timeout", "200", "-retries", "2" };
    char *bad[] = { "-transport", "uart", "-device", name, "-identity",
                    "00000000000000000000000000000000", "-iface", "ABC", "-timeout", "200" };
    if (openpty(&master, &slave, name, NULL, NULL) != 0) { printf("SKIPPED no pty\n"); return 0; }
    tcgetattr(master, &tio); cfmakeraw(&tio); tcsetattr(master, TCSANOW, &tio);
    pid = fork();
    if (pid == 0) { close(slave); target(master); }
    close(master);
    CHECK(rtIOStreamOpen(10, (void **)bad) == RTIOSTREAM_ERROR);   /* mismatched firmware identity */
    CHECK(rtIOStreamOpen(14, (void **)good) == 0);
    for (i = 0; i < 300; i++) { out[i] = (uint8_t)i; }
    CHECK(rtIOStreamSend(0, out, 300U, &n) == RTIOSTREAM_NO_ERROR && n == 300U);
    total = 0U;
    for (i = 0; (i < 1000) && (total < 300U); i++) {
        CHECK(rtIOStreamRecv(0, &in[total], 300U - total, &n) == RTIOSTREAM_NO_ERROR);
        total += n;
    }
    CHECK(total == 300U && in[0] == 1U && in[299] == (uint8_t)(299 + 1));
    kill(pid, SIGKILL); waitpid(pid, NULL, 0);
    CHECK(rtIOStreamSend(0, out, 4U, &n) == RTIOSTREAM_ERROR);       /* disconnect: bounded failure */
    CHECK(rtIOStreamClose(0) == RTIOSTREAM_NO_ERROR);
    close(slave);
    printf("%s (%d failures)\n", fails ? "FAILED" : "PASSED", fails);
    return fails ? 1 : 0;
}
