function cs = targetConfig(varargin)
% Purpose: Build the Path B production configuration set on devkit_MPC5744P_coder.tlc.
% Rationale: Path B has its own GRT-derived system target file, so the
%   DEVKIT-MPC5744P options (runtime, memory, PIL, DBC) appear in Configuration
%   Parameters as on Path A. GRT is used because no Embedded Coder license is
%   available; the STF wires dk_file_process.tlc as the custom file template.
%   The implementation path is recorded in the configuration description so
%   build caches and reports carry the selected implementation (LIB-002).
% Assumptions: Simulink Coder is licensed. The LLVM PowerPC VLE toolchain is
%   registered under opts.Toolchain; registration is a separate deliverable.
% Constraints: Without Simulink Coder this raises devkit:init:missingProduct.
% Reference: Req: DP-012, DP-012-3, DP-012-5, LIB-002, SIL-002-1, plans/20261222_125823_path-b-system-object-target.md
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
% Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
% Reference: Req: DP-003, plans/20261222_125823_path-b-system-object-target.md
p = inputParser;
p.addParameter('Name', 'devkit_MPC5744P_coder');
p.addParameter('Toolchain', 'DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)');
p.addParameter('Runtime', 'freertos', @(x) any(strcmp(x, {'baremetal', 'freertos', 'trampoline'})));
p.addParameter('Memory', 'flash', @(x) any(strcmp(x, {'flash', 'ram'})));
p.parse(varargin{:});
opts = p.Results;
if ~license('test', 'Real-Time_Workshop') || ~isfile(fullfile(matlabroot, 'rtw', 'c', 'grt', 'grt.tlc'))
    devkit_MPC5744P_coder.diag('missingProduct', 'Simulink Coder');
end
cs = Simulink.ConfigSet;
cs.Name = opts.Name;
% dk_add_runtime reads runtime= and memory= back from this description.
cs.Description = sprintf('devkit_MPC5744P target, implementation=coder, runtime=%s, memory=%s', ...
    opts.Runtime, opts.Memory);
cs.switchTarget('devkit_MPC5744P_coder.tlc', []);
settings = {
    'SolverType', 'Fixed-step'
    'Solver', 'FixedStepDiscrete'
    'ProdHWDeviceType', 'Freescale->32-bit PowerPC'
    'ProdEqTarget', 'on'
    'TargetLang', 'C'
    'SupportVariableSizeSignals', 'off'
    'PurelyIntegerCode', 'off'
    'GenCodeOnly', 'off'
    'GenerateReport', 'on'
    'CreateSILPILBlock', 'None'
    'TargetLangStandard', 'C99 (ISO)'
    'CodeInterfacePackaging', 'Nonreusable function'
    'MatFileLogging', 'off'
    'ZeroExternalMemoryAtStartup', 'on'
    'DkRuntime', popup(opts.Runtime, {'BareMetal', 'FreeRTOS', 'Trampoline'})
    'DkMemory', popup(opts.Memory, {'Flash', 'RAM'})
    'EnableMultiTasking', 'on'
    'AutoInsertRateTranBlk', 'on'
    'PostCodeGenCommand', 'dk_add_runtime(buildInfo)'};
for k = 1:size(settings, 1)
    set_param(cs, settings{k, 1}, settings{k, 2});
end
try
    set_param(cs, 'Toolchain', opts.Toolchain);
catch err
    warning('devkit_MPC5744P:coder:toolchainNotRegistered', ...
        'Toolchain ''%s'' is not registered (%s). Register the pinned LLVM PowerPC VLE toolchain before building.', ...
        opts.Toolchain, err.message);
end
end

function value = popup(choice, strings)
% Purpose: Map a lower-case option to the STF popup string with that spelling.
value = strings{strcmpi(strings, choice)};
end
