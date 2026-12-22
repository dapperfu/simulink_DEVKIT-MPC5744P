classdef ResourceBindingTest < matlab.unittest.TestCase
    % Purpose: Check model-wide resource conflicts, the resource report, library
    %   binding rules, rebinding and target-local setup behavior.
    % Reference: Req: DP-002, DP-002-1, DP-009, DP-009-1, HW-02-1, LIB-003, LIB-003-2, DP-012-1, PIL-006-2, VT-02, PK-04, plans/20261222_125823_path-b-system-object-target.md

    properties
        Model
    end

    methods (TestClassSetup)
        function addPaths(tc)
            root = fileparts(fileparts(mfilename('fullpath')));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(root));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(fullfile(root, 'tools')));
            tc.applyFixture(matlab.unittest.fixtures.WorkingFolderFixture);
        end
    end

    methods (TestMethodSetup)
        function newModel(tc)
            tc.Model = 'dk_res';
            if bdIsLoaded(tc.Model)
                close_system(tc.Model, 0);
            end
            new_system(tc.Model);
            load_system('devkit_MPC5744P_coder');
            tc.addTeardown(@() close_system(tc.Model, 0));
        end
    end

    methods
        function add(tc, libBlock, name, varargin)
            add_block(['devkit_MPC5744P_coder/' libBlock], [tc.Model '/' name], varargin{:});
        end
    end

    methods (Test)
        function aliasAndPadAreOneResource(tc)
            tc.add('RGB LED', 'led', 'Channel', 'red');
            tc.add('Digital Output', 'do', 'Pad', 'PC11');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit:resource:conflict');
        end

        function potAndAdcChannelConflict(tc)
            tc.add('Potentiometer', 'pot');
            tc.add('ADC Read', 'adc', 'Module', '1', 'Channel', '0');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit:resource:conflict');
        end

        function canMailboxConflictButRxTxSameIdAllowed(tc)
            tc.add('CAN Transmit', 'tx', 'Id', '512', 'Mailbox', '8');
            tc.add('CAN Receive', 'rx', 'Id', '512', 'Mailbox', '16');
            devkit_MPC5744P_coder.resources.check(tc.Model);
            tc.add('CAN Receive', 'rx2', 'Id', '768', 'Mailbox', '8');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit:resource:conflict');
        end

        function canBitRateMustAgree(tc)
            tc.add('CAN Transmit', 'tx', 'BitRate', '500000');
            tc.add('CAN Receive', 'rx', 'BitRate', '250000');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit:resource:conflict');
        end

        function reportListsClaimsWithIds(tc)
            tc.add('RGB LED', 'led');
            tc.add('UART Transmit', 'utx');
            tc.add('UART Receive', 'urx');
            report = devkit_MPC5744P_coder.resources.check(tc.Model, fullfile(pwd, 'report.json'));
            j = jsondecode(fileread('report.json'));
            tc.verifyEqual(j.schema, 'devkit-resource-report');
            tc.verifyEqual(numel(report.claims), 5);
            tc.verifyTrue(any(strcmp({report.claims.resource}, 'pad:43')));
            tc.verifyTrue(all(startsWith({report.claims.blockId}, 'DK-')));
        end

        function mixedBindingIsRejected(tc)
            tlc = 'devkit_MPC5744P_tlc';
            if bdIsLoaded(tlc)
                close_system(tlc, 0);
            end
            new_system(tlc, 'Library');
            add_block('simulink/Ports & Subsystems/Subsystem', [tlc '/Digital Output']);
            save_system(tlc, fullfile(pwd, [tlc '.slx']));
            tc.addTeardown(@() close_system(tlc, 0));
            tc.add('Digital Output', 'b');
            add_block([tlc '/Digital Output'], [tc.Model '/a']);
            tc.verifyError(@() devkit_MPC5744P_coder.bindings(tc.Model), 'devkit:bind:mixedBinding');
        end

        function rebindKeepsMaskValues(tc)
            tc.add('CAN Receive', 'rx', 'Id', '777', 'IdMask', '1023', 'SampleTime', '0.005');
            save_system(tc.Model, fullfile(pwd, [tc.Model '.slx']));
            out = devkit_MPC5744P_coder.rebind(tc.Model, 'coder', pwd);
            tc.addTeardown(@() close_system(out, 0));
            b = devkit_MPC5744P_coder.bindings(out);
            tc.verifyEqual({b.target}, {'coder'});
            tc.verifyEqual(get_param([out '/rx'], 'Id'), '777');
            tc.verifyEqual(get_param([out '/rx'], 'IdMask'), '1023');
            tc.verifyEqual(get_param([out '/rx'], 'SampleTime'), '0.005');
        end

        function setupFailsCleanlyWithoutEmbeddedCoder(tc)
            tc.assumeFalse(license('test', 'RTW_Embedded_Coder') == 1, 'Embedded Coder present: covered by setupIsRepeatable');
            before = path;
            tc.verifyError(@() devkit_MPC5744P_coder_setup(), 'devkit:init:missingProduct');
            tc.verifyEqual(path, before);
        end

        function setupIsRepeatable(tc)
            tc.assumeTrue(license('test', 'RTW_Embedded_Coder') == 1, 'Embedded Coder not licensed here');
            before = path;
            a1 = devkit_MPC5744P_coder_setup();
            a2 = devkit_MPC5744P_coder_setup();
            tc.verifyEmpty(a2);
            devkit_MPC5744P_coder_cleanup(a1);
            tc.verifyEqual(path, before);
        end

        function cleanupRemovesOnlyAdded(tc)
            before = path;
            extra = fullfile(tempdir, 'dk_cleanup_probe');
            if ~isfolder(extra)
                mkdir(extra);
            end
            addpath(extra);
            devkit_MPC5744P_coder_cleanup({extra});
            tc.verifyEqual(path, before);
        end

        function pilTimeoutsAreBounded(tc)
            c = devkit_MPC5744P_coder.pilConfig('uart');
            tc.verifyEqual([c.responseTimeoutMs c.retries c.connectTimeoutMs], [1000 3 5000]);
            tc.verifyError(@() devkit_MPC5744P_coder.pilConfig('can', struct('connectTimeoutMs', 10)), 'devkit:param:outOfRange');
            tc.verifyError(@() devkit_MPC5744P_coder.pilConfig('can', struct('responseId', 2016)), 'devkit:resource:conflict');
        end
    end
end
