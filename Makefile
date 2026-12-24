# Purpose: Build every example headless with matlab -batch: regenerate the
#   models from their scripts, generate code into <model>_*_rtw, and compile
#   the e200 ELF and A2L, and write the XCP setup files (dkXcpSetup).
# Rationale: One entry point for CI and the command line; no MATLAB desktop.
# Assumptions: MATLAB R2026b with Simulink Coder, the LLVM VLE toolchain at
#   DK_LLVM (/opt/e200-toolchain) and the XCP tools at DK_XCP_TOOLS
#   (default: xcp-a2l on the PATH, from the xcp-tools package in /opt/xcp-tools).
#
#   make              generate code and build all examples
#   make third_party  build the third_party libraries (EWL libc99/libm/librt)
#   make models       regenerate the example .slx files from their scripts
#   make <model>      generate code and build one example
#   make test         run the HelloWorld2 harness
#   make clean        remove untracked build output from the examples

MATLAB       ?= /opt/MATLAB/R2026b/bin/matlab
MATLAB_FLAGS ?= -nodisplay -nosplash -batch
ROOT         := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))

# model name -> example folder and the script that regenerates its .slx
EXAMPLES := HelloWorld_tlc HelloWorld_coder HelloWorld2_coder
DIR_HelloWorld_tlc      := examples/HelloWorld_tlc
DIR_HelloWorld_coder    := examples/HelloWorld_coder
DIR_HelloWorld2_coder   := examples/HelloWorld2_coder
GEN_HelloWorld_tlc      := build_HelloWorld_tlc
GEN_HelloWorld_coder    := build_HelloWorld_coder
GEN_HelloWorld2_coder   := buildHelloWorld2Coder

# $(call matlab,<commands>): one headless MATLAB session with the target on the path.
matlab = $(MATLAB) $(MATLAB_FLAGS) "cd('$(ROOT)'); devkit_MPC5744P_init; $(1)"

.PHONY: all third_party models test clean $(EXAMPLES) $(EXAMPLES:%=model-%)

all: $(EXAMPLES)

# The prebuilt libraries every example links against. FreeRTOS and xcp-c are
# compiled from source in each example build; only the EWL is a library.
# runtime.mk owns the EWL build so the Simulink hook and this target agree.
RUNTIME_MK := $(ROOT)/devkit_MPC5744P_coder/shared/runtime/runtime.mk
third_party:
	$(MAKE) -f $(RUNTIME_MK) ewl

# Generate code and build (ForceTopModelBuild so template changes are picked up),
# then write the XCP setup files from the new A2L into <example>/xcp.
$(EXAMPLES): third_party
	$(call matlab,cd('$(DIR_$@)'); load_system('$@.slx'); slbuild('$@', 'ForceTopModelBuild', true); dkXcpSetup('$@'))

models: $(EXAMPLES:%=model-%)

$(EXAMPLES:%=model-%): model-%:
	$(call matlab,cd('$(DIR_$*)'); $(GEN_$*))

test:
	$(call matlab,cd('$(DIR_HelloWorld2_coder)'); assertSuccess(runtests('tHelloWorld2')))

clean:
	cd $(ROOT) && git clean -fdX -- $(foreach e,$(EXAMPLES),$(DIR_$(e)))
