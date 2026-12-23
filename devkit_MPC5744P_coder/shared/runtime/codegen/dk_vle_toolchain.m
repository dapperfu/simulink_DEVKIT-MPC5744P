function tc = dk_vle_toolchain()
% Purpose: Describe the LLVM PowerPC VLE toolchain in /opt/e200-toolchain to
%   the Simulink build, for both paths.
% Rationale: A registered ToolchainInfo is the supported way to make
%   generated code with a cross compiler (plan decision 7). It holds only the
%   tools; CPU, runtime and link flags come from dk_add_runtime/runtime.mk.
% Assumptions: The toolchain is installed at DK_LLVM; make it different with
%   the DK_LLVM environment variable before registering.
% Constraints: Linux 64-bit host, gmake makefile, C only.
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
llvm = getenv('DK_LLVM');
if isempty(llvm)
    llvm = '/opt/e200-toolchain';
end
tc = coder.make.ToolchainInfo('BuildArtifact', 'gmake makefile', 'SupportedLanguages', {'C'});
tc.Name = 'DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)';
tc.Platform = 'glnxa64';
tc.SupportedVersion = '24';
tc.addAttribute('TransformPathsWithSpaces');
tc.addMacro('DK_LLVM', llvm);
xcpTools = getenv('DK_XCP_TOOLS');
if isempty(xcpTools)
    xcpTools = '/opt/e200-tooling';
end
tc.addMacro('DK_XCP_TOOLS', xcpTools);
clang = '$(DK_LLVM)/bin/powerpc-unknown-eabi-clang';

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

as = coder.make.BuildTool('Assembler');
as.setName('LLVM VLE assembler');
as.setCommand(clang);
as.addDirective('IncludeSearchPath', '-I');
as.addDirective('PreprocessorDefine', '-D');
as.addDirective('OutputFlag', '-o');
as.addDirective('Debug', '-g');
as.addFileExtension('Source', coder.make.BuildItem('ASM_EXT', '.S'));
as.addFileExtension('Object', coder.make.BuildItem('ASM_OBJ_EXT', '.o'));
as.OptionsRegistry = {'Assembler', 'ASFLAGS'};
tc.addBuildTool('Assembler', as);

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
ar.setCommand('$(DK_LLVM)/bin/powerpc-unknown-eabi-llvm-ar');
ar.setDirective('OutputFlag', '');
ar.setFileExtension('Static Library', '.a');

% Post-build: write <model>.a2l next to the linked ELF (XCP-009, XCP-010).
% xcp-a2l reads addresses from the final ELF's DWARF info, so the A2L always
% matches the firmware that was just linked. A failure fails the build.
% Reference: Req: XCP-009, XCP-010
a2l = coder.make.BuildTool('XCP A2L generator');
a2l.setName('xcp-a2l');
tc.addMacro('XCP_A2L_ARGS', '-q --elf $(PRODUCT) -o $(basename $(PRODUCT)).a2l');
a2l.setCommand('$(DK_XCP_TOOLS)/bin/xcp-a2l $(XCP_A2L_ARGS)');
a2l.OptionsRegistry = {'XCP A2L generator', 'XCP_A2L_FLAGS'};
a2l.SupportedOutputs = {coder.make.enum.BuildOutput.EXECUTABLE};
a2l.CommandPattern = '|>TOOL<| |>TOOL_OPTIONS<|';
tc.addPostbuildTool('XCP A2L generator', a2l);

tc.setBuildConfigurationOption('all', 'C Compiler', '-c -Os -g');
tc.setBuildConfigurationOption('all', 'Assembler', '-c -g');
tc.setBuildConfigurationOption('all', 'Linker', '');
tc.setBuildConfigurationOption('all', 'Archiver', 'rcs');
end
