function cleanup_example_layout(models)
%CLEANUP_EXAMPLE_LAYOUT Tidy the layout of the example models.
%   cleanup_example_layout() cleans every .slx under examples/.
%   cleanup_example_layout({'path/a.slx', ...}) cleans the given models.
%
%   For each system (top level and every editable subsystem):
%     1. Every block name is shown, but automatic Inport/Outport names.
%     2. tools/arrangeSystem applies the house style (styleBlocks: Constant,
%        Gain and subsystem blocks sized so values and port labels show),
%        places blocks left to right in signal-flow order, lines Inports and
%        Outports up with their ports, and redraws every line.
%   Library-linked and masked-content systems are left alone.

here = fileparts(mfilename('fullpath'));
addpath(fullfile(here, '..', 'tools'));
if nargin < 1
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
% A linked subsystem's contents belong to its library; a Stateflow-based
% block (MATLAB Function, chart) manages its own contents.
tf = strcmp(get_param(sys, 'Type'), 'block_diagram') || ...
    (strcmp(get_param(sys, 'LinkStatus'), 'none') && ...
    strcmp(get_param(sys, 'SFBlockType'), 'NONE'));
end

function cleanSystem(sys)
blocks = find_system(sys, 'SearchDepth', 1, 'LookUnderMasks', 'all', ...
    'FollowLinks', 'off', 'Type', 'Block');
blocks = setdiff(blocks, {sys}, 'stable');

% An Inport or Outport shows its number, so its automatic name stays hidden.
for k = 1:numel(blocks)
    port = any(strcmp(get_param(blocks{k}, 'BlockType'), {'Inport', 'Outport'}));
    set_param(blocks{k}, 'ShowName', 'on', ...
        'HideAutomaticName', char(matlab.lang.OnOffSwitchState(port)));
end

arrangeSystem(sys);
end
