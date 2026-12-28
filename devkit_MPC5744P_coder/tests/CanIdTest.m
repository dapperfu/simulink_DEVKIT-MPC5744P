classdef CanIdTest < matlab.unittest.TestCase
    % Unit tests of dkCanId: number, variable value and '0x..' string entry of CAN IDs.
    % Reference: plans/20261228_184925_can-id-input-and-config-icons.md

    methods (Test)
        function hexStringIsConverted(tc)
            tc.verifyEqual(dkCanId('0x21a', 0, 'id'), 538);
            tc.verifyEqual(dkCanId("0X7FF", 0, 'id'), 2047);
        end

        function numberPassesThrough(tc)
            tc.verifyEqual(dkCanId(uint16(0x1A), 0, 'id'), 26);
            tc.verifyEqual(dkCanId(256, 0, 'id'), 256);
        end

        function extendedAllows29Bits(tc)
            tc.verifyEqual(dkCanId('0x1FFFFFFF', 1, 'id'), 536870911);
        end

        function standardRefusesAbove7FF(tc)
            tc.verifyError(@() dkCanId('0x800', 0, 'id', 'm/CAN'), 'devkit:canId:range');
            tc.verifyError(@() dkCanId(2048, 0, 'id'), 'devkit:canId:range');
        end

        function extendedRefusesAbove29Bits(tc)
            tc.verifyError(@() dkCanId('0x20000000', 1, 'id'), 'devkit:canId:range');
        end

        function stringWithout0xIsRefused(tc)
            tc.verifyError(@() dkCanId('21a', 0, 'id'), 'devkit:canId:format');
            tc.verifyError(@() dkCanId('538', 0, 'id'), 'devkit:canId:format');
        end

        function badHexIsRefused(tc)
            tc.verifyError(@() dkCanId('0x', 0, 'id'), 'devkit:canId:format');
            tc.verifyError(@() dkCanId('0x21g', 0, 'id'), 'devkit:canId:format');
        end

        function nonWholeNumberIsRefused(tc)
            tc.verifyError(@() dkCanId(1.5, 0, 'id'), 'devkit:canId:format');
            tc.verifyError(@() dkCanId(-1, 0, 'id'), 'devkit:canId:format');
        end

        function errorNamesBlockAndParameter(tc)
            try
                dkCanId('0x800', 0, 'id_mask', 'model/CAN Receive');
                tc.verifyFail('no error');
            catch e
                tc.verifySubstring(e.message, 'model/CAN Receive');
                tc.verifySubstring(e.message, 'id_mask');
            end
        end
    end
end
