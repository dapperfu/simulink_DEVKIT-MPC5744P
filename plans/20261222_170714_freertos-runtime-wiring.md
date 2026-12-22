# Wire the FreeRTOS (and bare-metal) runtime into the executable build

## Goal

`DK_RUNTIME` (Path A rtwoption) and `runtime=` (Path B `targetConfig`) are
recorded but read by nothing, and neither path can link an executable: there is
no startup code, linker script, vector table, `main`, FreeRTOSConfig or
registered toolchain. This plan makes both runtimes build an ELF for the
MPC5744P with the LLVM VLE toolchain in `/opt/e200-toolchain`, with FreeRTOS the
default, adds per-task profiling over XCP, and switches the examples to FreeRTOS.

## Constraint found during scoping

This MATLAB (R2026b Update 3) has no Embedded Coder and no `ert.tlc`. The TLC
`main`, toolchain registration and example regeneration cannot be run here. The
user chose to build now; only the C runtime is compiled and linked here, against
a stand-in model that has the entry points ERT generates.

## Decisions (user answers)

| # | Question | Answer |
|---|---|---|
| 1 | How is `main()` produced | TLC-generated main (ERT custom file template) |
| 2 | Rates to tasks | One FreeRTOS task per rate, rate-monotonic priorities |
| 3 | What drives the rate tasks | `vTaskDelayUntil` on the FreeRTOS tick; base rate must be whole ticks or the build fails |
| 4 | Overrun | Count and continue, counter readable over XCP |
| 5 | BSP source | Unchanged copies from DEVKIT-MPC5744P-Examples, source commit recorded |
| 6 | Link map | Flash and RAM, as an option; Flash by default |
| 7 | Toolchain hook | Register a `coder.make.ToolchainInfo` with `rtwTargetInfo.m` |
| 8 | FreeRTOSConfig | Fixed header; tick rate checked against the model base rate |
| 9 | Bare metal | Wired in this plan too |
| 10 | XCP under FreeRTOS | Own lowest-priority task |
| 11 | Examples | Set in generator scripts and regenerate |
| 12 | Verification | ELF build and board flash (board flash blocked: no Embedded Coder) |
| 13 | Profiling (added mid-build) | Per task: stack high-water mark and last/max/total run time, exposed over XCP |

## Design

- `shared/platform/MPC5744P/`: BSP copy (startup.S, linker scripts, INTC init,
  IVOR table, SW-mode ISR vector table, PLL mode entry, RCHW, MPC5744P.h and its
  headers, ewl.mk to build the EWL C library).
- `shared/runtime/`: `dk_rt.h` (target-neutral rate-table interface:
  `dk_rt_run(rates, n)`), `dk_rt_board.c` (clocks, INTC), `dk_rt_freertos.c`
  (task per rate, XCP background task, profiling), `dk_rt_baremetal.c`
  (polled PIT scheduler, same profiling minus stack), `FreeRTOSConfig.h`.
- Profiling: `dk_rt_prof[]` per task (overruns, stack free words, run time last,
  max, total, steps) as an XCP_MEAS record. Time from STM_0 (free-running).
- Path A: rtwoption `Memory` (Flash|RAM); `dk_file_process.tlc` writes
  `ert_main.c` with the rate table and calls `dk_rt_run`.
- Both paths: `dk_add_runtime` (PostCodeGenCommand) adds BSP, runtime and
  FreeRTOS sources, includes and linker scripts for the selected runtime/memory;
  `dk_vle_toolchain` + `rtwTargetInfo` register the toolchain.
- Path B: `targetConfig` sets the custom file template, multitasking, the
  PostCodeGenCommand and the toolchain; `Memory` parameter.

## TODO

- [x] Save this plan in `plans/` and commit it
- [x] Import the MPC5744P BSP into `devkit_MPC5744P_tlc/shared/platform/MPC5744P`
- [x] Add `FreeRTOSConfig.h` for the generated runtime
- [x] Add the runtime interface and board init (`dk_rt.h`, `dk_rt_board.c`)
- [x] Add the FreeRTOS runtime with per-task profiling over XCP
- [x] Add the bare-metal runtime
- [x] Add a `target-runtime` make check that links both runtimes against a stand-in model
- [x] Add the TLC main generator `dk_file_process.tlc`
- [x] Add the `Memory` rtwoption and select the file template in Path A
- [x] Add `dk_add_runtime` build hook
- [x] Register the LLVM VLE toolchain (`dk_vle_toolchain`, `rtwTargetInfo`)
- [x] Wire Path B `targetConfig` to the template, hook, toolchain and Memory
- [x] Vendor the new shared folders into `devkit_MPC5744P_coder/shared`
- [x] Set FreeRTOS in the example generator scripts
- [x] Regenerate the example models (needs Embedded Coder; otherwise record why not): not regenerated. This MATLAB has Simulink Coder but no Embedded Coder, so neither devkit target can be selected and a regenerated model would keep the default target with no runtime setting. Rerun build_HelloWorld_tlc, build_HelloWorld_coder, dk_tlc_build_example and build_example where Embedded Coder is installed.
