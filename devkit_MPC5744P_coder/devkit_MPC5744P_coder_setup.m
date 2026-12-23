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
if verLessThan('matlab', info.minVersion)
    devkit_MPC5744P_coder_diag('badRelease', version('-release'), ['R' info.minRelease ' or later']);
end
% Product check commented out at the user's request: it refused to run without an
% Embedded Coder license, which GRT-based builds such as examples/XCPTest do not need.
% for k = 1:size(info.products, 1)
%     if ~license('test', info.products{k, 2}) || isempty(ver(info.products{k, 3}))
%         devkit_MPC5744P_coder_diag('missingProduct', info.products{k, 1});
%     end
% end
required = {'+devkit_MPC5744P_coder/DriverBlock.m', 'shared/drivers/include/dk_hal.h', ...
    'shared/drivers/host/dk_hal_host.c', 'shared/drivers/target/dk_hal_mpc5744p.c', ...
    'shared/blocks/devkit_blocks.json', 'shared/blocks/block_id_map.json', 'shared/blocks/c/dk_blocks.c', ...
    'shared/blocks/c/dk_board.h', 'shared/xcp/+dk_xcp/identifier.m', 'src/dk_coder_release.c'};
for k = 1:numel(required)
    if ~isfile(fullfile(root, required{k}))
        devkit_MPC5744P_coder_diag('missingFile', fullfile(root, required{k}));
    end
end
% shared/xcp holds the shared A2L name rule (dk_xcp.identifier, XCP-004-1).
% shared/runtime/codegen holds the generated main template, runtime build hook
% and toolchain registration (DP-012).
folders = {root, fullfile(root, 'tools'), fullfile(root, 'shared', 'xcp'), ...
    fullfile(root, 'shared', 'runtime', 'codegen')};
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
