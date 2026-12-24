# Purpose: Host checks of the shared C: unit tests and PowerPC compile checks (DP-012-3, DP-015-2).
# Usage: make -C devkit_MPC5744P_tlc/shared check [OUT=/tmp/dir]
OUT ?= $(shell mktemp -d)
OUT := $(OUT)
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic
PPC = clang --target=powerpc-none-eabi -mcpu=e500 -O2 -ffreestanding $(CFLAGS) -Wconversion -Idrivers/include -Idrivers/target

check: test-regs test-hal test-xcp test-xcp-link xcp-vendor test-pil test-stream test-pty test-rtio test-bridge target-rtio ppc target-runtime
# Register map against the NXP device header (HW-01-1); the vendor header needs non-pedantic C.
test-regs:
	gcc -std=c99 -Wall -Wextra -Werror -Iplatform/MPC5744P/include -Idrivers/target tests/test_regs_map.c -o $(OUT)/regs && $(OUT)/regs
test-hal:
	gcc $(CFLAGS) -Idrivers/include -Idrivers/host tests/test_hal_host.c drivers/host/dk_hal_host.c -o $(OUT)/hal && $(OUT)/hal $(OUT)
XCP = -Ixcp/c -Ixcp/c/xcp-c xcp/c/dk_xcp.c xcp/c/xcp-c/xcp_core.c xcp/c/xcp-c/xcp_symbols.c
# Target link (FlexCAN/LINFlexD through dk_hal) exercised on the host drivers; timestamps off as on the MPC5744P.
test-xcp:
	gcc $(CFLAGS) -DXCP_ENABLE_TIMESTAMP=0 -DDK_XCP_TARGET_LINK -Idrivers/include -Idrivers/host tests/test_xcp.c $(XCP) drivers/host/dk_hal_host.c -o $(OUT)/xcp && $(OUT)/xcp $(OUT)
# Host link (TCP and SocketCAN) used by S-Function simulation and SIL.
test-xcp-link:
	gcc $(CFLAGS) -Idrivers/include -Idrivers/host tests/test_xcp.c $(XCP) xcp/c/xcp-c/xcp_posix.c xcp/c/xcp-c/xcp_socketcan.c drivers/host/dk_hal_host.c -o $(OUT)/xcplink && timeout 60 $(OUT)/xcplink
# shared/xcp/c/xcp-c is a copy of third_party/xcp-c; skipped where third_party/ is not present (packaged toolbox).
xcp-vendor:
	@if [ -d ../../third_party/xcp-c ]; then for f in xcp.h xcp_config.h xcp_core.c xcp_symbols.c xcp_posix.c xcp_socketcan.c; do cmp -s ../../third_party/xcp-c/$$f xcp/c/xcp-c/$$f || { echo "xcp/c/xcp-c/$$f differs from third_party/xcp-c"; exit 1; }; done; fi
test-pil:
	gcc $(CFLAGS) -Ipil tests/test_pil_proto.c pil/dk_pil_proto.c -o $(OUT)/pil && $(OUT)/pil
test-stream:
	gcc $(CFLAGS) -Ipil tests/test_pil_stream.c pil/dk_pil_stream.c pil/dk_pil_proto.c -o $(OUT)/stream && $(OUT)/stream
test-pty:
	gcc $(CFLAGS) -Ipil tests/test_pil_serial_pty.c pil/dk_pil_host_link.c pil/dk_pil_proto.c -lutil -o $(OUT)/pty && timeout 60 $(OUT)/pty
# rtiostream.h ships with MATLAB; set RTIOSTREAM_INC when MATLAB is installed elsewhere.
RTIOSTREAM_INC ?= /opt/MATLAB/R2026b/toolbox/coder/rtiostream/src
test-rtio:
	gcc $(CFLAGS) -Ipil -I$(RTIOSTREAM_INC) tests/test_rtiostream_pty.c pil/rtiostream_dk_host.c pil/dk_pil_host_link.c pil/dk_pil_stream.c pil/dk_pil_proto.c -lutil -o $(OUT)/rtio && timeout 60 $(OUT)/rtio
test-bridge:
	gcc $(CFLAGS) -Ipil -I$(RTIOSTREAM_INC) pil/dk_pil_bridge.c pil/rtiostream_dk_host.c pil/dk_pil_host_link.c pil/dk_pil_stream.c pil/dk_pil_proto.c -o $(OUT)/bridge
	gcc $(CFLAGS) -Ipil tests/pty_echo_target.c pil/dk_pil_host_link.c pil/dk_pil_stream.c pil/dk_pil_proto.c -lutil -o $(OUT)/ptytarget
	timeout 60 tests/test_pil_bridge.sh $(OUT)
target-rtio:
	gcc $(CFLAGS) -Ipil -Idrivers/include -I$(RTIOSTREAM_INC) -c pil/rtiostream_dk_target.c -o $(OUT)/rtio_uart.o
	gcc $(CFLAGS) -DDK_PIL_TRANSPORT_CAN -Ipil -Idrivers/include -I$(RTIOSTREAM_INC) -c pil/rtiostream_dk_target.c -o $(OUT)/rtio_can.o
# dk_pil_proto.c needs <string.h>; it is compile-checked for PowerPC once the pinned EWL/newlib is present (OI-03).
ppc:
	$(PPC) -c drivers/target/dk_hal_mpc5744p.c -o $(OUT)/hal_ppc.o
	$(PPC) -Ixcp/c -c blocks/c/dk_blocks.c -o $(OUT)/blocks_ppc.o
	$(PPC) -c blocks/c/dk_blocks_planned.c -o $(OUT)/planned_ppc.o
# Link a stand-in two-rate model with each runtime and memory layout (DP-012); needs /opt/e200-toolchain.
target-runtime:
	$(MAKE) -s -f runtime/runtime.mk ewl
	for rt in freertos baremetal trampoline; do for mem in flash ram; do runtime/tests/link_runtime.sh $(OUT)/rt_$$rt-$$mem $$rt $$mem || exit 1; done; done
.PHONY: check test-regs test-hal test-xcp test-xcp-link xcp-vendor test-pil test-stream test-pty test-rtio test-bridge target-rtio ppc target-runtime
