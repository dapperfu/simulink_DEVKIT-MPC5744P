classdef TargetFramework < rtw.pil.RtIOStreamApplicationFramework
    % TargetFramework Sources added to the PIL application for the MPC5744P.
    % Purpose: Add the shared target rtiostream (LINFlexD or FlexCAN), the
    %   shared protocol and the MPC5744P drivers to the PIL main.
    % Rationale: The PIL main is Embedded Coder's; Path B adds only the byte
    %   channel beneath it, so lockstep semantics are Simulink's (PIL-003).
    % Reference: Req: PIL-002, PIL-003, PIL-004, PIL-005, PIL-006-1, plans/20261222_125823_path-b-system-object-target.md

    methods
        function this = TargetFramework(componentArgs, cfg, ident, iface)
            this@rtw.pil.RtIOStreamApplicationFramework(componentArgs);
            this.addPILMain('target');
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            shared = fullfile(root, 'shared');
            bi = this.getBuildInfo();
            bi.addIncludePaths({fullfile(shared, 'pil'), fullfile(shared, 'drivers', 'include'), ...
                fullfile(shared, 'drivers', 'target')});
            bi.addSourceFiles({'rtiostream_dk_target.c', 'dk_pil_stream.c', 'dk_pil_proto.c'}, fullfile(shared, 'pil'));
            bi.addSourceFiles('dk_hal_mpc5744p.c', fullfile(shared, 'drivers', 'target'));
            bi.addDefines(devkit_MPC5744P_coder.pil.targetDefines(cfg, ident, iface));
        end
    end
end
