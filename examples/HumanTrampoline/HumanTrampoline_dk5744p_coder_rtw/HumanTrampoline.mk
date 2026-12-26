###########################################################################
## Makefile generated for component 'HumanTrampoline'. 
## 
## Makefile     : HumanTrampoline.mk
## Generated on : Sat Dec 26 03:14:20 2026
## Final product: $(RELATIVE_PATH_TO_ANCHOR)/HumanTrampoline.elf
## Product type : executable
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile

PRODUCT_NAME              = HumanTrampoline
MAKEFILE                  = HumanTrampoline.mk
MATLAB_ROOT               = /opt/MATLAB/R2026b
MATLAB_BIN                = /opt/MATLAB/R2026b/bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)/glnxa64
START_DIR                 = /tun/projects/simulink_DEVKIT-MPC5744P/examples/HumanTrampoline
SOLVER                    = 
SOLVER_OBJ                = 
CLASSIC_INTERFACE         = 0
TGT_FCN_LIB               = ISO_C
MODEL_HAS_DYNAMICALLY_LOADED_SFCNS = 0
RELATIVE_PATH_TO_ANCHOR   = ..
C_STANDARD_OPTS           = 
CPP_STANDARD_OPTS         = 

###########################################################################
## TOOLCHAIN SPECIFICATIONS
###########################################################################

# Toolchain Name:          DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)
# Supported Version(s):    24
# ToolchainInfo Version:   2026b
# Specification Revision:  1.0
# 

#-----------
# MACROS
#-----------

DK_LLVM      = /opt/e200-toolchain
DK_XCP_TOOLS = /usr

TOOLCHAIN_SRCS = 
TOOLCHAIN_INCS = 
TOOLCHAIN_LIBS = 

FORMAT_FOR_ECHO_SH               = ""'$1'
FORMAT_FOR_ECHO                  = $(FORMAT_FOR_ECHO_SH)
HASH                             = \#
SEMICOLON                        = ;
OPEN_PAREN                       = (
CLOSE_PAREN                      = )
ESCAPE_SPECIAL_CHARS             = $(strip $(subst $(CLOSE_PAREN),\$(CLOSE_PAREN),\
	$(subst $(OPEN_PAREN),\$(OPEN_PAREN),\
	$(subst &,\&,\
	$(subst ~,\~,\
	$(subst ?,\?,\
	$(subst *,\*,\
	$(subst },\},\
	$(subst {,\{,\
	$(subst >,\>,\
	$(subst <,\<,\
	$(subst !,\!,\
	$(subst ],\],\
	$(subst [,\[,\
	$(subst $(HASH),\$(HASH),\
	$(subst \\,\\\,\
	$(subst ',\',\
	$(subst ",\",\
	$1))))))))))))))))))

#------------------------
# BUILD TOOL COMMANDS
#------------------------

# Assembler: LLVM VLE assembler
AS = $(DK_LLVM)/bin/powerpc-unknown-eabi-clang

# C Compiler: LLVM VLE C compiler
CC = $(DK_LLVM)/bin/powerpc-unknown-eabi-clang

# Linker: LLVM VLE linker
LD = $(DK_LLVM)/bin/powerpc-unknown-eabi-clang

# Archiver: LLVM archiver
AR = $(DK_LLVM)/bin/powerpc-unknown-eabi-llvm-ar

# MEX Tool: MEX Tool
MEX_PATH = $(MATLAB_ARCH_BIN)
MEX = "$(MEX_PATH)/mex"

# XCP A2L generator: xcp-a2l
XCP_A2L = $(DK_XCP_TOOLS)/bin/xcp-a2l

# Intel HEX converter: llvm-objcopy
DK_OBJCOPY = $(DK_LLVM)/bin/powerpc-unknown-eabi-llvm-objcopy

# Download: Download
DOWNLOAD =

# Execute: Execute
EXECUTE = $(PRODUCT)

# Builder: GMAKE Utility
MAKE_PATH = %MATLAB%/bin/glnxa64
MAKE = "$(MAKE_PATH)/gmake"


#-------------------------
# Directives/Utilities
#-------------------------

ASDEBUG             = -g
AS_OUTPUT_FLAG      = -o
CDEBUG              = -g
C_OUTPUT_FLAG       = -o
LDDEBUG             = -g
OUTPUT_FLAG         = -o
ARDEBUG             =
STATICLIB_OUTPUT_FLAG =
MEX_DEBUG           = -g
RM                  = @rm -f
ECHO                = @echo
MV                  = @mv
RUN                 =

#----------------------------------------
# "Faster Builds" Build Configuration
#----------------------------------------

ARFLAGS              = rcs
ASFLAGS              = -c -g $(CFLAGS_DK_RUNTIME) $(DEFINES) $(INCLUDES)
CFLAGS               = -c -Os -g
DOWNLOAD_FLAGS       =
EXECUTE_FLAGS        =
DK_OBJCOPY_FLAGS     = -O ihex $(PRODUCT) $(basename $(PRODUCT)).hex
LDFLAGS              =
MEX_CPPFLAGS         =
MEX_CPPLDFLAGS       =
MEX_CFLAGS           =
MEX_LDFLAGS          =
MAKE_FLAGS           = -f $(MAKEFILE)
SHAREDLIB_LDFLAGS    =
XCP_A2L_FLAGS        = -q --elf $(PRODUCT) -o $(basename $(PRODUCT)).a2l



###########################################################################
## OUTPUT INFO
###########################################################################

PRODUCT = $(RELATIVE_PATH_TO_ANCHOR)/HumanTrampoline.elf
PRODUCT_TYPE = "executable"
BUILD_TYPE = "Top-Level Standalone Executable"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = -I$(START_DIR) -I$(START_DIR)/HumanTrampoline_dk5744p_coder_rtw -I$(MATLAB_ROOT)/extern/include -I$(MATLAB_ROOT)/simulink/include -I$(MATLAB_ROOT)/rtw/c/src -I$(MATLAB_ROOT)/rtw/c/src/ext_mode/common -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/blocks/c -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/drivers/include -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/drivers/target -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/include -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/e200_ewl2/EWL_C/include -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/e200_ewl2/EWL_C/include/pa -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline -I$(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/debug -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/multicore -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/mpc5744p

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_BUILD_ARGS = -DCLASSIC_INTERFACE=0 -DALLOCATIONFCN=0 -DMAT_FILE=0 -DONESTEPFCN=1 -DTERMFCN=1 -DMULTI_INSTANCE_CODE=0 -DINTEGER_CODE=0 -DMT=1
DEFINES_CUSTOM = 
DEFINES_DK_RUNTIME = -DDK_CFG_MODEL -DMPC574xP -D__PPC_EABI__ -DSTART_FROM_FLASH
DEFINES_OPTS = -DTID01EQ=0
DEFINES_STANDARD = -DMODEL=HumanTrampoline -DNUMST=3 -DNCSTATES=0 -DHAVESTDIO -DRT -DUSE_RTMODEL

DEFINES = $(DEFINES_BUILD_ARGS) $(DEFINES_CUSTOM) $(DEFINES_DK_RUNTIME) $(DEFINES_OPTS) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/HumanTrampoline.c $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/HumanTrampoline_data.c $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/rtmodel.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/blocks/c/dk_blocks.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/drivers/target/dk_hal_mpc5744p.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/dk_xcp.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c/xcp_core.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c/xcp_symbols.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/flashrchw.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/intc_SW_mode_isr_vectors_MPC5744P.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/MPC57xx__Interrupt_Init.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/mode_entry.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/Vector.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/dk_rt_board.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_action.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_alarm_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_error.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_interrupt_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_os.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_os_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_resource_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_task_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_timeobj_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_action.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_counter_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_isr_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_protec_hook.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_st_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_gt_kernel.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/multicore/tpl_machine_ppc.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/multicore/tpl_init_term.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/multicore/tpl_timers.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/mpc5744p/tpl_stack_check.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/mpc5744p/tpl_isr2_entry.c $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/tpl_app_config.c $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/tpl_dispatch_table.c $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/dk_tpl_app.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/dk_rt_trampoline.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/startup.S $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/tpl_invoque.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_ctx_switch_vle.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_dispatch_vle.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_it_handler_vle.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_it_management_vle.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_os_it_vle.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_tick_vle.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_init_vle.S /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_board_vectors_vle.S

MAIN_SRC = $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/ert_main.c

ALL_SRCS = $(SRCS) $(MAIN_SRC)

###########################################################################
## OBJECTS
###########################################################################

OBJS = HumanTrampoline.o HumanTrampoline_data.o rtmodel.o dk_blocks.o dk_hal_mpc5744p.o dk_xcp.o xcp_core.o xcp_symbols.o flashrchw.o intc_SW_mode_isr_vectors_MPC5744P.o MPC57xx__Interrupt_Init.o mode_entry.o Vector.o dk_rt_board.o tpl_os_action.o tpl_os_alarm_kernel.o tpl_os_error.o tpl_os_interrupt_kernel.o tpl_os_kernel.o tpl_os_os.o tpl_os_os_kernel.o tpl_os_resource_kernel.o tpl_os_task_kernel.o tpl_os_timeobj_kernel.o tpl_as_action.o tpl_as_counter_kernel.o tpl_as_isr_kernel.o tpl_as_protec_hook.o tpl_as_st_kernel.o tpl_as_gt_kernel.o tpl_machine_ppc.o tpl_init_term.o tpl_timers.o tpl_stack_check.o tpl_isr2_entry.o tpl_app_config.o tpl_dispatch_table.o dk_tpl_app.o dk_rt_trampoline.o startup.o tpl_invoque.o tpl_ctx_switch_vle.o tpl_dispatch_vle.o tpl_it_handler_vle.o tpl_it_management_vle.o tpl_os_it_vle.o tpl_tick_vle.o tpl_init_vle.o tpl_board_vectors_vle.o

MAIN_OBJ = ert_main.o

ALL_OBJS = $(OBJS) $(MAIN_OBJ)

###########################################################################
## PREBUILT OBJECT FILES
###########################################################################

PREBUILT_OBJS = 

###########################################################################
## LIBRARIES
###########################################################################

LIBS = 

###########################################################################
## SYSTEM LIBRARIES
###########################################################################

SYSTEM_LIBS = 

###########################################################################
## ADDITIONAL TOOLCHAIN FLAGS
###########################################################################

#---------------
# C Compiler
#---------------

CFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -std=c99 -fsigned-char -ffunction-sections -fdata-sections -nostdinc -include /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/dk_ewl_fp.h -include lib_c99.prefix -fno-builtin-fmaxf -fno-builtin-fminf
CFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CFLAGS += $(CFLAGS_DK_RUNTIME) $(CFLAGS_BASIC)

#-----------
# Linker
#-----------

LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/libs.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/57xx_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/region_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/xcp_symbols.ld -Wl,--start-group /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libc99.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libm.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/librt.a /opt/e200-toolchain/lib/llvm/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

LDFLAGS += $(LDFLAGS_DK_RUNTIME)

#--------------------------
# Shared Library Linker
#--------------------------

SHAREDLIB_LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/libs.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/57xx_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/region_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/xcp_symbols.ld -Wl,--start-group /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libc99.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libm.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/librt.a /opt/e200-toolchain/lib/llvm/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

SHAREDLIB_LDFLAGS += $(SHAREDLIB_LDFLAGS_DK_RUNTIME)

###########################################################################
## INLINED COMMANDS
###########################################################################

###########################################################################
## PHONY TARGETS
###########################################################################

.PHONY : all build buildobj clean info prebuild postbuild download execute


all : build postbuild
	@echo $(call FORMAT_FOR_ECHO,### Successfully generated all binary outputs.)


build : prebuild $(PRODUCT)


buildobj : prebuild $(OBJS) $(PREBUILT_OBJS)
	@echo $(call FORMAT_FOR_ECHO,### Successfully generated all binary outputs.)


prebuild : 


postbuild : $(PRODUCT)
	@echo $(call FORMAT_FOR_ECHO,### Invoking postbuild tool xcp-a2l ...)
	$(XCP_A2L) $(XCP_A2L_FLAGS)
	@echo $(call FORMAT_FOR_ECHO,### Done invoking postbuild tool.)
	@echo $(call FORMAT_FOR_ECHO,### Invoking postbuild tool llvm-objcopy ...)
	$(DK_OBJCOPY) $(DK_OBJCOPY_FLAGS)
	@echo $(call FORMAT_FOR_ECHO,### Done invoking postbuild tool.)


download : postbuild


execute : download
	@echo $(call FORMAT_FOR_ECHO,### Invoking postbuild tool Execute ...)
	$(EXECUTE) $(EXECUTE_FLAGS)
	@echo $(call FORMAT_FOR_ECHO,### Done invoking postbuild tool.)


###########################################################################
## FINAL TARGET
###########################################################################

#-------------------------------------------
# Create a standalone executable            
#-------------------------------------------

$(PRODUCT) : $(OBJS) $(PREBUILT_OBJS) $(MAIN_OBJ)
	@echo $(call FORMAT_FOR_ECHO,### Creating standalone executable "$(PRODUCT)" ...)
	$(LD) $(LDFLAGS) -o $(PRODUCT) $(OBJS) $(MAIN_OBJ) $(SYSTEM_LIBS) $(TOOLCHAIN_LIBS)
	@echo $(call FORMAT_FOR_ECHO,### Created: "$(PRODUCT)")


###########################################################################
## INTERMEDIATE TARGETS
###########################################################################

#---------------------
# SOURCE-TO-OBJECT
#---------------------

%.o : %.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : %.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : $(RELATIVE_PATH_TO_ANCHOR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(RELATIVE_PATH_TO_ANCHOR)/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/blocks/c/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/blocks/c/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/drivers/target/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/drivers/target/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/sfun/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/sfun/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : $(MATLAB_ROOT)/rtw/c/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(MATLAB_ROOT)/rtw/c/src/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : $(MATLAB_ROOT)/simulink/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(MATLAB_ROOT)/simulink/src/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


HumanTrampoline.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/HumanTrampoline.c
	$(CC) $(CFLAGS) -o "$@" "$<"


HumanTrampoline_data.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/HumanTrampoline_data.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ert_main.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/ert_main.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtmodel.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/rtmodel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_blocks.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/blocks/c/dk_blocks.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_hal_mpc5744p.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/drivers/target/dk_hal_mpc5744p.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_xcp.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/dk_xcp.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xcp_core.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c/xcp_core.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xcp_symbols.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c/xcp_symbols.c
	$(CC) $(CFLAGS) -o "$@" "$<"


flashrchw.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/flashrchw.c
	$(CC) $(CFLAGS) -o "$@" "$<"


intc_SW_mode_isr_vectors_MPC5744P.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/intc_SW_mode_isr_vectors_MPC5744P.c
	$(CC) $(CFLAGS) -o "$@" "$<"


MPC57xx__Interrupt_Init.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/MPC57xx__Interrupt_Init.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mode_entry.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/mode_entry.c
	$(CC) $(CFLAGS) -o "$@" "$<"


Vector.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/Vector.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_rt_board.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/dk_rt_board.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_action.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_action.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_alarm_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_alarm_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_error.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_error.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_interrupt_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_interrupt_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_os.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_os.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_os_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_os_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_resource_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_resource_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_task_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_task_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_os_timeobj_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/os/tpl_os_timeobj_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_as_action.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_action.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_as_counter_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_counter_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_as_isr_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_isr_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_as_protec_hook.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_protec_hook.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_as_st_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_st_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_as_gt_kernel.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/autosar/tpl_as_gt_kernel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_machine_ppc.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/multicore/tpl_machine_ppc.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_init_term.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/multicore/tpl_init_term.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_timers.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/multicore/tpl_timers.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_stack_check.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/mpc5744p/tpl_stack_check.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_isr2_entry.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/trampoline-e200/machines/ppc/mpc5744p/tpl_isr2_entry.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_app_config.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/tpl_app_config.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tpl_dispatch_table.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/tpl_dispatch_table.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_tpl_app.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/dk_tpl_app.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_rt_trampoline.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/dk_rt_trampoline.c
	$(CC) $(CFLAGS) -o "$@" "$<"


startup.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/platform/MPC5744P/src/startup.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_invoque.o : $(START_DIR)/HumanTrampoline_dk5744p_coder_rtw/trampoline/tpl_invoque.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_ctx_switch_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_ctx_switch_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_dispatch_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_dispatch_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_it_handler_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_it_handler_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_it_management_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_it_management_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_os_it_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_os_it_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_tick_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_tick_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_init_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_init_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


tpl_board_vectors_vle.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_tlc/shared/runtime/trampoline/tpl_board_vectors_vle.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


###########################################################################
## DEPENDENCIES
###########################################################################

$(ALL_OBJS) : rtw_proj.tmw $(MAKEFILE)


###########################################################################
## MISCELLANEOUS TARGETS
###########################################################################

info : 
	@echo $(call FORMAT_FOR_ECHO,### PRODUCT = $(PRODUCT))
	@echo $(call FORMAT_FOR_ECHO,### PRODUCT_TYPE = $(PRODUCT_TYPE))
	@echo $(call FORMAT_FOR_ECHO,### BUILD_TYPE = $(BUILD_TYPE))
	@echo $(call FORMAT_FOR_ECHO,### INCLUDES = $(INCLUDES))
	@echo $(call FORMAT_FOR_ECHO,### DEFINES = $(DEFINES))
	@echo $(call FORMAT_FOR_ECHO,### ALL_SRCS = $(ALL_SRCS))
	@echo $(call FORMAT_FOR_ECHO,### ALL_OBJS = $(ALL_OBJS))
	@echo $(call FORMAT_FOR_ECHO,### LIBS = $(LIBS))
	@echo $(call FORMAT_FOR_ECHO,### MODELREF_LIBS = $(MODELREF_LIBS))
	@echo $(call FORMAT_FOR_ECHO,### SYSTEM_LIBS = $(SYSTEM_LIBS))
	@echo $(call FORMAT_FOR_ECHO,### TOOLCHAIN_LIBS = $(TOOLCHAIN_LIBS))
	@echo $(call FORMAT_FOR_ECHO,### ASFLAGS = $(ASFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### CFLAGS = $(CFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### LDFLAGS = $(LDFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### SHAREDLIB_LDFLAGS = $(SHAREDLIB_LDFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### ARFLAGS = $(ARFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### MEX_CFLAGS = $(MEX_CFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### MEX_CPPFLAGS = $(MEX_CPPFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### MEX_LDFLAGS = $(MEX_LDFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### MEX_CPPLDFLAGS = $(MEX_CPPLDFLAGS))
	@echo $(call FORMAT_FOR_ECHO,### XCP_A2L_FLAGS = $(XCP_A2L_FLAGS))
	@echo $(call FORMAT_FOR_ECHO,### DK_OBJCOPY_FLAGS = $(DK_OBJCOPY_FLAGS))
	@echo $(call FORMAT_FOR_ECHO,### DOWNLOAD_FLAGS = $(DOWNLOAD_FLAGS))
	@echo $(call FORMAT_FOR_ECHO,### EXECUTE_FLAGS = $(EXECUTE_FLAGS))
	@echo $(call FORMAT_FOR_ECHO,### MAKE_FLAGS = $(MAKE_FLAGS))


clean : 
	$(ECHO) "### Deleting all derived files ..."
	$(RM) $(PRODUCT)
	$(RM) $(ALL_OBJS)
	$(ECHO) "### Deleted all derived files."


