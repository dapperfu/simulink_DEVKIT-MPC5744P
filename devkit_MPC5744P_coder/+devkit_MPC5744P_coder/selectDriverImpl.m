function impl = selectDriverImpl(isSimTarget, toolchainName, override)
% Purpose: Decide whether a build links the host driver model or the MPC5744P drivers.
% Rationale: Kept apart from updateBuildInfo so the policy can be unit tested
%   without a build. Simulation MEX and any host toolchain get the host model;
%   only a PowerPC VLE toolchain gets register drivers (SIL-002-1).
% Assumptions: The target toolchain name contains 'PowerPC', 'VLE' or 'MPC57'.
% Constraints: An override other than '', 'host' or 'target' is an error.
% Reference: Req: SIL-002-1, DP-003, plans/20261222_125823_path-b-system-object-target.md
arguments
    isSimTarget (1,1) logical
    toolchainName (1,:) char
    override (1,:) char = ''
end
if ~isempty(override)
    if ~any(strcmp(override, {'host', 'target'}))
        devkit_MPC5744P_coder.diag('badDriverImpl', override);
    end
    impl = override;
    return
end
if isSimTarget
    impl = 'host';
elseif ~isempty(regexpi(toolchainName, 'PowerPC|VLE|MPC57', 'once'))
    impl = 'target';
else
    impl = 'host';
end
end
