function check_file_process()
% Purpose: Run dk_file_process.tlc on mocked ERT records and check what it writes.
% Rationale: Needs only Simulink Coder's tlc command, not Embedded Coder, so the
%   generated main is checked where ERT builds are not possible. The multitasking
%   output must equal ert_main.c, which target-runtime links with each runtime.
% Assumptions: The mocked Lib functions stand in for ERT's of the same name.
% Constraints: Writes only to tempdir. Errors on the first failed case.
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
here = fileparts(mfilename('fullpath'));
tmpl = fullfile(fileparts(here), 'codegen', 'dk_file_process.tlc');
out = tempname;
mkdir(out);
cleaner = onCleanup(@() rmdir(out, 's'));

multi = runCase(out, tmpl, 'multi', 'MultiTasking', [0.001 0.5]);
want = fileread(fullfile(here, 'ert_main.c'));
want = want(strfind(want, '#include "dk_rt.h"'):end);
assert(strcmp(strtrim(multi), strtrim(want)), ...
    'dk_file_process.tlc multitasking output differs from tests/ert_main.c:\n%s', multi);

single = runCase(out, tmpl, 'single', 'SingleTasking', [0.001 0.5]);
assert(contains(single, '{ standin_step, 1U }') && contains(single, 'dk_rates[1]'), ...
    'single tasking should give one rate calling standin_step:\n%s', single);

for bad = {{'subtick', [0.001 0.0005], 'whole number of 1 ms'}, ...
           {'seven', 0.001 * (1:7), 'at most 6'}}
    c = bad{1};
    try
        runCase(out, tmpl, c{1}, 'MultiTasking', c{2});
        error('check_file_process:noError', 'case %s should fail the build', c{1});
    catch err
        assert(contains(err.message, c{3}), 'case %s: unexpected error %s', c{1}, err.message);
    end
end
fprintf('check_file_process: 4 cases passed\n');
end

function text = runCase(out, tmpl, name, mode, periods)
% Write a driver that mocks the ERT records and functions, then run the template.
st = sprintf(' SampleTime { PeriodAndOffset [%.17g, 0.0] }', periods);
gen = fullfile(out, ['ert_main_' name '.c']);
drv = fullfile(out, ['drv_' name '.tlc']);
lines = {
    '%assign GenerateSampleERTMain = 0'
    ['%createrecord CompiledModel { FixedStepOpts { SolverMode "' mode '" }' st ' }']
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
    ['  %openfile o = "' gen '", "a"']
    '%<buf>'
    '  %closefile o'
    '%endfunction'
    ['%include "' tmpl '"']};
fid = fopen(drv, 'w');
fprintf(fid, '%s\n', lines{:});
fclose(fid);
tlc(drv);
text = fileread(gen);
end
