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
applyLayout(copy, 'drawn');
drawn = layoutDefects(copy).score;
applyLayout(copy, 'house');
house = layoutDefects(copy).score;
applyLayout(copy, 'full');
full = layoutDefects(copy).score;
if full < house
    layout = 'full';
end
% 10 is one crossing: extra bends alone do not keep an unarranged diagram.
if drawn + 10 <= min(house, full)
    layout = 'drawn';
end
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
if strcmp(layout, 'full')
    fullLayout(sys);
end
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
lines = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', 'FindAll', 'on', 'Type', 'line');
Simulink.BlockDiagram.routeLine(lines);
end
