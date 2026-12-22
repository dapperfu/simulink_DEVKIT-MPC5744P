classdef Potentiometer < devkit_MPC5744P_coder.DriverBlock
    % Potentiometer Read the board potentiometer.
    % Purpose: Block DK-BRD-POT. The ADC module and channel come from the board
    %   map alias POT, so the alias and the ADC channel are one resource (HW-02-1).
    % Reference: Req: HW-02, HW-02-1, HW-03, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-BRD-POT'
    end

    methods
        function obj = Potentiometer(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function v = route(~)
            v = coder.const(@feval, 'devkit_MPC5744P_coder.DriverBlock.aliasAdc', 'POT');
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            v = route(obj);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_adc_init', uint8(v(1)), uint8(v(2)));
        end

        function raw = stepImpl(obj)
            v = route(obj);
            raw = uint16(0);
            raw = coder.ceval('dk_adc_read', uint8(v(1)), uint8(v(2)));
        end

        function releaseImpl(obj)
            v = route(obj);
            coder.ceval('dk_adc_deinit', uint8(v(1)), uint8(v(2)));
        end

        function n = getNumInputsImpl(~)
            n = 0;
        end

        function n = getNumOutputsImpl(~)
            n = 1;
        end

        function name = getOutputNamesImpl(~)
            name = 'raw';
        end

        function out = getOutputSizeImpl(~)
            out = [1 1];
        end

        function out = getOutputDataTypeImpl(~)
            out = 'uint16';
        end

        function out = isOutputComplexImpl(~)
            out = false;
        end

        function out = isOutputFixedSizeImpl(~)
            out = true;
        end
    end
end
