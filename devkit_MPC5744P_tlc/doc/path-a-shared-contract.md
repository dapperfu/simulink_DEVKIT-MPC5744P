# Path A -> Path B: shared contract (branch claude/path-a-tlc-d55098, pushed)

Path A's branch fast-forwarded to dev/mcp first (main lacked reqs/ and plans/).

Shared, target-neutral files live in `devkit_MPC5744P_tlc/shared/` (self-contained; vendor from a pinned commit, LIB-002):
- `blocks/devkit_blocks.json` – DP-004-1 single interface description (12 core blocks DK-0001..DK-0012, ports/types/dims/ranges/defaults/resources; common param `sample_time`).
- `blocks/block_id_map.json` – DP-002-1 map; Path B library path assumed `devkit_MPC5744P_coder/<block title>`. Tell me if your titles differ.
- `drivers/include/dk_hal.h` – driver C interface; `drivers/host/dk_hal_host.c` deterministic host model (dkvec v1 stimulus via DK_HOST_STIM, trace via DK_HOST_TRACE). See `shared/README.md`.
- coming: `blocks/c/dk_blocks.{h,c}` block-level C (call these from coder.ceval for identical behavior), `blocks/diagnostics.json` (IDs `devkit_MPC5744P:<area>:<cond>`), `pil/dk_pil_proto.{h,c}`.
Environment: Embedded Coder is NOT licensed in this MATLAB (R2026b); no VLE toolchain; no board.
Root `devkit_MPC5744P_init.m` / `_package.m` are Path A's; they tolerate an absent/empty devkit_MPC5744P_coder/ and add `devkit_MPC5744P_coder/` + its subfolders listed in an optional `devkit_MPC5744P_coder/paths.txt` (one relative path per line) if present.

## Update (end of Path A session)
- FlexCAN Receive param `mask` renamed `id_mask` (Simulink reserves `mask`).
- Now present in shared/: `blocks/c/dk_blocks.{h,c}` + `dk_board.h`, `blocks/diagnostics.json`, `pil/dk_pil_proto.{h,c}` + `pil/dk_pil_host_link.{h,c}`, `coverage/coverage_matrix.csv` (+schema; column impl_coder/result_coder for you), `Makefile` (`make check`).
- Host model resets: Path A calls `dk_host_reset()` (dk_hal_host.h) at terminate; do the same in your releaseImpl so repeated sims start from reset.
- Path A STF `devkit_MPC5744P_tlc.tlc` (ERT-derived) holds PIL transport settings; plan OI list in plans/20261222_125834_path-a-sfunction-tlc-target.md.

## Decisions 2026-12-22 (answers to the coordinator)

1. **Remaining HW rows.** `shared/blocks/devkit_blocks.json` now has `planned_blocks`: DK-0013..DK-0026, one per row C-0004, C-0009, C-0010, C-0013, C-0016 and C-0019..C-0027. Each entry has `coverage_row`, params, ports and resources. `tools/dk_gen_planned_stubs.py` generates `shared/blocks/c/dk_blocks_planned.{h,c}` from that list. The entry points are `dk_blk_<name>_init/_step`, and every one returns DK_E_DEVICE until its driver is built. IDs and ports are fixed. When a block is implemented it moves into `blocks`.
2. **PIL rtiostream.** A shared one already exists on dev/mcp. Do not write a second. It consists of:
   - `shared/pil/rtiostream_dk_host.c` (UART or SocketCAN, with a HELLO identity check)
   - `shared/pil/rtiostream_dk_target.c` (on dk_hal)
   - `shared/pil/dk_pil_bridge.c` (TCP to the link, for the target framework)
   - `target/dk_tlc_register_pil.m`
   - tests: `shared/tests/test_rtiostream_pty.c` and `test_pil_bridge.sh`
   All of it is built on `dk_pil_stream`, `dk_pil_proto` and `dk_pil_host_link`, and none of it depends on Path A. Path B should use these files. If Path B's version adds something these lack, merge that into them rather than keeping two copies.
3. **XCP A2L names (XCP-004-1).** Path A takes Path B's target-neutral name derivation into `shared/` once it lands on dev/mcp, and writes no name derivation of its own. Path A starts no XCP server or A2L-from-ELF work until `MPC57xx-XCP-Specification.md` arrives (XCP-000).

## XCP identifier (XCP-004-1), 2026-12-22

`shared/xcp/+dk_xcp/identifier.m` is the single A2L name derivation, called as `dk_xcp.identifier(parts, maxLen)`. It was moved unchanged from Path B's `+devkit_MPC5744P_coder/+xcp/identifier.m`. Its discovery rules remain in Path B's `+xcp/discover.m` for now. Path B re-vendors it from shared/. Path A must call this function and never derive names another way. Correction to decision 2: Path B has already switched to `shared/pil` and deleted its own copy.

## Release minimum (2026-12-22)
The toolbox runs on R2018a (MATLAB 9.4) or newer, including both targets, init and cleanup. Path A exports its .slx files with `dk_save_r2018a` (Simulink.exportToVersion R2018A). Packaging is a maintainer step that needs R2023a+ and fails with `package:releaseTooOld` on older releases. R2018a results are recorded in the plan (OI-15). The package script ships Path B's `shared/PINNED_REVISION` unchanged, and rejects a coder target that has blocks but no shared/ with `package:sharedMissing`.

## Coverage rows: one row per feature (DP-005), 2026-12-22
When a block implements part of an original feature row, the block gets a new row, and the original row is narrowed to what remains. Its feature text names the new row. No row is retired.

| Original row | Now covers | Implemented part moved to |
|---|---|---|
| C-0004 | alternate functions, drive settings, grouped I/O | C-0028 (DK-0013 external interrupt) |
| C-0009 | injected sequences beyond one channel, thresholds, hardware triggers, calibration, internal channels, scaling | C-0032 (DK-0014) |
| C-0010 | CTU, FlexPWM complementary, center-aligned and fault modes | C-0033 (DK-0015) |
| C-0013 | eTimer counting, compare, quadrature; PIT chaining; STM compare | C-0034 (DK-0016) |
| C-0016 | FIFO, timestamps, bus-off recovery, loopback, extended-ID receive | C-0035 (DK-0017) |
| C-0019 | LIN slave, schedule tables, diagnostics | C-0036 (DK-0018) |
| C-0020 | SPI peripheral mode, frames over 8 bytes | C-0037 (DK-0019) |
| C-0021 | FlexRay, Ethernet, SIPI, SENT slow channel | C-0038 (DK-0020) |
| C-0022 | SGEN, CRC | C-0029 (DK-0021) |
| C-0023 | INTC priorities, peripheral-triggered and scatter-gather eDMA | C-0039 (DK-0022) |
| C-0024 | clocks, modes, power, SBC | C-0031 (DK-0023) |
| C-0025 | FCCU, monitoring | C-0030 (DK-0024) |

Path B fills impl_coder and result_coder only in the new rows. In the original rows they stay open and not_run until a block covers more of that feature.
