classdef ConnectivityConfig < rtw.connectivity.Config
    % ConnectivityConfig Embedded Coder PIL for DEVKIT-MPC5744P, Path B.
    % Purpose: Join the PIL application build, OpenSDA launch and the host
    %   rtiostream over CAN or UART for one component under test.
    % Rationale: Transport settings come from devkit_MPC5744P_coder.pil.select,
    %   not from the model algorithm (PIL-002). The host rtiostream and the
    %   target port use the shared dk_pil protocol (PIL-006-1).
    % Assumptions: Embedded Coder is licensed and the host rtiostream library
    %   has been built (src/pil/Makefile, target host-lib).
    % Reference: Req: PIL-001, PIL-002, PIL-003, PIL-004, PIL-005, PIL-006, PIL-006-2, plans/20261222_125823_path-b-system-object-target.md

    methods
        function this = ConnectivityConfig(componentArgs)
            model = bdroot(componentArgs.getComponentPath());
            cfg = devkit_MPC5744P_coder.pil.select(model);
            [ident, iface] = devkit_MPC5744P_coder.pil.identity(model);
            framework = devkit_MPC5744P_coder.pil.TargetFramework(componentArgs, cfg, ident, iface);
            builder = rtw.connectivity.MakefileBuilder(componentArgs, framework, '.elf');
            launcher = devkit_MPC5744P_coder.pil.Launcher(componentArgs, builder);
            lib = devkit_MPC5744P_coder.pil.hostLibrary();
            comm = rtw.connectivity.RtIOStreamHostCommunicator(componentArgs, launcher, lib);
            comm.setOpenRtIOStreamArgList(devkit_MPC5744P_coder.pil.hostArgs(cfg, ident, iface));
            % Host waits per receive: the response timeout times the retries, bounded (PIL-006-2).
            comm.setTimeoutRecvSecs(cfg.responseTimeoutMs * (cfg.retries + 1) / 1000);
            this@rtw.connectivity.Config(componentArgs, builder, launcher, comm);
        end
    end
end
