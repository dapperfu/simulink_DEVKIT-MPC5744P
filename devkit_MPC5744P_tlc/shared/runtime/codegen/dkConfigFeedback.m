function dkConfigFeedback(blk, event)
% Purpose: Show below each devkit block which module configuration it resolves to and any pin or
%   resource it shares with another block, and refresh the whole model when any of them changes.
% Rationale: A linked block's dropdown options cannot be changed, so the module list cannot be
%   filtered (HW-01-8). The block annotation and foreground colour can be set without breaking the
%   library link, so the feedback goes there: "FlexCAN_0 · 500 kbit/s (FlexCanConfig)", and in
%   orange "FlexCAN_0: no FlexCAN Config block" or "PB0 also FlexCAN_0 TX in can". A clash involves
%   two blocks, so every call relabels every devkit block from one dkResourceClaims pass, the same
%   claims the build's pin interlock rejects (HW-01-4). Called from library block callbacks
%   (LoadFcn, InitFcn, CopyFcn, parameter callbacks, DeleteFcn, NameChangeFcn).
% Assumptions: Blocks carry their ID in Tag; devkit_blocks.json lists config_blocks with "uses"
%   naming the resource kind ("canmod") that I/O blocks claim as "<uses>:{<param>}", a fixed
%   "<uses>:<n>" or a board alias that dkResourceClaims resolves.
% Constraints: event is "init" (InitFcn: also warns for this block), "copy" (CopyFcn: may set the
%   default module), "delete" (DeleteFcn: the block no longer counts) or omitted. Nothing runs in a
%   library, and a setting is only written when it changes, so opening a model does not dirty it.
%   While a parameter cannot be evaluated (an undefined variable), pin lines are left out.
% Reference: Req: HW-01-8, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-03-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
if nargin < 2
    event = "";
end
blk = getfullname(blk);
model = bdroot(blk);
if strcmp(get_param(model, 'BlockDiagramType'), 'library')
    return
end
spec = loadSpec();
gone = '';
if event == "delete"
    gone = blk;
end
if event == "copy" && isKey(spec.io, get_param(blk, 'Tag'))
    setDefaultModule(blk, spec);
end
claims = modelClaims(model, gone);
for b = reshape(find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', ...
        'Regexp', 'on', 'Tag', '^DK-\d{4}$'), 1, [])
    if strcmp(b{1}, gone)
        continue
    end
    warn = event == "init" && strcmp(b{1}, blk);
    [lines, bad] = configLines(b{1}, spec, gone, warn, claims);
    clash = clashLines(b{1}, claims);
    if warn && ~isempty(clash)
        warning('devkit_MPC5744P:resource:conflictEdit', '%s shares a pin or resource: %s.', ...
            b{1}, strjoin(clash, '; '));
    end
    colour = 'black';
    if bad || ~isempty(clash)
        colour = 'orange';
    end
    setIfChanged(b{1}, 'AttributesFormatString', strjoin(strrep([lines, clash], newline, ' '), '\\n'));
    setIfChanged(b{1}, 'ForegroundColor', colour);
end
end

function claims = modelClaims(model, gone)
% All claims of the model without the block being deleted; none while a value cannot be resolved.
try
    claims = dkResourceClaims(model);
catch
    claims = struct('resource', {}, 'shared', {}, 'value', {}, 'blockPath', {}, 'blockId', {}, 'pad', {});
end
claims = claims(~strcmp({claims.blockPath}, gone));
end

function lines = clashLines(blk, claims)
% One line per pad or resource this block shares incompatibly with another block, naming what the
% other block puts there: "PB0 also FlexCAN_0 TX in can", "pit:1 also claimed by Pit2".
lines = {};
mine = claims(strcmp({claims.blockPath}, blk));
for a = mine
    for b = claims(strcmp({claims.resource}, a.resource) & ~strcmp({claims.blockPath}, blk))
        if a.shared && b.shared && strcmp(a.value, b.value)
            continue
        end
        if isempty(a.pad)
            t = sprintf('%s also claimed by %s', a.resource, get_param(b.blockPath, 'Name'));
        elseif b.shared
            t = sprintf('%s also %s in %s', a.pad, b.value, get_param(b.blockPath, 'Name'));
        else
            t = sprintf('%s also used by %s', a.pad, get_param(b.blockPath, 'Name'));
        end
        lines = [lines, {t}]; %#ok<AGROW> one line per clash; few clashes.
    end
end
lines = unique(lines, 'stable');
end

function setDefaultModule(blk, spec)
% A copied I/O block takes the module of the model's only config block of its kind, if there is one.
io = spec.io(get_param(blk, 'Tag'));
for u = unique(cellfun(@(b) b.uses, spec.cfg, 'UniformOutput', false))
    q = claimParam(io, u{1});
    if isempty(q)
        continue
    end
    found = configBlocks(bdroot(blk), spec.cfg(cellfun(@(x) strcmp(x.uses, u{1}), spec.cfg)), '');
    if isscalar(found)
        setIfChanged(blk, q.name, ioLabel(q, found.instance));
    end
end
end

function [lines, bad] = configLines(blk, spec, gone, warn, claims)
% The config line of an I/O block for every resource kind it takes from config blocks, and whether
% any of them is a warning (no config block, or a needed setting left at "Not used"). The module
% comes from the block's resolved claims, so a block with a fixed module (the potentiometer on
% ADC_1) is checked like one with a module dropdown.
lines = {};
bad = false;
tag = get_param(blk, 'Tag');
if ~isKey(spec.io, tag)
    return
end
io = spec.io(tag);
mine = {claims(strcmp({claims.blockPath}, blk)).resource};
for u = unique(cellfun(@(b) b.uses, spec.cfg, 'UniformOutput', false))
    tok = regexp(mine, ['^' u{1} ':(\d+)$'], 'tokens', 'once');
    tok = tok(~cellfun(@isempty, tok));
    if isempty(tok)
        continue
    end
    group = spec.cfg(cellfun(@(x) strcmp(x.uses, u{1}), spec.cfg));
    found = configBlocks(bdroot(blk), group, gone);
    inst = str2double(tok{1}{1});
    hit = found([found.instance] == inst);
    b = ownerOf(group, inst);
    q = instanceParam(b);
    name = strtok(ioLabel(q, inst));
    unset = '';
    if ~isempty(hit)
        unset = unsetSetting(blk, io, b, hit(1).path);
    end
    if isempty(hit)
        lines{end + 1} = sprintf('%s: no %s block', name, b.title); %#ok<AGROW> one line per kind.
        bad = true;
        if warn
            warning('devkit_MPC5744P:config:missingEdit', ...
                '%s uses %s, but the model has no %s block for it. Configured: %s.', ...
                blk, name, b.title, listFound(found, q));
        end
    elseif ~isempty(unset)
        lines{end + 1} = sprintf('%s: %s not set (%s)', name, unset, get_param(hit(1).path, 'Name')); %#ok<AGROW>
        bad = true;
        if warn
            warning('devkit_MPC5744P:config:unsetEdit', '%s needs "%s" set on %s.', blk, unset, hit(1).path);
        end
    else
        lines{end + 1} = sprintf('%s · %s (%s)', name, hit(1).summary, get_param(hit(1).path, 'Name')); %#ok<AGROW>
    end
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

function found = configBlocks(model, group, gone)
% Config blocks of the entries in group, with instance number and a summary of the main setting
% (its label up to any parenthesis: "500 kbit/s", "160 MHz").
found = struct('path', {}, 'instance', {}, 'summary', {});
for g = group
    b = g{1};
    for blk = reshape(find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', 'Tag', b.id), 1, [])
        if strcmp(blk{1}, gone)
            continue
        end
        ps = asCell(b.params);
        inst = optionValue(ps{cellfun(@(p) strcmp(p.name, b.instance), ps)}, get_param(blk{1}, b.instance));
        main = ps{find(~cellfun(@(p) strcmp(p.name, b.instance), ps), 1)};
        found(end + 1) = struct('path', blk{1}, 'instance', inst, 'summary', ...
            strtrim(regexprep(get_param(blk{1}, main.name), '\(.*$', ''))); %#ok<AGROW> one entry per config block; few blocks.
    end
end
end

function q = instanceParam(b)
% The instance parameter of config entry b (its options name the instances: "ADC_1").
ps = asCell(b.params);
q = ps{cellfun(@(p) strcmp(p.name, b.instance), ps)};
end

function b = ownerOf(group, inst)
% The entry of group that configures instance inst (the first one if none does).
b = group{1};
for g = group
    ps = asCell(g{1}.params);
    if any(cellfun(@(x) x.value == inst, asCell(ps{cellfun(@(p) strcmp(p.name, g{1}.instance), ps)}.options)))
        b = g{1};
        return
    end
end
end

function s = unsetSetting(blk, io, b, cfgPath)
% Label of a needed_by setting of config block cfgPath left at its first option for this I/O block.
s = '';
for q = asCell(b.params)
    p = q{1};
    if ~isfield(p, 'needed_by') || isempty(p.needed_by)
        continue
    end
    ps = asCell(io.params);
    sel = ps{cellfun(@(x) strcmp(x.name, p.needed_by.param), ps)};
    if ioValue(blk, sel) ~= p.needed_by.value
        continue
    end
    o = asCell(p.options);
    if strcmp(get_param(cfgPath, p.name), o{1}.label)
        s = p.label;
        return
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
% Option value for a dropdown label: an exact match, else the leading word, which Path A and Path B
% labels share for instances (FlexCAN_0 against "FlexCAN_0 (PB0 TX, PB1 RX)").
o = asCell(q.options);
hit = cellfun(@(x) strcmp(x.label, label), o);
if ~any(hit)
    hit = cellfun(@(x) strcmp(strtok(x.label), strtok(label)), o);
end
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
    cache = dkConfigSpec(jsondecode(fileread(file)));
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
