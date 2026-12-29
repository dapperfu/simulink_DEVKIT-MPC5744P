# CAN ID input forms and configuration on every block icon

## Goal

1. Every CAN identifier and mask parameter (CAN Transmit `id`, CAN Receive `id` and
   `id_mask`, XCP-on-CAN `cro_id` and `dto_id`) accepts a number, a workspace variable,
   or a `'0x..'` string. Strings are converted with `hex2dec` behind the scenes. Both
   paths (`_coder` System objects, `_tlc` masked S-Functions).
2. Every block with parameters shows its configuration on its icon, config blocks
   included. ADC Config shows its module and conversion clock in MHz.

## Decisions (from the planning questions)

| # | Question | Answer |
|---|----------|--------|
| 1 | Which ID fields | All CAN IDs and masks, including XCP CRO/DTO |
| 2 | Icon when the ID is a variable | Both: `ID kHeartbeat (0x21A)` |
| 3 | Accepted strings | Only `'0x'` prefixed; other strings are an error |
| 4 | Invalid or out-of-range | Error at model update naming the block and value |
| 5 | Which blocks show config | Every block with parameters |
| 6 | ADC clock | Resolved MHz (`80 MHz`) |
| 7 | Long blocks (SENT, eTimer) | Key settings only |
| 8 | Units | SI prefixes: `500 kbit/s`, `115200 baud`, `10 MHz` |
| 9 | Paths | Both, driven from `shared/blocks/devkit_blocks.json` |
| 10 | Examples | Existing CAN examples use `'0x..'` strings; one also shows a variable |
| 11 | Extended vs ID | Standard frame with ID > 0x7FF is an error |
| 12 | Verification | Unit tests plus library rebuild and CAN example builds to ELF |

## Design

- Data: a parameter gains `"input": "can_id"` in `devkit_blocks.json`. Options gain an
  optional `"short"` label for the icon; parameters gain or keep `"icon"` formats; a block
  may list `"icon_params"` to pick key settings when it has many.
- One shared converter `shared/runtime/codegen/dkCanId.m`: number or `'0x..'` string in,
  validated `double` out; errors name the block, parameter and value; checks 11-bit vs
  29-bit from `extended`.
- `_tlc`: mask init computes `<name>_v = dkCanId(<name>, ...)`, the S-Function gets
  `<name>_v`. Icon text from the typed mask string, so a variable shows its name and value.
- `_coder`: the generated class converts the property through `dkCanId` as a constant at
  code generation; the icon reads the typed dialog text when it is available.
- Config blocks (`dkAddConfigBlocks`): icon lines from each parameter's short label.

## TODO

- [x] Save this plan to `plans/`
- [x] Add `input`, `short` and `icon_params` data to `shared/blocks/devkit_blocks.json`
- [x] Add `dkCanId` with unit tests
- [x] `_tlc` library builder: CAN ID conversion and full icons
- [x] `_coder` class generator and DriverBlock: CAN ID conversion and full icons; regenerate classes
- [x] Config block builder: icons from short labels
- [x] Rebuild both libraries
- [x] Convert CAN examples to `'0x..'` strings, one with a variable
- [ ] Verify: unit tests, CAN examples build to ELF
