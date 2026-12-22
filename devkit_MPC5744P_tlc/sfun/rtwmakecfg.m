function makeInfo = rtwmakecfg()
% Purpose: Register the shared block C and the driver implementation for Path A builds.
% Rationale: Host builds (SIL) link dk_hal_host.c and target builds link dk_hal_mpc5744p.c behind
%   the same dk_hal.h, so generated algorithm code is identical in both (SIL-002-1).
% Assumptions: The model's production hardware device type identifies a PowerPC target build.
% Constraints: Only sources under devkit_MPC5744P_tlc are referenced; Path B is never used (DP-003).
% Reference: Req: SIL-002-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
shared = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'shared');
blocks = fullfile(shared, 'blocks', 'c');
inc = fullfile(shared, 'drivers', 'include');
if dk_is_target_build()
    drv = fullfile(shared, 'drivers', 'target');
    halSrc = 'dk_hal_mpc5744p.c';
else
    drv = fullfile(shared, 'drivers', 'host');
    halSrc = 'dk_hal_host.c';
end
makeInfo.includePath = {blocks, inc, drv};
makeInfo.sourcePath = {blocks, drv};
makeInfo.sources = {'dk_blocks.c', halSrc};
makeInfo.precompile = 0;
makeInfo.library = [];
end

function tf = dk_is_target_build()
tf = false;
try
    dev = get_param(bdroot, 'ProdHWDeviceType');
    tf = contains(dev, 'PowerPC') && ~strcmp(get_param(bdroot, 'SystemTargetFile'), 'grt.tlc');
catch
    tf = false;
end
end
