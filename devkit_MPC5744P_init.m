function added = devkit_MPC5744P_init(target)
% Purpose: Put one or both DEVKIT-MPC5744P targets on the MATLAB path for this session.
% Rationale: Files are located relative to this function and every check runs before the path
%   changes, so a failed call leaves the session untouched and repeated calls are harmless.
% Assumptions: Path B may be absent or empty in a development checkout; with no argument it is
%   then skipped with a warning, while an explicit 'coder' request fails.
% Constraints: No savepath, no board access, no model edits (LIB-003).
% Reference: Req: LIB-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: LIB-003-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-012-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-016-2, plans/20261222_125834_path-a-sfunction-tlc-target.md
%
%   devkit_MPC5744P_init          both targets
%   devkit_MPC5744P_init('tlc')   Path A only
%   devkit_MPC5744P_init('coder') Path B only
%
% Set environment variable DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS=1 to downgrade a missing
% required product to a warning (development hosts without Simulink Coder).
root = fileparts(mfilename('fullpath'));
if nargin == 0
    targets = {'tlc', 'coder'};
    explicit = false;
else
    if ~(ischar(target) || (isstring(target) && isscalar(target))) || ~any(strcmp(char(target), {'tlc', 'coder'}))
        error('devkit_MPC5744P:init:badArgument', ...
            'devkit_MPC5744P_init accepts no argument, ''tlc'' or ''coder'' (case sensitive). Call it with one of those.');
    end
    targets = {char(target)};
    explicit = true;
end

dk_check_release();
dk_update_submodules(root);

plan = struct('target', {}, 'paths', {});
for k = 1:numel(targets)
    [paths, ok, why] = dk_target_paths(root, targets{k});
    if ~ok
        if explicit
            error('devkit_MPC5744P:init:targetMissing', ...
                'Target ''%s'' cannot be initialized: %s.', targets{k}, why);
        end
        warning('devkit_MPC5744P:init:targetSkipped', ...
            'Target ''%s'' skipped: %s.', targets{k}, why);
        continue
    end
    plan(end+1) = struct('target', targets{k}, 'paths', {paths}); %#ok<AGROW>
end
if isempty(plan)
    error('devkit_MPC5744P:init:noTarget', 'No target could be initialized under %s. Check the installation.', root);
end

state = getappdata(0, 'devkit_MPC5744P_init');
if isempty(state)
    state = struct();
end
current = strsplit(path, pathsep);
added = {};
ours = struct2cell(state);
ours = [{}, ours{:}];
for k = 1:numel(plan)
    new = plan(k).paths(~ismember(plan(k).paths, current));
    current = [current, new]; %#ok<AGROW>
    ours = [ours, new]; %#ok<AGROW>
    if ~isempty(new)
        addpath(new{:}, '-end');
    end
    prior = {};
    if isfield(state, plan(k).target)
        prior = state.(plan(k).target);
    end
    % A folder both targets use is recorded for both, so cleanup of one keeps it for the other.
    used = plan(k).paths(ismember(plan(k).paths, ours));
    state.(plan(k).target) = unique([prior, used], 'stable');
    added = [added, new]; %#ok<AGROW>
end
setappdata(0, 'devkit_MPC5744P_init', state);
% The target registry reads rtwTargetInfo.m once per session; reload it so the
% LLVM PowerPC VLE toolchain in the new folders registers.
if ~isempty(added)
    RTW.TargetRegistry.getInstance('reset');
end
end

function dk_check_release()
% R2018a (MATLAB 9.4) is the minimum release; later releases, including the 25.x numbering, pass.
v = sscanf(version, '%d.%d');
if v(1) < 9 || (v(1) == 9 && v(2) < 4)
    error('devkit_MPC5744P:init:unsupportedRelease', ...
        'MATLAB %s is older than R2018a, the minimum release. Use R2018a or newer.', version('-release'));
end
% Both targets generate code from GRT.
products = {'Simulink', 'Simulink'; 'MATLAB_Coder', 'MATLAB Coder'; ...
    'Real-Time_Workshop', 'Simulink Coder'};
missing = products(~cellfun(@(p) license('test', p) == 1, products(:, 1)), 2);
if ~isempty(missing)
    msg = sprintf('Required products missing: %s. Install and license them.', strjoin(missing, ', '));
    if strcmp(getenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS'), '1')
        warning('devkit_MPC5744P:init:missingProduct', '%s', msg);
    else
        error('devkit_MPC5744P:init:missingProduct', '%s', msg);
    end
end
end

function [paths, ok, why] = dk_target_paths(root, target)
base = fullfile(root, ['devkit_MPC5744P_' target]);
paths = {};
ok = false;
lib = fullfile(base, ['devkit_MPC5744P_' target '.slx']);
if ~isfolder(base)
    why = sprintf('folder %s is missing', base);
    return
end
if ~isfile(lib)
    why = sprintf('library %s is missing', lib);
    return
end
switch target
    case 'tlc'
        rel = {'', 'sfun', 'target', 'tools'};
        mexes = dir(fullfile(base, 'sfun', ['sfun_dk5744p_*.' mexext]));
        if isempty(mexes)
            why = sprintf('no S-Function MEX files in %s; run dk_tlc_build_mex', fullfile(base, 'sfun'));
            return
        end
    case 'coder'
        rel = {''};
        listFile = fullfile(base, 'paths.txt');
        if isfile(listFile)
            extra = strtrim(splitlines(fileread(listFile)));
            rel = [rel, reshape(extra(~cellfun(@isempty, extra)), 1, [])];
        end
end
paths = cellfun(@(r) fullfile(base, r), rel, 'UniformOutput', false);
% The build hook, runtime and XCP name rule are common to both targets (LIB-001-1).
paths = [paths, fullfile(root, 'shared', {'xcp', fullfile('runtime', 'codegen')})];
% Both paths call dbcGenerator from dk_add_runtime.
% Reference: plans/20261224_110320_dbc-generator.md
paths{end + 1} = fullfile(root, 'tools', 'dbcGenerator');
% Personal Simulink tools, including arrangeSystem, live in the submodule.
paths{end + 1} = fullfile(root, 'tools', 'simulink_PersonalToolchainTools');
paths = regexprep(paths, '[\\/]$', '');
missing = paths(~cellfun(@isfolder, paths));
if ~isempty(missing)
    why = sprintf('folder %s is missing', missing{1});
    paths = {};
    return
end
ok = true;
why = '';
end


function dk_update_submodules(root)
% Purpose: Check out the git submodules (third_party, tools) the targets build against.
% Rationale: A plain clone leaves submodule folders empty; init is the one entry point users run.
%   A missing git, a non-git folder or a failed update only warns, so init still works offline.
if ~isfile(fullfile(root, '.gitmodules'))
    return
end
[status, ~] = system('git --version');
if status ~= 0
    warning('devkit_MPC5744P:init:noGit', ...
        'git is not installed; submodules under %s were not updated.', root);
    return
end
[status, out] = system(sprintf('git -C "%s" submodule update --init --recursive', root));
if status ~= 0
    warning('devkit_MPC5744P:init:submoduleUpdate', ...
        'git submodule update failed in %s:\n%s', root, strtrim(out));
end
end
