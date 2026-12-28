function dk_set_params(blk, varargin)
% Purpose: Set Path A block parameters from numeric values, as scripts and tests give them.
% Rationale: Fixed-choice parameters are popups that hold a label; this maps each
%   number to its label from devkit_blocks.json so callers need not know the labels.
% Constraints: A number with no matching choice raises devkit_MPC5744P:param:outOfRange.
% Reference: plans/20261222_155722_readable-mask-dropdowns.md
root = fileparts(fileparts(mfilename('fullpath')));
spec = dk_load_spec(fullfile(fileparts(root), 'shared', 'blocks', 'devkit_blocks.json'));
b = spec.blocks(strcmp({spec.blocks.id}, get_param(blk, 'Tag')));
% Parameters with and without a choice list decode as a cell of differing structs; keep one struct each.
params = b.params;
if ~iscell(params)
    params = num2cell(params);
end
pnames = cellfun(@(q) q.name, params, 'UniformOutput', false);
for k = 1:2:numel(varargin)
    name = varargin{k};
    value = varargin{k + 1};
    p = [];
    hit = strcmp(pnames, name);
    if any(hit)
        p = params{hit};
    end
    if ~isempty(p) && (isfield(p, 'options') || isfield(p, 'options_ref'))
        if isfield(p, 'options') && ~isempty(p.options)
            o = p.options;
        else
            o = spec.option_sets.(p.options_ref);
        end
        if iscell(o)
            o = [o{:}];
        end
        v = str2double(string(value));
        hit = [o.value] == v;
        if ~any(hit)
            error('devkit_MPC5744P:param:outOfRange', 'devkit_MPC5744P:param:outOfRange: %s = %g is not one of the choices.', name, v);
        end
        value = o(hit).label;
    end
    set_param(blk, name, char(string(value)));
end
end
