# Readable block masks with dropdowns

## Goal

Every block mask in both libraries (Path A TLC, Path B System object) shows
human-readable prompts, and parameters with a fixed set of values are dropdowns,
so a user cannot type an invalid value by accident.

## Decisions (from user Q&A, 2026-12-22)

1. Labels and options live in `shared/blocks/devkit_blocks.json`; both generators read them.
2. Dropdowns for every small enum: module/instance, channel, flags, color, pull, edge,
   switch, standard bit rates, and pads by port name (PA[0]..PI[15]).
3. CAN bit rates: 125k/250k/500k/1M. UART baud: 9600..921600 standard rates.
4. 0/1 flags are named dropdowns (e.g. Standard 11-bit / Extended 29-bit).
5. Pads: all 144 MSCR indices by port name (MSCR n = port n/16, pin n%16).
6. Old models with numeric System object values break; blocks are re-placed (prototype).
7. Dropdown labels show name plus value where useful (e.g. "500 kbit/s").
8. Edit fields: readable label plus range and unit.
9. Per-block pad filter (only pads valid for the function, e.g. EIRQ-capable pads).
10. Mask description lists every parameter with label and range.
11. No requirement change: `Requirements: N/A`.
12. The TLC and coder copies of `devkit_blocks.json` are unified.

## Schema addition (per param)

- `label`: prompt text.
- `options`: `[{"value": n, "label": "..."}]`, or `options_ref`: name of a list in
  top-level `option_sets` (e.g. `pads`). `options_filter` (optional): list of values
  allowed for this block.

Generated code keeps passing the numeric value to `dk_blk_*` C functions, so the C
contract is unchanged. Path A: popup + mask init maps index to value. Path B:
`matlab.system.StringSet` + index lookup in `setupImpl`.

## Open item

Decision 9 needs the MPC5744P pin-mux data (NXP "IO Signal Description and Input
Multiplexing" table). It is not in the repository and is not invented here; the
`options_filter` hook is added, populated only when that table is provided.

## TODO

- [x] Save this plan to `plans/`
- [x] Unify the two `devkit_blocks.json` copies (already identical at start of Build)
- [x] Add labels, options and the `pads` option set to `devkit_blocks.json`
- [x] Path B: `generate_classes.m` emits StringSet dropdowns and readable prompts; regenerate classes
- [x] Path A: `dk_tlc_build_library.m` emits popups, readable prompts and descriptions
- [x] Rebuild both libraries and run both test suites (Path A failures left: XCP-on-CAN driver not built yet, runtime:make ID not catalogued; both from other work)
- [ ] Per-block pad filter (blocked: pin-mux table needed)
