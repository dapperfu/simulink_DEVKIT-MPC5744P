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
- [ ] Library generator and `devkit_MPC5744P_coder.slx` (LIB-002).
- [ ] ERT-derived target configuration with PIL transport selection (DP-012, PIL-002).
- [ ] Rebind tool reading the block ID map (DP-002, DP-002-1).
- [ ] Unit tests: interfaces vs classes, resource conflicts, setup/cleanup, simulation vs host build (ST-01, ST-02, ST-03 host part).
- [ ] PIL protocol and host/target transport harness for CAN and UART (PIL-001..PIL-007), result PENDING.
- [ ] Example model (VT-04 shape) and requirement disposition table.

## Requirement disposition

Filled in at the end of this session (section below).
