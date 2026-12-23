function verdict = silPair(vendorElf, modelElf, opts)
% Purpose: Run a vendor C ELF and its Path B model ELF under the same e200 QEMU SIL stimulus and
%   return the pair verdict, for the t<Name>.m test of each vendor example remake.
% Rationale: The comparison lives in sil_pair.py and sil_diff.py so it also runs without MATLAB;
%   this wrapper only passes the per-example options and decodes verdict.json.
% Assumptions: python3 is on the PATH; the tools sil_pair.py needs (vendor repository, QEMU and
%   its source tree, nm, SocketCAN vcan0) are present or named by its DK_* variables.
% Constraints: verdict has fields pass, tol_ms, nets, mismatches, vendor, model, ms, stimulus and
%   status (0 pass, 1 mismatch). A run that cannot start or finish raises
%   devkit_MPC5744P:silPair:run with the runner's message.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
arguments
    vendorElf (1,:) char {mustBeFile}
    modelElf (1,:) char {mustBeFile}
    opts.Ms (1,1) double {mustBeInteger, mustBePositive} = 3000
    opts.Stimulus (1,:) char = fullfile(fileparts(mfilename('fullpath')), 'stimulus_default.json')
    opts.TolMs (1,1) double {mustBeNonnegative} = 1
    opts.Only (1,:) string = string.empty
    opts.Ignore (1,:) string = string.empty
    opts.OutDir (1,:) char = tempname
end
script = fullfile(fileparts(mfilename('fullpath')), 'sil_pair.py');
cmd = sprintf('python3 %s --vendor %s --model %s --out-dir %s --ms %d --stimulus %s --tol-ms %g', ...
    q(script), q(vendorElf), q(modelElf), q(opts.OutDir), opts.Ms, q(opts.Stimulus), opts.TolMs);
if ~isempty(opts.Only)
    cmd = [cmd ' --only ' strjoin(arrayfun(@q, opts.Only, 'UniformOutput', false), ' ')];
end
if ~isempty(opts.Ignore)
    cmd = [cmd ' --ignore ' strjoin(arrayfun(@q, opts.Ignore, 'UniformOutput', false), ' ')];
end
[status, out] = system(cmd);
file = fullfile(opts.OutDir, 'verdict.json');
if status > 1 || ~isfile(file)
    error('devkit_MPC5744P:silPair:run', 'SIL pair run failed (%d): %s', status, strtrim(out));
end
verdict = jsondecode(fileread(file));
verdict.status = status;
end

function s = q(s)
% Single-quote one shell argument.
s = ['''' strrep(char(s), '''', '''\''''') ''''];
end
