classdef AdcRead < devkit_MPC5744P_coder.DriverBlock
    % AdcRead Single-channel 12-bit SARADC conversion.
    % Purpose: Block DK-ADC-READ. Triggers a conversion and outputs the raw result.
    % Reference: Req: HW-03, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-ADC-READ'
    end

    properties (Nontunable)
        % Module ADC module 0..3
        Module (1,1) double = 0
        % Channel ADC channel 0..15
        Channel (1,1) double = 0
    end

    methods
        function obj = AdcRead(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function validatePropertiesImpl(obj)
            if coder.target('MATLAB')
                devkit_MPC5744P_coder.DriverBlock.checkRange('Module', obj.Module, 0, 3);
                devkit_MPC5744P_coder.DriverBlock.checkRange('Channel', obj.Channel, 0, 15);
            end
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_adc_init', uint8(obj.Module), uint8(obj.Channel));
        end

        function raw = stepImpl(obj)
            raw = uint16(0);
            raw = coder.ceval('dk_adc_read', uint8(obj.Module), uint8(obj.Channel));
        end

        function releaseImpl(obj)
            coder.ceval('dk_adc_deinit', uint8(obj.Module), uint8(obj.Channel));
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
