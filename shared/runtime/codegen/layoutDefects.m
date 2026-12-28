function d = layoutDefects(sys)
% Purpose: Count what makes one diagram hard to read, so two layouts can be compared.
% Rationale: The block layout and line routing rules forbid blocks on blocks, lines
%   through blocks and lines on top of other lines, and ask for few crossings.
% Assumptions: The model that holds SYS is loaded.
% Constraints: Fields are blockOverlaps, lineOnBlock, sharedRuns (two signals drawn on
%   one run, or too close to tell apart), slanted (lines neither level nor upright), hiddenValues (a Constant or
%   Gain too narrow for its value), crossings, bends, and score, in which any rule
%   violation outweighs all crossings and bends.
blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'Type', 'Block');
blocks = blocks(~strcmp(blocks, getfullname(sys)));
box = zeros(numel(blocks), 4);
named = zeros(numel(blocks), 4);
for k = 1:numel(blocks)
    box(k, :) = get_param(blocks{k}, 'Position');
    named(k, :) = box(k, :) + [0 0 0 nameHeight(blocks{k})];
end
d.hiddenValues = nnz(cellfun(@hidesValue, blocks));
d.blockOverlaps = 0;
for a = 1:numel(blocks)
    for b = a + 1:numel(blocks)
        d.blockOverlaps = d.blockOverlaps + (named(a, 1) < named(b, 3) && ...
            named(b, 1) < named(a, 3) && named(a, 2) < named(b, 4) && named(b, 2) < named(a, 4));
    end
end
[seg, src] = segments(sys);
d.lineOnBlock = 0;
for s = 1:size(seg, 1)
    lo = min(seg(s, 1:2), seg(s, 3:4));
    hi = max(seg(s, 1:2), seg(s, 3:4));
    % A line along an edge reads as part of the block, so 3 px beside one counts too.
    beside = 4 * [seg(s, 1) == seg(s, 3), seg(s, 2) == seg(s, 4)] - 1;
    d.lineOnBlock = d.lineOnBlock + nnz( ...
        hi(1) > box(:, 1) - beside(1) & lo(1) < box(:, 3) + beside(1) & ...
        hi(2) > box(:, 2) - beside(2) & lo(2) < box(:, 4) + beside(2));
end
level = seg(:, 2) == seg(:, 4);
upright = seg(:, 1) == seg(:, 3);
d.slanted = nnz(~level & ~upright);
d.sharedRuns = 0;
d.crossings = 0;
for a = 1:size(seg, 1)
    for b = a + 1:size(seg, 1)
        if src(a) == src(b)
            continue
        end
        if level(a) && level(b)
            d.sharedRuns = d.sharedRuns + onOneRun(seg(a, :), seg(b, :), 2, 1);
        elseif upright(a) && upright(b)
            d.sharedRuns = d.sharedRuns + onOneRun(seg(a, :), seg(b, :), 1, 2);
        elseif level(a) && upright(b)
            d.crossings = d.crossings + crosses(seg(a, :), seg(b, :));
        elseif upright(a) && level(b)
            d.crossings = d.crossings + crosses(seg(b, :), seg(a, :));
        end
    end
end
d.bends = nnz(upright & ~level);
d.score = 1000 * (d.blockOverlaps + d.lineOnBlock + d.sharedRuns + d.slanted + ...
    d.hiddenValues) + 10 * d.crossings + d.bends;
end

function [seg, src] = segments(sys)
% Straight pieces [x1 y1 x2 y2] of every line, with the source port of each.
lines = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'FindAll', 'on', 'Type', 'line');
seg = zeros(0, 4);
src = zeros(0, 1);
for k = 1:numel(lines)
    p = get_param(lines(k), 'Points');
    piece = [p(1:end - 1, :), p(2:end, :)];
    piece = piece(any(piece(:, 1:2) ~= piece(:, 3:4), 2), :);
    seg = [seg; piece]; %#ok<AGROW> the number of bends per line is not known in advance
    src = [src; repmat(get_param(lines(k), 'SrcPortHandle'), size(piece, 1), 1)]; %#ok<AGROW> as above
end
end

function tf = onOneRun(a, b, across, along)
% True when parallel pieces A and B lie within 6 px of each other and overlap.
tf = abs(a(across) - b(across)) < 6 && ...
    min(max(a([along along + 2])), max(b([along along + 2]))) > ...
    max(min(a([along along + 2])), min(b([along along + 2]))) + 1;
end

function tf = crosses(level, upright)
% True when a level and an upright piece meet away from the ends of the level one.
tf = upright(1) > min(level([1 3])) && upright(1) < max(level([1 3])) && ...
    level(2) > min(upright([2 4])) && level(2) < max(upright([2 4]));
end

function tf = hidesValue(blk)
% True for a Constant or Gain whose icon shows -C- or -K- in place of its value.
tf = false;
type = get_param(blk, 'BlockType');
if any(strcmp(type, {'Constant', 'Gain'}))
    text = get_param(blk, strrep(type, 'Constant', 'Value'));
    p = get_param(blk, 'Position');
    tf = p(3) - p(1) < 6.5 * numel(text);   % 0.65 of the 10 point font per character
end
end

function h = nameHeight(blk)
% Space below a block that its shown name takes.
h = 0;
if strcmp(get_param(blk, 'ShowName'), 'on')
    h = 14;
end
end
