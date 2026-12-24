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
- [ ] Write `examples/hellotick_build.m` (one spec, backend x runtime)
- [ ] Write the four `build_HelloTick_*.m` wrappers
- [ ] Generate the four models and build their ELF and A2L
- [ ] Write the model-only SIL test (pyxcp + xcp-client) and its spec
- [ ] Run SIL for all four examples with both XCP clients and record the results
- [ ] Add a README per example with the XCP objects and test results

## Risks

- A 50 us base rate may overrun in QEMU or on target; the build reports overruns. If it does,
  stop and ask.
- xcp-client headless scripting of downloads may be limited; then it gets a connect, upload and
  measure check and the result says so.
