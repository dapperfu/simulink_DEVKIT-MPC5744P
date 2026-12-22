classdef TargetFramework < rtw.pil.RtIOStreamApplicationFramework
    % TargetFramework Sources added to the PIL application for the MPC5744P.
    % Purpose: Add the target rtiostream, its LINFlexD/FlexCAN port, the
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
            src = fullfile(root, 'src', 'pil');
            bi = this.getBuildInfo();
            bi.addIncludePaths({src, fullfile(shared, 'pil'), fullfile(shared, 'drivers', 'include'), ...
                fullfile(shared, 'drivers', 'target')});
            bi.addSourceFiles({'dk_rtiostream_target.c', 'dk_rtio_ring.c', 'dk_rtiostream_port_mpc5744p.c'}, src);
            bi.addSourceFiles('dk_pil_proto.c', fullfile(shared, 'pil'));
            bi.addSourceFiles('dk_hal_mpc5744p.c', fullfile(shared, 'drivers', 'target'));
            bi.addDefines(devkit_MPC5744P_coder.pil.targetDefines(cfg, ident, iface));
        end
    end
end
