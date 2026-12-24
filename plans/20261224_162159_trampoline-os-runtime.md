# TrampolineOS runtime on the Coder and TLC paths

Prompt: In addition to bare metal, and freeRTOS, both paths shall support TrampolineOS (in third-party). Download tools in README within matlab and expand them to generate the OIL. Shall work with XCP server and all peripherals. Like with other builds, shall have a Cmake and Makefile for the _rtw, and the _rtw shall be buildable both cloned as its own repo and within a larger repo. Generate plans, and implement.

## Goal

`Runtime` gets a third value, `trampoline`, next to `baremetal` and `freertos`, on both the Coder path (`targetConfig.m`) and the TLC path (the rtwoption popup). With it selected, code generation:

1. makes sure `goil` is present: MATLAB downloads `goil-linux-64.zip` from the link in `third_party/trampoline-e200/README.md`, checks the MD5 given there, and unzips it to `build/tools/goil/`;
2. writes `<model>.oil` from the model (one task per rate, a counter fed by a PIT channel, one ISR2 per peripheral interrupt the model uses);
3. runs goil on it and copies the generated `tpl_*` kernel configuration into `_rtw`;
4. builds ELF, HEX and A2L through `runtime.mk`, with the same XCP server and peripheral drivers as the other runtimes.

The `_rtw` folder keeps its Makefile and CMakeLists.txt and builds without MATLAB or goil, both as a clone of its own and in place in this repo.

## Findings

- `third_party/trampoline-e200` has MPC5744P requirements (`reqs/`, SRS001–SRS018) but no `machines/ppc/mpc5744p` port.
- The existing `machines/ppc` assembly is Book-E. The MPC5744P core, e200z4251n3, executes VLE only, so the port needs VLE assembly for context switch, system call, interrupt entry and startup.
- `runtime.mk` is the one source list per runtime. A `trampoline` branch in it reaches both paths and the export.

## Answers to the planning questions

1. Port location: in the `trampoline-e200` submodule (`machines/ppc/mpc5744p`, goil templates `config/ppc/mpc5744p`), committed and pushed there, then the submodule pointer is bumped here.
2. goil: download from the README link and verify its MD5. No source build fallback.
3. Ordering: in parallel with the standalone-export plan (`20261224_154841`). Trampoline adds its files to `runtime.mk` so the export picks them up when it lands.
4. OIL: generated from the model at code generation.
5. Rates: one basic task per Simulink rate, rate-monotonic priority, one alarm per task on a shared counter.
6. Tick: a PIT channel at the base rate drives the system counter.
7. Safety features in v1: stack monitoring and the SWT watchdog. Memory protection (SC3) is out of scope.
8. Interrupts: each peripheral vector the model uses (FlexCAN, LINFlexD, ADC, eTimer, PIT for XCP) is an ISR2 in the generated OIL. The ISR2 calls the existing driver handler.
9. Standalone: MATLAB runs goil. `_rtw` gets the OIL and the generated `tpl_*` files. make and CMake only compile them.
10. Examples: Trampoline variants of HelloWorld2 (LED and CAN) and LED_Blink_XCP, on both paths.
11. Verification: build-only (ELF/HEX/A2L and a standalone clone build) plus a QEMU SIL boot checking LED, CAN and XCP.

## Decisions

1. Mechanism and policy are split. `dkGoilFetch.m` only fetches and verifies goil. `dkOilEmit.m` only turns a model description struct into OIL text. `dkTrampolineGen.m` runs goil and copies its output. `dk_add_runtime.m` calls the three.
2. The goil URL and MD5 are read from the README at run time, not copied into MATLAB code. A missing line or a wrong MD5 is an error naming the README line.
3. Generated kernel files live in `_rtw/trampoline/` and the kernel sources are copied (via `runtime.mk` and the export) under `_rtw/third_party/trampoline/`.
4. `dk_rt_trampoline.c` gives the same `dk_rt.h` interface as `dk_rt_freertos.c`, so the generated `ert_main.c` and the drivers do not change.
5. The two runtime copies (`devkit_MPC5744P_coder/shared` and `devkit_MPC5744P_tlc/shared`) stay identical.
6. Requirements: DP-012-9 (Trampoline runtime) and test entries in TP-001, committed before code.

## TODOs

- [x] Save this plan to `plans/`
- [x] Add requirement DP-012-9 and its test plan entries
- [x] `dkGoilFetch.m`: download goil from the README link, check MD5, unzip to `build/tools/goil`
- [x] Trampoline submodule: VLE port `machines/ppc/mpc5744p` (startup, context switch, syscall, INTC ISR2 entry, PIT tick, SWT) and goil templates
- [x] `dkOilEmit.m`: model rates and used interrupts to OIL text, with unit test
- [x] `dkTrampolineGen.m`: run goil and copy `tpl_*` into `_rtw/trampoline`
- [x] `runtime.mk` and `dk_rt_trampoline.c`: the `trampoline` runtime branch (both copies)
- [ ] `Runtime` option: `trampoline` in `targetConfig.m` and the TLC popup/callback
- [x] Hook goil fetch, OIL emit and goil run into `dk_add_runtime.m` (both paths)
- [ ] HelloWorld2 and LED_Blink_XCP Trampoline builds on both paths: ELF/HEX/A2L
- [ ] Standalone clone build of the Trampoline `_rtw` with make and CMake
- [ ] QEMU SIL boot: LED, CAN and XCP traces
- [ ] Document the runtime (README and docs site)
