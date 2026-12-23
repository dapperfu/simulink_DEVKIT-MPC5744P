function report = dk_resource_report(model, outFile)
% Purpose: Write Path A's resource report for a model and reject conflicting claims.
% Rationale: The claims and the conflict rules live in shared/runtime/codegen (dkResourceClaims,
%   dkResourceConflicts), which every build of both paths also runs, so this report shows exactly
%   what the build checks: block resources, config-block pads and the pads each module routes. The
%   report holds block IDs and parameters, so Path A and Path B reports for the same model differ
%   only in block paths (DP-009-1).
% Assumptions: The model is loaded; shared/runtime/codegen is on the path.
% Constraints: The report is written before a conflict raises devkit_MPC5744P:resource:conflict.
% Reference: Req: DP-009, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: DP-009-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: HW-02-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: PIL-007, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
validateattributes(model, {'char'}, {}, mfilename, 'model');
if nargin < 2
    outFile = '';
end
validateattributes(outFile, {'char'}, {}, mfilename, 'outFile');
c = dkResourceClaims(model);
claims = struct('resource', {c.resource}, 'value', {c.value}, 'block_id', {c.blockId}, ...
    'block_path', {c.blockPath});
conflicts = dkResourceConflicts(c);
report = struct('model', model, 'implementation', 'tlc', 'claims', claims, 'conflicts', {conflicts});
if ~isempty(outFile)
    fid = fopen(outFile, 'w');
    closer = onCleanup(@() fclose(fid));
    fwrite(fid, jsonencode(rmfield(report, 'conflicts')));
    clear closer
end
if ~isempty(conflicts)
    error('devkit_MPC5744P:resource:conflict', ...
        'Resource conflict in %s: %s. Change one block''s parameters.', model, strjoin(conflicts, '; '));
end
end
