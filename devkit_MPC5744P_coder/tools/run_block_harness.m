function result = run_block_harness(className, params, inputs, varargin)
% Purpose: Run one Path B block alone in a minimal model with recorded stimuli.
% Rationale: Every block gets the same harness: inputs from timeseries, outputs
%   logged, host vectors in, driver trace out. Tests and ST-01/ST-02 share it.
% Assumptions: Inputs are given in port order as {values-by-step} arrays whose
%   class is the port type; each column of a vector input is one step.
% Constraints: Simulates in normal mode (code-generation simulation of the
%   System object). SIL and PIL modes need Embedded Coder.
% Reference: Req: ST-01, ST-02, ST-03, SIL-003, SIL-003-1, plans/20261222_125823_path-b-system-object-target.md
if nargin < 2
    params = struct();
end
if nargin < 3
    inputs = {};
end
p = inputParser;
p.addParameter('Steps', 10);
p.addParameter('SampleTime', 0.01);
p.addParameter('Vectors', {});
p.addParameter('SimulationMode', 'normal');
% With: {className, params} of a companion block with no inputs, run in the
% same model so a block that needs a module started by another block can be
% exercised (for example CAN status with a CAN receive block).
p.addParameter('With', {});
p.parse(varargin{:});
opts = p.Results;
opts.Vectors = cellstr(opts.Vectors);
% A fresh folder and model name per run: concurrent runs, in one MATLAB or
% several, must never share a generated simulation target. The run works in
% that folder, so the default Simulink cache (the current folder) is private
% to it; the global Simulink.fileGenControl setting is left alone because
% other runs in the same MATLAB read it.
[~, tag] = fileparts(tempname);
work = fullfile(tempdir, ['devkit_coder_harness_' tag]);
mkdir(work);
old = cd(work);
mdl = ['dk_h_' lower(tag(end-11:end))];
new_system(mdl);
% One cleanup, in a fixed order: close the model, leave the folder, remove it.
done = onCleanup(@() endRun(mdl, old, work));
blk = [mdl '/DUT'];
add_block('simulink/User-Defined Functions/MATLAB System', blk, 'System', className);
names = fieldnames(params);
for k = 1:numel(names)
    set_param(blk, names{k}, dialogText(className, names{k}, params.(names{k})));
end
set_param(blk, 'sample_time', num2str(opts.SampleTime));
if ~isempty(opts.With)
    cmp = [mdl '/Companion'];
    add_block('simulink/User-Defined Functions/MATLAB System', cmp, 'System', opts.With{1});
    cn = fieldnames(opts.With{2});
    for k = 1:numel(cn)
        set_param(cmp, cn{k}, dialogText(opts.With{1}, cn{k}, opts.With{2}.(cn{k})));
    end
    set_param(cmp, 'sample_time', num2str(opts.SampleTime));
    cph = get_param(cmp, 'PortHandles');
    for k = 1:numel(cph.Outport)
        term = sprintf('%s/CompTerm%d', mdl, k);
        add_block('simulink/Sinks/Terminator', term);
        tph = get_param(term, 'PortHandles');
        add_line(mdl, cph.Outport(k), tph.Inport(1));
    end
end
t = (0:opts.Steps - 1)' * opts.SampleTime;
ph = get_param(blk, 'PortHandles');
for k = 1:numel(inputs)
    src = sprintf('%s/In%d', mdl, k);
    v = inputs{k};
    if isrow(v) && numel(v) == opts.Steps
        v = v(:);
    elseif ~isvector(v) || size(v, 2) == opts.Steps
        v = permute(v, [1 3 2]);
    end
    add_block('simulink/Sources/From Workspace', src, 'VariableName', sprintf('dkIn%d', k), ...
        'SampleTime', num2str(opts.SampleTime), 'OutputAfterFinalValue', 'Holding final value');
    ts = timeseries(v, t);
    assignin('base', sprintf('dkIn%d', k), ts);
    sp = get_param(src, 'PortHandles');
    add_line(mdl, sp.Outport(1), ph.Inport(k));
end
for k = 1:numel(ph.Outport)
    set_param(ph.Outport(k), 'DataLogging', 'on', 'DataLoggingNameMode', 'Custom', ...
        'DataLoggingName', sprintf('out%d', k));
end
if strcmpi(opts.SimulationMode, 'software-in-the-loop (sil)')
    % Host SIL compiles the ERT production code with the host toolchain; the
    % host drivers are linked by DriverBlock.updateBuildInfo (SIL-002-1).
    cs = devkit_MPC5744P_coder.targetConfig('Toolchain', 'Automatically locate an installed toolchain');
    attachConfigSet(mdl, cs, true);
    setActiveConfigSet(mdl, cs.Name);
end
set_param(mdl, 'StopTime', num2str((opts.Steps - 1) * opts.SampleTime), 'Solver', 'FixedStepDiscrete', ...
    'FixedStep', num2str(opts.SampleTime), 'SignalLogging', 'on', 'SimulationMode', opts.SimulationMode);
vecFile = '';
if ~isempty(opts.Vectors)
    vecFile = fullfile(work, 'vectors.csv');
    fid = fopen(vecFile, 'w');
    fprintf(fid, '%s\n', '# dkvec v1', opts.Vectors{:});
    fclose(fid);
end
traceFile = fullfile(work, 'trace.csv');
if isfile(traceFile)
    delete(traceFile);
end
oldVec = getenv('DK_HOST_STIM');
oldTrace = getenv('DK_HOST_TRACE');
setenv('DK_HOST_STIM', vecFile);
setenv('DK_HOST_TRACE', traceFile);
restoreEnv = onCleanup(@() setenv('DK_HOST_STIM', oldVec));
restoreEnv2 = onCleanup(@() setenv('DK_HOST_TRACE', oldTrace));
out = sim(mdl, 'ReturnWorkspaceOutputs', 'on');
result.outputs = cell(1, numel(ph.Outport));
for k = 1:numel(ph.Outport)
    d = out.logsout.get(sprintf('out%d', k)).Values.Data;
    % One column per step for every port shape.
    if ndims(d) == 3
        d = reshape(d, [], size(d, 3));
    else
        d = d.';
    end
    result.outputs{k} = d;
end
result.trace = '';
if isfile(traceFile)
    result.trace = fileread(traceFile);
end
end

function s = dialogText(cls, name, value)
% Callers give numbers; dropdown parameters take the matching label.
% Reference: plans/20261222_155722_readable-mask-dropdowns.md
s = devkit_MPC5744P_coder.DriverBlock.paramLabel(cls, name, value);
end

function endRun(mdl, old, work)
% Undo one harness run in order: model, current folder, work folder.
if bdIsLoaded(mdl)
    close_system(mdl, 0);
end
cd(old);
rmdir(work, 's');
end
