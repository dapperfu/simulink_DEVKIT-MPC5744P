function ids = devkit_MPC5744P_coder_test_ids(which)
% Purpose: Block IDs as a test parameter: library blocks from the block ID
%   map, or with 'planned' the interface-only planned blocks.
% Reference: Req: DP-002-1, DP-004-1, plans/20261222_125823_path-b-system-object-target.md
shared = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'shared', 'blocks');
if nargin > 0 && strcmp(which, 'planned')
    ifc = jsondecode(fileread(fullfile(shared, 'devkit_blocks.json')));
    p = ifc.planned_blocks;
    if iscell(p)
        list = cellfun(@(b) b.id, p, 'UniformOutput', false);
    else
        list = {p.id};
    end
else
    m = jsondecode(fileread(fullfile(shared, 'block_id_map.json')));
    list = {m.blocks.id};
end
ids = cell2struct(list, strrep(list, '-', '_'), 2);
end
