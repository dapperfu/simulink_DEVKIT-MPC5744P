function newModel = rebind(model, target, outDir)
% Purpose: Make a copy of a model bound to the other target library.
% Rationale: Paired runs need the same model on both libraries. Blocks are
%   swapped by stable block ID from block_id_map.json; connections, mask values
%   and sample times are carried over because both libraries share parameter
%   names (DP-002, DP-002-1, DP-004-1). The source model is not modified.
% Constraints: The target library must be on the path.
% Reference: Req: DP-002, DP-002-1, ST-04, plans/20261222_125823_path-b-system-object-target.md
arguments
    model (1,:) char
    target (1,:) char {mustBeMember(target, {'tlc', 'coder'})}
    outDir (1,:) char = tempdir
end
load_system(model);
devkit_MPC5744P_coder.bindings(model);
idmap = jsondecode(fileread(fullfile(devkit_MPC5744P_coder.DriverBlock.sharedRoot(), 'blocks', 'block_id_map.json')));
newModel = sprintf('%s_%s', model, target);
newFile = fullfile(outDir, [newModel '.slx']);
if bdIsLoaded(newModel)
    close_system(newModel, 0);
end
save_system(model, newFile, 'BreakAllLinks', false, 'SaveDirtyReferencedModels', false);
load_system(newFile);
list = devkit_MPC5744P_coder.bindings(newModel);
for k = 1:numel(list)
    if strcmp(list(k).target, target)
        continue
    end
    entry = idmap.blocks(strcmp({idmap.blocks.id}, list(k).blockId));
    dlg = get_param(list(k).path, 'DialogParameters');
    names = fieldnames(dlg);
    values = cellfun(@(n) get_param(list(k).path, n), names, 'UniformOutput', false);
    replace_block(list(k).path, 'ReferenceBlock', get_param(list(k).path, 'ReferenceBlock'), entry.(target), 'noprompt');
    for p = 1:numel(names)
        set_param(list(k).path, names{p}, values{p});
    end
end
save_system(newModel);
end
