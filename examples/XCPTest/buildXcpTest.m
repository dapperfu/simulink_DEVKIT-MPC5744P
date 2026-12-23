function file = buildXcpTest(outDir)
% Purpose: Generate XCPTest.slx from scratch with the Path B
%   (devkit_MPC5744P_coder) library on the FreeRTOS runtime.
% Rationale: The model is data written by code, so it can be regenerated and
%   reviewed as text. Each feature's logic sits in an atomic subsystem with
%   ports only, apart from the driver blocks, so the test harness can copy and
%   exercise it without hardware. Every block gets an explicit position.
% Assumptions: devkit_MPC5744P_coder is on the path. XCPTest_init.m is next to
%   this file. The target is GRT based, so Embedded Coder is not needed.
% Constraints: Saved for R2026a and later.
% Reference: plans/20261223_011024_xcptest-example-tunable-flexpwm.md
arguments
    outDir (1,:) char = fileparts(mfilename('fullpath'))
end
m = 'XCPTest';
lib = 'devkit_MPC5744P_coder/';
if bdIsLoaded(m)
    close_system(m, 0);
end
load_system('devkit_MPC5744P_coder');
addpath(fileparts(mfilename('fullpath')));
XCPTest_init();
new_system(m);
closer = onCleanup(@() close_system(m, 0));
set_param(m, 'PreLoadFcn', 'XCPTest_init;', ...
    'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', 'TsBase', ...
    'StopTime', '20', 'EnableMultiTasking', 'on', 'AutoInsertRateTranBlk', 'on', ...
    'SignalResolutionControl', 'UseLocalSettings');
setTarget(m);

buildSine(m, [40 40]);
buildLeds(m, lib, [40 160]);
buildHeartbeat(m, lib, [40 280]);
buildPwm(m, lib, [40 400]);
buildXcp(m, lib, [340 40]);

fitAll(m);
file = fullfile(outDir, [m '.slx']);
addpath(fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'devkit_MPC5744P_coder', 'tools'));
% The demo targets R2026a and later, newer than the R2018a library default.
save_for_release(m, file, 'R2026A');
end

function setTarget(m)
% Purpose: Select the Path B target with the FreeRTOS runtime and flash map.
try
    cs = devkit_MPC5744P_coder.targetConfig('Runtime', 'freertos', 'Memory', 'flash');
    attachConfigSet(m, cs, true);
    setActiveConfigSet(m, cs.Name);
    set_param(m, 'FixedStep', 'TsBase', 'StopTime', '20', 'EnableMultiTasking', 'on');
catch err
    warning('devkit_MPC5744P:target:setting', ...
        'Example %s keeps the default target: %s', m, err.message);
end
end

function p = at(col, row, w, h)
% Grid position: columns 220 px apart, rows 90 px apart, flow left to right.
arguments
    col
    row
    w = 120
    h = 50
end
x = 40 + 220 * col;
y = 40 + 90 * row;
p = [x y x + w y + h];
end

function s = newSub(parent, name, pos, nIn, nOut)
% Subsystem with nIn inports and nOut outports; atomic when it has ports.
s = [parent '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', pos);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
for k = 1:nIn
    add_block('simulink/Sources/In1', sprintf('%s/In%d', s, k), 'Position', at(0, k - 1, 30, 14));
end
for k = 1:nOut
    add_block('simulink/Sinks/Out1', sprintf('%s/Out%d', s, k), 'Position', at(5, k - 1, 30, 14));
end
if nIn + nOut > 0
    set_param(s, 'TreatAsAtomicUnit', 'on');
end
end

function blk(s, src, name, pos, varargin)
add_block(src, [s '/' name], 'Position', pos, varargin{:});
end

function constant(s, name, value, type, ts, col, row)
% Constant sized so its full value shows in the icon.
w = max(60, 9 * numel(value) + 20);
blk(s, 'simulink/Sources/Constant', name, at(col, row, w, 30), 'Value', value, ...
    'OutDataTypeStr', type, 'SampleTime', ts);
end

function wire(s, a, b)
add_line(s, a, b, 'autorouting', 'smart');
end

function term(s, port, col, row)
name = ['T_' strrep(port, '/', '_')];
blk(s, 'simulink/Sinks/Terminator', name, at(col, row, 30, 30));
wire(s, port, [name '/1']);
end

function testPoint(s, block, port, name)
% Name the signal after its Simulink.Signal object and make it a test point,
% so it is a fixed exported global for XCP measurement.
ph = get_param([s '/' block], 'PortHandles');
set_param(ph.Outport(port), 'Name', name, 'MustResolveToSignalObject', 'on', 'TestPoint', 'on');
end

function mlFcn(s, name, pos, script)
add_block('simulink/User-Defined Functions/MATLAB Function', [s '/' name], 'Position', pos);
chart = find(sfroot, '-isa', 'Stateflow.EMChart', 'Path', [s '/' name]);
chart.Script = script;
end

function buildSine(m, xy)
% sineOut = sineAmp * sin(phase); phase += 2*pi*sineFreqHz*TsApp, wrapped to
% 0..2*pi, so a retuned frequency keeps the phase continuous.
s = newSub(m, 'Sine', [xy xy + [180 70]], 0, 0);
a = newSub(s, 'SineAlgorithm', at(0, 0, 160, 60), 0, 1);
term(s, 'SineAlgorithm/1', 1, 0);
ts = evalin('base', 'TsApp');
constant(a, 'Freq', 'sineFreqHz', 'single', 'TsApp', 0, 0);
mlFcn(a, 'PhaseStep', at(1, 0, 120, 60), sprintf(['function ph = phaseStep(f, prev)\n' ...
    '%% Advance the phase by one TsApp = %g s step and wrap it to 0..2*pi.\n' ...
    'ph = mod(prev + single(2 * pi) * f * single(%g), single(2 * pi));\nend\n'], ts, ts));
blk(a, 'simulink/Discrete/Unit Delay', 'PhaseDelay', at(1, 2, 60, 40), ...
    'InitialCondition', 'single(0)', 'SampleTime', 'TsApp', 'Orientation', 'left');
blk(a, 'simulink/Math Operations/Trigonometric Function', 'Sin', at(2, 0, 60, 40), 'Operator', 'sin');
constant(a, 'Amp', 'sineAmp', 'single', 'TsApp', 2, 1);
blk(a, 'simulink/Math Operations/Product', 'Scale', at(3, 0, 50, 60), 'OutDataTypeStr', 'single');
wire(a, 'Freq/1', 'PhaseStep/1');
wire(a, 'PhaseDelay/1', 'PhaseStep/2');
wire(a, 'PhaseStep/1', 'PhaseDelay/1');
wire(a, 'PhaseStep/1', 'Sin/1');
wire(a, 'Sin/1', 'Scale/1');
wire(a, 'Amp/1', 'Scale/2');
wire(a, 'Scale/1', 'Out1/1');
testPoint(a, 'PhaseStep', 1, 'sinePhase');
testPoint(a, 'Scale', 1, 'sineOut');
end

function buildLeds(m, lib, xy)
% Red and blue follow their boolean XCP calibrations; green blinks at 1 Hz
% while greenLedOn is true.
s = newSub(m, 'Leds', [xy xy + [180 70]], 0, 0);
colors = {'Red', 'Green', 'Blue'};
for k = 1:3
    c = colors{k};
    constant(s, [c 'On'], [lower(c) 'LedOn'], 'boolean', 'TsApp', 0, k - 1);
    blk(s, [lib 'Board RGB LED Channel'], [c 'Led'], at(2, k - 1, 120, 50), ...
        'color', c, 'sample_time', 'TsApp');
    if strcmp(c, 'Green')
        buildGreenBlink(s, at(1, k - 1, 120, 50));
        wire(s, [c 'On/1'], 'GreenBlink/1');
        wire(s, 'GreenBlink/1', [c 'Led/1']);
    else
        wire(s, [c 'On/1'], [c 'Led/1']);
    end
    term(s, [c 'Led/1'], 3, k - 1);
end
end

function buildGreenBlink(s, pos)
% 1 Hz square wave (0.5 s high, 0.5 s low) gated by the enable input.
a = newSub(s, 'GreenBlink', pos, 1, 1);
half = round(0.5 / evalin('base', 'TsApp'));        % steps per half period
blk(a, 'simulink/Sources/Counter Limited', 'Step', at(1, 1, 60, 40), ...
    'uplimit', num2str(2 * half - 1), 'tsamp', 'TsApp');
blk(a, 'simulink/Logic and Bit Operations/Compare To Constant', 'High', at(2, 1, 80, 40), ...
    'relop', '<', 'const', num2str(half));
blk(a, 'simulink/Logic and Bit Operations/Logical Operator', 'Gate', at(3, 0, 50, 60), ...
    'Operator', 'AND');
wire(a, 'Step/1', 'High/1');
wire(a, 'In1/1', 'Gate/1');
wire(a, 'High/1', 'Gate/2');
wire(a, 'Gate/1', 'Out1/1');
testPoint(a, 'Gate', 1, 'greenLed');
end

function buildHeartbeat(m, lib, xy)
% uint8 counter, +1 per second, wraps 255 to 0, sent on 0x1A1 every second.
s = newSub(m, 'Heartbeat', [xy xy + [180 70]], 0, 0);
a = newSub(s, 'HeartbeatAlgorithm', at(0, 0, 160, 60), 0, 1);
blk(a, 'simulink/Sources/Counter Limited', 'Counter', at(0, 0, 60, 40), ...
    'uplimit', '255', 'tsamp', 'TsHb');
blk(a, 'simulink/Signal Attributes/Data Type Conversion', 'ToU8', at(1, 0, 80, 40), ...
    'OutDataTypeStr', 'uint8');
wire(a, 'Counter/1', 'ToU8/1');
wire(a, 'ToU8/1', 'Out1/1');
testPoint(a, 'ToU8', 1, 'heartbeat');
mlFcn(s, 'PackHb', at(1, 0, 100, 50), sprintf(['function d = packHb(x)\n' ...
    '%% One-byte payload, rest zero.\nd = uint8([x; 0; 0; 0; 0; 0; 0; 0]);\nend\n']));
blk(s, [lib 'FlexCAN Transmit'], 'TxHb', at(2, 0, 120, 50), 'module', 'FlexCAN_0', ...
    'id', num2str(hex2dec('1A1')), 'extended', 'Standard (11-bit)', ...
    'dlc', '1 bytes', 'sample_time', 'TsHb');
wire(s, 'HeartbeatAlgorithm/1', 'PackHb/1');
wire(s, 'PackHb/1', 'TxHb/1');
term(s, 'TxHb/1', 3, 0);
end

function buildPwm(m, lib, xy)
% Three FlexPWM outputs, one per submodule, with XCP-tunable frequency and
% duty. PwmLimits clamps the calibrations to 10..100 kHz and 0..1.
s = newSub(m, 'Pwm', [xy xy + [180 70]], 0, 0);
% tag, module, submodule, channel, pad (MSCR), header pin
ch = {
    'pwm0', 'FlexPWM_0', 'Submodule 0', 'A', 11, 'J1-01 PA11'
    'pwm1', 'FlexPWM_0', 'Submodule 3', 'B', 3,  'J1-02 PA3'
    'pwm2', 'FlexPWM_1', 'Submodule 2', 'A', 4,  'J1-04 PA4'
    };
lim = newSub(s, 'PwmLimits', at(1, 0, 140, 520), 6, 6);
for k = 1:3
    tag = ch{k, 1};
    constant(s, [tag 'Duty'], [tag 'Duty'], 'single', 'TsApp', 0, 2 * k - 2);
    constant(s, [tag 'Freq'], [tag 'FreqHz'], 'uint32', 'TsApp', 0, 2 * k - 1);
    wire(s, [tag 'Duty/1'], sprintf('PwmLimits/%d', 2 * k - 1));
    wire(s, [tag 'Freq/1'], sprintf('PwmLimits/%d', 2 * k));
    blk(lim, 'simulink/Discontinuities/Saturation', sprintf('DutyLimit%d', k - 1), ...
        at(2, 2 * k - 2, 60, 40), 'UpperLimit', '1', 'LowerLimit', '0');
    blk(lim, 'simulink/Discontinuities/Saturation', sprintf('FreqLimit%d', k - 1), ...
        at(2, 2 * k - 1, 60, 40), 'UpperLimit', '100000', 'LowerLimit', '10000');
    movePorts(lim, k);
    wire(lim, sprintf('In%d/1', 2 * k - 1), sprintf('DutyLimit%d/1', k - 1));
    wire(lim, sprintf('In%d/1', 2 * k), sprintf('FreqLimit%d/1', k - 1));
    wire(lim, sprintf('DutyLimit%d/1', k - 1), sprintf('Out%d/1', 2 * k - 1));
    wire(lim, sprintf('FreqLimit%d/1', k - 1), sprintf('Out%d/1', 2 * k));
    out = [upper(tag(1)) tag(2:end) 'Out'];
    blk(s, [lib 'FlexPWM Output'], out, at(2, 2 * k - 2, 150, 120), ...
        'module', ch{k, 2}, 'submodule', ch{k, 3}, 'channel', ch{k, 4}, ...
        'pad', num2str(ch{k, 5}), 'frequency_hz', num2str(evalin('base', [tag 'FreqHz.Value'])), ...
        'sample_time', 'TsApp');
    set_param([s '/' out], 'Description', ch{k, 6});
    wire(s, sprintf('PwmLimits/%d', 2 * k - 1), [out '/1']);
    wire(s, sprintf('PwmLimits/%d', 2 * k), [out '/2']);
    testPoint(s, out, 1, [tag 'Status']);
    term(s, [out '/1'], 3, 2 * k - 2);
end
end

function movePorts(lim, k)
% Inport/outport pair rows match the saturation rows inside PwmLimits.
for r = [2 * k - 1, 2 * k]
    set_param(sprintf('%s/In%d', lim, r), 'Position', at(0, r - 1, 30, 14) + [0 13 0 13]);
    set_param(sprintf('%s/Out%d', lim, r), 'Position', at(4, r - 1, 30, 14) + [0 13 0 13]);
end
end

function buildXcp(m, lib, xy)
% XCP servers on CAN (FlexCAN0, CRO 0x7E0 / DTO 0x7E1, shared with the
% heartbeat; bit rate from the FlexCAN Config block) and on UART (LINFlexD_1, the PC serial link
% per HW-07-1, 115200 8N1 from the UART Config block). They step at the 1 ms base rate (XCP-012, XCP-012-2).
add_block([lib 'XCP Server on CAN'], [m '/XcpCan'], 'Position', [xy xy + [160 60]], ...
    'module', 'FlexCAN_0', 'extended', 'Standard (11-bit)', ...
    'cro_id', num2str(hex2dec('7E0')), 'dto_id', num2str(hex2dec('7E1')), ...
    'station_id', 'XCPTest', 'sample_time', 'TsBase');
add_block([lib 'XCP Server on UART'], [m '/XcpUart'], 'Position', [xy + [0 120] xy + [160 180]], ...
    'instance', 'LINFlexD_1', 'station_id', 'XCPTest', ...
    'sample_time', 'TsBase');
% FlexCAN_0 bit rate for the heartbeat and XCP on CAN (HW-01-6: one
% config block per module).
add_block([lib 'FlexCAN Config'], [m '/FlexCanConfig'], 'Position', [xy + [0 240] xy + [160 300]], ...
    'module', 'FlexCAN_0 (PB0 TX, PB1 RX)', 'bitrate', '500 kbit/s');
% LINFlexD_1 at 115200 8N1 for XCP on UART (one UART Config block).
add_block([lib 'UART Config'], [m '/UartConfig'], 'Position', [xy + [0 340] xy + [160 400]], ...
    'baud', '115200 bit/s', 'parity', 'None', 'stop_bits', '1 stop bit');
end

function fitAll(m)
% Show every block name and fit each system to its window before saving.
systems = [{m}; find_system(m, 'LookUnderMasks', 'all', 'FollowLinks', 'off', ...
    'BlockType', 'SubSystem')];
blocks = find_system(m, 'LookUnderMasks', 'all', 'FollowLinks', 'off', 'Type', 'Block');
for k = 1:numel(blocks)
    set_param(blocks{k}, 'ShowName', 'on');
end
for k = 1:numel(systems)
    if k == 1 || isempty(get_param(systems{k}, 'ReferenceBlock'))
        open_system(systems{k});
        set_param(systems{k}, 'ZoomFactor', 'FitSystem');
    end
end
end
