function msgs = dkResourceConflicts(claims)
% Purpose: Describe every incompatible pair of resource claims from dkResourceClaims.
% Rationale: An exclusive claim allows one owner; a shared claim (kind:inst=value) allows several
%   owners only when every value is equal (DP-009). For pads the value is the routed function, so
%   two blocks share a pad only for the identical function on the same instance (HW-01-4). Each
%   message names the pad (or resource), both blocks and what each puts on the pad.
% Constraints: Claims of one block never conflict with each other; one message per pair of blocks.
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: DP-009, plans/20261223_003204_hal-peripheral-audit-fixes.md
msgs = {};
seen = {};
for i = 1:numel(claims)
    for j = i + 1:numel(claims)
        a = claims(i);
        b = claims(j);
        if ~strcmp(a.resource, b.resource) || strcmp(a.blockPath, b.blockPath)
            continue
        end
        if a.shared && b.shared && strcmp(a.value, b.value)
            continue
        end
        pair = [a.resource '|' a.blockPath '|' b.blockPath];
        if any(strcmp(seen, pair))
            continue
        end
        seen{end + 1} = pair; %#ok<AGROW> one entry per conflict; few conflicts.
        if isempty(a.pad)
            msgs{end + 1} = sprintf('%s is claimed by %s (%s) and %s (%s)', a.resource, ...
                a.blockPath, a.blockId, b.blockPath, b.blockId); %#ok<AGROW>
        else
            msgs{end + 1} = sprintf('pad %s (%s) is used by %s (%s) as %s and by %s (%s) as %s', ...
                a.pad, a.resource, a.blockPath, a.blockId, use(a), b.blockPath, b.blockId, use(b)); %#ok<AGROW>
        end
    end
end
end

function s = use(c)
% What a claim puts on its pad: the routed function, or the block's own pin (GPIO, interrupt).
if c.shared
    s = c.value;
else
    s = 'its pin';
end
end
