# A2L transport settings read from the ELF

Prompt: Would it be possible to embed the CRO/DTO addresses in the A2L for multi-ECU setups? / Is it possible for xcp-a2l to parse out DTO/CRO addresses from the elf itself? / Read from ELF

## Decisions

1. Config record: each XCP block emits a named, versioned `const` record in `.rodata`, marked `used`. `dk_blk_xcp_can_init` / `dk_blk_xcp_uart_init` read their settings from that record instead of immediate literals. One record type is shared by the TLC and coder paths.
2. Discovery: `xcp-a2l` looks up a fixed symbol name (`dk_xcp_transport_cfg`, an array with a count) and checks a magic value and a version field.
3. No record found: emit no `XCP_ON_*` block and don't fail. UART-only, no-XCP and old ELFs stay valid.
4. Malformed record (bad magic or version, CRO == DTO, ID out of range): `xcp-a2l` fails the build.
5. UART: the same mechanism emits `XCP_ON_SCI` (baud rate, framing).
6. Several XCP blocks: one `XCP_ON_*` per array entry inside the module `IF_DATA XCP`.
7. Bitrate is copied into the record, so `xcp-a2l` reads one symbol only.
8. `PROTOCOL_LAYER` is emitted from max_cto, max_dto and the firmware's timeouts, all stored in the record.
9. xcp-tools-rs changes are committed and pushed in `/projects/xcp-tools-rs` under its own rules. The user builds and installs the `.deb`.
10. All vendored copies (`_tlc`, `_coder`, xcp-tools-rs `server-c` if it is the upstream) change together and stay identical.
11. Tests: a Rust unit test in xcp-a2l with a fixture ELF, plus a MATLAB build test that checks `CAN_ID_MASTER` / `CAN_ID_SLAVE` / `BAUDRATE` against the block settings.
12. New requirements go into `reqs/sss/SSS-003_xcp_calibration_measurement.sdoc` (XCP-014 onward) and the test plan, in a commit before any code.
13. 29-bit IDs set bit 31 (0x80000000) in `CAN_ID_MASTER` / `CAN_ID_SLAVE`, per ASAM.
14. Record layout is big-endian (the target's byte order). `xcp-a2l` uses the ELF header's endianness.

## TODOs

- [x] Save this plan to `plans/`
- [x] Add requirements XCP-014.. (transport record in ELF, A2L XCP_ON_CAN/XCP_ON_SCI/PROTOCOL_LAYER, failure rules) and test plan entries
- [x] Define the `dk_xcp_transport_cfg` record type (header) in both runtime copies
- [x] Emit the record from the XCP CAN/UART blocks (TLC files and coder System objects) and read it in `dk_blocks.c` / `dk_xcp.c`
- [x] xcp-tools-rs: read the record from the ELF symbol table plus `.rodata` and emit `XCP_ON_CAN`, `XCP_ON_SCI` and `PROTOCOL_LAYER` in `client/xcp-a2l/src/emit.rs`
- [x] xcp-tools-rs: Rust fixture-ELF test (valid CAN, valid UART, extended ID, missing record, bad version)
- [x] MATLAB build test: HelloWorld2-style model with XCP on CAN, A2L IDs match the block settings (passed 2/2 with xcp-a2l built from xcp-tools-rs 1161dbe via DK_XCP_TOOLS; fails as expected with the installed pre-change `.deb`)
- [ ] Update the XCP docs (connection settings, multi-ECU notes)
