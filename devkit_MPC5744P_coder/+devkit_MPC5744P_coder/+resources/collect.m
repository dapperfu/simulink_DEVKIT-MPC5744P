function claims = collect(model)
% Purpose: List every physical resource claimed by Path B blocks in a model.
% Rationale: The claims come from shared/runtime/codegen/dkResourceClaims, which
%   Path A and every build also use, so both paths derive the identical list for
%   the same model (DP-009-1): block resources, board aliases resolved to their
%   pad (HW-02-1), config-block pads and the pads each module routes (HW-01-4).
% Assumptions: The model is loaded; shared/runtime/codegen is on the path.
% Reference: Req: DP-009, DP-009-1, HW-02-1, plans/20261222_125823_path-b-system-object-target.md
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
claims = rmfield(dkResourceClaims(char(model)), 'pad');
end
