function tc = dk_vle_toolchain()
% Purpose: Describe the LLVM PowerPC VLE toolchain (dkHost) to
%   the Simulink build, for both paths.
% Rationale: A registered ToolchainInfo is the supported way to make
%   generated code with a cross compiler (plan decision 7). It holds only the
%   tools; CPU, runtime and link flags come from dk_add_runtime/runtime.mk.
% Assumptions: The toolchain is installed at DK_LLVM; make it different with
%   the DK_LLVM environment variable before registering.
%   The toolchain name says Linux on every host: models store it in their
%   Toolchain parameter, so one name lets the same model build on both.
% Constraints: 64-bit Linux or Windows host, gmake makefile, C and assembly (.S) sources.
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
host = dkHost();
tool = @(name) ['$(DK_LLVM)/bin/' host.prefix name host.exe];
tc = coder.make.ToolchainInfo('BuildArtifact', 'gmake makefile', 'SupportedLanguages', {'Asm/C'});
tc.Name = 'DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)';
tc.Platform = computer('arch');
tc.SupportedVersion = '24';
tc.addAttribute('TransformPathsWithSpaces');
tc.addMacro('DK_LLVM', host.llvm);
% XCP tools: DK_XCP_TOOLS, else xcp-a2l on the PATH (the xcp-tools package), else /opt/xcp-tools.
tc.addMacro('DK_XCP_TOOLS', dkXcpToolsDir());
clang = tool('clang');

cc = tc.getBuildTool('C Compiler');
cc.setName('LLVM VLE C compiler');
cc.setCommand(clang);
cc.setDirective('IncludeSearchPath', '-I');
cc.setDirective('PreprocessorDefine', '-D');
cc.setDirective('OutputFlag', '-o');
cc.setDirective('Debug', '-g');
cc.setFileExtension('Source', '.c');
cc.setFileExtension('Header', '.h');
cc.setFileExtension('Object', '.o');

% Asm/C gives the toolchain a built-in Assembler, so .S runtime sources are
% compiled; a separately added tool is not used for source extensions.
as = tc.getBuildTool('Assembler');
as.setName('LLVM VLE assembler');
as.setCommand(clang);
as.setDirective('IncludeSearchPath', '-I');
as.setDirective('PreprocessorDefine', '-D');
as.setDirective('OutputFlag', '-o');
as.setDirective('Debug', '-g');
as.setFileExtension('Source', '.S');
as.setFileExtension('Object', '.o');

ld = tc.getBuildTool('Linker');
ld.setName('LLVM VLE linker');
ld.setCommand(clang);
ld.setDirective('Library', '-l');
ld.setDirective('LibrarySearchPath', '-L');
ld.setDirective('OutputFlag', '-o');
ld.setDirective('Debug', '-g');
ld.setFileExtension('Executable', '.elf');
ld.setFileExtension('Shared Library', '.so');

ar = tc.getBuildTool('Archiver');
ar.setName('LLVM archiver');
ar.setCommand(tool('llvm-ar'));
ar.setDirective('OutputFlag', '');
ar.setFileExtension('Static Library', '.a');

% Post-build: write <model>.a2l next to the linked ELF (XCP-009, XCP-010).
% xcp-a2l reads addresses from the final ELF's DWARF info, so the A2L always
% matches the firmware that was just linked. A failure fails the build.
% Reference: Req: XCP-009, XCP-010
a2l = coder.make.BuildTool('XCP A2L generator');
a2l.setName('xcp-a2l');
% A named BuildItem makes the makefile define XCP_A2L; a plain command string
% is not written to the postbuild recipe.
a2l.setCommand(coder.make.BuildItem('XCP_A2L', ['$(DK_XCP_TOOLS)/bin/xcp-a2l' host.exe]));
a2l.OptionsRegistry = {'XCP A2L generator', 'XCP_A2L_FLAGS'};
a2l.SupportedOutputs = {coder.make.enum.BuildOutput.EXECUTABLE};
a2l.CommandPattern = '|>TOOL<| |>TOOL_OPTIONS<|';
tc.addPostbuildTool('XCP A2L generator', a2l);
% The build configurations need an option entry for the tool, or makefile
% generation fails looking it up (same pattern as MATLAB's tiCCS toolchain).
tc.addBuildConfigurationOption('XCP A2L generator', a2l);
tc.setBuildConfigurationOption('all', 'XCP A2L generator', '-q --elf $(PRODUCT) -o $(basename $(PRODUCT)).a2l');

% Post-build: write <model>.hex beside the ELF, same base name, for flash
% programmers that take Intel HEX. The CMake path does the same (dkEmitCmake).
hex = coder.make.BuildTool('Intel HEX converter');
hex.setName('llvm-objcopy');
hex.setCommand(coder.make.BuildItem('DK_OBJCOPY', tool('llvm-objcopy')));
hex.OptionsRegistry = {'Intel HEX converter', 'DK_OBJCOPY_FLAGS'};
hex.SupportedOutputs = {coder.make.enum.BuildOutput.EXECUTABLE};
hex.CommandPattern = '|>TOOL<| |>TOOL_OPTIONS<|';
tc.addPostbuildTool('Intel HEX converter', hex);
tc.addBuildConfigurationOption('Intel HEX converter', hex);
tc.setBuildConfigurationOption('all', 'Intel HEX converter', '-O ihex $(PRODUCT) $(basename $(PRODUCT)).hex');

tc.setBuildConfigurationOption('all', 'C Compiler', '-c -Os -g');
% The CPU flags come from runtime.mk through the DK_RUNTIME compile group
% (dk_add_runtime), which reaches only CFLAGS; startup.S and portasm.S need
% them too, with the include paths and defines.
tc.setBuildConfigurationOption('all', 'Assembler', '-c -g $(CFLAGS_DK_RUNTIME) $(DEFINES) $(INCLUDES)');
tc.setBuildConfigurationOption('all', 'Linker', '');
tc.setBuildConfigurationOption('all', 'Archiver', 'rcs');
end
