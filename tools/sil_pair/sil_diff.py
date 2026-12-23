#!/usr/bin/env python3
"""Compare two full SIL traces: a vendor C ELF and its Path B model ELF.

Reference: plans/20261223_025308_vendor-example-coder-remakes.md, TODO 3.

Both inputs are records of ``sil_survey.py --full``. They pass when, for every
compared net, the two edge lists have the same values in the same order and
each pair of edges is at most ``--tol-ms`` apart; the CAN frames the firmware
sent match the same way on (id, data); and the UART byte streams are equal.

Usage::

    sil_diff.py VENDOR.json MODEL.json [--tol-ms 1] [--ignore NET ...]
        [--only NET ...] [--out VERDICT.json]

Exit status: 0 pass, 1 mismatch, 2 bad input.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any

# Edge causes of the e200 SIL board (hw/misc/e200_board.c cause_names): reset, mcu (a pad the
# firmware drives), harness (the stimulus drove the net), part (a board part reacted, e.g. a switch
# or an LED behind a pad), fault and config. Only harness edges are the stimulus itself; part and
# reset edges stay in, since both ELFs get the same stimulus and must react the same way.
STIMULUS_CAUSES = {"harness"}


BURST_MS = 0.5   # CAN frames closer than this to the first of a burst are arbitrated together

def load(path: Path) -> dict[str, Any]:
    """Read a ``sil_survey.py --full`` record, failing on anything else."""
    rec = json.loads(path.read_text())
    if "trace" not in rec:
        raise ValueError(f"{path}: no 'trace' section; run sil_survey.py with --full")
    if rec.get("error"):
        raise ValueError(f"{path}: run failed: {rec['error']}")
    # A run whose program counter ends outside every symbol of the image (sil_survey prints the raw
    # address then) crashed or ran away; two such runs would "match" on stimulus edges alone.
    if re.fullmatch(r"0x[0-9a-fA-F]+", str(rec.get("nip_sym", ""))):
        raise ValueError(f"{path}: firmware ended outside the image at {rec['nip_sym']}; "
                         "the run is not comparable")
    return rec


def edges(rec: dict[str, Any]) -> dict[str, list[tuple[float, Any]]]:
    """Firmware-caused edges per net, as (t_ms, value)."""
    out: dict[str, list[tuple[float, Any]]] = {}
    for net, evs in rec["trace"]["edges"].items():
        out[net] = [(t, v) for t, v, cause in evs if cause not in STIMULUS_CAUSES]
    return out


def match_seq(name: str, a: list[tuple[float, Any]], b: list[tuple[float, Any]],
              tol: float) -> list[str]:
    """Compare two timed sequences event by event; return the mismatches."""
    errs: list[str] = []
    if len(a) != len(b):
        errs.append(f"{name}: {len(a)} events vendor, {len(b)} model")
    for i, ((ta, va), (tb, vb)) in enumerate(zip(a, b)):
        if va != vb:
            errs.append(f"{name}[{i}]: value {va!r} vendor, {vb!r} model at {ta:.3f}/{tb:.3f} ms")
            break
        if abs(ta - tb) > tol:
            errs.append(f"{name}[{i}]: {ta:.3f} ms vendor, {tb:.3f} ms model (tol {tol} ms)")
            break
    return errs


# Purpose: Decide whether a vendor C ELF and its Path B model ELF behave the same under SIL.
# Rationale: Event-for-event matching with a time tolerance absorbs step jitter but not missing or extra edges.
# Assumptions: Both records come from sil_survey.py --full with the same stimulus and run length.
# Constraints: UART output is compared as bytes only; the file chardev carries no timestamps.
# Reference: plans/20261223_025308_vendor-example-coder-remakes.md
def settle(evs: list[tuple[float, Any]], settle_ms: float) -> list[tuple[float, Any]]:
    """Drop the edges before settle_ms. A different settled level still shows: the first later
    edge then has the other value."""
    return [e for e in evs if e[0] >= settle_ms]


def compare(ven: dict[str, Any], mod: dict[str, Any], tol: float,
            only: set[str], ignore: set[str], settle_ms: float = 0.0) -> dict[str, Any]:
    """Build the verdict of one pair. With settle_ms, start-up edges before it (pins written in a
    different order during initialization) are not compared."""
    ev, em = edges(ven), edges(mod)
    if settle_ms > 0:
        ev = {k: settle(v, settle_ms) for k, v in ev.items()}
        em = {k: settle(v, settle_ms) for k, v in em.items()}
    nets = sorted((set(ev) | set(em)) - ignore)
    if only:
        nets = [n for n in nets if n in only]
    errs: list[str] = []
    for net in nets:
        errs += match_seq(f"net {net}", ev.get(net, []), em.get(net, []), tol)

    # Purpose: Compare CAN frames in bus order.
    # Rationale: Frames queued within one burst go out in identifier order on a real bus
    #   (arbitration); QEMU sends them in write order, which only reflects task scheduling.
    #   Each burst, frames less than BURST_MS after its first, is put in identifier order.
    # Reference: plans/20261223_025308_vendor-example-coder-remakes.md
    def can_seq(rec: dict[str, Any]) -> list[tuple[float, Any]]:
        frames = [(f["t_ms"], (f["id"], f["data"])) for f in rec["trace"]["can"]
                  if f["dir"] == "rx"]
        out: list[tuple[float, Any]] = []
        start = 0
        for i in range(1, len(frames) + 1):
            if i == len(frames) or frames[i][0] - frames[start][0] >= BURST_MS:
                out += sorted(frames[start:i], key=lambda f: int(f[1][0], 16))
                start = i
        return out
    errs += match_seq("CAN", can_seq(ven), can_seq(mod), tol)

    for port in ("serial0", "serial1"):
        a, b = ven["trace"][port], mod["trace"][port]
        if a != b:
            n = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
            errs.append(f"{port}: streams differ from byte {n // 2} "
                        f"({len(a) // 2} vendor, {len(b) // 2} model bytes)")
    return {"pass": not errs, "tol_ms": tol, "settle_ms": settle_ms, "nets": nets, "mismatches": errs,
            "vendor": ven["elf"], "model": mod["elf"]}


def main() -> int:
    """Command line entry."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("vendor", type=Path)
    ap.add_argument("model", type=Path)
    ap.add_argument("--tol-ms", type=float, default=1.0)
    ap.add_argument("--only", nargs="*", default=[])
    ap.add_argument("--ignore", nargs="*", default=[])
    ap.add_argument("--settle-ms", type=float, default=0.0)
    ap.add_argument("--out", type=Path)
    args = ap.parse_args()
    try:
        verdict = compare(load(args.vendor), load(args.model), args.tol_ms,
                          set(args.only), set(args.ignore), args.settle_ms)
    except (OSError, ValueError, KeyError) as err:
        print(f"sil_diff: {err}", file=sys.stderr)
        return 2
    if args.out:
        args.out.write_text(json.dumps(verdict, indent=1))
    print("PASS" if verdict["pass"] else "FAIL")
    for line in verdict["mismatches"]:
        print("  " + line)
    return 0 if verdict["pass"] else 1


if __name__ == "__main__":
    sys.exit(main())
