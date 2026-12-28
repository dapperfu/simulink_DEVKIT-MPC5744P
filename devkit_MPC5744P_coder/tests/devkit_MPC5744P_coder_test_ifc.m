function b = devkit_MPC5744P_coder_test_ifc(blockId)
% Purpose: Return one block's entry from the shared interface description for tests.
% Reference: Req: DP-004-1, plans/20261222_125823_path-b-system-object-target.md
file = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'shared', 'blocks', 'devkit_blocks.json');
ifc = jsondecode(fileread(file));
blocks = ifc.blocks;
planned = ifc.planned_blocks;
if ~iscell(blocks)
    blocks = num2cell(blocks);
end
if ~iscell(planned)
    planned = num2cell(planned);
end
blocks = [blocks(:); planned(:)]';
b = blocks{cellfun(@(x) strcmp(x.id, blockId), blocks)};
end
