# xcpUart example: XCP over UART on QEMU with a virtual serial port

## Goal
`examples/xcpUart/xcpUart.slx` tests XCP over UART alone. QEMU attaches LINFlexD_1
to one end of a socat pty pair; xcp-client or `xcp_tools` opens the other end at a fixed path.

## Decisions (user answers, 2026-12-23)
1. Contents: minimal. UART Config, XCP Server on UART, 3 LED calibrations
   (redLedOn, greenLedOn, blueLedOn), a uint8 counter (+1/s) and a sine as measurements. No CAN, no PWM.
2. Location: `examples/xcpUart/` with generator, init, harness, TEST_PLAN and generated output.
3. Virtual port: socat pty pair with fixed links `/tmp/xcpUart/target` (QEMU) and `/tmp/xcpUart/host` (client).
4. UART: LINFlexD_1 at 115200 8N1.
5. Launcher: `examples/xcpUart/run_qemu.py`; prints the host path, cleans up on Ctrl-C.
6. `--sil` flag attaches the SIL socket so LED states can be watched.
7. Tests: MATLAB `tXcpUart` (structure) plus `test_xcp_uart.py` (CONNECT, each LED calibration with an LED check, counter readback; 10 runs).
8. Missing or older-than-slx ELF: launcher fails with a clear message.
9. Link already present: dangling link is replaced; a link owned by a running socat is refused.
10. Station ID 'xcpUart', base rate 1 ms (XCP), app rate 50 ms.

## TODOs
- [x] Save this plan to `plans/`
- [x] `xcpUart_init.m`: parameters and signals
- [x] `buildXcpUart.m`: generator
- [ ] `xcpUart.slx`: generated model
- [ ] `tXcpUart.m` and `TEST_PLAN.md`
- [ ] `run_qemu.py`: socat pty pair + QEMU launcher
- [ ] `test_xcp_uart.py`: QEMU loop test
- [ ] Build ELF/A2L, run both tests, commit generated output
