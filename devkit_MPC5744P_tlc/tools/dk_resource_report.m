function report = dk_resource_report(model, outFile)
% Purpose: Resolve the model-wide resource claims of all devkit blocks and reject conflicts.
% Rationale: Claims come from the resource templates in devkit_blocks.json and board aliases are
%   resolved to their pad or ADC channel first, so an alias and its raw resource conflict
%   (HW-02-1). The report holds block IDs and parameters, so Path A and Path B reports for the same
%   model differ only in block paths (DP-009-1).
% Assumptions: The model is loaded; devkit blocks carry their block ID in Tag.
% Constraints: Exclusive claims allow one owner; shared claims (kind:inst=value) need equal values.
% Reference: Req: DP-009, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-009-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: HW-02-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: PIL-007, plans/20261222_125834_path-a-sfunction-tlc-target.md
validateattributes(model, {'char'}, {}, mfilename, 'model');
if nargin < 2
    outFile = '';
end
validateattributes(outFile, {'char'}, {}, mfilename, 'outFile');
root = fileparts(fileparts(mfilename('fullpath')));
spec = dk_load_spec(fullfile(root, 'shared', 'blocks', 'devkit_blocks.json'));
board = dk_board_aliases(fullfile(root, 'shared', 'blocks', 'c', 'dk_board.h'));
byId = containers.Map({spec.blocks.id}, num2cell(1:numel(spec.blocks)));

blocks = find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', 'Regexp', 'on', 'Tag', '^DK-\d{4}$');
claims = struct('resource', {}, 'value', {}, 'block_id', {}, 'block_path', {});
for k = 1:numel(blocks)
    id = get_param(blocks{k}, 'Tag');
    if ~isKey(byId, id)
        continue
    end
    b = spec.blocks(byId(id));
    vals = struct();
    names = {};
    if ~isempty(b.params)
        % Params decode as a cell array when only some have dropdown options.
        p = b.params;
        if ~iscell(p)
            p = num2cell(p);
        end
        names = reshape(cellfun(@(q) q.name, p, 'UniformOutput', false), 1, []);
    end
    for n = names
        % Popups hold a label; the mask computes the numeric value as <name>_v.
        ws = get_param(blocks{k}, 'MaskWSVariables');
        hit = strcmp({ws.Name}, [n{1} '_v']);
        if any(hit)
            vals.(n{1}) = ws(hit).Value;
        else
            vals.(n{1}) = slResolve(get_param(blocks{k}, n{1}), blocks{k});
        end
    end
    for r = reshape(cellstr(b.resources), 1, [])
        txt = r{1};
        for n = names
            txt = strrep(txt, ['{' n{1} '}'], num2str(vals.(n{1})));
        end
        [res, val] = strtok(txt, '=');
        res = dk_resolve_alias(res, board);
        claims(end+1) = struct('resource', res, 'value', erase(val, '='), 'block_id', id, 'block_path', blocks{k}); %#ok<AGROW>
    end
end

conflicts = {};
[u, ~, idx] = unique({claims.resource});
for k = 1:numel(u)
    c = claims(idx == k);
    if numel(c) < 2
        continue
    end
    shared = all(~cellfun(@isempty, {c.value}));
    if shared && numel(unique({c.value})) == 1
        continue
    end
    conflicts{end+1} = sprintf('%s claimed by %s', u{k}, strjoin(strcat({c.block_path}, ' (', {c.block_id}, ')'), ' and ')); %#ok<AGROW>
end
report = struct('model', model, 'implementation', 'tlc', 'claims', claims, 'conflicts', {conflicts});
if ~isempty(outFile)
    fid = fopen(outFile, 'w');
    fwrite(fid, jsonencode(rmfield(report, 'conflicts')));
    fclose(fid);
end
if ~isempty(conflicts)
    error('devkit_MPC5744P:resource:conflict', ...
        'Resource conflict in %s: %s. Change one block''s parameters.', model, strjoin(conflicts, '; '));
end
end

function m = dk_board_aliases(headerFile)
txt = fileread(headerFile);
t = regexp(txt, '#define\s+(DK_BOARD_\w+)\s+(\d+)U', 'tokens');
m = containers.Map();
for k = 1:numel(t)
    m(t{k}{1}) = t{k}{2};
end
end

function res = dk_resolve_alias(res, board)
led = {'DK_BOARD_LED_RED_PAD', 'DK_BOARD_LED_GREEN_PAD', 'DK_BOARD_LED_BLUE_PAD'};
sw = {'DK_BOARD_SW1_PAD', 'DK_BOARD_SW2_PAD'};
tok = regexp(res, '^pad:board\.led\.(\d)$', 'tokens', 'once');
if ~isempty(tok)
    res = ['pad:' board(led{str2double(tok{1}) + 1})];
    return
end
tok = regexp(res, '^pad:board\.sw\.(\d)$', 'tokens', 'once');
if ~isempty(tok)
    res = ['pad:' board(sw{str2double(tok{1}) + 1})];
    return
end
if strcmp(res, 'adcch:board.pot')
    res = ['adcch:' board('DK_BOARD_POT_ADC_MODULE') '.' board('DK_BOARD_POT_ADC_CH')];
end
end
