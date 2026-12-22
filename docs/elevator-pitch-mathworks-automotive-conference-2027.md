# Elevator Pitch: MathWorks Automotive Conference, Michigan 2027

Target event: <https://www.mathworks.com/company/events/conferences/automotive-conference-michigan/2027.html>

> Session format, call-for-presentations dates and track names were not checked against the event page when this was written. Confirm them before submitting.

## The 30-second pitch

Model-based design is the automotive standard, but the path from a Simulink model to a running ECU still usually runs through a proprietary compiler, a vendor IDE and a closed driver SDK. **simulink_DEVKIT-MPC5744P** is an open Embedded Coder target for the NXP DEVKIT-MPC5744P, a low-cost dual-core Power Architecture automotive MCU board. Once Embedded Coder has generated C, the firmware builds, deploys and verifies with LLVM, QEMU, OpenSDA and FreeRTOS, and needs no MATLAB licence. Every peripheral ships twice: once as a classic S-Function with TLC and once as a MATLAB System object. Paired MIL, SIL, PIL and HIL runs show that both paths give the same answer on the same board.

## The one-line hook

*Same model, two Embedded Coder implementation paths, one board, an open toolchain, and requirements traceable from StrictDoc to the bit on the wire.*

## Why this audience

| Conference attendee | What they take away |
|---|---|
| Controls and calibration engineers | Automatic XCP and A2L generation from an unmodified model (SSS-003), with no hand-maintained calibration artifacts. |
| Embedded and toolchain engineers | A concrete comparison of S-Function/TLC and System object targets: build hooks, `coder.ceval`, `coder.ExternalDependency`, generated-code differences. |
| Verification and functional safety leads | Requirements-first development: StrictDoc SRS/SSS, a coverage matrix derived from the reference manual, PIL over CAN and UART, and honest "no certification claimed" boundaries. |
| Tool and process owners | Reproducible builds pinned to a toolchain version, and firmware that rebuilds in CI without a MATLAB seat. |
| Universities and training groups | A sub-$100-class automotive board that can teach the full V-model. |

## What the repository already shows

The project is at the architecture and requirements stage. The talk should present it as that, not as a finished product.

- **Dual-path specification**: [plans/00_DEVKIT-MPC5744P-Dual-Path-v1.2.md](../plans/00_DEVKIT-MPC5744P-Dual-Path-v1.2.md) (DP-001 to DP-016).
- **Formal requirements** in StrictDoc under [reqs/](../reqs/):
  - SRS-001 dual-path system
  - SRS-002 hardware capability matrix, HW-01 to HW-15
  - SSS-001 libraries, packaging and SIL
  - SSS-002 processor-in-the-loop over CAN and UART
  - SSS-003 automatic XCP calibration and measurement
- **Architecture and toolchain**: [README.md](../README.md), which builds on the open LLVM PowerPC e200 VLE and QEMU e200 SIL projects.

## Suggested 20-minute talk outline

1. **Problem (2 min)**: vendor lock-in downstream of Embedded Coder, and the cost of entry for automotive MCU work.
2. **Architecture (4 min)**: the README flowchart, from model to Embedded Coder to HAL/runtime to LLVM to OpenSDA or QEMU.
3. **Two paths, one contract (5 min)**: the DP-001 to DP-004 table. Why the project keeps both the TLC and the System object routes, and how equivalence is proved instead of assumed.
4. **Requirements to evidence (4 min)**: StrictDoc requirement, then coverage matrix row, then test, then result, all per path. Show one HW row end to end.
5. **Demo (4 min)**: see below.
6. **Call to action (1 min)**: contributors, academic partners, and hardware vendors interested in an open target.

## Demo options, by readiness

Pick the most advanced option that actually works on the day of submission.

| Readiness | Demo |
|---|---|
| Today | Walk the StrictDoc requirements and the generated HTML traceability view. |
| Roadmap phase 2 | Generated C compiled with LLVM for e200 VLE and run in QEMU (target SIL). |
| Roadmap phase 4 | A blinking RGB LED and potentiometer-driven PWM from the same model, built through Path A and Path B. |
| Roadmap phase 6 | Live XCP calibration over CAN of a running model, plus PIL equivalence results for both paths. |

## Abstract (about 150 words, for the submission form)

> **One Model, Two Targets, Zero Lock-in: An Open Embedded Coder Target for the NXP MPC5744P**
>
> Automotive teams depend on Simulink and Embedded Coder, yet the path from generated C to hardware still often runs through proprietary compilers, IDEs and driver SDKs. This talk presents an open Embedded Coder target for the NXP DEVKIT-MPC5744P. Once code is generated, the firmware builds with LLVM, runs in QEMU or deploys through OpenSDA, and needs no MATLAB licence. Each peripheral is implemented twice, as an S-Function with TLC and as a MATLAB System object, under one formal contract. Paired SIL and PIL runs demonstrate behavioural equivalence. Requirements are written in StrictDoc and traced to a coverage matrix derived from the silicon reference manual. XCP and A2L are generated automatically from unmodified models. Attendees will learn practical trade-offs between the two target-authoring styles, a requirements-first workflow for custom targets, and how to reduce cost of entry for automotive MCU development in teams and classrooms.

## Points to state on stage

- MATLAB, Simulink and Embedded Coder remain proprietary prerequisites. "Open" applies downstream of code generation.
- The project claims no ISO 26262 certification, ASIL compliance or tool qualification.
- It is not affiliated with or endorsed by MathWorks or NXP.
