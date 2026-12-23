#!/usr/bin/env python3
"""XU-QT-01..04: XCP over UART on QEMU through the socat virtual serial port."""
# Purpose: Check XCP over UART end to end: CONNECT, LED calibrations seen by
#   the SIL harness, and measurement readback, over several runs.
# Reference: plans/20261223_181220_xcpuart-example-virtual-serial.md
# Verification: XU-QT-01, XU-QT-02, XU-QT-03, XU-QT-04
import argparse
import sys
import tempfile
import time
from pathlib import Path

import xcp_tools
from xcp_tools.sil import _load_harness

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from run_qemu import virtual_board  # noqa: E402

HARNESS_DIR = Path("/projects/qemu/qemu-powerpc-e200-eabi")
COLORS = ("red", "green", "blue")


def leds(h):
    return {c: h.sample(f"led:D7-{c}").get("led") == "on" for c in COLORS}


def settle(h, want, timeout=2.0):
    end = time.time() + timeout
    while time.time() < end:
        got = leds(h)
        if got == want:
            return got
        time.sleep(0.02)
    return got


# Rationale: A CONNECT sent before the firmware has started LINFlexD_1 is lost;
#   the next one succeeds, so the host retries while the board boots.
def connect(c, timeout=5.0):
    end = time.time() + timeout
    while True:
        try:
            return c.connect()
        except Exception:
            if time.time() > end:
                raise


def one_run(work):
    with virtual_board(work, sil=True) as (host, sock):
        h = _load_harness(HARNESS_DIR).Harness(str(sock), timeout=10, connect_timeout=10)
        h.hello(mode="free")
        c = xcp_tools.Client.serial(str(host), baud=115200)
        assert connect(c)["max_cto"] > 0, "XU-QT-01 CONNECT"
        s = xcp_tools.Session(c, str(HERE / "xcpUart.a2l"))
        off = dict.fromkeys(COLORS, False)
        assert settle(h, off) == off, "LEDs not off at boot"
        for col in COLORS:
            s[f"{col}LedOn"] = 1
            want = dict(off, **{col: True})
            got = settle(h, want)
            assert got == want, f"XU-QT-02 {col} on: {got}"
            s[f"{col}LedOn"] = 0
            got = settle(h, off)
            assert got == off, f"XU-QT-02 {col} off: {got}"
        a = s.read("counter")
        time.sleep(2)
        d = (s.read("counter") - a) % 256
        assert 1 <= d <= 3, f"XU-QT-03 counter advanced {d}"


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--runs", type=int, default=10)
    a = ap.parse_args()
    passed = 0
    for k in range(1, a.runs + 1):
        with tempfile.TemporaryDirectory(prefix="xcpUart") as d:
            try:
                one_run(Path(d))
                passed += 1
                print(f"run {k}: PASS", flush=True)
            except Exception as e:  # report every run, then the total
                print(f"run {k}: FAIL {e}", flush=True)
    print(f"XU-QT-04: {passed} of {a.runs} passed")
    sys.exit(passed != a.runs)


if __name__ == "__main__":
    main()
