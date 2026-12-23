# QEMU investigation: Simulink-generated MPC5744P images on the e200 SIL

Findings from bringing up Simulink-generated FreeRTOS images (HelloWorld2_coder,
HelloWorld_tlc, HelloWorld_coder) on the `devkit-mpc5744p` machine of the e200
QEMU fork, 2026-12-22 to 2026-12-23. The report separates simulator defects
(section 2) from firmware defects that QEMU exposed correctly (section 3), so
nothing in section 3 needs QEMU changes.

## 1. Environment

| Item | Value |
|---|---|
| QEMU binary | `/opt/e200-toolchain/bin/qemu-system-ppc`, `QEMU emulator version 11.1.92 (powerpc-vle-qemu 11.1.92~git20261221.7dc6247bc1.dirty)`, from the `powerpc-vle-qemu` package |
| QEMU source read | `github.com/dapperfu/qemu-powerpc-e200-eabi`, branch `e200-vle-v3`, HEAD `db703ee24d`. The binary was built from `7dc6247bc1` (dirty). The code quoted in 2.1 and 2.2 is the same at both commits |
| Machine | `-M devkit-mpc5744p`, core e200z4251n3, `-icount shift=4,sleep=off` |
| Harness | `DEVKIT-MPC5744P-Examples/tests/sil_survey.py` with `scripts/e200_sil.py` (strict lockstep, `sil=`, 1 ms quantum) |
| CAN | `-object can-bus,id=canbus0 -object can-host-socketcan,id=canhost0,if=vcan0,canbus=canbus0`, `canbus0=canbus0` on the machine |
| Compiler | clang for `powerpc-unknown-eabi`, `-mcpu=e200z4251n3 -mvle -mhard-float` |
| Debuggers | `powerpc-unknown-eabi-lldb` and S32DS `powerpc-eabivle-gdb` 4.9, both through `-gdb tcp::1234` |

## 2. Simulator defects

### 2.1 FlexCAN: a second frame into a serviced receive buffer is reported as OVERRUN

**Severity:** high. Any firmware that treats OVERRUN as an error loses every frame
after the first one on a receive buffer, even when the frames are seconds apart.

**Model:** `hw/net/can/mpc5744p_flexcan.c`, `fc_rx()`:

```c
code = (mb[0] & CS_CODE_MASK) >> CS_CODE_SHIFT;
code = code == CODE_RX_EMPTY ? CODE_RX_FULL : CODE_RX_OVERRUN;
```

A buffer that is not EMPTY always becomes OVERRUN. The header comment confirms the
intent ("else to the first matching one that is full or overrun, which becomes
overrun") and lists buffer locking as not modelled.

**Expected behaviour (MPC5744PRM chapter 37, receive buffer CODE table):** FULL
followed by a new frame stays FULL when the CPU serviced the buffer since the last
frame (read its C/S word, which locks it, then released the lock, for example by
reading CAN_TIMER). OVERRUN applies only when the previous frame was never read.
Please confirm the exact wording against the RM's Rx CODE table. This reading
matches NXP's FlexCAN documentation for other parts and how the generic
`hw/net/can/flexcan.c` tracks `FLEXCAN_MB_CNT_NOT_SRV`.

**Observed:** the firmware reads each frame correctly: IFLAG set, then C/S, ID, data,
CAN_TIMER read, then IFLAG cleared (`dk_can_rx` in `dk_hal_mpc5744p.c`). Even so,
every frame after the first on that buffer arrives with CODE 0b0110.

The gdb session below uses an auto-continuing breakpoint after the CAN_TIMER read
(`dk_hal_mpc5744p.c:284`) and another on the block's status
(`dk_blocks.c:158`). 0x0C0 frames were sent from the host 3 s apart:

```
rx read, r5(cs?)=00002da2          <- frame 1: status 0 (DK_OK, CODE FULL)
rx read, r5(cs?)=00000952
  blk status=5                     <- frame 2: DK_E_OVERFLOW (CODE OVERRUN)
rx read, r5(cs?)=000053ea
  blk status=5                     <- frame 3: DK_E_OVERFLOW
```

**Reproduce:**

1. Boot an image that keeps one receive buffer (IRMQ=1, RXIMR exact match on 0x0C0)
   and services it by polling: HelloWorld2_coder.elf, built before the firmware
   workaround in commit `2b9cd9a`/`8e23206` of simulink_DEVKIT-MPC5744P. Or any
   image that polls IFLAG, reads C/S, ID and data, reads CAN_TIMER and clears IFLAG.
2. Send `cansend vcan0 0C0#01`, wait 1 s, then send `cansend vcan0 0C0#00`.
3. Read the buffer's CODE in the firmware after the second frame: it is 0x6.
   On silicon it should be 0x2.

With the SIL harness, the stimulus is
`{"steps":[{"t_ms":500,"can":[192,"01"]},{"t_ms":1000,"can":[192,"00"]},{"t_ms":1500,"can":[192,"01"]}]}`.

**Suggested fix:** keep a per-buffer `serviced` bit. Set it when the guest reads the
buffer's C/S word, or when it reads CAN_TIMER after doing so, if locking is
modelled later. Clear it when `fc_rx()` writes a frame. Then:

```c
if (code == CODE_RX_EMPTY || serviced[target]) {
    code = CODE_RX_FULL;
} else {
    code = CODE_RX_OVERRUN;
}
serviced[target] = false;
```

Reads from the gdbstub also go through `fc_read()`. If the bit is set on a C/S
read, debugger memory reads will mark buffers serviced. That is acceptable, but
it is worth a note in the model.

### 2.2 e200z4251n3: `efsmax` / `efsmin` are not implemented

**Severity:** medium. Ordinary C code traps. clang turns `fmaxf()`/`fminf()` into
these instructions for `-mcpu=e200z4251n3 -mhard-float`.

**Observed** (`-d int`, guest_errors):

```
invalid/unsupported opcode: 04 - 18 - 0a - 03 (1063bab0) 01004c2e
Raise exception at 01004c2e => HV_EMU (96) error=21
```

`llvm-objdump --mcpu=e200z4251n3` decodes `0x1063bab0` as `efsmax r3, r3, r23`.
The source line was `fmaxf(tauFast, 0.05F)`. The image ends in `IVOR6_Vector`.

**Model:** `target/ppc/translate/spe-ops.c.inc` has the SPE single-precision group
(`efsadd`…`efscfsf`, opc3 `0x0B`). Primary opcode 4, opc2 `0x18`, opc3 `0x0A`
(`efsmax`), and its pair `efsmin`, have no handler.

**Expected:** both are part of the EFPU2 instruction set that LLVM targets for
e200z4251n3. Please confirm against the e200z4 core reference manual's EFPU2
chapter before implementing: `efsmax`/`efsmin` return the larger or smaller
operand, with the EFPU2 rules for NaN and denormal inputs.

**Reproduce:** compile `float f(float a){return __builtin_fmaxf(a, 0.05f);}` with
`-mcpu=e200z4251n3 -mvle -mhard-float -O2`, call it from any image, and run it.

**Firmware workaround in use:** `-fno-builtin-fmaxf -fno-builtin-fminf`, so the
call goes to the EWL library. That costs a call per use on silicon, which is why
an emulator fix is preferred.

### 2.3 Known gaps that affected this work (already in SIL_BLOCKING.md)

No new report is needed; they are listed here so the effect on generated code is
on record:

- **ADC_0 (B11).** Unimplemented, while ADC_1 is modelled. A driver bug pointed
  "ADC_1" at ADC_0's address (0xFBE00000). It showed up only as 100,000
  `mpc5744p.adc_0: unimplemented device read (size 4, offset 0x0010)` lines and a
  silent spin timeout. A guest-error log line for an access with no device at
  all would not help, because the slot exists. A one-time warning such as "ADC_0
  is not modelled; did you mean ADC_1 at 0xFFE04000?" would have saved time.
- **MC_ME, PLLDIG, XOSC (B1).** Not modelled. The `system160mhz()` wait loops run
  through because the status bits read 0. No functional impact here.

## 3. Firmware defects found with QEMU (not QEMU bugs)

QEMU behaved correctly in each case. They are listed because they are the kind of
fault the SIL catches, and two of them, 3.1 and 3.4, are latent in
DEVKIT-MPC5744P-Examples too.

| # | Defect | Symptom in QEMU | Fix |
|---|---|---|---|
| 3.1 | EWL `libc99.a` built without `-fno-builtin`. clang turned `__fill_mem`'s byte loop into a tail call to `memset`, which calls `__fill_mem`: infinite loop for any `memset` with `n % 4 != 0` | Hung in `memset` during `HelloWorld2_coder_initialize` (lldb: `strncpy` padding 19 bytes in `dk_xcp_can_init`), before the scheduler | `-fno-builtin` in `ewl.mk` (both target trees, and `DEVKIT-MPC5744P-Examples/make/ewl.mk`) |
| 3.2 | SARADC base addresses permuted in `dk_mpc5744p_regs.h` (ADC_1 = 0xFBE00000) | ADC_0 unimplemented-device reads; potentiometer never read | Addresses from NXP `MPC5744P.h` |
| 3.3 | Potentiometer on ADC_1 channel 0 instead of AN6 | Pot value constant | Channel 6, as `ADC_MPC5744P` reads it |
| 3.4 | `dk_can_init` never set SIUL2 MSCR16/IMCR32 for CAN0 (PB0/PB1) | `dk_can_tx` returned OK but no frame on vcan0. The model correctly keeps buffers pending while Tx is unrouted | MSCR/IMCR routing as in `FlexCAN_MPC5744P` |
| 3.5 | CAN_1/CAN_2 base addresses wrong | Not exercised | Addresses from NXP `MPC5744P.h` |
| 3.6 | CAN Receive block discarded the frame when `dk_can_rx` returned `DK_E_OVERFLOW` | Blue LED followed only the first 0x0C0 frame (exposed by 2.1, but a real bug on silicon when two frames arrive within one poll) | Keep `fresh` on overflow |

## 4. Notes for the harness and documentation

- **Stray instances on vcan0.** A second `qemu-system-ppc` attached to `vcan0`
  inflated the captured frame counts by about 1.85× and made them vary between
  runs. `sil_survey.py` could warn when another process is bound to the same CAN
  interface, or check that every captured frame's timing fits a period.
- **Captured frames.** The harness JSON keeps only the first and last few frames
  per run (`can.first`, `can.last`). Signals that change mid-run, such as a button
  bit on 0x1D3 between 1.0 s and 1.6 s, cannot be checked from the report. An
  option to keep all frames, or per-ID change lists like `edges`, would help.
- **Trace event names.** The MPC5744P model's events are `mpc5744p_flexcan_*`. The
  generic `flexcan_*` events never fire on this machine, which is easy to get
  wrong. A line in the machine documentation would help.

## 5. Results after the firmware fixes, with workaround 2.2 in place

3 s SIL, `vcan0` attached:

- **HelloWorld2_coder, 100 ms rates:** 0x0A0, 0x0A1, 0x0A2, 0x0B1 and 0x0B2 every
  100 ms (30 each). The blue LED follows every 0x0C0 command within 15 ms. The
  green blink is 0.5 Hz at pot 0 and 10 Hz at full scale.
- **HelloWorld_tlc and HelloWorld_coder:** identical behaviour. 0x1D0 every 100 ms,
  0x1D2 and 0x1D3 every 50 ms, 0x1D1 every 500 ms. Blue toggles every 250 ms, red
  every 500 ms, and the green software PWM follows the pot.
- **Blink5 (Examples repo) with the fixed `ewl.mk`:** PA4–PA8 at 32, 16, 8, 4 and
  2 Hz, unchanged.
