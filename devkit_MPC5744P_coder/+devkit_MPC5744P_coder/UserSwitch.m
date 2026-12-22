classdef UserSwitch < devkit_MPC5744P_coder.DriverBlock
    % UserSwitch Read a board user switch.
    % Purpose: Block DK-BRD-SW. Outputs true while the switch is pressed,
    %   with polarity taken from the board map.
    % Reference: Req: HW-02, HW-02-1, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-BRD-SW'
        SwitchSet = matlab.system.StringSet({'SW1', 'SW2'})
    end

    properties (Nontunable)
        % Switch Board switch
        Switch = 'SW1'
    end

    methods
        function obj = UserSwitch(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function v = pin(obj)
            v = coder.const(@feval, 'devkit_MPC5744P_coder.DriverBlock.aliasPad', obj.Switch);
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            v = pin(obj);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_gpio_init', uint16(v(1)), uint8(0), uint8(0), uint8(0));
        end

        function pressed = stepImpl(obj)
            v = pin(obj);
            r = uint8(0);
            r = coder.ceval('dk_gpio_read', uint16(v(1)));
            pressed = xor(r ~= 0, v(2) ~= 0);
        end

        function releaseImpl(obj)
            v = pin(obj);
            coder.ceval('dk_gpio_deinit', uint16(v(1)));
        end

        function n = getNumInputsImpl(~)
            n = 0;
        end

        function n = getNumOutputsImpl(~)
            n = 1;
        end

        function name = getOutputNamesImpl(~)
            name = 'pressed';
        end

        function out = getOutputSizeImpl(~)
            out = [1 1];
        end

        function out = getOutputDataTypeImpl(~)
            out = 'logical';
        end

        function out = isOutputComplexImpl(~)
            out = false;
        end

        function out = isOutputFixedSizeImpl(~)
            out = true;
        end
    end
end
