function dkConfigFeedback(blk, event)
% Purpose: Show below an I/O block which module configuration it resolves to, and refresh every
%   dependent I/O block when a config block changes.
% Rationale: A linked block's dropdown options cannot be changed, so the module list cannot be
%   filtered (HW-01-8). The block annotation and foreground colour can be set without breaking the
%   library link, so the feedback goes there: "FlexCAN_0 · 500 kbit/s (FlexCanConfig)", or a
%   warning in orange when the module has no config block. Called from library block callbacks
%   (LoadFcn, InitFcn, CopyFcn, parameter callbacks, DeleteFcn, NameChangeFcn).
% Assumptions: Blocks carry their ID in Tag; devkit_blocks.json lists config_blocks with "uses"
%   naming the resource kind ("canmod") that I/O blocks claim as "<uses>:{<param>}".
% Constraints: event is "init" (InitFcn: also warns), "copy" (CopyFcn: may set the default
%   module), "delete" (DeleteFcn of a config block) or omitted. Nothing runs in a library, and a
%   setting is only written when it changes, so opening a model does not dirty it.
% Reference: Req: HW-01-8, plans/20261223_003204_hal-peripheral-audit-fixes.md
if nargin < 2
    event = "";
end
blk = getfullname(blk);
model = bdroot(blk);
if strcmp(get_param(model, 'BlockDiagramType'), 'library')
    return
end
spec = loadSpec();
id = get_param(blk, 'Tag');
cfgIdx = find(cellfun(@(b) strcmp(b.id, id), spec.cfg), 1);
if ~isempty(cfgIdx)
    % A config block changed, was added, renamed or is being deleted: refresh its dependents.
    gone = '';
    if event == "delete"
        gone = blk;
    end
    for d = dependents(model, spec, spec.cfg{cfgIdx})
        annotate(d{1}, spec, "", gone);
    end
    return
end
annotate(blk, spec, event, '');
end

function annotate(blk, spec, event, gone)
% Annotate one I/O block for every config block type it uses.
io = spec.io(get_param(blk, 'Tag'));
for c = spec.cfg
    b = c{1};
    q = claimParam(io, b.uses);
    if isempty(q)
        continue
    end
    model = bdroot(blk);
    found = configBlocks(model, b, gone);
    if event == "copy" && isscalar(found)
        setIfChanged(blk, q.name, ioLabel(q, found.instance));
    end
    inst = ioValue(blk, q);
    hit = found([found.instance] == inst);
    name = strtok(ioLabel(q, inst));
    if isempty(hit)
        text = sprintf('%s: no %s block', name, b.title);
        colour = 'orange';
        if event == "init"
            warning('devkit_MPC5744P:config:missingEdit', ...
                '%s uses %s, but the model has no %s block for it. Configured: %s.', ...
                blk, name, b.title, listFound(found, q));
        end
    else
        text = sprintf('%s · %s (%s)', name, hit(1).summary, get_param(hit(1).path, 'Name'));
        colour = 'black';
    end
    setIfChanged(blk, 'AttributesFormatString', strrep(text, newline, ' '));
    setIfChanged(blk, 'ForegroundColor', colour);
end
end

function s = listFound(found, q)
if isempty(found)
    s = 'none';
else
    s = strjoin(arrayfun(@(f) sprintf('%s (%s)', strtok(ioLabel(q, f.instance)), ...
        get_param(f.path, 'Name')), found, 'UniformOutput', false), ', ');
end
end

function found = configBlocks(model, b, gone)
% Config blocks of type b in the model, with instance number and a summary of the main setting.
found = struct('path', {}, 'instance', {}, 'summary', {});
for blk = reshape(find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', 'Tag', b.id), 1, [])
    if strcmp(blk{1}, gone)
        continue
    end
    ps = asCell(b.params);
    inst = optionValue(ps{cellfun(@(p) strcmp(p.name, b.instance), ps)}, get_param(blk{1}, b.instance));
    main = ps{find(~cellfun(@(p) strcmp(p.name, b.instance), ps), 1)};
    found(end + 1) = struct('path', blk{1}, 'instance', inst, ...
        'summary', get_param(blk{1}, main.name)); %#ok<AGROW> one entry per config block; few blocks.
end
end

function d = dependents(model, spec, b)
% I/O blocks in the model that claim the resource kind config block b provides.
d = {};
for blk = reshape(find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', ...
        'Regexp', 'on', 'Tag', '^DK-00\d\d$'), 1, [])
    tag = get_param(blk{1}, 'Tag');
    if isKey(spec.io, tag) && ~isempty(claimParam(spec.io(tag), b.uses))
        d{end + 1} = blk{1}; %#ok<AGROW> one entry per dependent block; few blocks.
    end
end
end

function q = claimParam(io, uses)
% The parameter of I/O block io that names the module of resource kind uses, or [] when none.
q = [];
for r = resourceList(io)
    tok = regexp(r{1}, ['^' uses ':\{(\w+)\}'], 'tokens', 'once');
    if ~isempty(tok)
        ps = asCell(io.params);
        q = ps{cellfun(@(p) strcmp(p.name, tok{1}), ps)};
        return
    end
end
end

function v = ioValue(blk, q)
v = optionValue(q, get_param(blk, q.name));
end

function v = optionValue(q, label)
% Option value for a dropdown label; Path A and Path B labels share the leading word (FlexCAN_0).
o = asCell(q.options);
hit = cellfun(@(x) strcmp(strtok(x.label), strtok(label)), o);
if any(hit)
    v = o{find(hit, 1)}.value;
else
    v = NaN;
end
end

function s = ioLabel(q, value)
o = asCell(q.options);
s = o{cellfun(@(x) x.value == value, o)}.label;
end

function setIfChanged(blk, name, value)
if ~strcmp(get_param(blk, name), value)
    set_param(blk, name, value);
end
end

function spec = loadSpec()
% devkit_blocks.json, cached until the file changes.
persistent cache stamp
file = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'blocks', 'devkit_blocks.json');
info = dir(file);
if isempty(cache) || stamp ~= info.datenum
    raw = jsondecode(fileread(file));
    io = asCell(raw.blocks);
    cache = struct('cfg', {asCell(raw.config_blocks)}, ...
        'io', containers.Map(cellfun(@(b) b.id, io, 'UniformOutput', false), io));
    stamp = info.datenum;
end
spec = cache;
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

function r = resourceList(b)
% Resource claims of block spec b as a row cell; a block without claims decodes as [].
if isempty(b.resources)
    r = {};
else
    r = reshape(cellstr(b.resources), 1, []);
end
end
