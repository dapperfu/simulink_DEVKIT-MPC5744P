#!/usr/bin/env python3
"""Render one verify.py run directory as an HTML report for the GitHub Pages site.

Reference: plans/20261223_141016_vendor-example-full-verification-reports.md

Usage::

    report.py RUN_DIR --docs docs     # writes docs/vendor/<group>/<Example>/report.html

The report holds the verdict, the check table, edge plots (inline SVG, vendor over model), CAN
statistics and candump excerpts, the debugger and SIL transcripts of every probe, the stimulus,
what SIL cannot verify and why, and, when any check fails, a DFMEA table. The candump logs and
results.json are copied next to the page.
"""

from __future__ import annotations

import argparse
import datetime
import html
import json
import shutil
import sys
from pathlib import Path
from typing import Any

E = html.escape


def svg_edges(name: str, ven: list[list[Any]], mod: list[list[Any]], ms: float) -> str:
    """A two-trace step plot of one net's edges: vendor above, model below."""
    w, h, pad = 900, 90, 70

    def trace(evs: list[list[Any]], y0: float, colour: str) -> str:
        pts, level = [f"{pad},{y0 + 25}"], 0
        for t, v, *_ in evs:
            x = pad + (w - pad - 10) * min(t, ms) / ms
            nl = 1 if str(v) in ("1", "high", "True") else 0
            pts += [f"{x:.1f},{y0 + 25 - 20 * level}", f"{x:.1f},{y0 + 25 - 20 * nl}"]
            level = nl
        pts.append(f"{w - 10},{y0 + 25 - 20 * level}")
        return f'<polyline fill="none" stroke="{colour}" stroke-width="1.5" points="{" ".join(pts)}"/>'

    ticks = "".join(f'<text x="{pad + (w - pad - 10) * k / 5:.0f}" y="{h - 2}" font-size="10">'
                    f'{ms * k / 5:.0f} ms</text>' for k in range(6))
    return (f'<svg viewBox="0 0 {w} {h}" class="plot" role="img" aria-label="{E(name)} edges">'
            f'<text x="2" y="22" font-size="11">vendor</text><text x="2" y="57" font-size="11">model</text>'
            f'{trace(ven, 0, "#1f6feb")}{trace(mod, 35, "#d1242f")}{ticks}</svg>')


def shown(path: str) -> str:
    """An ELF path as the repositories name it, without this workstation's checkout folders."""
    for root, label in ((str(Path(__file__).resolve().parents[2]) + "/", ""),
                        ("/projects/DEVKIT-MPC5744P-Examples/", "DEVKIT-MPC5744P-Examples/")):
        if path.startswith(root):
            return label + path[len(root):]
    return path


def svg_daq(va: list[dict[str, Any]], vm: list[dict[str, Any]]) -> str:
    """XCP DAQ samples of both ELFs on one machine-time axis: one row per signal, vendor blue
    above model red; numbers wider than one bit are scaled to the row."""
    names = sorted({k for smp in va + vm for k in smp if k != "t_ms"})
    ts = [smp["t_ms"] for smp in va + vm]
    if not names or not ts:
        return ""
    t0, t1 = min(ts), max(ts)
    w, pad, row = 900, 110, 34
    h = row * len(names) + 20

    def x(t: float) -> float:
        return pad + (w - pad - 10) * (t - t0) / max(t1 - t0, 1)

    out = [f'<svg viewBox="0 0 {w} {h}" class="plot" role="img" aria-label="XCP DAQ samples">']
    for i, n in enumerate(names):
        top = i * row + 4
        vals = [smp[n] for smp in va + vm if n in smp]
        span = max(max(vals) - min(vals), 1)
        lo = min(vals)
        out.append(f'<text x="2" y="{top + 18}" font-size="11">{E(n)}</text>')
        for samples, colour, off in ((va, "#1f6feb", 0), (vm, "#d1242f", 3)):
            pts = " ".join(f"{x(smp['t_ms']):.1f},{top + off + 24 - 20 * (smp[n] - lo) / span:.1f}"
                           for smp in samples if n in smp)
            out.append(f'<polyline fill="none" stroke="{colour}" stroke-width="1.2" points="{pts}"/>')
    out.append(f'<text x="{pad}" y="{h - 2}" font-size="10">{t0:.0f} ms</text>'
               f'<text x="{w - 60}" y="{h - 2}" font-size="10">{t1:.0f} ms</text></svg>')
    return "".join(out)


def snippet(text: str, lines: int = 14) -> str:
    """The first lines of a log as a pre block."""
    body = "\n".join(text.splitlines()[:lines])
    return f"<pre>{E(body)}</pre>"


def daq_clip(o: dict[str, Any]) -> str:
    """The evidence of an op; a DAQ capture as its first and last samples, one per line."""
    if o["op"]["op"] != "xcp_daq":
        return str(o["evidence"])
    smp = json.loads(o["evidence"])["samples"]
    rows = smp[:5] + ([{"...": f"{len(smp) - 10} more"}] if len(smp) > 10 else []) + smp[-5:]
    return "\n".join(json.dumps(r) for r in rows)


def lldb_clip(text: str, keep: int = 30) -> str:
    """A debugger transcript without the stack-fill noise lldb prints for task stacks."""
    out = [ln if len(ln) < 220 else ln[:200] + " ..." for ln in str(text).splitlines()]
    return "\n".join(out[-keep:])


# Purpose: Write the DFMEA rows for the failed checks.
# Rationale: A failed example must say what went wrong, why, and what must change to test it
#   (plan decision 11); the spec may give the cause and action, else the mismatch is the cause.
# Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
def dfmea_rows(res: dict[str, Any]) -> list[dict[str, str]]:
    """One row per failed check."""
    hints = {d["check"]: d for d in res["spec"].get("dfmea", [])}
    rows = []
    for c in res["checks"]:
        if c["pass"]:
            continue
        h = hints.get(c["id"], {})
        rows.append({"item": c["id"], "mode": c["what"] + " does not hold",
                     "effect": h.get("effect", "The model does not reproduce the vendor behaviour, or it is not shown"),
                     "cause": h.get("cause", "; ".join(str(x) for x in c["detail"])[:600]),
                     "detection": c["method"],
                     "action": h.get("action", "Analyse the evidence below; fix the model, the spec or the harness and re-run")})
    return rows


def render(res: dict[str, Any], run: Path, out: Path) -> str:
    """The report page."""
    spec, checks = res["spec"], res["checks"]
    verdict = "PASS" if res["pass"] else "FAIL"
    npass = sum(c["pass"] for c in checks)
    parts = [f"<h1>{E(res['example'])}: vendor C against Path B model</h1>",
             f'<p class="verdict {verdict.lower()}"><strong>{verdict}</strong>: {npass} of {len(checks)} checks pass. '
             f'Generated {datetime.date.today().isoformat()} by <code>tools/sil_verify</code>.</p>',
             f"<p>{E(spec.get('summary', ''))}</p>",
             "<table><tr><th>Side</th><th>ELF</th></tr>"
             + "".join(f"<tr><td>{k}</td><td><code>{E(shown(v))}</code></td></tr>" for k, v in res["elfs"].items())
             + "</table>",
             "<h2>How it was verified</h2><p>Each ELF runs twice on the QEMU devkit-mpc5744p machine in "
             "lockstep. The <em>timing run</em> applies the stimulus with no debugger attached and compares "
             "firmware edges and CAN frames event for event. The <em>probe run</em> edits values one way and "
             "verifies them another way: SIL harness (<code>e200_sil.py</code>), the debugger "
             "(<code>powerpc-unknown-eabi-lldb</code> on the QEMU gdbstub) and the CAN bus "
             "(<code>cansend</code>, <code>candump</code>). Every check must pass.</p>",
             "<h2>Checks</h2><table><tr><th>Check</th><th>What</th><th>Method</th><th>Result</th></tr>"]
    for c in checks:
        parts.append(f'<tr><td><a href="#{E(c["id"])}">{E(c["id"])}</a></td><td>{E(c["what"])}</td>'
                     f'<td>{E(c["method"])}</td><td class="{"pass" if c["pass"] else "fail"}">'
                     f'{"PASS" if c["pass"] else "FAIL"}</td></tr>')
    parts.append("</table>")

    rows = dfmea_rows(res)
    if rows:
        parts.append("<h2>DFMEA</h2><table><tr><th>Item</th><th>Failure mode</th><th>Effect</th>"
                     "<th>Cause</th><th>Detection</th><th>Action</th></tr>")
        for r in rows:
            parts.append("<tr>" + "".join(f"<td>{E(r[k])}</td>" for k in
                                         ("item", "mode", "effect", "cause", "detection", "action")) + "</tr>")
        parts.append("</table>")

    t = spec["timing"]
    parts.append(f"<h2>Stimulus (timing run, {t['ms']} ms, tolerance {t.get('tol_ms', 1)} ms, "
                 f"settle {t.get('settle_ms', 0)} ms)</h2><p>{E(t.get('about', ''))}</p>"
                 "<table><tr><th>t (ms)</th><th>Action</th></tr>")
    for st in t.get("steps", []):
        act = (f"cansend {st['can']['id']}#{st['can']['data']}{' (extended)' if st['can'].get('ext') else ''}"
               if "can" in st else f"drive {st['drive']} = {st.get('value', st.get('mv'))}")
        parts.append(f"<tr><td>{st['t_ms']}</td><td><code>{E(act)}</code></td></tr>")
    parts.append("</table>")

    parts.append("<h2>Timing run</h2>")
    for c in checks:
        if not c["id"].startswith("edges:"):
            continue
        ev = c["evidence"]
        parts.append(f'<h3 id="{E(c["id"])}">{E(c["id"])}: {"PASS" if c["pass"] else "FAIL"}</h3>'
                     f"<p>{ev['counts'][0]} vendor and {ev['counts'][1]} model firmware edges.</p>"
                     + svg_edges(c["id"], ev["vendor"], ev["model"], t["ms"])
                     + "".join(f"<p class='fail'>{E(str(d))}</p>" for d in c["detail"]))
    for c in checks:
        if c["id"] == "can:frames":
            ev = c["evidence"]
            parts.append(f'<h3 id="can:frames">CAN frames: {"PASS" if c["pass"] else "FAIL"}</h3>'
                         f"<p>{ev['counts'][0]} vendor and {ev['counts'][1]} model frames after the settle time, "
                         "compared in bus order (each burst sorted by identifier).</p>"
                         + "".join(f"<p class='fail'>{E(str(d))}</p>" for d in c["detail"]))
    stats = res.get("can_stats") or {}
    if any(stats.values()):
        ids = sorted(set().union(*[set(v or {}) for v in stats.values()]))
        parts.append("<h4>Frame counts and periods (reported, not judged)</h4><table><tr><th>ID</th>"
                     "<th>vendor count</th><th>vendor period / jitter (ms)</th><th>model count</th>"
                     "<th>model period / jitter (ms)</th></tr>")
        for i in ids:
            v, m = (stats.get("vendor") or {}).get(i, {}), (stats.get("model") or {}).get(i, {})
            parts.append(f"<tr><td>{i}</td><td>{v.get('count')}</td><td>{v.get('period_ms')} / {v.get('jitter_ms')}</td>"
                         f"<td>{m.get('count')}</td><td>{m.get('period_ms')} / {m.get('jitter_ms')}</td></tr>")
        parts.append("</table>")
        for side in ("vendor", "model"):
            log = run / side / "timing" / "candump.log"
            if log.exists():
                shutil.copy(log, out / f"{side}-candump.log")
                parts.append(f"<h4>candump, {side} (first lines, <a href='{side}-candump.log'>full log</a>)</h4>"
                             + snippet(log.read_text()))

    parts.append("<h2>Probe run</h2>")
    for c in checks:
        if not c["id"].startswith("probe:"):
            continue
        parts.append(f'<h3 id="{E(c["id"])}">{E(c["id"])}: {"PASS" if c["pass"] else "FAIL"}</h3>'
                     f"<p>{E(c['what'])} <em>({E(c['method'])})</em></p>"
                     + "".join(f"<p class='fail'>{E(str(d))}</p>" for d in c["detail"]))
        da = [o for o in c["evidence"]["vendor"] if o["op"]["op"] == "xcp_daq"]
        dm = [o for o in c["evidence"]["model"] if o["op"]["op"] == "xcp_daq"]
        for k, (oa, ob) in enumerate(zip(da, dm)):
            sa, sm = json.loads(oa["evidence"])["samples"], json.loads(ob["evidence"])["samples"]
            parts.append(f"<p>XCP DAQ capture {k + 1}: {len(sa)} vendor and {len(sm)} model samples "
                         "(vendor blue, model red).</p>" + svg_daq(sa, sm))
        for side in ("vendor", "model"):
            parts.append(f"<details><summary>{side} transcript</summary>")
            for o in c["evidence"][side]:
                mark = "PASS" if o["pass"] else "FAIL"
                parts.append(f"<p><code>{E(o['op']['op'])}</code> at {o['t_ms']:.1f} ms: {mark}"
                             + (f", captured <code>{E(str(o['value']))}</code>" if o["value"] is not None else "")
                             + f"</p><pre>{E(lldb_clip(daq_clip(o)))}</pre>")
            parts.append("</details>")

    nv = spec.get("not_verifiable", [])
    if nv:
        parts.append("<h2>Not verifiable in SIL</h2><table><tr><th>Item</th><th>Reason</th></tr>"
                     + "".join(f"<tr><td>{E(n['item'])}</td><td>{E(n['reason'])}</td></tr>" for n in nv)
                     + "</table>")
    parts.append("<h2>Artifacts</h2><p><a href='results.json'>results.json</a> (every check with its evidence).</p>")
    body = "\n".join(parts)
    return f"""<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>{E(res['example'])} verification · simulink_DEVKIT-MPC5744P</title>
  <link rel="stylesheet" href="{"../" * (res['example'].count("/") + 2)}style.css">
  <style>.pass{{color:#1a7f37}} .fail{{color:#d1242f}} .plot{{width:100%;max-width:900px;background:#fff}}
  pre{{max-height:22em;overflow:auto}}</style>
</head>
<body class="wide">
<nav class="topbar">
  <a class="brand" href="../../../index.html">simulink_DEVKIT-MPC5744P</a>
  <a href="../../../reqs/index.html">Requirements</a>
  <a href="../../../plans/index.html">Plans</a>
  <a class="active" href="../../index.html">Vendor examples</a>
</nav>
<main>
{body}
</main>
</body>
</html>
"""


def main() -> int:
    """Command line entry."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("run_dir", type=Path)
    ap.add_argument("--docs", type=Path, default=Path("docs"))
    args = ap.parse_args()
    res = json.loads((args.run_dir / "results.json").read_text())
    out = args.docs / "vendor" / res["example"]
    out.mkdir(parents=True, exist_ok=True)
    (out / "report.html").write_text(render(res, args.run_dir, out))
    shutil.copy(args.run_dir / "results.json", out / "results.json")
    print(out / "report.html")
    return 0


if __name__ == "__main__":
    sys.exit(main())
