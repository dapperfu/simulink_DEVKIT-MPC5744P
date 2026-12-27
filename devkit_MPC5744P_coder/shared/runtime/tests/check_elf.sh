#!/bin/sh
# Purpose: Check a linked runtime ELF has what the board needs (DP-012).
# Usage: check_elf.sh <elf> freertos|baremetal|trampoline
# Reference: plans/20261222_170714_freertos-runtime-wiring.md
elf=$1
rt=$2
case $(uname -s) in
  MINGW*|MSYS*|CYGWIN*) tool=${DK_LLVM:-C:/e200-toolchain}/bin/ ;;   # no program prefix on Windows
  *) tool=${DK_LLVM:-/opt/e200-toolchain}/bin/powerpc-unknown-eabi- ;;
esac
nm=${tool}llvm-nm
rd=${tool}llvm-readelf
need="main _start dk_rt_run dk_rt_board_init dk_rt_prof standin_step0 standin_step1 VTABLE IntcIsrVectorTable"
if [ "$rt" = freertos ]; then
  need="$need vTaskStartScheduler vPortTickISR vPortYieldISR IVOR4_Handler uxTaskGetStackHighWaterMark"
fi
if [ "$rt" = trampoline ]; then   # Req: DP-012-9
  need="$need StartOS tpl_it_handler tpl_sc_handler IVOR4_Handler IVOR8_Handler tpl_check_stack dk_tpl_tasks"
fi
syms=$($nm "$elf") || exit 1
for s in $need; do
  echo "$syms" | grep -q " $s\$" || { echo "$elf: missing $s"; exit 1; }
done
$rd -S "$elf" | grep -q " xcp_symbols " || { echo "$elf: no xcp_symbols section (dk_rt_prof not published to XCP)"; exit 1; }
$rd -h "$elf" | grep -q "PowerPC" || { echo "$elf: not a PowerPC ELF"; exit 1; }
