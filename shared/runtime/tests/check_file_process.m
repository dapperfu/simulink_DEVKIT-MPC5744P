function check_file_process()
% Purpose: Run dk_file_process.tlc on mocked code generation records and check what it writes.
% Rationale: Needs only Simulink Coder's tlc command, so the generated main is
%   checked without a model build. The multitasking
%   output must equal ert_main.c, which target-runtime links with each runtime.
% Assumptions: The mocked Lib functions stand in for the Simulink Coder ones of the same name.
% Constraints: Writes only to tempdir. Errors on the first failed case.
% Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
here = fileparts(mfilename('fullpath'));
tmpl = fullfile(fileparts(here), 'codegen', 'dk_file_process.tlc');
out = tempname;
old = pwd;
mkdir(out);
cd(out);   % the template writes dk_xcp_events.txt to the current folder, the build folder in a build
cleaner = onCleanup(@() cellfun(@feval, {@() cd(old), @() rmdir(out, 's')}));

multi = runCase(out, tmpl, 'multi', 'MultiTasking', [0.001 0.5]);
want = fileread(fullfile(here, 'ert_main.c'));
want = want(strfind(want, '#include "dk_rt.h"'):end);
assert(strcmp(strtrim(multi), strtrim(want)), ...
    'dk_file_process.tlc multitasking output differs from tests/ert_main.c:\n%s', multi);

single = runCase(out, tmpl, 'single', 'SingleTasking', [0.001 0.5]);
assert(contains(single, '{ standin_step, 1U, "event_1ms" }') && contains(single, 'dk_rates[1]'), ...
    'single tasking should give one rate calling standin_step:\n%s', single);

fast = runCase(out, tmpl, 'fast', 'MultiTasking', [5e-5 0.01 0.01]);
assert(contains(fast, '{ standin_step0, 1U, "event_50us" }') && contains(fast, '"event_10ms" }') ...
    && contains(fast, '{ standin_step2, 200U, "event_10ms-2" }') && contains(fast, 'dk_rate_events[3]'), ...
    'three rates, two of them equal, should give event_50us, event_10ms and event_10ms-2:\n%s', fast);

events = strsplit(strtrim(fileread('dk_xcp_events.txt')), newline);
assert(isequal(strtrim(events), {'sigFast event_50us', 'sigSlow event_10ms-2', 'sigIsr none'}), ...
    'wrong signal events:\n%s', strjoin(events, newline));

for bad = {{'subtick', [0.001 0.0015], 'is not a whole number of'}, ...
        {'seven', 0.001 * (1:7), 'at most 6'}}
    c = bad{1};
    try
        runCase(out, tmpl, c{1}, 'MultiTasking', c{2});
        error('check_file_process:noError', 'case %s should fail the build', c{1});
    catch err
        assert(contains(err.message, c{3}), 'case %s: unexpected error %s', c{1}, err.message);
    end
end
fprintf('check_file_process: 5 cases passed\n');
end

function text = runCase(out, tmpl, name, mode, periods)
% Write a driver that mocks the code generation records and functions, then run the template.
st = sprintf(' SampleTime { PeriodAndOffset [%.17g, 0.0] }', periods);
gen = fullfile(out, ['ert_main_' name '.c']);
drv = fullfile(out, ['drv_' name '.tlc']);
lines = {
    ['%createrecord CompiledModel { FundamentalStepSize ' sprintf('%.17g', min(periods)) ' FixedStepOpts { SolverMode "' mode '" }' st ...
     ' BlockOutputs { ExternalBlockOutput { Identifier "sigFast" TID 0 StorageClass "ExportedGlobal" }' ...
     ' ExternalBlockOutput { Identifier "sigSlow" TID 2 StorageClass "ExportedGlobal" }' ...
     ' ExternalBlockOutput { Identifier "sigIsr" TID 7 StorageClass "ExportedGlobal" }' ...
     ' ExternalBlockOutput { Identifier "local" TID 0 StorageClass "Auto" } } }']
    '%function LibGetModelName() void'
    '  %return "standin"'
    '%endfunction'
    '%function LibGetNumSyncPeriodicTasks() void'
    sprintf('  %%return %d', numel(periods))
    '%endfunction'
    '%function LibReportFatalError(m) void'
    '  %exit %<m>'
    '%endfunction'
    '%function LibCreateSourceFile(a, b, c) void'
    '  %return c'
    '%endfunction'
    '%function LibSetSourceFileSection(f, s, buf) void'
    ['  %openfile o = "' strrep(gen, '\', '/') '", "a"']
    '%<buf>'
    '  %closefile o'
    '%endfunction'
    ['%include "' strrep(tmpl, '\', '/') '"']};
fid = fopen(drv, 'w');
fprintf(fid, '%s\n', lines{:});
fclose(fid);
tlc(drv);
text = fileread(gen);
end
