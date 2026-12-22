/*
 * Purpose: Simulated PIL target for host tests: creates a pseudo-terminal, prints its name, and
 *          answers the shared stream (identity "fw-rtio-target01", interface ABC) by echoing every
 *          byte incremented by one.
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#define _DEFAULT_SOURCE
#include "dk_pil_host_link.h"
#include "dk_pil_stream.h"
#include <pty.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

int main(void)
{
    static dk_pil_serial_t s;
    static dk_pil_stream_t st;
    static const uint8_t id[DK_PIL_ID_LEN + 1] = "fw-rtio-target01";
    int master, slave;
    char name[128];
    struct termios tio;
    uint8_t buf[512];
    if (openpty(&master, &slave, name, NULL, NULL) != 0) { return 1; }
    tcgetattr(master, &tio); cfmakeraw(&tio); tcsetattr(master, TCSANOW, &tio);
    printf("%s\n", name);
    fflush(stdout);
    memset(&s, 0, sizeof s); s.fd = master; dk_pil_rx_init(&s.rx);
    dk_pil_stream_init(&st, dk_pil_serial_link(&s), 200U, 3U);
    st.identity = id; st.iface_hash = 0xABCU;
    for (;;) {
        uint32_t got = 0U, sent, i;
        st.aborted = 0U;
        (void)dk_pil_stream_recv(&st, buf, sizeof buf, &got, 1000U);
        for (i = 0U; i < got; i++) { buf[i]++; }
        if (got > 0U) { (void)dk_pil_stream_send(&st, buf, got, &sent); }
    }
}
