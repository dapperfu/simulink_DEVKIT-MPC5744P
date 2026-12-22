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
