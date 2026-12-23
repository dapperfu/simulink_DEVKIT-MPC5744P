# xcpUart test plan

Plan: `plans/20261223_181220_xcpuart-example-virtual-serial.md`.
Parameters and signals: `xcpUart_init.m`. Launcher: `run_qemu.py`.

## Levels

1. **Simulation and structure (automated, `tXcpUart.m`).**
2. **Code generation and compile (automated).** `slbuild('xcpUart')` links `xcpUart.elf`;
   `xcp-a2l` writes `xcpUart.a2l`.
3. **QEMU over a virtual serial port (automated, `test_xcp_uart.py`).** `run_qemu.py` makes a
   socat pty pair, attaches QEMU's LINFlexD_1 to `/tmp/xcpUart/target`, and the test opens
   `/tmp/xcpUart/host` with `xcp_tools`.
4. **On target (manual).** Open the OpenSDA COM port at 115200 8N1 with xcp-client.

## Cases

| ID | Feature | Stimulus | Pass criterion |
|---|---|---|---|
| XU-TC-01 | Sine default | none, 2 s | `sineOut` = sin(2*pi*(t + TsApp)) within 1e-4 |
| XU-TC-02 | Counter | none, 300 s | `counter` +1 every 1 s, wraps 255 to 0 |
| XU-TC-03 | XCP server | model | XCP on UART, LINFlexD_1, station `xcpUart`, TsBase; UART Config 115200 8N1; no CAN blocks |
| XU-TC-04 | LED wiring | model | Red, Green, Blue channels read `redLedOn`, `greenLedOn`, `blueLedOn` |
| XU-TC-05 | Exported data | model | every calibration and measurement is ExportedGlobal |
| XU-QT-01 | CONNECT | QEMU, host pty | CONNECT returns a positive MAX_CTO |
| XU-QT-02 | LED calibrations | write each `*LedOn` = 1, then 0 | that LED (SIL) turns on, then off; the others stay off |
| XU-QT-03 | Measurement | read `counter` twice 2 s apart | it advanced by 1 to 3 |
| XU-QT-04 | Repeatability | XU-QT-01..03, 10 runs | 10 of 10 pass |
