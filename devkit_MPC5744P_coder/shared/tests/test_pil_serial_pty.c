/*
 * Purpose: Exercise the serial PIL transport end to end over a pseudo-terminal with a simulated
 *          target process, including fragmented reads and disconnection.
 * Rationale: Verifies the host serial adapter and protocol together on Linux; it is not physical
 *            PIL evidence (PT-01..PT-04 remain PENDING until run on the board).
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#define _DEFAULT_SOURCE
#include "dk_pil_host_link.h"
#include <pty.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static uint32_t acc;
static void step(const uint8_t *in, uint16_t n, uint8_t *out, uint16_t *on)
{
    uint16_t i;
    for (i = 0U; i < n; i++) { acc += in[i]; }
    out[0] = (uint8_t)(acc >> 8); out[1] = (uint8_t)acc; *on = 2U;
}
static void rst(void) { acc = 0U; }

static void target(int fd)
{
    static dk_pil_target_t t;
    dk_pil_rx_t rx;
    dk_pil_frame_t req, rsp;
    uint8_t wire[DK_PIL_MAX_FRAME];
    memset(&t, 0, sizeof t);
    memcpy(t.identity, "fw-pty-target-01", DK_PIL_ID_LEN);
    t.iface_hash = 42U; t.step = step; t.init = rst; t.reset = rst;
    dk_pil_rx_init(&rx);
    for (;;) {
        uint8_t b;
        if (read(fd, &b, 1) != 1) { _exit(0); }
        if (dk_pil_rx_feed(&rx, b, &req)) {
            uint16_t n, i;
            dk_pil_target_handle(&t, &req, &rsp);
            n = dk_pil_encode(&rsp, wire, sizeof wire);
            for (i = 0U; i < n; i = (uint16_t)(i + 3U)) {           /* fragmented writes */
                (void)write(fd, &wire[i], (size_t)(((unsigned)n - i) < 3U ? ((unsigned)n - i) : 3U));
                usleep(200);
            }
        }
    }
}

int main(void)
{
    int master, slave;
    char name[128];
    struct termios tio;
    pid_t pid;
    dk_pil_serial_t s;
    dk_pil_host_t h;
    uint8_t in[200], out[16];
    uint16_t on;
    memset(&h, 0, sizeof h);
    if (openpty(&master, &slave, name, NULL, NULL) != 0) { printf("SKIPPED no pty\n"); return 0; }
    tcgetattr(master, &tio); cfmakeraw(&tio); tcsetattr(master, TCSANOW, &tio);
    pid = fork();
    if (pid == 0) { close(slave); target(master); }
    close(master);
    CHECK(dk_pil_serial_open(&s, name, 115200U) == 0);
    h.link = dk_pil_serial_link(&s);
    CHECK(dk_pil_host_config(&h, 200U, 2U) == DK_PIL_OK);
    CHECK(dk_pil_host_connect(&h, (const uint8_t *)"fw-pty-target-01", 42U) == DK_PIL_OK);
    CHECK(dk_pil_host_init(&h) == DK_PIL_OK);
    memset(in, 1, sizeof in);
    on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 200U, out, &on) == DK_PIL_OK && on == 2U && out[1] == 200U);
    on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_OK && out[1] == 201U);
    kill(pid, SIGKILL); waitpid(pid, NULL, 0);
    on = sizeof out;
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) != DK_PIL_OK);       /* PT-01: cannot continue */
    CHECK(dk_pil_host_step(&h, in, 1U, out, &on) == DK_PIL_E_ABORTED);
    CHECK(h.last_confirmed == 2U);
    dk_pil_serial_close(&s);
    close(slave);
    printf("%s (%d failures)\n", fails ? "FAILED" : "PASSED", fails);
    return fails ? 1 : 0;
}
