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
- [x] Shared PIL protocol C with host unit tests (PIL-006, PIL-006-1, PIL-006-2).
- [x] Target-side driver C for core peripherals, syntax-checked for powerpc (HW-01..03, 05..07, DP-010-1).
- [x] Generator that emits S-Function C, block TLC and masks from the interface description.
- [x] Generated S-Functions and TLC for the core blocks; MEX build script (rtwmakecfg).
- [x] Library `devkit_MPC5744P_tlc.slx` built by script (LIB-001, LIB-002, slblocks).
- [x] `devkit_MPC5744P_init.m` and cleanup (LIB-003, LIB-003-1, LIB-003-2, DP-012-1).
- [x] `devkit_MPC5744P_package.m` with manifest (PKG-001, PKG-001-1).
- [x] Resource allocation check and resource report (DP-009, DP-009-1).
- [x] Tests: init, package, library, simulation, host SIL via GRT build, PIL protocol (ST-01..03, PK-02, PK-04).
- [ ] PIL host harness for CAN and UART, results PENDING (PIL-001..007, PT-01..04).
- [x] Coverage matrix with dispositions for every HW row and open-item table.

### Phase 2 (requested after the first merge to dev/mcp)

- [x] rtiostream adapters for PIL over UART and CAN on the shared protocol, target PIL main, host rtiostream library tested over a pty (PIL-002..006, OI-06).
- [x] Embedded Coder connectivity configuration and target registration for PIL-A-CAN and PIL-A-UART; board runs PENDING (PIL-001, PIL-002). Done: dk_pil_bridge (TCP to UART or CAN, host end-to-end test passes) and dk_tlc_register_pil (objects validate); a PIL run needs Embedded Coder, which is not licensed here, so it is PENDING.
- [ ] XCP discovery of Simulink.Parameter and test points with path-independent identifiers (XCP-001..004-2).
- [ ] XCP manifest and A2L generation resolved against a linked ELF, inventory check (XCP-009..011).
- [ ] XCP target integration and access enforcement with the vendored xcp-c server (XCP-005..008).
- [ ] Blocks for further HW rows: FlexPWM, eTimer capture, SPI, CRC, temperature sensor, SWT watchdog (HW-04, HW-05, HW-08, HW-10, HW-13).

## Results of this Build (2026-12-22)

`devkit_MPC5744P_tlc/tests/dk_tlc_run_all.m` passes on the authoring host: 20 MATLAB tests
(tInit 5, tPackage 6, tSil 6, tCoverage 3) and 3 C test programs (host drivers, PIL protocol,
serial PIL over a pseudo-terminal), plus PowerPC compile checks of the target drivers and block C.
Nothing was run on a board. "Host SIL" below means a Simulink Coder GRT executable of the
generated code linked with the host drivers, not Embedded Coder SIL mode.

## Open items

| ID | Item | Blocks |
|---|---|---|
| OI-01 | Shared sources live in `devkit_MPC5744P_tlc/shared/` per the session brief; LIB-001-1 wants a root location outside both targets. Move when Path B merges. | LIB-001-1 |
| OI-02 | No Embedded Coder license: ERT code generation, Embedded Coder SIL mode, target connectivity and PIL integration cannot run here. The ERT-derived STF parses and stops at the license check. | DP-012, SIL-001, PIL-001..003, ST-01..04 in ERT |
| OI-03 | No pinned PowerPC e200 VLE LLVM toolchain, linker script, startup code, EWL/newlib or FreeRTOS in the repo (`third_party/e200_ewl2` is empty). Toolchain registration, ELF builds and reproducibility checks are open. | DP-012, DP-012-2, DP-012-5 |
| OI-04 | MPC5744P register addresses and bit fields in `dk_mpc5744p_regs.h` were written from memory and are unverified against the reference manual; clock values assumed. | HW-01, HW-03, HW-05..07 |
| OI-05 | Rev E board aliases (RGB LED, switches, potentiometer, OpenSDA UART, CAN transceiver routes) are unverified against the schematic; all routes classed `unknown`. | HW-02, DP-006, DP-007, DP-007-1 |
| OI-06 | Embedded Coder PIL: rtiostream adapters over the shared PIL protocol, `rtw.connectivity` configuration and target-side PIL main are not written. Protocol, host serial and SocketCAN transports exist and pass host tests. | PIL-001..007 |
| OI-07 | Physical PIL and bench evidence: PT-01..PT-04 in PIL-A-CAN and PIL-A-UART, VT-03, VT-04, VT-06 are PENDING; they need the board. | PT-01..04, VT-03/04/06 |
| OI-08 | Annex A XCP (XCP-000..011, AT-01..08, DP-013): `third_party/xcp-c` is present but no discovery, A2L, manifest or target integration is implemented. | XCP-*, AT-*, DP-013, VT-05 |
| OI-09 | HW rows without blocks: HW-04, HW-08..HW-15 and the open features of HW-01/03/05/06/07 (see coverage matrix rows with disposition `open`). Includes HW-04-1, HW-11-1, HW-12-1, HW-13-1, HW-15-1. | HW-* |
| OI-10 | Interrupt and DMA modes, WCET bounds per ISR. Drivers are polling only. | DP-010, DP-010-2, HW-11 |
| OI-11 | MISRA C:2012 analysis report, static analysis, third-party license list, traceability report generator. | DP-012-4, DP-015-3, DP-016-3, VT-07 |
| OI-12 | Path B pairing: block ID map lists assumed Path B paths; DP-002 rebinding tool, VT-01, VT-02, DP-014 paired comparison and DP-004 equivalence need Path B. | DP-002, DP-002-1, DP-004, DP-014, VT-01, VT-02 |
| OI-13 | MATLAB smart indent used `indentcode` (MATLAB's own indenter) because the Editor API is unavailable in this MATLAB session. | rule matlab-indent |
| OI-14 | PK-01 clean-profile install and PK-03 upgrade path were exercised only as install, reinstall and uninstall in the same session. | PK-01, PK-03 |
| OI-15 | R2018a (MATLAB 9.4) is the toolbox minimum (user decision, 2026-12-22, replacing R2018b). Init accepts 9.4 and later; .slx files are exported with exportToVersion R2018A; MinimumMatlabRelease is R2018a. R2018a run on 2026-12-22 (/opt/MATLAB/R2018a, 9.4.0.813654): init, cleanup, opening the library and example, and the S-Function MEX build pass. Suite: 12 passed, 8 skipped (tPackage needs R2023a+, two tInit assumptions), 1 failed (tDiagnostics, uncatalogued runtime:make ID, fixed in 262a2cd and not rerun). Fixes the run needed: readtable without VariableNamingRule, sim with ReturnWorkspaceOutputs, dk_set_params committed. Packaging needs R2023a+, is a maintainer step and fails early with package:releaseTooOld. PIL registration needs the target framework and fails with pil:noTargetFramework without it. | PKG-001 |

## Requirement disposition (Path A)

Implemented with a passing host test: DP-001 (12 blocks), DP-003, DP-004-1, DP-005, DP-005-1,
DP-009, DP-009-1, DP-011, DP-012-1, DP-012-6 (Linux only declared), DP-015-2, DP-016-1, DP-016-2,
HW-02-1, LIB-001, LIB-002, LIB-003, LIB-003-1, LIB-003-2, PKG-001, PKG-001-1, SIL-002, SIL-002-1,
SIL-003 (host part), SIL-003-1, PIL-006, PIL-006-1, PIL-006-2, ST-01, ST-02, ST-03, ST-04 (host part),
PK-02, PK-04, VT-08 (coverage part).

Implemented, verification PENDING: DP-010, DP-010-1 (no heap in shared C; no build memory
summary yet), DP-012 (STF only), DP-012-3 (shared C only), DP-015-1 (semver enforced in packaging),
HW-01, HW-02, HW-03, HW-05, HW-06, HW-07 (core features), PIL-002 (target settings), PIL-003,
PIL-004, PIL-005, PIL-007 (resource check covers CAN IDs and UART instances), PK-01, PK-03.

Open, see table above: DP-002, DP-002-1, DP-004, DP-006, DP-007, DP-007-1, DP-008, DP-010-2,
DP-012-2, DP-012-4, DP-012-5, DP-013, DP-014, DP-015, DP-015-3, DP-016, DP-016-3, HW-04, HW-04-1,
HW-08..HW-15 and their derived rows, LIB-001-1, SIL-001 (CAN/UART PIL), PIL-001, PT-01..PT-04,
VT-01..VT-07, XCP-000..XCP-011, AT-01..AT-08.

DP-015-4: no functional safety claim is made; commit ASIL fields say UNASSESSED.
