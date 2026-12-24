function file = hellotick_build(backend, runtime, outDir)
% Purpose: Build one HelloTick example (XCP on CAN, RGB blink at 100 Hz, 1 kHz and 10 kHz with
%   per-LED XCP enables, a tunable sine and a filtered potentiometer) from a single specification.
% Rationale: The four examples differ only in block library and runtime, so one generator keeps
%   them identical (HT-001).
% Assumptions: devkit_MPC5744P_init has put the backend library on the path.
% Constraints: Base rate 50 us; every task rate is an integer multiple of it.
% Reference: Req: HT-001, plans/20261224_162120_hellotick-xcp-examples.md
% Reference: Req: HT-002, plans/20261224_162120_hellotick-xcp-examples.md
% Reference: Req: HT-003, plans/20261224_162120_hellotick-xcp-examples.md
% Reference: Req: HT-004, plans/20261224_162120_hellotick-xcp-examples.md
% Reference: Req: HT-005, plans/20261224_162120_hellotick-xcp-examples.md
% Reference: Req: HT-006, plans/20261224_162120_hellotick-xcp-examples.md
arguments
    backend (1,:) char {mustBeMember(backend, {'tlc', 'coder'})}
    runtime (1,:) char {mustBeMember(runtime, {'FreeRTOS', 'BareMetal'})}
    outDir (1,:) char = fullfile(fileparts(mfilename('fullpath')), ['HelloTick_' runtime '_' backend])
end
lib = ['devkit_MPC5744P_' backend];
m = ['HelloTick_' runtime '_' backend];
if bdIsLoaded(m)
    close_system(m, 0);
end
load_system(lib);
new_system(m);
closer = onCleanup(@() close_system(m, 0));

% XCP calibrations in the base workspace from PreLoadFcn (R2018b cannot load a Simulink.Parameter
% saved in a newer model workspace).
set_param(m, 'PreLoadFcn', paramScript());
evalin('base', get_param(m, 'PreLoadFcn'));
set_param(m, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '5e-05', ...
    'StopTime', '10', 'AutoInsertRateTranBlk', 'on');
setTarget(m, backend, runtime);

L = [lib '/'];
% HT-003/HT-004: square-wave frequency f toggles every 1/(2f).
buildBlink(m, L, 'Red', 'redEnable', 0.005, [40 40]);
buildBlink(m, L, 'Green', 'greenEnable', 0.0005, [40 140]);
buildBlink(m, L, 'Blue', 'blueEnable', 5e-05, [40 240]);
buildSine(m, [40 340]);
buildPot(m, L, [40 440]);
% The TLC S-function takes the station name as a quoted MATLAB string.
stationId = 'HelloTick';
if strcmp(backend, 'tlc')
    stationId = '''HelloTick''';
end
% HT-002: XCP on FlexCAN_0, 500 kbit/s, CRO 0x7E0, DTO 0x7E1, DAQ event 10 ms.
add_block([L 'FlexCAN Config'], [m '/FlexCanConfig'], 'Position', [300 40 450 110], ...
    'module', 'FlexCAN_0 (PB0 TX, PB1 RX)', 'bitrate', '500 kbit/s');
add_block([L 'XCP Server on CAN'], [m '/XcpCan'], 'Position', [300 140 450 210], ...
    'module', 'FlexCAN_0', 'extended', 'Standard (11-bit)', ...
    'station_id', stationId, 'sample_time', '0.01');
add_block([L 'ADC Config'], [m '/AdcConfig'], 'Position', [300 240 450 310], ...
    'module', 'ADC_1', 'align', 'Right, 12 bits (0 to 4095)');

if ~isfolder(outDir)
    mkdir(outDir);
end
file = fullfile(outDir, [m '.slx']);
addpath(fullfile(fileparts(fileparts(mfilename('fullpath'))), 'devkit_MPC5744P_coder', 'tools'));
save_for_release(m, file);
end

function s = paramScript()
% PreLoadFcn text defining the six XCP measurements and six calibrations as exported globals.
defs = {'redEnable', 'false', 'boolean'; 'greenEnable', 'false', 'boolean'; ...
    'blueEnable', 'false', 'boolean'; 'sineAmp', '1', 'single'; ...
    'sineFreqHz', '1', 'single'; 'tau', '1', 'single'};
% XCP measurements: exported Simulink.Signal objects the test-pointed lines resolve to.
sigs = {'sine', 'single'; 'pot', 'single'; 'potFiltered', 'single'; ...
    'redLed', 'boolean'; 'greenLed', 'boolean'; 'blueLed', 'boolean'};
s = '';
for k = 1:size(sigs, 1)
    s = [s sprintf(['%s = Simulink.Signal; %s.DataType = ''%s''; ' ...
        '%s.StorageClass = ''ExportedGlobal''; '], sigs{k, 1}, sigs{k, 1}, sigs{k, 2}, ...
        sigs{k, 1})]; %#ok<AGROW>
end
for k = 1:size(defs, 1)
    s = [s sprintf(['%s = Simulink.Parameter(%s); %s.DataType = ''%s''; ' ...
        '%s.StorageClass = ''ExportedGlobal''; '], defs{k, 1}, defs{k, 2}, defs{k, 1}, ...
        defs{k, 3}, defs{k, 1})]; %#ok<AGROW>
end
end

function setTarget(m, backend, runtime)
% Select the backend's MPC5744P target with the chosen runtime and the flash link map.
if strcmp(backend, 'tlc')
    set_param(m, 'SystemTargetFile', 'devkit_MPC5744P_tlc.tlc');
    set_param(m, 'DkRuntime', runtime, 'DkMemory', 'Flash');
else
    cs = devkit_MPC5744P_coder.targetConfig('Runtime', lower(runtime), 'Memory', 'flash');
    attachConfigSet(m, cs, true);
    setActiveConfigSet(m, cs.Name);
end
end

function s = newSub(m, name, xy)
% Empty virtual subsystem holding one feature.
s = [m '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [160 60]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
end

function term(s, port)
% Terminate an unused output port.
name = ['T_' strrep(port, '/', '_')];
add_block('simulink/Sinks/Terminator', [s '/' name]);
add_line(s, port, [name '/1']);
end

function testPoint(s, block, port, name)
% Name a signal after its Simulink.Signal object and test-point it, so it is an exported
% global that xcp-a2l lists as a measurement.
ph = get_param([s '/' block], 'PortHandles');
set_param(ph.Outport(port), 'Name', name, 'MustResolveToSignalObject', 'on', 'TestPoint', 'on');
end

function buildBlink(m, L, color, enable, half, xy)
% Toggle every half period; the LED is held off while its enable is 0.
s = newSub(m, [color 'Blink'], xy);
ts = num2str(half, 17);
add_block('simulink/Discrete/Unit Delay', [s '/State'], 'SampleTime', ts, 'InitialCondition', 'false');
add_block('simulink/Logic and Bit Operations/Logical Operator', [s '/Toggle'], 'Operator', 'NOT');
add_block('simulink/Sources/Constant', [s '/Enable'], 'Value', enable, ...
    'OutDataTypeStr', 'boolean', 'SampleTime', ts);
add_block('simulink/Logic and Bit Operations/Logical Operator', [s '/Gate'], 'Operator', 'AND');
add_block([L 'Board RGB LED Channel'], [s '/LED'], 'color', color, 'sample_time', ts);
add_line(s, 'State/1', 'Toggle/1');
add_line(s, 'Toggle/1', 'State/1');
add_line(s, 'Toggle/1', 'Gate/1');
add_line(s, 'Enable/1', 'Gate/2');
add_line(s, 'Gate/1', 'LED/1');
term(s, 'LED/1');
testPoint(s, 'Gate', 1, [lower(color) 'Led']);
end

function buildSine(m, xy)
% HT-005: sine = sineAmp * sin(2*pi*sineFreqHz*t) every 10 ms, t from the model clock.
s = newSub(m, 'Sine', xy);
add_block('simulink/Sources/Digital Clock', [s '/Time'], 'SampleTime', '0.01');
add_block('simulink/Sources/Constant', [s '/Freq'], 'Value', 'sineFreqHz', ...
    'OutDataTypeStr', 'single', 'SampleTime', '0.01');
add_block('simulink/Sources/Constant', [s '/Amp'], 'Value', 'sineAmp', ...
    'OutDataTypeStr', 'single', 'SampleTime', '0.01');
add_block('simulink/Signal Attributes/Data Type Conversion', [s '/FreqD'], 'OutDataTypeStr', 'double');
add_block('simulink/Math Operations/Product', [s '/FT'], 'Inputs', '2');
add_block('simulink/Math Operations/Gain', [s '/TwoPi'], 'Gain', '2*pi');
add_block('simulink/Math Operations/Trigonometric Function', [s '/Sin'], 'Operator', 'sin');
add_block('simulink/Signal Attributes/Data Type Conversion', [s '/SinS'], 'OutDataTypeStr', 'single');
add_block('simulink/Math Operations/Product', [s '/Scale'], 'Inputs', '2');
add_line(s, 'Time/1', 'FT/1');
add_line(s, 'Freq/1', 'FreqD/1');
add_line(s, 'FreqD/1', 'FT/2');
add_line(s, 'FT/1', 'TwoPi/1');
add_line(s, 'TwoPi/1', 'Sin/1');
add_line(s, 'Sin/1', 'SinS/1');
add_line(s, 'SinS/1', 'Scale/1');
add_line(s, 'Amp/1', 'Scale/2');
term(s, 'Scale/1');
testPoint(s, 'Scale', 1, 'sine');
end

function buildPot(m, L, xy)
% HT-006: raw ADC counts as single, first-order low pass with tunable tau, every 10 ms.
s = newSub(m, 'Potentiometer', xy);
add_block([L 'Board Potentiometer'], [s '/Pot'], 'sample_time', '0.01');
term(s, 'Pot/2');
add_block('simulink/Signal Attributes/Data Type Conversion', [s '/Counts'], 'OutDataTypeStr', 'single');
add_block('simulink/Sources/Constant', [s '/Tau'], 'Value', 'tau', ...
    'OutDataTypeStr', 'single', 'SampleTime', '0.01');
add_block('simulink/User-Defined Functions/MATLAB Function', [s '/Lowpass']);
chart = find(sfroot, '-isa', 'Stateflow.EMChart', 'Path', [s '/Lowpass']);
chart.Script = sprintf([ ...
    'function y = Lowpass(u, tau)\n' ...
    '%% y += alpha*(u - y), alpha = Ts/(tau + Ts), Ts = 10 ms; tau <= 0 passes u through.\n' ...
    '%% Starts at the first sample so the output does not ramp up from 0.\n' ...
    'persistent state\n' ...
    'if isempty(state)\n' ...
    '    state = u;\n' ...
    'end\n' ...
    'Ts = single(0.01);\n' ...
    'if tau <= single(0)\n' ...
    '    alpha = single(1);\n' ...
    'else\n' ...
    '    alpha = Ts / (tau + Ts);\n' ...
    'end\n' ...
    'state = state + alpha * (u - state);\n' ...
    'y = state;\n']);
add_line(s, 'Pot/1', 'Counts/1');
add_line(s, 'Counts/1', 'Lowpass/1');
add_line(s, 'Tau/1', 'Lowpass/2');
term(s, 'Lowpass/1');
testPoint(s, 'Counts', 1, 'pot');
testPoint(s, 'Lowpass', 1, 'potFiltered');
end
