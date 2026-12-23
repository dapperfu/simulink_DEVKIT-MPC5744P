#!/usr/bin/env python3
# Purpose: Generate the HAL's peripheral pin-route tables (eTimer inputs, DSPI master pins, and
#   later SENT) from the JSON pin database.
# Rationale: Each driver routes its own pins (HW-01-2) from data generated from the RM, the same
#   data the masks and build-time pin checks use.
# Assumptions: pins.json comes from scripts/rm_pin_table.py. Only pads bonded on the 144 LQFP
#   DEVKIT are kept.
# Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
"""Usage: python3 scripts/gen_periph_tables.py PINS_JSON OUT_H [BLOCKS_JSON]

With BLOCKS_JSON, also rewrite its option_sets etimer<m>_ch<c> (the eTimer Config pad dropdowns)."""
import json
import re
import sys

ETM_MODULES = 3
ETM_CHANNELS = 6
ETM_PADS = 4
ETM_IMCR0 = 59      # IMCR[59 + 6*module + channel] selects eTimer_m ETCc input (RM pin table)
NONE = 0xFFFF


def etimer_inputs(pads):
    """[module][channel] -> list of (pad MSCR, IMCR SSS, pad name), 144 LQFP pads only."""
    t = [[[] for _ in range(ETM_CHANNELS)] for _ in range(ETM_MODULES)]
    for p in pads:
        if p["lqfp144"] is None:
            continue
        for r in p["in"]:
            mod = re.fullmatch(r"eTimer_(\d)", r["module"])
            sig = re.fullmatch(r"ETC(\d)", r["signal"])
            if not (mod and sig):
                continue
            m, c = int(mod.group(1)), int(sig.group(1))
            if r["imcr"] != ETM_IMCR0 + 6 * m + c:
                sys.exit(f"{p['name']}: eTimer_{m} ETC{c} on IMCR[{r['imcr']}]")
            t[m][c].append((p["mscr"], r["sss"], p["name"]))
    for m in range(ETM_MODULES):
        for c in range(ETM_CHANNELS):
            t[m][c].sort()
            if len(t[m][c]) > ETM_PADS:
                sys.exit(f"eTimer_{m} ETC{c}: more than {ETM_PADS} pads")
    return t


SPI_MODULES = 4
SPI_CS = 8


def spi_pins(pads):
    """Default DSPI master pins per module: the lowest-MSCR 144 LQFP pad for SCK, SOUT, SIN and
    each CSn. Returns [module] -> dict signal -> (mscr, sss[, imcr])."""
    t = [{} for _ in range(SPI_MODULES)]
    for p in sorted(pads, key=lambda q: q["mscr"]):
        if p["lqfp144"] is None:
            continue
        for o in p["out"]:
            mod = re.fullmatch(r"DSPI(\d)", o["module"])
            if mod and o["signal"] in ("SCK", "SOUT") + tuple(f"CS{i}" for i in range(SPI_CS)):
                t[int(mod.group(1))].setdefault(o["signal"], (p["mscr"], o["sss"], p["name"]))
        for r in p["in"]:
            mod = re.fullmatch(r"DSPI(\d)", r["module"])
            if mod and r["signal"] == "SIN":
                t[int(mod.group(1))].setdefault("SIN", (p["mscr"], r["sss"], p["name"], r["imcr"]))
    for m in range(SPI_MODULES):
        for sig in ("SCK", "SOUT", "SIN", "CS0"):
            if sig not in t[m]:
                sys.exit(f"DSPI{m}: no 144 LQFP pad for {sig}")
    return t


def spi_lines(spi):
    out = [
        "/* DSPI master pins (default: lowest-MSCR 144 LQFP pad of each signal). ncs = chip selects",
        " * that have a pad; cs pads beyond ncs are DK_ROUTE_NONE. */",
        "typedef struct { dk_in_route_t sck; dk_in_route_t sout; dk_in_route_t sin; uint16_t sin_imcr;",
        f"                 uint8_t ncs; dk_in_route_t cs[{SPI_CS}]; }} dk_spi_pins_t;",
        f"static const dk_spi_pins_t k_spi_pins[{SPI_MODULES}] = {{",
    ]
    for m in range(SPI_MODULES):
        t = spi[m]
        ncs = 0
        while f"CS{ncs}" in t:
            ncs += 1
        cs = [f"{{ {t[f'CS{i}'][0]}U, {t[f'CS{i}'][1]}U }}" if i < ncs else f"{{ 0x{NONE:04X}U, 0U }}" for i in range(SPI_CS)]
        names = " ".join(f"{k}={v[2]}" for k, v in sorted(t.items()))
        out.append(f"    /* DSPI{m}: {names} */")
        out.append(f"    {{ {{ {t['SCK'][0]}U, {t['SCK'][1]}U }}, {{ {t['SOUT'][0]}U, {t['SOUT'][1]}U }}, "
                   f"{{ {t['SIN'][0]}U, {t['SIN'][1]}U }}, {t['SIN'][3]}U, {ncs}U, {{ {', '.join(cs)} }} }},")
    out += ["};", ""]
    return out


# Purpose: Write the eTimer Config pad dropdowns (option_sets etimer<m>_ch<c>) into the block spec.
# Rationale: The dropdowns list exactly the pads k_etm_in accepts, from the same data, so a mask can
#   only offer a pad the driver routes (HW-01-7). "Not used" (DK_ROUTE_NONE) leaves the channel off.
# Reference: Req: HW-01-7, plans/20261223_003204_hal-peripheral-audit-fixes.md
def update_spec(path, etm):
    with open(path, encoding="utf-8") as f:
        raw = f.read()
    spec = json.loads(raw)
    sets = spec.setdefault("option_sets", {})
    for m in range(ETM_MODULES):
        for c in range(ETM_CHANNELS):
            sets[f"etimer{m}_ch{c}"] = [{"value": NONE, "label": "Not used"}] + \
                [{"value": mscr, "label": name} for mscr, _, name in etm[m][c]]
    with open(path, "w", encoding="utf-8") as f:
        f.write(json.dumps(spec, indent=2) + ("\n" if raw.endswith("\n") else ""))


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    with open(sys.argv[1], encoding="utf-8") as f:
        pads = json.load(f)["pads"]
    etm = etimer_inputs(pads)
    out = [
        "/* Generated by scripts/gen_periph_tables.py from blocks/pins.json. Do not edit. */",
        "/* Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md */",
        "#ifndef DK_PERIPH_GEN_H",
        "#define DK_PERIPH_GEN_H",
        "",
        "#include <stdint.h>",
        "",
        "typedef struct { uint16_t pad; uint8_t sss; } dk_in_route_t;",
        "",
        f"#define DK_ETM_IMCR0   {ETM_IMCR0}U",
        f"#define DK_ETM_PADS    {ETM_PADS}U",
        f"#define DK_ROUTE_NONE  0x{NONE:04X}U",
        "",
        "/* eTimer_m channel c input: the 144 LQFP pads that can drive it and the IMCR source select. */",
        f"static const dk_in_route_t k_etm_in[{ETM_MODULES}][{ETM_CHANNELS}][{ETM_PADS}] = {{",
    ]
    for m in range(ETM_MODULES):
        out.append("    {")
        for c in range(ETM_CHANNELS):
            cells = [f"{{ {mscr}U, {sss}U }}" for mscr, sss, _ in etm[m][c]]
            cells += [f"{{ 0x{NONE:04X}U, 0U }}"] * (ETM_PADS - len(cells))
            names = " ".join(n for _, _, n in etm[m][c]) or "none on 144 LQFP"
            out.append(f"        {{ {', '.join(cells)} }},   /* eTimer_{m} ETC{c}: {names} */")
        out.append("    },")
    out += ["};", ""]
    out += spi_lines(spi_pins(pads))
    out += ["#endif /* DK_PERIPH_GEN_H */", ""]
    with open(sys.argv[2], "w", encoding="utf-8") as f:
        f.write("\n".join(out))
    if len(sys.argv) == 4:
        update_spec(sys.argv[3], etm)


if __name__ == "__main__":
    main()
