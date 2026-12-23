function file = buildHeartbeatCoder()
% Purpose: Regenerate Heartbeat_coder.slx, the Path B remake of the vendor basics/Heartbeat example.
% Rationale: The vendor's eight FreeRTOS tasks become rates: three toggle the RGB LED colours every
%   500, 250 and 125 ms, and four send counters on FlexCAN_0 at 500 kbit/s. Each frame carries
%   the counter's value before it advances, most significant byte first, wrapping at its width.
%   The runtime schedules at most six rates, so the three LED tasks share the 125 ms rate: blue
%   toggles every step, green every second and red every fourth, as their periods divide.
% Assumptions: devkit_MPC5744P_init('coder') has run.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
% Reference: /projects/DEVKIT-MPC5744P-Examples/examples/basics/Heartbeat/README.md
here = fileparts(mfilename('fullpath'));
addpath(fullfile(fileparts(fileparts(here)), 'tools'));
m = vendorModel('Heartbeat_coder', 5e-3);
ledTasks(m, 'LED tasks 125, 250, 500 ms', [40 40]);

cfg = [m '/FlexCAN_0 Config'];
src = find_system('devkit_MPC5744P_coder', 'SearchDepth', 1, 'Tag', 'DK-0101');
add_block(src{1}, cfg, 'Position', [40 360 200 420]);
vendorPopup(cfg, 'module', 'FlexCAN_0');
vendorPopup(cfg, 'bitrate', '500 kbit/s');

canCounter(m, 'Heartbeat_U32_Inc 10 ms', [300 40], 0.01, 257, 'uint32', 1, 0);
canCounter(m, 'Heartbeat_U16_Inc 100 ms', [300 140], 0.1, 258, 'uint16', 1, 0);
canCounter(m, 'Heartbeat_U8_Inc 1000 ms', [300 240], 1.0, 260, 'uint8', 1, 0);
canCounter(m, 'Heartbeat_U8_Dec 2000 ms', [300 340], 2.0, 261, 'uint8', -1, 255);
file = vendorSave(m, here);
end

function ledTasks(m, name, xy)
% Red 500 ms, green 250 ms and blue 125 ms toggles, all lit at start, from one 125 ms rate.
s = [m '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [180 60]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
set_param(s, 'TreatAsAtomicUnit', 'on', 'SystemSampleTime', '0.125');
f = [s '/Phases'];
add_block('simulink/User-Defined Functions/MATLAB Function', f, 'Position', [40 40 140 140]);
rt = sfroot;
chart = rt.find('-isa', 'Stateflow.EMChart', 'Path', f);
chart.Script = sprintf([ ...
    'function [red, green, blue] = phases()\n' ...
    '%% Step k of the 125 ms rate; each colour is lit in the even halves of its period.\n' ...
    'persistent k\n' ...
    'if isempty(k)\n' ...
    '    k = uint8(0);\n' ...
    'end\n' ...
    'blue = bitand(k, uint8(1)) == 0;\n' ...
    'green = bitand(k, uint8(2)) == 0;\n' ...
    'red = bitand(k, uint8(4)) == 0;\n' ...
    'k = bitand(k + uint8(1), uint8(7));\n']);
colors = {'Red', 'Green', 'Blue'};
for c = 1:3
    vendorPin(s, colors{c}, [220 40 + 80 * (c - 1)], colors{c});
    add_line(s, sprintf('Phases/%d', c), [colors{c} '/1'], 'autorouting', 'on');
end
end

function canCounter(m, name, xy, period, id, type, step, start)
% One vendor counter task: send the counter, then advance it modulo its width.
s = [m '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [180 60]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
set_param(s, 'TreatAsAtomicUnit', 'on', 'SystemSampleTime', num2str(period, 17));
f = [s '/Counter'];
add_block('simulink/User-Defined Functions/MATLAB Function', f, 'Position', [40 40 140 90]);
nBytes = numel(typecast(cast(0, type), 'uint8'));
code = sprintf([ ...
    'function data = counter()\n' ...
    '%% Value before it advances, most significant byte first (vendor Heartbeat).\n' ...
    'persistent c\n' ...
    'if isempty(c)\n' ...
    '    c = %s(%d);\n' ...
    'end\n' ...
    'data = zeros(8, 1, ''uint8'');\n' ...
    'for k = 1:%d\n' ...
    '    data(k) = uint8(bitand(bitshift(uint32(c), -8 * (%d - k)), uint32(255)));\n' ...
    'end\n' ...
    'c = %s(mod(double(c) + (%d), %d));\n'], ...
    type, start, nBytes, nBytes, type, step, 2 ^ (8 * nBytes));
rt = sfroot;
chart = rt.find('-isa', 'Stateflow.EMChart', 'Path', f);
chart.Script = code;
tx = [s '/CAN TX'];
add_block('devkit_MPC5744P_coder/FlexCAN Transmit', tx, 'Position', [200 40 320 90]);
vendorPopup(tx, 'module', 'FlexCAN_0');
set_param(tx, 'id', num2str(id), 'sample_time', '-1');
vendorPopup(tx, 'dlc', sprintf('%d bytes', nBytes));
add_line(s, 'Counter/1', 'CAN TX/1');
add_block('simulink/Sinks/Terminator', [s '/TX status'], 'Position', [360 55 380 75]);
add_line(s, 'CAN TX/1', 'TX status/1');
end
