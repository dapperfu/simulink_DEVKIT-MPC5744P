###########################################################################
## Makefile generated for component 'HelloWorld2_coder'. 
## 
## Makefile     : HelloWorld2_coder.mk
## Generated on : Sun Dec 27 22:12:25 2026
## Final product: $(RELATIVE_PATH_TO_ANCHOR)/HelloWorld2_coder.elf
## Product type : executable
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile

PRODUCT_NAME              = HelloWorld2_coder
MAKEFILE                  = HelloWorld2_coder.mk
MATLAB_ROOT               = C:/PROGRA~1/MATLAB/R2026b
MATLAB_BIN                = C:/PROGRA~1/MATLAB/R2026b/bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)/win64
START_DIR                 = C:/projects/simulink_DEVKIT-MPC5744P/examples/HelloWorld2_coder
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

DK_LLVM      = C:/e200-toolchain
DK_XCP_TOOLS = C:/e200-toolchain

TOOLCHAIN_SRCS = 
TOOLCHAIN_INCS = 
TOOLCHAIN_LIBS = 

FORMAT_FOR_ECHO_CMD              = $(strip $(subst >,^>,\
	$(subst <,^<,\
	$(subst |,^|,\
	$(subst &,^&,\
	$(subst ",^",\
	$(subst ^,^^,\
	$1)))))))
FORMAT_FOR_ECHO_SH               = ""'$1'
SHELL_IS_CMD_EXE                := $(if $(findstring "$$SHELL",$(shell echo "$$SHELL")),1,)
FORMAT_FOR_ECHO                  = $(if $(SHELL_IS_CMD_EXE),$(FORMAT_FOR_ECHO_CMD),$(FORMAT_FOR_ECHO_SH))
HASH                             = \#
SEMICOLON                        = ;
UNESCAPE_SEMICOLONS              = $(subst \;,;,$1)
ADD_QUOTES                       = $(foreach aPath,$1,"$(aPath)")

#------------------------
# BUILD TOOL COMMANDS
#------------------------

# Assembler: LLVM VLE assembler
AS = $(DK_LLVM)/bin/clang.exe

# C Compiler: LLVM VLE C compiler
CC = $(DK_LLVM)/bin/clang.exe

# Linker: LLVM VLE linker
LD = $(DK_LLVM)/bin/clang.exe

# Archiver: LLVM archiver
AR = $(DK_LLVM)/bin/llvm-ar.exe

# MEX Tool: MEX Tool
MEX_PATH = $(MATLAB_ARCH_BIN)
MEX = "$(MEX_PATH)/mex"

# XCP A2L generator: xcp-a2l
XCP_A2L = $(DK_XCP_TOOLS)/bin/xcp-a2l.exe

# Intel HEX converter: llvm-objcopy
DK_OBJCOPY = $(DK_LLVM)/bin/llvm-objcopy.exe

# Download: Download
DOWNLOAD =

# Execute: Execute
EXECUTE = $(PRODUCT)

# Builder: GMAKE Utility
MAKE_PATH = %MATLAB%/bin/win64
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
RM                  = @del /F
ECHO                = @echo
MV                  = @move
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

PRODUCT = $(RELATIVE_PATH_TO_ANCHOR)/HelloWorld2_coder.elf
PRODUCT_TYPE = "executable"
BUILD_TYPE = "Top-Level Standalone Executable"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = -I$(START_DIR) -IC:/projects/simulink_DEVKIT-MPC5744P/shared/drivers/include -IC:/projects/simulink_DEVKIT-MPC5744P/shared/blocks/c -IC:/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/src -IC:/projects/simulink_DEVKIT-MPC5744P/shared/drivers/target -IC:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c -IC:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c/xcp-c -I$(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw -I$(MATLAB_ROOT)/extern/include -I$(MATLAB_ROOT)/simulink/include -I$(MATLAB_ROOT)/rtw/c/src -I$(MATLAB_ROOT)/rtw/c/src/ext_mode/common -IC:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/include -IC:/projects/simulink_DEVKIT-MPC5744P/shared/runtime -IC:/projects/simulink_DEVKIT-MPC5744P/third_party/e200_ewl2/EWL_C/include -IC:/projects/simulink_DEVKIT-MPC5744P/third_party/e200_ewl2/EWL_C/include/pa -IC:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/freertos -IC:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/include -IC:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_ = -DDK_DRIVER_IMPL_TARGET
DEFINES_BUILD_ARGS = -DCLASSIC_INTERFACE=0 -DALLOCATIONFCN=0 -DMAT_FILE=0 -DONESTEPFCN=1 -DTERMFCN=1 -DMULTI_INSTANCE_CODE=0 -DINTEGER_CODE=0 -DMT=1
DEFINES_CUSTOM = 
DEFINES_DK_RUNTIME = -DDK_CFG_MODEL -DMPC574xP -D__PPC_EABI__ -DSTART_FROM_FLASH
DEFINES_OPTS = -DTID01EQ=0
DEFINES_STANDARD = -DMODEL=HelloWorld2_coder -DNUMST=2 -DNCSTATES=0 -DHAVESTDIO -DRT -DUSE_RTMODEL

DEFINES = $(DEFINES_) $(DEFINES_BUILD_ARGS) $(DEFINES_CUSTOM) $(DEFINES_DK_RUNTIME) $(DEFINES_OPTS) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = C:/projects/simulink_DEVKIT-MPC5744P/shared/blocks/c/dk_blocks.c C:/projects/simulink_DEVKIT-MPC5744P/shared/blocks/c/dk_blocks_planned.c C:/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/src/dk_coder_release.c C:/projects/simulink_DEVKIT-MPC5744P/shared/drivers/target/dk_hal_mpc5744p.c C:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c/dk_xcp.c C:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c/xcp-c/xcp_core.c C:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c/xcp-c/xcp_symbols.c $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/HelloWorld2_coder.c $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/HelloWorld2_coder_data.c $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/rtmodel.c $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/dk_xcp_transport_cfg.c C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/flashrchw.c C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/intc_SW_mode_isr_vectors_MPC5744P.c C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/MPC57xx__Interrupt_Init.c C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/mode_entry.c C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/Vector.c C:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/dk_rt_board.c C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/tasks.c C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/queue.c C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/list.c C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/MemMang/heap_4.c C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/port.c C:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/freertos/dk_rt_freertos.c C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/startup.S C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/portasm.S

MAIN_SRC = $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/ert_main.c

ALL_SRCS = $(SRCS) $(MAIN_SRC)

###########################################################################
## OBJECTS
###########################################################################

OBJS = dk_blocks.o dk_blocks_planned.o dk_coder_release.o dk_hal_mpc5744p.o dk_xcp.o xcp_core.o xcp_symbols.o HelloWorld2_coder.o HelloWorld2_coder_data.o rtmodel.o dk_xcp_transport_cfg.o flashrchw.o intc_SW_mode_isr_vectors_MPC5744P.o MPC57xx__Interrupt_Init.o mode_entry.o Vector.o dk_rt_board.o tasks.o queue.o list.o heap_4.o port.o dk_rt_freertos.o startup.o portasm.o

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

CFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -std=c99 -fsigned-char -ffunction-sections -fdata-sections -nostdinc -include C:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/dk_ewl_fp.h -include lib_c99.prefix -fno-builtin-fmaxf -fno-builtin-fminf
CFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CFLAGS += $(CFLAGS_DK_RUNTIME) $(CFLAGS_BASIC)

#-----------
# Linker
#-----------

LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -TC:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/ld/libs.ld -TC:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/ld/57xx_flash.ld -TC:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/region_flash.ld -TC:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/xcp_symbols.ld -Wl,--start-group C:/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libc99.a C:/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libm.a C:/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/librt.a C:/e200-toolchain/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

LDFLAGS += $(LDFLAGS_DK_RUNTIME)

#--------------------------
# Shared Library Linker
#--------------------------

SHAREDLIB_LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -TC:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/ld/libs.ld -TC:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/ld/57xx_flash.ld -TC:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/region_flash.ld -TC:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/xcp_symbols.ld -Wl,--start-group C:/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libc99.a C:/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/libm.a C:/projects/simulink_DEVKIT-MPC5744P/build/e200_ewl2/lib/librt.a C:/e200-toolchain/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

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


%.o : $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.o : $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/%.S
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


dk_blocks.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/blocks/c/dk_blocks.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_blocks_planned.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/blocks/c/dk_blocks_planned.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_coder_release.o : C:/projects/simulink_DEVKIT-MPC5744P/devkit_MPC5744P_coder/src/dk_coder_release.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_hal_mpc5744p.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/drivers/target/dk_hal_mpc5744p.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_xcp.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c/dk_xcp.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xcp_core.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c/xcp-c/xcp_core.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xcp_symbols.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/xcp/c/xcp-c/xcp_symbols.c
	$(CC) $(CFLAGS) -o "$@" "$<"


HelloWorld2_coder.o : $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/HelloWorld2_coder.c
	$(CC) $(CFLAGS) -o "$@" "$<"


HelloWorld2_coder_data.o : $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/HelloWorld2_coder_data.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ert_main.o : $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/ert_main.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtmodel.o : $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/rtmodel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_xcp_transport_cfg.o : $(START_DIR)/HelloWorld2_coder_dk5744p_coder_rtw/dk_xcp_transport_cfg.c
	$(CC) $(CFLAGS) -o "$@" "$<"


flashrchw.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/flashrchw.c
	$(CC) $(CFLAGS) -o "$@" "$<"


intc_SW_mode_isr_vectors_MPC5744P.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/intc_SW_mode_isr_vectors_MPC5744P.c
	$(CC) $(CFLAGS) -o "$@" "$<"


MPC57xx__Interrupt_Init.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/MPC57xx__Interrupt_Init.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mode_entry.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/mode_entry.c
	$(CC) $(CFLAGS) -o "$@" "$<"


Vector.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/Vector.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_rt_board.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/dk_rt_board.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tasks.o : C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/tasks.c
	$(CC) $(CFLAGS) -o "$@" "$<"


queue.o : C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/queue.c
	$(CC) $(CFLAGS) -o "$@" "$<"


list.o : C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/list.c
	$(CC) $(CFLAGS) -o "$@" "$<"


heap_4.o : C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/MemMang/heap_4.c
	$(CC) $(CFLAGS) -o "$@" "$<"


port.o : C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/port.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dk_rt_freertos.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/runtime/freertos/dk_rt_freertos.c
	$(CC) $(CFLAGS) -o "$@" "$<"


startup.o : C:/projects/simulink_DEVKIT-MPC5744P/shared/platform/MPC5744P/src/startup.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


portasm.o : C:/projects/simulink_DEVKIT-MPC5744P/third_party/FreeRTOS/portable/GCC/MPC5744P/portasm.S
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
	$(RM) $(subst /,\,$(PRODUCT))
	$(RM) $(subst /,\,$(ALL_OBJS))
	$(ECHO) "### Deleted all derived files."


