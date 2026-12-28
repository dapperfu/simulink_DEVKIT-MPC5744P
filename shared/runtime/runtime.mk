# Purpose: The one list of runtime sources, include paths, defines, linker
#   scripts and flags for an MPC5744P executable, per runtime and memory.
# Rationale: The shared check (../Makefile target-runtime) and the Simulink
#   build hook (dk_add_runtime.m, via `make -f runtime.mk print`) both read it,
#   so the two cannot list different files (plan decision 7).
# Usage: make -f runtime.mk print DK_RUNTIME=freertos|baremetal|trampoline DK_MEMORY=flash|ram
#        (trampoline also needs DK_TPL_GEN, the folder with goil's output and dk_tpl_app.c)
#        make -f runtime.mk ewl      (build the EWL C library once)
# Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md

# gmake 3.81 on Windows gives a wrong abspath for C:/..., so a path with a drive
# letter is taken as absolute and folders above it are found by name.
DK_SELF     := $(subst \,/,$(lastword $(MAKEFILE_LIST)))
DK_SHARED   := $(patsubst %/runtime/runtime.mk,%,$(if $(findstring :,$(DK_SELF)),$(DK_SELF),$(abspath $(DK_SELF))))
DK_ROOT     ?= $(patsubst %/,%,$(dir $(DK_SHARED)))
# The Windows toolchain has no program prefix. OS is not exported by every
# Windows shell, so uname is asked when it is unset.
ifneq ($(or $(filter Windows_NT,$(OS)),$(filter MINGW% MSYS% CYGWIN%,$(shell uname -s))),)
DK_LLVM     ?= C:/e200-toolchain
override DK_LLVM := $(subst \,/,$(DK_LLVM))
DK_TOOL     := $(DK_LLVM)/bin/
DK_EXE      := .exe
else
DK_LLVM     ?= /opt/e200-toolchain
DK_TOOL     := $(DK_LLVM)/bin/powerpc-unknown-eabi-
DK_EXE      :=
endif
DK_FREERTOS ?= $(DK_ROOT)/third_party/FreeRTOS
DK_TRAMPOLINE ?= $(DK_ROOT)/third_party/trampoline-e200
DK_EWL_SRC  ?= $(DK_ROOT)/third_party/e200_ewl2
DK_EWL_OUT  ?= $(DK_ROOT)/build/e200_ewl2
DK_RUNTIME  ?= freertos
DK_MEMORY   ?= flash

# The rtwoption popups give FreeRTOS/BareMetal and Flash/RAM.
override DK_RUNTIME := $(subst Trampoline,trampoline,$(subst FreeRTOS,freertos,$(subst BareMetal,baremetal,$(DK_RUNTIME))))
override DK_MEMORY  := $(subst Flash,flash,$(subst RAM,ram,$(DK_MEMORY)))
ifeq ($(filter freertos baremetal trampoline,$(DK_RUNTIME)),)
$(error DK_RUNTIME=$(DK_RUNTIME): use freertos, baremetal or trampoline)
endif
ifeq ($(filter flash ram,$(DK_MEMORY)),)
$(error DK_MEMORY=$(DK_MEMORY): use flash or ram)
endif

DK_CC   := $(DK_TOOL)clang$(DK_EXE)
DK_AR   := $(DK_TOOL)llvm-ar$(DK_EXE)
DK_CPU  := --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float
BSP     := $(DK_SHARED)/platform/MPC5744P
RT      := $(DK_SHARED)/runtime

DK_RT_SRCS := $(addprefix $(BSP)/src/,flashrchw.c intc_SW_mode_isr_vectors_MPC5744P.c \
                MPC57xx__Interrupt_Init.c mode_entry.c Vector.c) $(RT)/dk_rt_board.c
DK_RT_ASM  := $(BSP)/src/startup.S
DK_RT_INCS := $(BSP)/include $(RT) $(DK_SHARED)/drivers/include $(DK_SHARED)/xcp/c/xcp-c \
              $(DK_EWL_SRC)/EWL_C/include $(DK_EWL_SRC)/EWL_C/include/pa
DK_RT_DEFS := MPC574xP __PPC_EABI__
# One DAQ event per model rate: DK_RT_MAX_RATES of dk_rt.h (XCP-012-5).
DK_RT_DEFS += XCP_MAX_EVENT=6

ifeq ($(DK_RUNTIME),freertos)
DK_RT_SRCS += $(addprefix $(DK_FREERTOS)/,tasks.c queue.c list.c portable/MemMang/heap_4.c \
                portable/GCC/MPC5744P/port.c) $(RT)/freertos/dk_rt_freertos.c
DK_RT_ASM  += $(DK_FREERTOS)/portable/GCC/MPC5744P/portasm.S
DK_RT_INCS += $(RT)/freertos $(DK_FREERTOS)/include $(DK_FREERTOS)/portable/GCC/MPC5744P
else ifeq ($(DK_RUNTIME),trampoline)
# Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
ifeq ($(DK_TPL_GEN),)
$(error DK_RUNTIME=trampoline needs DK_TPL_GEN, the folder with goil's output)
endif
DK_TPL_MACH := $(DK_TRAMPOLINE)/machines/ppc
DK_RT_SRCS += $(addprefix $(DK_TRAMPOLINE)/os/,tpl_os_action.c tpl_os_alarm_kernel.c tpl_os_error.c \
                tpl_os_interrupt_kernel.c tpl_os_kernel.c tpl_os_os.c tpl_os_os_kernel.c \
                tpl_os_resource_kernel.c tpl_os_task_kernel.c tpl_os_timeobj_kernel.c) \
              $(addprefix $(DK_TRAMPOLINE)/autosar/,tpl_as_action.c tpl_as_counter_kernel.c \
                tpl_as_isr_kernel.c tpl_as_protec_hook.c tpl_as_st_kernel.c tpl_as_gt_kernel.c) \
              $(addprefix $(DK_TPL_MACH)/multicore/,tpl_machine_ppc.c tpl_init_term.c tpl_timers.c) \
              $(DK_TPL_MACH)/mpc5744p/tpl_stack_check.c $(DK_TPL_MACH)/mpc5744p/tpl_isr2_entry.c \
              $(addprefix $(DK_TPL_GEN)/,tpl_app_config.c tpl_dispatch_table.c dk_tpl_app.c) \
              $(RT)/trampoline/dk_rt_trampoline.c
DK_RT_ASM  += $(DK_TPL_GEN)/tpl_invoque.S $(addprefix $(RT)/trampoline/,tpl_ctx_switch_vle.S tpl_dispatch_vle.S \
                tpl_it_handler_vle.S tpl_it_management_vle.S tpl_os_it_vle.S tpl_tick_vle.S tpl_init_vle.S tpl_board_vectors_vle.S)
DK_RT_INCS += $(RT)/trampoline $(DK_TPL_GEN) $(DK_TRAMPOLINE)/os $(DK_TRAMPOLINE)/autosar $(DK_TRAMPOLINE)/debug \
              $(DK_TPL_MACH)/multicore $(DK_TPL_MACH)/mpc5744p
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
              $(subst \,/,$(shell $(DK_CC) $(DK_CPU) -print-libgcc-file-name)) -Wl,--end-group

DK_VARS := DK_CC DK_RUNTIME DK_MEMORY DK_RT_SRCS DK_RT_ASM DK_RT_INCS DK_RT_DEFS DK_LDSCRIPTS DK_CFLAGS DK_LDFLAGS DK_LIBS
print:
	@$(foreach v,$(DK_VARS),echo '$(v)=$($(v))';)

# NUMBER_OF_PROCESSORS is set by Windows only, where gmake 3.81 has no job server:
# without -j here MATLAB would compile the libraries one file at a time.
ewl: $(DK_EWL_LIB)/libc99.a
$(DK_EWL_LIB)/libc99.a:
	"$(MAKE)" -s $(addprefix -j,$(NUMBER_OF_PROCESSORS)) -f $(BSP)/make/ewl.mk EWL_SRC=$(DK_EWL_SRC) EWL_OUT=$(DK_EWL_LIB) EWL_OBJ=$(DK_EWL_OUT)/obj \
	  CC=$(DK_CC) AR=$(DK_AR) EWL_PATH= EWL_FLAGS="$(DK_CPU)" libc99.a libm.a librt.a

.PHONY: print ewl
