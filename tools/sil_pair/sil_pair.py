#!/usr/bin/env python3
"""Run a vendor C ELF and its Path B model ELF under the same SIL stimulus and compare them.

Reference: plans/20261223_025308_vendor-example-coder-remakes.md, TODO 3.

Each ELF runs once through the vendor repository's ``tests/sil_survey.py --full`` on the e200
QEMU ``devkit-mpc5744p`` machine, one after the other (both use the same SocketCAN interface),
with the same stimulus and run length. ``sil_diff.py`` then decides the pair.

Usage::

    sil_pair.py --vendor VENDOR.elf --model MODEL.elf --out-dir DIR [--ms 3000]
        [--stimulus FILE] [--tol-ms 1] [--settle-ms 0] [--only NET ...] [--ignore NET ...] [--can-if vcan0]

Tools are found from the environment, else the defaults of this workstation:
``DK_VENDOR_EXAMPLES`` (vendor repository), ``DK_QEMU`` (qemu-system-ppc), ``DK_QEMU_SRC``
(QEMU source tree with scripts/e200_sil.py and the board net map) and ``DK_NM`` (an nm that reads
PowerPC ELF). DIR receives vendor.json, model.json and verdict.json.

Exit status: 0 pass, 1 mismatch, 2 a run or the input failed.
"""

from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import sil_diff  # noqa: E402  pylint: disable=wrong-import-position

DEFAULTS = {
    "DK_VENDOR_EXAMPLES": "/projects/DEVKIT-MPC5744P-Examples",
    "DK_QEMU": "/opt/e200-toolchain/bin/qemu-system-ppc",
    "DK_QEMU_SRC": "/projects/qemu/qemu-powerpc-e200-eabi",
    "DK_NM": "/opt/e200-toolchain/bin/powerpc-unknown-eabi-llvm-nm",
}


def tool(name: str) -> Path:
    """The path of a tool from the environment or its default; fail if it is missing."""
    p = Path(os.environ.get(name, DEFAULTS[name]))
    if not p.exists():
        raise FileNotFoundError(f"{name}: {p} not found (set {name})")
    return p


# Purpose: Record one ELF's SIL trace with the vendor survey runner.
# Rationale: The vendor SIL.md reports come from sil_survey.py, so the model is recorded by the
#   same code with the same machine options; a pair can only differ by firmware behaviour.
# Assumptions: The SocketCAN interface exists and is up; nothing else uses it during the run.
# Reference: plans/20261223_025308_vendor-example-coder-remakes.md
def survey(elf: Path, out: Path, args: argparse.Namespace) -> None:
    """Run sil_survey.py --full for one ELF, writing its record to out."""
    cmd = [sys.executable, "-I", str(tool("DK_VENDOR_EXAMPLES") / "tests" / "sil_survey.py"),
           "--qemu", str(tool("DK_QEMU")), "--qemu-src", str(tool("DK_QEMU_SRC")),
           "--nm", str(tool("DK_NM")), "--elf", str(elf), "--ms", str(args.ms),
           "--can-if", args.can_if, "--full", "--out", str(out)]
    if args.stimulus:
        cmd += ["--stimulus", str(args.stimulus)]
    done = subprocess.run(cmd, capture_output=True, text=True, check=False)
    if done.returncode != 0 or not out.exists():
        raise RuntimeError(f"sil_survey failed for {elf} ({done.returncode}): {done.stderr[-800:]}")


def main() -> int:
    """Command line entry."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--vendor", type=Path, required=True)
    ap.add_argument("--model", type=Path, required=True)
    ap.add_argument("--out-dir", type=Path, required=True)
    ap.add_argument("--ms", type=int, default=3000)
    ap.add_argument("--stimulus", type=Path, default=HERE / "stimulus_default.json")
    ap.add_argument("--tol-ms", type=float, default=1.0)
    ap.add_argument("--settle-ms", type=float, default=0.0,
                    help="collapse start-up edges before this time to their settled level")
    ap.add_argument("--only", nargs="*", default=[])
    ap.add_argument("--ignore", nargs="*", default=[])
    ap.add_argument("--can-if", default="vcan0")
    args = ap.parse_args()
    args.out_dir.mkdir(parents=True, exist_ok=True)
    ven, mod = args.out_dir / "vendor.json", args.out_dir / "model.json"
    try:
        for elf in (args.vendor, args.model):
            if not elf.is_file():
                raise FileNotFoundError(f"{elf} not found")
        survey(args.vendor, ven, args)
        survey(args.model, mod, args)
        verdict = sil_diff.compare(sil_diff.load(ven), sil_diff.load(mod), args.tol_ms,
                                   set(args.only), set(args.ignore), args.settle_ms)
    except (OSError, RuntimeError, ValueError, KeyError) as err:
        print(f"sil_pair: {err}", file=sys.stderr)
        return 2
    verdict.update({"ms": args.ms, "stimulus": str(args.stimulus)})
    (args.out_dir / "verdict.json").write_text(json.dumps(verdict, indent=1))
    print("PASS" if verdict["pass"] else "FAIL")
    for line in verdict["mismatches"]:
        print("  " + line)
    return 0 if verdict["pass"] else 1


if __name__ == "__main__":
    sys.exit(main())
