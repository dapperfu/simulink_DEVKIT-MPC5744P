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
        % sample_time Sample time (s, -1 = inherited)
        sample_time = 0.01
    end

    properties (Abstract, Constant, Hidden)
        BlockId
    end

    methods
        function t = layoutText(obj)
            % Icon lines and port labels, for sizing the block so its mask
            % reads cleanly (tools/simulink_PersonalToolchainTools/arrangeSystem).
            t.icon = string(getIconImpl(obj));
            t.inputs = portNames(obj, getNumInputs(obj), @getInputNamesImpl);
            t.outputs = portNames(obj, getNumOutputs(obj), @getOutputNamesImpl);
        end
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

        function icon = getIconImpl(obj)
            % Block name, then the settings dkBlockIcon picks from devkit_blocks.json
            % (dropdown short labels, "ID 0x01A", ...), so a printed diagram shows them.
            % Reference: plans/20261228_184925_can-id-input-and-config-icons.md
            names = split(string(class(obj)), '.');
            icon = names(end);
            if ~isprop(obj, 'BlockName')
                return
            end
            vals = struct();
            for p = string(properties(obj))'
                vals.(p) = obj.(p);
            end
            icon = [icon, dkBlockIcon(ownBlock(obj), obj.BlockName, vals)];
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
            src = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'src');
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
            % XCP Server blocks (XCP-012): dk_blocks.c calls dk_xcp, so its server and the vendored
            % xcp-c core are always built; the host build adds the SocketCAN/TCP link, as Path A does.
            xcp = fullfile(shared, 'xcp', 'c');
            xcpc = fullfile(xcp, 'xcp-c');
            buildInfo.addIncludePaths({xcp, xcpc});
            buildInfo.addSourceFiles('dk_xcp.c', xcp);
            buildInfo.addSourceFiles({'xcp_core.c', 'xcp_symbols.c'}, xcpc);
            if ~strcmp(impl, 'target')
                buildInfo.addSourceFiles({'xcp_posix.c', 'xcp_socketcan.c'}, xcpc);
            end
            buildInfo.addDefines(['DK_DRIVER_IMPL_' upper(impl)]);
        end

        function root = sharedRoot()
            root = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'shared');
        end

        function v = paramValue(cls, name, raw)
            % Numeric value of a block parameter as the C functions see it.
            % Dropdown parameters hold a label; others hold a number or its text.
            % Reference: plans/20261222_155722_readable-mask-dropdowns.md
            [labels, values] = devkit_MPC5744P_coder.DriverBlock.paramOptions(cls, name);
            if ~isempty(labels) && any(strcmp(labels, raw))
                v = double(values(strcmp(labels, raw)));
            elseif ischar(raw) || isstring(raw)
                v = str2double(raw);
            else
                v = double(raw);
            end
        end

        function s = paramLabel(cls, name, value)
            % Dialog text for a numeric value: its label for a dropdown, else the number.
            % Reference: plans/20261222_155722_readable-mask-dropdowns.md
            if ischar(value) || isstring(value)
                value = str2double(value);
            end
            [labels, values] = devkit_MPC5744P_coder.DriverBlock.paramOptions(cls, name);
            if isempty(labels)
                s = num2str(value, 15);
            elseif any(values == value)
                s = labels{values == value};
            else
                devkit_MPC5744P_coder.diag('outOfRange', name, value, min(values), max(values));
            end
        end

        function [labels, values] = paramOptions(cls, name)
            % Labels and values of a dropdown parameter; empty when it is an edit field.
            mc = meta.class.fromName(cls);
            props = mc.PropertyList;
            set = props(strcmp({props.Name}, [name 'Set']));
            labels = {};
            values = [];
            if ~isempty(set)
                labels = cellstr(getAllowedValues(set.DefaultValue));
                obj = feval(cls);
                values = zeros(size(labels));
                for i = 1:numel(labels)
                    obj.(name) = labels{i};
                    values(i) = double(obj.([name 'Value']));
                end
            end
        end

        function checkRange(name, value, lo, hi)
            if ~(isscalar(value) && isreal(value) && value >= lo && value <= hi && value == round(value))
                devkit_MPC5744P_coder.diag('outOfRange', name, value, lo, hi);
            end
        end
    end
end

function names = portNames(obj, n, getter)
%PORTNAMES Port labels as a string array, empty when the class sets none.
names = strings(1, 0);
if n == 0
    return
end
c = cell(1, n);
[c{:}] = getter(obj);
names = string(c);
end

function blk = ownBlock(obj)
% The MATLAB System block drawing obj's icon, so a CAN ID typed as a variable shows its name;
% '' when the current block is not this System object (e.g. a command-line object).
blk = '';
try
    h = gcbh;
    if strcmp(get_param(h, 'BlockType'), 'MATLABSystem') && ...
            strcmp(get_param(h, 'System'), class(obj))
        blk = h;
    end
catch
    % No current block: show the values without variable names.
end
end
