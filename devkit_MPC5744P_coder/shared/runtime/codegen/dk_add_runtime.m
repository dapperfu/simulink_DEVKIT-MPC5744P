function dk_add_runtime(buildInfo)
% Purpose: Add the selected runtime (FreeRTOS, Trampoline or bare metal), the MPC5744P
%   board support and the link map to a generated model's build.
% Rationale: Runs as PostCodeGenCommand for both paths. The file lists come
%   from runtime.mk (`make print`), the same lists target-runtime links, so
%   the Simulink build and the shared check cannot differ (plan decision 7).
% Assumptions: GNU make is on the PATH. Path A records the runtime and memory
%   in its rtwoptions DkRuntime/DkMemory; Path B in the configuration set
%   description as runtime=<x> and memory=<y> (targetConfig).
% Constraints: Builds the EWL C library once into build/e200_ewl2.
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
% Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
% Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
[runtime, memory] = selection(buildInfo.ModelName);
% A Path A Software Interrupt runs its subsystem from an ISR; bare metal keeps MSR[EE] clear (HW-11-2).
swi = find_system(buildInfo.ModelName, 'LookUnderMasks', 'all', 'FollowLinks', 'on', ...
    'BlockType', 'S-Function', 'FunctionName', 'sfun_dk5744p_software_interrupt');
if strcmp(runtime, 'baremetal') && ~isempty(swi)
    error('devkit_MPC5744P:runtime:swi', ['%s needs the FreeRTOS or Trampoline runtime: the bare-metal ' ...
        'runtime keeps external interrupts disabled, so its handler would never run.'], swi{1});
end
% Module config blocks: check them and write dk_cfg_model.h (HW-01-6).
dkConfigEmit(buildInfo.ModelName, buildInfo);
% XCP server transport record, read by the glue and by xcp-a2l from the ELF (XCP-014-1).
% Reference: Req: XCP-014-1, plans/20261224_112643_a2l-transport-from-elf.md
dkXcpTransportEmit(buildInfo.ModelName, buildInfo);
% GRT adds its classic rt_main.c; ert_main.c from dk_file_process.tlc is the
% only main on this target.
mainNames = arrayfun(@(s) s.FileName, buildInfo.Src.Files, 'UniformOutput', false);
removeSourceFiles(buildInfo, mainNames(strcmp(mainNames, 'rt_main.c')));
mk = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'runtime.mk');
make(mk, 'ewl', '');
% Trampoline: write the OIL from the model and run goil into the build folder (DP-012-9).
tplGen = '';
if strcmp(runtime, 'trampoline')
    tplGen = dkTrampolineGen(buildInfo.ModelName, RTW.getBuildDir(buildInfo.ModelName).BuildDirectory);
end
vars = make(mk, 'print', sprintf('DK_RUNTIME=%s DK_MEMORY=%s DK_TPL_GEN="%s"', runtime, memory, tplGen));

for f = [vars.DK_RT_SRCS, vars.DK_RT_ASM]
    [folder, name, ext] = fileparts(f{1});
    buildInfo.addSourceFiles([name ext], folder, 'DK_RUNTIME');
end
buildInfo.addIncludePaths(vars.DK_RT_INCS, 'DK_RUNTIME');
buildInfo.addDefines(vars.DK_RT_DEFS, 'DK_RUNTIME');
% Runtime tick chosen by dk_file_process.tlc from the fundamental step (DP-012-10).
% Reference: Req: DP-012-10, plans/20261224_162120_hellotick-xcp-examples.md
tickHz = runtimeTickHz(buildInfo);
if tickHz ~= 1000
    if strcmp(runtime, 'trampoline')
        error('devkit_MPC5744P:runtime:tick', ['%s needs a %d Hz runtime tick, which the Trampoline ' ...
            'runtime does not run. Select FreeRTOS or bare metal, or use a fixed step of 1 ms or more.'], ...
            buildInfo.ModelName, tickHz);
    end
    buildInfo.addDefines(sprintf('DK_RT_TICK_HZ=%dU', tickHz), 'DK_RUNTIME');
end
buildInfo.addCompileFlags(strjoin(vars.DK_CFLAGS, ' '), 'DK_RUNTIME');
buildInfo.addLinkFlags(strjoin([vars.DK_LDFLAGS, vars.DK_LIBS], ' '), 'DK_RUNTIME');
% Wrap each XCP object's definition, then require a wrapper for each (XCP-008).
dkWrapXcpDefinitions(buildInfo);
dkCheckXcpRecords(buildInfo);
% Range table for calibration writes from Simulink.Parameter Min/Max (IRS007).
% Reference: Req: IRS007, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
dkXcpLimitsEmit(buildInfo.ModelName, buildInfo);
% The DBC shares the ELF's name and folder (DkGenerateDbc, or dbc=on in Path B).
% Reference: plans/20261224_110320_dbc-generator.md
if dbcEnabled(buildInfo.ModelName)
    dbcGenerator(buildInfo.ModelName, fullfile(RTW.getBuildDir(buildInfo.ModelName).BuildDirectory, ...
        [getBuildName(buildInfo) '.dbc']));
end
% Last, after every step that adds files or flags or edits the generated
% sources: copy what the build uses into the build folder and write its
% standalone Makefile and CMake project from the same complete lists.
% Reference: Req: DP-012-7
% Reference: Req: DP-012-8, plans/20261224_154841_standalone-rtw-source-export.md
dkExportBuild(buildInfo);
% Then, as the last step before the build, commit the folder's source to git.
% Reference: Req: DP-012-11
dkCommitRtw(RTW.getBuildDir(buildInfo.ModelName).BuildDirectory, buildInfo.ModelName);
end

function hz = runtimeTickHz(buildInfo)
% Tick rate the generated ert_main.c was written for: its compile-time check
% "#if DK_RT_TICK_HZ != <hz>U" is the one record of the tick, so it is read back here.
mainFile = fullfile(RTW.getBuildDir(buildInfo.ModelName).BuildDirectory, 'ert_main.c');
tok = regexp(fileread(mainFile), '#if DK_RT_TICK_HZ != (\d+)U', 'tokens', 'once');
if isempty(tok)
    error('devkit_MPC5744P:runtime:tickMissing', ['%s has no runtime tick check. Regenerate the ' ...
        'code with dk_file_process.tlc as the custom file template.'], mainFile);
end
hz = str2double(tok{1});
end

function tf = dbcEnabled(model)
% DEVKIT STF: the DkGenerateDbc checkbox. Older Path B sets: dbc=on in the description.
cs = getActiveConfigSet(model);
if any(strcmp(get_param(cs, 'SystemTargetFile'), {'devkit_MPC5744P_tlc.tlc', 'devkit_MPC5744P_coder.tlc'}))
    tf = strcmp(get_param(cs, 'DkGenerateDbc'), 'on');
else
    tf = strcmp(field(get_param(cs, 'Description'), 'dbc', 'off'), 'on');
end
end

function [runtime, memory] = selection(model)
% Runtime and memory of the active configuration set, lower case.
cs = getActiveConfigSet(model);
if any(strcmp(get_param(cs, 'SystemTargetFile'), {'devkit_MPC5744P_tlc.tlc', 'devkit_MPC5744P_coder.tlc'}))
    runtime = get_param(cs, 'DkRuntime');
    memory = get_param(cs, 'DkMemory');
else
    d = get_param(cs, 'Description');
    runtime = field(d, 'runtime', 'freertos');
    memory = field(d, 'memory', 'flash');
end
runtime = lower(runtime);
memory = lower(memory);
end

function v = field(text, key, default)
% value of key=value in a description, or the default.
t = regexp(text, [key '=(\w+)'], 'tokens', 'once');
if isempty(t)
    v = default;
else
    v = t{1};
end
end

function vars = make(mk, target, args)
% Run runtime.mk and return its print output as a struct of cellstr values.
[status, out] = system(sprintf('make -s -f "%s" %s %s', mk, target, args));
if status ~= 0
    error('devkit_MPC5744P:runtime:make', 'make -f %s %s failed:\n%s', mk, target, out);
end
vars = struct();
for line = splitlines(strtrim(out))'
    kv = regexp(line{1}, '^(DK_\w+)=(.*)$', 'tokens', 'once');
    if ~isempty(kv)
        vars.(kv{1}) = strsplit(strtrim(kv{2}));
    end
end
end
