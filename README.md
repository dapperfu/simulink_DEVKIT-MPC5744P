# simulink_DEVKIT-MPC5744P

**An Embedded Coder target for the NXP DEVKIT-MPC5744P, built by one Simulink developer working with Claude Code and the MATLAB MCP Server.**

Prepared for the [MathWorks Automotive Conference, Michigan 2027](https://www.mathworks.com/company/events/conferences/automotive-conference-michigan/2027.html).

**Project site:** [Requirements](https://dapperfu.github.io/simulink_DEVKIT-MPC5744P/reqs/index.html) · [Plans](https://dapperfu.github.io/simulink_DEVKIT-MPC5744P/plans/index.html) · [Home](https://dapperfu.github.io/simulink_DEVKIT-MPC5744P/)

## The Story

A production-style Embedded Coder target used to be a team-quarter of work: target registration, a block library, TLC, startup code, linker scripts, a scheduler, an RTOS port, a calibration stack and a compiler. This repository shows how fast one Simulink developer can get there when an AI agent drives MATLAB directly.

| What | Result |
|---|---|
| Target paths | **Two**, functionally identical: S-Function + TLC, and MATLAB System objects |
| Driver blocks | **25 per path** (GPIO, ADC, FlexPWM, eTimer, FlexCAN, LINFlexD, DSPI, SENT, eDMA, watchdog, ...) |
| Runtimes | **Bare-metal** and **FreeRTOS**, selectable per model |
| Calibration | XCP over CAN with generated A2L |
| Requirements | StrictDoc SRS/SSS under `reqs/`, traced in every commit |
| Toolchain | LLVM e200/VLE compiler, QEMU e200 SIL, OpenSDA GDB server, XCP client/server and A2L tooling, all built with the same agentic workflow |
| Timeline | **~2 months** for the target and the entire toolchain; 346 atomic, traceable commits on the first day |

### How it was built

```mermaid
flowchart LR
    D[Simulink developer] -->|intent, review| C[Claude Code]
    C -->|parallel workers| M1[MATLAB MCP 1]
    C --> M2[MATLAB MCP 2..5]
    M1 --> S[Simulink / Embedded Coder]
    M2 --> S
    C --> G[git: one commit per edit]
    C --> R[StrictDoc requirements]
    S --> F[Firmware via LLVM e200]
```

- **The MATLAB MCP Server** lets the agent build models, set block parameters, run `codeIssues`, generate code and run tests in real MATLAB sessions instead of guessing at APIs.
- **Five MATLAB sessions run in parallel**, each owned by one subagent, so the TLC path and the System object path were developed side by side.
- **Models are generated, not hand-drawn.** Example models are produced by scripts (`examples/helloworld_build.m`); the `.slx` is an output.
- **Process is enforced as rules** (`.claude/rules/`): plan files before building, one commit per edit, requirement IDs in each commit message, `codeIssues` clean before commit, a debugger before print statements.
- **The developer stays the engineer.** Claude proposes and executes; the developer sets requirements, answers design questions and reviews every change.

### One target, two implementations

| | Path A: S-Function + TLC | Path B: MATLAB System objects |
|---|---|---|
| Library | `devkit_MPC5744P_tlc` | `devkit_MPC5744P_coder` |
| Block code | C S-Function + inlined TLC | `matlab.System` + `coder.ceval` |
| Build integration | `rtwmakecfg.m` | `coder.ExternalDependency` |
| Example | `examples/HelloWorld_tlc` | `examples/HelloWorld_coder` |

Both share the same clean ERT-based system target, HAL, startup code, linker script and makefiles, so generated code from the same model can be compared path against path on the same board.

### The toolchain was built the same way

Downstream of code generation, every tool is open source and was built with agentic tooling over the same ~2 months:

| Tool | What the agent built |
|---|---|
| **LLVM e200** | PowerPC e200 instruction sets, including Variable Length Encoding (VLE), added to LLVM: [llvm-powerpc-e200-eabi](https://github.com/dapperfu/llvm-powerpc-e200-eabi) |
| **QEMU e200** | A QEMU fork that boots the same flash image for target-compiled software-in-the-loop: [qemu-eabivle-sil](https://github.com/dapperfu/qemu-eabivle-sil) |
| **opensda** | A GDB server for the DEVKIT's on-board OpenSDA (P&E) debug interface, reverse engineered to replace the proprietary one |
| **xcp-tooling** | An XCP client (CANape-style measurement and calibration), XCP server(s) for the target, and A2L generation |
| **FreeRTOS** | Port integrated into the target's makefiles and startup code |

Once Embedded Coder has generated C, the firmware rebuilds without a MATLAB installation or license.

Every build makes the model's build folder (`<model>_grt_rtw` or `<model>_dk5744p_tlc_rtw`) a self-contained source tree (DP-012-8). The folder holds copies of every source, header, linker script and startup file the build uses, plus the EWL C library sources, the used MATLAB headers, a plain `Makefile` and a CMake project. The model folder gets a `Makefile` that forwards to it, so a model folder kept as its own repository builds after a clone with only the LLVM toolchain and `xcp-a2l` installed:

```bash
git clone <model repository> && cd <model repository> && make
```

`make` writes `build/<model>.elf`, `.hex` and `.a2l` in the build folder. `make flash DK_FLASH_CMD='<OpenSDA flash command with %s for the ELF>'` programs the board. `cmake -S . -B build/cmake && cmake --build build/cmake` does the same with CMake. `DK_LLVM` and `DK_XCP_TOOLS` override the tool locations. The standalone image is byte-identical to the Simulink build's HEX (test AT-11). See [the standalone build page](https://dapperfu.github.io/simulink_DEVKIT-MPC5744P/standalone-build.html).

### Try it

```matlab
devkit_MPC5744P_init          % add both target paths
build_HelloWorld_tlc          % Path A example
build_HelloWorld_coder        % Path B example
```

See [examples/README.md](examples/README.md) for what HelloWorld does: LED blinking at several rates, potentiometer to PWM, CAN heartbeats, and XCP-tunable parameters.

## Overview

The MPC57xx Embedded Coder Target bridges MathWorks model-based development tools with an independent, open-source embedded software toolchain. The initial hardware is the NXP DEVKIT-MPC5744P, a dual-core Power Architecture e200 automotive MCU board with an integrated OpenSDA interface. The architecture is intended to extend to other MPC57xx and e200-based microcontrollers.

## Project Objectives

- Provide native MATLAB/Simulink Embedded Coder integration.
- Establish a fully open-source compilation and deployment toolchain downstream of code generation.
- Provide comprehensive peripheral interfaces independent of proprietary vendor SDKs.
- Support deterministic, single-rate, multirate, and event-driven control applications.
- Support bare-metal and FreeRTOS execution environments.
- Enable model-in-the-loop (MIL), software-in-the-loop (SIL), processor-in-the-loop (PIL), and hardware-in-the-loop (HIL) verification.
- Provide standardized measurement and calibration through XCP and A2L.
- Establish a development process aligned with automotive functional safety and software engineering practices.
- Reduce the financial and technical barriers to automotive embedded systems development.

## System Architecture

```mermaid
flowchart TD
    A[MATLAB / Simulink / Stateflow] --> B[Embedded Coder]
    B --> C[Generated Application Code]
    C --> D[MPC57xx Target Integration]
    D --> E[Runtime and Scheduler]
    D --> F[Hardware Abstraction Layer]
    E --> G[MCU and Board Support]
    F --> G
    G --> H[LLVM e200 EABI Toolchain]
    H --> I[Firmware Image]
    I --> J[OpenSDA Deployment]
    I --> K[QEMU Virtual Target]
    J --> L[DEVKIT-MPC5744P]
```

The target separates application software, runtime services, peripheral drivers, and hardware-specific implementations. Generated application code remains independent of the underlying deployment environment wherever practical.

Following code generation, firmware shall be independently buildable without requiring a MATLAB installation or license.

## Toolchain

| Component | Technology |
|---|---|
| Model-Based Design | MATLAB, Simulink, Stateflow |
| Code Generation | Simulink Coder, Embedded Coder |
| Compiler | LLVM/Clang PowerPC e200 EABI |
| Assembler | LLVM Integrated Assembler |
| Linker | LLVM LLD |
| Binary Utilities | LLVM |
| Build System | GNU Make |
| Hardware Deployment | OpenSDA |
| Real-Time Operating System | FreeRTOS |
| Processor Emulation | QEMU PowerPC e200 |
| Measurement and Calibration | XCP / A2L |
| Host CAN Interface | SocketCAN |
| Automated Verification | Python, pytest, LLVM |

The project builds upon two complementary open-source initiatives:

- [LLVM PowerPC e200 EABI](https://github.com/dapperfu/llvm-powerpc-e200-eabi): Compiler infrastructure supporting embedded Power Architecture processors and Variable Length Encoding (VLE).
- [QEMU EABI VLE SIL](https://github.com/dapperfu/qemu-eabivle-sil): Embedded processor emulation and deterministic software-in-the-loop integration.

MATLAB and its associated code generation products remain proprietary dependencies. Flashing and debugging use the open-source opensda GDB server; its verification is tracked with the rest of the project.

## Hardware and Peripheral Support

The hardware abstraction layer is designed to provide comprehensive coverage of the MPC5744P peripheral architecture.

| Category | Peripheral Interfaces |
|---|---|
| Digital I/O | GPIO, SIUL2, pin multiplexing, external interrupts |
| Analog Acquisition | SAR ADC, temperature sensing |
| Motor Control | FlexPWM, CTU, eTimer |
| Timing | PIT, STM, core timers, input capture |
| Communications | FlexCAN, LINFlexD, UART, DSPI, SENT, FlexRay |
| Data Movement | eDMA, DMAMUX |
| System Management | Clock, reset, power and operating modes |
| Functional Safety | FCCU, SWT, MEMU, STCU, CMU, EIM |
| Memory Management | Flash, SRAM, ECC, MPU, cache |
| Board Support | RGB LED, switches, potentiometer, transceivers, safety system basis chip |
| Diagnostics | CRC, device identification, execution profiling |

Peripheral availability is subject to the selected silicon package, board revision, and physical pin routing.

All silicon peripheral families shall receive documented interfaces and compilable stubs, regardless of their initial implementation status. This establishes a consistent architectural foundation and allows individual peripheral drivers to be developed and verified independently.

Unimplemented peripheral operations shall report explicit unsupported-operation errors. Production-oriented configurations shall reject dependencies on unimplemented drivers.

### Simulink Block Library

The target will provide a dedicated Simulink block library covering:

- Digital and analog input/output.
- PWM generation, input capture, and quadrature decoding.
- CAN, LIN, UART, SPI, and other communication interfaces.
- Hardware-triggered execution and synchronized ADC acquisition.
- Watchdog management and system diagnostics.
- Measurement, calibration, and execution profiling.

Hardware resource allocation will be validated during model configuration and code generation to identify conflicting pin assignments, timer configurations, interrupt assignments, and peripheral dependencies.

## Real-Time Execution

The runtime architecture supports both bare-metal and FreeRTOS-based applications, with an emphasis on deterministic execution and static resource allocation.

Planned execution capabilities include fixed-step scheduling, multirate execution, asynchronous hardware-triggered tasks, deadline monitoring, execution-time measurement, overrun detection, and configurable fault reactions.

Hardware-synchronized execution using FlexPWM, CTU, and ADC peripherals will support applications requiring deterministic sampling and actuation, including motor control, state estimation, and closed-loop feedback control.

## Verification and Validation

The project establishes a common verification architecture across multiple execution environments.

| Environment | Verification Objective |
|---|---|
| MIL | Model behavior and control algorithm verification |
| Native SIL | Generated C code verification on the host |
| Target SIL | Target-compiled firmware execution within QEMU |
| PIL | Numerical equivalence on physical target hardware |
| HIL | Electrical interfaces, real-time behavior, and closed-loop performance |

Measurement and calibration capabilities will include XCP communication, A2L generation, runtime parameter tuning, synchronized data acquisition, and independent calibration client integration.

## Automotive Software Engineering

The project is intended to follow development practices consistent with ISO 26262, IEC 61508, and established automotive embedded software engineering methodologies.

Development principles include:

- Requirements-driven development and bidirectional traceability.
- Documented hardware and software interfaces.
- Deterministic execution and bounded resource utilization.
- MISRA-oriented coding practices and static analysis.
- Reproducible builds and toolchain version traceability.
- Automated regression testing and fault injection.
- Explicit verification of hardware-specific behavior.
- Documented safety assumptions and limitations.

The project does not claim functional safety certification, ASIL compliance, or compiler tool qualification. Its architecture is intended to facilitate the generation of supporting engineering and verification evidence.

## Applications

The target is intended for professional engineering, academic research, and embedded systems education, including:

- Automotive electronic control unit prototyping.
- Model-based control algorithm development.
- Electric motor and actuator control.
- Vehicle communication and networked control systems.
- Battery and energy management systems.
- Real-time state estimation and signal processing.
- Embedded software verification and validation.
- Undergraduate and graduate engineering laboratories.

## Development Roadmap

| Phase | Scope |
|---|---|
| 1 | Hardware metadata, peripheral census, interfaces, and stubs |
| 2 | LLVM compilation, startup code, linker configuration, and deployment |
| 3 | Embedded Coder target registration and Simulink block library |
| 4 | GPIO, ADC, PWM, CAN, UART, and timer implementations |
| 5 | Bare-metal and FreeRTOS runtime integration |
| 6 | XCP, A2L, SIL, PIL, and HIL integration |
| 7 | Advanced peripheral implementations and safety mechanisms |
| 8 | Comprehensive verification, traceability, and documentation |

## Project Status

**Both target paths, block libraries, bare-metal and FreeRTOS runtimes, XCP, and HelloWorld examples are in the repository.** Hardware-in-the-loop verification on the board and full peripheral coverage are in progress; implementation and verification status is tracked per requirement in `reqs/` and per plan in `plans/`.

## Contributing

Contributions are welcome from embedded software engineers, controls engineers, compiler developers, functional safety practitioners, researchers, and educators.

Contributions should include applicable requirements, hardware documentation references, implementation details, and verification evidence. Particular areas of interest include peripheral drivers, Embedded Coder integration, LLVM target support, OpenSDA programming, QEMU peripheral emulation, and automated verification.

## License

The project is intended to be distributed under the Purdue License. Third-party components retain their respective licenses.

MATLAB, Simulink, Stateflow, and Embedded Coder are products of MathWorks. This is an independent project and is not affiliated with or endorsed by MathWorks or NXP Semiconductors.
