function report = check(model, reportFile)
% Purpose: Reject incompatible resource claims before code generation and write
%   the machine-readable resource report.
% Rationale: Rules from shared/blocks/devkit_blocks.json: an exclusive resource
%   has one owner; a shared one (template with '=') may have several owners only
%   when every value is equal, and the module is initialized once (DP-009).
% Constraints: The error names both owners and the physical resource.
% Reference: Req: DP-009, DP-009-1, HW-02-1, HW-11-1, PIL-007, plans/20261222_125823_path-b-system-object-target.md
if nargin < 2
    reportFile = '';
end
claims = devkit_MPC5744P_coder.resources.collect(model);
for i = 1:numel(claims)
    for j = i + 1:numel(claims)
        a = claims(i);
        b = claims(j);
        if strcmp(a.resource, b.resource) && (~a.shared || ~b.shared || ~strcmp(a.value, b.value))
            devkit_MPC5744P_coder.diag('conflict', a.resource, a.blockPath, a.blockId, b.blockPath, b.blockId);
        end
    end
end
report = struct('schema', 'devkit-resource-report', 'version', 1, 'model', model, ...
    'implementation', 'coder', 'claims', claims);
if ~isempty(reportFile)
    fid = fopen(reportFile, 'w');
    closer = onCleanup(@() fclose(fid));
    fwrite(fid, jsonencode(report), 'char');
end
end
