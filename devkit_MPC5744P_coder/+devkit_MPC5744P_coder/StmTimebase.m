classdef StmTimebase < devkit_MPC5744P_coder.DriverBlock
    % StmTimebase Read the System Timer Module free-running counter.
    % Purpose: Block DK-STM-TB. Outputs STM ticks for timestamps and rollover-safe
    %   elapsed time measurement.
    % Reference: Req: HW-05, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-STM-TB'
        ClockHz = 40e6
    end

    properties (Nontunable)
        % Module STM module (0)
        Module (1,1) double = 0
        % Prescaler Clock divider 1..256
        Prescaler (1,1) double = 1
    end

    methods
        function obj = StmTimebase(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function validatePropertiesImpl(obj)
            if coder.target('MATLAB')
                devkit_MPC5744P_coder.DriverBlock.checkRange('Module', obj.Module, 0, 0);
                devkit_MPC5744P_coder.DriverBlock.checkRange('Prescaler', obj.Prescaler, 1, 256);
            end
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_stm_init', uint8(obj.Module), uint16(obj.Prescaler), stepTicks(obj, obj.ClockHz));
        end

        function ticks = stepImpl(obj)
            ticks = uint32(0);
            ticks = coder.ceval('dk_stm_read', uint8(obj.Module));
        end

        function releaseImpl(obj)
            coder.ceval('dk_stm_deinit', uint8(obj.Module));
        end

        function n = getNumInputsImpl(~)
            n = 0;
        end

        function n = getNumOutputsImpl(~)
            n = 1;
        end

        function name = getOutputNamesImpl(~)
            name = 'ticks';
        end

        function out = getOutputSizeImpl(~)
            out = [1 1];
        end

        function out = getOutputDataTypeImpl(~)
            out = 'uint32';
        end

        function out = isOutputComplexImpl(~)
            out = false;
        end

        function out = isOutputFixedSizeImpl(~)
            out = true;
        end
    end
end
