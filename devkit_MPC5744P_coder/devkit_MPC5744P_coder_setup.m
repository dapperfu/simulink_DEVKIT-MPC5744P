function added = devkit_MPC5744P_coder_setup()
% Purpose: Put the Path B target on the MATLAB path for this session only.
% Rationale: The root devkit_MPC5744P_init calls this for the 'coder' target.
%   Everything is located relative to this file, all checks run before the path
%   changes, and a repeated call adds nothing new (LIB-003).
% Constraints: No savepath, no model edits, no board access. Returns the folders
%   it added so devkit_MPC5744P_coder_cleanup can remove exactly those.
% Reference: Req: LIB-003, LIB-003-2, DP-012-1, DP-012-6, LIB-002, plans/20261222_125823_path-b-system-object-target.md
root = fileparts(mfilename('fullpath'));
info = devkit_MPC5744P_coder_support();
if ~any(strcmp(version('-release'), info.releases))
    devkit_MPC5744P_coder_diag('badRelease', version('-release'), strjoin(info.releases, ', '));
end
for k = 1:size(info.products, 1)
    if ~license('test', info.products{k, 2}) || isempty(ver(info.products{k, 3}))
        devkit_MPC5744P_coder_diag('missingProduct', info.products{k, 1});
    end
end
required = {'+devkit_MPC5744P_coder/DriverBlock.m', 'shared/drivers/include/dk_drivers.h', ...
    'shared/drivers/host/dk_host.c', 'shared/drivers/target/dk_target_mpc5744p.c', ...
    'shared/blocks/block_interfaces.json', 'shared/blocks/block_id_map.json', 'shared/board/board_map.json'};
for k = 1:numel(required)
    if ~isfile(fullfile(root, required{k}))
        devkit_MPC5744P_coder_diag('missingFile', fullfile(root, required{k}));
    end
end
folders = {root, fullfile(root, 'tools')};
current = strsplit(path, pathsep);
added = folders(~ismember(folders, current));
if ~isempty(added)
    addpath(added{:});
end
end

function devkit_MPC5744P_coder_diag(key, varargin)
% Raise through the namespace table once the root is known to exist.
devkit_MPC5744P_coder.diag(key, varargin{:});
end
