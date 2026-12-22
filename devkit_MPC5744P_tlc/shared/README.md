# Shared sources (pinned revision for both paths)

Everything in this folder is target-neutral: the block interface description,
block ID map, diagnostic catalog, driver C interface with host and MPC5744P
implementations, block-level C functions, the PIL protocol and the coverage
matrix. It includes nothing from `devkit_MPC5744P_tlc/` outside this folder, so
it can be moved to a root location (LIB-001-1) or vendored by Path B from the
same commit (LIB-002). Record the vendored commit in `PINNED_REVISION`.

| Folder | Content | Requirements |
|---|---|---|
| `blocks/` | `devkit_blocks.json`, `block_id_map.json`, `diagnostics.json`, block C | DP-004-1, DP-002-1, DP-016-2 |
| `drivers/include` | `dk_hal.h` driver interface | SIL-002-1 |
| `drivers/host` | deterministic host drivers with stimulus and trace files | DP-011, SIL-002 |
| `drivers/target` | MPC5744P register-level drivers | HW-01..HW-07 |
| `pil/` | versioned PIL protocol shared by CAN and UART | PIL-006-1 |
| `coverage/` | coverage matrix and schema | DP-005, DP-005-1 |

## Host stimulus and trace format `dkvec v1` (SIL-003-1)

Text, one record per line, `#` lines are comments. First line `# dkvec v1`.

    k,key,value

`key` names a hardware resource (`gpio.<pad>`, `adc.<m>.<ch>`, `can.<m>.rx`,
`uart.<i>.rx`, `fault.<key>`), `k` is the 0-based read count of that resource,
and the value holds from `k` until the next record for that key. Byte payloads
are hex strings. The trace file uses the same format with key prefixes
`w:` (driver write) and `r:` (driver read), so stimulus and trace compare with
one tool.

Environment: `DK_HOST_STIM` names the stimulus file, `DK_HOST_TRACE` the trace
file. Both are optional; with no stimulus every input reads its reset value.
