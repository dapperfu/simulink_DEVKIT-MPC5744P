classdef tXcpTest < matlab.unittest.TestCase
    % tXcpTest Simulation harness for XCPTest (TEST_PLAN.md).
    % Purpose: Check the XCPTest logic and wiring without hardware. Each atomic
    %   algorithm subsystem is copied into a scratch harness model and run;
    %   block settings are read from the generated model.
    % Reference: plans/20261223_011024_xcptest-example-tunable-flexpwm.md

    properties (Constant)
        MODEL = 'XCPTest'
        HARNESS = 'tXcpTestHarness'
        TS = 0.05    % XCPTest_init TsApp
    end

    methods (TestClassSetup)
        function buildModel(tc)
            here = fileparts(mfilename('fullpath'));
            addpath(here);
            folder = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            buildXcpTest(folder);
            load_system(fullfile(folder, [tc.MODEL '.slx']));
            tc.addTeardown(@() close_system(tc.MODEL, 0));
        end
    end

    methods (TestMethodSetup)
        function resetParameters(~)
            XCPTest_init();
        end
    end

    methods (Test)
        function sineDefault(tc)
            % XT-TC-01: the t = 0 sample is already one phase step in.
            y = tc.runSine(2);
            t = y{1}.Time(:);
            tc.verifyEqual(double(y{1}.Data(:)), sin(2 * pi * (t + tc.TS)), 'AbsTol', 1e-4);
        end

        function sineAmplitude(tc)
            % XT-TC-02
            tc.setParam('sineAmp', 3);
            y = tc.runSine(2);
            tc.verifyEqual(max(double(y{1}.Data)), 3, 'AbsTol', 1e-3);
        end

        function sineFrequency(tc)
            % XT-TC-03: rising zero crossings 0.5 s apart at 2 Hz.
            tc.setParam('sineFreqHz', 2);
            y = tc.runSine(3);
            v = double(y{1}.Data(:));
            t = y{1}.Time(:);
            k = find(v(1:end - 1) < 0 & v(2:end) >= 0);
            tc.verifyEqual(diff(t(k)), 0.5 * ones(numel(k) - 1, 1), 'AbsTol', 1e-9);
        end

        function phaseWraps(tc)
            % XT-TC-04: over three periods the wrapped phase still gives the
            % unwrapped sine, so the wrap neither skips nor repeats a step.
            y = tc.runSine(3);
            t = y{1}.Time(:);
            tc.verifyEqual(double(y{1}.Data(:)), sin(2 * pi * (t + tc.TS)), 'AbsTol', 1e-4);
            tc.verifyGreaterThan(t(end), 2);
        end

        function heartbeatWraps(tc)
            % XT-TC-05
            y = tc.runAlgorithm('Heartbeat/HeartbeatAlgorithm', 300);
            v = double(y{1}.Data(:));
            t = y{1}.Time(:);
            k = [true; diff(v) ~= 0];
            tc.verifyEqual(diff(t(k)), ones(nnz(k) - 1, 1), 'AbsTol', 1e-9);
            tc.verifyEqual(mod(diff(v(k)), 256), ones(nnz(k) - 1, 1));
            tc.verifyTrue(any(v == 255) && any(diff(v) == -255), 'heartbeat did not wrap');
        end

        function pwmLimits(tc)
            % XT-TC-06
            duty = single([-0.5 0.3 1.5]);
            freq = uint32([5000 50000 200000]);
            vals = cell(1, 6);
            types = cell(1, 6);
            for k = 1:3
                vals{2 * k - 1} = duty(k);
                vals{2 * k} = freq(k);
                types{2 * k - 1} = 'single';
                types{2 * k} = 'uint32';
            end
            y = tc.runAlgorithm('Pwm/PwmLimits', tc.TS, vals, types);
            got = cellfun(@(s) double(s.Data(end)), y);
            tc.verifyEqual(got, [0 10000 0.3 50000 1 100000], 'AbsTol', 1e-6);
        end

        function pwmWiring(tc)
            % XT-TC-07
            want = {
                'Pwm0Out', 'FlexPWM_0', 'Submodule 0', 'A', 11, 'pwm0FreqHz'
                'Pwm1Out', 'FlexPWM_0', 'Submodule 3', 'B', 3,  'pwm1FreqHz'
                'Pwm2Out', 'FlexPWM_1', 'Submodule 2', 'A', 4,  'pwm2FreqHz'
                };
            for k = 1:3
                b = [tc.MODEL '/Pwm/' want{k, 1}];
                tc.verifyEqual(get_param(b, 'module'), want{k, 2});
                tc.verifyEqual(get_param(b, 'submodule'), want{k, 3});
                tc.verifyEqual(get_param(b, 'channel'), want{k, 4});
                tc.verifyEqual(str2double(get_param(b, 'pad')), want{k, 5});
                p = evalin('base', want{k, 6});
                tc.verifyEqual(str2double(get_param(b, 'frequency_hz')), double(p.Value));
            end
        end

        function xcpServers(tc)
            % XT-TC-08
            can = [tc.MODEL '/XcpCan'];
            tc.verifyEqual(get_param(can, 'module'), 'FlexCAN_0');
            cfg = [tc.MODEL '/FlexCanConfig'];
            tc.verifyEqual(get_param(cfg, 'module'), 'FlexCAN_0 (PB0 TX, PB1 RX)');
            tc.verifyEqual(get_param(cfg, 'bitrate'), '500 kbit/s');
            tc.verifyEqual(str2double(get_param(can, 'cro_id')), hex2dec('7E0'));
            tc.verifyEqual(str2double(get_param(can, 'dto_id')), hex2dec('7E1'));
            uart = [tc.MODEL '/XcpUart'];
            tc.verifyEqual(get_param(uart, 'instance'), 'LINFlexD_1');
            tc.verifyEqual(get_param([tc.MODEL '/UartConfig'], 'baud'), '115200 bit/s');
        end

        function ledWiring(tc)
            % XT-TC-09
            colors = {'Red', 'Green', 'Blue'};
            for k = 1:3
                c = colors{k};
                tc.verifyEqual(get_param([tc.MODEL '/Leds/' c 'On'], 'Value'), [lower(c) 'LedOn']);
                tc.verifyEqual(get_param([tc.MODEL '/Leds/' c 'Led'], 'color'), c);
            end
        end

        function greenBlink(tc)
            % XT-TC-10: enabled gives a 1 Hz, 50 % square wave; disabled stays off.
            y = tc.runAlgorithm('Leds/GreenBlink', 3, {true}, {'boolean'});
            v = double(y{1}.Data(:));
            t = y{1}.Time(:);
            edges = t(find(diff(v) ~= 0) + 1);
            tc.verifyEqual(diff(edges), 0.5 * ones(numel(edges) - 1, 1), 'AbsTol', 1e-9);
            tc.verifyEqual(mean(v(t < 3 - 1e-9)), 0.5, 'AbsTol', 1e-9);
            y = tc.runAlgorithm('Leds/GreenBlink', 3, {false}, {'boolean'});
            tc.verifyFalse(any(y{1}.Data(:)));
        end
    end

    methods (Access = private)
        function setParam(~, name, value)
            p = evalin('base', name);
            p.Value = value;
            assignin('base', name, p);
        end

        function y = runSine(tc, stopTime)
            y = tc.runAlgorithm('Sine/SineAlgorithm', stopTime);
        end

        function y = runAlgorithm(tc, src, stopTime, values, types)
            % Copy one subsystem of the model into a fresh harness and simulate
            % it; inputs, when given, are constants of the given types.
            arguments
                tc
                src
                stopTime
                values = {}
                types = {}
            end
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
            for k = 1:numel(ph.Inport)
                name = sprintf('in%d', k);
                add_block('simulink/Sources/Constant', [h '/' name], ...
                    'Value', mat2str(values{k}), 'OutDataTypeStr', types{k}, ...
                    'SampleTime', num2str(tc.TS));
                add_line(h, [name '/1'], sprintf('Dut/%d', k));
            end
            for k = 1:numel(ph.Outport)
                name = sprintf('out%d', k);
                add_block('simulink/Sinks/Out1', [h '/' name]);
                add_line(h, sprintf('Dut/%d', k), [name '/1']);
            end
            out = sim(h);
            y = cell(1, numel(ph.Outport));
            for k = 1:numel(ph.Outport)
                y{k} = out.yout{k}.Values;
            end
        end
    end
end
