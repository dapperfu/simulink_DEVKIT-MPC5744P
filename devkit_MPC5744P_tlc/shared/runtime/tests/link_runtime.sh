#!/bin/sh
# Purpose: Link the stand-in model with one runtime and memory layout, using
#   the lists in runtime.mk, then check the ELF (DP-012).
# Usage: link_runtime.sh <outdir> freertos|baremetal flash|ram   (run from shared/)
# Reference: plans/20261222_170714_freertos-runtime-wiring.md
set -e
out=$1
rt=$2
mem=$3
vars=$(make -s -f runtime/runtime.mk print DK_RUNTIME="$rt" DK_MEMORY="$mem")
get() { echo "$vars" | sed -n "s/^$1=//p"; }
cc=$(get DK_CC)
cflags=$(get DK_CFLAGS)
defs=$(for d in $(get DK_RT_DEFS); do printf -- '-D%s ' "$d"; done)
incs=$(for i in $(get DK_RT_INCS) runtime/tests; do printf -- '-I%s ' "$i"; done)
mkdir -p "$out"
for f in $(get DK_RT_SRCS) $(get DK_RT_ASM) runtime/tests/standin.c runtime/tests/ert_main.c; do
  $cc $cflags -Wall $defs $incs -c "$f" -o "$out/$(basename "$f").o"
done
$cc $(get DK_LDFLAGS) -Wl,-Map,"$out/standin.map" "$out"/*.o $(get DK_LIBS) -o "$out/standin.elf"
runtime/tests/check_elf.sh "$out/standin.elf" "$rt"
echo "target-runtime $rt $mem: ok"
