/*
 * Purpose: Simulated PIL target for the rtiostream loopback test: the target rtiostream on a
 *   pseudo-terminal, with an application loop that answers each received byte with byte+1.
 * Rationale: Exercises the target half on Linux; it is not physical PIL evidence (PIL-001 PENDING).
 * Reference: Req: PIL-005, PIL-006, plans/20261222_125823_path-b-system-object-target.md
 */
#define _DEFAULT_SOURCE
#include "dk_rtiostream.h"
#include "dk_rtiostream_target.h"
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static int fd;
static uint16_t rd(uint8_t *b, uint16_t m) { ssize_t n = read(fd, b, m); if (n == 0) { _exit(0); } return (n > 0) ? (uint16_t)n : 0U; }
static void wr(const uint8_t *b, uint16_t n) { uint16_t i; for (i = 0U; i < n; i++) { (void)write(fd, &b[i], 1); } }
static uint32_t clk(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint32_t)(t.tv_nsec / 1000); }

int main(int argc, char **argv)
{
    dk_rtio_port_t p;
    uint8_t buf[600];
    size_t n, s, i;
    (void)argc;
    fd = atoi(argv[1]);  /* inherited pty master */
    (void)fcntl(fd, F_SETFL, O_NONBLOCK);
    memset(&p, 0, sizeof(p));
    p.read = rd; p.write = wr; p.clock = clk; p.iface_hash = 7U;
    memcpy(p.identity, "dk-rtio-test-fw1", 16);
    dk_rtio_target_bind(&p);
    if (rtIOStreamOpen(0, NULL) != 0) { return 1; }
    for (;;) {
        (void)rtIOStreamRecv(0, buf, sizeof(buf), &n);
        for (i = 0U; i < n; i++) { buf[i] = (uint8_t)(buf[i] + 1U); }
        if (n > 0U) { (void)rtIOStreamSend(0, buf, n, &s); }
        usleep(100);
    }
}
