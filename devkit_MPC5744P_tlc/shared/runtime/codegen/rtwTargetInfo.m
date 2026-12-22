function rtwTargetInfo(tr)
% Purpose: Register the LLVM PowerPC VLE toolchain (dk_vle_toolchain) with
%   the Simulink build when this folder is on the MATLAB path.
% Rationale: Registration needs a saved ToolchainInfo; it is written from
%   dk_vle_toolchain each time the registry loads, so it never goes stale.
% Constraints: Refresh with RTW.TargetRegistry.getInstance('reset') after
%   adding this folder to the path.
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
tr.registerTargetInfo(@toolchainConfig);
end

function config = toolchainConfig()
% Saved ToolchainInfo and where it applies.
tc = dk_vle_toolchain(); %#ok<NASGU> saved below
file = fullfile(tempdir, 'dk_vle_toolchain.mat');
save(file, 'tc');
config = coder.make.ToolchainInfoRegistry;
config.Name = 'DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)';
config.FileName = file;
config.TargetHWDeviceType = {'*'};
config.Platform = {'glnxa64'};
end
