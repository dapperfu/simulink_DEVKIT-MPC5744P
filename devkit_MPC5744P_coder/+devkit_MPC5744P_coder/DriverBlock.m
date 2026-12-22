classdef (Abstract) DriverBlock < matlab.System & coder.ExternalDependency
    % DriverBlock Base class of every Path B peripheral System object.
    % Purpose: Give every block one build dependency declaration, one sample time
    %   rule and one refusal of interpreted execution.
    % Rationale: Subclasses call only the dk_drivers.h C interface with
    %   coder.ceval. updateBuildInfo links the host model or the MPC5744P drivers,
    %   so generated algorithm code is identical for SIL and target (SIL-002-1).
    %   No Path A TLC or S-Function is referenced (DP-003).
    % Constraints: Simulation runs as code generation so normal simulation
    %   executes the same host C model as SIL (DP-011).
    % Reference: Req: DP-001, DP-003, DP-011, SIL-002-1, LIB-002, plans/20261222_125823_path-b-system-object-target.md

    properties (Nontunable)
        % SampleTime Discrete sample time in seconds
        SampleTime (1,1) double {mustBePositive} = 0.01
    end

    properties (Abstract, Constant, Hidden)
        BlockId
    end

    methods (Access = protected)
        function st = getSampleTimeImpl(obj)
            st = createSampleTime(obj, 'Type', 'Discrete', 'SampleTime', obj.SampleTime);
        end

        function flag = isInactivePropertyImpl(~, ~)
            flag = false;
        end

        function requireGeneratedCode(obj)
            % Interpreted MATLAB has no driver model; refuse instead of faking I/O.
            if coder.target('MATLAB')
                devkit_MPC5744P_coder.diag('interpreted', class(obj));
            end
        end

        function ticks = stepTicks(obj, clockHz)
            % Clock ticks between two steps; the host model uses it to advance time.
            ticks = uint32(min(round(obj.SampleTime * clockHz), double(intmax('uint32'))));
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
            root = devkit_MPC5744P_coder.DriverBlock.sharedRoot();
            isSim = context.isCodeGenTarget('sfun') || context.isCodeGenTarget('mex');
            tc = '';
            if ~isSim
                info = context.getToolchainInfo();
                if ~isempty(info)
                    tc = char(info.Name);
                end
            end
            impl = devkit_MPC5744P_coder.selectDriverImpl(isSim, tc, getenv('DK_DRIVER_IMPL'));
            buildInfo.addIncludePaths(fullfile(root, 'drivers', 'include'));
            if strcmp(impl, 'target')
                buildInfo.addSourceFiles('dk_target_mpc5744p.c', fullfile(root, 'drivers', 'target'));
            else
                buildInfo.addSourceFiles('dk_host.c', fullfile(root, 'drivers', 'host'));
            end
            buildInfo.addDefines(['DK_DRIVER_IMPL_' upper(impl)]);
        end

        function root = sharedRoot()
            root = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'shared');
        end

        function idx = constPad(name)
            % Pad index folded to a constant at code generation time.
            idx = coder.const(devkit_MPC5744P_coder.DriverBlock.padIndex(name));
        end

        function idx = padIndex(name)
            % MSCR index of a pad name such as 'PC11' (port * 16 + pin).
            % Plain character arithmetic so it also folds in generated code.
            c = char(name);
            ok = numel(c) >= 3 && numel(c) <= 4 && c(1) == 'P' && c(2) >= 'A' && c(2) <= 'J' ...
                && all(c(3:end) >= '0' & c(3:end) <= '9');
            pin = 0;
            if ok
                for k = 3:numel(c)
                    pin = pin * 10 + double(c(k) - '0');
                end
                ok = pin <= 15;
            end
            if ~ok
                if coder.target('MATLAB')
                    devkit_MPC5744P_coder.diag('badPad', c);
                else
                    coder.internal.error('Coder:builtins:Explicit', 'devkit:param:badPad');
                end
            end
            idx = uint16((double(c(2)) - double('A')) * 16 + pin);
        end

        function a = boardAlias(alias)
            % Board map entry for an alias such as 'LED_red' (HW-02-1).
            persistent map
            if isempty(map)
                map = jsondecode(fileread(fullfile(devkit_MPC5744P_coder.DriverBlock.sharedRoot(), 'board', 'board_map.json')));
            end
            entries = map.aliases;
            if ~iscell(entries)
                entries = num2cell(entries);
            end
            names = cellfun(@(e) e.alias, entries, 'UniformOutput', false);
            k = find(strcmp(names, alias), 1);
            if isempty(k)
                devkit_MPC5744P_coder.diag('unknownAlias', alias);
            end
            a = entries{k};
        end

        function v = aliasPad(alias)
            % [pad index, active-low flag] of a pad alias; folded at code generation.
            a = devkit_MPC5744P_coder.DriverBlock.boardAlias(alias);
            v = double([devkit_MPC5744P_coder.DriverBlock.padIndex(a.pad), strcmp(a.polarity, 'active-low')]);
        end

        function v = aliasAdc(alias)
            % [ADC module, channel] of an analog alias; folded at code generation.
            a = devkit_MPC5744P_coder.DriverBlock.boardAlias(alias);
            v = double([a.module, a.channel]);
        end

        function checkRange(name, value, lo, hi)
            if ~(value >= lo && value <= hi && value == round(value))
                devkit_MPC5744P_coder.diag('outOfRange', name, value, lo, hi);
            end
        end
    end
end
