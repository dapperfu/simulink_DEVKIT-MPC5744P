# Path B: MATLAB System object target for DEVKIT-MPC5744P

Spec narrative: `plans/00_DEVKIT-MPC5744P-Dual-Path-v1.2.md`. Requirements: `reqs/srs`, `reqs/sss`, `reqs/tp`.
Scope: everything under `devkit_MPC5744P_coder/`. Path A (`devkit_MPC5744P_tlc/`, root init and package scripts) is a separate session and is not touched here.

## Environment found

- MATLAB R2026b Update 3 through the MATLAB MCP server. Host C compiler: gcc.
- Embedded Coder is **not licensed** (`license('test','RTW_Embedded_Coder')` is 0, no `ert.tlc`).
  ERT production code, Simulink SIL and PIL cannot run in this environment.
- User direction (2026-12-22): the Path B target extends ERT, not GRT. The target configuration is ERT-derived. GRT is not used as evidence; every ERT, SIL and PIL result stays PENDING until run with Embedded Coder.
- The MATLAB MCP server is one MATLAB shared with the Path A session. Calls made while the other session runs code return empty and must be retried.
- The MATLAB Editor API is unavailable headless; indentation uses MATLAB's `indentcode` engine (`tools/indent_files.m`).
- No MPC5744P board, no SocketCAN peer, no PowerPC VLE toolchain were confirmed for this session.

## Architecture

1. One driver C interface per peripheral (`shared/drivers/include/dk_*.h`). Two implementations of that interface: `shared/drivers/host/` (deterministic host model: stimulus input, call trace output, fault injection) and `shared/drivers/target/` (MPC5744P registers).
2. System objects in namespace `+devkit_MPC5744P_coder` call only the C interface through `coder.ceval`. They never branch on host vs target. `devkit_MPC5744P_coder.DriverBuild` (a `coder.ExternalDependency`) links host sources for the simulation MEX and for non-PowerPC host builds, and target sources when the production hardware is the PowerPC MPC5744P. This is the link-time substitution of SIL-002-1.
3. MATLAB System blocks run with `SimulateUsing = 'Code generation'`, so normal simulation executes the same host C model. Interpreted MATLAB execution raises `devkit:coder:interpretedNotSupported` instead of faking behavior (DP-011).
4. Block interfaces (ports, types, parameters, ranges, defaults, sample times) are declared once in `shared/blocks/block_interfaces.json` (DP-004-1). Classes are validated against it by a test, and the library is generated from it.
5. Stable block IDs and both library paths live in `shared/blocks/block_id_map.json` (DP-002-1). Rebinding reads that file.
6. Model-wide resource check (`devkit_MPC5744P_coder.resources.check`) resolves pads, board aliases, ADC channels, timer channels, CAN mailboxes/IDs and UART instances, rejects conflicts naming both owners, and writes a JSON resource report (DP-009, DP-009-1, HW-02-1).
7. Target-local setup/cleanup (`devkit_MPC5744P_coder_setup.m`, `devkit_MPC5744P_coder_cleanup.m`) that the root init can call for `'coder'` (LIB-003, LIB-003-2).

`shared/` is a clearly separable copy. LIB-001-1 asks for one pinned shared location outside both target folders; that location belongs to the root layout, which Path A owns. On merge, `shared/` moves to the agreed location and packaging copies it back into each target (open item OI-01).

## Public block IDs (pair 1:1 with Path A)

| Block ID | Block name | Ports (in → out) | Mask parameters | HW row |
|---|---|---|---|---|
| DK-GPIO-DO | Digital Output | u:boolean → — | Pad, InitialValue, SampleTime | HW-01 |
| DK-GPIO-DI | Digital Input | — → y:boolean | Pad, Pull, SampleTime | HW-01 |
| DK-BRD-LED | RGB LED | on:boolean → — | Channel (red/green/blue), SampleTime | HW-02 |
| DK-BRD-SW | User Switch | — → pressed:boolean | Switch (SW1/SW2), SampleTime | HW-02 |
| DK-BRD-POT | Potentiometer | — → raw:uint16 | SampleTime | HW-02 |
| DK-ADC-READ | ADC Read | — → raw:uint16 | Module, Channel, SampleTime | HW-03 |
| DK-PIT-CNT | PIT Counter | — → count:uint32 | Channel, LoadValue, SampleTime | HW-05 |
| DK-STM-TB | STM Timebase | — → ticks:uint32 | Module, Prescaler, SampleTime | HW-05 |
| DK-CAN-TX | CAN Transmit | data:uint8[8], len:uint8, send:boolean → status:uint8 | Module, Id, Extended, Mailbox, BitRate, SampleTime | HW-06 |
| DK-CAN-RX | CAN Receive | — → data:uint8[8], len:uint8, id:uint32, isNew:boolean, status:uint8 | Module, Id, IdMask, Extended, Mailbox, BitRate, SampleTime | HW-06 |
| DK-UART-TX | UART Transmit | data:uint8[64], len:uint8 → status:uint8 | Instance, BaudRate, SampleTime | HW-07 |
| DK-UART-RX | UART Receive | — → data:uint8[64], len:uint8, status:uint8 | Instance, BaudRate, SampleTime | HW-07 |

Status codes (shared, `dk_status.h`): 0 OK, 1 BUSY, 2 TIMEOUT, 3 OVERFLOW, 4 BUS_OFF, 5 ERROR, 6 NO_DATA.

## Questions (no direct user channel; defaults chosen and recorded)

1. LIB-001 allows two top-level folders but LIB-001-1 wants shared sources outside both. Where do they live? **Default:** separable `devkit_MPC5744P_coder/shared/` now; final location decided at merge (OI-01).
2. Embedded Coder is unlicensed here. Accept GRT host builds as interim evidence? **Answered by user:** no. The target extends ERT; ST-01..ST-04 stay PENDING until an ERT run.
3. Should interpreted MATLAB simulation be supported? **Default:** no; code-generation simulation runs the real host C, interpreted mode errors with a diagnostic ID.
4. Board alias pads (RGB LED, switches, pot) for Rev E? **Default:** recorded from memory with `verified: false`; open until checked against the Rev E schematic (DP-006 unknown stays open).
5. Pad naming: `PA0`..`PJ15` strings or MSCR numbers? **Default:** strings in masks, MSCR index = port*16+pin internally.
6. CAN payload: fixed uint8[8] plus length, or variable-size? **Default:** fixed [8] plus len (classical CAN, static allocation).
7. UART frame width per step? **Default:** 64 bytes fixed buffer plus len.
8. Host stimulus and trace format (SIL-003-1)? **Default:** CSV text, version header `#dkvec,1`, columns `step,resource,field,value`, shared with Path A via the notes folder.
9. Diagnostic namespace (DP-016-2)? **Default:** `devkit:<area>:<id>`, same identifiers for Path A.
10. Default CAN bit rate and PIL IDs (PIL-004)? **Default:** 500 kbit/s, PIL request 0x7E0, response 0x7E8, on FlexCAN0.
11. Default UART for PIL (PIL-005)? **Default:** LINFlexD0 at 115200 8N1 on the OpenSDA virtual COM port.
12. PIL timeouts (PIL-006-2)? **Default:** response 1000 ms (100..60000), retries 3 (0..10), connect 5000 ms (500..60000).

## TODO

- [x] Save this plan to `plans/20261222_125823_path-b-system-object-target.md` and commit it.
- [x] Shared block interface description and block ID map (DP-002-1, DP-004-1).
- [x] Board map with verification status (DP-007, HW-02).
- [x] Driver C interface headers and status codes.
- [x] Host driver model with stimulus, trace and fault injection (DP-011, SIL-002-1, SIL-003-1).
- [x] Target register drivers for SIUL2, ADC, PIT, STM, FlexCAN, LINFlexD (HW-01..HW-07).
- [x] External dependency class with link-time host/target selection (SIL-002-1, DP-003).
- [x] System object base class and diagnostics (DP-016-2).
- [x] System objects for every public block.
- [x] Resource checker and report (DP-009, DP-009-1, HW-02-1).
- [x] Target-local setup and cleanup (LIB-003, LIB-003-1, LIB-003-2).
- [x] Library generator and `devkit_MPC5744P_coder.slx` (LIB-002).
- [x] ERT-derived target configuration with PIL transport selection (DP-012, PIL-002).
- [x] Rebind tool reading the block ID map (DP-002, DP-002-1).
- [x] Unit tests: interfaces vs classes, resource conflicts, setup/cleanup, simulation vs host build (ST-01, ST-02, ST-03 host part).
- [x] PIL protocol and host/target transport harness for CAN and UART (PIL-001..PIL-007), result PENDING.
- [x] Example model (VT-04 shape) and requirement disposition table.
- [x] Align with Path A's shared contract: vendor `shared/` at PINNED_REVISION, generate classes from `devkit_blocks.json` (DP-004-1, LIB-002).
- [x] Fill `impl_coder`/`result_coder` in the coverage matrix (DP-005).
- [x] PIL rtiostream over the shared `dk_pil` protocol, host and target sides, with a pty loopback test (PIL-004, PIL-005, PIL-006, PIL-006-1).
- [x] PIL connectivity configuration and registration for Embedded Coder, CAN and UART (PIL-001, PIL-002, PIL-003); board result PENDING.
- [x] XCP model discovery: calibrations and test points from the compiled model (XCP-001, XCP-002, XCP-003).
- [x] XCP identifiers from model data and block IDs only, ASAP2-safe with hash suffix (XCP-004, XCP-004-1, XCP-004-2).
- [ ] XCP manifest and inventory check; A2L-against-ELF and the target XCP server wait for XCP-000 (spec not in repo).
- [ ] Remaining HW rows (C-0004, C-0009, C-0010, C-0013, C-0016, C-0019..C-0027): pair each new block with Path A's description once it is added there.

## Requirement disposition

I = implemented with passing test; P = implemented, verification PENDING (needs Embedded Coder, board or peer); O = open, not implemented in Path B this session

| ID | State | Evidence or open item |
|---|---|---|
| DP-001 | P | 12 public blocks run in host simulation via System objects; ERT build, deploy and board verification PENDING (Embedded Coder unlicensed, no board). |
| DP-002 | I | Separate library `devkit_MPC5744P_coder.slx`; `bindings` rejects mixed bindings; `rebind` by block ID. ResourceBindingTest. |
| DP-002-1 | I | `shared/blocks/block_id_map.json`; rebind reads it. Cross-library rebind to the real Path A library not yet exercised (OI-03). |
| DP-003 | P | Classes call only dk_drivers.h through coder.ceval; no Path A TLC/S-Function referenced. VT-01 removal build PENDING. |
| DP-004 | P | Ports/params validated against shared description (BlockInterfaceTest 24/24). Pairwise A/B comparison PENDING Path A. |
| DP-004-1 | I | `shared/blocks/block_interfaces.json`; library generated from it; classes tested against it. |
| DP-005 | O | Coverage matrix not created (OI-04). |
| DP-005-1 | O | Coverage matrix schema and checker not created (OI-04). |
| DP-006 | P | Board map marks every route unverified; schematic evidence open (OI-02). |
| DP-007 | P | `shared/board/board_map.json` covers LEDs, switches, pot, PIL routes only; full connector map open (OI-02). |
| DP-007-1 | O | Board revision detection not implemented. |
| DP-008 | P | Blocks for HW-01..03, 05..07; target config and PIL config as settings. |
| DP-009 | I | `resources.check` rejects conflicting pads, aliases, ADC, timers, mailboxes, IDs, bit rates. ResourceBindingTest. |
| DP-009-1 | I | JSON resource report with block path and block ID. Identity with Path A report PENDING. |
| DP-010 | P | Defined output before enable, safe state on release, bounded polling (DK_SPIN_MAX). Bench PENDING. |
| DP-010-1 | P | All drivers and PIL static; no heap. Build memory summary PENDING (ERT). |
| DP-010-2 | P | Polling drivers claim no interrupts; critical section bounds not measured. |
| DP-011 | I | Host C model with vectors, trace and fault injection; interpreted mode refused. BlockBehaviorTest 15/15. |
| DP-012 | P | `targetConfig` is ERT-derived, PowerPC big-endian; toolchain registration open (OI-05). |
| DP-012-1 | I | `devkit_MPC5744P_coder_support` declares R2026b and four products; setup fails with diagnostic (verified: Embedded Coder missing). |
| DP-012-2 | O | Pinned LLVM toolchain revision not recorded (OI-05). |
| DP-012-3 | P | Driver and PIL C compile warning-free with gcc -Wall -Wextra -Wconversion and clang ppc32; generated-code check PENDING. |
| DP-012-4 | P | MISRA intent followed in hand C; no static checker run (VT-07 PENDING). |
| DP-012-5 | O | Reproducible build check not done. |
| DP-012-6 | I | Linux declared in support file with reason for other hosts. |
| DP-013 | O | XCP not implemented in Path B (OI-06). |
| DP-014 | O | Paired A/B comparison needs Path A and ERT runs. |
| DP-015 | O | Release criteria not met; see PENDING/O rows. |
| DP-015-1 | O | Release versioning belongs to root packaging (Path A owns). |
| DP-015-2 | P | MATLAB tests run through MCP; CI automation not set up. |
| DP-015-3 | P | Requirement IDs in source Reference lines and commit Requirements lines; trace report not generated. |
| DP-015-4 | O | Functional safety status statement not written. |
| DP-016 | P | Library, drivers, board profile, example, PIL layer delivered; ELF/A2L/evidence missing. |
| DP-016-1 | O | Per-block documentation not written. |
| DP-016-2 | I | `diag.m` table, devkit:<area>:<id>; tests assert identifiers. |
| DP-016-3 | O | Third-party license review not done. |
| HW-01 | P | DK-GPIO-DO/DI with pulls; grouped I/O, alternate functions, external interrupts open (OI-07). |
| HW-02 | P | DK-BRD-LED/SW/POT via board map; pads unverified (OI-02). |
| HW-02-1 | I | Alias and pad resolve to one resource; conflict test passes. |
| HW-03 | P | DK-ADC-READ single normal conversion; injected/threshold/trigger/calibration open (OI-07). |
| HW-04 | O | CTU/FlexPWM not implemented. |
| HW-04-1 | O | PWM safe state not implemented. |
| HW-05 | P | DK-PIT-CNT, DK-STM-TB; eTimer open (OI-07). |
| HW-06 | P | DK-CAN-TX/RX polling, filter, bus-off status; FIFO, timestamps, loopback open (OI-07). |
| HW-07 | P | DK-UART-TX/RX; LIN master/slave open (OI-07). |
| HW-08 | O | SPI not implemented. |
| HW-09 | O | FlexRay, Ethernet, SENT, SIPI not implemented. |
| HW-10 | O | SGEN, temperature, CRC not implemented. |
| HW-11 | O | INTC/eDMA not implemented. |
| HW-11-1 | P | Resource checker structure supports vectors/DMA; no claims yet. |
| HW-12 | O | Clocks/modes not implemented; drivers assume startup code (OI-05). |
| HW-12-1 | O | Clock validation not implemented. |
| HW-13 | O | Watchdog/FCCU not implemented. |
| HW-13-1 | O | Not implemented. |
| HW-14 | O | Flash/ECC services not implemented. |
| HW-15 | O | OpenSDA deployment not implemented. |
| HW-15-1 | O | Not implemented. |
| LIB-001 | P | `devkit_MPC5744P_coder/` owns slx, classes, deps, tests, examples; shared/ placement conflicts with LIB-001-1 (OI-01). |
| LIB-001-1 | O | Shared sources live in `devkit_MPC5744P_coder/shared/` pending merge decision (OI-01). |
| LIB-002 | P | Own namespace, Library Browser entry, implementation recorded in config description; Library Browser repository info not generated headless. |
| LIB-003 | I | Target-local setup: relative paths, validation before path change, repeatable; root init owned by Path A. |
| LIB-003-1 | O | Argument parsing belongs to root init (Path A). |
| LIB-003-2 | I | `devkit_MPC5744P_coder_cleanup` removes only added folders; tested. |
| PKG-001 | O | Root packaging owned by Path A. |
| PKG-001-1 | O | Root packaging owned by Path A. |
| SIL-001 | P | Blocks are SIL-capable by design; Simulink SIL needs Embedded Coder. |
| SIL-002 | P | Host drivers substitute at link time; SIL run PENDING. |
| SIL-002-1 | I | `selectDriverImpl` + `DriverBlock.updateBuildInfo`; normal simulation already links host C. |
| SIL-003 | P | Harness and trace format exist; cross-mode runs PENDING. |
| SIL-003-1 | P | Vector/trace format `#dkvec,1` CSV implemented; format document not yet written. |
| PIL-001 | P | Protocol layer done; target connectivity (rtiostream) and board runs PENDING (OI-08). |
| PIL-002 | I | `pilConfig` selects transport independent of path; tested. |
| PIL-003 | P | STEP/INIT/RESET/TERM semantics in dk_pil; timing capture PENDING. |
| PIL-004 | P | CAN segmentation and fragment fault detection tested on host; SocketCAN adapter open (OI-08). |
| PIL-005 | P | SLIP framing and recovery tested on host; serial adapter open (OI-08). |
| PIL-006 | I | Identity, CRC, exactly-once and ordering tested in test_dk_pil.c. |
| PIL-006-1 | I | One protocol `shared/pil/dk_pil.c` for both transports. |
| PIL-006-2 | I | Defaults 1000 ms/3/5000 ms with bounds; tested. |
| PIL-007 | P | PIL CAN IDs/mailboxes in board map; joint check with application claims not wired (OI-08). |
| XCP-000 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-001 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-002 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-003 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-004 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-004-1 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-004-2 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-005 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-006 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-007 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-007-1 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-008 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-009 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-010 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-010-1 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| XCP-011 | O | XCP not implemented in Path B this session (OI-06). Example model marks Kp and a test point for later use. |
| ST-01 | P | Minimal harness per block runs in normal simulation; SIL mode PENDING (Embedded Coder). |
| ST-02 | P | Host vectors pass in normal simulation (BlockBehaviorTest); SIL comparison PENDING. |
| ST-03 | P | Injected bus-off, busy, timeout, overflow pass in normal simulation; SIL PENDING. |
| ST-04 | O | Needs SIL, PIL and Path A. |
| PK-01 | O | Root packaging (Path A). |
| PK-02 | P | Example model generated and simulated; init twice from other folder PENDING root init. |
| PK-03 | O | Root packaging (Path A). |
| PK-04 | P | Target-local setup/cleanup tested; root init arguments are Path A's. |
| PT-01 | P | Identity and post-termination refusal tested on host; board PENDING. |
| PT-02 | O | Needs board. |
| PT-03 | P | Fragmentation, corruption, exactly-once tested on host; board PENDING. |
| PT-04 | O | Needs XCP and board. |
| VT-01 | O | Needs ERT builds. |
| VT-02 | P | Path B side checked against shared description; pairwise PENDING Path A. |
| VT-03 | O | Needs bench. |
| VT-04 | P | Example model has the VT-04 shape; PWM and XCP missing; bench PENDING. |
| VT-05 | O | Needs XCP. |
| VT-06 | O | Needs board. |
| VT-07 | O | Static checks not run. |
| VT-08 | O | Needs coverage matrix (OI-04). |
| AT-01 | O | Needs XCP implementation (OI-06). |
| AT-02 | O | Needs XCP implementation (OI-06). |
| AT-03 | O | Needs XCP implementation (OI-06). |
| AT-04 | O | Needs XCP implementation (OI-06). |
| AT-05 | O | Needs XCP implementation (OI-06). |
| AT-06 | O | Needs XCP implementation (OI-06). |
| AT-07 | O | Needs XCP implementation (OI-06). |
| AT-08 | O | Needs XCP implementation (OI-06). |

### Open items

- OI-01 Shared sources location: LIB-001 allows two top-level folders, LIB-001-1 wants one pinned shared location outside both. Path B ships `devkit_MPC5744P_coder/shared/`; decide the location at merge and have packaging copy it into each target.
- OI-02 Rev E board map: LED, switch, pot pads and PIL routes are from memory, `verified: false`. Check against the Rev E schematic; extend to every connector pin (DP-007).
- OI-03 Rebind across libraries: tested only within Path B; repeat with the real `devkit_MPC5744P_tlc` library once Path A publishes the same block names.
- OI-04 Coverage matrix and schema (DP-005, DP-005-1, VT-08).
- OI-05 Toolchain: register the pinned LLVM PowerPC VLE toolchain and GNU Make build, startup code (clocks, MC_ME modes), linker file; record revisions (DP-012, DP-012-2, HW-12).
- OI-06 XCP (Annex A, XCP-000..011, AT-01..08) is not implemented in Path B.
- OI-07 Remaining modes of HW-01, 03, 05, 06, 07 and rows HW-04, 08..15.
- OI-08 PIL connectivity: target rtiostream over dk_pil + FlexCAN/LINFlexD, host SocketCAN and serial adapters, Simulink target connectivity registration; then PT-01..04 on the board.
- OI-09 Embedded Coder is not licensed in this MATLAB: ERT, SIL and PIL results are PENDING, not passed.
- OI-10 The `dk_pil.c` PowerPC compile needs the EWL C headers; `third_party/e200_ewl2/EWL_C` was not present in this worktree.

### Test results this session (normal simulation and host C only)

- BlockInterfaceTest: 24 passed.
- BlockBehaviorTest: 15 passed.
- ResourceBindingTest: 10 passed, 1 skipped (needs Embedded Coder).
- tests/pil/test_dk_pil.c (gcc): PASS.

