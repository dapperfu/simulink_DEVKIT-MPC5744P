# GitHub Pages site in docs/

Set up the `docs/` GitHub Pages site required by `.claude/rules/docs/github-pages.md` and `.claude/rules/strictdoc/directory-structure.md`.

## TODOs

- [x] Save this plan to `plans/` and commit it.
- [x] Add `docs/style.css` and `docs/.nojekyll`.
- [ ] Add `docs/index.html` landing page linking requirements, plans, the README on GitHub and the conference pitch.
- [ ] Add `strictdoc.toml` and `scripts/build_docs.py`, which regenerates `docs/reqs/` and `docs/plans/`.
- [ ] Generate and commit `docs/reqs/`.
- [ ] Generate and commit `docs/plans/`.

## Design

- `scripts/build_docs.py` runs `strictdoc export` from inside `reqs/`, copies the HTML tree into `docs/reqs/`, and adds a "Back to site" link, styled with `docs/style.css`, to every generated page.
- The same script converts each `plans/*.md` with pandoc into `docs/plans/<same base name>.html` and writes `docs/plans/index.html`, sorted by the `YYYYMMDD_HHMMSS` prefix, oldest first.
- Plans without a timestamp prefix (`00_DEVKIT-MPC5744P-Dual-Path-v1.2.md`) are listed first, with the timestamp shown as "—".

## Questions and assumed answers

The user asked to proceed directly, so these record the defaults taken.

1. Pages source: `docs/` on `main`? Assumed yes. Enabling it in GitHub settings is left to the user.
2. Jekyll processing? Disabled with `.nojekyll`, so `_static/` from StrictDoc is served.
3. StrictDoc output nesting: StrictDoc 0.33.1 writes `reqs/<type>/<name>.sdoc.html` under its root, so pages land at `docs/reqs/reqs/srs/...`. Accepted rather than rewriting StrictDoc's internal relative links.
4. Generated file names keep StrictDoc's `.sdoc.html` suffix. Accepted for the same reason.
5. Include StrictDoc TABLE, TRACE and DEEP-TRACE views? Yes, they are part of the export.
6. Untimestamped legacy plan: list it first, not renamed.
7. Stylesheet: one plain, dependency-free `docs/style.css`, no web fonts.
8. CI regeneration via GitHub Actions? Not now; the script is run locally and its output committed.
9. Link the README? Linked through the GitHub repository, not converted.
10. Link the elevator pitch? Yes, linked as rendered Markdown on GitHub.
11. Size of generated StrictDoc output (about 24 MB, mostly `_static`): accepted.
