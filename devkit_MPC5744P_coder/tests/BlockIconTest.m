classdef BlockIconTest < matlab.unittest.TestCase
    % Unit tests of dkBlockIcon against the real devkit_blocks.json.
    % Reference: plans/20261228_184925_can-id-input-and-config-icons.md

    methods (Test)
        function adcConfigShowsModuleAndClock(tc)
            v = struct('module', 1, 'clock', 0, 'sample', 255, 'align', 0);
            lines = dkBlockIcon('', 'adc_config', v);
            tc.verifyEqual(lines(1:2), ["ADC_1", "80 MHz"]);
        end

        function canReceiveShowsHexIdAndMask(tc)
            v = struct('module', 0, 'id', 538, 'extended', 0, 'id_mask', 2047);
            lines = dkBlockIcon('', 'can_receive', v);
            tc.verifyEqual(lines, ["FlexCAN_0", "ID 0x21A", "Std 11-bit", "Mask 0x7FF"]);
        end

        function dropdownLabelIsAccepted(tc)
            v = struct('module', 'FlexCAN_2', 'id', 1, 'extended', 'Extended (29-bit)', 'dlc', '8 bytes');
            lines = dkBlockIcon('', 'can_transmit', v);
            tc.verifyEqual(lines, ["FlexCAN_2", "ID 0x001", "Ext 29-bit", "8 bytes"]);
        end

        function hexStringIdIsShownAsNumber(tc)
            v = struct('module', 0, 'id', '0x21a', 'extended', 0, 'dlc', 8);
            lines = dkBlockIcon('', 'can_transmit', v);
            tc.verifyEqual(lines(2), "ID 0x21A");
        end

        function iconParamsPickKeySettings(tc)
            v = struct('module', 0, 'prescale', 0, 'edge', 0, 'pad_ch0', 0);
            lines = dkBlockIcon('', 'etimer0_config', v);
            tc.verifyNumElements(lines, 3);
            tc.verifyEqual(lines(3), "Rising edge");
        end

        function everyBlockWithParamsShowsSomething(tc)
            spec = jsondecode(fileread(fullfile(fileparts(fileparts(fileparts( ...
                mfilename('fullpath')))), 'shared', 'blocks', 'devkit_blocks.json')));
            entries = [asCell(spec.blocks); asCell(spec.config_blocks)];
            for k = 1:numel(entries)
                b = entries{k};
                if isempty(b.params)
                    continue
                end
                p = b.params;
                if ~iscell(p)
                    p = num2cell(p);
                end
                v = struct();
                for i = 1:numel(p)
                    v.(p{i}.name) = p{i}.default;
                end
                tc.verifyNotEmpty(dkBlockIcon('', b.name, v), b.name);
            end
        end
    end
end

function c = asCell(s)
% Struct array or cell of structs as a column cell.
if iscell(s)
    c = s(:);
else
    c = num2cell(s(:));
end
end
