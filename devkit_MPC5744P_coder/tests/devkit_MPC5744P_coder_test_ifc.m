function b = devkit_MPC5744P_coder_test_ifc(blockId)
% Purpose: Return one block's entry from the shared interface description for tests.
% Reference: Req: DP-004-1, plans/20261222_125823_path-b-system-object-target.md
file = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'shared', 'blocks', 'block_interfaces.json');
ifc = jsondecode(fileread(file));
blocks = ifc.blocks;
if ~iscell(blocks)
    blocks = num2cell(blocks);
end
b = blocks{cellfun(@(x) strcmp(x.id, blockId), blocks)};
end
