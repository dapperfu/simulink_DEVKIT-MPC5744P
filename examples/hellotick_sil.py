#!/usr/bin/env python3
"""SIL test of one HelloTick example with two XCP masters, pyxcp and xcp-client.

Reference: plans/20261224_162120_hellotick-xcp-examples.md

Usage::

    hellotick_sil.py examples/HelloTick_FreeRTOS_coder [--out build/sil/HelloTick_FreeRTOS_coder]

Part 1, pyxcp: QEMU in lockstep with the SIL harness. The harness logs every firmware edge on the
RGB LED nets, so the edge times act as the logic analyser for the 100 Hz, 1 kHz and 10 kHz blinks.
pyxcp connects, reads every calibration, enables the LEDs, retunes the sine and tau, and reads
sine, pot and potFiltered by DAQ while the harness drives the potentiometer.

Part 2, xcp-client: QEMU runs free (xcp-client works in host time) and xcp-client runs headless
from a session file: it connects, writes every calibration, records the measurements and the
calibrations by DAQ to MDF 4, and stops. The recording is then checked.

Writes results.json to the out dir. Exit status: 0 every check passes, 1 a check fails.
"""

from __future__ import annotations

import argparse
import json
import os
import statistics
import subprocess
import sys
import time
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools" / "sil_verify"))
from session import Session, quiet_can, tool  # noqa: E402  pylint: disable=wrong-import-position
from xcp_link import XcpLink  # noqa: E402  pylint: disable=wrong-import-position

CRO, DTO = 0x7E0, 0x7E1
XCP_CLIENT = Path(os.environ.get("DK_XCP_CLIENT", "/opt/xcp-tools/bin/xcp-client"))
# Square-wave frequency per LED net (HT-003).
LEDS = {"net:LED_RED": ("redEnable", 100.0), "net:LED_GREEN": ("greenEnable", 1000.0),
        "net:LED_BLUE": ("blueEnable", 10000.0)}
DEFAULTS = {"redEnable": 0, "greenEnable": 0, "blueEnable": 0, "sineAmp": 1.0, "sineFreqHz": 1.0,
            "tau": 1.0}
TS = 0.01  # sine and filter task period, s


class Checks:
    """Collects named pass/fail results with their evidence."""

    def __init__(self) -> None:
        self.items: list[dict[str, Any]] = []

    def add(self, part: str, name: str, ok: bool, detail: str) -> None:
        self.items.append({"part": part, "check": name, "pass": bool(ok), "detail": detail})
        print(f"{'PASS' if ok else 'FAIL'} [{part}] {name}: {detail}")


def near(value: float, want: float, rel: float) -> bool:
    return abs(value - want) <= rel * abs(want)


def crossings_hz(values: list[float], dt: float) -> float:
    """Frequency from rising zero crossings of samples spaced dt apart."""
    ups = [i for i in range(1, len(values)) if values[i - 1] < 0 <= values[i]]
    if len(ups) < 2:
        return 0.0
    return (len(ups) - 1) / ((ups[-1] - ups[0]) * dt)


# Purpose: Logic-analyse the three LED nets from the harness's firmware edges.
# Rationale: The harness timestamps each edge in machine time, independent of the 1 ms step
#   boundaries, so the median edge interval gives the half period exactly.
# Reference: Req: HT-003, plans/20261224_162120_hellotick-xcp-examples.md
# Reference: Req: HT-004, plans/20261224_162120_hellotick-xcp-examples.md
def led_window(s: Session, ms: float) -> dict[str, dict[str, Any]]:
    """Edges per LED net in the next ms of machine time: count and median half period."""
    t0 = s.now_ms
    s.step_to(t0 + ms)
    out = {}
    for net in LEDS:
        times = [e[0] for e in s.edges.get(net, []) if t0 <= e[0] < s.now_ms and e[2] == "mcu"]
        gaps = [b - a for a, b in zip(times, times[1:])]
        out[net] = {"edges": len(times), "half_ms": statistics.median(gaps) if gaps else None}
    return out


# Purpose: Exercise HT-002 to HT-006 through pyxcp with the SIL harness as plant and analyser.
# Reference: Req: HT-007, plans/20261224_162120_hellotick-xcp-examples.md
def part_pyxcp(elf: Path, a2l: Path, out: Path, can_if: str, ck: Checks) -> None:
    p = "pyxcp"
    with Session(elf, out / "pyxcp", can_if=can_if) as s:
        s.drive("part:RV1", 1000)
        s.step_to(300)
        x = XcpLink(s, a2l, CRO, DTO)
        try:
            info = x.connect(["sine", "pot", "potFiltered"], event="event_10ms")
            ck.add(p, "connect", True, f"CONNECT on 0x7E0/0x7E1: {info}")
            for name, want in DEFAULTS.items():
                got = x.upload(name)
                ck.add(p, f"default {name}", near(got, want, 1e-6) if want else got == 0,
                       f"read {got}, expect {want}")

            # HT-004: all LEDs off while disabled
            w = led_window(s, 50)
            ck.add(p, "LEDs disabled", all(v["edges"] == 0 for v in w.values()),
                   ", ".join(f"{n}: {v['edges']} edges" for n, v in w.items()))

            # HT-003: enable all three and measure each frequency
            for _, (cal, _) in LEDS.items():
                x.download(cal, 1)
            s.step_to(s.now_ms + 20)
            w = led_window(s, 100)
            for net, (_, hz) in LEDS.items():
                half = w[net]["half_ms"]
                want_edges = 2 * hz * 0.1
                ok = half is not None and near(half, 500.0 / hz, 0.02) and near(w[net]["edges"], want_edges, 0.05)
                ck.add(p, f"{net} at {hz:g} Hz", ok,
                       f"{w[net]['edges']} edges in 100 ms (expect {want_edges:g}), "
                       f"half period {half} ms (expect {500.0 / hz:g})")

            # HT-004: one enable cleared stops only that LED
            x.download("greenEnable", 0)
            s.step_to(s.now_ms + 5)
            w = led_window(s, 50)
            ck.add(p, "greenEnable=0 stops green only",
                   w["net:LED_GREEN"]["edges"] == 0 and w["net:LED_RED"]["edges"] > 0
                   and w["net:LED_BLUE"]["edges"] > 0,
                   ", ".join(f"{n}: {v['edges']}" for n, v in w.items()))
            led = s.sample("net:LED_GREEN").get("value")
            ck.add(p, "green held off", str(led) in ("1", "high", "True"),
                   f"LED_GREEN pad {led} (active low: high is off)")

            # HT-005: default sine, then retuned
            rows = x.daq(2000)
            sine = [r["sine"] for r in rows]
            ck.add(p, "sine default amplitude", near(max(sine), 1.0, 0.01) and near(-min(sine), 1.0, 0.01),
                   f"max {max(sine):.4f}, min {min(sine):.4f} over {len(sine)} samples")
            ck.add(p, "sine default frequency", near(crossings_hz(sine, TS), 1.0, 0.02),
                   f"{crossings_hz(sine, TS):.4f} Hz")
            x.download("sineAmp", 2.5)
            x.download("sineFreqHz", 2.0)
            ck.add(p, "sine calibrations read back", near(x.upload("sineAmp"), 2.5, 1e-6)
                   and near(x.upload("sineFreqHz"), 2.0, 1e-6), "sineAmp 2.5, sineFreqHz 2")
            sine = [r["sine"] for r in x.daq(1500)]
            ck.add(p, "sine retuned amplitude", near(max(sine), 2.5, 0.01),
                   f"max {max(sine):.4f}")
            ck.add(p, "sine retuned frequency", near(crossings_hz(sine, TS), 2.0, 0.02),
                   f"{crossings_hz(sine, TS):.4f} Hz")

            # HT-006: pot step through the tau = 1 s filter
            rows = x.daq(1000, [{"t_ms": s.now_ms + 100, "id": "part:RV1", "value": 3000}])
            step = next(i for i, r in enumerate(rows) if r["pot"] > 2000)
            before = rows[step - 1]["potFiltered"]
            final = rows[-1]["pot"]
            k = len(rows) - 1 - step  # samples after the step
            want = final + (before - final) * (1 - TS / (1.0 + TS)) ** (k + 1)
            got = rows[-1]["potFiltered"]
            ck.add(p, "pot follows RV1", abs(final - 3000) <= 40, f"pot {final}")
            ck.add(p, "potFiltered tau=1 s", abs(got - want) <= 0.01 * abs(final - before),
                   f"{k + 1} samples after the step: {got:.1f}, first-order model {want:.1f}")
            x.download("tau", 0.0)
            ck.add(p, "tau read back", x.upload("tau") == 0.0, "tau 0")
            rows = x.daq(200, [{"t_ms": s.now_ms + 50, "id": "part:RV1", "value": 500}])
            ck.add(p, "tau=0 passes pot through", all(abs(r["pot"] - r["potFiltered"]) < 1e-3 for r in rows[2:]),
                   f"max |pot-potFiltered| {max(abs(r['pot'] - r['potFiltered']) for r in rows[2:]):.4f}")
        finally:
            x.close()


def free_qemu(elf: Path, out: Path, can_if: str) -> subprocess.Popen:
    """QEMU without the SIL harness, so firmware time follows host time for xcp-client."""
    quiet_can([can_if])
    cmd = [str(tool("DK_QEMU")), "-M", "devkit-mpc5744p,canbus0=canbus0",
           "-object", "can-bus,id=canbus0",
           "-object", f"can-host-socketcan,id=canhost0,if={can_if},canbus=canbus0",
           "-icount", "shift=4,sleep=on", "-display", "none", "-monitor", "none",
           "-serial", "null", "-serial", "null", "-D", str(out / "qemu.log"), "-kernel", str(elf)]
    (out / "command.txt").write_text(" ".join(cmd) + "\n")
    return subprocess.Popen(cmd, stderr=open(out / "qemu.stderr", "wb"))


# Purpose: Exercise HT-002, HT-004 to HT-006 through xcp-client running headless.
# Rationale: xcp-client keeps host time, so QEMU runs free; times are taken from the DAQ sample
#   index (one sample per 10 ms firmware event), not from the host timestamps in the recording;
#   QEMU runs the 20 kHz tick slower than real time, hence the 30 s recording.
# Reference: Req: HT-007, plans/20261224_162120_hellotick-xcp-examples.md
def part_xcp_client(elf: Path, a2l: Path, out: Path, can_if: str, ck: Checks) -> None:
    from asammdf import MDF  # pylint: disable=import-outside-toplevel
    p = "xcp-client"
    out = out / "xcp-client"
    out.mkdir(parents=True, exist_ok=True)
    writes = {"redEnable": 1, "greenEnable": 1, "blueEnable": 1, "sineAmp": 2.0, "sineFreqHz": 2.0,
              "tau": 0.5}
    mf4 = out / "run.mf4"
    mf4.unlink(missing_ok=True)
    toml = [
        "headless = true", "", "[connection]", 'transport = "socketcan"', f'target = "{can_if}"',
        f'a2l = "{a2l}"', f"cto_id = {CRO}", f"dto_id = {DTO}", "connect = true", "", "[measure]",
        # characteristics are named in signals so DAQ samples them; calibrations = true lets them be
        # named, and signals = ["*"] would overflow the DAQ memory with the runtime profile
        "signals = " + json.dumps(["sine", "pot", "potFiltered", *writes]), "calibrations = true",
        "start = true", "",
        "[record]", f'file = "{mf4}"', ""]
    for name, value in writes.items():
        toml += ["[[write]]", f'name = "{name}"', f"value = {value}", ""]
    toml += ["[stop]", "after_s = 30"]
    (out / "session.toml").write_text("\n".join(toml) + "\n")
    q = free_qemu(elf, out, can_if)
    try:
        time.sleep(1.0)
        r = subprocess.run([str(XCP_CLIENT), "--config", str(out / "session.toml"), "--headless",
                            "--cto-id", hex(CRO), "--dto-id", hex(DTO)],
                           capture_output=True, text=True, timeout=120)
    finally:
        q.terminate()
        q.wait()
    (out / "xcp-client.log").write_text(r.stdout + r.stderr)
    ck.add(p, "headless run", r.returncode == 0 and mf4.is_file(),
           f"exit {r.returncode}, recording {'written' if mf4.is_file() else 'missing'}")
    if not mf4.is_file():
        return
    mdf = MDF(str(mf4))
    names = set(mdf.channels_db)

    def series(name: str) -> list[float]:
        return [float(v) for v in mdf.get(name).samples] if name in names else []

    for name, value in writes.items():
        vals = series(name)
        ck.add(p, f"write {name}", bool(vals) and near(vals[-1], value, 1e-6) if value else vals[-1] == 0,
               f"last DAQ value {vals[-1] if vals else 'absent'}, written {value}")
    sine = series("sine")
    amp = series("sineAmp")
    # analyse only the samples taken after both sine calibrations were written
    first = next((i for i, a in enumerate(amp) if near(a, 2.0, 1e-6)), len(sine))
    tail = sine[first:]
    ok = len(tail) > 150
    ck.add(p, "sine retuned amplitude", ok and near(max(tail), 2.0, 0.01),
           f"max {max(tail) if tail else 'n/a'} over {len(tail)} samples")
    ck.add(p, "sine retuned frequency", ok and near(crossings_hz(tail, TS), 2.0, 0.03),
           f"{crossings_hz(tail, TS) if tail else 0:.4f} Hz")
    pot, filt = series("pot"), series("potFiltered")
    ck.add(p, "pot and potFiltered recorded", bool(pot) and bool(filt) and abs(pot[-1] - filt[-1]) <= 1.0,
           f"last pot {pot[-1] if pot else 'n/a'}, potFiltered {filt[-1] if filt else 'n/a'} (pot held constant)")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("example", type=Path, help="example folder, e.g. examples/HelloTick_BareMetal_coder")
    ap.add_argument("--out", type=Path, help="artifact folder (default build/sil/<example>)")
    ap.add_argument("--can", default=os.environ.get("DK_CAN_IF", "vcan7"), help="SocketCAN interface")
    ap.add_argument("--part", choices=["pyxcp", "xcp-client", "both"], default="both")
    a = ap.parse_args()
    ex = a.example.resolve()
    name = ex.name
    out = (a.out or ROOT / "build" / "sil" / name).resolve()
    out.mkdir(parents=True, exist_ok=True)
    elf, a2l = ex / f"{name}.elf", ex / f"{name}.a2l"
    ck = Checks()
    if a.part in ("pyxcp", "both"):
        try:
            part_pyxcp(elf, a2l, out, a.can, ck)
        except Exception as err:  # pylint: disable=broad-except
            ck.add("pyxcp", "run", False, f"{type(err).__name__}: {err}")
    if a.part in ("xcp-client", "both"):
        try:
            part_xcp_client(elf, a2l, out, a.can, ck)
        except Exception as err:  # pylint: disable=broad-except
            ck.add("xcp-client", "run", False, f"{type(err).__name__}: {err}")
    passed = all(c["pass"] for c in ck.items)
    (out / "results.json").write_text(json.dumps({"example": name, "pass": passed, "checks": ck.items},
                                                 indent=1) + "\n")
    print(f"{name}: {'PASS' if passed else 'FAIL'} ({sum(c['pass'] for c in ck.items)}/{len(ck.items)})")
    return 0 if passed else 1


if __name__ == "__main__":
    sys.exit(main())
