function claims = dkResourceCheck(model)
% Purpose: Stop the build when two blocks of a model claim the same pad or resource incompatibly.
% Rationale: The pin interlock (HW-01-4) must run on every build of both paths, so dkConfigEmit
%   calls this from dk_add_runtime; dk_resource_report and devkit_MPC5744P_coder.resources.check
%   wrap the same claims and conflicts for reports and tests.
% Assumptions: The model is loaded.
% Constraints: One error lists every conflict, each with the pad and both block paths.
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
[claims, needs] = dkResourceClaims(model);
msgs = dkResourceConflicts(claims);
if ~isempty(msgs)
    error('devkit_MPC5744P:resource:conflict', 'Resource conflict in %s: %s. Change one block''s parameters.', ...
        model, strjoin(msgs, '; '));
end
% A block that needs another block's resource (HW-11-2: a trigger needs a handler on its channel).
for n = needs
    if ~any(strcmp({claims.resource}, n.resource))
        error('devkit_MPC5744P:resource:missing', '%s (%s) needs %s, which no block in %s provides. Add %s.', ...
            n.blockPath, n.blockId, n.resource, model, n.hint);
    end
end
end
