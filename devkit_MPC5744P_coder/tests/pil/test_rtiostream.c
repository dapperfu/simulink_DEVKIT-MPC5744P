/*
 * Purpose: Host rtiostream against the simulated target over a pseudo-terminal: identity check,
 *   a message larger than one STEP chunk, byte order, and a wrong identity refused.
 * Rationale: Proves the rtiostream channel on top of the shared protocol on Linux; physical PIL
 *   on the board stays PENDING (PIL-001).
 * Reference: Req: PIL-005, PIL-006, PIL-006-1, plans/20261222_125823_path-b-system-object-target.md
 */
#define _DEFAULT_SOURCE
#include "dk_rtiostream.h"
#include <pty.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static pid_t start(const char *exe, const char *fdarg)
{
    pid_t pid = fork();
    if (pid == 0) { execl(exe, exe, fdarg, (char *)NULL); _exit(127); }
    usleep(100000);
    return pid;
}

static int open_stream(const char *dev, const char *identity)
{
    const char *a[] = { "-transport", "uart", "-dev", dev, "-baud", "115200", "-identity", identity,
                        "-iface", "7", "-timeout", "200", "-retries", "2" };
    return rtIOStreamOpen(14, (void **)a);
}

int main(int argc, char **argv)
{
    int master, slave;
    char name[128];
    struct termios tio;
    uint8_t msg[600], got[600];
    size_t n, total = 0U, i;
    int tries = 0;
    pid_t pid;
    (void)argc;
    CHECK(openpty(&master, &slave, name, NULL, NULL) == 0);
    tcgetattr(master, &tio); cfmakeraw(&tio); tcsetattr(master, TCSANOW, &tio);
    {
        char fdarg[16];
        snprintf(fdarg, sizeof fdarg, "%d", master);
        pid = start(argv[1], fdarg);
    }
    close(master);
    {
        const char *dev = name;
        CHECK(open_stream(dev, "wrong-identity!!") == RTIOSTREAM_ERROR);
        CHECK(open_stream(dev, "dk-rtio-test-fw1") == 0);
        for (i = 0U; i < sizeof msg; i++) { msg[i] = (uint8_t)i; }
        CHECK(rtIOStreamSend(0, msg, sizeof msg, &n) == 0 && n == sizeof msg);
        while ((total < sizeof msg) && (tries++ < 2000)) {
            CHECK(rtIOStreamRecv(0, &got[total], sizeof got - total, &n) == 0);
            total += n;
        }
        CHECK(total == sizeof msg);
        for (i = 0U; i < total; i++) { if (got[i] != (uint8_t)(msg[i] + 1U)) { CHECK(0); break; } }
        CHECK(rtIOStreamClose(0) == 0);
    }
    kill(pid, SIGTERM); waitpid(pid, NULL, 0);
    close(slave);
    printf(fails ? "FAILED (%d failures)\n" : "PASSED (%d failures)\n", fails);
    return fails != 0;
}
