function files = dk_tlc_generate_doc(outDir)
% Purpose: Generate one help page per block pair from devkit_blocks.json.
% Rationale: Paired blocks share one page (DP-016-1); generating it from the shared description
%   keeps ports, ranges and resources in the help identical to the implementation.
% Reference: Req: DP-016-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
if nargin < 1
    outDir = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'doc');
end
validateattributes(outDir, {'char'}, {}, mfilename, 'outDir');
root = fileparts(fileparts(mfilename('fullpath')));
spec = dk_load_spec(fullfile(fileparts(root), 'shared', 'blocks', 'devkit_blocks.json'));
if ~isfolder(outDir)
    mkdir(outDir);
end
files = {};
for b = reshape(spec.blocks, 1, [])
    h = {};
    h{end+1} = sprintf('<!DOCTYPE html><html><head><meta charset="utf-8"><title>%s</title></head><body>', b.title); %#ok<AGROW>
    h{end+1} = sprintf('<h1>%s (%s)</h1>', b.title, b.id); %#ok<AGROW>
    h{end+1} = sprintf('<p>Capability row %s. Path A: <code>sfun_dk5744p_%s</code> with block TLC. Path B: the matching System object block. Both call <code>dk_blk_%s_init/_step</code>.</p>', b.hw_row, b.name, b.name); %#ok<AGROW>
    h{end+1} = dk_table('Inputs', b.inputs, {'name', 'type', 'dims', 'unit'}); %#ok<AGROW>
    h{end+1} = dk_table('Outputs', b.outputs, {'name', 'type', 'dims', 'unit'}); %#ok<AGROW>
    h{end+1} = dk_table('Parameters', [dk_list(b.params), dk_list(spec.common_params)], {'name', 'type', 'default', 'min', 'max', 'unit'}); %#ok<AGROW>
    h{end+1} = sprintf('<h2>Sample time</h2><p>Parameter sample_time: -1 inherits, otherwise a positive discrete period. Parameters are not tunable.</p>'); %#ok<AGROW>
    if isempty(b.resources)
        h{end+1} = '<h2>Resources claimed</h2><p>None.</p>'; %#ok<AGROW>
    else
        h{end+1} = sprintf('<h2>Resources claimed</h2><p><code>%s</code></p>', strjoin(cellstr(b.resources), '</code>, <code>')); %#ok<AGROW>
    end
    h{end+1} = sprintf('<h2>Status output</h2><p>%s</p>', spec.status_doc); %#ok<AGROW>
    h{end+1} = '<h2>Simulation limitations</h2><p>Simulation and host SIL use the deterministic host driver model: inputs come from the dkvec stimulus file named by DK_HOST_STIM and driver calls are written to DK_HOST_TRACE. No electrical or timing behavior is modeled.</p>'; %#ok<AGROW>
    h{end+1} = sprintf('<h2>Requirements</h2><p>%s, DP-001, DP-004, DP-016-1</p></body></html>', b.hw_row); %#ok<AGROW>
    f = fullfile(outDir, [b.name '.html']);
    fid = fopen(f, 'w');
    fwrite(fid, strjoin(h, newline));
    fclose(fid);
    files{end+1} = f; %#ok<AGROW>
end
end

function s = dk_table(caption, items, cols)
items = dk_list(items);
if isempty(items)
    s = sprintf('<h2>%s</h2><p>None.</p>', caption);
    return
end
rows = cellfun(@(it) ['<tr>' strjoin(cellfun(@(c) ['<td>' dk_str(it.(c)) '</td>'], cols, 'UniformOutput', false), '') '</tr>'], ...
    items, 'UniformOutput', false);
s = sprintf('<h2>%s</h2><table border="1"><tr>%s</tr>%s</table>', caption, ...
    strjoin(cellfun(@(c) ['<th>' c '</th>'], cols, 'UniformOutput', false), ''), strjoin(rows, ''));
end

function s = dk_str(v)
if ischar(v)
    s = v;
else
    s = num2str(v, 17);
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
