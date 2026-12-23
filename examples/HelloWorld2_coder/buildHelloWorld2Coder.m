function file = buildHelloWorld2Coder(outDir)
% Purpose: Generate HelloWorld2_coder.slx from scratch with the Path B
%   (devkit_MPC5744P_coder) library on the FreeRTOS runtime.
% Rationale: The model is data written by code, so it can be regenerated and
%   reviewed as text. Each feature's logic sits in an atomic subsystem with
%   ports only, apart from the driver blocks, so the test harness can copy and
%   exercise it without hardware.
% Assumptions: devkit_MPC5744P_coder is on the path. HelloWorld2_init.m is next
%   to this file. The target is GRT based, so Embedded Coder is not needed.
% Constraints: Saved for R2026a and later.
% Reference: plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md
arguments
    outDir (1,:) char = fileparts(mfilename('fullpath'))
end
m = 'HelloWorld2_coder';
lib = 'devkit_MPC5744P_coder/';
if bdIsLoaded(m)
    close_system(m, 0);
end
load_system('devkit_MPC5744P_coder');
addpath(fileparts(mfilename('fullpath')));
HelloWorld2_init();
new_system(m);
closer = onCleanup(@() close_system(m, 0));
set_param(m, 'PreLoadFcn', 'HelloWorld2_init;', ...
    'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '0.001', ...
    'StopTime', '20', 'EnableMultiTasking', 'on', 'AutoInsertRateTranBlk', 'on', ...
    'SignalResolutionControl', 'UseLocalSettings');
setTarget(m);

buildSw1Filters(m, lib, [40 40]);
buildHeartbeat(m, lib, [40 180]);
buildSquareWave(m, lib, [40 280]);
buildRedLed(m, lib, [40 380]);
buildGreenLed(m, lib, [40 480]);
buildBlueLed(m, lib, [40 580]);
buildXcp(m, lib, [300 40]);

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
    set_param(m, 'FixedStep', '0.001', 'StopTime', '20', 'EnableMultiTasking', 'on');
catch err
    warning('devkit_MPC5744P:target:setting', ...
        'Example %s keeps the default target: %s', m, err.message);
end
end

function s = newSub(parent, name, xy, nIn, nOut)
% Subsystem with nIn inports and nOut outports; atomic when it has ports.
s = [parent '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [180 70]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
for k = 1:nIn
    add_block('simulink/Sources/In1', sprintf('%s/In%d', s, k));
end
for k = 1:nOut
    add_block('simulink/Sinks/Out1', sprintf('%s/Out%d', s, k));
end
if nIn + nOut > 0
    set_param(s, 'TreatAsAtomicUnit', 'on');
end
end

function blk(s, src, name, varargin)
add_block(src, [s '/' name], varargin{:});
end

function wire(s, a, b)
add_line(s, a, b, 'autorouting', 'smart');
end

function term(s, port)
name = ['T_' strrep(port, '/', '_')];
add_block('simulink/Sinks/Terminator', [s '/' name]);
wire(s, port, [name '/1']);
end

function testPoint(s, block, port, name)
% Name the signal after its Simulink.Signal object and make it a test point,
% so it is a fixed exported global for XCP measurement.
ph = get_param([s '/' block], 'PortHandles');
set_param(ph.Outport(port), 'Name', name, 'MustResolveToSignalObject', 'on', 'TestPoint', 'on');
end

function mlFcn(s, name, script, outSize, inSizes)
% MATLAB Function block with the given body. Port sizes are stated, because
% the loops through Unit Delays leave them otherwise underspecified.
arguments
    s
    name
    script
    outSize = '1'
    inSizes = {}
end
add_block('simulink/User-Defined Functions/MATLAB Function', [s '/' name]);
chart = find(sfroot, '-isa', 'Stateflow.EMChart', 'Path', [s '/' name]);
chart.Script = script;
for k = 1:numel(chart.Inputs)
    sz = '1';
    if k <= numel(inSizes)
        sz = inSizes{k};
    end
    chart.Inputs(k).Props.Array.Size = sz;
end
chart.Outputs(1).Props.Array.Size = outSize;
end

function buildSw1Filters(m, lib, xy)
% SW1 at 50 ms through two first-order low-pass filters (tauFast, tauSlow).
s = newSub(m, 'Sw1Filters', xy, 0, 0);
blk(s, [lib 'Board User Switch'], 'SW1', 'sw', 'SW1', 'sample_time', 'Ts');
term(s, 'SW1/2');
blk(s, 'simulink/Signal Attributes/Data Type Conversion', 'Sw1Raw', 'OutDataTypeStr', 'uint8');
wire(s, 'SW1/1', 'Sw1Raw/1');
testPoint(s, 'Sw1Raw', 1, 'sw1Raw');
a = newSub(s, 'Sw1Algorithm', [300 40], 1, 3);
wire(s, 'Sw1Raw/1', 'Sw1Algorithm/1');
blk(a, 'simulink/Signal Attributes/Data Type Conversion', 'ToSingle', 'OutDataTypeStr', 'single');
wire(a, 'In1/1', 'ToSingle/1');
testPoint(a, 'ToSingle', 1, 'sw1Float');
lowPass(a, 'Fast', 'tauFast', 'sw1Filt1s', 2);
lowPass(a, 'Slow', 'tauSlow', 'sw1Filt10s', 3);
wire(a, 'ToSingle/1', 'Out1/1');
canTx(s, lib, 'Sw1Raw/1', 'Raw', hex2dec('0A0'), 'uint8', 'Ts');
canTx(s, lib, 'Sw1Algorithm/2', 'Fast', hex2dec('0A1'), 'single', 'Ts');
canTx(s, lib, 'Sw1Algorithm/3', 'Slow', hex2dec('0A2'), 'single', 'Ts');
term(s, 'Sw1Algorithm/1');
end

function lowPass(a, tag, tau, sig, outPort)
% y(k) = y(k-1) + c*(x - y(k-1)), c = 1 - exp(-Ts/tau); tau is tunable over XCP.
blk(a, 'simulink/Sources/Constant', ['Tau' tag], 'Value', tau, 'OutDataTypeStr', 'single', ...
    'SampleTime', 'Ts');
ts = evalin('base', 'Ts');
mlFcn(a, ['Coef' tag], sprintf(['function c = coef%s(tau)\n' ...
    '%% Discrete first-order low-pass coefficient for the Ts = %g s step.\n' ...
    'c = single(1) - exp(-single(%g) / max(tau, single(%g)));\nend\n'], tag, ts, ts, ts));
blk(a, 'simulink/Math Operations/Sum', ['Err' tag], 'Inputs', '+-', 'OutDataTypeStr', 'single');
blk(a, 'simulink/Math Operations/Product', ['Step' tag], 'OutDataTypeStr', 'single');
blk(a, 'simulink/Math Operations/Sum', ['Acc' tag], 'Inputs', '++', 'OutDataTypeStr', 'single');
blk(a, 'simulink/Discrete/Unit Delay', ['State' tag], 'InitialCondition', 'single(0)', ...
    'SampleTime', 'Ts');
wire(a, ['Tau' tag '/1'], ['Coef' tag '/1']);
wire(a, 'ToSingle/1', ['Err' tag '/1']);
wire(a, ['State' tag '/1'], ['Err' tag '/2']);
wire(a, ['Coef' tag '/1'], ['Step' tag '/1']);
wire(a, ['Err' tag '/1'], ['Step' tag '/2']);
wire(a, ['Step' tag '/1'], ['Acc' tag '/1']);
wire(a, ['State' tag '/1'], ['Acc' tag '/2']);
wire(a, ['Acc' tag '/1'], ['State' tag '/1']);
wire(a, ['Acc' tag '/1'], sprintf('Out%d/1', outPort));
testPoint(a, ['Acc' tag], 1, sig);
end

function buildHeartbeat(m, lib, xy)
% uint8 counter, +1 per Ts frame, wraps 255 to 0, on 0x0B1.
s = newSub(m, 'Heartbeat', xy, 0, 0);
blk(s, 'simulink/Sources/Counter Limited', 'Counter', 'uplimit', '255', 'tsamp', 'Ts');
blk(s, 'simulink/Signal Attributes/Data Type Conversion', 'ToU8', 'OutDataTypeStr', 'uint8');
wire(s, 'Counter/1', 'ToU8/1');
testPoint(s, 'ToU8', 1, 'heartbeat');
canTx(s, lib, 'ToU8/1', 'Hb', hex2dec('0B1'), 'uint8', 'Ts');
end

function buildSquareWave(m, lib, xy)
% Ts task: bit 0 high for 0.5 s, low for 0.5 s (1 Hz), sent every Ts on 0x0B2.
s = newSub(m, 'SquareWave', xy, 0, 0);
a = newSub(s, 'SquareAlgorithm', [40 40], 0, 1);
half = round(0.5 / evalin('base', 'Ts'));             % steps per half period
blk(a, 'simulink/Sources/Counter Limited', 'Step', 'uplimit', num2str(2 * half - 1), 'tsamp', 'Ts');
blk(a, 'simulink/Logic and Bit Operations/Compare To Constant', 'High', 'relop', '<', ...
    'const', num2str(half));
blk(a, 'simulink/Signal Attributes/Data Type Conversion', 'ToU8', 'OutDataTypeStr', 'uint8');
wire(a, 'Step/1', 'High/1');
wire(a, 'High/1', 'ToU8/1');
wire(a, 'ToU8/1', 'Out1/1');
testPoint(a, 'ToU8', 1, 'squareWave');
canTx(s, lib, 'SquareAlgorithm/1', 'Sq', hex2dec('0B2'), 'uint8', 'Ts');
end

function buildRedLed(m, lib, xy)
% Red LED follows SW2.
s = newSub(m, 'RedLed', xy, 0, 0);
blk(s, [lib 'Board User Switch'], 'SW2', 'sw', 'SW2', 'sample_time', 'Ts');
term(s, 'SW2/2');
blk(s, 'simulink/Signal Attributes/Data Type Conversion', 'Pressed', 'OutDataTypeStr', 'boolean');
blk(s, [lib 'Board RGB LED Channel'], 'Red', 'color', 'Red', 'sample_time', 'Ts');
wire(s, 'SW2/1', 'Pressed/1');
wire(s, 'Pressed/1', 'Red/1');
term(s, 'Red/1');
testPoint(s, 'Pressed', 1, 'sw2Pressed');
end

function buildGreenLed(m, lib, xy)
% Pot read every Ts sets the green blink frequency, linear from greenFreqLowHz
% to greenFreqHighHz; a 1 ms task toggles the LED (software, its own rate).
s = newSub(m, 'GreenLed', xy, 0, 0);
blk(s, [lib 'Board Potentiometer'], 'Pot', 'sample_time', 'Ts');
term(s, 'Pot/2');
testPoint(s, 'Pot', 1, 'potRaw');
a = newSub(s, 'GreenAlgorithm', [300 40], 1, 2);
wire(s, 'Pot/1', 'GreenAlgorithm/1');
blk(a, 'simulink/Sources/Constant', 'Low', 'Value', 'greenFreqLowHz', 'OutDataTypeStr', 'single', ...
    'SampleTime', 'Ts');
blk(a, 'simulink/Sources/Constant', 'High', 'Value', 'greenFreqHighHz', ...
    'OutDataTypeStr', 'single', 'SampleTime', 'Ts');
mlFcn(a, 'PotToFreq', sprintf(['function f = potToFreq(pot, lo, hi)\n' ...
    '%% Linear map of the 12-bit pot to the blink frequency.\n' ...
    'f = lo + (hi - lo) * single(min(pot, uint16(4095))) / single(4095);\nend\n']));
blk(a, 'simulink/Signal Attributes/Rate Transition', 'ToFast', 'OutPortSampleTime', '0.001');
mlFcn(a, 'Blink', sprintf(['function led = blink(freq)\n' ...
    '%% Toggle twice per period: phase advances 2*freq*dt per 1 ms step.\n' ...
    'persistent phase state\n' ...
    'if isempty(phase)\n    phase = single(0);\n    state = false;\nend\n' ...
    'phase = phase + single(2) * freq * single(0.001);\n' ...
    'if phase >= single(1)\n    phase = phase - single(1);\n    state = ~state;\nend\n' ...
    'led = state;\nend\n']));
wire(a, 'In1/1', 'PotToFreq/1');
wire(a, 'Low/1', 'PotToFreq/2');
wire(a, 'High/1', 'PotToFreq/3');
wire(a, 'PotToFreq/1', 'ToFast/1');
wire(a, 'ToFast/1', 'Blink/1');
wire(a, 'PotToFreq/1', 'Out1/1');
wire(a, 'Blink/1', 'Out2/1');
testPoint(a, 'PotToFreq', 1, 'greenFreqHz');
testPoint(a, 'Blink', 1, 'greenLed');
blk(s, [lib 'Board RGB LED Channel'], 'Green', 'color', 'Green', 'sample_time', '0.001');
wire(s, 'GreenAlgorithm/2', 'Green/1');
term(s, 'Green/1');
term(s, 'GreenAlgorithm/1');
end

function buildXcp(m, lib, xy)
% XCP servers on CAN (FlexCAN0 shared with the app frames; the block's default
% CRO 0x7E0 / DTO 0x7E1)
% and on UART (LINFlexD 1, the OpenSDA link, 115200; LINFlexD 0 is LIN only,
% HW-07-1). They step at the 1 ms base rate, so DAQ event 0 samples every test
% point at 1 ms (XCP-012, XCP-012-2). FlexCAN_0 runs at 500 kbit/s from its
% FlexCAN Config block, LINFlexD_1 at 115200 8N1 from its UART Config block
% (HW-01-6).
add_block([lib 'FlexCAN Config'], [m '/FlexCanConfig'], 'Position', [xy + [0 200] xy + [140 260]], ...
    'module', 'FlexCAN_0 (PB0 TX, PB1 RX)', 'bitrate', '500 kbit/s');
add_block([lib 'XCP Server on CAN'], [m '/XcpCan'], 'Position', [xy xy + [140 60]], ...
    'module', 'FlexCAN_0', 'extended', 'Standard (11-bit)', ...
    'station_id', 'HelloWorld2', 'sample_time', '0.001');
add_block([lib 'UART Config'], [m '/UartConfig'], 'Position', [xy + [0 300] xy + [140 360]], ...
    'baud', '115200 bit/s', 'parity', 'None', 'stop_bits', '1 stop bit');
add_block([lib 'XCP Server on UART'], [m '/XcpUart'], 'Position', [xy + [0 100] xy + [140 160]], ...
    'instance', 'LINFlexD_1', 'station_id', 'HelloWorld2', ...
    'sample_time', '0.001');
% ADC_1 settings for the GreenLed potentiometer (HW-03-2): fastest clock, longest
% sample phase for the high-impedance wiper, 0..4095.
add_block([lib 'ADC Config'], [m '/AdcConfig'], 'Position', [xy + [0 400] xy + [140 460]], ...
    'module', 'ADC_1', 'clock', '80 MHz (fastest)', 'align', 'Right, 12 bits (0 to 4095)');
end

function buildBlueLed(m, lib, xy)
% Blue LED set by bit 0 of byte 0 of 0x0C0; holds the last value received.
s = newSub(m, 'BlueLed', xy, 0, 0);
blk(s, [lib 'FlexCAN Receive'], 'CanRx', 'module', 'FlexCAN_0', ...
    'id', num2str(hex2dec('0C0')), 'extended', 'Standard (11-bit)', 'id_mask', '2047', 'sample_time', 'Ts');
term(s, 'CanRx/2');
term(s, 'CanRx/4');
a = newSub(s, 'BlueAlgorithm', [300 40], 2, 1);
wire(s, 'CanRx/1', 'BlueAlgorithm/1');
wire(s, 'CanRx/3', 'BlueAlgorithm/2');
mlFcn(a, 'Hold', sprintf(['function cmd = holdCmd(data, fresh)\n' ...
    '%% Latch bit 0 of byte 0 on each fresh frame; hold it otherwise.\n' ...
    'persistent last\nif isempty(last)\n    last = false;\nend\n' ...
    'if fresh\n    last = bitand(data(1), uint8(1)) ~= 0;\nend\n' ...
    'cmd = last;\nend\n']), '1', {'8', '1'});
wire(a, 'In1/1', 'Hold/1');
wire(a, 'In2/1', 'Hold/2');
wire(a, 'Hold/1', 'Out1/1');
testPoint(a, 'Hold', 1, 'blueCmd');
blk(s, [lib 'Board RGB LED Channel'], 'Blue', 'color', 'Blue', 'sample_time', 'Ts');
wire(s, 'BlueAlgorithm/1', 'Blue/1');
term(s, 'Blue/1');
end

function canTx(s, lib, src, tag, id, type, period)
% Pack a uint8 or single big-endian (Motorola) into 8 bytes and send it on
% FlexCAN0 at 500 kbit/s, standard ID. The single is split through its
% uint32 bit pattern with shifts, so the byte order does not depend on the
% host's endianness in simulation.
if strcmp(type, 'single')
    dlc = 4;
    body = ['u = typecast(single(x), ''uint32'');\n' ...
        'd = uint8([bitshift(u, -24); bitand(bitshift(u, -16), 255); ' ...
        'bitand(bitshift(u, -8), 255); bitand(u, 255); 0; 0; 0; 0]);\n'];
else
    dlc = 1;
    body = 'd = uint8([x; 0; 0; 0; 0; 0; 0; 0]);\n';
end
mlFcn(s, ['Pack' tag], sprintf(['function d = pack%s(x)\n' ...
    '%% Big-endian payload for the CAN frame.\n' body 'end\n'], tag), '8');
blk(s, [lib 'FlexCAN Transmit'], ['Tx' tag], 'module', 'FlexCAN_0', ...
    'id', num2str(id), 'extended', 'Standard (11-bit)', 'dlc', sprintf('%d bytes', dlc), ...
    'sample_time', period);
wire(s, src, ['Pack' tag '/1']);
wire(s, ['Pack' tag '/1'], ['Tx' tag '/1']);
term(s, ['Tx' tag '/1']);
end
