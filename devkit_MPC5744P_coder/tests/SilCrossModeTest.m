classdef SilCrossModeTest < matlab.unittest.TestCase
    % Purpose: Run the same vectors through normal simulation and host SIL for
    %   each library block and compare outputs and driver traces sample by sample.
    % Rationale: SIL compiles the generated production C with host drivers
    %   linked in (SIL-002, SIL-002-1); identical vectors and one trace format
    %   let one comparison cover both modes (SIL-003, SIL-003-1). PIL runs need
    %   the board and stay PENDING.
    % Assumptions: Needs Embedded Coder; skipped where it is not licensed.
    % Reference: Req: ST-01, ST-02, ST-04, SIL-001, SIL-002, SIL-003, SIL-003-1, plans/20261222_125823_path-b-system-object-target.md

    properties (TestParameter)
        c = struct( ...
            'DigitalInput', {{'devkit_MPC5744P_coder.DigitalInput', struct('pad', '20'), {}, "2,gpio.20,1"}}, ...
            'AdcRead', {{'devkit_MPC5744P_coder.AdcRead', struct('module', '1', 'channel', '3'), {}, ["0,adc.1.3,7"; "2,adc.1.3,4095"]}}, ...
            'PitCounter', {{'devkit_MPC5744P_coder.PitCounter', struct(), {}, strings(0, 1)}}, ...
            'CanReceive', {{'devkit_MPC5744P_coder.CanReceive', struct('id', '512'), {}, ["1,can.0.rx,200:AABB"; "3,fault.can.0.rx,6"]}}, ...
            'UartTransmit', {{'devkit_MPC5744P_coder.UartTransmit', struct(), {uint8(repmat((1:8)', 1, 4)), uint8([3 0 8 1])}, strings(0, 1)}})
    end

    methods (TestClassSetup)
        function needsEmbeddedCoder(tc)
            tc.assumeTrue(license('test', 'RTW_Embedded_Coder') == 1 && ~isempty(which('ert.tlc')), 'Embedded Coder not licensed or not installed here');
            root = fileparts(fileparts(mfilename('fullpath')));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(root));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(fullfile(root, 'tools')));
        end
    end

    methods (Test)
        function silMatchesNormalSimulation(tc, c)
            args = {c{1}, c{2}, c{3}, 'Steps', 4, 'Vectors', c{4}};
            n = run_block_harness(args{:});
            s = run_block_harness(args{:}, 'SimulationMode', 'software-in-the-loop (sil)');
            for k = 1:numel(n.outputs)
                d = find(n.outputs{k} ~= s.outputs{k}, 1);
                tc.verifyEmpty(d, sprintf('output %d first diverges at sample %d', k, d));
            end
            tc.verifyEqual(s.trace, n.trace, 'driver transactions');
        end
    end
end
