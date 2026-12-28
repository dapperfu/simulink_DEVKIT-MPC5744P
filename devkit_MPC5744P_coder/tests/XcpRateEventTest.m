classdef XcpRateEventTest < matlab.unittest.TestCase
    % Purpose: AT-13. Check the DAQ event names, and on a HelloWorld2_coder build that the A2L has
    %   one event per model rate and puts each measurement on the rate that computes it.
    % Rationale: The A2L comes from the linked ELF, so the build test spans model -> records ->
    %   ELF -> A2L. The expected rate of a signal is written out here, not taken from the hook.
    % Assumptions: The LLVM VLE toolchain and xcp-a2l are installed. A target build takes minutes.
    % Constraints: Works on a copy of the example in a temporary folder.
    % Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc

    properties (TestParameter)
        name = struct( ...
            'ms', {{0.01, 1, 'event_10ms'}}, ...
            'us', {{[5e-5 0.01], 1, 'event_50us'}}, ...
            'notWholeMs', {{0.0015, 1, 'event_1500us'}}, ...
            'second', {{1, 1, 'event_1000ms'}}, ...
            'duplicate2', {{[0.001 0.01 0.01], 3, 'event_10ms-2'}}, ...
            'duplicate3', {{[0.01 0.01 0.01], 3, 'event_10ms-3'}})
    end

    methods (Test)
        function eventName(tc, name)
            tc.verifyEqual(dkXcpEventName(name{1}, name{2}), name{3});
        end

        function a2lNamesTheRates(tc)
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            example = fullfile(root, 'examples', 'HelloWorld2_coder');
            tc.applyFixture(matlab.unittest.fixtures.WorkingFolderFixture);
            copyfile(fullfile(example, 'HelloWorld2_coder.slx'), pwd);
            copyfile(fullfile(example, 'HelloWorld2_init.m'), pwd);
            m = 'HelloWorld2_coder';
            load_system(m);
            tc.addTeardown(@() close_system(m, 0));
            slbuild(m);
            a2l = fileread(fullfile(pwd, [m '.a2l']));
            events = regexp(a2l, '/begin EVENT "([^"]*)" "[^"]*" (\d+)', 'tokens');
            tc.verifyEqual([events{:}], {'event_1ms', '0', 'event_100ms', '1'});
            tc.verifyEqual(channel(a2l, 'greenLed'), '0');
            for slow = {'blueCmd', 'greenFreqHz', 'potRaw', 'sw1Filt1s', 'heartbeat'}
                tc.verifyEqual(channel(a2l, slow{1}), '1', slow{1});
            end
        end
    end
end

function ch = channel(a2l, name)
% Event channel of one measurement in the A2L text.
ch = regexp(a2l, ['/begin MEASUREMENT ' name ' .*?FIXED_EVENT_LIST EVENT (\d+)'], 'tokens', 'once');
ch = ch{1};
end
