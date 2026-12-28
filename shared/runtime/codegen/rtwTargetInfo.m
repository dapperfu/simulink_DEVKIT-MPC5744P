function rtwTargetInfo(tr)
% Purpose: Register the LLVM PowerPC VLE toolchain (dk_vle_toolchain) with
%   the Simulink build when this folder is on the MATLAB path.
% Rationale: Registration needs a saved ToolchainInfo; it is written from
%   dk_vle_toolchain each time the registry loads, so it never goes stale.
% Constraints: Refresh with RTW.TargetRegistry.getInstance('reset') after
%   adding this folder to the path.
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md

% Both toolboxes carry a copy of this folder; only the first copy on the
% path registers, so the toolchain name is registered once.
copies = which('-all', 'rtwTargetInfo');
mine = [mfilename('fullpath') '.m'];
first = find(contains(copies, [filesep 'runtime' filesep 'codegen' filesep]), 1);
if isempty(first) || strcmp(copies{first}, mine)
    tr.registerTargetInfo(@toolchainConfig);
end
end

function config = toolchainConfig()
% Saved ToolchainInfo and where it applies.
tc = dk_vle_toolchain();
file = fullfile(tempdir, 'dk_vle_toolchain.mat');
save(file, 'tc');
config = coder.make.ToolchainInfoRegistry;
config.Name = 'DEVKIT-MPC5744P LLVM PowerPC VLE | gmake makefile (64-bit Linux)';
config.FileName = file;
config.TargetHWDeviceType = {'*'};
config.Platform = {computer('arch')};
end
