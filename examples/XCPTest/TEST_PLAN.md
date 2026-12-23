# XCPTest test plan

Plan: `plans/20261223_011024_xcptest-example-tunable-flexpwm.md`.
CAN layout: `XCPTest.dbc`. Parameters and signals: `XCPTest_init.m`. XCP settings: `xcp/`.

## Levels

1. **Simulation (automated, `tXcpTest.m`).** The harness regenerates the model, copies each
   atomic algorithm subsystem into a scratch harness model and checks its outputs. Model
   settings (XCP blocks, PWM pads) are checked on the generated model.
2. **Code generation and compile (automated).** `slbuild('XCPTest')` with
   `devkit_MPC5744P_coder.targetConfig('Runtime', 'freertos')` and the registered LLVM
   PowerPC VLE toolchain links `XCPTest.elf`, and `xcp-a2l` writes `XCPTest.a2l` with every
   calibration and test point.
3. **On target (manual; needs the board, a CAN interface, an XCP tool and a scope).**

## Simulation cases

| ID | Feature | Stimulus | Pass criterion |
|---|---|---|---|
| XT-TC-01 | Sine default | none, 2 s | `sineOut` = sin(2*pi*1*t') with t' = t + TsApp, within 1e-4 |
| XT-TC-02 | Sine amplitude | `sineAmp` = 3 | peak of `sineOut` = 3 within 1e-3 |
| XT-TC-03 | Sine frequency | `sineFreqHz` = 2 | period of `sineOut` = 0.5 s (zero crossings) |
| XT-TC-04 | Phase wrap | none, 3 s (three wraps) | `sineOut` still equals the unwrapped sin(2*pi*t'), within 1e-4 |
| XT-TC-05 | Heartbeat | none, 300 s | `heartbeat` +1 every 1 s and wraps 255 to 0 |
| XT-TC-06 | PWM limits | duty -0.5, 0.3, 1.5; freq 5 kHz, 50 kHz, 200 kHz | duty 0, 0.3, 1; freq 10 kHz, 50 kHz, 100 kHz |
| XT-TC-07 | PWM wiring | none, model | PA11 / FlexPWM_0 sub 0 A, PA3 / FlexPWM_0 sub 3 B, PA4 / FlexPWM_1 sub 2 A; start-up frequency = calibration default |
| XT-TC-08 | XCP servers | none, model | CAN on FlexCAN_0, CRO 0x7E0, DTO 0x7E1; UART on LINFlexD_1 at 115200; one FlexCAN Config block sets FlexCAN_0 to 500 kbit/s and one UART Config block sets LINFlexD_1 to 115200 8N1 |
| XT-TC-09 | LED wiring | none, model | Red, Green, Blue channels read `redLedOn`, `greenLedOn`, `blueLedOn`; green goes through GreenBlink |
| XT-TC-10 | Green blink | `greenLedOn` true, then false | `greenLed` toggles every 0.5 s (1 Hz, 50 %); stays 0 when disabled |

## On-target cases (manual)

| ID | Check | Pass criterion |
|---|---|---|
| XT-HW-01 | Heartbeat | 0x1A1 every 1 s, byte 0 +1 each frame, wraps after 255 |
| XT-HW-02 | XCP on CAN (0x7E0/0x7E1) | connect, measure `sineOut` at 1 Hz with amplitude 1 |
| XT-HW-03 | XCP on UART (LINFlexD_1, OpenSDA USB serial, 115200) | same as XT-HW-02 |
| XT-HW-04 | Sine calibration | set `sineFreqHz` = 5 and `sineAmp` = 10: `sineOut` follows with no phase jump |
| XT-HW-05 | LEDs | green blinks at 1 Hz from power-up; `greenLedOn` = 0 turns it off; `redLedOn`, `blueLedOn` = 1 light their colour |
| XT-HW-06 | PWM default | scope J1-01, J1-02, J1-04: 10, 50, 100 kHz, 50 % duty |
| XT-HW-07 | PWM tuning | set each `pwmNFreqHz` across 10..100 kHz and `pwmNDuty` across 0..1: output follows within one PWM period; values outside the range are clamped |
| XT-HW-08 | Shared submodule rule | J1-01 retune does not change J1-02 or J1-04 (different submodules) |
