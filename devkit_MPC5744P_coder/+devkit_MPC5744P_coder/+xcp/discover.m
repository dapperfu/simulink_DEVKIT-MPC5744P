function inv = discover(model)
% Purpose: List every calibration and measurement selected in a model.
% Rationale: A calibration is a Simulink.Parameter (or subclass) that the
%   compiled model uses; a measurement is a source port with Test point on.
%   Nothing else is selected, and no XCP-specific block, prefix or storage
%   class is needed (XCP-001, XCP-002, XCP-003). Variable usage comes from the
%   compiled hierarchy, so referenced models, linked blocks, active variants
%   and workspace scoping are resolved by Simulink itself.
% Assumptions: The model and its references load; the model is compiled here
%   through Simulink.findVars.
% Reference: Req: XCP-001, XCP-002, XCP-003, XCP-004, plans/20261222_125823_path-b-system-object-target.md
model = char(model);
load_system(model);
inv = struct('kind', {}, 'id', {}, 'access', {}, 'name', {}, 'scope', {}, ...
    'modelPath', {}, 'users', {}, 'blockId', {}, 'port', {});
vars = Simulink.findVars(model, 'SearchMethod', 'compiled');
for k = 1:numel(vars)
    v = vars(k);
    value = getValue(v);
    if ~isa(value, 'Simulink.Parameter')
        continue
    end
    scope = scopeOf(v);
    inv(end + 1) = struct('kind', 'calibration', ... %#ok<AGROW>
        'id', devkit_MPC5744P_coder.xcp.identifier(nonEmpty({scope, v.Name})), ...
        'access', 'read-write', 'name', v.Name, 'scope', scope, 'modelPath', v.Source, ...
        'users', {v.Users}, 'blockId', '', 'port', 0);
end
% find_mdlrefs without MatchFilter (R2018b) lists inactive variants too; a
% test point there is still a selected object of that model.
models = find_mdlrefs(model);
for m = 1:numel(models)
    load_system(models{m});
    ports = find_system(models{m}, 'FindAll', 'on', 'FollowLinks', 'on', 'LookUnderMasks', 'all', ...
        'Type', 'port', 'PortType', 'outport', 'TestPoint', 'on');
    for p = 1:numel(ports)
        inv(end + 1) = measurement(models{m}, ports(p)); %#ok<AGROW>
    end
end
inv = disambiguate(inv);
end

function v = getValue(var)
switch var.SourceType
    case 'model workspace'
        v = getVariable(get_param(var.Source, 'ModelWorkspace'), var.Name);
    case 'base workspace'
        v = evalin('base', var.Name);
    case 'data dictionary'
        d = Simulink.data.dictionary.open(var.Source);
        v = getValue(getEntry(getSection(d, 'Design Data'), var.Name));
    otherwise
        v = [];
end
end

function s = scopeOf(var)
% Model workspace names are scoped by their model; global names are not.
if strcmp(var.SourceType, 'model workspace')
    s = var.Source;
else
    s = '';
end
end

function c = nonEmpty(c)
c = c(~cellfun(@isempty, c));
end

function e = measurement(model, ph)
blk = get_param(ph, 'Parent');
port = get_param(ph, 'PortNumber');
label = get_param(ph, 'Name');
bid = blockIdOf(blk);
% A label is used when present; otherwise the block's stable identity:
% the DP-002-1 block ID plus SID for target blocks, the SID for others.
if isempty(label)
    parts = {model, bid, strrep(Simulink.ID.getSID(blk), ':', '_'), sprintf('out%d', port)};
else
    parts = {model, label};
end
e = struct('kind', 'measurement', 'id', devkit_MPC5744P_coder.xcp.identifier(nonEmpty(parts)), ...
    'access', 'read', 'name', label, 'scope', model, 'modelPath', blk, ...
    'users', {{blk}}, 'blockId', bid, 'port', port);
end

function bid = blockIdOf(blk)
bid = '';
if strcmp(get_param(blk, 'BlockType'), 'MATLABSystem')
    cls = get_param(blk, 'System');
    mc = meta.class.fromName(cls);
    if ~isempty(mc)
        p = mc.PropertyList(strcmp({mc.PropertyList.Name}, 'BlockId'));
        if ~isempty(p)
            bid = p.DefaultValue;
        end
    end
end
end

function inv = disambiguate(inv)
% Colliding labels fall back to the block identity, which is unique (XCP-004).
[~, ~, j] = unique({inv.id});
for d = find(accumarray(j(:), 1) > 1)'
    for k = find(j(:)' == d)
        if strcmp(inv(k).kind, 'measurement')
            sid = strrep(Simulink.ID.getSID(inv(k).modelPath), ':', '_');
            inv(k).id = devkit_MPC5744P_coder.xcp.identifier(nonEmpty( ...
                {inv(k).scope, inv(k).name, inv(k).blockId, sid, sprintf('out%d', inv(k).port)}));
        end
    end
end
[u, ~, j] = unique({inv.id});
if numel(u) ~= numel(inv)
    dup = u(accumarray(j(:), 1) > 1);
    error('devkit_MPC5744P:xcp:ambiguous', 'XCP identifier %s names more than one model object. Rename one of them.', dup{1});
end
end
