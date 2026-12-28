function libFile = dk_tlc_build_library(outDir)
% Purpose: Build devkit_MPC5744P_tlc.slx from devkit_blocks.json with one masked S-Function per block.
% Rationale: The library is generated, not hand edited, so masks, defaults and block IDs always
%   match the shared interface description (DP-004-1) and the block ID map (DP-002-1).
% Assumptions: The S-Function MEX files are built (dk_tlc_build_mex).
% Constraints: Each block's Tag holds its stable block ID, used by rebinding and resource reports.
% Reference: Req: LIB-001, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: LIB-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-016-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: plans/20261222_155722_readable-mask-dropdowns.md (readable prompts, popups)
if nargin < 1
    outDir = fileparts(fileparts(mfilename('fullpath')));
end
validateattributes(outDir, {'char'}, {}, mfilename, 'outDir');
root = fileparts(fileparts(mfilename('fullpath')));
spec = dk_load_spec(fullfile(fileparts(root), 'shared', 'blocks', 'devkit_blocks.json'));
lib = 'devkit_MPC5744P_tlc';
libFile = fullfile(outDir, [lib '.slx']);
if bdIsLoaded(lib)
    close_system(lib, 0);
end
new_system(lib, 'Library');
cleanup = onCleanup(@() close_system(lib, 0));
common = spec.common_params;
for k = 1:numel(spec.blocks)
    b = spec.blocks(k);
    params = dk_list(b.params);
    allp = [params, dk_list(common)];
    col = mod(k - 1, 4);
    row = floor((k - 1) / 4);
    path = [lib '/' b.title];
    h = add_block('simulink/User-Defined Functions/S-Function', path, ...
        'Position', [40 + 220 * col, 40 + 110 * row, 190 + 220 * col, 100 + 110 * row]);
    opts = cellfun(@(p) dk_options(p, spec.option_sets), allp, 'UniformOutput', false);
    % A popup gives its 1-based index, and a CAN ID may be a '0x..' string; the S-Function
    % gets the number through <name>_v.
    conv = cellfun(@(p, o) ~isempty(o) || isCanId(p), allp, opts);
    names = cellfun(@(p, c) [p.name repmat('_v', 1, c)], allp, num2cell(conv), 'UniformOutput', false);
    set_param(h, 'FunctionName', ['sfun_dk5744p_' b.name], 'Parameters', strjoin(names, ','), ...
        'Tag', b.id, 'Description', sprintf('%s %s (%s)', b.id, b.title, b.hw_row));
    m = Simulink.Mask.create(h);
    m.Type = sprintf('%s %s', b.id, b.title);
    plist = strjoin(cellfun(@dk_param_doc, allp, opts, 'UniformOutput', false), '\n');
    m.Description = sprintf('%s. Path A: S-Function %s with block TLC. Requirement %s.\n\nParameters:\n%s', ...
        b.title, ['sfun_dk5744p_' b.name], b.hw_row, plist);
    m.Help = sprintf('web(fullfile(fileparts(which(''devkit_MPC5744P_tlc.slx'')), ''doc'', ''%s.html''))', b.name);
    init = {};
    % Icon lines: title, id, then the settings dkBlockIcon picks from devkit_blocks.json
    % (plans/20261228_184925_can-id-input-and-config-icons.md).
    vals = {};
    for i = 1:numel(allp)
        q = allp{i};
        o = opts{i};
        if isempty(o)
            m.addParameter('Name', q.name, 'Prompt', q.label, ...
                'Type', 'edit', 'Value', dk_default_text(q), 'Evaluate', 'on', 'Tunable', 'off');
        else
            m.addParameter('Name', q.name, 'Prompt', q.label, 'Type', 'popup', ...
                'TypeOptions', {o.label}, 'Value', o([o.value] == q.default).label, ...
                'Evaluate', 'on', 'Tunable', 'off');
            init{end + 1} = sprintf('%s_v = %s; %s_v = %s_v(%s);', q.name, mat2str([o.value]), ...
                q.name, q.name, q.name); %#ok<AGROW>
        end
        vals{end + 1} = sprintf('''%s'', %s', q.name, names{i}); %#ok<AGROW>
    end
    for i = find(cellfun(@isCanId, allp))
        init{end + 1} = sprintf('%s_v = dkCanId(%s, %s, ''%s'', gcb);', allp{i}.name, ...
            allp{i}.name, extendedOf(allp), allp{i}.name); %#ok<AGROW> after extended_v is set
    end
    % Last init line, so every <name>_v it reads is already set.
    iconInit = sprintf(['dkIcon = strjoin([{''%s'', ''%s''}, cellstr(dkBlockIcon(gcbh, ' ...
        '''%s'', struct(%s)))], newline);'], b.title, b.id, b.name, strjoin(vals, ', '));
    init = [init, {iconInit}]; %#ok<AGROW> one line per parameter, then the icon line
    m.Initialization = strjoin(init, newline);
    m.Display = 'disp(dkIcon);';
end
% Module config blocks (HW-01-6), after the I/O blocks.
addpath(fullfile(fileparts(root), 'shared', 'runtime', 'codegen'));
cfgSpec = jsondecode(fileread(fullfile(fileparts(root), 'shared', 'blocks', 'devkit_blocks.json')));
dkAddConfigBlocks(lib, cfgSpec, ceil(numel(spec.blocks) / 4));
% Edit-time configuration feedback on placed blocks (HW-01-8).
dkAddConfigCallbacks(lib, cfgSpec);
set_param(lib, 'EnableLBRepository', 'on');
dk_save_r2018a(lib, libFile);
end

function tf = isCanId(p)
% A parameter entered as a CAN ID (number, variable or '0x..' string).
tf = isfield(p, 'input') && strcmp(p.input, 'can_id');
end

function e = extendedOf(allp)
% Mask expression of the frame format that bounds a CAN ID: extended_v, or 29-bit if none.
e = '1';
if any(cellfun(@(p) strcmp(p.name, 'extended'), allp))
    e = 'extended_v';
end
end

function c = dk_list(s)
if isempty(s)
    c = {};
elseif iscell(s)
    c = reshape(s, 1, []);
else
    c = num2cell(reshape(s, 1, []));
end
end

function o = dk_options(p, sets)
% Options listed on the parameter, or a shared list named by options_ref; [] for an edit field.
if isfield(p, 'options')
    o = p.options;
elseif isfield(p, 'options_ref')
    o = sets.(p.options_ref);
else
    o = [];
end
if iscell(o)
    o = [o{:}];
end
end

function s = dk_param_doc(p, o)
% One help line per parameter: label and either its choices or its range.
if isempty(o)
    s = sprintf('  %s: %g..%g %s', p.label, p.min, p.max, p.unit);
else
    s = sprintf('  %s: %s', p.label, strjoin({o.label}, ', '));
end
if numel(s) > 160
    s = [s(1:157) '...'];
end
end

function v = dk_default_text(q)
% Purpose: Mask edit text for a parameter default.
% Rationale: A string parameter (XCP station ID) is entered quoted so the evaluated mask passes a char.
% Reference: Req: XCP-012, plans/20261222_154813_xcp-server-config-blocks.md
if strcmp(q.type, 'string')
    v = ['''' q.default ''''];
else
    v = num2str(q.default, 17);
end
end
