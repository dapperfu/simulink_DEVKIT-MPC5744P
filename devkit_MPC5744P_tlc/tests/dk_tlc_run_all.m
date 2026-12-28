function results = dk_tlc_run_all()
% Purpose: Run every Path A check that needs no board from one command and fail on any failure.
% Rationale: DP-015-2 asks for unattended host verification with a failing status; callers in batch
%   mode get a nonzero exit from the error raised here.
% Assumptions: gcc, clang and make are on the system path for the shared C checks.
% Reference: Req: DP-015-2, plans/20261222_125834_path-a-sfunction-tlc-target.md
here = fileparts(mfilename('fullpath'));
tlc = fileparts(here);
[status, out] = system(sprintf('make -C "%s" check', fullfile(fileparts(tlc), 'shared')));
fprintf('%s', out);
results = runtests(here);
disp(table(results));
failed = nnz([results.Failed]);
skipped = nnz([results.Incomplete]);
if skipped > 0
    fprintf('%d MATLAB tests were skipped by an assumption; they did not pass.\n', skipped);
end
if status ~= 0 || failed > 0
    error('devkit_MPC5744P:test:failed', 'Path A host verification failed: shared C status %d, %d MATLAB tests failed. See the log above.', status, failed);
end
end
