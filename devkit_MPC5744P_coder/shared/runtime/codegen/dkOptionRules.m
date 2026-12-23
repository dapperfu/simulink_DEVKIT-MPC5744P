function dkOptionRules(cfg, claims, spec)
% Purpose: Stop the build when a chosen config option rules out another block or setting.
% Rationale: Some settings only work together, and the rules belong in devkit_blocks.json beside
%   the options, not in code (HW-12-2). A chosen option may carry:
%     forbids:  resource kinds no block may claim while it is chosen (16 MHz IRC has no PLL0, so
%               ADC, FlexPWM, eTimer and SENT have no clock), with why for the message;
%     requires: settings of a config entry that must hold while it is chosen ({config, param,
%               value}; a DSPI rate the 8 MHz bridge clock cannot divide down to needs 160 MHz).
%   A required setting whose config block is absent takes that entry's default.
% Assumptions: cfg is dkConfigEmit's list of the model's config blocks (id, values, path); claims
%   come from dkResourceClaims; spec is dkConfigSpec() (options_ref resolved).
% Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
byId = containers.Map(cellfun(@(b) b.id, spec.cfg, 'UniformOutput', false), spec.cfg);
for k = 1:numel(cfg)
    b = byId(cfg(k).id);
    for q = asCell(b.params)
        o = chosen(q{1}, cfg(k).values.(q{1}.name));
        if isempty(o)
            continue
        end
        if isfield(o, 'forbids') && ~isempty(o.forbids)
            checkForbids(cfg(k), q{1}, o, claims);
        end
        if isfield(o, 'requires') && ~isempty(o.requires)
            for r = asCell(o.requires)
                checkRequires(cfg(k), q{1}, o, r{1}, cfg, spec);
            end
        end
    end
end
end

function checkForbids(c, q, o, claims)
kinds = cellstr(o.forbids);
for x = claims
    kind = strtok(x.resource, ':');
    if any(strcmp(kind, kinds))
        error('devkit_MPC5744P:config:clock', ...
            ['%s needs a clock that %s does not run: %s "%s" %s. Choose another %s, or ' ...
            'remove the block.'], x.blockPath, c.path, q.label, o.label, o.why, q.label);
    end
end
end

function checkRequires(c, q, o, r, cfg, spec)
e = spec.cfg{cellfun(@(b) strcmp(b.name, r.config), spec.cfg)};
p = asCell(e.params);
p = p{cellfun(@(x) strcmp(x.name, r.param), p)};
hit = cfg(strcmp({cfg.id}, e.id));
if isempty(hit)
    value = p.default;
    where = sprintf('the default with no %s block', e.title);
else
    value = hit(1).values.(r.param);
    where = hit(1).path;
end
if value ~= r.value
    need = chosen(p, r.value);
    have = chosen(p, value);
    error('devkit_MPC5744P:config:clock', ...
        '%s sets %s to "%s", which needs %s "%s"; it is "%s" (%s).', ...
        c.path, q.label, o.label, p.label, need.label, have.label, where);
end
end

function o = chosen(q, value)
% The option of setting q with the given value, or [] when q has no options.
o = [];
if ~isfield(q, 'options') || isempty(q.options)
    return
end
opts = asCell(q.options);
hit = opts(cellfun(@(x) x.value == value, opts));
if ~isempty(hit)
    o = hit{1};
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
