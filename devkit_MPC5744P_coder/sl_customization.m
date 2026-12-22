function sl_customization(cm)
% Purpose: Register the Path B PIL connectivity configuration with Embedded Coder.
% Rationale: Simulink selects it for ERT models whose production hardware is the
%   32-bit PowerPC, so PIL needs no per-model registration (PIL-002).
% Reference: Req: PIL-001, PIL-002, plans/20261222_125823_path-b-system-object-target.md
cm.registerTargetInfo(@createConfig);
end

function config = createConfig()
config = rtw.connectivity.ConfigRegistry;
config.ConfigName = 'DEVKIT-MPC5744P PIL (devkit_MPC5744P_coder)';
config.ConfigClass = 'devkit_MPC5744P_coder.pil.ConnectivityConfig';
config.SystemTargetFile = {'ert.tlc'};
config.TargetHWDeviceType = {'Freescale->32-bit PowerPC'};
end
