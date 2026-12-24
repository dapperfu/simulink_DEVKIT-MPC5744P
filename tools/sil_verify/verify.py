#!/usr/bin/env python3
"""Verify one vendor example against its Path B model ELF from the example's verify.json.

Reference: plans/20261223_141016_vendor-example-full-verification-reports.md

Usage::

    verify.py examples/vendor/basics/Heartbeat_coder/verify.json --out-dir build/verify/Heartbeat

Each ELF runs twice through session.Session:

* timing run: the spec's stimulus steps (SIL drives, analog levels, cansend frames, including
  edge-case frames the firmware must ignore) with no debugger attached. Firmware edges on the
  listed nets and the CAN frames the firmware sends must match between vendor and model, event
  for event within tol_ms. Frame counts and period jitter per identifier are reported only.
* probe run: the spec's probes, each a list of ops (drive, sample, lldb, cansend, can_expect, uart_expect, wait). Every op
  with an expectation must hold on both ELFs; a probe marked "same" also needs equal captured values
  from vendor and model. A probe edits a value one way (SIL or the debugger) and verifies it the
  other way.

The out dir receives vendor/ and model/ artifacts (candump.log, qemu.log, serial*.bin, the full
trace) and results.json, which report.py renders. Exit status: 0 every check passes, 1 a check
fails, 2 the spec or a run failed.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import statistics
import sys
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / "sil_pair"))
from session import Session  # noqa: E402  pylint: disable=wrong-import-position
import sil_diff  # noqa: E402  pylint: disable=wrong-import-position

VENDOR_ROOT = Path(os.environ.get("DK_VENDOR_EXAMPLES", "/projects/DEVKIT-MPC5744P-Examples"))


def elf_path(text: str) -> Path:
    """Resolve an ELF path from the spec: $VENDOR/... or relative to this repository."""
    if text.startswith("$VENDOR/"):
        return VENDOR_ROOT / text[len("$VENDOR/"):]
    return ROOT / text


def run_steps(s: Session, steps: list[dict[str, Any]], ms: float) -> None:
    """Apply timed stimulus steps, then run to ms."""
    for st in sorted(steps, key=lambda x: x["t_ms"]):
        s.step_to(st["t_ms"])
        if "drive" in st:
            s.drive(st["drive"], st.get("value"), st.get("mv"))
        elif "can" in st:
            s.cansend(int(st["can"]["id"], 16), st["can"]["data"], st["can"].get("ext", False))
    s.step_to(ms)


def firmware_frames(s: Session) -> list[dict[str, Any]]:
    """CAN frames on the bus that the stimulus did not send."""
    sent = [(e["id"], e["data"].lower()) for e in s.log if e["kind"] == "cansend"]
    out = []
    for f in s.frames:
        key = (f["id"], f["data"])
        if key in sent:
            sent.remove(key)
            continue
        out.append(f)
    return out


def can_stats(frames: list[dict[str, Any]]) -> dict[str, Any]:
    """Count, mean period and period jitter per identifier (reported, not judged)."""
    per: dict[str, list[float]] = {}
    for f in frames:
        per.setdefault(f"0x{f['id']:x}", []).append(f["t_ms"])
    out = {}
    for k, ts in sorted(per.items()):
        d = [b - a for a, b in zip(ts, ts[1:])]
        out[k] = {"count": len(ts),
                  "period_ms": round(statistics.mean(d), 3) if d else None,
                  "jitter_ms": round(max(d) - min(d), 3) if len(d) > 1 else None}
    return out


# Purpose: Record one ELF under the timing stimulus with no debugger attached.
# Rationale: A gdbstub resume releases QEMU lockstep, so edge and frame times are only comparable
#   from runs without probes; probes get their own run.
# Assumptions: The stimulus steps are the same for vendor and model.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
def timing_run(elf: Path, out: Path, spec: dict[str, Any]) -> dict[str, Any]:
    """Record one ELF's edges and CAN frames under the timing stimulus."""
    t = spec["timing"]
    with Session(elf, out, can_if="" if not spec.get("can") else os.environ.get("DK_CAN_IF", "vcan7")) as s:
        run_steps(s, t.get("steps", []), t["ms"])
        rec = {"elf": str(elf), "edges": dict(s.edges), "frames": firmware_frames(s), "log": s.log}
    if spec.get("can"):
        rec["can_stats"] = can_stats(rec["frames"])
    (out / "timing.json").write_text(json.dumps(rec, indent=1))
    return rec


# Purpose: Reduce a PWM net to its duty envelope: the fraction of each window the pin is active.
# Rationale: Two PWM drivers can place the pulse anywhere in the carrier period and start a few
#   milliseconds apart, so their edges never pair up; what the eye sees is the windowed duty.
# Constraints: The level before the first firmware edge is taken as inactive.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
def duty_envelope(edges: list[tuple[float, Any]], active: str, window_ms: float,
                  ms: float) -> list[float]:
    """Active fraction of each window_ms window from 0 to ms."""
    n = int(ms // window_ms)
    on = [0.0] * n
    level, since = False, 0.0
    for t, v in list(edges) + [(ms, None)]:
        t = min(t, ms)
        if level:
            a = since
            while a < t:
                i = int(a // window_ms)
                if i >= n:
                    break
                b = min(t, (i + 1) * window_ms)
                on[i] += b - a
                a = b
        if v is not None:
            level, since = (v == active), t
    return [x / window_ms for x in on]


def compare_envelope(ven: dict[str, Any], mod: dict[str, Any], env: dict[str, Any],
                     ms: float) -> dict[str, Any]:
    """Duty envelopes of one net agree within tol_duty after the best lag up to lag_ms."""
    net, w = env["net"], env.get("window_ms", 5.0)
    tol, lag_ms, start = env.get("tol_duty", 0.05), env.get("lag_ms", 0.0), env.get("settle_ms", 0.0)

    def curve(rec: dict[str, Any]) -> list[float]:
        e = [(x[0], x[1]) for x in rec["edges"].get(net, []) if x[2] not in sil_diff.STIMULUS_CAUSES]
        return duty_envelope(e, env.get("active", "high"), w, ms)
    a, b = curve(ven), curve(mod)
    first, max_lag = int(start // w), int(lag_ms // w)
    best = (float("inf"), 0)
    for k in range(-max_lag, max_lag + 1):
        idx = [i for i in range(first, len(a)) if 0 <= i + k < len(b)]
        if idx:
            best = min(best, (max(abs(a[i] - b[i + k]) for i in idx), k))
    diff, k = best
    errs = [] if diff <= tol else [f"net {net}: duty envelopes differ by {diff:.3f} (tol {tol}) "
                                   f"at the best lag {k * w:+.1f} ms"]
    if max(a, default=0) < tol or max(b, default=0) < tol:
        errs.append(f"net {net}: no duty (peak {max(a, default=0):.3f} vendor, {max(b, default=0):.3f} model)")
    pts = lambda c: [[round(i * w, 3), round(x, 4)] for i, x in enumerate(c)]
    return {"id": f"envelope:{net}",
            "what": f"Duty envelope of {net} in {w} ms windows matches within {tol} after a lag of at most {lag_ms} ms",
            "method": "SIL", "pass": not errs,
            "detail": errs or [f"net {net}: largest duty difference {diff:.3f} at lag {k * w:+.1f} ms (model behind vendor)"],
            "evidence": {"vendor": pts(a), "model": pts(b), "lag_ms": k * w, "max_diff": diff}}


def compare_timing(ven: dict[str, Any], mod: dict[str, Any], t: dict[str, Any]) -> list[dict[str, Any]]:
    """One check per listed net, and one for the CAN frames (identifier, length, data, order)."""
    checks = []
    tol, settle = t.get("tol_ms", 1.0), t.get("settle_ms", 0.0)
    for net in t["nets"]:
        def fw(rec: dict[str, Any], n: str = net) -> list[tuple[float, Any]]:
            return sil_diff.settle([(x[0], x[1]) for x in rec["edges"].get(n, [])
                                    if x[2] not in sil_diff.STIMULUS_CAUSES], settle)
        a, b = fw(ven), fw(mod)
        errs = sil_diff.match_seq(f"net {net}", a, b, tol)
        if not a and not b:
            # a net set once during start-up: its settled level must match and must have been set
            lv = [x[1] for x in ven["edges"].get(net, [])]
            lm = [x[1] for x in mod["edges"].get(net, [])]
            if not lv or not lm:
                errs.append(f"net {net}: never driven ({len(lv)} vendor, {len(lm)} model edges)")
            elif lv[-1] != lm[-1]:
                errs.append(f"net {net}: settles {lv[-1]!r} vendor, {lm[-1]!r} model")
            a = [(x[0], x[1]) for x in ven["edges"].get(net, [])]
            b = [(x[0], x[1]) for x in mod["edges"].get(net, [])]
        checks.append({"id": f"edges:{net}", "what": f"Firmware edges on {net} match within {tol} ms",
                       "method": "SIL", "pass": not errs, "detail": errs,
                       "evidence": {"vendor": a, "model": b, "counts": [len(a), len(b)]}})
    for env in t.get("envelopes", []):
        checks.append(compare_envelope(ven, mod, env, t["ms"]))
    if t.get("can_compare", False):
        # Purpose: Compare the frames of each identifier in order, with times within tolerance.
        # Rationale: Rates the model runs in separate tasks may leave a burst up to a step apart, which
        #   swaps identifiers between bursts on the bus while every message keeps its values, length
        #   and period; per identifier order is what a receiver of each message sees.
        def seq(rec: dict[str, Any]) -> dict[int, list[tuple[float, Any]]]:
            out: dict[int, list[tuple[float, Any]]] = {}
            for f in rec["frames"]:
                if f["t_ms"] >= settle:
                    out.setdefault(f["id"], []).append((f["t_ms"], (hex(f["id"]), f["dlc"], f["data"])))
            return out
        sa, sb = seq(ven), seq(mod)
        errs = []
        for cid in sorted(set(sa) | set(sb)):
            errs += sil_diff.match_seq(f"CAN 0x{cid:x}", sa.get(cid, []), sb.get(cid, []), tol)
        a = sorted(x for v in sa.values() for x in v)
        b = sorted(x for v in sb.values() for x in v)
        checks.append({"id": "can:frames", "what": "Firmware CAN frames match per identifier: length, data, order and time",
                       "method": "candump", "pass": not errs and bool(a), "detail": errs or ([] if a else ["no frames"]),
                       "evidence": {"vendor": a[:12], "model": b[:12], "counts": [len(a), len(b)]}})
    return checks


def pick(op: dict[str, Any], side: str) -> dict[str, Any]:
    """An op with its vendor or model override applied."""
    merged = {k: v for k, v in op.items() if k not in ("vendor", "model")}
    merged.update(op.get(side, {}))
    return merged


# Purpose: Do one XCP op through the session's pyxcp master (xcp_link.XcpLink).
# Rationale: XCP enabled examples need measurement data captured and compared (plan decision 6)
#   and calibration with traceability (decision 7); names are the A2L's.
# Assumptions: xcp_connect comes first in the probe run; a2l paths use the same forms as ELFs.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
def xcp_op(s: Session, op: dict[str, Any]) -> tuple[bool, Any, str]:
    """Do one xcp_connect, xcp_upload, xcp_download or xcp_daq op."""
    from xcp_link import XcpLink  # pylint: disable=import-outside-toplevel
    kind = op["op"]
    if kind == "xcp_connect":
        s.xcp = XcpLink(s, elf_path(op["a2l"]), int(op["cro"], 16), int(op["dto"], 16))
        info = s.xcp.connect(op.get("daq", []), op.get("event", 0))
        return True, None, f"CONNECT {info}, DAQ list {op.get('daq', [])} on event {op.get('event', 0)}"
    if kind == "xcp_upload":
        val = s.xcp.upload(op["name"])
        ok = "expect" not in op or val == op["expect"]
        return ok, val, f"SHORT_UPLOAD {op['name']} = {val}"
    if kind == "xcp_download":
        s.can_cursor = len(s.frames)  # as for a debugger write: later checks look after it
        s.xcp.download(op["name"], op["value"])
        return True, None, f"DOWNLOAD {op['name']} = {op['value']}"
    if kind == "xcp_daq":
        samples = s.xcp.daq(op["ms"], op.get("drives"))
        changes = [[smp["t_ms"], k, smp[k]] for prev, smp in zip(samples, samples[1:])
                   for k in sorted(smp) if k != "t_ms" and smp[k] != prev[k]]
        ok = bool(samples)
        for name, want in op.get("expect_changes", {}).items():
            n = sum(1 for c in changes if c[1] == name)
            ok = ok and n == want
        val = {"daq": True, "start": samples[0]["t_ms"] if samples else 0,
               "end": samples[-1]["t_ms"] if samples else 0, "changes": changes}
        return ok, val, json.dumps({"samples": samples})
    raise ValueError(f"unknown op {kind!r}")


# Purpose: Do one probe op: a SIL drive or sample, debugger commands, a cansend or a CAN expectation.
# Rationale: Each probe edits a value one way and verifies it another way, so every op records its
#   evidence for the report.
# Constraints: Frames already queued before a debugger write may carry the old value; can_expect
#   with search allows max_stale of them and records them.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
def run_op(s: Session, op: dict[str, Any]) -> tuple[bool, Any, str]:
    """Do one op; return (expectation held, captured value, evidence text)."""
    kind = op["op"]
    if kind == "wait":
        s.step_to(s.now_ms + op["ms"])
        return True, None, f"ran to {s.now_ms:.1f} ms"
    if kind == "until":
        # an absolute machine time, so both ELFs meet the next op at the same instant
        late = s.now_ms > op["t_ms"]
        s.step_to(max(s.now_ms, op["t_ms"]))
        return not late, None, f"ran to {s.now_ms:.1f} ms" + (f" (already past {op['t_ms']} ms)" if late else "")
    if kind == "drive":
        s.drive(op["id"], op.get("value"), op.get("mv"))
        return True, None, f"drive {op['id']} = {op.get('value', op.get('mv'))}"
    if kind == "cansend":
        s.cansend(int(op["can_id"], 16), op["data"], op.get("ext", False))
        return True, None, f"cansend {op['can_id']}#{op['data']}"
    if kind.startswith("xcp_"):
        return xcp_op(s, op)
    if kind == "sil_count":
        s.step_to(s.now_ms + 1)  # let a debugger go first: the window starts where the machine runs
        t0 = s.now_ms
        s.step_to(t0 + op["ms"])
        n = sum(1 for e in s.edges.get(op["id"], []) if t0 <= e[0] < s.now_ms and e[2] == "mcu")
        lo, hi = op.get("expect", [0, 10**9])
        return lo <= n <= hi, n, f"{n} firmware edges on {op['id']} from {t0:.1f} to {s.now_ms:.1f} ms"
    if kind == "can_expect":
        start, want = getattr(s, "can_cursor", len(s.frames)), int(op["can_id"], 16)
        pattern = op.get("regex", re.escape(op["data"].lower()) if "data" in op else None)
        if s.dbg is not None:
            s.step_to(s.now_ms + 1)  # detach first: the window starts where the machine resumes
        end = s.now_ms + op.get("within_ms", 50)
        while s.now_ms <= end:
            hit = [f for f in s.frames[start:] if f["id"] == want]
            if op.get("search") and pattern:
                # frames already queued before a debugger write may still carry the old value
                skipped = [f["data"] for f in hit if not re.fullmatch(pattern, f["data"])]
                hit = [f for f in hit if re.fullmatch(pattern, f["data"])]
                if hit:
                    s.can_cursor = s.frames.index(hit[0]) + 1
                    return True, hit[0]["data"], (f"0x{want:x} {hit[0]['data']} at {hit[0]['t_ms']:.1f} ms"
                                                  f" after {len(skipped)} queued frame(s) {skipped}")
                if len(skipped) > op.get("max_stale", 1):
                    return False, None, f"0x{want:x} frames {skipped} never matched {pattern}"
            elif hit:
                s.can_cursor = s.frames.index(hit[0]) + 1
                val = hit[0]["data"]
                ok = pattern is None or re.fullmatch(pattern, val) is not None
                return ok, val, f"first 0x{want:x} frame at {hit[0]['t_ms']:.1f} ms: {val}"
            s.step_to(s.now_ms + 1)
        return False, None, f"no 0x{want:x} frame within {op.get('within_ms', 50)} ms"
    if kind == "uart_expect":
        return uart_expect(s, op)
    if kind == "sample":
        r = s.sample(op["id"])
        val = r.get("value")
        prev = [e["value"] for e in s.log[:-1] if e["kind"] == "sample" and e["id"] == op["id"]]
        ok = "expect" not in op or val == op["expect"]
        if op.get("expect_change"):
            ok = ok and bool(prev) and val != prev[-1]
        return ok, val, f"sample {op['id']} = {val} (uv {r.get('uv')})"
    if kind == "lldb":
        s.can_cursor = len(s.frames)
        text = s.lldb(op["commands"])
        ok, val = True, None
        for pat in op.get("expect", []):
            if not re.search(pat, text):
                ok = False
        if "capture_all" in op:
            val = re.findall(op["capture_all"], text)
            ok = ok and bool(val)
        if "capture" in op:
            m = re.search(op["capture"], text)
            val = m.group(1) if m else None
            ok = ok and m is not None
        return ok, val, text
    raise ValueError(f"unknown op {kind!r}")


# Purpose: Check text the firmware writes on a UART, as QEMU logs it to serial<n>.bin.
# Rationale: The text is the firmware's own output, a second way to read a value next to CAN, XCP
#   and the debugger; the search starts after the text a previous uart_expect matched.
# Constraints: QEMU writes the file as the guest transmits, so the run is stepped until the
#   pattern shows up or within_ms of machine time pass.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
def uart_expect(s: Session, op: dict[str, Any]) -> tuple[bool, Any, str]:
    """Step until regex matches the new UART text; return (matched, match, evidence)."""
    path = s.out / f"{op.get('serial', 'serial1')}.bin"
    cursors = s.__dict__.setdefault("uart_cursor", {})
    start = cursors.get(path.name, 0)
    end = s.now_ms + op.get("within_ms", 1000)
    while True:
        text = path.read_bytes()[start:].decode("latin-1")
        m = re.search(op["regex"], text)
        if m:
            cursors[path.name] = start + m.end()
            return True, m.group(op.get("group", 0)), (f"{path.name} at {s.now_ms:.1f} ms: "
                                                       f"{m.group(0)!r}")
        if s.now_ms >= end:
            return False, None, f"{path.name}: no {op['regex']!r} within {op.get('within_ms', 1000)} ms in {text[-200:]!r}"
        s.step_to(s.now_ms + 1)


def probe_run(elf: Path, out: Path, spec: dict[str, Any], side: str) -> list[dict[str, Any]]:
    """Run every probe on one ELF; return per op results."""
    res = []
    with Session(elf, out, can_if="" if not spec.get("can") else os.environ.get("DK_CAN_IF", "vcan7")) as s:
        s.xcp = None
        for p in spec.get("probes", []):
            s.step_to(p.get("t_ms", s.now_ms))
            s.can_cursor = len(s.frames)  # a probe's CAN checks start with its own frames
            ops = []
            for op in p["ops"]:
                o = pick(op, side)
                ok, val, ev = run_op(s, o)
                ops.append({"op": o, "pass": ok, "value": val, "evidence": ev, "t_ms": s.now_ms})
            res.append({"id": p["id"], "ops": ops})
        if s.xcp is not None:
            s.xcp.close()
    (out / "probes.json").write_text(json.dumps(res, indent=1))
    return res


# Purpose: Compare two DAQ captures in the machine time both cover.
# Rationale: Each side's DAQ list starts when its XCP server has answered the setup commands, which
#   the model does at its 10 ms step; the same behaviour then shows as the same changes at the
#   same machine times, within one DAQ sample, over the common window.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
def daq_match(a: dict[str, Any], b: dict[str, Any], tol: float) -> list[str]:
    """Mismatches of the signal changes of two DAQ captures over their common window."""
    lo, hi = max(a["start"], b["start"]) + tol, min(a["end"], b["end"]) - tol
    if hi - lo < 50:
        return [f"DAQ windows overlap only {hi - lo:.0f} ms ({a['start']}-{a['end']} vendor, "
                f"{b['start']}-{b['end']} model)"]
    errs: list[str] = []
    names = sorted({c[1] for c in a["changes"] + b["changes"]})
    for n in names:
        sa = [(t, v) for t, k, v in a["changes"] if k == n and lo <= t <= hi]
        sb = [(t, v) for t, k, v in b["changes"] if k == n and lo <= t <= hi]
        errs += sil_diff.match_seq(f"DAQ {n} in {lo:.0f}-{hi:.0f} ms", sa, sb, tol)
    return errs


def compare_probes(spec: dict[str, Any], ven: list[dict[str, Any]], mod: list[dict[str, Any]]) -> list[dict[str, Any]]:
    """One check per probe: every expectation on both sides, equal captures when 'same'."""
    checks = []
    for p, a, b in zip(spec.get("probes", []), ven, mod):
        errs = []
        for side, r in (("vendor", a), ("model", b)):
            for o in r["ops"]:
                if not o["pass"]:
                    errs.append(f"{side}: {o['op']['op']} failed: {str(o['evidence'])[-300:]}")
        if p.get("same"):
            def plain(r: dict[str, Any]) -> list[Any]:
                return [o["value"] for o in r["ops"]
                        if o["value"] is not None and not isinstance(o["value"], dict)]
            va, vb = plain(a), plain(b)
            if va != vb:
                errs.append(f"captured values differ: vendor {va}, model {vb}")
            daqs = zip([o for o in a["ops"] if isinstance(o["value"], dict)],
                       [o for o in b["ops"] if isinstance(o["value"], dict)])
            for oa, ob in daqs:
                errs += daq_match(oa["value"], ob["value"], oa["op"].get("tol_ms", 3.0))
        checks.append({"id": f"probe:{p['id']}", "what": p["what"], "method": p.get("method", "SIL+GDB"),
                       "pass": not errs, "detail": errs, "evidence": {"vendor": a["ops"], "model": b["ops"]}})
    return checks


def main() -> int:
    """Command line entry."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("spec", type=Path)
    ap.add_argument("--out-dir", type=Path, required=True)
    args = ap.parse_args()
    try:
        spec = json.loads(args.spec.read_text())
        elfs = {"vendor": elf_path(spec["vendor_elf"]), "model": elf_path(spec["model_elf"])}
        for e in elfs.values():
            if not e.is_file():
                raise FileNotFoundError(f"{e} not found")
        tim = {k: timing_run(e, args.out_dir / k / "timing", spec) for k, e in elfs.items()}
        prb = {k: probe_run(e, args.out_dir / k / "probes", spec, k) for k, e in elfs.items()}
    except (OSError, RuntimeError, ValueError, KeyError) as err:
        print(f"verify: {err}", file=sys.stderr)
        return 2
    checks = compare_timing(tim["vendor"], tim["model"], spec["timing"])
    checks += compare_probes(spec, prb["vendor"], prb["model"])
    result = {"example": spec["example"], "spec": spec, "elfs": {k: str(v) for k, v in elfs.items()},
              "checks": checks, "can_stats": {k: tim[k].get("can_stats") for k in tim},
              "pass": all(c["pass"] for c in checks)}
    (args.out_dir / "results.json").write_text(json.dumps(result, indent=1, default=str))
    for c in checks:
        print(("PASS " if c["pass"] else "FAIL ") + c["id"])
        for line in c["detail"]:
            print("    " + str(line)[:200])
    print("PASS" if result["pass"] else "FAIL")
    return 0 if result["pass"] else 1


if __name__ == "__main__":
    sys.exit(main())
