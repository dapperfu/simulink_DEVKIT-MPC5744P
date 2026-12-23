function file = buildHelloWorldPllInterruptCoder()
% Purpose: Regenerate Hello_World_PLL_Interrupt_coder.slx, the Path B remake of the vendor
%   basics/Hello_World_PLL_Interrupt example.
% Rationale: The vendor's PIT0, PIT1 and PIT2 handlers toggle the red, green and blue LEDs every
%   1000, 500 and 250 ms; here each is a rate. The LEDs start off, as the vendor GPIO setup leaves
%   them. PIT0 also raises software interrupt 1 on every fourth period, and that interrupt toggles
%   PA0. Path B's Software Interrupt block counts interrupts, so a 1 ms rate runs the PA0 toggle
%   when the count is non-zero (HW-11-2).
% Assumptions: devkit_MPC5744P_init('coder') has run. The clock is the default 160 MHz PLL.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
% Reference: /projects/DEVKIT-MPC5744P-Examples/examples/basics/Hello_World_PLL_Interrupt/src/HelloWorldPLLInterrupt.c
here = fileparts(mfilename('fullpath'));
addpath(fullfile(fileparts(fileparts(here)), 'tools'));
m = vendorModel('Hello_World_PLL_Interrupt_coder', 1e-3);
lib = 'devkit_MPC5744P_coder/';
vendorToggle(m, 'PIT0 handler 1000 ms', [40 40], 1.0, {'Red'}, false);
vendorToggle(m, 'PIT1 handler 500 ms', [40 140], 0.5, {'Green'}, false);
vendorToggle(m, 'PIT2 handler 250 ms', [40 240], 0.25, {'Blue'}, false);

% PIT0: raise software interrupt 1 when its handler count reaches 4, 8, 12, ...
s = [m '/PIT0 raises SWI 1 every 4th'];
newRate(s, [300 40], '1');
f = [s '/Every 4th'];
add_block('simulink/User-Defined Functions/MATLAB Function', f, 'Position', [40 40 140 90]);
setScript(f, sprintf([ ...
    'function raise = every4th()\n' ...
    '%% True on the 4th, 8th, ... PIT0 period; the step at t = 0 is period 0.\n' ...
    'persistent n\n' ...
    'if isempty(n)\n' ...
    '    n = uint8(0);\n' ...
    'end\n' ...
    'raise = n == 4;\n' ...
    'if n == 4\n' ...
    '    n = uint8(1);\n' ...
    'else\n' ...
    '    n = n + 1;\n' ...
    'end\n']));
add_block([lib 'Software Interrupt Trigger'], [s '/Raise SWI 1'], 'Position', [200 40 340 90]);
vendorPopup([s '/Raise SWI 1'], 'channel', 'SWI 1 ');
set_param([s '/Raise SWI 1'], 'sample_time', '-1');
add_line(s, 'Every 4th/1', 'Raise SWI 1/1');
add_block('simulink/Sinks/Terminator', [s '/Raise status'], 'Position', [380 55 400 75]);
add_line(s, 'Raise SWI 1/1', 'Raise status/1');

% SW_INT_1: toggle PA0 (vendor LED4), which starts high, once per interrupt taken.
h = [m '/SW_INT_1 handler'];
newRate(h, [300 160], '0.001');
add_block([lib 'Software Interrupt'], [h '/SWI 1'], 'Position', [40 40 180 90]);
vendorPopup([h '/SWI 1'], 'channel', 'SWI 1 ');
vendorPopup([h '/SWI 1'], 'prio', '15');
set_param([h '/SWI 1'], 'sample_time', '-1');
add_block('simulink/Sinks/Terminator', [h '/SWI status'], 'Position', [220 75 240 95]);
add_line(h, 'SWI 1/2', 'SWI status/1');
add_block('simulink/Logic and Bit Operations/Compare To Zero', [h '/Taken'], 'relop', '>', ...
    'Position', [220 30 260 60]);
add_line(h, 'SWI 1/1', 'Taken/1');
t = [h '/Toggle PA0'];
add_block('simulink/Ports & Subsystems/Enabled Subsystem', t, 'Position', [320 30 460 90]);
delete_line(t, 'In1/1', 'Out1/1');
delete_block([t '/In1']);
delete_block([t '/Out1']);
add_block('simulink/Discrete/Unit Delay', [t '/Phase'], 'InitialCondition', 'false', ...
    'SampleTime', '-1', 'Position', [40 40 80 80]);
add_block('simulink/Logic and Bit Operations/Logical Operator', [t '/Toggle'], ...
    'Operator', 'NOT', 'Position', [120 45 150 75]);
add_line(t, 'Phase/1', 'Toggle/1');
add_line(t, 'Toggle/1', 'Phase/1', 'autorouting', 'on');
add_block('simulink/Logic and Bit Operations/Logical Operator', [t '/Level'], ...
    'Operator', 'NOT', 'Position', [180 45 210 75]);
add_line(t, 'Toggle/1', 'Level/1');
vendorPin(t, 'PA[0]', [260 40], 'PA[0]', true);
add_line(t, 'Level/1', 'PA[0]/1');
add_line(h, 'Taken/1', 'Toggle PA0/Enable', 'autorouting', 'on');
% The vendor also makes PC10 and PC14 outputs, low, and leaves them there.
u = [m '/PC10 and PC14 low'];
newRate(u, [300 280], '1');
add_block('simulink/Sources/Constant', [u '/Low'], 'Value', 'false', 'Position', [40 50 70 80]);
for p = {'PC[10]', 'PC[14]'}
    vendorPin(u, p{1}, [140 40 + 90 * strcmp(p{1}, 'PC[14]')], p{1});
    add_line(u, 'Low/1', [p{1} '/1'], 'autorouting', 'on');
end
file = vendorSave(m, here);
end

function newRate(s, xy, ts)
% An empty atomic subsystem running at rate ts.
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [200 60]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
set_param(s, 'TreatAsAtomicUnit', 'on', 'SystemSampleTime', ts);
end

function setScript(f, code)
% Set the code of a MATLAB Function block.
rt = sfroot;
chart = rt.find('-isa', 'Stateflow.EMChart', 'Path', f);
chart.Script = code;
end
