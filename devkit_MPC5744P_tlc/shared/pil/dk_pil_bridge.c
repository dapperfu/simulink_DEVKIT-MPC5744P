/*
 * Purpose: Host bridge between Embedded Coder's TCP rtiostream channel and the board link (framed
 *          UART or SocketCAN) for PIL-A-UART and PIL-A-CAN.
 * Rationale: The target framework offers RS232 and TCP channels but no CAN channel, and its RS232
 *            channel sends unframed bytes. One bridge keeps both transports on the shared reliable
 *            protocol and lets target settings choose the link without model changes (PIL-002).
 * Assumptions: Linux. Usage: dk_pil_bridge <port> <rtiostream args...>; the bridge accepts one TCP
 *              client on 127.0.0.1:<port>, opens the board link (identity checked) and forwards bytes.
 * Constraints: When the board link fails the TCP connection is closed, so Simulink cannot keep stepping
 *              (PT-01). Exit status: 0 normal, 2 link open failure, 3 link failure during the run.
 * Reference: Req: PIL-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-005, plans/20261222_125834_path-a-sfunction-tlc-target.md
 * Reference: Req: PIL-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
 */
#define _DEFAULT_SOURCE
#include "rtiostream.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    int srv, cli, one = 1;
    struct sockaddr_in a;
    uint8_t buf[512];
    if (argc < 2) {
        fprintf(stderr, "usage: %s <tcp port> <rtiostream args>\n", argv[0]);
        return 1;
    }
    srv = socket(AF_INET, SOCK_STREAM, 0);
    (void)setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = htons((uint16_t)atoi(argv[1]));
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if ((bind(srv, (struct sockaddr *)&a, sizeof(a)) != 0) || (listen(srv, 1) != 0)) { perror("bind"); return 1; }
    printf("listening\n");
    fflush(stdout);
    cli = accept(srv, NULL, NULL);
    close(srv);
    if (cli < 0) { return 1; }
    if (rtIOStreamOpen(argc - 2, (void **)&argv[2]) != 0) { close(cli); return 2; }
    for (;;) {
        struct pollfd p = { cli, POLLIN, 0 };
        size_t n = 0U;
        if (poll(&p, 1, 1) > 0) {
            ssize_t r = read(cli, buf, sizeof(buf));
            size_t sent;
            if (r <= 0) { break; }                                   /* Simulink closed: normal end */
            if (rtIOStreamSend(0, buf, (size_t)r, &sent) != RTIOSTREAM_NO_ERROR) { close(cli); return 3; }
        }
        if (rtIOStreamRecv(0, buf, sizeof(buf), &n) != RTIOSTREAM_NO_ERROR) { close(cli); return 3; }
        if ((n > 0U) && (write(cli, buf, n) != (ssize_t)n)) { break; }
    }
    (void)rtIOStreamClose(0);
    close(cli);
    return 0;
}
