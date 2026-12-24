function file = buildFreeRtosXcpCoder()
% Purpose: Regenerate FreeRTOS_XCP_MPC5744P_coder.slx, the Path B remake of the vendor
%   applications/FreeRTOS_XCP_MPC5744P example.
% Rationale: The vendor counter task (1 s) writes "counter=<n>" on LINFlexD_1 at 19200 baud and
%   sends it on CAN 0x100; the ADC task (100 ms) reads ADC_1 AN6, shows the top three bits on the
%   RGB LED, masked by three XCP enables, and sends CAN 0x101; an XCP server on FlexCAN_0
%   (CRO 0x7E0, DTO 0x7E1, 500 kbit/s) reads counter, adc_raw and led_color. Each task is a rate
%   subsystem. The UART Transmit block sends at most 8 bytes per call, so a For Iterator sends the
%   line in 8 byte chunks within the same step, blocking as the vendor uart_write does.
% Assumptions: devkit_MPC5744P_init('coder') has run.
% Constraints: The XCP server answers commands and samples DAQ at its 10 ms step, where the vendor
%   server answers each command as it arrives and samples on the "1s" and "100ms" events. The
%   vendor start-up banner goes out in model initialisation, before the rate tasks start.
% Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
% Reference: /projects/DEVKIT-MPC5744P-Examples/examples/applications/FreeRTOS_XCP_MPC5744P/src/main.c
here = fileparts(mfilename('fullpath'));
addpath(fullfile(fileparts(fileparts(here)), 'tools'));
freeRtosXcpData();
lib = 'devkit_MPC5744P_coder/';
m = vendorModel('FreeRTOS_XCP_MPC5744P_coder', 1e-3);
set_param(m, 'PreLoadFcn', 'freeRtosXcpData');

cfg = [m '/Clock Config'];
src = find_system('devkit_MPC5744P_coder', 'SearchDepth', 1, 'Tag', 'DK-0111');
add_block(src{1}, cfg, 'Position', [620 340 780 400]);
vendorPopup(cfg, 'sysclk', '160 MHz');
add_block([lib 'FlexCAN Config'], [m '/FlexCanConfig'], 'Position', [620 40 780 100], ...
    'module', 'FlexCAN_0 (PB0 TX, PB1 RX)', 'bitrate', '500 kbit/s');
add_block([lib 'XCP Server on CAN'], [m '/XcpCan'], 'Position', [620 140 780 200], ...
    'module', 'FlexCAN_0', 'extended', 'Standard (11-bit)', ...
    'station_id', 'FreeRTOS_XCP', 'sample_time', '0.01');
add_block([lib 'ADC Config'], [m '/AdcConfig'], 'Position', [620 240 780 300], ...
    'module', 'ADC_1', 'align', 'Right, 12 bits (0 to 4095)');
add_block([lib 'UART Config'], [m '/UartConfig'], 'Position', [620 440 780 500]);
vendorPopup([m '/UartConfig'], 'baud', '19200');

uartFunction(m, lib);
bannerInit(m);
counterTask(m, lib);
adcTask(m, lib);
file = vendorSave(m, here);
end

function bannerInit(m)
% The vendor main writes its banner before the scheduler starts, which delays every task by the
% time it takes at 19200 baud; an Initialize Function sends it in model initialisation, before the
% rate tasks start.
f = [m '/Banner'];
add_block('simulink/User-Defined Functions/Initialize Function', f, 'Position', [320 40 520 100]);
inner = find_system(f, 'SearchDepth', 1, 'Type', 'Block');
for k = 1:numel(inner)
    if ~strcmp(inner{k}, f) && ~strcmp(get_param(inner{k}, 'BlockType'), 'EventListener')
        delete_block(inner{k});
    end
end
delete_line(find_system(f, 'SearchDepth', 1, 'FindAll', 'on', 'Type', 'line'));
mlFcn(f, 'Text', [ ...
    'function [text, len, chunks] = Text()\n' ...
    '%% The vendor start-up banner.\n' ...
    'banner = uint8([13 10 ''FreeRTOS_XCP_MPC5744P: counter on UART and CAN 0x100, '' ...\n' ...
    '    ''ADC on CAN 0x101, XCP on CAN 0x7E0/0x7E1'' 13 10]);\n' ...
    'text = zeros(128, 1, ''uint8'');\n' ...
    'text(1:numel(banner)) = banner;\n' ...
    'len = uint8(numel(banner));\n' ...
    'chunks = uint8(ceil(numel(banner) / 8));\n'], {}, [40 40 180 160]);
uartCall(f, [260 60]);
for k = 1:3
    add_line(f, sprintf('Text/%d', k), sprintf('UART write/%d', k));
end
end

function uartCall(parent, xy)
% A caller of the one uartWrite function: the blockset allows one UART Transmit per instance.
c = [parent '/UART write'];
add_block('simulink/User-Defined Functions/Function Caller', c, 'Position', [xy xy + [160 60]], ...
    'FunctionPrototype', 'uartWrite(text, len, chunks)', ...
    'InputArgumentSpecifications', 'zeros(128, 1, ''uint8''), uint8(0), uint8(0)');
end

function uartFunction(m, lib)
% The Simulink Function that owns the UART Transmit block; text, len and chunks come from callers.
f = [m '/uartWrite'];
add_block('simulink/User-Defined Functions/Simulink Function', f, 'Position', [320 140 520 200]);
inner = find_system(f, 'SearchDepth', 1, 'Type', 'Block');
for k = 1:numel(inner)
    if ~strcmp(inner{k}, f) && ~any(strcmp(get_param(inner{k}, 'BlockType'), {'TriggerPort', 'ArgIn'}))
        delete_block(inner{k});
    end
end
delete_line(find_system(f, 'SearchDepth', 1, 'FindAll', 'on', 'Type', 'line'));
trig = find_system(f, 'SearchDepth', 1, 'BlockType', 'TriggerPort');
set_param(trig{1}, 'FunctionName', 'uartWrite');
% the library has no Argument Inport of its own: the default one is renamed and copied
argIn = find_system(f, 'SearchDepth', 1, 'BlockType', 'ArgIn');
set_param(argIn{1}, 'Name', 'text');
args = {'text', 'uint8', '128'; 'len', 'uint8', '1'; 'chunks', 'uint8', '1'};
for k = 1:3
    blk = [f '/' args{k, 1}];
    if k > 1
        add_block([f '/text'], blk);
    end
    set_param(blk, 'ArgumentName', args{k, 1}, 'OutDataTypeStr', args{k, 2}, ...
        'PortDimensions', args{k, 3}, 'Position', [20 40 + 60 * k 60 60 + 60 * k]);
end
uartWrite(f, lib, [200 80]);
for k = 1:3
    add_line(f, [args{k, 1} '/1'], sprintf('UART write/%d', k));
end
end

function counterTask(m, lib)
% The vendor counter_task: text and CAN 0x100 with the value, then the value advances.
c = vendorRate(m, 'Counter task 1 s', [40 40], '1');
mlFcn(c, 'Counter', [ ...
    'function [value, data, text, len, chunks] = Counter()\n' ...
    '%% Value before it advances, as text filled the way the vendor format_counter does:\n' ...
    '%% no leading zeros, CR LF.\n' ...
    'persistent v\n' ...
    'if isempty(v)\n' ...
    '    v = uint8(0);\n' ...
    'end\n' ...
    'text = zeros(128, 1, ''uint8'');\n' ...
    'n = 0;\n' ...
    'prefix = uint8(''counter='');\n' ...
    'text(n + (1:8)) = prefix; n = n + 8;\n' ...
    'd = double(v);\n' ...
    'if d >= 100\n' ...
    '    n = n + 1; text(n) = uint8(48 + floor(d / 100));\n' ...
    'end\n' ...
    'if d >= 10\n' ...
    '    n = n + 1; text(n) = uint8(48 + mod(floor(d / 10), 10));\n' ...
    'end\n' ...
    'n = n + 1; text(n) = uint8(48 + mod(d, 10));\n' ...
    'text(n + (1:2)) = uint8([13 10]); n = n + 2;\n' ...
    'len = uint8(n);\n' ...
    'chunks = uint8(ceil(n / 8));\n' ...
    'value = v;\n' ...
    'data = zeros(8, 1, ''uint8''); data(1) = v;\n' ...
    'v = uint8(mod(double(v) + 1, 256));\n'], {}, [40 40 180 200]);
testPoint(c, 'Counter', 1, 'counter');
add_block('simulink/Sinks/Terminator', [c '/T value'], 'Position', [240 45 260 65]);
add_line(c, 'Counter/1', 'T value/1');
tx = [c '/CAN 0x100'];
add_block([lib 'FlexCAN Transmit'], tx, 'Position', [260 90 380 130]);
vendorPopup(tx, 'module', 'FlexCAN_0');
set_param(tx, 'id', num2str(hex2dec('100')), 'sample_time', '-1');
vendorPopup(tx, 'dlc', '1 bytes');
add_line(c, 'Counter/2', 'CAN 0x100/1');
add_block('simulink/Sinks/Terminator', [c '/CAN status'], 'Position', [420 100 440 120]);
add_line(c, 'CAN 0x100/1', 'CAN status/1');
uartCall(c, [260 160]);
add_line(c, 'Counter/3', 'UART write/1');
add_line(c, 'Counter/4', 'UART write/2');
add_line(c, 'Counter/5', 'UART write/3');
end

function uartWrite(parent, lib, xy)
% Send len bytes of text on LINFlexD_1 in chunks of 8 bytes, one UART Transmit call each, all in
% this step.
u = [parent '/UART write'];
add_block('simulink/Ports & Subsystems/For Iterator Subsystem', u, 'Position', [xy xy + [140 60]]);
delete_line(u, 'In1/1', 'Out1/1');
delete_block([u '/Out1']);
set_param([u '/In1'], 'Name', 'text');
add_block('simulink/Sources/In1', [u '/len'], 'Position', [20 140 50 160]);
it = find_system(u, 'SearchDepth', 1, 'BlockType', 'ForIterator');
set_param(it{1}, 'IterationSource', 'external', 'IndexMode', 'Zero-based', ...
    'Position', [20 200 60 240]);
add_block('simulink/Sources/In1', [u '/chunks'], 'Position', [20 260 50 280]);
add_line(u, 'chunks/1', [get_param(it{1}, 'Name') '/1']);
mlFcn(u, 'Chunk', [ ...
    'function [data, n] = Chunk(text, len, k)\n' ...
    '%% Bytes 8k+1 to 8k+8 of the text, fewer for the last chunk.\n' ...
    'first = 8 * double(k);\n' ...
    'n = uint8(min(8, double(len) - first));\n' ...
    'data = zeros(8, 1, ''uint8'');\n' ...
    'data(1:double(n)) = text(first + (1:double(n)));\n'], {'128', '1', '1'}, [220 40 340 160]);
add_line(u, 'text/1', 'Chunk/1');
add_line(u, 'len/1', 'Chunk/2');
add_line(u, [get_param(it{1}, 'Name') '/1'], 'Chunk/3');
tx = [u '/UART TX'];
add_block([lib 'LINFlexD UART Transmit'], tx, 'Position', [400 60 520 120]);
set_param(tx, 'sample_time', '-1');
add_line(u, 'Chunk/1', 'UART TX/1');
add_line(u, 'Chunk/2', 'UART TX/2');
for k = 1:2
    t = sprintf('%s/TX out %d', u, k);
    add_block('simulink/Sinks/Terminator', t, 'Position', [560 50 + 40 * k 580 70 + 40 * k]);
    add_line(u, sprintf('UART TX/%d', k), sprintf('TX out %d/1', k));
end
end

function adcTask(m, lib)
% The vendor adc_task: potentiometer to the RGB LED (top three bits, masked) and CAN 0x101. Its
% counter task has the higher priority and first blocks 5.7 ms writing "counter=0" at 19200 baud,
% so the ADC task first runs, and keeps its 100 ms phase, 5 ms after the scheduler starts; rate
% monotonic scheduling would run it first. The runtime takes no sample time offsets, so the task
% body is an enabled subsystem of the 1 ms rate, enabled on tick 5 of every 100.
r = vendorRate(m, 'ADC task 100 ms', [40 240], '0.001');
mlFcn(r, 'Phase', [ ...
    'function go = Phase()\n' ...
    '%% True on ticks 5, 105, 205, ...: the vendor ADC task phase.\n' ...
    'persistent k\n' ...
    'if isempty(k)\n' ...
    '    k = uint8(0);\n' ...
    'end\n' ...
    'go = k == 5;\n' ...
    'k = uint8(mod(double(k) + 1, 100));\n'], {}, [40 40 160 100]);
a = [r '/Every 100 ms'];
add_block('simulink/Ports & Subsystems/Enabled Subsystem', a, 'Position', [220 40 400 120]);
delete_line(a, 'In1/1', 'Out1/1');
delete_block([a '/In1']);
delete_block([a '/Out1']);
add_line(r, 'Phase/1', 'Every 100 ms/Enable');
add_block([lib 'Board Potentiometer'], [a '/Pot'], 'Position', [40 40 160 90]);
set_param([a '/Pot'], 'sample_time', '-1');
add_block('simulink/Sinks/Terminator', [a '/Pot status'], 'Position', [200 75 220 95]);
add_line(a, 'Pot/2', 'Pot status/1');
add_block('simulink/Signal Attributes/Data Type Conversion', [a '/Raw'], ...
    'OutDataTypeStr', 'uint16', 'Position', [200 40 260 70]);
add_line(a, 'Pot/1', 'Raw/1');
testPoint(a, 'Raw', 1, 'adc_raw');
names = {'led_red_enable', 'led_green_enable', 'led_blue_enable'};
for k = 1:3
    add_block('simulink/Sources/Constant', sprintf('%s/%s', a, names{k}), 'Value', names{k}, ...
        'OutDataTypeStr', 'Inherit: Inherit from ''Constant value''', 'SampleTime', '-1', ...
        'Position', [40 120 + 50 * k 140 140 + 50 * k]);
end
mlFcn(a, 'Colour', [ ...
    'function [color, red, green, blue, data] = Colour(raw, redOn, greenOn, blueOn)\n' ...
    '%% The vendor led_color_from_adc and led_mask: bit 0 red, bit 1 green, bit 2 blue.\n' ...
    'color = uint8(bitshift(uint16(raw), -9));\n' ...
    'if redOn == 0\n' ...
    '    color = bitand(color, uint8(254));\n' ...
    'end\n' ...
    'if greenOn == 0\n' ...
    '    color = bitand(color, uint8(253));\n' ...
    'end\n' ...
    'if blueOn == 0\n' ...
    '    color = bitand(color, uint8(251));\n' ...
    'end\n' ...
    'red = bitand(color, uint8(1)) ~= 0;\n' ...
    'green = bitand(color, uint8(2)) ~= 0;\n' ...
    'blue = bitand(color, uint8(4)) ~= 0;\n' ...
    'data = zeros(8, 1, ''uint8'');\n' ...
    'data(1) = color;\n' ...
    'data(2) = uint8(bitshift(uint16(raw), -8));\n' ...
    'data(3) = uint8(bitand(uint16(raw), uint16(255)));\n'], {'1', '1', '1', '1'}, ...
    [320 40 460 320]);
add_line(a, 'Raw/1', 'Colour/1');
for k = 1:3
    add_line(a, [names{k} '/1'], sprintf('Colour/%d', k + 1));
end
testPoint(a, 'Colour', 1, 'led_color');
add_block('simulink/Sinks/Terminator', [a '/T color'], 'Position', [520 45 540 65]);
add_line(a, 'Colour/1', 'T color/1');
pins = {'Red', 'Green', 'Blue'};
for k = 1:3
    vendorPin(a, pins{k}, [560 60 + 70 * k], pins{k});
    add_line(a, sprintf('Colour/%d', k + 1), [pins{k} '/1'], 'autorouting', 'on');
end
tx = [a '/CAN 0x101'];
add_block([lib 'FlexCAN Transmit'], tx, 'Position', [560 400 680 440]);
vendorPopup(tx, 'module', 'FlexCAN_0');
set_param(tx, 'id', num2str(hex2dec('101')), 'sample_time', '-1');
vendorPopup(tx, 'dlc', '3 bytes');
add_line(a, 'Colour/5', 'CAN 0x101/1');
add_block('simulink/Sinks/Terminator', [a '/CAN status'], 'Position', [720 410 740 430]);
add_line(a, 'CAN 0x101/1', 'CAN status/1');
end

function testPoint(s, block, port, name)
% Name the signal after its Simulink.Signal object and make it a test point, so it is a fixed
% exported global with the vendor's A2L name.
ph = get_param([s '/' block], 'PortHandles');
set_param(ph.Outport(port), 'Name', name, 'MustResolveToSignalObject', 'on', 'TestPoint', 'on');
end

function mlFcn(s, name, script, inSizes, pos)
% A MATLAB Function block with the given body and stated input sizes.
add_block('simulink/User-Defined Functions/MATLAB Function', [s '/' name], 'Position', pos);
chart = find(sfroot, '-isa', 'Stateflow.EMChart', 'Path', [s '/' name]);
chart.Script = sprintf(script);
for k = 1:numel(chart.Inputs)
    chart.Inputs(k).Props.Array.Size = inSizes{k};
end
end
