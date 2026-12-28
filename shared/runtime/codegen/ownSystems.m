function systems = ownSystems(model)
% Purpose: List a model or library and every subsystem whose diagram belongs to it.
% Rationale: A linked block's content belongs to its library, and a MATLAB Function
%   or chart is no block diagram, so neither is laid out or drawn with the model.
% Assumptions: The model is loaded.
subs = find_system(model, 'MatchFilter', @Simulink.match.allVariants, ...
    'LookUnderMasks', 'all', 'FollowLinks', 'off', 'BlockType', 'SubSystem');
keep = false(size(subs));
for k = 1:numel(subs)
    inside = find_system(subs{k}, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'Type', 'Block');
    keep(k) = strcmp(get_param(subs{k}, 'LinkStatus'), 'none') && ...
        strcmp(get_param(subs{k}, 'SFBlockType'), 'NONE') && numel(inside) > 1;
end
systems = [{model}; subs(keep)];
end
