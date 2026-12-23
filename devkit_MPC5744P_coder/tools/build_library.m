function libFile = build_library(outDir)
% Purpose: Generate devkit_MPC5744P_coder.slx from the shared block interface
%   description and the block ID map.
% Rationale: The library is generated, not hand edited, so block names, port
%   order and defaults always match the description both paths share (DP-004-1).
% Constraints: Fails if a block ID in the description has no class, or a class
%   has no entry in the description.
% Reference: Req: LIB-001, LIB-002, DP-002, DP-002-1, DP-004-1, plans/20261222_125823_path-b-system-object-target.md
if nargin < 1
    outDir = fileparts(fileparts(mfilename('fullpath')));
end
shared = devkit_MPC5744P_coder.DriverBlock.sharedRoot();
ifc = jsondecode(fileread(fullfile(shared, 'blocks', 'devkit_blocks.json')));
idmap = jsondecode(fileread(fullfile(shared, 'blocks', 'block_id_map.json')));
classes = devkit_MPC5744P_coder.blockClasses();
blocks = ifc.blocks;
if ~iscell(blocks)
    blocks = num2cell(blocks);
end
ids = cellfun(@(b) b.id, blocks, 'UniformOutput', false);
planned = ifc.planned_blocks;
if ~iscell(planned)
    planned = num2cell(planned);
end
% Planned blocks have classes but stay out of the library, as in Path A.
extra = setdiff(classes.keys, [ids(:); cellfun(@(b) b.id, planned(:), 'UniformOutput', false)]);
if ~isempty(extra)
    devkit_MPC5744P_coder.diag('unknownBlockId', strjoin(extra, ', '));
end
lib = 'devkit_MPC5744P_coder';
if bdIsLoaded(lib)
    close_system(lib, 0);
end
new_system(lib, 'Library');
closer = onCleanup(@() close_system(lib, 0));
set_param(lib, 'EnableLBRepository', 'on');
for k = 1:numel(blocks)
    b = blocks{k};
    if ~classes.isKey(b.id)
        devkit_MPC5744P_coder.diag('unknownBlockId', b.id);
    end
    entry = idmap.blocks(strcmp({idmap.blocks.id}, b.id));
    path = entry.coder;
    col = mod(k - 1, 4);
    row = floor((k - 1) / 4);
    add_block('simulink/User-Defined Functions/MATLAB System', path, 'System', classes(b.id), ...
        'Position', [40 + 220 * col, 40 + 120 * row, 190 + 220 * col, 110 + 120 * row]);
    params = b.params;
    if isempty(params)
        params = {};
    elseif ~iscell(params)
        params = num2cell(params);
    end
    params = [params(:); num2cell(ifc.common_params(:))];
    for p = 1:numel(params)
        % Dropdown parameters take the label of the default value.
        set_param(path, params{p}.name, devkit_MPC5744P_coder.DriverBlock.paramLabel(classes(b.id), params{p}.name, params{p}.default));
    end
    set_param(path, 'Description', sprintf('BlockId=%s; implementation=coder; HW=%s', b.id, b.hw_row));
    set_param(path, 'Tag', b.id);
end
% Module config blocks (HW-01-6): the same masked subsystems as Path A.
addpath(fullfile(shared, 'runtime', 'codegen'));
dkAddConfigBlocks(lib, ifc, ceil(numel(blocks) / 4));
% Edit-time configuration feedback on placed blocks (HW-01-8).
dkAddConfigCallbacks(lib, ifc);
libFile = fullfile(outDir, [lib '.slx']);
save_for_release(lib, libFile);
end
