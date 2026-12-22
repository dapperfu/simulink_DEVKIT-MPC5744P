#!/bin/bash
# Purpose: End-to-end host test of dk_pil_bridge: TCP client -> bridge -> framed UART -> simulated target.
# Reference: Req: PIL-002, PIL-005, PIL-006 (plans/20261222_125834_path-a-sfunction-tlc-target.md)
set -u
OUT=$1
PORT=$((20000 + RANDOM % 20000))
coproc TGT { exec "$OUT/ptytarget"; }
read -r -u "${TGT[0]}" DEV
"$OUT/bridge" $PORT -transport uart -device "$DEV" -identity 66772d7274696f2d7461726765743031 -iface ABC -timeout 200 > "$OUT/bridge.log" 2>&1 &
BR=$!
sleep 0.5
RES=$(python3 -I - "$PORT" <<'PY'
import socket, sys, time
s = socket.create_connection(("127.0.0.1", int(sys.argv[1])), timeout=5)
data = bytes(range(250))
s.sendall(data)
got = b""
end = time.time() + 5
while len(got) < len(data) and time.time() < end:
    got += s.recv(4096)
print("ok" if got == bytes((b + 1) % 256 for b in data) else "bad %d" % len(got))
s.close()
PY
)
wait $BR; BRS=$?
kill "$TGT_PID" 2>/dev/null
if [ "$RES" = "ok" ] && [ $BRS -eq 0 ]; then echo "PASSED bridge"; else echo "FAILED bridge ($RES, exit $BRS)"; cat "$OUT/bridge.log"; exit 1; fi
