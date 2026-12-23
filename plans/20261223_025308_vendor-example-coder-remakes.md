# Vendor example remakes on Path B (coder), with paired SIL

Remake every peripheral C example in `/projects/DEVKIT-MPC5744P-Examples/examples/` 1:1 as a
Path B model (`devkit_MPC5744P_coder`, System object blocks). The vendor C ELF and the model ELF
run the same e200 QEMU SIL stimulus and SHALL produce the same trace.

Spec: `plans/20261222_125823_path-b-system-object-target.md`. Requirements: `reqs/srs`, `reqs/tp`.

## Decisions (user answers, 2026-12-23)

1. Scope: peripheral examples only. Out: Benchmark_MPC5744P, Benchmark_EWL_MPC5744P, TickBench,
   20Square, Heartbeats-cursor, rust/, llvm-ir/.
2. Pass: same trace within a tolerance. Both ELFs run under `tests/sil_survey.py` of the vendor
   repo with the same stimulus; pin edges, CAN frames and UART bytes match event for event,
   timing within one model step (default 1 ms, set per example).
3. Missing peripherals: add requirement, HAL interface, host model, target driver and System
   object block, then build the example from blocks. No C Caller wrappers of vendor code.
4. Unmodelled QEMU peripherals: extend the QEMU model in the fork `/projects/qemu/qemu-powerpc-e200-eabi` (user, 2026-12-23; `DEVKIT-MPC5744P-SIL` is only the launcher)
   (edited from this session, under that repo's rules) so every pair is compared.
5. Layout: `examples/vendor/<category>/<Name>_coder/` with `build<Name>.m`, `t<Name>.m`,
   `TEST_PLAN.md`, the model and its generated output as for XCPTest.
6. Runtime: as the vendor example (bare metal, or FreeRTOS where the vendor uses FreeRTOS).
7. Harness: reuse `sil_survey.py`; add a trace-diff script and a MATLAB test per pair that
   calls it.
8. Vendor bugs found by SIL: fix the vendor C in its repo and make the model match the fix.
9. Requirements first: HW-xx rows per new peripheral in `reqs/srs`, TP cases per pair in
   `reqs/tp`, each committed before the code (Exception 2).
10. Delivery in category waves; merge to `dev/mcp` after each wave.

## In scope (by wave)

| Wave | Category | Examples | New blocks / QEMU work (to confirm per example in TODO 2) |
|---|---|---|---|
| 1 | basics | Blink5, Heartbeat, HeartBeatCAN, Hello_World, Hello_World_FreeRTOS, Hello_World_PLL, Hello_World_PLL_Interrupt | PLL/clock config, CLKOUT; QEMU MC_CGM clock out |
| 1 | timers | eTimer_MPC5744P, eTimer_Freq_Measurement_MPC5744P | eTimer capture/compare |
| 2 | analog | ADC_MPC5744P, SGEN_FlexPWM_MPC5744P, TSENS_MPC5744P | SGEN, TSENS |
| 2 | communication | FlexCAN_MPC5744P, LINFlexD_UART_MPC5744P, LINFlexD_LIN_Master_MPC5744P, LINFlexD_LIN_Slave_MPC5744P, SPI_MPC5744P, SPI_DMA_MPC5744P | LIN master/slave, SPI with eDMA |
| 2 | applications | Buttons_Pot_CAN_MPC5744P, Turn_Signal_MPC5744P, Fault_Manager_MPC5744P, LED_Blink_XCP_MPC5744P, FreeRTOS_XCP_MPC5744P | XCP (exists), fault manager pieces |
| 3 | system | eDMA_MPC5744P, LP_STOP_MPC5744P | eDMA, low-power STOP mode; QEMU MC_ME modes |
| 3 | safety | FCCU_MPC5744P, FLASH_ECC_Error_Injection_MPC5744P, SIUL_RegisterProtection_MPC5744P, XBIC_DMA_MPC5744P | FCCU, ECC injection, REG_PROT, XBIC; QEMU models for each |

## Constraints

- Embedded Coder is unlicensed here: model ELFs come from the registered GRT + LLVM PowerPC VLE
  path used by XCPTest. ERT evidence stays PENDING.
- MATLAB: main checkout uses matlab1; parallel workers use matlab2..4, one each, no shared state.
- The working tree has uncommitted Path A edits not made by this plan; they are not touched.
- Every edit is its own commit and push (`.claude/rules/git/`).

## TODO

- [x] 1. Save this plan to `plans/` and commit it alone.
- [x] 2. Survey each in-scope vendor example: peripherals, registers touched, SIL.md verdict, QEMU gaps, Path B block coverage. Write `examples/vendor/COVERAGE.md`.
- [x] 3. Pair harness: trace-diff script (vendor ELF vs model ELF, tolerance per example) and a MATLAB wrapper test; prove it on the existing HelloWorld pair. Done: tools/sil_pair (sil_pair.py runner, sil_diff.py, silPair.m, tSilPair.m 2/2). Proven on vendor Heartbeat (self PASS, vs HelloWorld_coder FAIL naming LED and CAN differences); vendor Hello_World stalls at 0x00000060 under the installed QEMU and is rejected as not comparable.
- [ ] 4. Wave 1 requirements (TP cases, any new HW rows), then basics + timers blocks, models, SIL pairs; merge to `dev/mcp`.
- [ ] 5. Wave 2 requirements, then analog, communication, applications blocks, models, SIL pairs; merge to `dev/mcp`.
- [ ] 6. QEMU models for wave 3 peripherals in the fork `qemu-powerpc-e200-eabi`; pin the QEMU version here.
- [ ] 7. Wave 3 requirements, then system + safety blocks, models, SIL pairs; merge to `dev/mcp`.
- [ ] 8. Vendor C fixes for any SIL-found bugs, in the vendor repo, with matching model changes.
- [ ] 9. Summary table of all pairs (PASS / FAIL / reason) in `examples/vendor/README.md`.
