# Purpose: The one list of runtime sources, include paths, defines, linker
#   scripts and flags for an MPC5744P executable, per runtime and memory.
# Rationale: The shared check (../Makefile target-runtime) and the Simulink
#   build hook (dk_add_runtime.m, via `make -f runtime.mk print`) both read it,
#   so the two cannot list different files (plan decision 7).
# Usage: make -f runtime.mk print DK_RUNTIME=freertos|baremetal DK_MEMORY=flash|ram
#        make -f runtime.mk ewl      (build the EWL C library once)
# Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md

DK_SHARED   := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)
DK_ROOT     ?= $(abspath $(DK_SHARED)/../..)
DK_LLVM     ?= /opt/e200-toolchain
DK_FREERTOS ?= $(DK_ROOT)/third_party/FreeRTOS
DK_EWL_SRC  ?= $(DK_ROOT)/third_party/e200_ewl2
DK_EWL_OUT  ?= $(DK_ROOT)/build/e200_ewl2
DK_RUNTIME  ?= freertos
DK_MEMORY   ?= flash

# The rtwoption popups give FreeRTOS/BareMetal and Flash/RAM.
override DK_RUNTIME := $(subst FreeRTOS,freertos,$(subst BareMetal,baremetal,$(DK_RUNTIME)))
override DK_MEMORY  := $(subst Flash,flash,$(subst RAM,ram,$(DK_MEMORY)))
ifeq ($(filter freertos baremetal,$(DK_RUNTIME)),)
$(error DK_RUNTIME=$(DK_RUNTIME): use freertos or baremetal)
endif
ifeq ($(filter flash ram,$(DK_MEMORY)),)
$(error DK_MEMORY=$(DK_MEMORY): use flash or ram)
endif

DK_CC   := $(DK_LLVM)/bin/powerpc-unknown-eabi-clang
DK_AR   := $(DK_LLVM)/bin/powerpc-unknown-eabi-llvm-ar
DK_CPU  := --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float
BSP     := $(DK_SHARED)/platform/MPC5744P
RT      := $(DK_SHARED)/runtime

DK_RT_SRCS := $(addprefix $(BSP)/src/,flashrchw.c intc_SW_mode_isr_vectors_MPC5744P.c \
                MPC57xx__Interrupt_Init.c mode_entry.c Vector.c) $(RT)/dk_rt_board.c
DK_RT_ASM  := $(BSP)/src/startup.S
DK_RT_INCS := $(BSP)/include $(RT) $(DK_SHARED)/drivers/include $(DK_SHARED)/xcp/c/xcp-c \
              $(DK_EWL_SRC)/EWL_C/include $(DK_EWL_SRC)/EWL_C/include/pa
DK_RT_DEFS := MPC574xP __PPC_EABI__

ifeq ($(DK_RUNTIME),freertos)
DK_RT_SRCS += $(addprefix $(DK_FREERTOS)/,tasks.c queue.c list.c portable/MemMang/heap_4.c \
                portable/GCC/MPC5744P/port.c) $(RT)/freertos/dk_rt_freertos.c
DK_RT_ASM  += $(DK_FREERTOS)/portable/GCC/MPC5744P/portasm.S
DK_RT_INCS += $(RT)/freertos $(DK_FREERTOS)/include $(DK_FREERTOS)/portable/GCC/MPC5744P
else
DK_RT_SRCS += $(RT)/dk_rt_baremetal.c
endif

ifeq ($(DK_MEMORY),flash)
DK_RT_DEFS     += START_FROM_FLASH
DK_LDSCRIPTS   := $(BSP)/ld/libs.ld $(BSP)/ld/57xx_flash.ld $(RT)/region_flash.ld $(RT)/xcp_symbols.ld
else
DK_LDSCRIPTS   := $(BSP)/ld/libs.ld $(BSP)/ld/57xx_ram.ld $(RT)/region_ram.ld $(RT)/xcp_symbols.ld
endif

DK_CFLAGS  := $(DK_CPU) -std=c99 -fsigned-char -ffunction-sections -fdata-sections \
              -nostdinc -include $(RT)/dk_ewl_fp.h -include lib_c99.prefix
# fmaxf/fminf as library calls, not efsmax/efsmin: the e200 QEMU used for SIL
# does not implement those EFPU2 instructions.
DK_CFLAGS  += -fno-builtin-fmaxf -fno-builtin-fminf
DK_EWL_LIB := $(DK_EWL_OUT)/lib
DK_LDFLAGS := $(DK_CPU) -nostartfiles -nostdlib -Wl,--gc-sections $(addprefix -T,$(DK_LDSCRIPTS))
DK_LIBS    := -Wl,--start-group $(DK_EWL_LIB)/libc99.a $(DK_EWL_LIB)/libm.a $(DK_EWL_LIB)/librt.a \
              $(shell $(DK_CC) $(DK_CPU) -print-libgcc-file-name 2>/dev/null) -Wl,--end-group

DK_VARS := DK_CC DK_RUNTIME DK_MEMORY DK_RT_SRCS DK_RT_ASM DK_RT_INCS DK_RT_DEFS DK_LDSCRIPTS DK_CFLAGS DK_LDFLAGS DK_LIBS
print:
	@$(foreach v,$(DK_VARS),echo '$(v)=$($(v))';)

ewl: $(DK_EWL_LIB)/libc99.a
$(DK_EWL_LIB)/libc99.a:
	$(MAKE) -s -f $(BSP)/make/ewl.mk EWL_SRC=$(DK_EWL_SRC) EWL_OUT=$(DK_EWL_LIB) EWL_OBJ=$(DK_EWL_OUT)/obj \
	  CC=$(DK_CC) AR=$(DK_AR) EWL_PATH= EWL_FLAGS="$(DK_CPU)" libc99.a libm.a librt.a

.PHONY: print ewl
