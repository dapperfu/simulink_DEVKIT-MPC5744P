function report = check(model, reportFile)
% Purpose: Reject incompatible resource claims before code generation and write
%   the machine-readable resource report.
% Rationale: Exclusive resources (pads, ADC channels, timers, mailboxes, UART
%   directions, CAN identifiers per direction) may have one owner. Shared
%   configuration (bit rate, baud rate) may have several owners only when they
%   agree; compatible clients then initialize the module once (DP-009).
% Constraints: The error names both owners and the physical resource.
% Reference: Req: DP-009, DP-009-1, HW-02-1, HW-11-1, PIL-007, plans/20261222_125823_path-b-system-object-target.md
arguments
    model (1,:) char
    reportFile (1,:) char = ''
end
claims = devkit_MPC5744P_coder.resources.collect(model);
for i = 1:numel(claims)
    for j = i + 1:numel(claims)
        a = claims(i);
        b = claims(j);
        if ~strcmp(a.resource, b.resource)
            continue
        end
        shared = strcmp(a.use, 'shared-config') || strcmp(a.use, 'shared-timebase');
        sameDirectionId = startsWith(a.kind, 'can-id') && strcmp(a.use, b.use);
        if (shared && ~isequal(a.value, b.value)) || (~shared && ~startsWith(a.kind, 'can-id')) || sameDirectionId
            devkit_MPC5744P_coder.diag('conflict', a.resource, a.blockPath, a.blockId, b.blockPath, b.blockId);
        end
    end
end
report = struct('schema', 'devkit-resource-report', 'version', 1, 'model', model, ...
    'implementation', 'coder', 'claims', claims);
if ~isempty(reportFile)
    fid = fopen(reportFile, 'w');
    closer = onCleanup(@() fclose(fid));
    fwrite(fid, jsonencode(report, 'PrettyPrint', true), 'char');
end
end
