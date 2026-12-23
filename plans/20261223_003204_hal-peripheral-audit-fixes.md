# HAL peripheral fixes from the vendor-example audit

## Goal

Make the shared MPC5744P HAL (`devkit_MPC5744P_tlc/shared/drivers/target/`) set up each
peripheral correctly, checked against the MPC5744P Reference Manual Rev 6.1 and
`MPC5744P.h`, not only the vendor examples. Both `_tlc` and `_coder` use the same
`shared/`, so each fix lands once in `devkit_MPC5744P_tlc/shared` and is then copied to
`devkit_MPC5744P_coder/shared` (refresh `PINNED_REVISION`).

Source: the five-part audit of 2026-12-23 (clocks/GPIO/safety, analog, CAN, serial,
timers/DMA). "Confirmed" findings were re-checked against the header or RM; the rest
are re-checked as the first step of their TODO before any edit.

## Approach

1. Stop hand-typed addresses. A host test compiles `dk_mpc5744p_regs.h` together with
   `MPC5744P.h` and checks every `DK_*_BASE*` and register offset against the header's
   module instance and `offsetof()` on its struct. The test fails first, then each
   peripheral fix makes its part pass (test and fix share a commit, Exception 1a).
2. Fix one peripheral per group of commits, in order of what breaks the most blocks.
3. Requirement changes (`reqs/`) are committed before the code that implements them.
4. Each edit is its own commit and push; the TODO checkoff rides in the commit that
   finishes it.

## Open questions (answers recorded here before Build)

1. **Pin ownership:** should each HAL `*_init` route its own pins (as `dk_can_init` does),
   or should one board-level pin table in `dk_rt_board.c` route all DEVKIT pins at start?
2. **Which LINFlexD is the PC serial link?** The vendor examples use LINFlexD_1
   (PD9/PD12) for OpenSDA; PIL defaults to instance 0. Change the PIL/XCP UART default
   to 1, and is LINFlexD_0 (PB2/PB3) the LIN PHY on your board?
3. **Auxiliary clock 0 rates:** vendor examples use MOTC_CLK = 160 MHz (PLL0/1) and
   ADC_CLK = 32 MHz (/5) or 80 MHz (/2). Which ADC_CLK do you want, and should FlexPWM
   assume 160 MHz (changes `DK_PWM_CLK_HZ` and lowers the minimum PWM frequency only if
   the prescaler is also added)?
4. **FlexPWM prescaler:** add PRSC so the block covers ~1 Hz to 1 MHz (which would let
   HelloWorld2's green LED use hardware PWM later), or keep the current range and tighten
   the mask to what the HAL accepts?
5. **PWM pin table:** which FlexPWM module/submodule/channel A pads should the block
   offer on the DEVKIT headers? Without a table the block cannot route its output.
6. **CAN 1 Mbit/s:** fix the bit timing (e.g. 10 tq with PRESDIV=3, or 20 tq with
   PRESDIV=1) and keep 1 Mbit/s, or remove it from both masks?
7. **CAN extended-ID receive:** add an `extended` parameter to `dk_can_rx` and to the
   CAN Receive block (both flavours), which changes the block's parameters and the
   coverage matrix?
8. **CAN receive filters:** set every RXIMR inside Freeze in `dk_can_init` (needs all
   filters known at init, so the block registers its filter at init), or briefly
   re-enter Freeze when a new filter is added at run time (drops bus traffic for a few
   bit times)?
9. **External interrupt:** replace the free "pad" + "EIRQ line" pair with one list of
   valid pad→REQ pairs from RM Table 2-5 (breaks saved models that use an invalid pair),
   or keep both fields and reject invalid pairs at build time?
10. **Temperature sensor:** implement the RM 7.8.1 ratiometric formula (bandgap ADC0
    ch10 plus factory K1..K4 from test flash), or mark the block "planned" until it can
    be checked on hardware?
11. **PitCounter channel 0:** forbid it (range 1..3) since it is the base-rate tick, or
    keep 0 available for FreeRTOS builds if the FreeRTOS tick moves elsewhere?
12. **Watchdog reset:** configure FCCU NCF[14] as a functional reset in the Watchdog
    block init, which means writing FCCU configuration (its own unlock/config sequence)?
13. **SENT:** fix the SRX register map, prescaler and pin now, or mark the block
    "planned" until there is a SENT source to test against?
14. **Safety blocks (FCCU, XBIC, ECC injection, register protection):** out of scope
    for this plan, or add HAL code for them here?
15. **Hardware checks:** can you run each fixed peripheral on the board (LED/scope/CAN
    analyser/terminal) after its TODO, or should the plan stop at host tests and SIL?

## Decisions (from the user's answers, 2026-12-23)

1. Q1: each HAL `*_init` routes its own pins (MSCR SSS/OBE/IBE/APC and IMCR), as
   `dk_can_init` already does.
2. Q2: the PC serial link (PIL, XCP on UART, UART blocks' default) moves to LINFlexD_1
   (PD9/PD12). LINFlexD_0 (PB2/PB3) is the LIN transceiver: LIN Master uses instance 0,
   and the UART blocks no longer offer instance 0.
3. Q3: ADC_CLK = 80 MHz (AC0_DC2 = PLL0/2); MOTC_CLK = 160 MHz (AC0_DC0 = PLL0/1), so
   FlexPWM and eTimer count at 160 MHz.
4. Q4: FlexPWM covers 1 Hz to 1 MHz using the PRSC prescaler.
5. Q6/Q7: CAN bit rate (including a working 1 Mbit/s) and standard/extended ID are
   dropdowns on the CAN block masks, both flavours. `dk_can_rx` gains an `extended`
   argument.
6. Q8 (best practice): every RX filter is registered and its RXIMR written inside
   Freeze. Blocks register filters during their init step, before the module leaves
   Freeze; the HAL starts the module on the first step, after all inits ran. Adding a
   filter after start returns DK_E_BUSY.
7. Q9 (best practice): the External Interrupt mask offers one dropdown of valid
   pad→REQ pairs from RM Table 2-5; the HAL looks up the IMCR SSS and rejects any pair
   not in its table.
8. Q10/Q13: temperature sensor (RM 7.8.1 formula with bandgap and K1..K4) and SENT
   (SRX map, prescaler, F_RDY clear, pin) are implemented properly.
9. Q11: PitCounter channel 0 is forbidden (range 1..3).
10. Q12: the Watchdog init configures FCCU NCF[14] as a functional reset.
11. Q5, Q14, Q15 not answered; defaults until told otherwise: the PWM block offers the
    DEVKIT header pads found in RM Table 2-5 for each submodule's channel A; safety
    peripherals stay out of scope; verification stops at host tests and SIL, with
    hardware checks left to the user.
12. (2026-12-23, user) A pin interlock fails the build when two blocks route one pad to
    different functions, and every pin and peripheral selection is validated before code
    generation, in both flavours (HW-01-4, HW-01-5).
13. (2026-12-23, user) Each peripheral module gets a top-level configuration block
    (FlexCAN, LINFlexD, DSPI, ADC, FlexPWM, eTimer, SRX) holding its settings; I/O blocks
    pick the module and read the settings from it. No module setting is hard-coded in the
    HAL. Every fixed-choice setting, including FlexPWM frequency/alignment/prescaler/pad,
    is a dropdown with readable labels ("500 kbit/s", "20 kHz") (HW-01-6, HW-01-7).
    Settings flow: config block mask -> `devkit_blocks.json` -> generated S-function/
    System object -> one `dk_<periph>_config_t` passed to `dk_<periph>_init`.

## TODOs

- [x] Save this plan to `plans/` and commit it.
- [x] Record the answers to the open questions in this file.
- [x] Amend the affected `reqs/` items (CAN extended RX, PWM range, EIRQ pad pairs,
      PIT channel range, TSENS method, as decided) before any code change.
- [x] Add the host register-map test (`shared/tests/test_regs_map.c` + Makefile target)
      that checks `dk_mpc5744p_regs.h` against `MPC5744P.h`; expected to fail.
- [x] **Clocks:** enable MC_CGM AC0_SC = PLL0, AC0_DC0 (MOTC_CLK) and AC0_DC2 (ADC_CLK)
      in board init; fix the `mode_entry.c` SC_DC0 comment.
- [x] **GPIO:** swap `DK_MSCR_PUE`/`DK_MSCR_PUS` (checked against the header bitfield order;
      a host test cannot check big-endian bitfields, and the host HAL has its own pull model).
- [x] **External interrupt:** write IMCR[173+n] with the pad's SSS; validate pad/line
      pairs in the HAL and both block masks; keep the pad's pull setting. (Done in 05f83ee and
      9e6dad4: one pin dropdown of valid pad/line pairs, so an invalid pair cannot be chosen,
      and an explicit pull dropdown replaces "keep the pull", per the best-practice answer.)
- [x] **Reset cause:** keep the F_VOR and F_TSR bits in the reported cause.
- [x] **Watchdog:** configure FCCU NCF[14] reaction (if answered yes).
- [x] **ADC:** set `MSCR.APC` on the selected pad (pad table per module/channel), run
      calibration, set ADCLKSEL and CTR timing; restrict channels to those that exist.
- [x] **Temperature sensor:** implement the RM formula, or mark planned (per answer).
- [ ] **FlexPWM (moved):** taken over by `plans/20261223_011024_xcptest-example-tunable-flexpwm.md`
      (user chose "Do FlexPWM here" in that session); this plan no longer edits FlexPWM. Original scope: correct bases (0xFBC00000/0xFFC04000), OUTEN 0x140, MCTRL 0x148,
      CTRL2 INDEP, DTCNT0/1 = 0, DISMAP = 0, clock rate, prescaler, pin table; reject
      NaN duty; match mask ranges to the HAL.
- [x] **eTimer capture:** correct bases (0xFBC20000/0xFFC24000/0xFBC28000 — check
      ETIMER_1 in the RM memory map), CAPT1 0x04, CCCTRL 0x1C, ENBL 0x10C, CTRL1
      PRISRC = IP bus with SECSRC = channel input, CCCTRL CPT1 rising + ARM, input pin
      routing, disable channel before reconfiguring.
- [x] **eDMA:** SSRT 0x1E, CDNE 0x1F; clear errors through CERR; clear CSR before
      writing the TCD; check D-cache state.
- [x] **PIT:** forbid channel 0 (per answer); read-modify-write PIT MCR so FRZ stays set.
- [x] **FlexCAN:** RXIMR inside Freeze (per answer); wait for FRZACK/NOTRDY to clear on
      exit; check BUSY on RX; fix or drop 1 Mbit/s; extended-ID RX (per answer); reject a
      second bit rate on a running module; detect shared (id, mask) between blocks.
- [x] **XCP on CAN:** treat DK_E_OVERFLOW as data in `dk_xcp.c` CRO poll.
- [x] **LINFlexD:** correct bases (0xFBE84000/0xFFE90000); route TX/RX pins; UART and
      PIL default instance (per answer); one baud per instance enforced.
- [x] **LIN master:** wait for INIT state; 13-bit break (MBL=3); release RMB after each
      frame; abort (ABRQ) on timeout.
- [x] **DSPI:** correct DSPI_2/3 bases (0xFBE70000/0xFBE74000); `DK_CLK_SPI_HZ` = 40 MHz;
      route SIN/SOUT/SCK/CS pins; CLR_TXF/CLR_RXF on init; limit CS to 4 on DSPI_2/3.
- [x] **SENT:** fix the SRX map, prescaler, F_RDY clear and pin, or mark planned.
- [ ] **Configuration blocks:** add one config block per module to `devkit_blocks.json`
      (both generators), a `dk_<periph>_config_t` per HAL init, readable dropdown option
      sets, and the build checks "module used without config block" / "module configured
      twice"; move bit rate, baud, frame format and PWM settings out of the I/O blocks
      (HW-01-6, HW-01-7).
- [ ] **Pin interlock and validation:** one shared pad/function table (generated from
      RM Table 2-5 data) used by a build-time check in both flavours; fail on a pad routed
      twice to different functions and on any invalid pad, channel, setting or reserved
      resource (HW-01-4, HW-01-5).
- [ ] Align `_tlc` and `_coder` mask ranges and option lists (UART/SPI/LIN baud, CAN
      bitrate, PWM frequency, channels).
- [ ] Remove the stale "UNVERIFIED" comments as each section is fixed.
- [ ] Copy `devkit_MPC5744P_tlc/shared` to `devkit_MPC5744P_coder/shared` and update
      `PINNED_REVISION`.
- [ ] Run the host tests, rebuild the S-functions, regenerate the coder classes, and
      build HelloWorld/HelloWorld2 in SIL to show nothing regressed.
- [ ] Hardware check of each fixed peripheral (if answered yes).

## Not in scope

- New safety peripherals (FCCU/XBIC/ECC/register protection) unless question 14 says so.
- The DEVKIT schematic check and the CAN transceiver (SBC) setup, which need the board
  documents.
