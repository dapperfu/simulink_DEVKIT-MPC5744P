function v = dkParamValue(blk, q)
% Purpose: Numeric value of block-spec parameter q on block blk, for either path's blocks.
% Rationale: Path A masks and config blocks compute <name>_v from a popup; Path B MATLAB System
%   blocks hold the dropdown label; edit fields hold an expression. The resource and config checks
%   read values through this one function so both paths expand the same claims (DP-009-1).
% Assumptions: q is a parameter entry of devkit_blocks.json (name, and options for dropdowns).
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-8, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
% The dropdown label is read first: inside a parameter callback the mask workspace (<name>_v) can
% still hold the previous value, while the label is already the new one.
raw = get_param(blk, q.name);
if isfield(q, 'options') && ~isempty(q.options)
    o = q.options;
    if ~iscell(o)
        o = num2cell(o);
    end
    hit = cellfun(@(x) strcmp(x.label, raw), o);
    if any(hit)
        v = o{find(hit, 1)}.value;
        return
    end
end
ws = get_param(blk, 'MaskWSVariables');
if ~isempty(ws) && any(strcmp({ws.Name}, [q.name '_v']))
    v = ws(strcmp({ws.Name}, [q.name '_v'])).Value;
    return
end
if isfield(q, 'input') && strcmp(q.input, 'can_id')
    v = canIdValue(raw, blk, q.name);
    return
end
v = slResolve(raw, blk);
end

function v = canIdValue(raw, blk, name)
% Purpose: Number of a CAN ID typed as a number, a variable or a '0x..' string.
% Rationale: slResolve does not evaluate a quoted literal, so a string is read directly; the
%   range against the frame format is checked by the block itself, so the 29-bit limit is used.
% Reference: plans/20261228_184925_can-id-input-and-config-icons.md
t = strtrim(raw);
if numel(t) >= 2 && any(t(1) == '''"') && t(end) == t(1)
    v = dkCanId(t(2:end - 1), 1, name, blk);
else
    v = dkCanId(slResolve(t, blk), 1, name, blk);
end
end
