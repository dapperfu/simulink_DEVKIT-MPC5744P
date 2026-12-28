function mexFiles = dk_tlc_build_mex(regenerate)
% Purpose: Build every Path A S-Function MEX against the shared block C and the host drivers.
% Rationale: Simulation uses the host driver model, never target registers (DP-011); MEX names
%   carry the sfun_dk5744p_ prefix so they cannot collide with Path B (LIB-002).
% Assumptions: A C compiler is configured for mex.
% Reference: Req: DP-011, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: LIB-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
if nargin < 1
    regenerate = true;
end
validateattributes(regenerate, {'logical', 'numeric'}, {'scalar'}, mfilename, 'regenerate');
regenerate = logical(regenerate);
root = fileparts(fileparts(mfilename('fullpath')));
sfunDir = fullfile(root, 'sfun');
shared = fullfile(fileparts(root), 'shared');
% XCP Server blocks (XCP-012-4): host link so a calibration tool can connect to a simulation.
xcp = fullfile(shared, 'xcp', 'c');
xcpSrc = [{fullfile(xcp, 'dk_xcp.c')}, fullfile(xcp, 'xcp-c', {'xcp_core.c', 'xcp_symbols.c', 'xcp_posix.c', 'xcp_socketcan.c'})];
if regenerate
    dk_tlc_generate(sfunDir);
end
src = dir(fullfile(sfunDir, 'sfun_dk5744p_*.c'));
mexFiles = cell(1, numel(src));
for k = 1:numel(src)
    mex('-silent', '-outdir', sfunDir, ...
        ['-I' fullfile(shared, 'blocks', 'c')], ...
        ['-I' fullfile(shared, 'drivers', 'include')], ...
        ['-I' fullfile(shared, 'drivers', 'host')], ...
        ['-I' xcp], ['-I' fullfile(xcp, 'xcp-c')], ...
        fullfile(sfunDir, src(k).name), ...
        fullfile(shared, 'blocks', 'c', 'dk_blocks.c'), ...
        fullfile(shared, 'drivers', 'host', 'dk_hal_host.c'), ...
        xcpSrc{:});
    mexFiles{k} = fullfile(sfunDir, [erase(src(k).name, '.c') '.' mexext]);
end
end
