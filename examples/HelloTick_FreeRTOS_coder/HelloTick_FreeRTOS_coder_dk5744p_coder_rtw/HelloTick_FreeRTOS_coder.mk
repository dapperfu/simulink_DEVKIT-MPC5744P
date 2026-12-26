###########################################################################
## Makefile generated for component 'HelloTick_FreeRTOS_coder'. 
## 
## Makefile     : HelloTick_FreeRTOS_coder.mk
## Generated on : Sat Dec 26 01:52:06 2026
## Final product: $(RELATIVE_PATH_TO_ANCHOR)/HelloTick_FreeRTOS_coder.elf
## Product type : executable
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile

PRODUCT_NAME              = HelloTick_FreeRTOS_coder
MAKEFILE                  = HelloTick_FreeRTOS_coder.mk
MATLAB_ROOT               = /opt/MATLAB/R2026b
MATLAB_BIN                = /opt/MATLAB/R2026b/bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)/glnxa64
START_DIR                 = /tun/projects/simulink_DEVKIT-MPC5744P/examples/HelloTick_FreeRTOS_coder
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
DK_XCP_TOOLS = /opt/e200-tooling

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

PRODUCT = $(RELATIVE_PATH_TO_ANCHOR)/HelloTick_FreeRTOS_coder.elf
PRODUCT_TYPE = "executable"
BUILD_TYPE = "Top-Level Standalone Executable"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = -I$(START_DIR) -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/drivers/include -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/blocks/c -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/src -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/drivers/target -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c/xcp-c -I$(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw -I$(MATLAB_ROOT)/extern/include -I$(MATLAB_ROOT)/simulink/include -I$(MATLAB_ROOT)/rtw/c/src -I$(MATLAB_ROOT)/rtw/c/src/ext_mode/common -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/include -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/e200_ewl2/EWL_C/include -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/e200_ewl2/EWL_C/include/pa -I/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/freertos -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/include -I/tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_ = -DDK_DRIVER_IMPL_TARGET
DEFINES_BUILD_ARGS = -DCLASSIC_INTERFACE=0 -DALLOCATIONFCN=0 -DMAT_FILE=0 -DONESTEPFCN=1 -DTERMFCN=1 -DMULTI_INSTANCE_CODE=0 -DINTEGER_CODE=0 -DMT=1
DEFINES_CUSTOM = 
DEFINES_DK_RUNTIME = -DDK_CFG_MODEL -DMPC574xP -D__PPC_EABI__ -DSTART_FROM_FLASH -DDK_RT_TICK_HZ=20000U
DEFINES_OPTS = -DTID01EQ=0
DEFINES_STANDARD = -DMODEL=HelloTick_FreeRTOS_coder -DNUMST=4 -DNCSTATES=0 -DHAVESTDIO -DRT -DUSE_RTMODEL

DEFINES = $(DEFINES_) $(DEFINES_BUILD_ARGS) $(DEFINES_CUSTOM) $(DEFINES_DK_RUNTIME) $(DEFINES_OPTS) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/blocks/c/dk_blocks.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/blocks/c/dk_blocks_planned.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/src/dk_coder_release.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/drivers/target/dk_hal_mpc5744p.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c/dk_xcp.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c/xcp-c/xcp_core.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c/xcp-c/xcp_symbols.c $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/HelloTick_FreeRTOS_coder.c $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/HelloTick_FreeRTOS_coder_data.c $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/rt_nonfinite.c $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/rtmodel.c $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/dk_xcp_transport_cfg.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/flashrchw.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/intc_SW_mode_isr_vectors_MPC5744P.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/MPC57xx__Interrupt_Init.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/mode_entry.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/Vector.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/dk_rt_board.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/tasks.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/queue.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/list.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/MemMang/heap_4.c /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/port.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/freertos/dk_rt_freertos.c /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/startup.S /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/portasm.S

MAIN_SRC = $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/ert_main.c

ALL_SRCS = $(SRCS) $(MAIN_SRC)

###########################################################################
## OBJECTS
###########################################################################

OBJS = dk_blocks.o dk_blocks_planned.o dk_coder_release.o dk_hal_mpc5744p.o dk_xcp.o xcp_core.o xcp_symbols.o HelloTick_FreeRTOS_coder.o HelloTick_FreeRTOS_coder_data.o rt_nonfinite.o rtmodel.o dk_xcp_transport_cfg.o flashrchw.o intc_SW_mode_isr_vectors_MPC5744P.o MPC57xx__Interrupt_Init.o mode_entry.o Vector.o dk_rt_board.o tasks.o queue.o list.o heap_4.o port.o dk_rt_freertos.o startup.o portasm.o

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

CFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -std=c99 -fsigned-char -ffunction-sections -fdata-sections -nostdinc -include /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/dk_ewl_fp.h -include lib_c99.prefix -fno-builtin-fmaxf -fno-builtin-fminf
CFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CFLAGS += $(CFLAGS_DK_RUNTIME) $(CFLAGS_BASIC)

#-----------
# Linker
#-----------

LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/ld/libs.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/ld/57xx_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/region_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/xcp_symbols.ld -Wl,--start-group /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libc99.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libm.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/librt.a /opt/e200-toolchain/lib/llvm/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

LDFLAGS += $(LDFLAGS_DK_RUNTIME)

#--------------------------
# Shared Library Linker
#--------------------------

SHAREDLIB_LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/ld/libs.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/ld/57xx_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/region_flash.ld -T/tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/xcp_symbols.ld -Wl,--start-group /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libc99.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libm.a /tun/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/librt.a /opt/e200-toolchain/lib/llvm/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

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


%.o : $(START_DIR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/%.S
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


dk_blocks.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/blocks/c/dk_blocks.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_blocks_planned.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/blocks/c/dk_blocks_planned.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_coder_release.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/src/dk_coder_release.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_hal_mpc5744p.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/drivers/target/dk_hal_mpc5744p.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_xcp.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c/dk_xcp.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xcp_core.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c/xcp-c/xcp_core.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xcp_symbols.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/xcp/c/xcp-c/xcp_symbols.c
	$(CC) $(CFLAGS) -o "$@" "$<"


HelloTick_FreeRTOS_coder.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/HelloTick_FreeRTOS_coder.c
	$(CC) $(CFLAGS) -o "$@" "$<"


HelloTick_FreeRTOS_coder_data.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/HelloTick_FreeRTOS_coder_data.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ert_main.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/ert_main.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rt_nonfinite.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/rt_nonfinite.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtmodel.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/rtmodel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_xcp_transport_cfg.o : $(START_DIR)/HelloTick_FreeRTOS_coder_dk5744p_coder_rtw/dk_xcp_transport_cfg.c
	$(CC) $(CFLAGS) -o "$@" "$<"


flashrchw.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/flashrchw.c
	$(CC) $(CFLAGS) -o "$@" "$<"


intc_SW_mode_isr_vectors_MPC5744P.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/intc_SW_mode_isr_vectors_MPC5744P.c
	$(CC) $(CFLAGS) -o "$@" "$<"


MPC57xx__Interrupt_Init.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/MPC57xx__Interrupt_Init.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mode_entry.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/mode_entry.c
	$(CC) $(CFLAGS) -o "$@" "$<"


Vector.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/Vector.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_rt_board.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/dk_rt_board.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tasks.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/tasks.c
	$(CC) $(CFLAGS) -o "$@" "$<"


queue.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/queue.c
	$(CC) $(CFLAGS) -o "$@" "$<"


list.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/list.c
	$(CC) $(CFLAGS) -o "$@" "$<"


heap_4.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/MemMang/heap_4.c
	$(CC) $(CFLAGS) -o "$@" "$<"


port.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/port.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_rt_freertos.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/runtime/freertos/dk_rt_freertos.c
	$(CC) $(CFLAGS) -o "$@" "$<"


startup.o : /tun/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/shared/platform/MPC5744P/src/startup.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


portasm.o : /tun/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/portasm.S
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


