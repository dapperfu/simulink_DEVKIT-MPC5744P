function ids = devkit_MPC5744P_coder_test_ids()
% Purpose: All public block IDs as a test parameter, read from the block ID map.
% Reference: Req: DP-002-1, plans/20261222_125823_path-b-system-object-target.md
file = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'shared', 'blocks', 'block_id_map.json');
m = jsondecode(fileread(file));
ids = cell2struct({m.blocks.id}, strrep({m.blocks.id}, '-', '_'), 2);
end
