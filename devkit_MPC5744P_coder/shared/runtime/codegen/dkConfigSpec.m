function spec = dkConfigSpec(raw)
% Purpose: The block entries of devkit_blocks.json, ready for the build checks, the edit-time
%   feedback and the library builders.
% Rationale: One loader resolves each parameter's options_ref against option_sets (pad lists, the
%   eTimer pad lists from the pin database) for config, I/O and planned blocks alike, and indexes
%   the I/O blocks by ID, so every reader turns a dropdown label into the same value.
% Assumptions: raw, when given, is devkit_blocks.json decoded by jsondecode.
% Constraints: spec.cfg and spec.planned are row cells of entries; spec.io maps block ID to I/O
%   block entry. Params are row cells of structs; options_ref is replaced by options.
% Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-7, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
if nargin < 1
    raw = jsondecode(fileread(fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), ...
        'blocks', 'devkit_blocks.json')));
end
cfg = resolve(asCell(raw.config_blocks), raw.option_sets);
io = resolve(asCell(raw.blocks), raw.option_sets);
spec = struct('cfg', {cfg}, 'io', containers.Map(cellfun(@(b) b.id, io, 'UniformOutput', false), io), ...
    'planned', {resolve(asCell(raw.planned_blocks), raw.option_sets)});
end

function entries = resolve(entries, sets)
% Give every parameter that names an option set (options_ref) that set's options.
for k = 1:numel(entries)
    ps = asCell(entries{k}.params);
    for i = 1:numel(ps)
        if isfield(ps{i}, 'options_ref') && ~isempty(ps{i}.options_ref)
            ps{i}.options = sets.(ps{i}.options_ref);
        end
    end
    entries{k}.params = ps;
end
end

function c = asCell(s)
if isempty(s)
    c = {};
elseif iscell(s)
    c = reshape(s, 1, []);
else
    c = num2cell(reshape(s, 1, []));
end
end
