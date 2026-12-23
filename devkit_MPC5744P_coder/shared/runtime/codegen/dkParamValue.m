function v = dkParamValue(blk, q)
% Purpose: Numeric value of block-spec parameter q on block blk, for either path's blocks.
% Rationale: Path A masks and config blocks compute <name>_v from a popup; Path B MATLAB System
%   blocks hold the dropdown label; edit fields hold an expression. The resource and config checks
%   read values through this one function so both paths expand the same claims (DP-009-1).
% Assumptions: q is a parameter entry of devkit_blocks.json (name, and options for dropdowns).
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
ws = get_param(blk, 'MaskWSVariables');
if ~isempty(ws) && any(strcmp({ws.Name}, [q.name '_v']))
    v = ws(strcmp({ws.Name}, [q.name '_v'])).Value;
    return
end
raw = get_param(blk, q.name);
if isfield(q, 'options') && ~isempty(q.options)
    o = q.options;
    if ~iscell(o)
        o = num2cell(o);
    end
    hit = cellfun(@(x) strcmp(x.label, raw), o);
    if any(hit)
        v = o{hit}.value;
        return
    end
end
v = slResolve(raw, blk);
end
