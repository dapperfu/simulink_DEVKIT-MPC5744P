function lines = dkBlockIcon(blk, blockName, vals)
% Purpose: Icon lines that show the settings of one placed block.
% Rationale: Every block with parameters shows its configuration so a printed diagram is
%   unambiguous. Which parameters show, and how, is data in devkit_blocks.json (icon_params,
%   icon, short); this function only applies it, for Path A masks, Path B System objects and the
%   config blocks alike.
% Assumptions: blockName is a block or config block name in devkit_blocks.json; vals holds each
%   parameter's evaluated value by name (a dropdown may give its value or its label); blk is the
%   block, used for the typed text of a CAN ID, or '' when unknown.
% Reference: plans/20261228_184925_can-id-input-and-config-icons.md
persistent spec
if isempty(spec)
    root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
    spec = jsondecode(fileread(fullfile(root, 'blocks', 'devkit_blocks.json')));
end
b = findBlock(spec, blockName);
params = b.params;
if ~iscell(params)
    params = num2cell(params);
end
names = cellfun(@(q) q.name, params, 'UniformOutput', false);
if isfield(b, 'icon_params')
    pick = cellstr(b.icon_params);
else
    pick = names;
end
lines = strings(1, 0);
for i = 1:numel(pick)
    q = params{strcmp(names, pick{i})};
    if isfield(q, 'options_ref')
        q.options = spec.option_sets.(q.options_ref);
    end
    if ~isfield(vals, q.name)
        continue
    end
    v = labelToValue(q, vals.(q.name));
    if isfield(q, 'input') && strcmp(q.input, 'can_id') && (ischar(v) || isstring(v))
        v = dkCanId(v, 1, q.name);   % a '0x..' string held by a Path B property
    end
    raw = '';
    if ~isempty(blk) && isfield(q, 'input')
        raw = get_param(blk, q.name);
    end
    s = dkIconLine(q, raw, v);
    if strlength(s) > 0
        lines(end + 1) = s; %#ok<AGROW> one line per shown parameter, few per block
    end
end
end

function b = findBlock(spec, name)
% The block, planned block or config block entry called name.
entries = [toCell(spec.blocks); toCell(spec.planned_blocks); toCell(spec.config_blocks)];
hit = cellfun(@(x) strcmp(x.name, name), entries);
if ~any(hit)
    error('devkit:icon:block', 'No block %s in devkit_blocks.json.', name);
end
b = entries{find(hit, 1)};
end

function c = toCell(s)
% Struct array or cell of structs as a column cell.
if iscell(s)
    c = s(:);
else
    c = num2cell(s(:));
end
end

function v = labelToValue(q, v)
% A dropdown given as its label (Path B property) becomes its value.
if (ischar(v) || isstring(v)) && isfield(q, 'options')
    o = toCell(q.options);
    hit = cellfun(@(x) strcmp(x.label, v), o);
    if any(hit)
        v = o{find(hit, 1)}.value;
    end
end
end
