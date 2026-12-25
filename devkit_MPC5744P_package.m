function result = devkit_MPC5744P_package(varargin)
% Purpose: Build one installable .mltbx holding the root entry points and both target distributions.
% Rationale: Files are staged outside the source tree from git's tracked file list, so a clean
%   checkout packages the same way as a working one and build products never leak in; MEX files
%   and the Path A library are rebuilt inside the stage.
% Assumptions: git is on the system path; the source is a git checkout.
% Constraints: A development package may hold an empty or absent Path B; a release may not and
%   needs the DP-015 evidence file.
% Reference: Req: PKG-001, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: PKG-001-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: LIB-001-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: LIB-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-015-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
%
%   r = devkit_MPC5744P_package('Kind', 'development', 'Version', '0.1.0')
%
% Packaging is a maintainer step and needs R2023a or newer (matlab.addons.toolbox.ToolboxOptions);
% the toolbox it builds runs on R2018a or newer.
v = sscanf(version, '%d.%d');
if v(1) < 9 || (v(1) == 9 && v(2) < 14)  % R2023a is MATLAB 9.14
    error('devkit_MPC5744P:package:releaseTooOld', ...
        'Packaging needs MATLAB R2023a or newer; this is %s. Package on a newer release; the toolbox itself runs on R2018a.', version('-release'));
end
p = inputParser;
p.FunctionName = mfilename;
p.addParameter('Kind', 'development', @(v) any(strcmp(v, {'development', 'release'})));
p.addParameter('Version', '0.1.0', @ischar);
p.addParameter('OutDir', fullfile(tempdir, 'devkit_MPC5744P_package'), @ischar);
p.addParameter('Evidence', '', @ischar);
p.parse(varargin{:});
options = p.Results;
mustMatchSemver(options.Version);
root = fileparts(mfilename('fullpath'));
identifier = 'b7f3d0a2-5c4e-4e8b-9a61-5744f0d1ca7e';
stage = fullfile(options.OutDir, 'stage');
if startsWith(stage, [root filesep])
    error('devkit_MPC5744P:package:stageInSource', 'OutDir %s is inside the source tree. Choose a folder outside it.', options.OutDir);
end
if isfolder(stage)
    rmdir(stage, 's');
end
mkdir(stage);

[commit, files] = dk_git_files(root);
keep = startsWith(files, {'devkit_MPC5744P_tlc/', 'devkit_MPC5744P_coder/'}) | ...
    ismember(files, {'devkit_MPC5744P_init.m', 'devkit_MPC5744P_cleanup.m', 'devkit_MPC5744P_package.m', 'LICENSE'});
files = files(keep);
for k = 1:numel(files)
    dst = fullfile(stage, files{k});
    if ~isfolder(fileparts(dst))
        mkdir(fileparts(dst));
    end
    copyfile(fullfile(root, files{k}), dst);
end

% Rebuild generated binaries inside the stage, never in the source tree.
tlcTools = fullfile(stage, 'devkit_MPC5744P_tlc', 'tools');
oldPath = addpath(tlcTools);
restorePath = onCleanup(@() path(oldPath));
dk_tlc_build_mex(false);
dk_tlc_build_library();
clear restorePath

% Path A owns shared/, so its copy is stamped with the package commit. Path B's shared/PINNED_REVISION
% records which Path A commit it vendored and is shipped unchanged; a Path B target without shared/
% is a broken distribution and is rejected rather than patched (LIB-002).
coderRoot = fullfile(stage, 'devkit_MPC5744P_coder');
if isfolder(coderRoot) && ~isempty(dir(fullfile(coderRoot, '*.slx'))) && ~isfolder(fullfile(coderRoot, 'shared'))
    error('devkit_MPC5744P:package:sharedMissing', ...
        'Target coder has no shared/ folder. Vendor Path A shared/ into devkit_MPC5744P_coder before packaging.');
end
dk_write_text(fullfile(stage, 'devkit_MPC5744P_tlc', 'shared', 'PINNED_REVISION'), commit);

libs = struct('tlc', dk_library_state(stage, 'tlc'), 'coder', dk_library_state(stage, 'coder'));
if strcmp(options.Kind, 'release')
    for t = {'tlc', 'coder'}
        switch libs.(t{1})
            case 'missing'
                error('devkit_MPC5744P:package:missingLibrary', 'Release rejected: library for target %s is missing. Build it or make a development package.', t{1});
            case 'empty'
                error('devkit_MPC5744P:package:emptyLibrary', 'Release rejected: library for target %s has no blocks. Add blocks or make a development package.', t{1});
        end
    end
    dk_check_evidence(options.Evidence);
end

manifest = struct('toolbox', 'devkit_MPC5744P', 'identifier', identifier, 'version', options.Version, ...
    'kind', options.Kind, 'source_commit', commit, 'libraries', libs, 'files', dk_hashes(stage));
manifestFile = fullfile(stage, 'devkit_MPC5744P_manifest.json');
dk_write_text(manifestFile, jsonencode(manifest, 'PrettyPrint', true));  % maintainer-only script (R2023a+)

name = 'devkit_MPC5744P';
if strcmp(options.Kind, 'development')
    name = [name '-dev'];
end
out = fullfile(options.OutDir, sprintf('%s-%s.mltbx', name, options.Version));
opts = matlab.addons.toolbox.ToolboxOptions(stage, identifier);
opts.ToolboxName = 'DEVKIT-MPC5744P Simulink Coder Target';
opts.ToolboxVersion = options.Version;
opts.Summary = 'S-Function/TLC and System object Simulink targets for NXP DEVKIT-MPC5744P.';
opts.Description = sprintf('%s package built from %s.', options.Kind, commit);
opts.ToolboxMatlabPath = {stage};
opts.OutputFile = out;
opts.MinimumMatlabRelease = 'R2018a';
opts.SupportedPlatforms.Glnxa64 = true;
opts.SupportedPlatforms.Win64 = false;
opts.SupportedPlatforms.Maci64 = false;
opts.SupportedPlatforms.MatlabOnline = false;
matlab.addons.toolbox.packageToolbox(opts);
result = struct('file', out, 'stage', stage, 'manifest', manifestFile, 'commit', commit, 'libraries', libs);
end

function mustMatchSemver(v)
if isempty(regexp(v, '^\d+\.\d+\.\d+$', 'once'))
    error('devkit_MPC5744P:package:badVersion', 'Version %s is not MAJOR.MINOR.PATCH. Use semantic versioning.', v);
end
end

function [commit, files] = dk_git_files(root)
[s1, commit] = system(sprintf('git -C "%s" rev-parse HEAD', root));
[s2, list] = system(sprintf('git -C "%s" ls-files', root));
if s1 ~= 0 || s2 ~= 0
    error('devkit_MPC5744P:package:noGit', 'Packaging needs a git checkout at %s. Clone the repository.', root);
end
commit = strtrim(commit);
files = splitlines(strtrim(list));
end

function state = dk_library_state(stage, target)
lib = fullfile(stage, ['devkit_MPC5744P_' target], ['devkit_MPC5744P_' target '.slx']);
state = 'missing';
if ~isfile(lib)
    return
end
name = ['devkit_MPC5744P_' target];
if bdIsLoaded(name)
    close_system(name, 0);
end
load_system(lib);
n = numel(find_system(name, 'SearchDepth', 1, 'Type', 'Block'));
close_system(name, 0);
if n == 0
    state = 'empty';
else
    state = 'populated';
end
end

function dk_check_evidence(file)
required = {'ST-01', 'ST-02', 'ST-03', 'ST-04', 'PK-01', 'PK-02', 'PK-03', 'PT-01', 'PT-02', 'PT-03', 'PT-04'};
if isempty(file) || ~isfile(file)
    error('devkit_MPC5744P:package:evidence', 'Release rejected: evidence file not given. Pass ''Evidence'' with the DP-015 results.');
end
ev = jsondecode(fileread(file));
for k = 1:numel(required)
    f = strrep(required{k}, '-', '_');
    if ~isfield(ev, f) || ~strcmp(ev.(f), 'pass')
        error('devkit_MPC5744P:package:evidence', 'Release rejected: %s is not recorded as pass in %s. Run the test and record the result.', required{k}, file);
    end
end
end

function list = dk_hashes(stage)
d = dir(fullfile(stage, '**', '*'));
d = d(~[d.isdir]);
list = struct('path', {}, 'sha256', {});
md = java.security.MessageDigest.getInstance('SHA-256');
for k = 1:numel(d)
    f = fullfile(d(k).folder, d(k).name);
    fid = fopen(f, 'r');
    bytes = fread(fid, Inf, '*uint8');
    fclose(fid);
    md.reset();
    h = typecast(md.digest(bytes), 'uint8');
    rel = strrep(extractAfter(f, [stage filesep]), filesep, '/');
    list(end+1) = struct('path', rel, 'sha256', lower(reshape(dec2hex(h, 2).', 1, []))); %#ok<AGROW>
end
end

function dk_write_text(file, txt)
fid = fopen(file, 'w');
fwrite(fid, txt);
fclose(fid);
end
