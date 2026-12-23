# HelloWorld2_coder test plan

Plan: `plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md`.
CAN layout: `HelloWorld2.dbc`. Parameters and signals: `HelloWorld2_init.m`.

## Levels

1. **Simulation (automated, `tHelloWorld2.m`).** The harness regenerates the model,
   copies each atomic algorithm subsystem into a scratch harness model, drives it with
   known inputs and checks the outputs. Whole-model behavior (heartbeat) is checked by
   simulating `HelloWorld2_coder` itself with signal logging on its test points.
2. **Code generation (automated where Embedded Coder is licensed).** The model builds
   with `devkit_MPC5744P_coder.targetConfig('Runtime', 'freertos')`; every test point
   and calibration parameter is an exported global in the generated code.
3. **On target (manual, needs the board, a CAN interface and an XCP tool).**

## Simulation cases

| ID | Feature | Stimulus | Pass criterion |
|---|---|---|---|
| HW2-TC-01 | Fast filter | SW1 held from t = 0 | `sw1Filt1s` = 1 - e^-1.05 (0.650) at t = 1 s and 0.632 at t = 0.95 s, within 1e-4. The t = 0 sample is the first filter step |
| HW2-TC-02 | Slow filter | SW1 held from t = 0 | `sw1Filt10s` = 0.632 at t = 9.95 s, within 1e-4 |
| HW2-TC-03 | Filter release | SW1 held 5 s, then released | `sw1Filt1s` falls to 0.632 of its release value within 1 s |
| HW2-TC-04 | Tunable tau | `tauFast` = 2 | `sw1Filt1s` = 0.632 at t = 1.95 s |
| HW2-TC-05 | Square wave | none | `squareWave` period 1.000 s, 50 % duty, each level lasts 50 steps of 10 ms |
| HW2-TC-06 | Heartbeat | none, whole model | `heartbeat` +1 every 50 ms and wraps 255 to 0 |
| HW2-TC-07 | Green frequency map | pot 0, 2048, 4095 | `greenFreqHz` = 0.5, 5.25 (+-0.01), 10 |
| HW2-TC-08 | Green blink | pot 0 and 4095 | `greenLed` toggles every 1.000 s and every 0.050 s |
| HW2-TC-09 | Green limits tunable | `greenFreqHighHz` = 4 | pot 4095 gives 4 Hz |
| HW2-TC-10 | Blue command | fresh frames 0x01, none, 0xFE, 0x00 | LED on, held on, off (bit 0 only), held off |
| HW2-TC-11 | Blue ignores stale data | data 0x01 with `fresh` false | LED stays off |
| HW2-TC-12 | CAN single packing | `sw1Filt1s` = 0.632 | payload bytes `3F 21 CA C1 00 00 00 00` |
| HW2-TC-13 | XCP servers | none, whole model | resource check accepts XCP on CAN sharing FlexCAN0 at 500 kbit/s (XCP-012-2); CAN block CRO 0x7F0 / DTO 0x7F1, UART block LINFlexD_0 at 115200 |

## On-target cases (manual)

| ID | Check | Pass criterion |
|---|---|---|
| HW2-HW-01 | Hold SW1, watch 0x0A0-0x0A2 on the bus | 0x0A0 = 1; 0x0A1 reaches about 0.65 after 1 s; 0x0A2 after 10 s |
| HW2-HW-02 | Bus timing | 0x0A0-0x0A2 and 0x0B1 every 50 ms with none dropped (TX mailbox pool); 0x0B2 every 10 ms, also while an XCP DAQ is running on CAN |
| HW2-HW-03 | Square-wave timing | bit 0 of 0x0B2 edges every 500 ms, jitter under 10 ms |
| HW2-HW-04 | Red LED | on while SW2 is held |
| HW2-HW-05 | Green LED | pot full left about 0.5 Hz, full right about 10 Hz |
| HW2-HW-06 | Blue LED | send 0x0C0 `01`: on; stop sending: stays on; send `00`: off |
| HW2-HW-07 | XCP on CAN (0x7E0/0x7E1) | connect, measure all test points, calibrate `tauFast` and see 0x0A1 change |
| HW2-HW-08 | XCP on UART (LINFlexD 0, 115200) | same as HW2-HW-07 over the USB serial port |
