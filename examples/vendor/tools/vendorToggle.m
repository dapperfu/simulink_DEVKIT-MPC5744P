function s = vendorToggle(m, name, xy, period, pins, startOn, initHigh)
% Purpose: One vendor task or periodic interrupt that toggles LEDs or pads every period.
% Rationale: A FreeRTOS task with vTaskDelay(period), or a PIT handler, becomes an atomic
%   subsystem at that rate: a Unit Delay toggles, so the first change comes one period after
%   start, as in the vendor code. startOn gives the level of each pin at start (true = LED lit or
%   pad high); the pins then change together. initHigh sets a pad's level at initialization,
%   before the first step, where the vendor GPIO setup writes one.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
arguments
    m
    name
    xy (1,2) double
    period (1,1) double {mustBePositive}
    pins cell
    startOn logical = true(1, numel(pins))
    initHigh logical = false(1, numel(pins))
end
s = [m '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [160 60]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
set_param(s, 'TreatAsAtomicUnit', 'on', 'SystemSampleTime', num2str(period, 17));
add_block('simulink/Discrete/Unit Delay', [s '/Phase'], 'InitialCondition', 'false', ...
    'SampleTime', '-1', 'Position', [40 40 80 80]);
add_block('simulink/Logic and Bit Operations/Logical Operator', [s '/Toggle'], ...
    'Operator', 'NOT', 'Position', [120 45 150 75]);
add_line(s, 'Phase/1', 'Toggle/1');
add_line(s, 'Toggle/1', 'Phase/1', 'autorouting', 'on');
for k = 1:numel(pins)
    y = 40 + 90 * (k - 1);
    vendorPin(s, pins{k}, [330 y], pins{k}, initHigh(k));
    if startOn(k)
        % Phase is false at start: NOT gives a lit LED or high pad until the first toggle.
        add_line(s, 'Toggle/1', [pins{k} '/1'], 'autorouting', 'on');
    else
        add_line(s, 'Phase/1', [pins{k} '/1'], 'autorouting', 'on');
    end
end
end
