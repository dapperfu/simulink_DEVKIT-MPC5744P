# HelloTick XCP examples (FreeRTOS and bare metal, TLC and Coder)

## Goal

Four examples generated from one specification, `examples/hellotick_build.m`:

| Example | Backend | Runtime |
|---|---|---|
| `HelloTick_FreeRTOS_tlc` | devkit_MPC5744P_tlc | FreeRTOS |
| `HelloTick_FreeRTOS_coder` | devkit_MPC5744P_coder | FreeRTOS |
| `HelloTick_BareMetal_tlc` | devkit_MPC5744P_tlc | bare metal |
| `HelloTick_BareMetal_coder` | devkit_MPC5744P_coder | bare metal |

Each has an XCP server on CAN and is built and tested in QEMU SIL with both pyxcp and
xcp-client.

## Decisions (from the planning questions)

1. Blink frequencies are square-wave frequencies: red 100 Hz, green 1 kHz, blue 10 kHz.
2. Base rate 50 us (20 kHz). Each LED toggles in software: blue every step, green every 10,
   red every 100 steps.
3. One XCP enable per LED: `redEnable`, `greenEnable`, `blueEnable` (boolean, default 0). A
   disabled LED is held off.
4. XCP on CAN only: FlexCAN_0, 500 kbit/s, CRO 0x7E0, DTO 0x7E1, DAQ event 10 ms.
5. Slow task 10 ms: `sine = sineAmp * sin(2*pi*sineFreqHz*t)`, t from the model clock.
   `sineAmp` default 1, `sineFreqHz` default 1 (single, tunable).
6. `pot` = raw ADC_1 counts as single (0..4095). `potFiltered` = first-order low pass,
   `alpha = Ts/(tau+Ts)`, `tau` single default 1 s, tunable; tau <= 0 gives alpha = 1.
7. SIL checks reuse `tools/sil_verify` Session (model-only, no vendor ELF): edge counts on
   `net:LED_RED/GREEN/BLUE` act as the logic analyser.
8. The same probes run through pyxcp and xcp-client: connect, upload and download each
   calibration, read `sine`, `pot`, `potFiltered`.

## TODO

- [x] Save this plan to `plans/` and commit it
- [x] Add the HelloTick requirements to `reqs/` and commit them first
- [x] Write `examples/hellotick_build.m` (one spec, backend x runtime)
- [x] Write the four `buildHelloTick*.m` wrappers
- [x] Add DP-012-10 (runtime tick from the model base rate)
- [x] Make both paths' runtimes run the DP-012-10 tick (bare metal, FreeRTOS; Trampoline refuses)
- [x] Generate the four models and build their ELF and A2L
- [x] Write the model-only SIL test (pyxcp + xcp-client) and its spec
- [x] Run SIL for all four examples with both XCP clients and record the results
- [x] Add a README per example with the XCP objects and test results

## Decision 9 (after the first build)

The runtimes ran a fixed 1 ms tick, so a 50 us rate could not build. The user chose a
configurable tick: the tick follows the model's fundamental step when it is under 1 ms
(DP-012-10).

## SIL results (2026-12-24)

Bare metal TLC and Coder: 32/32. FreeRTOS TLC and Coder: 31/32. Blue (10 kHz) misses 1 tick
in 11 at the harness's 62.5 MHz icount model (5 % at 125 MHz, none at 250 MHz); the run TODO
stays open until the user decides how to treat this.

Update: the user chose to optimize the FreeRTOS tick. Under a sub-millisecond tick the base
rate now steps from the tick hook; both FreeRTOS examples pass 32/32, so all four pass.

## Risks

- A 50 us base rate may overrun in QEMU or on target; the build reports overruns. If it does,
  stop and ask.
- xcp-client headless scripting of downloads may be limited; then it gets a connect, upload and
  measure check and the result says so.
