classdef IconLineTest < matlab.unittest.TestCase
    % Unit tests of dkIconLine: block icon text from devkit_blocks.json parameter data.
    % Reference: plans/20261228_184925_can-id-input-and-config-icons.md

    methods (Test)
        function dropdownLabelUpToParenthesis(tc)
            q.options = struct('value', {0, 1}, 'label', {'80 MHz (fastest)', '40 MHz'});
            tc.verifyEqual(dkIconLine(q, '', 0), "80 MHz");
            tc.verifyEqual(dkIconLine(q, '', 1), "40 MHz");
        end

        function dropdownShortWins(tc)
            q.options = {struct('value', 0, 'label', 'Standard (11-bit)', 'short', 'Std 11-bit')};
            tc.verifyEqual(dkIconLine(q, '', 0), "Std 11-bit");
        end

        function numberThroughFormat(tc)
            q = struct('icon', '%d ms');
            tc.verifyEqual(dkIconLine(q, '50', 50), "50 ms");
        end

        function stringThroughFormat(tc)
            q = struct('icon', '%s');
            tc.verifyEqual(dkIconLine(q, '''ECU1''', 'ECU1'), "ECU1");
        end

        function canIdNumberAndString(tc)
            q = struct('icon', 'ID 0x%03X', 'input', 'can_id');
            tc.verifyEqual(dkIconLine(q, '26', 26), "ID 0x01A");
            tc.verifyEqual(dkIconLine(q, '''0x21a''', 538), "ID 0x21A");
        end

        function canIdVariableShowsName(tc)
            q = struct('icon', 'ID 0x%03X', 'input', 'can_id');
            tc.verifyEqual(dkIconLine(q, 'kHeartbeatId', 538), "ID kHeartbeatId (0x21A)");
        end

        function noIconNoLine(tc)
            q = struct('name', 'x');
            tc.verifyEqual(dkIconLine(q, '3', 3), "");
        end
    end
end
