# Purpose: Build the host rtiostream shared library used by Embedded Coder PIL (PIL-002).
# Usage: make -C devkit_MPC5744P_coder/src/pil host-lib
SH = ../../shared/pil
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic -fPIC -I$(SH) -I.
host-lib: bin/libdk_rtiostream_host.so
bin/libdk_rtiostream_host.so: dk_rtiostream_host.c dk_rtio_ring.c $(SH)/dk_pil_host_link.c $(SH)/dk_pil_proto.c
	mkdir -p bin
	gcc $(CFLAGS) -shared $^ -o $@
.PHONY: host-lib
