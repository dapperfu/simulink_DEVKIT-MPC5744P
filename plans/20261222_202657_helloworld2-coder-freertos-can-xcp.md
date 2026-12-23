# HelloWorld2 (_coder, FreeRTOS): filtered button, CAN, XCP on CAN and UART

## Goal

A second, more complex demo `examples/HelloWorld2_coder/HelloWorld2_coder.slx`, built
from scratch by a script with only the `devkit_MPC5744P_coder` (Path B) library, on the
FreeRTOS runtime. It shows simple signal processing, CAN in and out, and XCP
measurement and calibration over CAN and UART.

## Decisions (from the user's answers, 2026-12-22)

1. Deliverables: the model generator, `HelloWorld2_init.m`, the CAN message layout and
   DBC, the XCP setup files, a test plan, signal names, and a test harness.
2. Button 1 (SW1) sampled at 100 ms feeds two first-order low-pass filters, tau = 1 s and
   tau = 10 s, single precision. Held button: the 1 s filter reaches 1 - e^-1 = 0.632
   after 1 s (the user's "about 0.65"). Discrete form `y += a*(x - y)`,
   `a = 1 - exp(-Ts/tau)`, Ts = 0.1 s. Both tau values are XCP calibration parameters.
   Every named signal is a test point (Simulink.Signal objects from the init file).
3. CAN: FlexCAN0, 500 kbit/s, 11-bit standard IDs (0x8A0 range lowered to 0x0A0).
4. Heartbeat: uint8, +1 each send, wraps at 255.
5. Square wave: bit 0 toggles every 500 ms (1 Hz), frame sent every 100 ms.
6. Red LED follows button 2 (SW2).
7. Green LED: software toggle in its own 1 ms FreeRTOS task. The FlexPWM driver can't
   reach 0.5-10 Hz (no prescaler, min ~1.2 kHz) and the LED pad is GPIO. Pot maps linearly
   to 0.5-10 Hz; the low and high limits are XCP calibration parameters.
8. Blue LED: set from a received CAN frame (layout below). It holds its last state when
   frames stop.
9. XCP over both CAN and UART. The _coder library has no XCP server blocks, so DK-0027
   (XCP Server on CAN) and DK-0028 (XCP Server on UART) are first ported to _coder by
   refreshing its vendored `shared/` from `devkit_MPC5744P_tlc/shared` and regenerating
   the System object classes.
9a. (2026-12-22, user chose option b) XCP on CAN shares FlexCAN0 with the application
   frames. XCP-012-2 was amended first: sharing is allowed at an equal bit rate, and CRO/DTO
   IDs stay exclusive. The FlexCAN driver got a pool of eight TX mailboxes (MB 8-15),
   claimed with interrupts masked, so app frames and XCP DTOs sent in the same step are
   not dropped.
10. Each rate runs as its own FreeRTOS task (EnableMultiTasking on): 1 ms and 100 ms.

## CAN message layout (FlexCAN0, 500 kbit/s, standard IDs, big-endian / Motorola)

| ID | Name | Dir | DLC | Period | Signals |
|---|---|---|---|---|---|
| 0x0A0 | HW2_Sw1Raw | TX | 1 | 100 ms | `sw1Raw` uint8, byte 0, 0 or 1 |
| 0x0A1 | HW2_Sw1Filt1s | TX | 4 | 100 ms | `sw1Filt1s` single (IEEE 754), bytes 0-3 |
| 0x0A2 | HW2_Sw1Filt10s | TX | 4 | 100 ms | `sw1Filt10s` single (IEEE 754), bytes 0-3 |
| 0x0B1 | HW2_Heartbeat | TX | 1 | 100 ms | `heartbeat` uint8, byte 0, wraps 255 to 0 |
| 0x0B2 | HW2_SquareWave | TX | 1 | 100 ms | `squareWave` bit 0 of byte 0, 1 Hz |
| 0x0C0 | HW2_BlueCmd | RX | 1 | event | `blueCmd` bit 0 of byte 0: 1 = LED on |
| 0x7E0 | XCP_CRO | RX | 8 | event | XCP master to slave |
| 0x7E1 | XCP_DTO | TX | 8 | event | XCP slave to master |

XCP on UART: LINFlexD 0 (the OpenSDA USB serial port), 115200 baud, XCP on SxI.

## Signal and parameter names

Test points (measurements): `sw1Raw`, `sw1Float`, `sw1Filt1s`, `sw1Filt10s`, `sw2Pressed`,
`heartbeat`, `squareWave`, `potRaw`, `greenFreqHz`, `greenLed`, `blueCmd`, `blueLed`.
Calibration parameters: `tauFast` (1 s), `tauSlow` (10 s), `greenFreqLowHz` (0.5),
`greenFreqHighHz` (10).

## Open issues

- OI-2: No MATLAB instance here has an Embedded Coder license, so code generation, the
  FreeRTOS build and the generated-code check of exported test points are not run. The
  TX mailbox fix cross-compiles for e200 but has not run on hardware.
- OI-1: The on-target PowerPC build depends on the registered LLVM VLE toolchain. If it
  is missing, code generation is verified and the ELF-based A2L addresses stay PENDING.

## TODO

- [x] Save this plan to `plans/` (own commit)
- [x] Refresh `devkit_MPC5744P_coder/shared` from `devkit_MPC5744P_tlc/shared` and record the pin
- [x] Generate `XcpCan` and `XcpUart` System object classes and add them to the _coder library
- [x] `examples/HelloWorld2_coder/HelloWorld2_init.m`: parameters and Simulink.Signal test points
- [x] `examples/HelloWorld2_coder/HelloWorld2.dbc`: the CAN layout above
- [x] `examples/HelloWorld2_coder/buildHelloWorld2Coder.m`: model generator (lowerCamelCase name per the MATLAB naming rule)
- [x] XCP setup files: manifest plus CAN and UART connection settings (library `dkXcpSetup`, output in `xcp/`)
- [x] `examples/HelloWorld2_coder/TEST_PLAN.md`
- [x] `examples/HelloWorld2_coder/tHelloWorld2.m`: simulation test harness
- [ ] Generate the model, generate code, run the harness and record results. Done except code generation (OI-2): tHelloWorld2 12/12 pass; Path B suites 106 passed, 1 failed (known spiBaudMustAgreePerModule), 7 incomplete (Embedded Coder)

## Change (2026-12-23): slower rates

The user asked to slow the model to 100 ms. The 50 ms rate (Ts) and the 10 ms rate
(potentiometer, square wave) both became 100 ms; the 1 ms green blink and XCP polling stay
at 1 ms. The square wave counter is rescaled so bit 0 still toggles every 500 ms (1 Hz).
