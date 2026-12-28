function removed = devkit_MPC5744P_cleanup(target)
% Purpose: Undo devkit_MPC5744P_init for one or both targets.
% Rationale: Removes exactly the path entries that init recorded as added, so entries the user
%   had before init stay in place. A folder the other target still uses, such as the common
%   shared/, stays until that target is cleaned up too.
% Reference: Req: LIB-003-2, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: LIB-003-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
if nargin == 0
    targets = {'tlc', 'coder'};
else
    if ~(ischar(target) || (isstring(target) && isscalar(target))) || ~any(strcmp(char(target), {'tlc', 'coder'}))
        error('devkit_MPC5744P:init:badArgument', ...
            'devkit_MPC5744P_cleanup accepts no argument, ''tlc'' or ''coder'' (case sensitive). Call it with one of those.');
    end
    targets = {char(target)};
end
state = getappdata(0, 'devkit_MPC5744P_init');
removed = {};
if isempty(state)
    return
end
current = strsplit(path, pathsep);
for k = 1:numel(targets)
    if ~isfield(state, targets{k})
        continue
    end
    entries = state.(targets{k});
    state = rmfield(state, targets{k});
    others = struct2cell(state);
    entries = entries(ismember(entries, current) & ~ismember(entries, [{}, others{:}]));
    if ~isempty(entries)
        rmpath(entries{:});
    end
    removed = [removed, entries]; %#ok<AGROW>
end
if isempty(fieldnames(state))
    rmappdata(0, 'devkit_MPC5744P_init');
else
    setappdata(0, 'devkit_MPC5744P_init', state);
end
end
