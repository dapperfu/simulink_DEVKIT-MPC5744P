function choices = arrangeSubsystems(model)
% Purpose: Lay out the top level and every subsystem of a loaded model or library,
%   and fit each to its window, so it opens showing the whole diagram.
% Rationale: The generators call this just before they save, so a rebuilt model comes
%   out as clean as the committed one. arrangeSystem lays out one level and sets the
%   house block sizes, but on a wide fan-out it can draw several signals on one run;
%   Simulink's full layout does not. Both are scored on a scratch copy and the better
%   one is applied. A diagram stays as drawn only when arranging would add a
%   crossing or a rule violation.
% Assumptions: arrangeSystem (tools/simulink_PersonalToolchainTools) is on the path,
%   as devkit_MPC5744P_init sets it.
% Constraints: Changes the loaded model and does not save it. Content of linked
%   blocks is left to its library. CHOICES lists {system, layout} as applied.
if strcmp(get_param(model, 'BlockDiagramType'), 'library')
    set_param(model, 'Lock', 'off');   % a loaded library is read-only until unlocked
end
systems = ownSystems(model);
choices = [systems, cell(size(systems))];
for k = 1:numel(systems)
    choices{k, 2} = chooseLayout(systems{k});
    applyLayout(systems{k}, choices{k, 2});
end
% Last, because any later move would leave the saved view off centre.
for k = 1:numel(systems)
    open_system(systems{k}, 'force');
    set_param(systems{k}, 'ZoomFactor', 'FitSystem');
end
% Leave the top level in front, so the model opens there.
open_system(model);
end

function layout = chooseLayout(sys)
% Score each layout on a scratch copy, so the model itself is arranged only once.
layout = 'house';
lines = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'FindAll', 'on', 'Type', 'line');
if isempty(lines)
    return   % unconnected blocks always go on the house grid
end
drawn = scoreLayout(sys, 'drawn');
house = scoreLayout(sys, 'house');
full = scoreLayout(sys, 'full');
if full < house
    layout = 'full';
end
% 10 is one crossing: extra bends alone do not keep an unarranged diagram.
if drawn + 10 <= min(house, full)
    layout = 'drawn';
end
end

function score = scoreLayout(sys, layout)
% A fresh copy each time, because a layout also depends on where the blocks start.
[~, scratch] = fileparts(tempname);
new_system(scratch);
closer = onCleanup(@() close_system(scratch, 0));
copy = [scratch '/Copy'];
if strcmp(sys, bdroot(sys))
    add_block('built-in/SubSystem', copy);
    Simulink.BlockDiagram.copyContentsToSubsystem(sys, copy);
else
    add_block(sys, copy);
end
applyLayout(copy, layout);
score = layoutDefects(copy).score;
end

function applyLayout(sys, layout)
% 'house' is arrangeSystem, 'full' adds Simulink's full layout, 'drawn' only shows names
% and widens a Constant to the left, away from its line, until its value shows.
if strcmp(layout, 'drawn')
    blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'Type', 'Block');
    for k = 1:numel(blocks)
        set_param(blocks{k}, 'ShowName', 'on', 'HideAutomaticName', 'off');
        if strcmp(get_param(blocks{k}, 'BlockType'), 'Constant')
            p = get_param(blocks{k}, 'Position');
            p(1) = min(p(1), p(3) - ceil(6.5 * numel(get_param(blocks{k}, 'Value'))) - 20);
            set_param(blocks{k}, 'Position', p);
        end
    end
    return
end
arrangeSystem(sys);
sums = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'BlockType', 'Sum', 'IconShape', 'round');
for k = 1:numel(sums)
    set_param(sums{k}, 'NamePlacement', 'alternate');   % the lower input runs through a name below
end
if strcmp(layout, 'full')
    fullLayout(sys);
end
snapToGrid(sys);
lines = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'FindAll', 'on', 'Type', 'line');
if ~isempty(lines) && (strcmp(layout, 'full') || layoutDefects(sys).slanted > 0)
    Simulink.BlockDiagram.routeLine(lines);
end
if strcmp(layout, 'full')
    separateRuns(sys, lines);
end
end

function separateRuns(sys, lines)
% While a rule is still broken, move single-input blocks and sources by 10 to 30 pixels
% and keep each move that removes a violation. What such a block feeds moves with it,
% so its output stays straight. Wide fan-outs need this: the layout can put a block
% nearly level with an unrelated port.
best = layoutDefects(sys).score;
blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'Type', 'Block');
blocks = blocks(~strcmp(blocks, getfullname(sys)));
for k = 1:numel(blocks)
    ports = get_param(blocks{k}, 'PortHandles');
    if numel(ports.Inport) > 1 || numel(ports.Outport) > 1
        continue
    end
    group = [blocks(k); fedSinks(ports.Outport)];
    for step = [10 -10 20 -20 30 -30]
        if best < 1000   % no rule violation left, only crossings and bends
            return
        end
        cellfun(@(blk) shiftDown(blk, step), group);
        Simulink.BlockDiagram.routeLine(lines);
        score = layoutDefects(sys).score;
        if score <= best - 900
            best = score;
            break
        end
        cellfun(@(blk) shiftDown(blk, -step), group);
        Simulink.BlockDiagram.routeLine(lines);
    end
end
end

function sinks = fedSinks(outport)
% Blocks without outputs that OUTPORT drives.
sinks = cell(0, 1);
if isempty(outport) || get_param(outport, 'Line') == -1
    return
end
ends = get_param(get_param(outport, 'Line'), 'DstPortHandle');
for port = reshape(ends(ends ~= -1), 1, [])
    target = get_param(port, 'Parent');
    if isempty(get_param(target, 'PortHandles').Outport)
        sinks{end + 1, 1} = target; %#ok<AGROW> few ends
    end
end
end

function snapToGrid(sys)
% Simulink puts ports on a 5 pixel grid when it loads a model. A block off that grid
% looks right until the file is reopened, and then its lines slant. So edges go on the
% grid, with a height in tens to keep the middle port on it.
blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'Type', 'Block');
blocks = blocks(~strcmp(blocks, getfullname(sys)));
left = zeros(size(blocks));
for k = 1:numel(blocks)
    p = get_param(blocks{k}, 'Position');
    height = 10 * ceil((p(4) - p(2)) / 10);
    top = 5 * round((p(2) + p(4)) / 10) - height / 2;
    left(k) = 5 * round(p(1) / 5);
    set_param(blocks{k}, 'Position', [left(k), top, left(k) + 5 * ceil((p(3) - p(1)) / 5), top + height]);
end
[~, order] = sort(left);
removeSmallSteps(blocks(order));
end

function removeSmallSteps(blocks)
% Move blocks, given left to right, by up to 15 pixels where that makes a line straight.
% Single-input blocks follow their source. Then, right to left, what feeds a block with
% several inputs follows that block, since the block cannot be level with every source.
% Blocks that end a line follow last.
moved = false(size(blocks));
for k = 1:numel(blocks)
    followSource(blocks{k}, false);
end
for k = numel(blocks):-1:1
    ports = get_param(blocks{k}, 'PortHandles');
    if numel(ports.Outport) ~= 1 || get_param(ports.Outport, 'Line') == -1
        continue
    end
    ends = get_param(get_param(ports.Outport, 'Line'), 'DstPortHandle');
    ends = reshape(ends(ends ~= -1), 1, []);
    steps = zeros(1, 0);
    for port = ends
        target = get_param(port, 'Parent');
        inputs = get_param(target, 'PortHandles').Inport;
        if numel(inputs) > 1 && ismember(port, inputs) || any(moved(strcmp(blocks, target)))
            steps(end + 1) = heightOf(port) - heightOf(ports.Outport); %#ok<AGROW> few ends
        end
    end
    if all(steps ~= 0) && any(abs(steps) <= 15)
        shiftDown(blocks{k}, steps(find(abs(steps) <= 15, 1)));
        moved(k) = true;
    end
end
for k = 1:numel(blocks)
    followSource(blocks{k}, true);
end
end

function followSource(blk, onlySinks)
% Level a block that has one input with the port that drives it.
ports = get_param(blk, 'PortHandles');
if numel(ports.Inport) ~= 1 || get_param(ports.Inport, 'Line') == -1 || ...
        (onlySinks && ~isempty(ports.Outport))
    return
end
source = get_param(get_param(ports.Inport, 'Line'), 'SrcPortHandle');
if source == -1
    return
end
step = heightOf(source) - heightOf(ports.Inport);
if step ~= 0 && abs(step) <= 15
    shiftDown(blk, step);
end
end

function y = heightOf(port)
p = get_param(port, 'Position');
y = p(2);
end

function shiftDown(blk, step)
set_param(blk, 'Position', get_param(blk, 'Position') + step * [0 1 0 1]);
end

function fullLayout(sys)
% Simulink's full layout, then the house widths back and wider columns. The layout
% shrinks Constant and Gain blocks until they show -C- or -K-, and packs columns so
% close that signal names land on blocks.
blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'Type', 'Block');
blocks = blocks(~strcmp(blocks, getfullname(sys)));
sized = ismember(get_param(blocks, 'BlockType'), {'Constant', 'Gain'});
house = cell2mat(get_param(blocks, 'Position'));
Simulink.BlockDiagram.arrangeSystem(sys, 'FullLayout', 'true');
stretch = 1.5;
for k = 1:numel(blocks)
    p = get_param(blocks{k}, 'Position');
    width = p(3) - p(1);
    if sized(k)
        width = house(k, 3) - house(k, 1);
    end
    left = round(stretch * (p(1) + p(3)) / 2 - width / 2);
    set_param(blocks{k}, 'Position', [left, p(2), left + width, p(4)]);
end
end
