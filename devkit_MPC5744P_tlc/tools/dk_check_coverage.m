function problems = dk_check_coverage(matrixFile, reqsDir)
% Purpose: Validate the coverage matrix against its schema, the block ID map and the test IDs.
% Rationale: DP-005-1 requires an automated rejection of incomplete or inconsistent rows.
% Assumptions: reqsDir holds the TP-001 sdoc files when test IDs are to be checked.
% Reference: Req: DP-005-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-006, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: VT-08, plans/20261222_125834_path-a-sfunction-tlc-target.md
if nargin < 1
    matrixFile = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'shared', 'coverage', 'coverage_matrix.csv');
end
validateattributes(matrixFile, {'char'}, {}, mfilename, 'matrixFile');
if nargin < 2
    reqsDir = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'reqs');
end
validateattributes(reqsDir, {'char'}, {}, mfilename, 'reqsDir');
shared = fileparts(fileparts(matrixFile));
schema = jsondecode(fileread(fullfile(fileparts(matrixFile), 'coverage_schema.json')));
idmap = jsondecode(fileread(fullfile(shared, 'blocks', 'block_id_map.json')));
blockIds = {idmap.blocks.id};
testIds = {'test_hal_host', 'test_xcp', 'test_pil_proto', 'test_pil_serial_pty'};
if isfolder(reqsDir)
    for f = reshape(dir(fullfile(reqsDir, '**', '*.sdoc')), 1, [])
        t = regexp(fileread(fullfile(f.folder, f.name)), 'UID:\s*(\S+)', 'tokens');
        testIds = [testIds, cellfun(@(c) c{1}, t, 'UniformOutput', false)]; %#ok<AGROW>
    end
end
T = readtable(matrixFile, 'TextType', 'char', 'Delimiter', ',', 'ReadVariableNames', true, ...
    'VariableNamingRule', 'preserve', 'Format', repmat('%s', 1, numel(schema.columns)));
problems = {};
if ~isequal(T.Properties.VariableNames, reshape(schema.columns, 1, []))
    problems{end+1} = 'columns differ from schema';
end
[~, ia] = unique(T.row_id);
dup = setdiff(1:height(T), ia);
for k = dup
    problems{end+1} = sprintf('%s: duplicate row_id', T.row_id{k}); %#ok<AGROW>
end
for k = 1:height(T)
    r = table2struct(T(k, :));
    id = r.row_id;
    for c = reshape(schema.required, 1, [])
        if isempty(strtrim(r.(c{1})))
            problems{end+1} = sprintf('%s: missing %s', id, c{1}); %#ok<AGROW>
        end
    end
    if isempty(regexp(id, '^C-\d{4}$', 'once'))
        problems{end+1} = sprintf('%s: bad row_id', id); %#ok<AGROW>
    end
    if ~strcmp(r.source_rev, schema.baseline)
        problems{end+1} = sprintf('%s: source_rev %s differs from baseline %s', id, r.source_rev, schema.baseline); %#ok<AGROW>
    end
    if ~ismember(r.route_class, schema.enums.route_class)
        problems{end+1} = sprintf('%s: unknown route_class %s', id, r.route_class); %#ok<AGROW>
    end
    if ~ismember(r.disposition, schema.enums.disposition)
        problems{end+1} = sprintf('%s: unknown disposition %s', id, r.disposition); %#ok<AGROW>
    end
    for c = {'result_sim_tlc', 'result_sil_tlc', 'result_target_tlc', 'result_coder'}
        if ~ismember(r.(c{1}), schema.enums.result)
            problems{end+1} = sprintf('%s: unknown %s %s', id, c{1}, r.(c{1})); %#ok<AGROW>
        end
    end
    if ~isempty(r.block_id) && ~ismember(r.block_id, blockIds)
        problems{end+1} = sprintf('%s: block_id %s not in block_id_map.json', id, r.block_id); %#ok<AGROW>
    end
    if strcmp(r.disposition, 'implemented') && (isempty(r.block_id) || isempty(r.impl_tlc))
        problems{end+1} = sprintf('%s: implemented row needs block_id and impl_tlc', id); %#ok<AGROW>
    end
    if strcmp(r.route_class, 'physically-unavailable') && ~strcmp(r.disposition, 'physically-unavailable-test-only')
        problems{end+1} = sprintf('%s: physically-unavailable route must use disposition physically-unavailable-test-only', id); %#ok<AGROW>
    end
    if ~isempty(r.tests)
        for t = strsplit(r.tests, ';')
            if ~ismember(t{1}, testIds)
                problems{end+1} = sprintf('%s: test %s does not exist', id, t{1}); %#ok<AGROW>
            end
        end
    end
end
if nargout == 0 && ~isempty(problems)
    error('devkit_MPC5744P:coverage:invalid', 'Coverage matrix %s is invalid:\n%s\nFix the rows listed.', matrixFile, strjoin(problems, newline));
end
end
