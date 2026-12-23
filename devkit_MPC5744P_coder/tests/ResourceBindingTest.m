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
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(fullfile(root, 'shared', 'runtime', 'codegen')));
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
            dst = [tc.Model '/' name];
            add_block(['devkit_MPC5744P_coder/' libBlock], dst);
            cls = get_param(dst, 'System');
            for k = 1:2:numel(varargin)
                set_param(dst, varargin{k}, devkit_MPC5744P_coder.DriverBlock.paramLabel(cls, varargin{k}, varargin{k + 1}));
            end
        end
    end

    methods (Test)
        function aliasAndPadAreOneResource(tc)
            tc.add('Board RGB LED Channel', 'led', 'color', '0');
            tc.add('SIUL2 Digital Output', 'do', 'pad', '43');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function xcpOwnsItsUartInstance(tc)
            % XCP on UART claims uartmod=xcp, so no other block may use LINFlexD_1 (XCP-012-1).
            tc.add('LINFlexD UART Transmit', 'uart');
            devkit_MPC5744P_coder.resources.check(tc.Model);
            tc.add('XCP Server on UART', 'xcp');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function spiChipSelectsAreExclusive(tc)
            % DK-0019: chip selects are exclusive; the module's rate and mode live in DSPI Config.
            tc.add('DSPI Transfer', 's1', 'module', '0', 'cs', '0');
            tc.add('DSPI Transfer', 's2', 'module', '0', 'cs', '1');
            devkit_MPC5744P_coder.resources.check(tc.Model);
            tc.add('DSPI Transfer', 's3', 'module', '0', 'cs', '1');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function gpioOnRoutedCanPadConflicts(tc)
            % HW-01-4: FlexCAN_0 routes TX to PB0 (MSCR 16) inside its init function.
            tc.add('FlexCAN Transmit', 'tx');
            tc.add('FlexCAN Receive', 'rx');
            devkit_MPC5744P_coder.resources.check(tc.Model);
            tc.add('SIUL2 Digital Output', 'do', 'pad', '16');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function linAndSpiChipSelectShareNoPad(tc)
            % LINFlexD_0 TX and DSPI_0 CS4 are both on PB2.
            tc.add('LINFlexD LIN Master', 'lin');
            tc.add('DSPI Transfer', 'spi', 'cs', '0');
            devkit_MPC5744P_coder.resources.check(tc.Model);
            set_param([tc.Model '/spi'], 'cs', devkit_MPC5744P_coder.DriverBlock.paramLabel( ...
                get_param([tc.Model '/spi'], 'System'), 'cs', '4'));
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function configBlockPadsAreClaimed(tc)
            % An eTimer Config input pin is a pad claim like any block's own pad.
            add_block('devkit_MPC5744P_coder/eTimer_1 Config', [tc.Model '/etm']);
            set_param([tc.Model '/etm'], 'pad_ch0', 'PA4');
            devkit_MPC5744P_coder.resources.check(tc.Model);
            tc.add('SIUL2 Digital Input', 'di', 'pad', '4');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function potAndAdcChannelConflict(tc)
            tc.add('Board Potentiometer', 'pot');
            tc.add('ADC Single Conversion', 'adc', 'module', '1', 'channel', '6');   % RV1 on ADC_1 AN6
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function canIdConflictButRxTxSameIdAllowed(tc)
            tc.add('FlexCAN Transmit', 'tx', 'id', '512');
            tc.add('FlexCAN Receive', 'rx', 'id', '512');
            devkit_MPC5744P_coder.resources.check(tc.Model);
            tc.add('FlexCAN Transmit', 'tx2', 'id', '512');
            tc.verifyError(@() devkit_MPC5744P_coder.resources.check(tc.Model), 'devkit_MPC5744P:resource:conflict');
        end

        function canModuleNeedsOneConfigBlock(tc)
            % HW-01-6: the bit rate lives in exactly one FlexCAN Config block per module used.
            tc.add('FlexCAN Transmit', 'tx');
            tc.add('FlexCAN Receive', 'rx');
            tc.verifyError(@() dkConfigEmit(tc.Model), 'devkit_MPC5744P:config:missing');
            add_block('devkit_MPC5744P_coder/FlexCAN Config', [tc.Model '/cfg']);
            dkConfigEmit(tc.Model);
            add_block('devkit_MPC5744P_coder/FlexCAN Config', [tc.Model '/cfg2']);
            tc.verifyError(@() dkConfigEmit(tc.Model), 'devkit_MPC5744P:config:duplicate');
        end

        function reportListsClaimsWithIds(tc)
            tc.add('Board RGB LED Channel', 'led');
            tc.add('LINFlexD UART Transmit', 'utx');
            tc.add('LINFlexD UART Receive', 'urx');
            report = devkit_MPC5744P_coder.resources.check(tc.Model, fullfile(pwd, 'report.json'));
            j = jsondecode(fileread('report.json'));
            tc.verifyEqual(j.schema, 'devkit-resource-report');
            % LED pad, plus per UART block its uarttx/uartrx, uartmod and the two LINFlexD_1 pads it
            % routes (PD9 TX, PD12 RX), which the pin interlock claims (HW-01-4).
            tc.verifyEqual(numel(report.claims), 9);
            tc.verifyTrue(any(strcmp({report.claims.resource}, 'pad:43')));
            tc.verifyTrue(all(ismember({'pad:57', 'pad:60'}, {report.claims.resource})));
            tc.verifyTrue(all(startsWith({report.claims.blockId}, 'DK-')));
        end

        function mixedBindingIsRejected(tc)
            tlc = 'devkit_MPC5744P_tlc';
            if bdIsLoaded(tlc)
                close_system(tlc, 0);
            end
            new_system(tlc, 'Library');
            add_block('simulink/Ports & Subsystems/Subsystem', [tlc '/SIUL2 Digital Output']);
            save_system(tlc, fullfile(pwd, [tlc '.slx']));
            tc.addTeardown(@() close_system(tlc, 0));
            tc.add('SIUL2 Digital Output', 'b');
            add_block([tlc '/SIUL2 Digital Output'], [tc.Model '/a']);
            tc.verifyError(@() devkit_MPC5744P_coder.bindings(tc.Model), 'devkit_MPC5744P:bind:mixedBinding');
        end

        function rebindKeepsMaskValues(tc)
            tc.add('FlexCAN Receive', 'rx', 'id', '777', 'id_mask', '1023', 'sample_time', '0.005');
            save_system(tc.Model, fullfile(pwd, [tc.Model '.slx']));
            out = devkit_MPC5744P_coder.rebind(tc.Model, 'coder', pwd);
            tc.addTeardown(@() close_system(out, 0));
            b = devkit_MPC5744P_coder.bindings(out);
            tc.verifyEqual({b.target}, {'coder'});
            tc.verifyEqual(get_param([out '/rx'], 'id'), '777');
            tc.verifyEqual(get_param([out '/rx'], 'id_mask'), '1023');
            tc.verifyEqual(get_param([out '/rx'], 'sample_time'), '0.005');
        end

        function setupFailsCleanlyWithoutEmbeddedCoder(tc)
            tc.assumeFalse(license('test', 'RTW_Embedded_Coder') == 1, 'Embedded Coder present: covered by setupIsRepeatable');
            before = path;
            tc.verifyError(@() devkit_MPC5744P_coder_setup(), 'devkit_MPC5744P:init:missingProduct');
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
            tc.verifyEqual([c.responseTimeoutMs c.retries c.connectTimeoutMs], [500 3 2000]);
            tc.verifyError(@() devkit_MPC5744P_coder.pilConfig('can', struct('connectTimeoutMs', 50)), 'devkit_MPC5744P:param:outOfRange');
            tc.verifyError(@() devkit_MPC5744P_coder.pilConfig('can', struct('responseId', hex2dec('7F0'))), 'devkit_MPC5744P:resource:conflict');
        end
    end
end
