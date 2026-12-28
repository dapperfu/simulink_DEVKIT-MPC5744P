function spec = dk_load_spec(file)
% Purpose: Read devkit_blocks.json with spec.blocks always a struct array.
% Rationale: Optional block fields such as doc make jsondecode return a cell array; every tool
%   iterates spec.blocks as a struct array, so missing fields are filled with [] here, once.
% Reference: Req: DP-004-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
if nargin < 1
    file = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'shared', 'blocks', 'devkit_blocks.json');
end
spec = jsondecode(fileread(file));
if iscell(spec.blocks)
    names = {};
    for k = 1:numel(spec.blocks)
        names = union(names, fieldnames(spec.blocks{k}), 'stable');
    end
    out = cell(1, numel(spec.blocks));
    for k = 1:numel(spec.blocks)
        b = spec.blocks{k};
        for n = setdiff(names, fieldnames(b), 'stable')'
            b.(n{1}) = [];
        end
        out{k} = orderfields(b, names);
    end
    spec.blocks = [out{:}]';
end
end
