# Vendor example full verification reports

Each vendor example comparison (NXP C ELF against the Path B Simulink model ELF) gets a detailed
HTML report served from GitHub Pages. A report shows real round trip verification, not one shared
stimulus that only moves the user switches, potentiometer and LEDs.

## Decisions (user answers, 2026-12-23)

1. Report format: HTML under `docs/vendor/<group>/<Example>/report.html`, served by GitHub Pages,
   with screenshots or data snippets (plots as inline SVG, candump and XCP excerpts).
2. Content: stimulus script, run length, tolerances, per-check pass/fail table, plots, raw
   artifacts (candump logs, XCP CSV, SIL JSON, GDB transcripts), known differences.
3. Each example has its own stimulus aimed at its peripheral; the shared default is a fallback.
4. CAN frame counts and jitter are reported; IDs, DLC, payload and order are pass/fail.
5. CAN inputs include the handled frames and edge cases (unknown IDs, wrong DLC, extended IDs,
   bursts). Vendor and model must reject them the same way.
6. XCP measurement uses the signals the A2L defines.
7. XCP calibration is covered, with full traceability. GDB server (QEMU gdbstub, driven by
   `powerpc-unknown-eabi-lldb` since the system gdb has no PowerPC) steps the code and closes the
   round trip: write through XCP, read through GDB, and write through GDB, read through XCP.
8. Peripherals QEMU cannot model are marked NOT VERIFIABLE IN SIL with the reason.
9. Redo the 7 basics reports first. Every value is edited and verified two independent ways
   (devkit SIL harness `e200_sil.py`, and GDB/XCP).
10. Skip non-vendor entries: applications/20Square, Benchmark*, basics/Heartbeats-cursor,
    basics/TickBench, applications/XCP.
11. An example passes only when every check passes. A failing example gets a DFMEA table: what
    went wrong, why, and what must change to test it.
12. No MATLAB tests. MATLAB only generates code. Make/CMake, the devkit SIL, pyxcp, candump and
    cansend all run outside MATLAB, from Python and the shell.

13. Basics (2026-12-23): neither the vendor C ELFs nor the model ELFs of the 7 basics contain an
    XCP slave, and no basics A2L has a CHARACTERISTIC. The basics stay one to one; their two
    independent ways are the SIL harness and GDB on both ELFs, and each basics DFMEA records the
    missing XCP slave. XCP round trips start with the vendor examples that have XCP.

GDB at a lockstep boundary works (lldb `gdb-remote` reads `xTickCount = 499` at 500 ms on the
vendor Heartbeat ELF), but detaching lets the machine run about 36 ms past the boundary, so
time-tagged checks after a GDB probe use their own time base.

## Design

- `tools/sil_verify/` (Python, outside MATLAB):
  - `qemu_run.py`: start one QEMU (SIL socket, gdbstub socket, SocketCAN) for one ELF.
  - `can_io.py`: candump capture to a log file and cansend of the stimulus frames.
  - `gdb_probe.py`: lldb gdb-remote session: breakpoints, step, read and write symbols.
  - `xcp_probe.py`: pyxcp session from the A2L: connect, DAQ, upload, download.
  - `verify.py`: run one example's `verify.json` (stimulus, checks, signal map) on both ELFs.
  - `report.py`: HTML report and DFMEA from the run directory.
- Per example `examples/vendor/<group>/<Example>_coder/verify.json` holds the stimulus, checks,
  signal map (vendor symbol to model A2L name) and the NOT VERIFIABLE reasons.

## TODOs

- [x] Save this plan to `plans/` and commit it.
- [x] Add `session.py`: lockstep QEMU with SIL drive/sample, lldb gdb-remote probes, cansend and
      candump capture on a quiet vcanN (replaces the planned qemu_run, can_io and gdb_probe).
- [x] Add `xcp_link.py` (pyxcp master stepped in machine time) and the xcp_* probe ops in verify.py (pyxcp connect, DAQ, upload, download from the A2L).
- [x] Add `verify.py` (run verify.json on both ELFs, write results.json).
- [x] Add `report.py` (HTML report with plots, snippets and DFMEA).
- [x] Write verify.json for each of the 7 basics examples.
- [x] Run the 7 basics, commit reports under `docs/vendor/basics/`, link them from the index.
- [x] Record the DFMEA items that need model changes (for example no CHARACTERISTIC in any
      basics A2L, so XCP calibration has nothing to tune yet).

## XCP examples (user: "Start XCP examples", 2026-12-23)

No Path B remake exists yet for the XCP vendor examples, so each one is remade first. MATLAB only
generates code; the ELF and its A2L (xcp-a2l post-build) are built with CMake outside MATLAB.
The remake keeps the vendor's A2L names as exported globals, its CAN identifiers (CRO 0x7E0,
DTO 0x7E1, 500 kbit/s) and its 10 ms DAQ event, so one probe spec addresses both ELFs.

- [x] Remake applications/LED_Blink_XCP_MPC5744P as LED_Blink_XCP_MPC5744P_coder.
- [x] Verify and report LED_Blink_XCP_MPC5744P (XCP DAQ, XCP calibration with SIL and GDB checks).
- [x] Remake, verify and report FreeRTOS_XCP_MPC5744P (PASS 10/10: UART, CAN, XCP DAQ and calibration with debugger and SIL checks).
- [x] Remake, verify and report Turn_Signal_MPC5744P (PASS 10/10: stalk and hazard timing on the pins, sim_buttons, DAQ, period, on time and flash count round trips through XCP, debugger, CAN, UART and SIL).
- [x] Remake, verify and report Fault_Manager_MPC5744P (PASS 10/10: fault, healing, clear and open circuit timing on the pins, sim_buttons, DAQ of healing, cal_limit_high, cal_confirm_ms and fault count saturation round trips through XCP, debugger, CAN, UART and SIL; CMake and Make both build it).

## Basics results (2026-12-23, re-run on qemu-system-e200 e200-vle-v3 135c0af589)

PASS: Heartbeat (7/7), Hello_World_PLL (5/5).
FAIL with DFMEA: Blink5 (12/13) and Hello_World_FreeRTOS (8/9), SIUL2 MSCR written whole by the
Path B HAL (OBE|IBE) where the vendor keeps SMC/HYS and sets SRC; Hello_World_PLL_Interrupt (8/9),
the Path B runtime uses one 1 ms PIT0 tick with FRZ instead of the vendor's three PIT channels;
Hello_World (4/5), the Path B board init turns XOSC on and re-enters DRUN (MC_ME.GS, MC_CGM.SC_SS),
which the old qemu-system-ppc read as 0; HeartBeatCAN (6/7), the vendor eTimer PWM starts with
COMP2 = 0 and LENGTH = 1, so it never reaches COMP1 and the vendor green LED never changes (a vendor
defect, the model breathes it).
The QEMU harness defects found on the way are fixed in e200-vle-v3: a gdbstub resume no longer
releases lockstep (0489843411), the eTimer no longer arms its timer every count for a stuck
channel (cd85cc1798), and a breakpoint hit inside a harness quantum is reported to the debugger
(135c0af589); debugger probes now stop at exact machine times.
