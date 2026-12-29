function s = vendorCanCounter(m, name, xy, period, id, type, step, start, byteOrder)
% Purpose: One vendor CAN heartbeat task: every period, send a counter on FlexCAN_0, then advance it.
% Rationale: Vendor Heartbeat and HeartBeatCAN both send the counter's value before it advances,
%   wrapping at the width of type; they differ only in byte order ('msb' or 'lsb' first). The frame
%   carries as many bytes as type.
% Assumptions: The model has a FlexCAN Config block for FlexCAN_0.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
arguments
    m
    name
    xy (1,2) double
    period (1,1) double {mustBePositive}
    id (1,1) double
    type (1,:) char
    step (1,1) double
    start (1,1) double
    byteOrder (1,:) char {mustBeMember(byteOrder, {'msb', 'lsb'})} = 'msb'
end
s = vendorRate(m, name, xy, num2str(period, 17));
nBytes = numel(typecast(cast(0, type), 'uint8'));
if strcmp(byteOrder, 'msb')
    shift = sprintf('-8 * (%d - k)', nBytes);
else
    shift = '-8 * (k - 1)';
end
vendorScript([s '/Counter'], sprintf([ ...
    'function data = counter()\n' ...
    '%% Value before it advances, %s byte first.\n' ...
    'persistent c\n' ...
    'if isempty(c)\n' ...
    '    c = %s(%d);\n' ...
    'end\n' ...
    'data = zeros(8, 1, ''uint8'');\n' ...
    'for k = 1:%d\n' ...
    '    data(k) = uint8(bitand(bitshift(uint32(c), %s), uint32(255)));\n' ...
    'end\n' ...
    'c = %s(mod(double(c) + (%d), %d));\n'], ...
    upper(byteOrder), type, start, nBytes, shift, type, step, 2 ^ (8 * nBytes)));
tx = [s '/CAN TX'];
add_block('devkit_MPC5744P_coder/FlexCAN Transmit', tx, 'Position', [200 40 320 90]);
vendorPopup(tx, 'module', 'FlexCAN_0');
set_param(tx, 'id', sprintf('''0x%03X''', id), 'sample_time', '-1');
vendorPopup(tx, 'dlc', sprintf('%d bytes', nBytes));
add_line(s, 'Counter/1', 'CAN TX/1');
add_block('simulink/Sinks/Terminator', [s '/TX status'], 'Position', [360 55 380 75]);
add_line(s, 'CAN TX/1', 'TX status/1');
end
