function claims = collect(model)
% Purpose: List every physical resource claimed by Path B blocks in a model.
% Rationale: Claims are derived from the shared block interface description,
%   so Path A can produce the identical list for the same model (DP-009-1).
%   Board aliases are expanded to their pad or ADC channel, so an alias and its
%   pad are one resource (HW-02-1).
% Assumptions: The model is loaded. Blocks are found by their System class
%   in namespace devkit_MPC5744P_coder, including inside referenced libraries.
% Reference: Req: DP-009, DP-009-1, HW-02-1, plans/20261222_125823_path-b-system-object-target.md
arguments
    model (1,:) char
end
ifc = jsondecode(fileread(fullfile(devkit_MPC5744P_coder.DriverBlock.sharedRoot(), 'blocks', 'block_interfaces.json')));
blocks = ifc.blocks;
if ~iscell(blocks)
    blocks = num2cell(blocks);
end
ids = cellfun(@(b) b.id, blocks, 'UniformOutput', false);
found = find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', ...
    'MatchFilter', @Simulink.match.activeVariants, 'BlockType', 'MATLABSystem');
claims = struct('resource', {}, 'kind', {}, 'use', {}, 'value', {}, 'blockPath', {}, 'blockId', {});
for k = 1:numel(found)
    path = found{k};
    cls = get_param(path, 'System');
    if ~startsWith(cls, 'devkit_MPC5744P_coder.')
        continue
    end
    mc = meta.class.fromName(cls);
    id = mc.PropertyList(strcmp({mc.PropertyList.Name}, 'BlockId')).DefaultValue;
    b = blocks{strcmp(ids, id)};
    res = b.resources;
    if ~iscell(res)
        res = num2cell(res);
    end
    for r = 1:numel(res)
        c = res{r};
        [name, value] = describe(path, c);
        claims(end + 1) = struct('resource', name, 'kind', c.kind, 'use', c.use, ...
            'value', value, 'blockPath', path, 'blockId', id); %#ok<AGROW>
    end
end
end

function v = param(path, name)
v = get_param(path, name);
num = str2double(v);
if ~isnan(num)
    v = num;
elseif any(strcmp(v, {'on', 'true'}))
    v = 1;
elseif any(strcmp(v, {'off', 'false'}))
    v = 0;
end
end

function [name, value] = describe(path, c)
value = '';
p = c.param;
if ischar(p) && ~isempty(p)
    p = {p};
end
switch c.kind
    case 'pad'
        name = sprintf('pad:%d', devkit_MPC5744P_coder.DriverBlock.padIndex(param(path, p{1})));
    case 'alias'
        alias = c.prefix;
        if ~isempty(p)
            alias = [alias param(path, p{1})];
        end
        a = devkit_MPC5744P_coder.DriverBlock.boardAlias(alias);
        if strcmp(a.kind, 'adc')
            name = sprintf('adc:%d.%d', a.module, a.channel);
        else
            name = sprintf('pad:%d', devkit_MPC5744P_coder.DriverBlock.padIndex(a.pad));
        end
        value = alias;
    case 'adc'
        name = sprintf('adc:%d.%d', param(path, p{1}), param(path, p{2}));
    case {'pit', 'stm', 'uart-tx', 'uart-rx'}
        name = sprintf('%s:%d', c.kind, param(path, p{1}));
    case 'can-mailbox'
        name = sprintf('can%d.mb:%d', param(path, p{1}), param(path, p{2}));
    case 'can-id'
        name = sprintf('can%d.id:%X%s', param(path, p{1}), param(path, p{2}), repmat('x', 1, param(path, p{3})));
    case 'can-bitrate'
        name = sprintf('can%d.bitrate', param(path, p{1}));
        value = param(path, p{2});
    case 'uart-baud'
        name = sprintf('uart:%d.baud', param(path, p{1}));
        value = param(path, p{2});
    otherwise
        name = c.kind;
end
end
