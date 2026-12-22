classdef Launcher < rtw.connectivity.Launcher
    % Launcher Flash and start the PIL application through OpenSDA.
    % Purpose: Deploy the built ELF to the DEVKIT-MPC5744P before PIL connects.
    % Rationale: The flash tool is site-specific, so it is a command template in
    %   DK_FLASH_CMD with %s for the ELF path; without it the run stops with a
    %   diagnostic instead of talking to stale firmware (PIL-002, PIL-006).
    % Reference: Req: PIL-001, PIL-002, HW-15, plans/20261222_125823_path-b-system-object-target.md

    methods
        function this = Launcher(componentArgs, builder)
            this@rtw.connectivity.Launcher(componentArgs, builder);
        end

        function startApplication(this)
            exe = this.getBuilder().getApplicationExecutable();
            cmd = getenv('DK_FLASH_CMD');
            if isempty(cmd)
                devkit_MPC5744P_coder.diag('missingFile', 'DK_FLASH_CMD (OpenSDA flash command with %s for the ELF)');
            end
            [st, out] = system(sprintf(cmd, exe));
            if st ~= 0
                error('devkit_MPC5744P:pil:flash', 'Flashing %s failed: %s', exe, out);
            end
        end

        function stopApplication(~)
            % The board keeps running; the next PIL run reflashes it.
        end
    end
end
