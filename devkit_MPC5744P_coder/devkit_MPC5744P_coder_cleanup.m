function devkit_MPC5744P_coder_cleanup(added)
% Purpose: Undo devkit_MPC5744P_coder_setup for this session.
% Rationale: Removes only the folders setup reported as added, so folders that
%   were on the path before setup stay (LIB-003-2).
% Reference: Req: LIB-003-2, plans/20261222_125823_path-b-system-object-target.md
if nargin < 1
    added = {};
end
current = strsplit(path, pathsep);
remove = added(ismember(added, current));
if ~isempty(remove)
    rmpath(remove{:});
end
end
