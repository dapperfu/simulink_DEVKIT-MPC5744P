function arrangeSystem(sys, opts)
%ARRANGESYSTEM Lay out one Simulink system left to right.
%   arrangeSystem(SYS) places the blocks of SYS (one level, not its
%   children) in columns by signal flow: Inports and source blocks in the
%   left column, Outports and Terminators in the right column, everything
%   else in between by longest path from the sources. Feedback edges are
%   found by depth-first search and left out of the column assignment, so
%   loops through a Unit Delay do not push blocks to the right. Block order
%   inside each column is chosen by repeated barycenter sweeps to reduce
%   line crossings. All lines are then redrawn with smart autorouting,
%   keeping their signal names. Blocks with no lines at all are set out in
%   a near-square grid below the connected blocks, in name order.
%
%   Each Unit Delay is drawn reversed (facing left) directly below the
%   block that drives it, with its right edge on that block's right edge,
%   so the delayed signal visibly returns from where it came out.
%
%   arrangeSystem(SYS, OPTS) takes name-value fields:
%     ColumnGap  horizontal space between columns (default 80)
%     RowGap     vertical space between blocks (default 30)
%     Sweeps     barycenter sweep pairs (default 12)
%     Style      apply styleBlocks first (default true)
%     ReverseDelays  place Unit Delays reversed under their driver
%                    (default true)
%
%   The model is changed but not saved.
%
%   Example:
%     load_system('HelloWorld2_coder');
%     arrangeSystem('HelloWorld2_coder/Sw1Filters/Sw1Algorithm');

arguments
    sys {mustBeTextScalar}
    opts.ColumnGap (1,1) double = 80
    opts.RowGap (1,1) double = 30
    opts.Sweeps (1,1) double = 12
    opts.Style (1,1) logical = true
    opts.ReverseDelays (1,1) logical = true
end

blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', ...
    'FollowLinks', 'on', 'Type', 'Block');
blocks = blocks(~strcmp(blocks, getfullname(sys)));
handles = get_param(blocks, 'Handle');
handles = [handles{:}];
n = numel(handles);
if n == 0
    return
end
if opts.Style
    styleBlocks(handles);
end

[edges, conns] = collectConnections(handles);
kind = classifyBlocks(handles);
rank = assignColumns(n, edges, kind);
order = orderColumns(rank, edges, opts.Sweeps);
driver = zeros(1, n);
if opts.ReverseDelays
    [rank, order, driver] = tuckDelays(handles, rank, order, edges);
end
linked = false(1, n);
linked(edges(:, 1)) = true;
linked(edges(:, 2)) = true;
bottom = placeBlocks(handles, rank, order, linked, opts);
alignEnds(handles, rank, edges, conns, driver > 0, opts);
alignDelays(handles, driver);
placeGrid(handles(~linked), bottom, opts);
redrawLines(sys, conns);
end

function [edges, conns] = collectConnections(handles)
%COLLECTCONNECTIONS Block-index edges and port-handle connections.
%   EDGES rows are [src dst srcPortFraction dstPortFraction].
%   CONNS is a struct array of source port, destination port and name.
idx = containers.Map('KeyType', 'double', 'ValueType', 'double');
for k = 1:numel(handles)
    idx(handles(k)) = k;
end
edges = zeros(0, 4);
conns = struct('src', {}, 'dst', {}, 'name', {});
for k = 1:numel(handles)
    ph = get_param(handles(k), 'PortHandles');
    nOut = numel(ph.Outport);
    for p = 1:nOut
        line = get_param(ph.Outport(p), 'Line');
        if line == -1
            continue
        end
        name = get_param(line, 'Name');
        dstPorts = get_param(line, 'DstPortHandle');
        for d = dstPorts(dstPorts ~= -1).'
            dstBlock = get_param(get_param(d, 'Parent'), 'Handle');
            if ~isKey(idx, dstBlock)
                continue
            end
            dph = get_param(dstBlock, 'PortHandles');
            inPorts = [dph.Inport dph.Enable dph.Trigger];
            dIdx = find(inPorts == d, 1);
            if isempty(dIdx)
                dIdx = 1;
            end
            edges(end+1, :) = [k, idx(dstBlock), ...
                p / (nOut + 1), dIdx / (numel(inPorts) + 1)]; %#ok<AGROW>
            conns(end+1) = struct('src', ph.Outport(p), 'dst', d, ...
                'name', name); %#ok<AGROW>
        end
    end
end
end

function kind = classifyBlocks(handles)
%CLASSIFYBLOCKS 'in' for left-column blocks, 'out' for right, '' otherwise.
left = {'Inport', 'InportShadow', 'FromWorkspace', 'FromFile'};
right = {'Outport', 'Terminator', 'ToWorkspace', 'ToFile', 'Scope'};
kind = repmat({''}, 1, numel(handles));
for k = 1:numel(handles)
    bt = get_param(handles(k), 'BlockType');
    if any(strcmp(bt, left))
        kind{k} = 'in';
    elseif any(strcmp(bt, right))
        kind{k} = 'out';
    end
end
end

function rank = assignColumns(n, edges, kind)
%ASSIGNCOLUMNS Longest-path column per block, ignoring feedback edges.
adj = cell(1, n);
for e = 1:size(edges, 1)
    adj{edges(e, 1)}(end+1) = e;
end
isIn = strcmp(kind, 'in');
isOut = strcmp(kind, 'out');
indeg = accumarray(edges(:, 2), 1, [n 1]).';

% Depth-first search from Inports, then other sources, then the rest;
% an edge into a block still on the stack closes a loop.
state = zeros(1, n);
back = false(1, size(edges, 1));
starts = [find(isIn), find(~isIn & indeg == 0), 1:n];
for s = starts
    if state(s) == 0
        visit(s);
    end
end

forward = edges(~back, 1:2);
rank = zeros(1, n);
rank(~isIn) = 1;
for pass = 1:n
    changed = false;
    for e = 1:size(forward, 1)
        a = forward(e, 1);
        b = forward(e, 2);
        if ~isIn(b) && rank(b) < rank(a) + 1
            rank(b) = rank(a) + 1;
            changed = true;
        end
    end
    if ~changed
        break
    end
end
% A block that has no inputs sits one column left of its first reader.
for k = find(~isIn & indeg == 0 & ~isOut)
    readers = forward(forward(:, 1) == k, 2);
    if ~isempty(readers)
        rank(k) = max(1, min(rank(readers)) - 1);
    end
end
inner = rank(~isIn & ~isOut);
lastColumn = max([inner, 0]) + 1;
rank(isOut) = lastColumn;
rank(isIn) = 0;

    function visit(v)
        state(v) = 1;
        for edgeIdx = adj{v}
            w = edges(edgeIdx, 2);
            if state(w) == 1
                back(edgeIdx) = true;
            elseif state(w) == 0
                visit(w);
            end
        end
        state(v) = 2;
    end
end

function order = orderColumns(rank, edges, sweeps)
%ORDERCOLUMNS Row position of each block in its column, by barycenter.
%   Keeps the ordering with the fewest crossings seen.
n = numel(rank);
order = zeros(1, n);
for c = unique(rank)
    members = find(rank == c);
    order(members) = 1:numel(members);
end
best = order;
bestCross = countCrossings(order, rank, edges);
cols = unique(rank);
for s = 1:sweeps
    order = sweep(order, cols(2:end), 1);
    order = sweep(order, fliplr(cols(1:end-1)), 2);
    cross = countCrossings(order, rank, edges);
    if cross < bestCross
        best = order;
        bestCross = cross;
    end
end
order = best;

    function order = sweep(order, columns, side)
        % side 1: place by upstream neighbours; side 2: by downstream.
        for col = columns
            members = find(rank == col);
            bary = order(members);
            for m = 1:numel(members)
                link = edges(:, 3 - side) == members(m);
                nb = edges(link, side);
                frac = edges(link, 2 + side);
                if ~isempty(nb)
                    bary(m) = mean(order(nb) + frac.');
                end
            end
            [~, sorted] = sort(bary);
            order(members(sorted)) = 1:numel(members);
        end
    end
end

function cross = countCrossings(order, rank, edges)
%COUNTCROSSINGS Crossings between straight lines of adjacent columns.
y1 = order(edges(:, 1)) + edges(:, 3).';
y2 = order(edges(:, 2)) + edges(:, 4).';
x1 = rank(edges(:, 1));
x2 = rank(edges(:, 2));
cross = 0;
for a = 1:size(edges, 1)
    for b = a+1:size(edges, 1)
        if x1(a) == x1(b) && x2(a) == x2(b)
            cross = cross + ((y1(a) - y1(b)) * (y2(a) - y2(b)) < 0);
        end
    end
end
end

function bottom = placeBlocks(handles, rank, order, active, opts)
%PLACEBLOCKS Set positions of ACTIVE blocks from column and row.
%   Columns are centred vertically. BOTTOM is the lowest edge placed, or
%   the top margin when no block is active.
bottom = 40;
handles = handles(active);
rank = rank(active);
order = order(active);
n = numel(handles);
if n == 0
    return
end
sz = zeros(n, 2);
for k = 1:n
    p = get_param(handles(k), 'Position');
    sz(k, :) = [p(3) - p(1), p(4) - p(2)];
end
cols = unique(rank);
heights = zeros(size(cols));
for i = 1:numel(cols)
    members = rank == cols(i);
    heights(i) = sum(sz(members, 2)) + opts.RowGap * (nnz(members) - 1);
end
tallest = max(heights);
x = 40;
for i = 1:numel(cols)
    members = find(rank == cols(i));
    [~, s] = sort(order(members));
    members = members(s);
    width = max(sz(members, 1));
    y = 40 + (tallest - heights(i)) / 2;
    for k = members
        left = x + (width - sz(k, 1)) / 2;
        set_param(handles(k), 'Position', ...
            round([left, y, left + sz(k, 1), y + sz(k, 2)]));
        bottom = max(bottom, y + sz(k, 2));
        y = y + sz(k, 2) + opts.RowGap;
    end
    x = x + width + opts.ColumnGap;
end
bottom = bottom + 2 * opts.RowGap;
end

function [rank, order, driver] = tuckDelays(handles, rank, order, edges)
%TUCKDELAYS Put each Unit Delay in its driver's column, just below it.
%   DRIVER(k) is the index of the block driving Unit Delay k, or 0 for
%   blocks that are not tucked. The delay is set to face left.
driver = zeros(1, numel(handles));
for k = 1:numel(handles)
    if ~strcmp(get_param(handles(k), 'BlockType'), 'UnitDelay')
        continue
    end
    src = edges(edges(:, 2) == k, 1);
    if isempty(src) || src(1) == k
        continue
    end
    driver(k) = src(1);
    rank(k) = rank(src(1));
    order(k) = order(src(1)) + 0.5;
    set_param(handles(k), 'Orientation', 'left');
end
end

function alignDelays(handles, driver)
%ALIGNDELAYS Put each tucked Unit Delay's right edge on its driver's.
for k = find(driver > 0)
    p = get_param(handles(k), 'Position');
    s = get_param(handles(driver(k)), 'Position');
    w = p(3) - p(1);
    set_param(handles(k), 'Position', [s(3) - w, p(2), s(3), p(4)]);
end
end

function alignEnds(handles, rank, edges, conns, skip, opts)
%ALIGNENDS Line up the first and last columns with the ports they meet.
%   Each block in the first column moves level with the input port it
%   drives, each in the last column level with the output port that drives
%   it, so their lines run straight. Blocks are then pushed apart, keeping
%   that order, until no two are closer than EndGap (10), which is below
%   RowGap so ports on one block can be met straight. Blocks marked in
%   SKIP keep their place.
first = min(rank);
last = max(rank);
if first == last
    return
end
for c = [first, last]
    members = find(rank == c & ~skip);
    target = nan(size(members));
    for m = 1:numel(members)
        if c == first
            e = find(edges(:, 1) == members(m), 1);
            port = conns(e).dst;
        else
            e = find(edges(:, 2) == members(m), 1);
            port = conns(e).src;
        end
        if ~isempty(e)
            xy = get_param(port, 'Position');
            target(m) = xy(2);
        end
    end
    keep = ~isnan(target);
    members = members(keep);
    target = target(keep);
    [target, s] = sort(target);
    members = members(s);
    floorY = -inf;
    for m = 1:numel(members)
        p = get_param(handles(members(m)), 'Position');
        h = p(4) - p(2);
        upper = max(target(m) - h / 2, floorY);
        set_param(handles(members(m)), 'Position', ...
            round([p(1), upper, p(3), upper + h]));
        floorY = upper + h + 10;
    end
end
end

function placeGrid(handles, top, opts)
%PLACEGRID Set out unconnected blocks in a near-square grid from TOP.
%   Each block is centred in a cell as large as the largest block.
n = numel(handles);
if n == 0
    return
end
names = get_param(handles, 'Name');
[~, s] = sort(lower(string(names)));
handles = handles(s);
sz = zeros(n, 2);
for k = 1:n
    p = get_param(handles(k), 'Position');
    sz(k, :) = [p(3) - p(1), p(4) - p(2)];
end
cellSize = max(sz, [], 1) + [opts.ColumnGap, opts.RowGap];
perRow = ceil(sqrt(n));
for k = 1:n
    col = mod(k - 1, perRow);
    row = floor((k - 1) / perRow);
    left = 40 + col * cellSize(1) + (cellSize(1) - opts.ColumnGap - sz(k, 1)) / 2;
    upper = top + row * cellSize(2) + (cellSize(2) - opts.RowGap - sz(k, 2)) / 2;
    set_param(handles(k), 'Position', ...
        round([left, upper, left + sz(k, 1), upper + sz(k, 2)]));
end
end

function redrawLines(sys, conns)
%REDRAWLINES Delete every line and add it back with smart autorouting.
lines = find_system(sys, 'SearchDepth', 1, 'FindAll', 'on', ...
    'Type', 'line');
delete_line(lines);
for c = conns
    line = add_line(sys, c.src, c.dst, 'autorouting', 'smart');
    if ~isempty(c.name)
        set_param(line, 'Name', c.name);
    end
end
end
