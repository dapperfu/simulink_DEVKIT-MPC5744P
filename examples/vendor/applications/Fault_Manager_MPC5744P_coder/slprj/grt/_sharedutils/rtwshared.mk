###########################################################################
## Makefile generated for component 'rtwshared'. 
## 
## Makefile     : rtwshared.mk
## Generated on : Thu Dec 24 17:03:09 2026
## Final product: ./rtwshared.a
## Product type : static library
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile
# MODELLIB                Static library target

PRODUCT_NAME              = rtwshared
MAKEFILE                  = rtwshared.mk
MATLAB_ROOT               = /opt/MATLAB/R2026b
MATLAB_BIN                = /opt/MATLAB/R2026b/bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)/glnxa64
START_DIR                 = /projects/simulink_DEVKIT-MPC5744P-2/examples/vendor/applications/Fault_Manager_MPC5744P_coder
SOLVER                    = 
SOLVER_OBJ                = 
CLASSIC_INTERFACE         = 0
TGT_FCN_LIB               = ISO_C
MODEL_HAS_DYNAMICALLY_LOADED_SFCNS = 
RELATIVE_PATH_TO_ANCHOR   = ../../..
C_STANDARD_OPTS           = 
CPP_STANDARD_OPTS         = 
MODELLIB                  = rtwshared.a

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
DK_XCP_TOOLS = /opt/xcp-tools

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

PRODUCT = ./rtwshared.a
PRODUCT_TYPE = "static library"
BUILD_TYPE = "Model Reference Library"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = -I$(START_DIR) -I$(START_DIR)/slprj/grt/_sharedutils -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_coder/shared/drivers/include -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_coder/shared/blocks/c -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_coder/src -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_coder/shared/drivers/target -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_coder/shared/xcp/c -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_coder/shared/xcp/c/xcp-c -I$(MATLAB_ROOT)/extern/include -I$(MATLAB_ROOT)/simulink/include -I$(MATLAB_ROOT)/rtw/c/src -I$(MATLAB_ROOT)/rtw/c/src/ext_mode/common -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/platform/MPC5744P/include -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/runtime -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/drivers/include -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/xcp/c/xcp-c -I/projects/simulink_DEVKIT-MPC5744P-2/third_party/e200_ewl2/EWL_C/include -I/projects/simulink_DEVKIT-MPC5744P-2/third_party/e200_ewl2/EWL_C/include/pa -I/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/runtime/freertos -I/projects/simulink_DEVKIT-MPC5744P-2/third_party/FreeRTOS/include -I/projects/simulink_DEVKIT-MPC5744P-2/third_party/FreeRTOS/portable/GCC/MPC5744P

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_ = -DDK_DRIVER_IMPL_TARGET
DEFINES_BUILD_ARGS = -DINTEGER_CODE=0
DEFINES_CUSTOM = 
DEFINES_DK_RUNTIME = -DDK_CFG_MODEL -DMPC574xP -D__PPC_EABI__ -DSTART_FROM_FLASH
DEFINES_STANDARD = -DNRT -DUSE_RTMODEL

DEFINES = $(DEFINES_) $(DEFINES_BUILD_ARGS) $(DEFINES_CUSTOM) $(DEFINES_DK_RUNTIME) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = $(START_DIR)/slprj/grt/_sharedutils/dtc_Sm95JTSs.c $(START_DIR)/slprj/grt/_sharedutils/num_8LT3ce43.c

ALL_SRCS = $(SRCS)

###########################################################################
## OBJECTS
###########################################################################

OBJS = dtc_Sm95JTSs.o num_8LT3ce43.o

ALL_OBJS = $(OBJS)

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

CFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -std=c99 -fsigned-char -ffunction-sections -fdata-sections -nostdinc -include /projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/runtime/dk_ewl_fp.h -include lib_c99.prefix -fno-builtin-fmaxf -fno-builtin-fminf
CFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CFLAGS += $(CFLAGS_DK_RUNTIME) $(CFLAGS_BASIC)

#-----------
# Linker
#-----------

LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/libs.ld -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/57xx_flash.ld -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/runtime/region_flash.ld -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/runtime/xcp_symbols.ld -Wl,--start-group /projects/simulink_DEVKIT-MPC5744P-2/build/e200_ewl2/lib/libc99.a /projects/simulink_DEVKIT-MPC5744P-2/build/e200_ewl2/lib/libm.a /projects/simulink_DEVKIT-MPC5744P-2/build/e200_ewl2/lib/librt.a /opt/e200-toolchain/lib/llvm/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

LDFLAGS += $(LDFLAGS_DK_RUNTIME)

#--------------------------
# Shared Library Linker
#--------------------------

SHAREDLIB_LDFLAGS_DK_RUNTIME = --target=powerpc-unknown-eabi -mcpu=e200z4251n3 -mbig-endian -mvle -mregnames -mhard-float -nostartfiles -nostdlib -Wl,--gc-sections -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/libs.ld -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/platform/MPC5744P/ld/57xx_flash.ld -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/runtime/region_flash.ld -T/projects/simulink_DEVKIT-MPC5744P-2/devkit_MPC5744P_tlc/shared/runtime/xcp_symbols.ld -Wl,--start-group /projects/simulink_DEVKIT-MPC5744P-2/build/e200_ewl2/lib/libc99.a /projects/simulink_DEVKIT-MPC5744P-2/build/e200_ewl2/lib/libm.a /projects/simulink_DEVKIT-MPC5744P-2/build/e200_ewl2/lib/librt.a /opt/e200-toolchain/lib/llvm/bin/../lib/clang-runtimes/e200z4251n3/lib/libclang_rt.builtins.a -Wl,--end-group

SHAREDLIB_LDFLAGS += $(SHAREDLIB_LDFLAGS_DK_RUNTIME)

###########################################################################
## INLINED COMMANDS
###########################################################################

###########################################################################
## PHONY TARGETS
###########################################################################

.PHONY : all build clean info prebuild postbuild download execute


all : build postbuild
	@echo $(call FORMAT_FOR_ECHO,### Successfully generated all binary outputs.)


build : prebuild $(PRODUCT)


prebuild : 


postbuild : $(PRODUCT)


download : postbuild


execute : download


###########################################################################
## FINAL TARGET
###########################################################################

#---------------------------------
# Create a static library         
#---------------------------------

$(PRODUCT) : $(OBJS) $(PREBUILT_OBJS)
	@echo $(call FORMAT_FOR_ECHO,### Creating static library "$(PRODUCT)" ...)
	$(AR) $(ARFLAGS)  $(PRODUCT) $(OBJS)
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


dtc_Sm95JTSs.o : $(START_DIR)/slprj/grt/_sharedutils/dtc_Sm95JTSs.c
	$(CC) $(CFLAGS) -o "$@" "$<"


num_8LT3ce43.o : $(START_DIR)/slprj/grt/_sharedutils/num_8LT3ce43.c
	$(CC) $(CFLAGS) -o "$@" "$<"


###########################################################################
## DEPENDENCIES
###########################################################################

$(ALL_OBJS) : rtw_proj.tmw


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


