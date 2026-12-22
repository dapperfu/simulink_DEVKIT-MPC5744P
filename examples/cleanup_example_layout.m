function cleanup_example_layout(models)
%CLEANUP_EXAMPLE_LAYOUT Tidy the layout of the example models.
%   cleanup_example_layout() cleans every .slx under examples/.
%   cleanup_example_layout({'path/a.slx', ...}) cleans the given models.
%
%   For each system (top level and every editable subsystem):
%     1. Every block name is shown.
%     2. Constant blocks are widened so their value is shown, not "-K-".
%     3. Blocks are placed left to right in signal-flow order so none overlap
%        (Simulink.BlockDiagram.arrangeSystem).
%     4. Every line is rerouted around blocks (Simulink.BlockDiagram.routeLine).
%   Library-linked and masked-content systems are left alone.

if nargin < 1
    here = fileparts(mfilename('fullpath'));
    files = dir(fullfile(here, '**', '*.slx'));
    models = fullfile({files.folder}, {files.name});
end
models = cellstr(models);

for k = 1:numel(models)
    cleanModel(models{k});
end
end

function cleanModel(file)
[~, name] = fileparts(file);
load_system(file);
closer = onCleanup(@() close_system(name, 0));

systems = [{name}; find_system(name, 'LookUnderMasks', 'all', ...
    'FollowLinks', 'off', 'BlockType', 'SubSystem')];
for k = 1:numel(systems)
    if isEditable(systems{k})
        cleanSystem(systems{k});
    end
end

save_system(name, file);
fprintf('Cleaned %s (%d systems)\n', file, numel(systems));
end

function tf = isEditable(sys)
% A linked subsystem's contents belong to its library.
tf = strcmp(get_param(sys, 'Type'), 'block_diagram') || ...
    strcmp(get_param(sys, 'LinkStatus'), 'none');
end

function cleanSystem(sys)
blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', ...
    'FollowLinks', 'off', 'Type', 'Block');
blocks = setdiff(blocks, {sys}, 'stable');

for k = 1:numel(blocks)
    set_param(blocks{k}, 'ShowName', 'on', 'HideAutomaticName', 'off');
end

% A full layout resets block sizes, so constants are widened afterwards.
warnState = warning('off', 'all');
restoreWarn = onCleanup(@() warning(warnState));
Simulink.BlockDiagram.arrangeSystem(sys, 'FullLayout', 'true');
clear restoreWarn
constants = blocks(strcmp(get_param(blocks, 'BlockType'), 'Constant'));
for k = 1:numel(constants)
    fitConstant(constants{k}, blocks);
end

lines = find_system(sys, 'SearchDepth', 1, 'FindAll', 'on', 'Type', 'line');
if ~isempty(lines)
    Simulink.BlockDiagram.routeLine(lines);
end
end

function fitConstant(blk, blocks)
% About 7 px per character of the value, plus margin, at least 40 px wide.
% The extra width is opened as a vertical strip: every block that reaches
% past the constant's left edge moves right by the same amount, so no block that
% was clear of another before is overlapped after.
pos = get_param(blk, 'Position');
width = max(40, 7 * numel(get_param(blk, 'Value')) + 20);
grow = width - (pos(3) - pos(1));
if grow <= 0
    return
end
for k = 1:numel(blocks)
    other = get_param(blocks{k}, 'Position');
    if ~strcmp(blocks{k}, blk) && other(3) > pos(1)
        set_param(blocks{k}, 'Position', other + [grow 0 grow 0]);
    end
end
set_param(blk, 'Position', pos + [0 0 grow 0]);
end
