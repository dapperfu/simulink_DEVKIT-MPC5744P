function devkit_MPC5744P_coder_select_callback(hDlg, hSrc)
% Purpose: Apply the MPC5744P settings Path B needs when its STF is selected.
% Rationale: Both paths must generate for the same e200z4 big-endian ABI,
%   toolchain and runtime hook (DP-012), whether the STF is picked in the
%   dialog or by devkit_MPC5744P_coder.targetConfig.
% Assumptions: devkit_MPC5744P_init registered the LLVM PowerPC VLE toolchain.
% Reference: Req: DP-012, plans/20261222_125823_path-b-system-object-target.md
cs = hSrc.getConfigSet();
settings = {
    'SolverType', 'Fixed-step'
    'Solver', 'FixedStepDiscrete'
    'ProdHWDeviceType', 'Freescale->32-bit PowerPC'
    'ProdEqTarget', 'on'
    'TargetLang', 'C'
    'GenerateMakefile', 'on'
    'SupportVariableSizeSignals', 'off'
    'SupportContinuousTime', 'off'
    'CodeInterfacePackaging', 'Nonreusable function'
    'TargetLangStandard', 'C99 (ISO)'
    'MatFileLogging', 'off'
    'ZeroExternalMemoryAtStartup', 'on'
    'EnableMultiTasking', 'on'
    'AutoInsertRateTranBlk', 'on'
    'PostCodeGenCommand', 'dk_add_runtime(buildInfo)'
    'UseToolchainInfoCompliant', 'on'
    'Toolchain', 'DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)'};
for k = 1:size(settings, 1)
    try
        set_param(cs, settings{k, 1}, settings{k, 2});
    catch err
        warning('devkit_MPC5744P:target:setting', ...
            'Could not set %s on %s: %s. Set it in Configuration Parameters.', ...
            settings{k, 1}, get_param(cs, 'Name'), err.message);
    end
end
if ~isempty(hDlg)
    slConfigUISetEnabled(hDlg, hSrc, 'ProdHWDeviceType', false);
end
end
