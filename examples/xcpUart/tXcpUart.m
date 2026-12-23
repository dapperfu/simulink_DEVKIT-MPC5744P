classdef tXcpUart < matlab.unittest.TestCase
    % tXcpUart Simulation and structure harness for xcpUart (TEST_PLAN.md).
    % Purpose: Check the xcpUart logic and wiring without hardware.
    % Reference: plans/20261223_181220_xcpuart-example-virtual-serial.md

    properties (Constant)
        MODEL = 'xcpUart'
        HARNESS = 'tXcpUartHarness'
        TS = 0.05    % xcpUart_init TsApp
    end

    methods (TestClassSetup)
        function buildModel(tc)
            addpath(fileparts(mfilename('fullpath')));
            folder = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            buildXcpUart(folder);
            load_system(fullfile(folder, [tc.MODEL '.slx']));
            tc.addTeardown(@() close_system(tc.MODEL, 0));
        end
    end

    methods (TestMethodSetup)
        function resetParameters(~)
            xcpUart_init();
        end
    end

    methods (Test)
        function sineDefault(tc)
            % XU-TC-01: 1 Hz, amplitude 1; the t = 0 sample is one step in.
            y = tc.runAlgorithm('Sine/SineAlgorithm', 2);
            t = y{1}.Time(:);
            tc.verifyEqual(double(y{1}.Data(:)), sin(2 * pi * (t + tc.TS)), 'AbsTol', 1e-4);
        end

        function counterWraps(tc)
            % XU-TC-02: +1 every second, wraps 255 to 0.
            y = tc.runAlgorithm('Counter/CounterAlgorithm', 300);
            v = double(y{1}.Data(:));
            t = y{1}.Time(:);
            k = [true; diff(v) ~= 0];
            tc.verifyEqual(diff(t(k)), ones(nnz(k) - 1, 1), 'AbsTol', 1e-9);
            tc.verifyEqual(mod(diff(v(k)), 256), ones(nnz(k) - 1, 1));
            tc.verifyTrue(any(diff(v) == -255), 'counter did not wrap');
        end

        function xcpServer(tc)
            % XU-TC-03: UART only, LINFlexD_1 at 115200 8N1, 1 ms.
            x = [tc.MODEL '/XcpUart'];
            tc.verifyEqual(get_param(x, 'instance'), 'LINFlexD_1');
            tc.verifyEqual(get_param(x, 'station_id'), 'xcpUart');
            tc.verifyEqual(get_param(x, 'sample_time'), 'TsBase');
            u = [tc.MODEL '/UartConfig'];
            tc.verifyEqual(get_param(u, 'baud'), '115200 bit/s');
            tc.verifyEqual(get_param(u, 'parity'), 'None');
            tc.verifyEqual(get_param(u, 'stop_bits'), '1 stop bit');
            can = find_system(tc.MODEL, 'LookUnderMasks', 'all', 'Regexp', 'on', ...
                'ReferenceBlock', 'FlexCAN|CAN$');
            tc.verifyEmpty(can, 'xcpUart must not use CAN');
        end

        function ledWiring(tc)
            % XU-TC-04: each channel reads its calibration directly.
            for c = {'Red', 'Green', 'Blue'}
                s = [tc.MODEL '/Leds/' c{1}];
                tc.verifyEqual(get_param([s 'On'], 'Value'), [lower(c{1}) 'LedOn']);
                tc.verifyEqual(get_param([s 'Led'], 'color'), c{1});
                src = get_param([s 'Led'], 'PortConnectivity');
                tc.verifyEqual(get_param(src(1).SrcBlock, 'Name'), [c{1} 'On']);
            end
        end

        function calibrationsAreExported(tc)
            % XU-TC-05: every calibration and measurement is an exported global.
            names = {'sineFreqHz', 'sineAmp', 'redLedOn', 'greenLedOn', 'blueLedOn', ...
                'sineOut', 'counter'};
            for k = 1:numel(names)
                o = evalin('base', names{k});
                tc.verifyEqual(o.CoderInfo.StorageClass, 'ExportedGlobal', names{k});
            end
        end
    end

    methods
        function y = runAlgorithm(tc, src, stopTime)
            % Copy one subsystem into a fresh harness model and simulate it.
            h = tc.HARNESS;
            if bdIsLoaded(h)
                close_system(h, 0);
            end
            new_system(h);
            closer = onCleanup(@() close_system(h, 0));
            set_param(h, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', ...
                'FixedStep', '0.001', 'StopTime', num2str(stopTime), ...
                'SaveOutput', 'on', 'SaveFormat', 'Dataset', 'OutputSaveName', 'yout');
            add_block([tc.MODEL '/' src], [h '/Dut']);
            ph = get_param([h '/Dut'], 'PortHandles');
            y = cell(1, numel(ph.Outport));
            for k = 1:numel(ph.Outport)
                name = sprintf('out%d', k);
                add_block('simulink/Sinks/Out1', [h '/' name]);
                add_line(h, sprintf('Dut/%d', k), [name '/1']);
            end
            out = sim(h);
            for k = 1:numel(ph.Outport)
                y{k} = out.yout{k}.Values;
            end
        end
    end
end
