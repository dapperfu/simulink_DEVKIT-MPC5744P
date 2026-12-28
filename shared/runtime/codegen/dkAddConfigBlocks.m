function dkAddConfigBlocks(lib, spec, row0)
% Purpose: Add one masked config block per entry of spec.config_blocks to a block library.
% Rationale: Config blocks generate no code (dkConfigEmit reads them at build time), so both
%   paths use the same empty masked subsystem and this one builder (HW-01-6). Every setting is a
%   dropdown with readable labels such as "500 kbit/s"; the mask computes <name>_v (HW-01-7).
% Assumptions: spec is devkit_blocks.json decoded by jsondecode; row0 is the first free library row.
%   Entries sharing a cname (eTimer_0..2 Config) each become their own library block.
% Reference: Req: HW-01-6, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-7, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
%   A setting with a single option (Clock Config's MC_CGM instance) is no choice, so it is hidden.
blocks = dkConfigSpec(spec).cfg;   % options_ref resolved
for k = 1:numel(blocks)
    b = blocks{k};
    col = mod(k - 1, 4);
    row = row0 + floor((k - 1) / 4);
    path = [lib '/' b.title];
    h = add_block('built-in/SubSystem', path, ...
        'Position', [40 + 220 * col, 40 + 120 * row, 190 + 220 * col, 110 + 120 * row]);
    set_param(h, 'Tag', b.id, 'Description', sprintf('%s %s (%s)', b.id, b.title, b.hw_row));
    m = Simulink.Mask.create(h);
    m.Type = sprintf('%s %s', b.id, b.title);
    if isfield(b, 'doc')
        m.Description = b.doc;   % an entry whose rules differ (Clock Config is optional)
    else
        m.Description = sprintf(['%s: module-wide settings for one %s instance. Place one per ' ...
            'instance that the model uses; the build stops if an instance has none or two. ' ...
            'Generates no code.'], b.title, b.title);
    end
    params = b.params;
    if ~iscell(params)
        params = num2cell(params);
    end
    init = {};
    for i = 1:numel(params)
        q = params{i};
        o = q.options;
        if iscell(o)   % options with rules (claims, requires) carry extra fields
            o = cellfun(@(x) struct('value', x.value, 'label', x.label), o);
        end
        m.addParameter('Name', q.name, 'Prompt', q.label, 'Type', 'popup', ...
            'TypeOptions', {o.label}, 'Value', o([o.value] == q.default).label, ...
            'Evaluate', 'on', 'Tunable', 'off', 'Visible', onOff(numel(o) > 1));
        init{end + 1} = sprintf('%s_v = %s; %s_v = %s_v(%s);', q.name, mat2str([o.value]), ...
            q.name, q.name, q.name); %#ok<AGROW> one line per parameter
    end
    % Icon: title, id, then the settings, e.g. ADC_0 | 80 MHz
    % (plans/20261228_184925_can-id-input-and-config-icons.md).
    vals = strjoin(cellfun(@(q) sprintf('''%s'', %s_v', q.name, q.name), params, ...
        'UniformOutput', false), ', ');
    init{end + 1} = sprintf(['dkIcon = strjoin([{''%s'', ''%s''}, cellstr(dkBlockIcon(gcbh, ' ...
        '''%s'', struct(%s)))], newline);'], b.title, b.id, b.name, vals); %#ok<AGROW> last line
    m.Initialization = strjoin(init, newline);
    m.Display = 'disp(dkIcon);';
end
end

function s = onOff(tf)
% Mask property value for a logical.
s = 'off';
if tf
    s = 'on';
end
end
