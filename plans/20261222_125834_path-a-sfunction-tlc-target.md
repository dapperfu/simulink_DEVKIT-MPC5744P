# Path A: S-Function and TLC target for DEVKIT-MPC5744P

Implements Path A (Level-2 C MEX S-Function + block TLC) of `reqs/` per
`plans/00_DEVKIT-MPC5744P-Dual-Path-v1.2.md`. Path B (`devkit_MPC5744P_coder/`)
is built by a parallel session and is not touched here.

## Environment found (2026-12-22)

| Item | State | Effect |
|---|---|---|
| MATLAB | R2026b Update 3 via MATLAB MCP | All MATLAB work goes through MCP |
| Simulink Coder | licensed | GRT code generation and host build available |
| Embedded Coder | **not licensed** | ERT, Simulink SIL/PIL modes, target connectivity unavailable here |
| Host C compiler | gcc (MEX), clang 18 | MEX and host SIL builds |
| PowerPC e200 VLE LLVM | not installed (clang 18 has ppc32, no VLE) | Target builds open; drivers syntax-checked with `--target=powerpc-eabi` |
| Board, SocketCAN, OpenSDA | not present | PIL and bench tests PENDING |

## Questions and the defaults chosen

The plan rule asks for at least 10 questions. The user cannot be reached from this
session, so each has a default that this Build follows. Answers can change them.

1. LIB-001-1 asks for shared sources outside both target folders; the session brief
   asks for them inside `devkit_MPC5744P_tlc/` for now. Default: `devkit_MPC5744P_tlc/shared/`,
   self-contained so it can be moved to a root location or vendored by Path B. Open item OI-01.
2. Embedded Coder is not licensed. Default: host SIL uses a GRT build of the generated
   code linked against host drivers (SIL-002-1 link-time substitution); Simulink SIL mode is OI-02.
3. One S-Function per block, or one generic S-Function? Default: one MEX per block
   (`sfun_dk5744p_<block>`), generated from the interface description, so MEX names stay distinct (LIB-002).
4. Where does the block interface description (DP-004-1) live? Default:
   `shared/blocks/devkit_blocks.json`, one file, versioned with `schema_version`.
5. Block ID format (DP-002-1)? Default: `DK-<NNNN>`, never reused; map file `shared/blocks/block_id_map.json`.
6. Diagnostic identifier namespace (DP-016-2)? Default: `devkit_MPC5744P:<area>:<condition>`, shared by both paths.
7. PIL protocol frame (PIL-006-1)? Default: SYNC 0xA5 0x5A, version, type, sequence (u16),
   length (u16), payload, CRC-16/CCITT-FALSE; CAN transport segments it ISO-TP-like with a
   fragment index. Default timeouts: response 500 ms, retries 3, connect 2000 ms.
8. Test vector format (SIL-003-1)? Default: CSV with a `# dkvec v1` header, columns `t_s,block_id,signal,value`.
9. Package version for a development build? Default `0.1.0`, identity GUID fixed in
   `devkit_MPC5744P_package.m`, `-dev` packages allowed with empty Path B shell.
10. Which core peripherals first? Default: SIUL2 GPIO in/out, board LED/switch/pot aliases,
    ADC, PIT, STM, FlexCAN, LINFlexD UART. Remaining HW rows are open items with a disposition.
11. Supported releases (DP-012-1)? Default: R2026b only, Linux host only (DP-012-6).
12. Coverage matrix format (DP-005-1)? Default: CSV `shared/coverage/coverage_matrix.csv` with a JSON schema
    and a MATLAB checker; rows only for features with a known disposition, the rest `open`.

## TODOs

- [x] Save this plan to `plans/` and commit it.
- [x] Shared data: block interface description, block ID map, diagnostic catalog (DP-004-1, DP-002-1, DP-016-2).
- [x] Shared host driver C interface and host implementation with trace and fault injection (DP-011, SIL-002-1).
- [ ] Shared PIL protocol C with host unit tests (PIL-006, PIL-006-1, PIL-006-2).
- [ ] Target-side driver C for core peripherals, syntax-checked for powerpc (HW-01..03, 05..07, DP-010-1).
- [x] Generator that emits S-Function C, block TLC and masks from the interface description.
- [x] Generated S-Functions and TLC for the core blocks; MEX build script (rtwmakecfg).
- [x] Library `devkit_MPC5744P_tlc.slx` built by script (LIB-001, LIB-002, slblocks).
- [x] `devkit_MPC5744P_init.m` and cleanup (LIB-003, LIB-003-1, LIB-003-2, DP-012-1).
- [x] `devkit_MPC5744P_package.m` with manifest (PKG-001, PKG-001-1).
- [ ] Resource allocation check and resource report (DP-009, DP-009-1).
- [ ] Tests: init, package, library, simulation, host SIL via GRT build, PIL protocol (ST-01..03, PK-02, PK-04).
- [ ] PIL host harness for CAN and UART, results PENDING (PIL-001..007, PT-01..04).
- [ ] Coverage matrix with dispositions for every HW row and open-item table.

## Open items

Filled in as the Build proceeds; see the final section of this file.
