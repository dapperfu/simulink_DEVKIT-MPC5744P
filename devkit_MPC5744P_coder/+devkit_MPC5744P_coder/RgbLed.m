classdef RgbLed < devkit_MPC5744P_coder.DriverBlock
    % RgbLed Switch one channel of the board RGB LED.
    % Purpose: Block DK-BRD-LED. Input on=true lights the channel; polarity
    %   comes from the board map, so the model never handles active-low wiring.
    % Reference: Req: HW-02, HW-02-1, DP-010, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-BRD-LED'
        ChannelSet = matlab.system.StringSet({'red', 'green', 'blue'})
    end

    properties (Nontunable)
        % Channel LED color channel
        Channel = 'red'
    end

    methods
        function obj = RgbLed(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function v = pin(obj)
            v = coder.const(@feval, 'devkit_MPC5744P_coder.DriverBlock.aliasPad', ['LED_' obj.Channel]);
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            v = pin(obj);
            coder.cinclude('dk_drivers.h');
            % Off level is driven before the output is enabled.
            coder.ceval('dk_gpio_init', uint16(v(1)), uint8(1), uint8(0), uint8(v(2)));
        end

        function stepImpl(obj, on)
            v = pin(obj);
            coder.ceval('dk_gpio_write', uint16(v(1)), uint8(xor(on, v(2) ~= 0)));
        end

        function releaseImpl(obj)
            v = pin(obj);
            coder.ceval('dk_gpio_deinit', uint16(v(1)));
        end

        function n = getNumInputsImpl(~)
            n = 1;
        end

        function n = getNumOutputsImpl(~)
            n = 0;
        end

        function name = getInputNamesImpl(~)
            name = 'on';
        end

        function validateInputsImpl(~, on)
            validateattributes(on, {'logical'}, {'scalar'});
        end
    end
end
