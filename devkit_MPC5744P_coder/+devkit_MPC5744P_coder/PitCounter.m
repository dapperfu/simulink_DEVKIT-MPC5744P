classdef PitCounter < devkit_MPC5744P_coder.DriverBlock
    % PitCounter Read a PIT channel down counter.
    % Purpose: Block DK-PIT-CNT. Starts the channel with LoadValue and outputs
    %   the current count.
    % Reference: Req: HW-05, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-PIT-CNT'
        ClockHz = 40e6
    end

    properties (Nontunable)
        % Channel PIT channel 0..3
        Channel (1,1) double = 1
        % LoadValue Reload value in clock ticks
        LoadValue (1,1) double = 4294967295
    end

    methods
        function obj = PitCounter(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function validatePropertiesImpl(obj)
            if coder.target('MATLAB')
                devkit_MPC5744P_coder.DriverBlock.checkRange('Channel', obj.Channel, 0, 3);
                devkit_MPC5744P_coder.DriverBlock.checkRange('LoadValue', obj.LoadValue, 1, 4294967295);
            end
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_pit_init', uint8(obj.Channel), uint32(obj.LoadValue), stepTicks(obj, obj.ClockHz));
        end

        function count = stepImpl(obj)
            count = uint32(0);
            count = coder.ceval('dk_pit_read', uint8(obj.Channel));
        end

        function releaseImpl(obj)
            coder.ceval('dk_pit_deinit', uint8(obj.Channel));
        end

        function n = getNumInputsImpl(~)
            n = 0;
        end

        function n = getNumOutputsImpl(~)
            n = 1;
        end

        function name = getOutputNamesImpl(~)
            name = 'count';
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
