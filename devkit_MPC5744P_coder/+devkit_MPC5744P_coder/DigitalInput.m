classdef DigitalInput < devkit_MPC5744P_coder.DriverBlock
    % DigitalInput Read one SIUL2 pad as an input.
    % Purpose: Block DK-GPIO-DI. Outputs the pad level every step.
    % Reference: Req: HW-01, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-GPIO-DI'
    end

    properties (Nontunable)
        % Pad MPC5744P pad name, PA0..PJ15
        Pad = 'PA1'
        % Pull Internal pull resistor
        Pull = 'none'
    end

    properties (Constant, Hidden)
        PullSet = matlab.system.StringSet({'none', 'up', 'down'})
    end

    methods
        function obj = DigitalInput(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function validatePropertiesImpl(obj)
            devkit_MPC5744P_coder.DriverBlock.padIndex(obj.Pad);
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            pad = devkit_MPC5744P_coder.DriverBlock.constPad(obj.Pad);
            switch obj.Pull
                case 'up'
                    pull = uint8(1);
                case 'down'
                    pull = uint8(2);
                otherwise
                    pull = uint8(0);
            end
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_gpio_init', pad, uint8(0), pull, uint8(0));
        end

        function y = stepImpl(obj)
            pad = devkit_MPC5744P_coder.DriverBlock.constPad(obj.Pad);
            v = uint8(0);
            v = coder.ceval('dk_gpio_read', pad);
            y = v ~= 0;
        end

        function releaseImpl(obj)
            coder.ceval('dk_gpio_deinit', devkit_MPC5744P_coder.DriverBlock.constPad(obj.Pad));
        end

        function n = getNumInputsImpl(~)
            n = 0;
        end

        function n = getNumOutputsImpl(~)
            n = 1;
        end

        function name = getOutputNamesImpl(~)
            name = 'y';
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
