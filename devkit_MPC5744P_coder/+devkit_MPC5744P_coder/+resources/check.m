function report = check(model, reportFile)
% Purpose: Reject incompatible resource claims before code generation and write
%   the machine-readable resource report.
% Rationale: Claims and conflict rules come from shared/runtime/codegen
%   (dkResourceClaims, dkResourceConflicts), the same check every build of both
%   paths runs: an exclusive resource has one owner, a shared one (template
%   with '=') several only when every value is equal, and a pad only when every
%   block routes the identical function on it (DP-009, HW-01-4).
% Constraints: The error names the pad or resource and both owners.
% Reference: Req: DP-009, DP-009-1, HW-02-1, HW-11-1, PIL-007, plans/20261222_125823_path-b-system-object-target.md
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
if nargin < 2
    reportFile = '';
end
c = dkResourceClaims(char(model));
report = struct('schema', 'devkit-resource-report', 'version', 1, 'model', model, ...
    'implementation', 'coder', 'claims', rmfield(c, 'pad'));
if ~isempty(reportFile)
    fid = fopen(reportFile, 'w');
    closer = onCleanup(@() fclose(fid));
    fwrite(fid, jsonencode(report), 'char');
    clear closer
end
msgs = dkResourceConflicts(c);
if ~isempty(msgs)
    error('devkit_MPC5744P:resource:conflict', ...
        'Resource conflict in %s: %s. Change one block''s parameters.', char(model), strjoin(msgs, '; '));
end
end
