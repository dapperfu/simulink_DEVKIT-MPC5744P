classdef UartReceive < devkit_MPC5744P_coder.DriverBlock
    % UartReceive Read received bytes from a LINFlexD UART.
    % Purpose: Block DK-UART-RX. Outputs up to 64 bytes received since the last
    %   step, their count and the driver status (0 OK, 3 OVERFLOW, 6 NO_DATA).
    % Reference: Req: HW-07, DP-010-1, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-UART-RX'
    end

    properties (Nontunable)
        % Instance LINFlexD instance 0..1
        Instance (1,1) double = 0
        % BaudRate Baud rate, 8N1
        BaudRate (1,1) double = 115200
    end

    methods
        function obj = UartReceive(varargin)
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

        function [data, len, status] = stepImpl(obj)
            data = zeros(64, 1, 'uint8');
            len = uint8(0);
            status = uint8(0);
            status = coder.ceval('dk_uart_read', uint8(obj.Instance), coder.wref(data), uint8(64), coder.wref(len));
        end

        function releaseImpl(obj)
            coder.ceval('dk_uart_deinit', uint8(obj.Instance));
        end

        function n = getNumInputsImpl(~)
            n = 0;
        end

        function n = getNumOutputsImpl(~)
            n = 3;
        end

        function varargout = getOutputNamesImpl(~)
            varargout = {'data', 'len', 'status'};
        end

        function varargout = getOutputSizeImpl(~)
            varargout = {[64 1], [1 1], [1 1]};
        end

        function varargout = getOutputDataTypeImpl(~)
            varargout = {'uint8', 'uint8', 'uint8'};
        end

        function varargout = isOutputComplexImpl(~)
            varargout = num2cell(false(1, 3));
        end

        function varargout = isOutputFixedSizeImpl(~)
            varargout = num2cell(true(1, 3));
        end
    end
end
