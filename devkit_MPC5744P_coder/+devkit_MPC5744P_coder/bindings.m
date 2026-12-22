function b = bindings(model)
% Purpose: List every devkit library block in a model with its target library
%   and stable block ID, and reject a model bound to both libraries.
% Rationale: Library selection decides the implementation (DP-002); a model
%   that mixes them would build half of each path, so it is refused with the
%   offending block paths.
% Reference: Req: DP-002, DP-002-1, plans/20261222_125823_path-b-system-object-target.md
arguments
    model (1,:) char
end
idmap = jsondecode(fileread(fullfile(devkit_MPC5744P_coder.DriverBlock.sharedRoot(), 'blocks', 'block_id_map.json')));
blocks = find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'off', ...
    'MatchFilter', @Simulink.match.allVariants, 'LinkStatus', 'resolved');
b = struct('path', {}, 'target', {}, 'blockId', {});
for k = 1:numel(blocks)
    ref = get_param(blocks{k}, 'ReferenceBlock');
    hitT = strcmp({idmap.blocks.tlc}, ref);
    hitC = strcmp({idmap.blocks.coder}, ref);
    if any(hitT)
        b(end + 1) = struct('path', blocks{k}, 'target', 'tlc', 'blockId', idmap.blocks(hitT).id); %#ok<AGROW>
    elseif any(hitC)
        b(end + 1) = struct('path', blocks{k}, 'target', 'coder', 'blockId', idmap.blocks(hitC).id); %#ok<AGROW>
    elseif startsWith(ref, {'devkit_MPC5744P_tlc/', 'devkit_MPC5744P_coder/'})
        devkit_MPC5744P_coder.diag('unknownBlockId', blocks{k});
    end
end
targets = unique({b.target});
if numel(targets) > 1
    tlc = {b(strcmp({b.target}, 'tlc')).path};
    devkit_MPC5744P_coder.diag('mixedBinding', model, strjoin(tlc, ', '));
end
end
