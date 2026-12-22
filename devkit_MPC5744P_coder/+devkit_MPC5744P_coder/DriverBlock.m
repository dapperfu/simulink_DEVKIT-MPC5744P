classdef (Abstract) DriverBlock < matlab.System & coder.ExternalDependency
    % DriverBlock Base class of every Path B peripheral System object.
    % Purpose: Give every block one build dependency declaration, one sample time
    %   rule and one refusal of interpreted execution.
    % Rationale: Subclasses are generated from shared/blocks/devkit_blocks.json and
    %   call the shared block-level C (dk_blocks.h) with coder.ceval, the same
    %   functions Path A's TLC calls, so paired behavior comes from one source
    %   (DP-004, DP-004-1). updateBuildInfo links the host model or the MPC5744P
    %   drivers so generated algorithm code is identical for SIL and target
    %   (SIL-002-1). No Path A TLC or S-Function is referenced (DP-003).
    % Constraints: Simulation runs as code generation so normal simulation
    %   executes the same host C model as SIL (DP-011).
    % Reference: Req: DP-001, DP-003, DP-004-1, DP-011, SIL-002-1, LIB-002, plans/20261222_125823_path-b-system-object-target.md

    properties (Nontunable)
        % sample_time Discrete period in seconds, -1 inherits
        sample_time = 0.01
    end

    properties (Abstract, Constant, Hidden)
        BlockId
    end

    methods (Access = protected)
        function st = getSampleTimeImpl(obj)
            if obj.sample_time == -1
                st = createSampleTime(obj, 'Type', 'Inherited');
            else
                st = createSampleTime(obj, 'Type', 'Discrete', 'SampleTime', obj.sample_time);
            end
        end

        function validateSampleTime(obj)
            if coder.target('MATLAB')
                t = obj.sample_time;
                if ~(isscalar(t) && isreal(t) && (t == -1 || t > 0))
                    devkit_MPC5744P_coder.diag('sampleTime', class(obj), t);
                end
            end
        end

        function requireGeneratedCode(obj)
            % Interpreted MATLAB has no driver model; refuse instead of faking I/O.
            if coder.target('MATLAB')
                devkit_MPC5744P_coder.diag('interpreted', class(obj));
            end
        end

        function releaseDrivers(~)
            coder.cinclude('dk_coder_release.h');
            coder.ceval('dk_coder_release');
        end
    end

    methods (Static, Access = protected)
        function simMode = getSimulateUsingImpl
            simMode = 'Code generation';
        end

        function flag = showSimulateUsingImpl
            flag = false;
        end
    end

    methods (Static)
        function name = getDescriptiveName(~)
            name = 'devkit_MPC5744P_coder drivers';
        end

        function ok = isSupportedContext(~)
            ok = true;
        end

        function updateBuildInfo(buildInfo, context)
            shared = devkit_MPC5744P_coder.DriverBlock.sharedRoot();
            src = fullfile(fileparts(shared), 'src');
            isSim = context.isCodeGenTarget('sfun') || context.isCodeGenTarget('mex');
            tc = '';
            if ~isSim
                info = context.getToolchainInfo();
                if ~isempty(info)
                    tc = char(info.Name);
                end
            end
            impl = devkit_MPC5744P_coder.selectDriverImpl(isSim, tc, getenv('DK_DRIVER_IMPL'));
            buildInfo.addIncludePaths({fullfile(shared, 'drivers', 'include'), ...
                fullfile(shared, 'blocks', 'c'), src});
            buildInfo.addSourceFiles({'dk_blocks.c', 'dk_blocks_planned.c'}, fullfile(shared, 'blocks', 'c'));
            buildInfo.addSourceFiles('dk_coder_release.c', src);
            if strcmp(impl, 'target')
                buildInfo.addIncludePaths(fullfile(shared, 'drivers', 'target'));
                buildInfo.addSourceFiles('dk_hal_mpc5744p.c', fullfile(shared, 'drivers', 'target'));
            else
                buildInfo.addIncludePaths(fullfile(shared, 'drivers', 'host'));
                buildInfo.addSourceFiles('dk_hal_host.c', fullfile(shared, 'drivers', 'host'));
            end
            buildInfo.addDefines(['DK_DRIVER_IMPL_' upper(impl)]);
        end

        function root = sharedRoot()
            root = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'shared');
        end

        function checkRange(name, value, lo, hi)
            if ~(isscalar(value) && isreal(value) && value >= lo && value <= hi && value == round(value))
                devkit_MPC5744P_coder.diag('outOfRange', name, value, lo, hi);
            end
        end
    end
end
