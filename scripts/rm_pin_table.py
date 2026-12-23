#!/usr/bin/env python3
# Purpose: Turn the MPC5744P reference manual pin-mux table into a JSON pin database.
# Rationale: Pin routing, the External Interrupt pad list, the pin interlock and the pre-codegen
#   validation all need the same pad/function data; generating it from the RM text avoids a
#   hand-typed copy that can drift.
# Assumptions: Input is `pdftotext -layout` output of MPC5744PRM Rev 6.1. The first pin table
#   (attachment "MPC5744P_IO_Signal_Description_and_Input_Multiplexing_Tables") starts at the
#   first "A[0]  MSCR[0]" row and ends at the second occurrence of that row.
# Constraints: Only rows with a 4-bit source code are kept; continuation text is dropped.
# Reference: Req: HW-03-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
# Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
# Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
# Reference: Req: HW-01-5, plans/20261223_003204_hal-peripheral-audit-fixes.md
"""Usage: pdftotext -layout MPC5744PRM_Rev6.1.pdf rm.txt
       python3 scripts/rm_pin_table.py rm.txt devkit_MPC5744P_tlc/shared/blocks/pins.json"""
import json
import re
import sys

PAD = re.compile(r"^\s*([A-J])\[(\d+)\]\d?\s+MSCR\[(\d+)\]\s+(\d{1,4})\S*\s+(\S+)\s+(\S+)(.*)$")
SSS = re.compile(r"^\s+(\d{4})\s+(\S+)\s+(\S+)\s")
IMCR = re.compile(r"^\s+IMCR\[(\d+)\]\s+(\d{4})\s+(\S+)\s+(\S+)\s")
FOOTNOTE = re.compile(r"(\])\d+$")


def clean(sig):
    """Drop a trailing footnote digit, e.g. GPI[149]4 -> GPI[149]."""
    return FOOTNOTE.sub(r"\1", sig)


def lqfp_pin(rest):
    """The 144 LQFP pin number is the first plain integer after the direction column."""
    m = re.search(r"\b(I/O|I|O)\s+(\d{1,3})\s+[A-Z]\d{1,2}\s*$", rest)
    return int(m.group(2)) if m else None


def parse(lines):
    pads = []
    cur = None
    seen_a0 = 0
    for line in lines:
        m = PAD.match(line)
        if m:
            if m.group(1) == "A" and m.group(2) == "0":
                seen_a0 += 1
                if seen_a0 > 1:
                    break
            cur = {
                "name": f"P{m.group(1)}{m.group(2)}",
                "mscr": int(m.group(3)),
                "lqfp144": lqfp_pin(m.group(7)),
                "out": [{"sss": int(m.group(4), 2), "signal": clean(m.group(5)), "module": m.group(6)}],
                "in": [],
            }
            pads.append(cur)
            continue
        if cur is None:
            continue
        m = IMCR.match(line)
        if m:
            cur["in"].append({"imcr": int(m.group(1)), "sss": int(m.group(2), 2),
                              "signal": clean(m.group(3)), "module": m.group(4)})
            continue
        m = SSS.match(line)
        if m:
            cur["out"].append({"sss": int(m.group(1), 2), "signal": clean(m.group(2)), "module": m.group(3)})
    return pads


ADC_ROW = re.compile(r"^\s+ADC([0-3])\s+(\d+)\s*(EXT|INT)?\s*(.*)$")


def parse_adc(lines):
    """RM Table 35-1 (ADC pin muxing): every usable (ADC, channel) with its pad or internal source.

    A row without EXT/INT is the second ADC of a shared pad and inherits the row above.
    Reserved and factory-test channels are dropped. lqfp144 is False for BGA-only pads.
    """
    start = next(i for i, l in enumerate(lines) if "Table 35-1. ADC pin muxing" in l)
    out = []
    prev = None
    for line in lines[start:]:
        if re.match(r"^35\.3", line):
            break
        m = ADC_ROW.match(line)
        if not m:
            continue
        adc, ch, kind, rest = int(m.group(1)), int(m.group(2)), m.group(3), m.group(4)
        if kind is None:
            if prev is not None and prev["pad"] is not None:
                out.append(dict(prev, adc=adc, channel=ch))
            continue
        prev = None
        if re.search(r"reserved", rest, re.I):
            continue
        pad = re.search(r"PAD\[(\d+)\]", rest)
        entry = {"adc": adc, "channel": ch, "kind": kind.lower(),
                 "pad": int(pad.group(1)) if pad else None,
                 "source": re.split(r"\s{2,}", rest.strip())[0],
                 "lqfp144": ("144LQFP" in rest) if pad else True}
        out.append(entry)
        prev = entry
    return out


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    with open(sys.argv[1], encoding="utf-8", errors="replace") as f:
        lines = f.readlines()
    pads = parse(lines)
    adc = parse_adc(lines)
    if len(pads) < 129:
        sys.exit(f"only {len(pads)} pads parsed; check the RM text")
    doc = {"source": "MPC5744PRM Rev 6.1, IO signal description and input multiplexing table",
           "generator": "scripts/rm_pin_table.py", "pads": pads, "adc": adc}
    with open(sys.argv[2], "w", encoding="utf-8") as f:
        json.dump(doc, f, indent=1)
        f.write("\n")
    print(f"{len(pads)} pads, {sum(len(p['in']) for p in pads)} input routes, {len(adc)} ADC channels")


if __name__ == "__main__":
    main()
