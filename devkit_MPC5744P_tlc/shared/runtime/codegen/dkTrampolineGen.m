function genDir = dkTrampolineGen(model, buildDir)
% Purpose: Generate a model's Trampoline kernel configuration in its build folder: write
%   <model>.oil and trampoline/dk_tpl_app.c (dkOilEmit), run goil, and return the folder of
%   goil's output (runtime.mk DK_TPL_GEN).
% Rationale: Policy for dkOilEmit. The rate count is read from the generated ert_main.c, the
%   table dk_rt_run gets, so the OIL and the runtime cannot disagree. Interrupts come from the
%   resources the model's blocks claim (dkResourceClaims): each claim with a handler in the
%   board vector table becomes an ISR2. goil runs here, so the build folder needs no goil.
% Assumptions: Runs from PostCodeGenCommand after ert_main.c is written; the toolbox lives
%   two folders below the repository root (third_party/trampoline-e200 next to it).
% Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
arguments
    model (1,:) char
    buildDir (1,:) char
end
root = fileparts(fileparts(fileparts(fileparts(fileparts(mfilename('fullpath'))))));
main = fileread(fullfile(buildDir, 'ert_main.c'));
n = regexp(main, 'dk_rt_run\(dk_rates,\s*(\d+)U\)', 'tokens', 'once');
if isempty(n)
    error('dk:tplRates', 'No dk_rt_run(dk_rates, N) call in %s', fullfile(buildDir, 'ert_main.c'));
end
spec = struct('name', model, 'rateCount', str2double(n{1}), 'isrs', isrsOf(model));
[oil, glue] = dkOilEmit(spec);
genDir = fullfile(buildDir, 'trampoline');
if isfolder(genDir)
    rmdir(genDir, 's');
end
writelines(oil, fullfile(buildDir, [model '.oil']));
goil = dkGoilFetch(root);
templates = fullfile(root, 'third_party', 'trampoline-e200', 'goil', 'templates');
host = dkHost();
% goil writes the project folder relative to its working directory.
[status, out] = system(sprintf('%s "%s" && "%s" -q -t=ppc/mpc5744p --templates="%s/" --project=trampoline "%s.oil"', ...
    host.cd, buildDir, goil, templates, model));
if status ~= 0
    error('dk:goil', 'goil failed on %s.oil:\n%s', fullfile(buildDir, model), out);
end
writelines(glue, fullfile(genDir, 'dk_tpl_app.c'));
if isfolder(fullfile(buildDir, 'build')) && isfile(fullfile(buildDir, 'build', [model '.oil.dep']))
    delete(fullfile(buildDir, 'build', [model '.oil.dep']));   % goil's make dependency file
end
end

function isrs = isrsOf(model)
% One ISR2 per claimed resource that has a handler in the board vector table.
% Each row: claim pattern, INTERRUPT name format, handler format, OIL priority.
map = {
    '^swi:(\d+)$',     'IRQ%s',          'dk_swi_isr%s',     2
    '^uartmod:(1)$',   'linflex%s_rxi',  'dk_uart_rx_isr%s', 1
    };
isrs = struct('name', {}, 'source', {}, 'handler', {}, 'priority', {});
claimed = unique({dkResourceClaims(model).resource});
for r = 1:size(map, 1)
    for c = claimed
        t = regexp(c{1}, map{r, 1}, 'tokens', 'once');
        if ~isempty(t)
            source = sprintf(map{r, 2}, t{1});
            entry = struct('name', ['dk_isr_' source], 'source', source, ...
                'handler', sprintf(map{r, 3}, t{1}), 'priority', map{r, 4});
            % Few claims per model; the count is not known before the scan.
            isrs(end + 1) = entry; %#ok<AGROW>
        end
    end
end
end
