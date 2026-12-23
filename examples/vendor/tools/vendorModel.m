function m = vendorModel(name, step, runtime)
% Purpose: Start a Path B (_coder) model for a vendor example remake with the board target.
% Rationale: Every remake uses the same solver and target settings, so they live in one place.
% Assumptions: devkit_MPC5744P_init('coder') has run.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
arguments
    name (1,:) char
    step (1,1) double {mustBePositive}
    runtime (1,:) char {mustBeMember(runtime, {'freertos', 'baremetal'})} = 'freertos'
end
m = name;
if bdIsLoaded(m)
    close_system(m, 0);
end
load_system('devkit_MPC5744P_coder');
new_system(m);
cs = devkit_MPC5744P_coder.targetConfig('Runtime', runtime, 'Memory', 'flash');
attachConfigSet(m, cs, true);
setActiveConfigSet(m, cs.Name);
set_param(m, 'FixedStep', num2str(step, 17), 'StopTime', 'inf', ...
    'EnableMultiTasking', 'on', 'AutoInsertRateTranBlk', 'on');
end
