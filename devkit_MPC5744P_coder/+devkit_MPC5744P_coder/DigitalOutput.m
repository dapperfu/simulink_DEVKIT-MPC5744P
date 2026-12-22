classdef DigitalOutput < devkit_MPC5744P_coder.DriverBlock
    % DigitalOutput Drive one SIUL2 pad as a push-pull output.
    % Purpose: Block DK-GPIO-DO. Writes input u to the pad every step.
    % Rationale: The initial level is written before the output buffer is enabled
    %   and the pad returns to a high-impedance safe state on release (DP-010).
    % Reference: Req: HW-01, DP-010, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-GPIO-DO'
    end

    properties (Nontunable)
        % Pad MPC5744P pad name, PA0..PJ15
        Pad = 'PA0'
        % InitialValue Level driven before the first step
        InitialValue (1,1) logical = false
    end

    methods
        function obj = DigitalOutput(varargin)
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
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_gpio_init', pad, uint8(1), uint8(0), uint8(obj.InitialValue));
        end

        function stepImpl(obj, u)
            pad = devkit_MPC5744P_coder.DriverBlock.constPad(obj.Pad);
            coder.ceval('dk_gpio_write', pad, uint8(u));
        end

        function releaseImpl(obj)
            pad = devkit_MPC5744P_coder.DriverBlock.constPad(obj.Pad);
            coder.ceval('dk_gpio_deinit', pad);
        end

        function n = getNumInputsImpl(~)
            n = 1;
        end

        function n = getNumOutputsImpl(~)
            n = 0;
        end

        function name = getInputNamesImpl(~)
            name = 'u';
        end

        function validateInputsImpl(~, u)
            validateattributes(u, {'logical'}, {'scalar'});
        end
    end
end
