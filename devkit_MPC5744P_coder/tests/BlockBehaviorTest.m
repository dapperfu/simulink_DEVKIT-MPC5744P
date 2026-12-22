classdef BlockBehaviorTest < matlab.unittest.TestCase
    % Purpose: Replay nominal, boundary, reset and fault vectors through every
    %   Path B block in normal simulation and check outputs and driver traces.
    % Rationale: Normal simulation runs the generated host C model, so these
    %   checks cover the host half of ST-02 and ST-03. Simulink SIL and PIL need
    %   Embedded Coder and are not claimed here.
    % Reference: Req: ST-02, ST-03, DP-011, HW-01, HW-02, HW-03, HW-05, HW-06, HW-07, plans/20261222_125823_path-b-system-object-target.md

    methods (TestClassSetup)
        function addPaths(tc)
            root = fileparts(fileparts(mfilename('fullpath')));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(root));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(fullfile(root, 'tools')));
        end
    end

    methods (Test)
        function digitalOutputInitThenWrites(tc)
            r = run_block_harness('devkit_MPC5744P_coder.DigitalOutput', struct('Pad', 'PC11', 'InitialValue', 'on'), ...
                {logical([0 1 1 0])}, 'Steps', 4);
            tc.verifySubstring(r.trace, '0,gpio.43,init,1:0:1');
            tc.verifySubstring(r.trace, sprintf('0,gpio.43,write,0\n1,gpio.43,write,1\n2,gpio.43,write,1\n3,gpio.43,write,0'));
            tc.verifySubstring(r.trace, 'gpio.43,deinit');
        end

        function digitalInputHoldsVectorLevel(tc)
            r = run_block_harness('devkit_MPC5744P_coder.DigitalInput', struct('Pad', 'PB4', 'Pull', 'up'), {}, ...
                'Steps', 4, 'Vectors', "2,gpio.20,value,1");
            tc.verifyEqual(r.outputs{1}, logical([0 0 1 1]));
            tc.verifySubstring(r.trace, '0,gpio.20,init,0:1:0');
        end

        function ledIsActiveLow(tc)
            r = run_block_harness('devkit_MPC5744P_coder.RgbLed', struct('Channel', 'green'), {logical([1 0])}, 'Steps', 2);
            tc.verifySubstring(r.trace, sprintf('0,gpio.44,init,1:0:1\n0,gpio.44,write,0\n1,gpio.44,write,1'));
        end

        function switchFollowsBoardMap(tc)
            r = run_block_harness('devkit_MPC5744P_coder.UserSwitch', struct('Switch', 'SW2'), {}, ...
                'Steps', 3, 'Vectors', "1,gpio.93,value,1");
            tc.verifyEqual(r.outputs{1}, logical([0 1 1]));
        end

        function adcClampsAtFullScale(tc)
            r = run_block_harness('devkit_MPC5744P_coder.AdcRead', struct('Module', '1', 'Channel', '3'), {}, ...
                'Steps', 4, 'Vectors', ["0,adc.1.3,value,0"; "1,adc.1.3,value,4095"; "2,adc.1.3,value,9999"; "3,adc.1.3,value,-5"]);
            tc.verifyEqual(r.outputs{1}, uint16([0 4095 4095 0]));
        end

        function potentiometerUsesAlias(tc)
            r = run_block_harness('devkit_MPC5744P_coder.Potentiometer', struct(), {}, ...
                'Steps', 2, 'Vectors', "0,adc.1.0,value,2048");
            tc.verifyEqual(r.outputs{1}, uint16([2048 2048]));
        end

        function pitReloads(tc)
            r = run_block_harness('devkit_MPC5744P_coder.PitCounter', struct('Channel', '1', 'LoadValue', '999999'), {}, 'Steps', 4);
            tc.verifyEqual(r.outputs{1}, uint32([999999 599999 199999 799999]));
        end

        function stmPrescales(tc)
            r = run_block_harness('devkit_MPC5744P_coder.StmTimebase', struct('Prescaler', '4'), {}, 'Steps', 3);
            tc.verifyEqual(r.outputs{1}, uint32([0 100000 200000]));
        end

        function canTransmitGatesAndFaults(tc)
            d = uint8(repmat((1:8)', 1, 4));
            r = run_block_harness('devkit_MPC5744P_coder.CanTransmit', struct('Id', '291'), ...
                {d, uint8([8 3 8 8]), logical([1 1 0 1])}, 'Steps', 4, 'Vectors', "2,can0.8,fault,busoff");
            tc.verifyEqual(r.outputs{1}, uint8([0 0 0 4]));
            tc.verifySubstring(r.trace, '0,can0.8,tx,123:0102030405060708');
            tc.verifySubstring(r.trace, '1,can0.8,tx,123:010203');
            tc.verifySubstring(r.trace, '2,can0.8,txstatus,4');
        end

        function canReceiveFiltersHoldsAndBusOff(tc)
            r = run_block_harness('devkit_MPC5744P_coder.CanReceive', struct('Id', '512', 'IdMask', '2046'), {}, 'Steps', 4, ...
                'Vectors', ["1,can0,rx,200:AABB"; "2,can0,rx,201:CC"; "2,can0,rx,300:DD"; "3,can0,fault,busoff"]);
            tc.verifyEqual(r.outputs{1}(1, :), uint8([0 170 204 204]));
            tc.verifyEqual(r.outputs{2}, uint8([0 2 1 1]));
            tc.verifyEqual(r.outputs{3}, uint32([0 512 513 513]));
            tc.verifyEqual(r.outputs{4}, logical([0 1 1 0]));
            tc.verifyEqual(r.outputs{5}, uint8([6 0 0 4]));
        end

        function uartTransmitTimeout(tc)
            b = zeros(64, 3, 'uint8');
            b(1:3, :) = 72;
            r = run_block_harness('devkit_MPC5744P_coder.UartTransmit', struct(), {b, uint8([3 0 2])}, ...
                'Steps', 3, 'Vectors', "2,uart0,txfault,timeout");
            tc.verifyEqual(r.outputs{1}, uint8([0 0 2]));
            tc.verifySubstring(r.trace, '0,uart0,tx,484848');
        end

        function uartReceiveFragmentAndOverflow(tc)
            r = run_block_harness('devkit_MPC5744P_coder.UartReceive', struct('Instance', '1'), {}, 'Steps', 3, ...
                'Vectors', ["1,uart1,rx,48656C6C6F"; "2,uart1,fault,overflow"]);
            tc.verifyEqual(r.outputs{1}(1:5, 2)', uint8('Hello'));
            tc.verifyEqual(r.outputs{2}, uint8([0 5 0]));
            tc.verifyEqual(r.outputs{3}, uint8([6 0 3]));
        end

        function rerunIsIdentical(tc)
            % Reset semantics: a second run from the same vectors gives the same trace.
            args = {'devkit_MPC5744P_coder.CanReceive', struct('Id', '512'), {}};
            v = ["1,can0,rx,200:01"; "3,can0,rx,200:02"];
            r1 = run_block_harness(args{:}, 'Steps', 5, 'Vectors', v);
            r2 = run_block_harness(args{:}, 'Steps', 5, 'Vectors', v);
            tc.verifyEqual(r2.trace, r1.trace);
            tc.verifyEqual(r2.outputs, r1.outputs);
        end

        function interpretedExecutionIsRefused(tc)
            obj = devkit_MPC5744P_coder.AdcRead();
            tc.verifyError(@() obj(), 'devkit:coder:interpretedNotSupported');
        end

        function badParametersAreRejected(tc)
            tc.verifyError(@() run_block_harness('devkit_MPC5744P_coder.DigitalOutput', struct('Pad', 'PK3'), ...
                {false}, 'Steps', 1), ?MException);
            tc.verifyError(@() devkit_MPC5744P_coder.DriverBlock.padIndex('PA16'), 'devkit:param:badPad');
            tc.verifyError(@() devkit_MPC5744P_coder.DriverBlock.checkRange('Channel', 16, 0, 15), 'devkit:param:outOfRange');
        end
    end
end
