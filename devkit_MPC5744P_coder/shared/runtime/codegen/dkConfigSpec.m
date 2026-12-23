function spec = dkConfigSpec(raw)
% Purpose: The config-block part of devkit_blocks.json, ready for the build check, the edit-time
%   feedback and the library builders.
% Rationale: One loader resolves each parameter's options_ref against option_sets (the eTimer pad
%   lists come from the pin database) and indexes the I/O blocks by ID, so the three users agree.
% Assumptions: raw, when given, is devkit_blocks.json decoded by jsondecode.
% Constraints: spec.cfg is a row cell of config entries whose params are a row cell of structs that
%   all carry options; spec.io maps block ID to I/O block entry.
% Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-7, plans/20261223_003204_hal-peripheral-audit-fixes.md
if nargin < 1
    raw = jsondecode(fileread(fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), ...
        'blocks', 'devkit_blocks.json')));
end
cfg = asCell(raw.config_blocks);
for k = 1:numel(cfg)
    ps = asCell(cfg{k}.params);
    for i = 1:numel(ps)
        if isfield(ps{i}, 'options_ref') && ~isempty(ps{i}.options_ref)
            ps{i}.options = raw.option_sets.(ps{i}.options_ref);
        end
    end
    cfg{k}.params = ps;
end
io = asCell(raw.blocks);
spec = struct('cfg', {cfg}, 'io', containers.Map(cellfun(@(b) b.id, io, 'UniformOutput', false), io));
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
