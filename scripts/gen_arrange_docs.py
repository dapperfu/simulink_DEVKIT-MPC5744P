#!/usr/bin/env python3
"""Generate docs/arrangeSubsystem/index.html, the before and after page.

Usage: python3 scripts/gen_arrange_docs.py
Pairs the images that scripts/arrangeSubsystemsShots.m writes to
docs/arrangeSubsystem/before/ and after/ by file name.
"""
import html
from pathlib import Path

PAGE = Path(__file__).resolve().parent.parent / "docs" / "arrangeSubsystem"

HEAD = """<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Arranged diagrams, before and after</title>
  <link rel="stylesheet" href="../style.css">
  <style>
    .pair {{ display: grid; grid-template-columns: 1fr 1fr; gap: 1rem; margin: 0.5rem 0 1.5rem; }}
    .pair figure {{ margin: 0; border: 1px solid var(--rule); border-radius: 6px; padding: 0.5rem; }}
    .pair img {{ width: 100%; height: 18rem; object-fit: contain; display: block; }}
    .pair figcaption {{ font-size: 0.85rem; color: var(--muted); }}
    h2 {{ scroll-margin-top: 1rem; }}
    @media (max-width: 40rem) {{ .pair {{ grid-template-columns: 1fr; }} }}
  </style>
</head>
<body class="wide">
  <p class="crumbs"><a href="../index.html">simulink_DEVKIT-MPC5744P docs</a></p>
  <h1>Arranged diagrams, before and after</h1>
  <p><code>arrangeSubsystems</code> laid out {diagrams} diagrams in {models} models and libraries,
  and fitted each to its window. It moves blocks and lines and shows block names; connections and
  parameter values stay the same. Where arranging would add crossings or put lines on top of each
  other, the diagram keeps its drawn layout, so some pairs look alike.</p>
  <p>The model creation scripts call the same function before they save.
  Click any image for full size.</p>
"""


def label(stem: str) -> str:
    """Model__Sub__Inner -> 'Sub / Inner'; the model itself -> 'Top level'."""
    return " / ".join(stem.split("__")[1:]).replace("_", " ") or "Top level"


def pair(stem: str) -> str:
    name = html.escape(f"{stem.split('__')[0]}, {label(stem)}")
    cells = "".join(
        f'<figure><a href="{stage}/{stem}.png"><img src="{stage}/{stem}.png" '
        f'alt="{name}, {stage}" loading="lazy"></a><figcaption>{stage.capitalize()}</figcaption></figure>'
        for stage in ("before", "after"))
    return f'  <h3>{html.escape(label(stem))}</h3>\n  <div class="pair">{cells}</div>\n'


def main() -> None:
    before, after = ({p.stem for p in (PAGE / s).glob("*.png")} for s in ("before", "after"))
    if before != after:
        raise SystemExit(f"Images without a partner: {sorted(before ^ after)}")
    models: dict[str, list[str]] = {}
    for stem in sorted(after, key=lambda s: s.lower().split("__")):
        models.setdefault(stem.split("__")[0], []).append(stem)
    links = "".join(f'<li><a href="#{m}">{m}</a></li>' for m in models)
    body = "".join(f'  <h2 id="{m}">{m}</h2>\n' + "".join(map(pair, stems))
                   for m, stems in models.items())
    page = (HEAD.format(diagrams=len(after), models=len(models))
            + f'  <div class="layout">\n  <nav class="sidenav"><h4>Models</h4><ul>{links}</ul></nav>\n'
            + f"  <main>\n{body}  </main>\n  </div>\n</body>\n</html>\n")
    (PAGE / "index.html").write_text(page, encoding="utf-8", newline="\n")
    print(f"{len(after)} pairs, {len(models)} models")


if __name__ == "__main__":
    main()
