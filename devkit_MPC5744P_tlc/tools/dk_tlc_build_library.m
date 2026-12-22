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
if nargin < 1
    outDir = fileparts(fileparts(mfilename('fullpath')));
end
validateattributes(outDir, {'char'}, {}, mfilename, 'outDir');
root = fileparts(fileparts(mfilename('fullpath')));
spec = jsondecode(fileread(fullfile(root, 'shared', 'blocks', 'devkit_blocks.json')));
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
    names = cellfun(@(p) p.name, allp, 'UniformOutput', false);
    set_param(h, 'FunctionName', ['sfun_dk5744p_' b.name], 'Parameters', strjoin(names, ','), ...
        'Tag', b.id, 'Description', sprintf('%s %s (%s)', b.id, b.title, b.hw_row));
    m = Simulink.Mask.create(h);
    m.Type = sprintf('%s %s', b.id, b.title);
    m.Description = sprintf('%s. Path A: S-Function %s with block TLC. Requirement %s.', ...
        b.title, ['sfun_dk5744p_' b.name], b.hw_row);
    m.Help = sprintf('web(fullfile(fileparts(which(''devkit_MPC5744P_tlc.slx'')), ''doc'', ''%s.html''))', b.name);
    for p = allp
        q = p{1};
        m.addParameter('Name', q.name, 'Prompt', sprintf('%s [%g, %g] %s', q.name, q.min, q.max, q.unit), ...
            'Type', 'edit', 'Value', num2str(q.default, 17), 'Evaluate', 'on', 'Tunable', 'off');
    end
    m.Display = sprintf('disp(''%s\\n%s'');', b.title, b.id);
end
set_param(lib, 'EnableLBRepository', 'on');
dk_save_r2018b(lib, libFile);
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
