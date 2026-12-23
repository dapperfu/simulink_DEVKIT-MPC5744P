#!/usr/bin/env python3
# Purpose: Generate the HAL's peripheral pin-route tables (eTimer inputs, DSPI master pins, FlexCAN
#   LINFlexD TX/RX and SENT inputs) from the JSON pin database, plus the block spec's pad option
#   sets (eTimer and SENT inputs, EIRQ pins) and pad_routes.
# Rationale: Each driver routes its own pins (HW-01-2) from data generated from the RM, the same
#   data the masks and build-time pin checks use.
# Assumptions: pins.json comes from scripts/rm_pin_table.py. Only pads bonded on the 144 LQFP
#   DEVKIT are kept.
# Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
"""Usage: python3 scripts/gen_periph_tables.py PINS_JSON OUT_H [BLOCKS_JSON]

With BLOCKS_JSON, also rewrite its option_sets etimer<m>_ch<c> and sent<m>_ch<c> (Config pad
dropdowns), eirq_pins (External Interrupt pin dropdown), etimer_out (eTimer PWM Output channel and
pin dropdown, each option claiming its channel and pad), and its pad_routes (the pads each
module, chip select or REQ line routes, for the pin interlock)."""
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


# Purpose: List the 144 LQFP pads each eTimer channel output (OFLAG) can drive, with the MSCR
#   source select.
# Rationale: The eTimer PWM Output dropdown offers exactly these channel and pad pairs, and the HAL
#   table k_etm_out routes the chosen one, so a mask cannot offer an unrouted pair (HW-05-2).
# Reference: Req: HW-05-2, plans/20261223_025308_vendor-example-coder-remakes.md
def etimer_outputs(pads):
    """List of (module, channel, pad MSCR, MSCR SSS, pad name), ordered by module, channel, pad."""
    t = []
    for p in pads:
        if p["lqfp144"] is None:
            continue
        for r in p["out"]:
            mod = re.fullmatch(r"eTimer_(\d)", r["module"])
            sig = re.fullmatch(r"ETC(\d)", r["signal"])
            if mod and sig:
                t.append((int(mod.group(1)), int(sig.group(1)), p["mscr"], r["sss"], p["name"]))
    return sorted(t)


def etimer_output_lines(outs):
    out = ["/* eTimer channel outputs: the 144 LQFP pads each ETCc can drive and the MSCR source select;",
           "   the eTimer PWM Output block's dropdown value indexes this table. */",
           "typedef struct { uint8_t module; uint8_t channel; uint16_t pad; uint8_t sss; } dk_etm_out_t;",
           f"#define DK_ETM_OUTS    {len(outs)}U",
           f"static const dk_etm_out_t k_etm_out[{len(outs)}] = {{"]
    for m, c, mscr, sss, name in outs:
        out.append(f"    {{ {m}U, {c}U, {mscr}U, {sss}U }},   /* eTimer_{m} ETC{c} on {name} */")
    return out + ["};", ""]


SENT_MODULES = 2
SENT_CHANNELS = 2
SENT_PADS = 3
SENT_IMCR0 = (205, 213)  # IMCR[SENT_IMCR0[m] + c] selects SENT_m channel c input (RM pin table)


# Purpose: List the 144 LQFP pads that can drive each SRX module channel input.
# Rationale: The SENT Config dropdowns and the HAL table k_sent_in come from these lists, so a
#   mask offers only pads the driver routes (HW-09-1). The RM table spells the module SENT0 or
#   SENT_0 and cuts the signal to SENT_RX[c, so both forms are matched.
# Reference: Req: HW-09-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
def sent_inputs(pads):
    """[module][channel] -> list of (pad MSCR, IMCR SSS, pad name), 144 LQFP pads only."""
    t = [[[] for _ in range(SENT_CHANNELS)] for _ in range(SENT_MODULES)]
    for p in pads:
        if p["lqfp144"] is None:
            continue
        for r in p["in"]:
            mod = re.fullmatch(r"SENT_?(\d)", r["module"])
            sig = re.match(r"SENT_RX\[(\d)", r["signal"])
            if not (mod and sig):
                continue
            m, c = int(mod.group(1)), int(sig.group(1))
            if r["imcr"] != SENT_IMCR0[m] + c:
                sys.exit(f"{p['name']}: SENT_{m} RX{c} on IMCR[{r['imcr']}]")
            t[m][c].append((p["mscr"], r["sss"], p["name"]))
    for m in range(SENT_MODULES):
        for c in range(SENT_CHANNELS):
            t[m][c].sort()
            if not t[m][c] or len(t[m][c]) > SENT_PADS:
                sys.exit(f"SENT_{m} RX{c}: {len(t[m][c])} pads, expected 1..{SENT_PADS}")
    return t


def sent_lines(sent):
    out = ["/* SENT_m channel c input: the 144 LQFP pads that can drive it and the IMCR source select. */",
           f"#define DK_SENT_PADS   {SENT_PADS}U",
           f"static const uint16_t k_sent_imcr[{SENT_MODULES}] = {{ {', '.join(f'{i}U' for i in SENT_IMCR0)} }};",
           f"static const dk_in_route_t k_sent_in[{SENT_MODULES}][{SENT_CHANNELS}][{SENT_PADS}] = {{"]
    for m in range(SENT_MODULES):
        out.append("    {")
        for c in range(SENT_CHANNELS):
            cells = [f"{{ {mscr}U, {sss}U }}" for mscr, sss, _ in sent[m][c]]
            cells += [f"{{ 0x{NONE:04X}U, 0U }}"] * (SENT_PADS - len(cells))
            out.append(f"        {{ {', '.join(cells)} }},   /* SENT_{m} RX{c}: {' '.join(n for _, _, n in sent[m][c])} */")
        out.append("    },")
    return out + ["};", ""]


# Purpose: The External Interrupt pin dropdown: one entry per REQ line with a 144 LQFP pad.
# Rationale: Each REQ line has exactly one pad (RM pin table), so one dropdown whose value is the
#   line and whose label names the pin replaces a raw pad index that had to match (HW-01-3).
# Reference: Req: HW-01-3, plans/20261223_003204_hal-peripheral-audit-fixes.md
def eirq_pins(pads):
    """line -> (pad MSCR, pad name)."""
    t = {}
    for p in pads:
        for r in p["in"]:
            req = re.fullmatch(r"REQ(\d+)", r["signal"])
            if r["module"] == "SIUL2" and req and p["lqfp144"] is not None:
                n = int(req.group(1))
                if n in t:
                    sys.exit(f"REQ{n}: pads {t[n][1]} and {p['name']}")
                t[n] = (p["mscr"], p["name"])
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


# Board choice of FlexCAN and LINFlexD pads (TX, RX). CAN0 goes to the SBC transceiver through
# J174 and CAN1 to PA14/PA15, as the DEVKIT FlexCAN_MPC5744P example routes them; LIN0 goes to the
# LIN transceiver and LIN1 to OpenSDA. CAN2 has no pads chosen and stays unrouted.
CAN_MODULES = 3
LIN_INSTANCES = 2
CAN_PADS = {0: ("PB0", "PB1"), 1: ("PA14", "PA15")}
LIN_PADS = {0: ("PB2", "PB3"), 1: ("PD9", "PD12")}


# Purpose: Resolve a board TX/RX pad pair to its MSCR source and IMCR selection from the RM table.
# Rationale: The SSS and IMCR values were hand-copied into the HAL; taking them from pins.json lets
#   the build fail when a chosen pad does not offer the signal (HW-01-5).
# Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
def txrx_pins(pads, module, tx, rx):
    by_name = {p["name"]: p for p in pads}
    t = [o for o in by_name[tx]["out"] if o["module"] == module and o["signal"] == "TXD"]
    r = [i for i in by_name[rx]["in"] if i["module"] == module and i["signal"] == "RXD"]
    if len(t) != 1 or len(r) != 1:
        sys.exit(f"{module}: {tx} must offer TXD and {rx} RXD")
    return {"tx": (by_name[tx]["mscr"], t[0]["sss"], tx), "rx": (by_name[rx]["mscr"], r[0]["sss"], rx, r[0]["imcr"])}


def txrx_lines(name, count, chosen, what):
    out = [f"/* {what} TX/RX pads (board choice in scripts/gen_periph_tables.py); 0xFFFF = unrouted. */",
           f"static const dk_txrx_pins_t {name}[{count}] = {{"]
    for i in range(count):
        if i in chosen:
            c = chosen[i]
            out.append(f"    {{ {c['tx'][0]}U, {c['tx'][1]}U, {c['rx'][0]}U, {c['rx'][3]}U, {c['rx'][1]}U }},"
                       f"   /* TX {c['tx'][2]}, RX {c['rx'][2]} */")
        else:
            out.append(f"    {{ 0x{NONE:04X}U, 0U, 0x{NONE:04X}U, 0U, 0U }},   /* unrouted */")
    return out + ["};", ""]


# Purpose: List, per resource claim key, the pads that claim routes and the function on each pad.
# Rationale: The pin interlock (HW-01-4) must see pads a module routes on its own (CAN TX/RX, DSPI
#   SCK, the pad of an EIRQ line) as well as pads a block names; it reads this map, generated from the same data as the C
#   tables, so the check cannot drift from what the drivers route. ADC pads carry the function
#   "analog input" without an instance, because ADC_0 and ADC_1 may both sample a shared pad.
# Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
def pad_routes(pads, adc, can, lin, spi, eirq):
    def pad(mscr, name, fn):
        return {"pad": mscr, "name": name, "function": fn}
    r = {}
    for m, c in can.items():
        r[f"canmod:{m}"] = [pad(c["tx"][0], c["tx"][2], f"FlexCAN_{m} TX"), pad(c["rx"][0], c["rx"][2], f"FlexCAN_{m} RX")]
    for i, c in lin.items():
        pins = [pad(c["tx"][0], c["tx"][2], f"LINFlexD_{i} TX"), pad(c["rx"][0], c["rx"][2], f"LINFlexD_{i} RX")]
        r[f"uartmod:{i}"] = pins
        r[f"linmod:{i}"] = pins
    for m, t in enumerate(spi):
        r[f"spimod:{m}"] = [pad(t[s][0], t[s][2], f"DSPI_{m} {s}") for s in ("SCK", "SOUT", "SIN")]
        for c in range(SPI_CS):
            if f"CS{c}" in t:
                r[f"spics:{m}.{c}"] = [pad(t[f"CS{c}"][0], t[f"CS{c}"][2], f"DSPI_{m} CS{c}")]
    for n, (mscr, name) in eirq.items():
        r[f"eirq:{n}"] = [pad(mscr, name, f"EIRQ[{n}]")]
    names = {p["mscr"]: p["name"] for p in pads}
    for a in adc:
        if a["kind"] == "ext" and a["lqfp144"] and a["pad"] is not None:
            r[f"adcch:{a['adc']}.{a['channel']}"] = [pad(a["pad"], names.get(a["pad"], f"MSCR{a['pad']}"), "analog input")]
    return r


# Purpose: Write the pad dropdowns (option_sets etimer<m>_ch<c>, sent<m>_ch<c>, eirq_pins) into the
#   block spec.
# Rationale: The dropdowns list exactly the pads k_etm_in, k_sent_in and k_eirq_route accept, from
#   the same data, so a mask can only offer a pad the driver routes (HW-01-7). "Not used"
#   (DK_ROUTE_NONE) leaves the channel off.
# Reference: Req: HW-01-7, plans/20261223_003204_hal-peripheral-audit-fixes.md
# Reference: Req: HW-01-3, HW-09-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
def update_spec(path, etm, sent, eirq, routes, outs):
    with open(path, encoding="utf-8") as f:
        raw = f.read()
    spec = json.loads(raw)
    sets = spec.setdefault("option_sets", {})
    for m in range(ETM_MODULES):
        for c in range(ETM_CHANNELS):
            sets[f"etimer{m}_ch{c}"] = [{"value": NONE, "label": "Not used"}] + \
                [{"value": mscr, "label": name} for mscr, _, name in etm[m][c]]
    for m in range(SENT_MODULES):
        for c in range(SENT_CHANNELS):
            sets[f"sent{m}_ch{c}"] = [{"value": NONE, "label": "Not used"}] + \
                [{"value": mscr, "label": name} for mscr, _, name in sent[m][c]]
    sets["eirq_pins"] = [{"value": n, "label": f"{eirq[n][1]} (EIRQ[{n}])"} for n in sorted(eirq)]
    sets["etimer_out"] = [{"value": i, "label": f"eTimer_{m} ETC{c} on {name}",
                           "claims": [f"etimer:{m}.{c}", f"pad:{mscr}=eTimer_{m} ETC{c} output"]}
                          for i, (m, c, mscr, _, name) in enumerate(outs)]
    spec["pad_routes"] = routes
    with open(path, "w", encoding="utf-8") as f:
        f.write(json.dumps(spec, indent=2) + ("\n" if raw.endswith("\n") else ""))


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    with open(sys.argv[1], encoding="utf-8") as f:
        db = json.load(f)
    pads = db["pads"]
    etm = etimer_inputs(pads)
    outs = etimer_outputs(pads)
    spi = spi_pins(pads)
    sent = sent_inputs(pads)
    eirq = eirq_pins(pads)
    can = {m: txrx_pins(pads, f"CAN{m}", *p) for m, p in CAN_PADS.items()}
    lin = {i: txrx_pins(pads, f"LIN{i}", *p) for i, p in LIN_PADS.items()}
    out = [
        "/* Generated by scripts/gen_periph_tables.py from blocks/pins.json. Do not edit. */",
        "/* Reference: Req: HW-01-2, plans/20261223_003204_hal-peripheral-audit-fixes.md */",
        "#ifndef DK_PERIPH_GEN_H",
        "#define DK_PERIPH_GEN_H",
        "",
        "#include <stdint.h>",
        "",
        "typedef struct { uint16_t pad; uint8_t sss; } dk_in_route_t;",
        "typedef struct { uint16_t tx_pad; uint8_t tx_sss; uint16_t rx_pad; uint16_t rx_imcr; uint8_t rx_sss; } dk_txrx_pins_t;",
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
    out += etimer_output_lines(outs)
    out += spi_lines(spi)
    out += sent_lines(sent)
    out += txrx_lines("k_can_pins", CAN_MODULES, can, "FlexCAN")
    out += txrx_lines("k_lin_pins", LIN_INSTANCES, lin, "LINFlexD")
    out += ["#endif /* DK_PERIPH_GEN_H */", ""]
    with open(sys.argv[2], "w", encoding="utf-8") as f:
        f.write("\n".join(out))
    if len(sys.argv) == 4:
        update_spec(sys.argv[3], etm, sent, eirq, pad_routes(pads, db["adc"], can, lin, spi, eirq),
                    outs)


if __name__ == "__main__":
    main()
