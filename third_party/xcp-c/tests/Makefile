# Usage: make -C third_party/xcp-c/tests check [OUT=/tmp/dir]
OUT ?= $(shell mktemp -d)
CFLAGS = -std=c99 -Wall -Wextra -Werror -pedantic -I..
check:
	gcc $(CFLAGS) test_xcp_instances.c ../xcp_core.c ../xcp_symbols.c ../xcp_posix.c ../xcp_socketcan.c -o $(OUT)/inst && $(OUT)/inst
.PHONY: check
