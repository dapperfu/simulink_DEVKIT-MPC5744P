function committed = dkCommitRtw(rtw, model)
% Purpose: Commit a model's exported build folder as source to the git
%   repository that holds it, just before the build runs.
% Rationale: Each code generation then leaves one reviewable commit of the
%   source the build compiles. git add honours every .gitignore, so build
%   outputs (the folder's own .gitignore, dkExportCopy) stay out.
% Assumptions: Called from dk_add_runtime after dkExportBuild. git is on the
%   PATH and the repository has a user.name and user.email.
% Constraints: Commits only paths inside rtw, whatever else is staged. Does
%   nothing outside a repository, for an ignored folder, or with no change.
% Reference: Req: DP-012-11
committed = false;
[status, top] = git(rtw, 'rev-parse --show-toplevel', false);
if status ~= 0
    return
end
top = strtrim(top);
rel = relative(top, rtw);
if git(top, sprintf('check-ignore -q -- "%s"', rel), false) == 0
    return
end
git(top, sprintf('add -A -- "%s"', rel), true);
if git(top, sprintf('diff --cached --quiet -- "%s"', rel), false) == 0
    return
end
msg = sprintf('Generate %s source into %s.', model, rel);
git(top, sprintf('commit -q -m "%s" -- "%s"', msg, rel), true);
committed = true;
end

function [status, out] = git(folder, args, mustPass)
% Run git in folder; with mustPass, fail with git's own output.
host = dkHost();
[status, out] = system(sprintf('git --no-pager -C "%s" %s < %s', folder, args, host.null));
if mustPass && status ~= 0
    error('devkit_MPC5744P:commit:git', 'git %s failed in %s:\n%s', args, folder, out);
end
end

function rel = relative(top, folder)
% folder relative to the repository top, with / separators.
top = char(java.io.File(top).getCanonicalPath());
folder = char(java.io.File(folder).getCanonicalPath());
rel = strrep(folder(numel(top) + 2:end), filesep, '/');
if isempty(rel)
    rel = '.';
end
end
