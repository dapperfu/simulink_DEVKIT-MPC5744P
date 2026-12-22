function cs = targetConfig(varargin)
% Purpose: Build the Path B production configuration set, derived from ERT.
% Rationale: Both paths generate code for the same PowerPC e200 VLE ABI with
%   the same ERT system target file (DP-012, DP-003 allows a shared ERT target).
%   The implementation path is recorded in the configuration description so
%   build caches and reports carry the selected implementation (LIB-002).
% Assumptions: Embedded Coder is licensed. The LLVM PowerPC VLE toolchain is
%   registered under opts.Toolchain; registration is a separate deliverable.
% Constraints: Without Embedded Coder this raises devkit:init:missingProduct
%   instead of falling back to GRT.
% Reference: Req: DP-012, DP-012-3, DP-012-5, LIB-002, SIL-002-1, plans/20261222_125823_path-b-system-object-target.md
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
p = inputParser;
p.addParameter('Name', 'devkit_MPC5744P_coder');
p.addParameter('Toolchain', 'DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)');
p.addParameter('Runtime', 'freertos', @(x) any(strcmp(x, {'baremetal', 'freertos'})));
p.addParameter('Memory', 'flash', @(x) any(strcmp(x, {'flash', 'ram'})));
p.parse(varargin{:});
opts = p.Results;
if ~license('test', 'RTW_Embedded_Coder') || isempty(which('ert.tlc'))
    devkit_MPC5744P_coder.diag('missingProduct', 'Embedded Coder');
end
cs = Simulink.ConfigSet;
cs.Name = opts.Name;
% dk_add_runtime reads runtime= and memory= back from this description.
cs.Description = sprintf('devkit_MPC5744P target, implementation=coder, runtime=%s, memory=%s', ...
    opts.Runtime, opts.Memory);
cs.switchTarget('ert.tlc', []);
settings = {
    'SolverType', 'Fixed-step'
    'Solver', 'FixedStepDiscrete'
    'ProdHWDeviceType', 'Freescale->32-bit PowerPC'
    'ProdEndianess', 'BigEndian'
    'ProdEqTarget', 'on'
    'TargetLang', 'C'
    'GenerateSampleERTMain', 'off'
    'SupportVariableSizeSignals', 'off'
    'PurelyIntegerCode', 'off'
    'GenCodeOnly', 'off'
    'GenerateReport', 'on'
    'CreateSILPILBlock', 'None'
    'TargetLangStandard', 'C99 (ISO)'
    'MultiInstanceERTCode', 'off'
    'ZeroExternalMemoryAtStartup', 'on'
    'SupportDynamicMemory', 'off'
    'ERTCustomFileTemplate', 'dk_file_process.tlc'
    'EnableMultiTasking', 'on'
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
