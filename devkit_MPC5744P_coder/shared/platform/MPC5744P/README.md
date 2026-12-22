# MPC5744P board support (vendored)

Unchanged copies from DEVKIT-MPC5744P-Examples (BSD 3-Clause, see the headers
of each file), commit `0a40526b1cee51a39db2020b4f23dc4f5e26442e` (2026-12-11):

| Here | Source in DEVKIT-MPC5744P-Examples |
|---|---|
| `src/startup.S` | `platform/MPC5744P/Startup_Code/startup.S` |
| `ld/libs.ld`, `ld/57xx_flash.ld`, `ld/57xx_ram.ld` | `platform/MPC5744P/Linker_Files/` |
| `src/*.c` (RCHW, INTC init, IVOR table, SW-mode ISR vector table, PLL) | `examples/basics/Hello_World_FreeRTOS/src/` |
| `include/*.h` | `examples/basics/Hello_World_FreeRTOS/include/` (not `FreeRTOSConfig.h`) |
| `make/ewl.mk` | `make/ewl.mk` (builds libc99/libm/librt from `third_party/e200_ewl2`) |

The ISR vector table sends vector 0 to `vPortYieldISR` and vector 226 (PIT_0
channel 0) to `vPortTickISR`, and `Vector.c` sends IVOR4 to `IVOR4_Handler`:
the FreeRTOS port (`third_party/FreeRTOS/portable/GCC/MPC5744P`) defines all
three. The bare-metal runtime (`../../runtime/dk_rt_baremetal.c`) defines them
as traps, since it runs with external interrupts disabled.

Refresh by copying the files again from a newer commit and updating this table.
Do not edit them here; put board behaviour in `../../runtime/`.
