classdef CanTransmit < devkit_MPC5744P_coder.DriverBlock
    % CanTransmit Send a classical CAN frame from one FlexCAN mailbox.
    % Purpose: Block DK-CAN-TX. When send is true, queues data(1:len) with Id and
    %   outputs the driver status (0 OK, 1 BUSY, 4 BUS_OFF, 5 ERROR).
    % Rationale: Fixed 8-byte payload plus length keeps storage static (DP-010-1).
    % Reference: Req: HW-06, DP-010-1, plans/20261222_125823_path-b-system-object-target.md

    properties (Constant, Hidden)
        BlockId = 'DK-CAN-TX'
    end

    properties (Nontunable)
        % Module FlexCAN module 0..2
        Module (1,1) double = 0
        % Id CAN identifier
        Id (1,1) double = 256
        % Extended Use 29-bit identifiers
        Extended (1,1) logical = false
        % Mailbox Message buffer 0..63
        Mailbox (1,1) double = 8
        % BitRate Bit rate in bit/s
        BitRate (1,1) double = 500000
    end

    methods
        function obj = CanTransmit(varargin)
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
            end
        end

        function setupImpl(obj)
            requireGeneratedCode(obj);
            coder.cinclude('dk_drivers.h');
            coder.ceval('dk_can_init', uint8(obj.Module), uint32(obj.BitRate));
            coder.ceval('dk_can_tx_config', uint8(obj.Module), uint8(obj.Mailbox), uint32(obj.Id), uint8(obj.Extended));
        end

        function status = stepImpl(obj, data, len, send)
            status = uint8(0);
            if send
                n = min(len, uint8(8));
                status = coder.ceval('dk_can_send', uint8(obj.Module), uint8(obj.Mailbox), coder.rref(data), n);
            end
        end

        function releaseImpl(obj)
            coder.ceval('dk_can_deinit', uint8(obj.Module));
        end

        function n = getNumInputsImpl(~)
            n = 3;
        end

        function n = getNumOutputsImpl(~)
            n = 1;
        end

        function varargout = getInputNamesImpl(~)
            varargout = {'data', 'len', 'send'};
        end

        function validateInputsImpl(~, data, len, send)
            validateattributes(data, {'uint8'}, {'numel', 8});
            validateattributes(len, {'uint8'}, {'scalar'});
            validateattributes(send, {'logical'}, {'scalar'});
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
