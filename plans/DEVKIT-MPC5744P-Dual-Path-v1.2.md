# DEVKIT-MPC5744P | Dual-path Embedded Coder specification

**Revision 1.2 · Proposed target requirements · Rev E reference hardware**

## 1. Required outcome

**DP-001** Every peripheral, board function and supported operating mode shall be accessible through two independently selectable Simulink implementations. Both shall support host simulation, Embedded Coder production C generation, compilation, deployment and verification on the same board. Neither path may be designated a reduced feature set or a fallback.

| Contract | Path A, S-Function and TLC | Path B, MATLAB System object |
|---|---|---|
| Simulink implementation | Level-2 C MEX S-Function | MATLAB System block backed by a matlab.System class |
| Simulation | S-Function callbacks using host driver interface | System object methods using the same host behavior |
| Target generation | Matching block TLC emits direct C or shared driver calls | Code generation from class methods calls C through coder.ceval and coder.cinclude |
| Build dependencies | TLC build hooks or rtwmakecfg.m | coder.ExternalDependency and updateBuildInfo |
| Execution on MCU | Statically allocated C | Statically allocated C |

**DP-002** Each target shall own a separate Simulink library with permanent links to its native blocks. Library selection shall determine the implementation. A target setting shall never silently redirect a block to the other library. For paired runs, bind a copy of the same model to the equivalent library via a stable block ID mapping. Preserve connections, mask values, sample times and referenced model semantics. Reject mixed target bindings with the offending paths.

**DP-003** Path A shall build without invoking Path B's peripheral classes. Path B shall build without invoking Path A's block TLC or custom S-Functions. Both may use the same ERT system target file, board support package, C drivers, host models, configuration schema, resource manager, scheduler and XCP server. A wrapper delegating to the opposite implementation fails acceptance.

**DP-004** Each pair shall expose identical port order, types, dimensions, units, bus definitions, defaults, valid ranges, sample times, direct feedthrough, reset behavior, diagnostics and tunability. Equivalent behavior is required. Generated identifiers, addresses and instruction sequences may differ.

## 2. Definition of full coverage

**DP-005** The supplier shall maintain a machine-readable coverage matrix derived from the applicable MPC5744P reference manual, data sheet, package pin table, silicon errata, Rev E schematic, assembly options and fitted component documentation. Each row shall identify the source revision and section, feature, instance, channel, mode, route, prerequisites, implementation identifiers for A and B, tests and separate results. Every documented software-controlled feature shall have a disposition. The table below establishes minimum scope. An omitted feature remains in scope.

**DP-006** Classify each route as on-board, accessible through a connector, accessible with documented reconfiguration or external circuitry, internal only, or physically unavailable. Distinguish unbonded pads from unrouted pads. Physical unavailability shall require schematic or package evidence and shall excuse only the impossible physical test. It shall never excuse a programmable controller implementation. Unknown routing remains open. An unimplemented feature shall never be marked physically unavailable.

**DP-007** The board map shall account for every connector pin, jumper, solder bridge, shared net, transceiver, level translator, power dependency, fixed indicator and debug reservation. Record pad, alternate function, input selection, direction, voltage domain, polarity, reset state and conflicts. Fixed hardware shall have documented setup and verification. Only software-controllable functions require executable interfaces. Full coverage may use multiple mutually exclusive configurations.

### Minimum capability matrix

Counts refer to silicon resources in NXP MPC5744P data sheet Table 1. Connector availability requires separate evidence. Each row applies equally to both paths.

| ID | Resource | Required behavior and representative verification |
|---|---|---|
| HW-01 | SIUL2 and digital I/O | Configure all valid pad functions, input routes, pulls, drive settings, grouped I/O and external interrupts. Verify input, output, edge capture and invalid direction rejection on the mapped headers. |
| HW-02 | Board controls and indicators | Address each controllable RGB channel, user switch, potentiometer and other fitted user I/O by board alias and underlying resource. Verify polarity, analog endpoints, reset and alias conflicts. |
| HW-03 | Four 12-bit ADC modules | Expose external, shared and internal channels, references, timing, calibration, normal and injected sequences, thresholds, triggers and result handling. Verify raw and scaled readings against known inputs. |
| HW-04 | Two CTUs and two FlexPWM modules, four submodules each | Support synchronized conversions, trigger lists, queues, independent and complementary outputs, phase, dead time, reload, masking and fault handling. Measure edges and sample timing together. |
| HW-05 | Three six-channel eTimers, four PIT channels and four STM channels | Supply counting, compare, capture, period, duty, quadrature, chaining, timebase and event functions as applicable. Verify rollover and measured timing against a reference. |
| HW-06 | Three FlexCAN modules | Support timing, standard and extended IDs, mailboxes, filtering, FIFO where available, timestamps, error reporting, bus-off handling and loopback. Exercise each routed CAN port with an external peer, including simultaneous application and XCP traffic. |
| HW-07 | Two LINFlexD modules | Provide LIN master and slave operation, frame scheduling, checksums, diagnostics and UART operation. Verify the OpenSDA serial route and each available physical LIN route with a peer. |
| HW-08 | Four SPI modules | Provide controller and peripheral modes, chip selects, framing, clock modes, queues and transfer completion. Verify each available route and any board device sharing the bus. |
| HW-09 | Dual-channel FlexRay, Ethernet, two two-channel SENT modules and SIPI | Implement each controller's documented modes, data, timing, events, errors and recovery. Verify against an appropriate peer or signal source wherever routed. Document required PHYs and fixtures. |
| HW-10 | SGEN, temperature sensing and CRC | Support waveform configuration, internal sensor conversion and CRC modes. Compare outputs with reference waveforms, conversion data and known vectors. |
| HW-11 | Interrupt controller, 32-channel eDMA and request routing | Configure priorities, vector ownership, trigger sources, descriptors, completion, cancellation and faults. Exercise concurrent requests and contention. |
| HW-12 | Clocks, modes, reset, power and board support | Configure oscillator, PLLs, clock distribution, clock output, mode changes, wakeup, reset cause, SBC and transceiver controls where fitted. Verify startup and restart with documented board power configurations. |
| HW-13 | Watchdog, FCCU, monitoring, diagnostics and protection | Implement watchdog timing, fault reporting, reactions, diagnostics, error injection and protection controls as documented. Verify on isolated fixtures using recoverable test cases. |
| HW-14 | Flash, SRAM, ECC, overlay and memory services | Provide initialization, status, error reporting, calibration layout and supported memory operations. Verify writes in dedicated test regions and preserve the boot image. |
| HW-15 | Programming, debug and expansion | Support repeatable OpenSDA deployment, reset, serial access and connector-level expansion. Document external debug access and exclusive pin reservations. Verify both images after a cold restart. |

## 3. Execution and integration

**DP-008** Each capability shall be accessible through a block, a target configuration setting or a documented service as appropriate to its lifecycle. A shared initialization service shall have an equivalent configuration interface in both builds. Register access alone shall not satisfy a functional requirement.

**DP-009** Before generating code, both builds shall resolve the same model-wide resource allocation. Reject incompatible claims on pins, alternate functions, clocks, message buffers, identifiers, timer channels, vectors, DMA requests and shared board circuits. Identify both owners and the affected physical resource. Compatible clients shall initialize a shared module once.

**DP-010** Both paths shall implement the same startup, enable, disable, reset, fault and shutdown sequence. Establish defined output states before enabling peripherals. Initialize dependencies before consumers. Define bounded execution, timeout behavior, buffering, overflow response and synchronization for each polling, interrupt and DMA mode supported by the hardware.

**DP-011** Host simulation shall accept deterministic stimuli and injected failures, report output events and avoid target register access. Unsupported physical behavior shall be identified explicitly. Empty callbacks, unconditional success, fixed dummy outputs and silent fallback shall fail acceptance.

**DP-012** Both paths shall generate production C for the same PowerPC e200 VLE ABI, linker layout and selected runtime. Use the same LLVM/Clang toolchain, GNU Make build and OpenSDA deployment procedure. Record MATLAB release, compiler revision, flags, board profile and runtime. Build both paths for each offered runtime, including bare metal and FreeRTOS when provided.

**DP-013** Both paths shall implement all requirements in Annex A. Switching paths shall preserve calibration and measurement names, dimensions, conversions, access rights and acquisition semantics. Resolve each A2L against its own final ELF. Switching implementation shall not require edits to a client variable list.

## 4. Libraries, installation and software-in-the-loop

**LIB-001** The source root shall have exactly two top-level directories. File and folder names are case sensitive. The following root files and target contents are required.

| Location | Responsibility |
|---|---|
| `devkit_MPC5744P_tlc/` | Owns `devkit_MPC5744P_tlc.slx`, Level-2 C MEX S-Functions, block TLC, masks, host adapters, build registration, tests and examples. |
| `devkit_MPC5744P_coder/` | Owns `devkit_MPC5744P_coder.slx`, MATLAB System blocks, System object classes, external dependency declarations, masks, adapters, tests and examples. |
| `devkit_MPC5744P_init.m` | Root initialization function for both targets or a selected target. |
| `devkit_MPC5744P_package.m` | Root script to build one installable MATLAB toolbox containing both libraries. |

**LIB-002** Register the libraries as separate Simulink Library Browser entries. Every public block shall have a stable counterpart in the other library. Keep classes in target-specific MATLAB namespaces, use distinct MEX names and include the selected implementation in build cache keys. Place shared driver sources in each target's distribution from the same pinned revision. Neither target shall require its sibling at runtime.

**LIB-003** Initialization shall locate files relative to itself, support no argument for both targets and 'tlc' or 'coder' for individual setup, validate requested resources before changing paths and tolerate repeated calls. No permanent path edits, board flashing or model edits shall occur during initialization.

**PKG-001** The build script shall stage the root entry points and both target distributions outside the source tree. It shall support a clean checkout, exclude temporary build products, assign a stable package identity and version, and emit a .mltbx with both target roots registered. An explicitly identified development package may contain empty library shells. A release shall reject missing or empty libraries and shall require the full verification evidence below.

**SIL-001** Every S-Function plus TLC block and every System object block shall support Simulink software-in-the-loop (SIL) and processor-in-the-loop (PIL) execution. Each target shall separately pass normal simulation, host compiled SIL, CAN PIL and UART PIL. Each runtime service shall be exercised through an invoking harness.

**SIL-002** SIL shall compile and run the generated production algorithm C on the host. Use the selected block generation path and substitute deterministic host drivers at the hardware boundary. Preserve data widths, signedness, scaling, event ordering and reset semantics. Record driver calls and injected inputs. Simulation callbacks alone shall not count as SIL.

**SIL-003** Run identical timestamped vectors through normal simulation, SIL and both physical PIL links for each target. Log model revision, block ID, compiler, target configuration, source inventory, test vector version and first divergent sample. Apply DP-014 tolerances. Host SIL establishes functional behavior only. Use physical PIL and bench tests for processor timing and electrical behavior.

| Test | Pass condition |
|---|---|
| ST-01 | Build every block in a minimal SIL harness and verify the selected implementation in the generated code report. |
| ST-02 | Replay nominal, boundary, multirate and reset vectors. Compare outputs, states and driver transactions with expected traces. |
| ST-03 | Inject device errors, timeouts and overflow. Verify diagnostics and recovery, including modeled interrupts and DMA events. |
| ST-04 | Compare both SIL runs with the reference and all four PIL runs. Rebuild after switching libraries and verify no stale artifacts. |
| PK-01 | Build and install the release toolbox in a clean MATLAB profile. Verify both libraries appear separately, with no broken links. |
| PK-02 | Run initialization twice from another working directory. Test each target in isolation and build one example per library. |
| PK-03 | Upgrade then uninstall the toolbox. Verify no duplicate registrations or stale paths. Reject an empty or missing release library. |

## 5. Mandatory processor-in-the-loop support

**PIL-001** The target shall provide Simulink Embedded Coder processor-in-the-loop (PIL) execution on a physical DEVKIT-MPC5744P Rev E. Each cell below is a separate release commitment. Every cell shall pass for every offered runtime. Host simulation, QEMU, XCP logging and bus loopback cannot satisfy these tests.

| Simulink implementation | Classical CAN via FlexCAN | Asynchronous serial via LINFlexD UART |
|---|---|---|
| A. S-Function and block TLC | PIL-A-CAN | PIL-A-UART |
| B. MATLAB System object | PIL-B-CAN | PIL-B-UART |

**PIL-002** The user shall select the transport independently of the code generation path in target settings. No changes to the model algorithm, ports or wiring shall be necessary. Supply host and target connectivity adapters, build and launch integration, OpenSDA deployment and a reproducible test harness. Both links shall work independently. Simultaneous use of both PIL transports is outside the acceptance criteria.

**PIL-003** Simulink shall supply typed inputs and control initialization, execution, reset and termination. The MPC5744P shall execute the generated code under test for each requested sample hit and return outputs and status before the host advances. Preserve persistent state, rate order, dimensions, signedness, scaling and byte order. Record target execution time separately from host round-trip latency. Wall-clock real-time operation is not required.

**PIL-004** CAN shall support selectable host SocketCAN interface, controller, physical route, bit rate and distinct request and response identifiers. Provide a 500 kbit/s reference setup. Document transceiver enable, power, termination and wiring. Segment and reassemble messages exceeding one classical CAN frame. Detect missing, duplicate and out-of-order fragments and bus-off.

**PIL-005** UART shall support selectable host serial device, LINFlexD instance, baud rate and framing. Provide a verified OpenSDA virtual serial port configuration and exercise each additional accessible UART route with a compatible adapter. Document voltage levels, wiring and jumper settings. Support binary payloads, fragmented reads, frame synchronization, integrity checking and recovery after disconnection.

**PIL-006** Both links shall verify firmware identity and interface compatibility before execution. Bound buffers, timeouts and retries. An ambiguous response or retransmission shall never execute a stateful step twice. Recover a confirmed result or abort the run and require explicit reinitialization. Record the last confirmed step, transport, failure and recovery action.

**PIL-007** Apply DP-009 to PIL, application traffic and XCP together. Reserve CAN identifiers and mailboxes or a dedicated UART. Reject conflicts before deployment. Demonstrate XCP calibration and test-point acquisition during each PIL configuration on compatible resources. Keep application and PIL data distinct. A peripheral under test shall have an alternate PIL route when the primary route occupies the resource being tested.

### Required PIL evidence

Execute every test below for all four cells. Repeat the physical link test on every accessible controller route. Record model and firmware identity, settings, wiring, raw traces, expected and observed values, target timing and pass or fail for each run.

| Test | Acceptance criterion |
|---|---|
| PT-01 | Build, flash, connect and run from a cold start. Reject a mismatched firmware identity. Confirm the host cannot continue stepping after target disconnection. |
| PT-02 | Run common vectors through a stateful multirate model with integer, floating-point and array data. Compare every sample with the Simulink reference using DP-014. Reset and reproduce the initial sequence. |
| PT-03 | Exchange binary payloads spanning multiple frames or reads. Exercise boundary sizes, corrupted transfers, loss of response and reconnect. Verify bounded failure and no duplicate state advance using a target step counter. |
| PT-04 | Change an XCP gain and acquire a marked output during PIL. Compare the committed step and measurement with the returned result. Introduce a conflicting resource assignment and verify rejection. |

## 6. Verification and release

**DP-014** For each matrix row, run identical inputs, initial conditions and fault cases through A and B. Compare each result independently with documented expected behavior, then compare the paths. Require exact discrete values and event order where deterministic. Define numerical, electrical and timing tolerances before testing from hardware limits and application budgets. Record measured jitter, execution time, stack, RAM and flash for each build.

| Test | Required evidence |
|---|---|
| VT-01 | Build the same model twice from clean directories. Remove the opposite path's peripheral implementation from each build environment. Inspect generated calls and dependency reports. |
| VT-02 | Enumerate all block pairs and compare masks, ports, sample times and validation results. Test legal boundary values and conflicting allocations. |
| VT-03 | Exercise each matrix row in simulation and on target where applicable. Attach traces, fixture wiring, board revision and test results for each implementation. Internal loopback cannot close a physical interface test. |
| VT-04 | Run one integrated model using the potentiometer, ADC, PWM, user input, RGB indication, CAN traffic and XCP. Tune gain while acquiring marked signals. Compare external waveforms and client data for both builds. Use separately verified routes for incompatible assignments. |
| VT-05 | Execute Annex A tests AT-01 through AT-07 for each path. Compare semantic inventories and check each ELF independently. |
| VT-06 | Exercise power cycle, watchdog recovery, invalid configuration and peripheral faults. Verify output states, diagnostics and restart sequence against specified expectations. |

**DP-015** A feature is complete only when both implementations and all applicable tests pass. Release requires passing ST-01 through ST-04 for both targets, PK-01 through PK-03, and PT-01 through PT-04 in all four PIL cells and zero unresolved inventory entries, missing implementations, unsupported stubs, unexplained differences or unverified accessible routes. Report coverage by path and by physical route. Averages shall not conceal gaps.

**DP-016** Deliver both independent libraries, shared drivers, board profile, coverage matrix, reproducible paired example builds, ELF and A2L pairs, resource reports, PIL adapters, harnesses and per-cell results, test procedures and evidence. This document defines acceptance criteria. It makes no claim of completed implementation or verified Rev E routing.

### Engineering references

- [MathWorks PIL target connectivity](https://www.mathworks.com/help/ecoder/ug/set-up-pil-target-connectivity-by-using-target-package.html)
- [NXP MPC5744P data sheet, Table 1 and package information](https://www.nxp.com/docs/en/data-sheet/MPC5744P.pdf)
- [NXP Rev E CAN and OpenSDA routing discussion](https://community.nxp.com/t5/MPC5xxx/DEVKIT-MPC5744P-CAN-testing/td-p/1264779). Confirm against the assembly schematic before assigning pins.
- [MathWorks S-Function inlining](https://www.mathworks.com/help/rtw/tlc/introduction-inline-s-functions.html)
- [MathWorks device driver System object structure](https://www.mathworks.com/help/soc/soc_xilinxzynq7000/ug/overview-of-the-device-driver-system-object-structure.html)

## Annex A. Automatic XCP calibration and measurement

Normative requirements from MPC57xx-XCP-Specification.md, revision 1.0, apply independently to both builds.

The model author selects a calibration by using a `Simulink.Parameter` object and selects a measurement by checking **Test point** on a signal. The target shall derive the XCP interface from those two declarations on each XCP-enabled build.

| Model declaration | ASAP2 (A2L) entry | XCP access |
|---|---|---|
| Referenced `Simulink.Parameter`, including subclasses | `CHARACTERISTIC` | Read and write |
| Signal with the Test point property enabled | `MEASUREMENT` | Read by polling or DAQ |
| Numeric literal, ordinary workspace variable or unmarked signal | None by default | None by default |

### 1. Model discovery

**XCP-001** The build shall resolve every parameter reference in the active compiled model hierarchy, including referenced models, linked blocks and active variants. It shall respect model workspace, base workspace, mask and linked data dictionary scoping. Unused definitions and inactive variants are outside the build scope.

**XCP-002** The build shall select every marked signal by its compiled source port and model instance. Signal naming, logging, connection to an Outport and association with a `Simulink.Signal` object shall be optional. Branches from one source represent one measurement. Distinct instances with independent storage shall remain distinguishable.

**XCP-003** The target shall require no XCP-specific blocks, naming prefixes, manual storage class assignments, per-object registration or hand-edited A2L files. Selection shall apply equally to built-in blocks, MATLAB System blocks and S-Functions.

**XCP-004** The build shall generate stable, unique identifiers from scoped parameter names and signal labels. For unnamed or colliding signals it shall use model instance, source block identity and output port. It shall record the original model paths. Multiple uses of the same shared calibration shall resolve to one writable value.

### 2. Generated code and execution

**XCP-005** Each calibration shall have addressable writable storage initialized from its model value at cold start. The generated code shall observe accepted updates by the next applicable execution after commit. Inlining, constant folding and cached derived values shall preserve this behavior. Writes shall be volatile across power cycles unless a separate persistence feature is enabled.

**XCP-006** The target shall preserve addressable storage for every test point through optimization and linking. Its value shall represent the last completed execution of its producer. DAQ shall capture coherent values after the producer updates them, using the corresponding task or event. A disabled producer shall retain its last value without generating a false update.

**XCP-007** The XCP server shall enforce access rights on the target. It shall reject writes to measurements, out-of-bounds transfers and writes outside designated calibration storage. It shall validate declared limits and type constraints before committing writes. Multiword and aggregate updates shall be staged or synchronized so a task cannot consume a partial value.

**XCP-008** If an object controls a compile-time property such as array size, or its declared storage prevents runtime tuning, the build shall fail with the object name, consuming block and reason. The target shall never silently omit a required object or publish a writable copy that the application ignores.

### 3. Build outputs and verification

**XCP-009** Each successful build shall deliver a matching firmware ELF, A2L file and machine-readable XCP manifest. The manifest shall map every selected model object to its A2L identifier, access rights, final address, byte length, type, shape and applicable acquisition event. It shall identify the firmware build and transport settings.

**XCP-010** The A2L generator shall resolve addresses against the final linked ELF and preserve target byte order, signedness, dimensions, layout, units, scaling, enumeration labels and declared limits where applicable. Structured values may use multiple entries if the manifest maps every leaf to its parent. The generator shall reject unsupported representations.

**XCP-011** Before releasing artifacts, the build shall compare the discovered model inventory with the manifest, A2L and linked storage. Missing entries, unresolved addresses, ambiguous identifiers, conflicting access rights and stale build identifiers shall fail the build. Diagnostics shall identify the affected model element and corrective action.

### 4. Acceptance tests

Run with release optimizations enabled. Use the generated A2L and an XCP client against the reference firmware for runtime checks.

| Test | Procedure and required result | Requirements |
|---|---|---|
| AT-01 | Set a Gain block to a single-precision Simulink.Parameter named Kp with value 2. Mark its output as a test point. With input 3, read 6. Write Kp = 4 and read 12 on the next execution after commit. Cold restart restores 2. | 001, 003, 005, 006 |
| AT-02 | Reuse Kp in two blocks. Verify one calibration changes both. Repeat with identically named local parameters in separate scopes and verify independent writes. | 001, 004 |
| AT-03 | Mark an unnamed branched line and log a separate unmarked signal. Verify one measurement for the branched line and none for logging alone. Clear the mark and rebuild. Verify removal. | 002, 003, 004, 011 |
| AT-04 | Use two task rates and a conditionally executed subsystem. Compare DAQ samples with producer values and event counts. Disable the subsystem and verify the held value by polling. | 006, 009 |
| AT-05 | Attempt a measurement write, a transfer crossing a calibration boundary and an out-of-range write. Verify rejection and unchanged memory. Update an array during execution and verify only complete versions are consumed. | 007 |
| AT-06 | Use a parameter as a compile-time dimension. Separately remove a required symbol or supply an obsolete ELF. Each build must fail with a specific diagnostic. | 008, 011 |
| AT-07 | Exercise a scaled fixed-point signal, an array and two instances of a referenced model. Compare client values, dimensions, addresses and instance identities with the model and ELF. | 001, 002, 009, 010, 011 |

### Implementation references

- [MathWorks | coder.asap2.export](https://www.mathworks.com/help/rtw/ref/coder.asap2.export.html)
- [MathWorks | Simulink.Parameter](https://www.mathworks.com/help/simulink/slref/simulink.parameter.html)
