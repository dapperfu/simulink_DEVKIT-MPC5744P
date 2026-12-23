# Vendor example coverage (Path B coder remakes)

Plan: `plans/20261223_025308_vendor-example-coder-remakes.md`, TODO 2.
Vendor source: `/projects/DEVKIT-MPC5744P-Examples/examples/`. Block set:
`devkit_MPC5744P_coder/shared/blocks/devkit_blocks.json`. QEMU: fork
`/projects/qemu/qemu-powerpc-e200-eabi` at `7c5ef67321`.

## Findings that change the plan

1. **The vendor SIL verdicts are stale.** Every `SIL.md` dates from 2026-12-09 and was run on
   the installed `qemu-system-ppc`. The fork's `qemu-system-e200` (`build/`) now models MC_ME,
   PLLDIG, XOSC, eTimer, SGEN, eDMA/DMAMUX, FCCU, MEMU, XBIC, WKPU, SWT and full FlexCAN. The
   B1 "MC_ME reads 0" block that stops 10 examples is likely gone. The vendor ELFs SHALL be
   re-run on the fork before any gap is called a QEMU gap (first step of TODO 3).
2. **The QEMU models live in the fork, not in `DEVKIT-MPC5744P-SIL`.** That repo is a Rust
   launcher/GUI around `qemu-system-e200`. Decision 4 named it for QEMU work; peripheral model
   changes belong in `qemu-powerpc-e200-eabi`. Needs your confirmation.
3. Remaining QEMU gaps found by source search (to confirm by the re-run):
   SIUL2 REG_PROT mirror at 0xFFFC2000 (B15), CLKOUT0 output clock (B2), C55FMC programming and
   TSENS (only stubs in `mpc5744p_soc.c`, B7/B11), and the board jumpers DSPI_1 to DSPI_2 (B14).
   DSPI slave and LIN init (B13/B16) have code now; status unknown until re-run.

## Per example

Block IDs: DK-0001 digital_output, 0002 digital_input, 0003 rgb_led, 0004 user_switch,
0005 potentiometer, 0006 adc_read, 0007 pit_counter, 0008 stm_counter, 0009/0010 can tx/rx,
0011/0012 uart tx/rx, 0013 external_interrupt, 0015 flexpwm_output, 0016 etimer_capture,
0018 lin_master, 0019 spi_transfer, 0021 temperature_sensor, 0022 edma_transfer,
0027/0028 xcp_can/xcp_uart.

| Wave | Example | Peripherals used | Vendor SIL (12-09) | Existing blocks | Missing on Path B | QEMU gap (stale list) |
|---|---|---|---|---|---|---|
| 1 | basics/Blink5 | clocks PLL0 160 MHz, INTC, SIUL2 J1 LEDs | PASS | 0001, 0003 | Clock config (PLL0/mode) block | none |
| 1 | basics/Heartbeat | MC_ME, INTC, FlexCAN_0, RGB LED | PASS | 0003, 0009 | none | none |
| 1 | basics/HeartBeatCAN | SIUL2, FlexCAN_0, LED breathing (PWM in SW) | no SIL.md | 0003, 0009, 0010 | none (check breathing = SW PWM) | needs a first SIL run |
| 1 | basics/Hello_World | SIUL2 red LED, CLKOUT0 = IRCOSC/10 on PB6 | PARTIAL | 0001 | CLKOUT config | CLKOUT clock (B2) |
| 1 | basics/Hello_World_FreeRTOS | clocks, INTC, RGB LED, PA0-PA2 | PASS | 0001, 0003; FreeRTOS runtime | Clock config | none |
| 1 | basics/Hello_World_PLL | clocks, red LED, CLKOUT0 = PLL0/10 | PARTIAL | 0001 | Clock config, CLKOUT | CLKOUT clock (B2) |
| 1 | basics/Hello_World_PLL_Interrupt | clocks, PIT vectors, software IRQ SSCIR1, LEDs | PASS | 0001, 0007 | Clock config, software interrupt trigger | none |
| 1 | timers/eTimer_MPC5744P | eTimer_0 1 s interrupt, red LED | BLOCKED (B1, B4) | 0001 | eTimer compare/timer interrupt | likely fixed |
| 1 | timers/eTimer_Freq_Measurement_MPC5744P | eTimer_0 capture PA1, CLKOUT0 test signal, UART | BLOCKED | 0016, 0011 | Clock config, CLKOUT, 32-bit cascade in 0016 (to check) | CLKOUT (B2) |
| 2 | analog/ADC_MPC5744P | ADC_1 AN6 pot, RGB LED | PASS | 0005/0006, 0003 | none | none |
| 2 | analog/SGEN_FlexPWM_MPC5744P | SGEN_0 sine PD7, FlexPWM_0 synced | BLOCKED (B9, B10) | 0015 | SGEN block, PWM-SGEN sync | likely fixed (sgen model exists) |
| 2 | analog/TSENS_MPC5744P | ADC_0/1 TSENS, band gap, test-flash constants, UART | BLOCKED (B11) | 0021, 0011 | band-gap reading, calibration constants (check 0021) | TSENS + test flash stub |
| 2 | communication/FlexCAN_MPC5744P | FlexCAN_2 loop-back, UART, red LED | PASS | 0009, 0010, 0011 | loop-back mode option | none |
| 2 | communication/LINFlexD_UART_MPC5744P | LINFlexD_1 UART, RGB LED | PASS | 0011, 0012, 0003 | none | none |
| 2 | communication/LINFlexD_LIN_Master_MPC5744P | LINFlexD_0 LIN master 10.4 kbit/s, UART | BLOCKED (B16) | 0018, 0011 | none | LIN init (B16), re-check |
| 2 | communication/LINFlexD_LIN_Slave_MPC5744P | LINFlexD_0 LIN slave, UART | BLOCKED (B16) | 0011 | LIN slave block | LIN init (B16), re-check |
| 2 | communication/SPI_MPC5744P | DSPI_1 master, DSPI_2 slave, UART | BLOCKED (B13, B14) | 0019, 0011 | SPI slave mode | board jumper wiring (B14) |
| 2 | communication/SPI_DMA_MPC5744P | DSPI_1/2 fed by DMA_0, DMAMUX | BLOCKED (B5, B13, B14) | 0019, 0022 | SPI slave, SPI-DMA link | jumper wiring (B14) |
| 2 | applications/Buttons_Pot_CAN_MPC5744P | SW1/SW2, pot, RGB, FlexCAN_0, XCP | PASS | 0003-0005, 0009, 0027 | none | none |
| 2 | applications/Turn_Signal_MPC5744P | SW1/SW2, pot, RGB, CAN, UART, XCP | PASS | 0003-0005, 0009, 0011, 0027 | none | none |
| 2 | applications/Fault_Manager_MPC5744P | SW1/SW2, pot, RGB, CAN, UART, XCP | PASS | same as Turn_Signal | none (fault logic is model) | none |
| 2 | applications/LED_Blink_XCP_MPC5744P | SW, pot, RGB, CAN, XCP | PASS | 0003-0005, 0009, 0027 | none | none |
| 2 | applications/FreeRTOS_XCP_MPC5744P | pot, RGB, CAN, UART, XCP, FreeRTOS | PASS | 0003, 0005, 0009, 0011, 0027 | none | none |
| 3 | system/eDMA_MPC5744P | DMA_0 mem-to-mem, UART, red LED | BLOCKED (B5) | 0022, 0011, 0001 | none (check mem-to-mem in 0022) | likely fixed (edma model exists) |
| 3 | system/LP_STOP_MPC5744P | MC_ME RUN3/STOP0, WKPU wake | BLOCKED (B1, B12) | none | Power mode block, WKPU wake source | likely fixed (mc_me, wkpu exist) |
| 3 | safety/FCCU_MPC5744P | FCCU fake fault, SAFE mode, clear; SW1/SW2, LED | BLOCKED (B6) | 0001, 0004 | FCCU block | likely fixed (fccu model exists) |
| 3 | safety/FLASH_ECC_Error_Injection_MPC5744P | C55FMC over-program, MEMU report, FCCU alarm, UART | BLOCKED (B7, B6) | 0011 | Flash ECC inject, MEMU report, FCCU alarm | C55FMC stub |
| 3 | safety/SIUL_RegisterProtection_MPC5744P | SIUL2 REG_PROT soft/hard lock of IFER0, UART | FAIL (B15) | 0011 | Register protection block | REG_PROT not modelled |
| 3 | safety/XBIC_DMA_MPC5744P | XBIC_0/1 error injection on DMA path, UART | BLOCKED (B8, B5) | 0022, 0011 | XBIC inject/report block | likely fixed (xbic model exists) |

## New blocks needed (13)

Clock config (PLL0, run mode), CLKOUT config, software interrupt trigger, eTimer
compare/interrupt timer, SGEN, LIN slave, SPI slave mode, power mode (STOP0) with WKPU wake,
FCCU, flash ECC injection, MEMU report, SIUL2 register protection, XBIC.
Options on existing blocks to check: FlexCAN loop-back, eTimer 32-bit cascade, TSENS band gap
and calibration, eDMA mem-to-mem and DSPI request linking.

## Counts

29 examples in scope, as in the plan table. About 11 need no new block. 12 last passed vendor
SIL; 13 are BLOCKED, 2 PARTIAL, 1 FAIL, 1 never run, all on the old emulator.
