classdef CanReceive < devkit_MPC5744P_coder.DriverBlock
    % CanReceive Poll one FlexCAN receive mailbox.
    % Purpose: Block DK-CAN-RX. Outputs the newest accepted frame, its length and
    %   identifier, isNew for one step after reception, and the driver status
    %   (0 OK, 3 OVERFLOW, 4 BUS_OFF, 6 NO_DATA). Data holds its last value.
    % Reference: Req: HW-06, DP-010-1, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-CAN-RX'
    end

    properties (Nontunable)
        % Module FlexCAN module 0..2
        Module (1,1) double = 0
        % Id CAN identifier
        Id (1,1) double = 512
        % Extended Use 29-bit identifiers
        Extended (1,1) logical = false
        % Mailbox Message buffer 0..63
        Mailbox (1,1) double = 16
        % IdMask Acceptance mask, 1 bits must match
        IdMask (1,1) double = 2047
        % BitRate Bit rate in bit/s
        BitRate (1,1) double = 500000
    end

    properties (Access = private)
        Data
        Len
        RxId
    end

    methods
        function obj = CanReceive(varargin)
            setProperties(obj, nargin, varargin{:});
        end
    end

    methods (Access = protected)
        function validatePropertiesImpl(obj)
            if coder.target('MATLAB')
                devkit_MPC5744P_coder.DriverBlock.checkRange('Module', obj.Module, 0, 2);
                devkit_MPC5744P_coder.DriverBlock.checkRange('Mailbox', obj.Mailbox, 0, 63);
                devkit_MPC5744P_coder.DriverBlock.checkRange('BitRate', obj.BitRate, 10000, 1000000);
                if obj.Extended
                    devkit_MPC5744P_coder.DriverBlock.checkRange('Id', obj.Id, 0, 536870911);
                else
                    devkit_MPC5744P_coder.DriverBlock.checkRange('Id', obj.Id, 0, 2047);
                end
                if mod(40e6, obj.BitRate * 16) ~= 0
                    devkit_MPC5744P_coder.diag('badBitRate', obj.BitRate, obj.Module);
                end
                devkit_MPC5744P_coder.DriverBlock.checkRange('IdMask', obj.IdMask, 0, 536870911);
            end
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            obj.Data = zeros(8, 1, 'uint8');
            obj.Len = uint8(0);
            obj.RxId = uint32(0);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_can_init', uint8(obj.Module), uint32(obj.BitRate));
            coder.ceval('dk_can_rx_config', uint8(obj.Module), uint8(obj.Mailbox), uint32(obj.Id), uint32(obj.IdMask), uint8(obj.Extended));
        end

        function resetImpl(obj)
            obj.Data(:) = 0;
            obj.Len = uint8(0);
            obj.RxId = uint32(0);
        end

        function [data, len, id, isNew, status] = stepImpl(obj)
            buf = zeros(8, 1, 'uint8');
            n = uint8(0);
            rid = uint32(0);
            status = uint8(0);
            status = coder.ceval('dk_can_receive', uint8(obj.Module), uint8(obj.Mailbox), coder.wref(buf), coder.wref(n), coder.wref(rid));
            isNew = status == 0 || status == 3;
            if isNew
                obj.Data = buf;
                obj.Len = n;
                obj.RxId = rid;
            end
            data = obj.Data;
            len = obj.Len;
            id = obj.RxId;
        end

        function releaseImpl(obj)
            coder.ceval('dk_can_deinit', uint8(obj.Module));
        end

        function n = getNumInputsImpl(~)
            n = 0;
        end

        function n = getNumOutputsImpl(~)
            n = 5;
        end

        function varargout = getOutputNamesImpl(~)
            varargout = {'data', 'len', 'id', 'isNew', 'status'};
        end

        function varargout = getOutputSizeImpl(~)
            varargout = {[8 1], [1 1], [1 1], [1 1], [1 1]};
        end

        function varargout = getOutputDataTypeImpl(~)
            varargout = {'uint8', 'uint8', 'uint32', 'logical', 'uint8'};
        end

        function varargout = isOutputComplexImpl(~)
            varargout = num2cell(false(1, 5));
        end

        function varargout = isOutputFixedSizeImpl(~)
            varargout = num2cell(true(1, 5));
        end
    end
end
