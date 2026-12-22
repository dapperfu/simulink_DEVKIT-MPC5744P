function cfg = select(model, transport, overrides)
% Purpose: Store the PIL transport for a model without touching its algorithm.
% Rationale: The settings are the struct devkitPil in the model workspace, so
%   the same model runs PIL over CAN or UART and no block, port or line changes
%   (PIL-002). With only a model argument it returns the stored settings, or
%   the UART defaults.
% Reference: Req: PIL-002, PIL-006-2, plans/20261222_125823_path-b-system-object-target.md
ws = get_param(char(model), 'ModelWorkspace');
if nargin < 2
    if hasVariable(ws, 'devkitPil')
        cfg = getVariable(ws, 'devkitPil');
    else
        cfg = devkit_MPC5744P_coder.pilConfig('uart');
    end
    return
end
if nargin < 3
    overrides = struct();
end
cfg = devkit_MPC5744P_coder.pilConfig(transport, overrides);
assignin(ws, 'devkitPil', cfg);
end
