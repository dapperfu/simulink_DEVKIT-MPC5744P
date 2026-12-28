function file = build_Interrupts_tlc()
% Purpose: Regenerate Interrupts_tlc.slx next to this script: a 500 ms pulse raises INTC software
%   interrupt 1, and the Software Interrupt handler's function-call subsystem toggles the red LED.
% Rationale: The LED changes only from the interrupt, so the example shows the Path A handler
%   running from its ISR (HW-11-2), as the vendor Hello_World_PLL_Interrupt does from its PIT.
% Assumptions: devkit_MPC5744P_init('tlc') has run. FreeRTOS runtime: bare metal keeps external
%   interrupts disabled, so the build stops there.
% Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
here = fileparts(mfilename('fullpath'));
m = 'Interrupts_tlc';
if bdIsLoaded(m)
    close_system(m, 0);
end
load_system('devkit_MPC5744P_tlc');
new_system(m);
set_param(m, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '0.01', 'StopTime', 'inf');
set_param(m, 'SystemTargetFile', 'devkit_MPC5744P_tlc.tlc');
set_param(m, 'DkRuntime', 'FreeRTOS', 'DkMemory', 'Flash');
lib = 'devkit_MPC5744P_tlc/';

% Raise software interrupt 1 on each rising edge: one 10 ms pulse every 500 ms.
add_block('simulink/Sources/Pulse Generator', [m '/Every 500 ms'], 'PulseType', 'Sample based', ...
    'Period', '50', 'PulseWidth', '1', 'SampleTime', '0.01', 'Position', [40 40 100 80]);
add_block('simulink/Signal Attributes/Data Type Conversion', [m '/To boolean'], ...
    'OutDataTypeStr', 'boolean', 'Position', [140 45 190 75]);
add_block([lib 'Software Interrupt Trigger'], [m '/Raise SWI 1'], 'sample_time', '0.01', ...
    'Position', [230 35 380 85]);
setChannel([m '/Raise SWI 1'], 1);
add_block('simulink/Sinks/Terminator', [m '/Trigger status'], 'Position', [420 50 440 70]);
add_line(m, 'Every 500 ms/1', 'To boolean/1');
add_line(m, 'To boolean/1', 'Raise SWI 1/1');
add_line(m, 'Raise SWI 1/1', 'Trigger status/1');

% The handler runs the subsystem from INTC vector 1; the subsystem toggles the red LED.
add_block([lib 'Software Interrupt'], [m '/SWI 1 handler'], 'Position', [40 160 190 210]);
setChannel([m '/SWI 1 handler'], 1);
h = [m '/Toggle red LED'];
add_block('simulink/Ports & Subsystems/Function-Call Subsystem', h, 'Position', [260 155 400 215]);
delete_line(h, 'In1/1', 'Out1/1');
delete_block([h '/In1']);
delete_block([h '/Out1']);
add_block('simulink/Discrete/Unit Delay', [h '/Last'], 'SampleTime', '-1', 'InitialCondition', 'false', ...
    'Position', [60 40 100 80]);
add_block('simulink/Logic and Bit Operations/Logical Operator', [h '/Not'], 'Operator', 'NOT', ...
    'Position', [140 45 170 75]);
add_block([lib 'Board RGB LED Channel'], [h '/Red'], 'color', 'Red', 'sample_time', '-1', ...
    'Position', [220 35 340 85]);
add_block('simulink/Sinks/Terminator', [h '/LED status'], 'Position', [380 50 400 70]);
add_line(h, 'Last/1', 'Not/1');
add_line(h, 'Not/1', 'Last/1', 'autorouting', 'on');
add_line(h, 'Not/1', 'Red/1');
add_line(h, 'Red/1', 'LED status/1');
add_line(m, 'SWI 1 handler/1', 'Toggle red LED/Trigger', 'autorouting', 'on');

arrangeSubsystems(m);
file = fullfile(here, [m '.slx']);
save_system(m, file);
close_system(m, 0);
end

function setChannel(blk, n)
% Select channel n from the block's dropdown (labels "SWI n (INTC vector n)").
m = Simulink.Mask.get(blk);
ch = m.getParameter('channel');
set_param(blk, 'channel', ch.TypeOptions{n});
end
