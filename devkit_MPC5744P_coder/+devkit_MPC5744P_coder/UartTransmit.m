classdef UartTransmit < devkit_MPC5744P_coder.DriverBlock
    % UartTransmit Send bytes on a LINFlexD UART.
    % Purpose: Block DK-UART-TX. Sends data(1:len) each step and outputs the
    %   driver status (0 OK, 2 TIMEOUT, 5 ERROR).
    % Rationale: Fixed 64-byte buffer keeps storage static (DP-010-1).
    % Reference: Req: HW-07, DP-010-1, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-UART-TX'
    end

    properties (Nontunable)
        % Instance LINFlexD instance 0..1
        Instance (1,1) double = 0
        % BaudRate Baud rate, 8N1
        BaudRate (1,1) double = 115200
    end

    methods
        function obj = UartTransmit(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function validatePropertiesImpl(obj)
            if coder.target('MATLAB')
                devkit_MPC5744P_coder.DriverBlock.checkRange('Instance', obj.Instance, 0, 1);
                devkit_MPC5744P_coder.DriverBlock.checkRange('BaudRate', obj.BaudRate, 1200, 2000000);
            end
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_uart_init', uint8(obj.Instance), uint32(obj.BaudRate));
        end

        function status = stepImpl(obj, data, len)
            n = min(len, uint8(64));
            status = uint8(0);
            status = coder.ceval('dk_uart_write', uint8(obj.Instance), coder.rref(data), n);
        end

        function releaseImpl(obj)
            coder.ceval('dk_uart_deinit', uint8(obj.Instance));
        end

        function n = getNumInputsImpl(~)
            n = 2;
        end

        function n = getNumOutputsImpl(~)
            n = 1;
        end

        function varargout = getInputNamesImpl(~)
            varargout = {'data', 'len'};
        end

        function validateInputsImpl(~, data, len)
            validateattributes(data, {'uint8'}, {'numel', 64});
            validateattributes(len, {'uint8'}, {'scalar'});
        end

        function varargout = getOutputNamesImpl(~)
            varargout = {'status'};
        end

        function varargout = getOutputSizeImpl(~)
            varargout = {[1 1]};
        end

        function varargout = getOutputDataTypeImpl(~)
            varargout = {'uint8'};
        end

        function varargout = isOutputComplexImpl(~)
            varargout = num2cell(false(1, 1));
        end

        function varargout = isOutputFixedSizeImpl(~)
            varargout = num2cell(true(1, 1));
        end
    end
end
