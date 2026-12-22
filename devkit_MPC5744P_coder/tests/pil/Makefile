# Purpose: Build and run the rtiostream loopback test on Linux (PIL-005, PIL-006); not board evidence.
# Usage: make -C devkit_MPC5744P_coder/tests/pil check [OUT=/tmp/dir]
OUT ?= $(shell mktemp -d)
OUT := $(OUT)
SH = ../../shared/pil
SRC = ../../src/pil
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic -I$(SH) -I$(SRC)
check:
	gcc $(CFLAGS) rtio_echo_target.c $(SRC)/dk_rtiostream_target.c $(SRC)/dk_rtio_ring.c $(SH)/dk_pil_proto.c -o $(OUT)/tgt
	gcc $(CFLAGS) test_rtiostream.c $(SRC)/dk_rtiostream_host.c $(SRC)/dk_rtio_ring.c $(SH)/dk_pil_host_link.c $(SH)/dk_pil_proto.c -lutil -o $(OUT)/host
	timeout 60 $(OUT)/host $(OUT)/tgt
.PHONY: check
