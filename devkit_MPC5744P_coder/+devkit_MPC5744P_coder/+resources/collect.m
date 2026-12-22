function claims = collect(model)
% Purpose: List every physical resource claimed by Path B blocks in a model.
% Rationale: Claims are expanded from the resource templates in the shared
%   description (for example 'pad:{pad}' or 'canbitrate:{module}={bitrate}'),
%   so Path A derives the identical list for the same model (DP-009-1). Board
%   aliases are resolved through shared/blocks/c/dk_board.h, so an alias and its
%   pad are one resource (HW-02-1). A template with '=' is shared: several
%   owners are allowed only when every value agrees.
% Assumptions: The model is loaded.
% Reference: Req: DP-009, DP-009-1, HW-02-1, plans/20261222_125823_path-b-system-object-target.md
model = char(model);
shared = devkit_MPC5744P_coder.DriverBlock.sharedRoot();
ifc = jsondecode(fileread(fullfile(shared, 'blocks', 'devkit_blocks.json')));
blocks = ifc.blocks;
planned = ifc.planned_blocks;
if ~iscell(blocks)
    blocks = num2cell(blocks);
end
if ~iscell(planned)
    planned = num2cell(planned);
end
blocks = [blocks(:); planned(:)]';
ids = cellfun(@(b) b.id, blocks, 'UniformOutput', false);
board = boardAliases(fullfile(shared, 'blocks', 'c', 'dk_board.h'));
found = find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', 'BlockType', 'MATLABSystem');
claims = struct('resource', {}, 'shared', {}, 'value', {}, 'blockPath', {}, 'blockId', {});
for k = 1:numel(found)
    path = found{k};
    cls = get_param(path, 'System');
    if ~strncmp(cls, 'devkit_MPC5744P_coder.', 22)
        continue
    end
    mc = meta.class.fromName(cls);
    id = mc.PropertyList(strcmp({mc.PropertyList.Name}, 'BlockId')).DefaultValue;
    b = blocks{strcmp(ids, id)};
    res = cellstr(b.resources);
    for r = 1:numel(res)
        t = expand(res{r}, path);
        parts = strsplit(t, '=');
        name = resolve(parts{1}, board);
        value = '';
        if numel(parts) > 1
            value = parts{2};
        end
        claims(end + 1) = struct('resource', name, 'shared', numel(parts) > 1, ... %#ok<AGROW>
            'value', value, 'blockPath', path, 'blockId', id);
    end
end
end

function t = expand(template, path)
t = template;
tok = regexp(template, '\{(\w+)\}', 'tokens');
for i = 1:numel(tok)
    v = devkit_MPC5744P_coder.DriverBlock.paramValue(get_param(path, 'System'), tok{i}{1}, get_param(path, tok{i}{1}));
    t = strrep(t, ['{' tok{i}{1} '}'], sprintf('%d', v));
end
end

function m = boardAliases(headerFile)
txt = fileread(headerFile);
d = regexp(txt, '#define\s+DK_BOARD_(\w+)\s+(\d+)U', 'tokens');
m = containers.Map();
for i = 1:numel(d)
    m(d{i}{1}) = str2double(d{i}{2});
end
end

function name = resolve(name, board)
colors = {'RED', 'GREEN', 'BLUE'};
tok = regexp(name, '^pad:board\.led\.(\d+)$', 'tokens', 'once');
if ~isempty(tok)
    name = sprintf('pad:%d', board(['LED_' colors{str2double(tok{1}) + 1} '_PAD']));
    return
end
tok = regexp(name, '^pad:board\.sw\.(\d+)$', 'tokens', 'once');
if ~isempty(tok)
    name = sprintf('pad:%d', board(sprintf('SW%d_PAD', str2double(tok{1}) + 1)));
    return
end
if strcmp(name, 'adcch:board.pot')
    name = sprintf('adcch:%d.%d', board('POT_ADC_MODULE'), board('POT_ADC_CH'));
end
end
