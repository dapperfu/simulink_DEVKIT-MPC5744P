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
            r = run_block_harness('devkit_MPC5744P_coder.DigitalOutput', struct('pad', '43', 'init_level', '1'), ...
                {logical([0 1 1 0])}, 'Steps', 4);
            tc.verifySubstring(r.trace, 'w:gpio.43.init,');
            tc.verifyEqual(regexp(r.trace, 'w:gpio\.43,(\d)', 'tokens'), {{'0'}, {'1'}, {'1'}, {'0'}});
            tc.verifyEqual(r.outputs{1}, uint8([0 0 0 0]));
        end

        function digitalInputHoldsStimulusLevel(tc)
            r = run_block_harness('devkit_MPC5744P_coder.DigitalInput', struct('pad', '20', 'pull', '1'), {}, ...
                'Steps', 4, 'Vectors', "2,gpio.20,1");
            tc.verifyEqual(r.outputs{1}, logical([0 0 1 1]));
            tc.verifyEqual(r.outputs{2}, uint8([0 0 0 0]));
        end

        function ledIsActiveLow(tc)
            r = run_block_harness('devkit_MPC5744P_coder.RgbLed', struct('color', '1'), {logical([1 0])}, 'Steps', 2);
            tc.verifyEqual(regexp(r.trace, 'w:gpio\.44,(\d)', 'tokens'), {{'0'}, {'1'}});
        end

        function switchFollowsBoardAlias(tc)
            r = run_block_harness('devkit_MPC5744P_coder.UserSwitch', struct('sw', '1'), {}, ...
                'Steps', 3, 'Vectors', "1,gpio.93,1");
            tc.verifyEqual(r.outputs{1}, logical([0 1 1]));
        end

        function adcReadsStimulus(tc)
            r = run_block_harness('devkit_MPC5744P_coder.AdcRead', struct('module', '1', 'channel', '3'), {}, ...
                'Steps', 3, 'Vectors', ["0,adc.1.3,0"; "1,adc.1.3,4095"; "2,adc.1.3,100"]);
            tc.verifyEqual(r.outputs{1}, uint16([0 4095 100]));
        end

        function potentiometerUsesAlias(tc)
            r = run_block_harness('devkit_MPC5744P_coder.Potentiometer', struct(), {}, ...
                'Steps', 2, 'Vectors', "0,adc.1.6,2048");   % RV1 on ADC_1 AN6 (dk_board.h)
            tc.verifyEqual(r.outputs{1}, uint16([2048 2048]));
        end

        function pitAdvancesOnePeriodPerStep(tc)
            r = run_block_harness('devkit_MPC5744P_coder.PitCounter', struct('channel', '1', 'period_ticks', '1000'), {}, 'Steps', 3);
            tc.verifyEqual(r.outputs{1}, uint32([0 1000 2000]));
        end

        function stmCounts(tc)
            r = run_block_harness('devkit_MPC5744P_coder.StmCounter', struct(), {}, 'Steps', 3);
            tc.verifyEqual(r.outputs{1}, uint32([0 1 2]));
        end

        function canTransmitWritesFrames(tc)
            d = uint8(repmat((1:8)', 1, 2));
            r = run_block_harness('devkit_MPC5744P_coder.CanTransmit', struct('id', '291', 'dlc', '3'), {d}, 'Steps', 2);
            tc.verifySubstring(r.trace, 'w:can.0.tx,123:0:010203');
            tc.verifyEqual(r.outputs{1}, uint8([0 0]));
        end

        function canReceiveFiltersAndFaults(tc)
            r = run_block_harness('devkit_MPC5744P_coder.CanReceive', struct('id', '512', 'id_mask', '2046'), {}, 'Steps', 4, ...
                'Vectors', ["1,can.0.rx,201:AABB"; "2,can.0.rx,300:DD"; "3,fault.can.0.rx,6"]);
            tc.verifyEqual(r.outputs{1}(1:2, 2)', uint8([170 187]));
            tc.verifyEqual(r.outputs{3}, logical([0 1 0 0]));
            tc.verifyEqual(r.outputs{4}, uint8([0 0 0 6]));
        end

        function uartTransmitSendsBytes(tc)
            b = zeros(8, 2, 'uint8');
            b(1:3, :) = 72;
            r = run_block_harness('devkit_MPC5744P_coder.UartTransmit', struct(), {b, uint8([3 0])}, 'Steps', 2);
            tc.verifySubstring(r.trace, 'w:uart.1.tx,484848');   % LINFlexD_1, the only UART (HW-07-1)
            tc.verifyEqual(r.outputs{1}, uint8([3 0]));
        end

        function uartReceiveCountsAndOverflows(tc)
            % HW-07-2: bytes beyond the 8 a step reads wait in the receive ring for the next step.
            r = run_block_harness('devkit_MPC5744P_coder.UartReceive', struct('instance', '1'), {}, 'Steps', 4, ...
                'Vectors', ["1,uart.1.rx,48656C6C6F"; "2,uart.1.rx,000102030405060708"]);
            tc.verifyEqual(r.outputs{1}(1:5, 2)', uint8('Hello'));
            tc.verifyEqual(r.outputs{2}, uint8([0 5 8 1]));
            tc.verifyEqual(r.outputs{3}, uint8([0 0 0 0]));
            tc.verifyEqual(r.outputs{1}(1, 4), uint8(8));
        end

        function uartReceiveRingOverflows(tc)
            % HW-07-2: 5 x 64 bytes against 8 read per step fill the 256-byte ring at step 6 (records arrive one step late),
            % which reports DK_E_OVERFLOW (5) once and still returns 8 bytes.
            blk = string(sprintf('%02X', 0:63));
            v = compose("%d,uart.1.rx,", (1:5)') + blk;
            r = run_block_harness('devkit_MPC5744P_coder.UartReceive', struct('instance', '1'), {}, 'Steps', 7, ...
                'Vectors', v);
            tc.verifyEqual(r.outputs{3}, uint8([0 0 0 0 0 5 0]));
            tc.verifyEqual(r.outputs{2}, uint8([0 8 8 8 8 8 8]));
        end

        function rerunIsIdentical(tc)
            % Reset semantics: releaseImpl resets the host model, so a second run matches the first.
            args = {'devkit_MPC5744P_coder.StmCounter', struct(), {}};
            r1 = run_block_harness(args{:}, 'Steps', 3);
            r2 = run_block_harness(args{:}, 'Steps', 3);
            tc.verifyEqual(r2.outputs, r1.outputs);
        end

        function plannedBlockReportsDeviceStatus(tc)
            % Planned blocks are interface only: the shared C answers DK_E_DEVICE.
            r = run_block_harness('devkit_MPC5744P_coder.FlashEccStatus', struct(), {}, 'Steps', 2);
            tc.verifyEqual(r.outputs{3}, uint8([7 7]));
        end

        function externalInterruptCountsRisingEdges(tc)
            r = run_block_harness('devkit_MPC5744P_coder.ExternalInterrupt', struct('eirq', '2', 'edge', '1', 'pull', '0'), {}, ...   % REQ2, pad PA2
                'Steps', 5, 'Vectors', ["1,eirq.2,1"; "2,eirq.2,0"; "3,eirq.2,1"]);
            tc.verifyEqual(r.outputs{1}, uint32([0 1 1 2 2]));
            tc.verifyEqual(r.outputs{2}, uint8([0 0 0 0 0]));
        end

        function temperatureFollowsStimulus(tc)
            r = run_block_harness('devkit_MPC5744P_coder.TemperatureSensor', struct(), {}, ...
                'Steps', 3, 'Vectors', ["0,tsens.0,25.5"; "2,tsens.0,-40"]);
            tc.verifyEqual(r.outputs{1}, single([25.5 25.5 -40]));
        end

        function watchdogTracesKicks(tc)
            r = run_block_harness('devkit_MPC5744P_coder.Watchdog', struct('timeout_ms', '50'), {logical([1 0 1])}, 'Steps', 3);
            tc.verifySubstring(r.trace, 'w:swt.0.init');
            tc.verifyNumElements(strfind(r.trace, 'w:swt.0,1'), 2);
            tc.verifyEqual(r.outputs{1}, uint8([0 0 0]));
        end

        function adcInjectedConvertsOnTrigger(tc)
            % Only triggered steps convert; others hold the last value with fresh = 0.
            r = run_block_harness('devkit_MPC5744P_coder.AdcInjected', struct('module', '0', 'channel', '3'), {logical([1 0 1])}, ...
                'Steps', 3, 'Vectors', ["0,adc.0.3.inj,100"; "1,adc.0.3.inj,200"]);
            tc.verifyEqual(r.outputs{2}, logical([1 0 1]));
            tc.verifyEqual(r.outputs{3}, uint8([0 0 0]));
            tc.verifyEqual(r.outputs{1}(1:2), uint16([100 100]));
        end

        function flexpwmTracesDuty(tc)
            r = run_block_harness('devkit_MPC5744P_coder.FlexpwmOutput', struct('module', '0', 'submodule', '1'), {single([0.25 0.5])}, 'Steps', 2);
            tc.verifySubstring(r.trace, 'w:pwm.0.1.init');
            tc.verifySubstring(r.trace, 'w:pwm.0.1,');
            tc.verifyEqual(r.outputs{1}, uint8([0 0]));
        end

        function etimerHoldsPeriodWithoutCapture(tc)
            % A 0 period record means no new capture: hold the last period with fresh = 0.
            r = run_block_harness('devkit_MPC5744P_coder.EtimerCapture', struct('module', '0', 'channel', '2'), {}, ...
                'Steps', 3, 'Vectors', ["0,etimer.0.2,500"; "1,etimer.0.2,0"; "2,etimer.0.2,750"]);
            tc.verifyEqual(double(r.outputs{1}), [500 500 750]);
            tc.verifyEqual(r.outputs{2}, logical([1 0 1]));
        end

        function canStatusNeedsStartedModule(tc)
            % CAN status only reads a module that a CAN transmit or receive block started.
            r = run_block_harness('devkit_MPC5744P_coder.CanStatus', struct('module', '0'), {}, 'Steps', 2, 'Vectors', "0,can.0.err,96:3");
            tc.verifyEqual(r.outputs{4}, uint8([7 7]));
        end

        function canStatusDecodesErrorCounters(tc)
            % Mirrors test_hal_host.c: no record reads 0:0, 96:12 decodes, and
            % TEC >= 256 saturates at 255 and sets bus-off.
            r = run_block_harness('devkit_MPC5744P_coder.CanStatus', struct('module', '0'), {}, 'Steps', 3, ...
                'Vectors', ["1,can.0.err,96:12"; "2,can.0.err,300:4"], ...
                'With', {'devkit_MPC5744P_coder.CanReceive', struct('module', '0')});
            tc.verifyEqual(r.outputs{1}, uint8([0 96 255]));
            tc.verifyEqual(r.outputs{2}, uint8([0 12 4]));
            tc.verifyEqual(r.outputs{3}, logical([0 0 1]));
            tc.verifyEqual(r.outputs{4}, uint8([0 0 0]));
        end

        function linSubscribeTimesOutThenReceives(tc)
            % Mirrors test_hal_host.c: no response record is a timeout, then lin.0.17 delivers 1..8.
            r = run_block_harness('devkit_MPC5744P_coder.LinMaster', struct('frame_id', '17'), {zeros(8, 2, 'uint8')}, ...
                'Steps', 2, 'Vectors', "1,lin.0.17,0102030405060708");
            tc.verifyEqual(r.outputs{2}, uint8([3 0]));
            tc.verifyEqual(r.outputs{1}(:, 2), uint8(1:8)');
        end

        function linPublishTracesFrame(tc)
            r = run_block_harness('devkit_MPC5744P_coder.LinMaster', struct('frame_id', '5', 'publish', '1'), ...
                {uint8([160 1 2 3 4 5 6 7])'}, 'Steps', 1);
            tc.verifySubstring(r.trace, 'w:lin.0.5,A001020304050607');
            tc.verifyEqual(r.outputs{2}, uint8(0));
        end

        function spiTransferPadsMissingBytes(tc)
            % Mirrors test_hal_host.c: one response byte A5, missing bytes read FF, bytes past len are 0.
            r = run_block_harness('devkit_MPC5744P_coder.SpiTransfer', struct('module', '2', 'cs', '1'), ...
                {repmat(uint8([159 0 0 0 0 0 0 0])', 1, 2), uint8([3 3])}, 'Steps', 2, 'Vectors', "0,spi.2.1,A5");
            tc.verifyEqual(r.outputs{1}(1:4, 1), uint8([165 255 255 0])');
            tc.verifyEqual(r.outputs{2}, uint8([0 0]));
            tc.verifySubstring(r.trace, 'w:spi.2.1,9F0000');
        end

        function sentReadsOneShotFrameAndFault(tc)
            % Mirrors test_hal_host.c: no frame, then 1A2B3C fresh, held, then an injected CRC fault.
            r = run_block_harness('devkit_MPC5744P_coder.SentReceive', struct('module', '0', 'channel', '1'), {}, 'Steps', 4, ...
                'Vectors', ["1,sent.0.1,1A2B3C"; "3,fault.sent.0.1,3"]);
            tc.verifyEqual(r.outputs{1}(:, 2)', uint8([1 10 2 11 3 12]));
            tc.verifyEqual(r.outputs{2}, logical([0 1 0 0]));
            tc.verifyEqual(r.outputs{3}, uint8([0 0 0 3]));
            tc.verifyEqual(r.outputs{1}(6, 3:4), uint8([12 12]));
        end

        function resetCauseLatchedAtInit(tc)
            r = run_block_harness('devkit_MPC5744P_coder.ResetCause', struct(), {}, 'Steps', 2, 'Vectors', "0,rgm.0,00000010");
            tc.verifyEqual(r.outputs{1}, uint32([16 16]));
        end

        function interpretedExecutionIsRefused(tc)
            obj = devkit_MPC5744P_coder.AdcRead();
            tc.verifyError(@() obj(), 'devkit_MPC5744P:coder:interpretedNotSupported');
        end

        function badParametersAreRejected(tc)
            tc.verifyError(@() devkit_MPC5744P_coder.DriverBlock.checkRange('channel', 16, 0, 15), 'devkit_MPC5744P:param:outOfRange');
            tc.verifyError(@() run_block_harness('devkit_MPC5744P_coder.DigitalOutput', struct('pad', '144'), ...
                {false}, 'Steps', 1), ?MException);
        end
    end
end
