function s = dkIconLine(q, raw, value)
% Purpose: One block icon line for parameter q, so a block shows its setting.
% Rationale: Both paths and the config blocks print settings the same way, from the data in
%   devkit_blocks.json: a dropdown shows its option's 'short' text or its label up to ' (';
%   a number with an 'icon' format shows sprintf(icon, value); a can_id typed as a variable
%   also shows the variable name, e.g. "ID kId (0x21A)".
% Assumptions: q is a parameter entry of devkit_blocks.json; raw is the text typed in the dialog
%   ('' when unknown); value is the dropdown value, the number, or the char of a string parameter.
% Reference: plans/20261228_184925_can-id-input-and-config-icons.md
s = "";
o = [];
if isfield(q, 'options')
    o = q.options;
    if ~iscell(o)
        o = num2cell(o);
    end
end
if ~isempty(o)
    hit = find(cellfun(@(x) isequal(x.value, value), o), 1);
    if isempty(hit)
        return
    end
    x = o{hit};
    if isfield(x, 'short')
        s = string(x.short);
    else
        s = string(regexprep(x.label, ' \(.*$', ''));
    end
elseif isfield(q, 'icon')
    if ischar(value) || isstring(value)
        s = string(sprintf(q.icon, char(value)));
    else
        s = string(sprintf(q.icon, double(value)));
    end
    if isfield(q, 'input') && strcmp(q.input, 'can_id') && isvarname(strtrim(char(raw)))
        % "ID 0x%03X" -> "ID kId (0x21A)": prefix, variable name, formatted value.
        k = strfind(q.icon, '0x%');
        if isempty(k)
            k = strfind(q.icon, '%');
        end
        prefix = q.icon(1:k(1) - 1);
        s = string(sprintf('%s%s (%s)', prefix, strtrim(char(raw)), ...
            sprintf(q.icon(k(1):end), double(value))));
    end
end
end
