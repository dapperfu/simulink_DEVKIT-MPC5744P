classdef tHelloWorld2 < matlab.unittest.TestCase
    % tHelloWorld2 Simulation harness for HelloWorld2_coder (TEST_PLAN.md).
    % Purpose: Check the HelloWorld2 logic without hardware. Each atomic
    %   algorithm subsystem is copied into a scratch harness model and driven
    %   with known inputs; the heartbeat is checked on the whole model.
    % Reference: plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md

    properties (Constant)
        MODEL = 'HelloWorld2_coder'
        HARNESS = 'tHelloWorld2Harness'
        TS = 0.1     % HelloWorld2_init Ts
    end

    methods (TestClassSetup)
        function buildModel(tc)
            here = fileparts(mfilename('fullpath'));
            addpath(here);
            % Simulation needs no vcan0 or TCP port for the XCP servers.
            old = getenv('DK_XCP_HOST_LINK');
            setenv('DK_XCP_HOST_LINK', 'off');
            tc.addTeardown(@() setenv('DK_XCP_HOST_LINK', old));
            folder = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            buildHelloWorld2Coder(folder);
            load_system(fullfile(folder, [tc.MODEL '.slx']));
            tc.addTeardown(@() close_system(tc.MODEL, 0));
        end
    end

    methods (TestMethodSetup)
        function resetParameters(~)
            HelloWorld2_init();
        end
    end

    methods (Test)
        function fastFilterStep(tc)
            % HW2-TC-01: the t = 0 sample is the first step, so y(t) = 1 - exp(-(t + Ts)/tau).
            y = tc.runSw1(ones(1, round(2 / tc.TS) + 1), 2);
            tc.verifyEqual(tc.at(y{2}, 1), 1 - exp(-(1 + tc.TS)), 'AbsTol', 1e-4);
            tc.verifyEqual(tc.at(y{2}, 1 - tc.TS), 1 - exp(-1), 'AbsTol', 1e-4);
        end

        function slowFilterStep(tc)
            % HW2-TC-02
            y = tc.runSw1(ones(1, round(10 / tc.TS) + 1), 10);
            tc.verifyEqual(tc.at(y{3}, 10 - tc.TS), 1 - exp(-1), 'AbsTol', 1e-4);
        end

        function filterRelease(tc)
            % HW2-TC-03: after release the output decays by e^-1 in 1 s.
            u = [ones(1, round(5 / tc.TS)) zeros(1, round(2 / tc.TS) + 1)];
            y = tc.runSw1(u, 7);
            tc.verifyEqual(tc.at(y{2}, 6 - tc.TS) / tc.at(y{2}, 5 - tc.TS), exp(-1), 'AbsTol', 1e-4);
        end

        function tunableTau(tc)
            % HW2-TC-04
            p = evalin('base', 'tauFast');
            p.Value = 2;
            assignin('base', 'tauFast', p);
            y = tc.runSw1(ones(1, round(4 / tc.TS) + 1), 4);
            tc.verifyEqual(tc.at(y{2}, 2 - tc.TS), 1 - exp(-1), 'AbsTol', 1e-4);
        end

        function squareWave(tc)
            % HW2-TC-05
            y = tc.runAlgorithm('SquareWave/SquareAlgorithm', {}, 3);
            v = double(y{1}.Data(:));
            t = y{1}.Time(:);
            edges = t(find(diff(v) ~= 0) + 1);
            tc.verifyEqual(diff(edges), 0.5 * ones(numel(edges) - 1, 1), 'AbsTol', 1e-9);
            tc.verifyEqual(mean(v(t < 3 - 1e-9)), 0.5, 'AbsTol', 1e-9);
        end

        function heartbeatWraps(tc)
            % HW2-TC-06: whole model, logged test point.
            ph = get_param([tc.MODEL '/Heartbeat/ToU8'], 'PortHandles');
            set_param(ph.Outport(1), 'DataLogging', 'on');
            out = sim(tc.MODEL, 'StopTime', num2str(260 * tc.TS), 'SignalLogging', 'on', ...
                'SignalLoggingName', 'logsout');
            hb = out.logsout.get('heartbeat').Values;
            v = double(hb.Data(:));
            tc.verifyEqual(diff(hb.Time(:)), tc.TS * ones(numel(v) - 1, 1), 'AbsTol', 1e-9);
            tc.verifyEqual(mod(diff(v), 256), ones(numel(v) - 1, 1));
            tc.verifyTrue(any(v == 255) && any(diff(v) == -255), 'heartbeat did not wrap');
        end

        function greenFrequencyMap(tc)
            % HW2-TC-07
            pots = [0 2048 4095];
            want = [0.5 0.5 + 9.5 * 2048 / 4095 10];
            for k = 1:3
                y = tc.runGreen(pots(k), 2 * tc.TS);
                tc.verifyEqual(double(y{1}.Data(end)), want(k), 'AbsTol', 0.01);
            end
        end

        function greenBlink(tc)
            % HW2-TC-08: half-period 1/(2f); first interval skipped (rate start-up).
            cases = [0 1.0; 4095 0.05];
            for k = 1:2
                y = tc.runGreen(cases(k, 1), 6);
                v = double(y{2}.Data(:));
                t = y{2}.Time(:);
                edges = t(find(diff(v) ~= 0) + 1);
                tc.verifyEqual(diff(edges(2:end)), cases(k, 2) * ones(numel(edges) - 2, 1), ...
                    'AbsTol', 0.0025);
            end
        end

        function greenLimitsTunable(tc)
            % HW2-TC-09
            p = evalin('base', 'greenFreqHighHz');
            p.Value = 4;
            assignin('base', 'greenFreqHighHz', p);
            y = tc.runGreen(4095, 2 * tc.TS);
            tc.verifyEqual(double(y{1}.Data(end)), 4, 'AbsTol', 1e-4);
        end

        function blueCommand(tc)
            % HW2-TC-10 and HW2-TC-11
            byte0 = uint8([1 1 1 1 254 254 0 0 1]);
            fresh = logical([1 0 0 0 1 0 1 0 0]);
            y = tc.runBlue(byte0, fresh);
            tc.verifyEqual(logical(y{1}.Data(:))', logical([1 1 1 1 0 0 0 0 0]));
            y = tc.runBlue(uint8([1 1 1]), false(1, 3));
            tc.verifyFalse(any(y{1}.Data(:)));
        end

        function canSinglePacking(tc)
            % HW2-TC-12
            ds = tc.inputs({single(0.632)}, {'single'}, {'1'}, tc.TS);
            y = tc.runAlgorithm('Sw1Filters/PackFast', ds, 0, {'single'}, {'1'}, tc.TS);
            tc.verifyEqual(reshape(y{1}.Data(:, :, 1), 1, []), ...
                uint8(hex2dec({'3F', '21', 'CA', 'C1', '00', '00', '00', '00'}))');
        end
    end

    methods (Test)
        function xcpServersShareCan(tc)
            % HW2-TC-13: XCP on CAN shares FlexCAN0 with the app frames (XCP-012-2).
            report = devkit_MPC5744P_coder.resources.check(tc.MODEL);
            tc.verifyTrue(any(strcmp({report.claims.resource}, 'xcp:can')));
            tc.verifyTrue(any(strcmp({report.claims.resource}, 'xcp:uart')));
            can = [tc.MODEL '/XcpCan'];
            tc.verifyEqual(get_param(can, 'module'), 'FlexCAN_0');
            tc.verifyEqual(str2double(get_param(can, 'cro_id')), hex2dec('7E0'));
            tc.verifyEqual(str2double(get_param(can, 'dto_id')), hex2dec('7E1'));
            uart = [tc.MODEL '/XcpUart'];
            tc.verifyEqual(get_param(uart, 'instance'), 'LINFlexD_1');
            cfg = find_system(tc.MODEL, 'SearchDepth', 1, 'Tag', 'DK-0102');
            tc.verifyNumElements(cfg, 1);
            tc.verifyEqual(get_param(cfg{1}, 'baud'), '115200 bit/s');
        end
    end

    methods (Access = private)
        function y = runSw1(tc, u, stopTime)
            ds = tc.inputs({uint8(u(:))}, {'uint8'}, {'1'}, tc.TS);
            y = tc.runAlgorithm('Sw1Filters/Sw1Algorithm', ds, stopTime, {'uint8'}, {'1'}, tc.TS);
        end

        function y = runGreen(tc, pot, stopTime)
            n = round(stopTime / tc.TS) + 1;
            ds = tc.inputs({uint16(pot * ones(n, 1))}, {'uint16'}, {'1'}, tc.TS);
            y = tc.runAlgorithm('GreenLed/GreenAlgorithm', ds, stopTime, {'uint16'}, {'1'}, tc.TS);
        end

        function y = runBlue(tc, byte0, fresh)
            n = numel(byte0);
            data = zeros(n, 8, 'uint8');
            data(:, 1) = byte0(:);
            ds = tc.inputs({data, fresh(:)}, {'uint8', 'boolean'}, {'8', '1'}, tc.TS);
            y = tc.runAlgorithm('BlueLed/BlueAlgorithm', ds, (n - 1) * tc.TS, ...
                {'uint8', 'boolean'}, {'8', '1'}, tc.TS);
        end

        function ds = inputs(~, values, ~, ~, ts)
            ds = Simulink.SimulationData.Dataset;
            for k = 1:numel(values)
                v = values{k};
                t = (0:size(v, 1) - 1)' * ts;
                ds = ds.addElement(timeseries(v, t), sprintf('in%d', k));
            end
        end

        function y = runAlgorithm(tc, src, ds, stopTime, types, dims, ts)
            % Copy one subsystem of the model into a fresh harness and simulate it.
            arguments
                tc
                src
                ds
                stopTime
                types = {}
                dims = {}
                ts = tHelloWorld2.TS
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
                add_block('simulink/Sources/In1', [h '/' name], 'OutDataTypeStr', types{k}, ...
                    'PortDimensions', dims{k}, 'SampleTime', num2str(ts));
                add_line(h, [name '/1'], sprintf('Dut/%d', k));
            end
            for k = 1:numel(ph.Outport)
                name = sprintf('out%d', k);
                add_block('simulink/Sinks/Out1', [h '/' name]);
                add_line(h, sprintf('Dut/%d', k), [name '/1']);
            end
            in = Simulink.SimulationInput(h);
            if ~isempty(ph.Inport)
                in = in.setExternalInput(ds);
            end
            out = sim(in);
            y = cell(1, numel(ph.Outport));
            for k = 1:numel(ph.Outport)
                y{k} = out.yout{k}.Values;
            end
        end
    end

    methods (Static, Access = private)
        function v = at(ts, t)
            k = find(abs(ts.Time - t) < 1e-9, 1);
            v = double(ts.Data(k));
        end
    end
end
