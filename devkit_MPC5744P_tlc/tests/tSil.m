classdef tSil < matlab.unittest.TestCase
    % Purpose: Host verification of Path A: per-block code generation, simulation against host SIL,
    %   reset reproduction, fault injection, resource conflicts and parameter diagnostics.
    % Rationale: Host SIL here is a Simulink Coder GRT executable of the generated production C linked
    %   with the host drivers (SIL-002-1). ERT SIL mode needs Embedded Coder, which is open item OI-02.
    % Reference: Req: ST-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: ST-02, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: ST-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: ST-04, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: SIL-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: SIL-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: DP-009, plans/20261222_125834_path-a-sfunction-tlc-target.md

    properties
        Work
        Stim
    end

    methods (TestClassSetup)
        function setup(tc)
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            p = path;
            tc.addTeardown(@() path(p));
            addpath(root);
            ws = warning('off', 'devkit_MPC5744P:init:missingProduct');
            tc.addTeardown(@() warning(ws));
            env = getenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS');
            setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', '1');
            tc.addTeardown(@() setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', env));
            devkit_MPC5744P_init('tlc');
            tc.addTeardown(@() devkit_MPC5744P_cleanup('tlc'));
            tc.Work = tempname;
            mkdir(tc.Work);
            old = cd(tc.Work);
            tc.addTeardown(@() cd(old));
            tc.addTeardown(@() bdclose('all'));
            tc.Stim = fullfile(fileparts(mfilename('fullpath')), 'vectors', 'core_v1.dkvec');
            tc.addTeardown(@() setenv('DK_HOST_STIM', ''));
            tc.addTeardown(@() setenv('DK_HOST_TRACE', ''));
            % The XCP Server blocks open vcan0 or a TCP port in simulation unless told not to;
            % ST-01 checks generated code, not a calibration link.
            xl = getenv('DK_XCP_HOST_LINK');
            setenv('DK_XCP_HOST_LINK', 'off');
            tc.addTeardown(@() setenv('DK_XCP_HOST_LINK', xl));
        end
    end

    methods (Test)
        function st01EveryBlockGeneratesInlinedCall(tc)
            spec = dk_load_spec(fullfile(fileparts(which('devkit_MPC5744P_tlc.slx')), 'shared', 'blocks', 'devkit_blocks.json'));
            for b = reshape(spec.blocks, 1, [])
                m = ['dk_st01_' b.name];
                new_system(m);
                set_param(m, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '0.01', ...
                    'SystemTargetFile', 'grt.tlc', 'GenerateReport', 'off', 'GenCodeOnly', 'on');
                h = add_block(['devkit_MPC5744P_tlc/' b.title], [m '/blk']);
                ph = get_param(h, 'PortHandles');
                for i = 1:numel(ph.Inport)
                    g = add_block('simulink/Sources/Ground', sprintf('%s/g%d', m, i));
                    add_line(m, [get_param(g, 'Name') '/1'], sprintf('blk/%d', i));
                end
                for o = 1:numel(ph.Outport)
                    t = add_block('simulink/Sinks/Terminator', sprintf('%s/t%d', m, o));
                    add_line(m, sprintf('blk/%d', o), [get_param(t, 'Name') '/1']);
                end
                save_system(m);
                evalc('slbuild(m)');
                code = fileread(fullfile(tc.Work, [m '_grt_rtw'], [m '.c']));
                if isequal(b.path_a, 'fcncall')
                    % A function-call handler (HW-11-2) registers its subsystem instead of stepping.
                    tc.verifyTrue(contains(code, 'dk_swi_init('), b.name);
                else
                    tc.verifyTrue(contains(code, ['dk_blk_' b.name '_step(']), b.name);
                    tc.verifyTrue(contains(code, ['dk_blk_' b.name '_init(']), b.name);
                end
                tc.verifyEmpty(regexp(code, 'sfun_dk5744p_\w+\s*\(', 'once'), [b.name ': S-Function not inlined']);
                tc.verifyFalse(contains(code, 'devkit_MPC5744P_coder'), [b.name ': Path B reference in Path A code']);
                close_system(m, 0);
            end
        end

        function st02SimulationMatchesHostSilAndResetReproduces(tc)
            m = dk_test_harness('dk_st02', tc.Work);
            setenv('DK_HOST_STIM', tc.Stim);
            [y1, t1] = tc.simulate(m, 'sim1.trace');
            [y2, t2] = tc.simulate(m, 'sim2.trace');
            tc.verifyEqual(y2, y1, 'second simulation must reproduce the first (reset)');
            tc.verifyEqual(t2, t1);
            setenv('DK_HOST_TRACE', '');
            evalc('slbuild(m)');
            [ys, ts] = tc.runSil(m, 'sil.trace');
            tc.verifyEqual(ys, y1, tc.firstDivergence(ys, y1));
            tc.verifyEqual(ts, t1);
            tc.verifyNotEmpty(t1);
        end

        function st03InjectedFaultsAreReportedAndRecover(tc)
            m = dk_test_harness('dk_st03', tc.Work);
            setenv('DK_HOST_STIM', tc.Stim);
            y = tc.simulate(m, 'st03.trace');
            % Outputs 9 and 10 are ADC raw and status (ADC at 0.02 s; fault at its read 2 = t 0.04 s).
            tc.verifyEqual(y(5, 10), 3, 'timeout fault reported');
            tc.verifyEqual(y(5, 9), 0, 'raw value cleared on fault');
            tc.verifyEqual(y(7, 10), 0, 'recovered after fault');
            tc.verifyEqual(y(7, 9), 2000);
            % Output 15 is FlexCAN transmit status; bus-off injected at its read 3 = t 0.06 s.
            tc.verifyEqual(y(7, 15), 6, 'bus-off reported');
            tc.verifyEqual(y(9, 15), 0, 'recovered after bus-off');
        end

        function st04CleanRebuildHasNoStaleArtifacts(tc)
            m = dk_test_harness('dk_st04', tc.Work);
            evalc('slbuild(m)');
            first = fileread(fullfile(tc.Work, [m '_grt_rtw'], [m '.c']));
            rmdir(fullfile(tc.Work, [m '_grt_rtw']), 's');
            rmdir(fullfile(tc.Work, 'slprj'), 's');
            evalc('slbuild(m)');
            second = fileread(fullfile(tc.Work, [m '_grt_rtw'], [m '.c']));
            tc.verifyEqual(regexprep(second, '(Generated on|C source code generated on).*', ''), ...
                regexprep(first, '(Generated on|C source code generated on).*', ''));
            lib = get_param(find_system(m, 'Regexp', 'on', 'Tag', '^DK-'), 'ReferenceBlock');
            tc.verifyTrue(all(startsWith(lib, 'devkit_MPC5744P_tlc/')), 'blocks link to the Path A library only');
        end

        function resourceReportAndConflictRejection(tc)
            m = dk_test_harness('dk_res', tc.Work);
            r = dk_resource_report(m, fullfile(tc.Work, 'res.json'));
            tc.verifyTrue(isfile(fullfile(tc.Work, 'res.json')));
            tc.verifyTrue(any(strcmp({r.claims.resource}, 'pad:44')), 'RGB green alias resolves to its pad');
            h = add_block('devkit_MPC5744P_tlc/SIUL2 Digital Output', [m '/Clash']);
            dk_set_params(h, 'pad', '44');
            tc.verifyError(@() dk_resource_report(m), 'devkit_MPC5744P:resource:conflict');
            try
                dk_resource_report(m);
            catch err
                tc.verifySubstring(err.message, 'B03');
                tc.verifySubstring(err.message, 'Clash');
            end
            delete_block(h);
            dk_set_params(add_block('devkit_MPC5744P_tlc/FlexCAN Receive', [m '/SameBus']), 'module', '0', 'id', '300');
            tc.verifyWarningFree(@() dk_resource_report(m), 'CAN blocks share a module');
            dk_set_params(add_block('devkit_MPC5744P_tlc/FlexCAN Receive', [m '/SameId']), 'module', '0', 'id', '300');
            tc.verifyError(@() dk_resource_report(m), 'devkit_MPC5744P:resource:conflict');
            delete_block([m '/SameId']);
            % The bit rate lives in one FlexCAN Config block per module (HW-01-6).
            add_block('devkit_MPC5744P_tlc/FlexCAN Config', [m '/CanCfg']);
            add_block('devkit_MPC5744P_tlc/FlexCAN Config', [m '/CanCfg2']);
            tc.verifyError(@() dkConfigEmit(m), 'devkit_MPC5744P:config:duplicate');
            delete_block([m '/CanCfg2']);
            % The potentiometer names ADC_1 through a board alias, not a dropdown; without the
            % ADC_1 Config block the build check still stops and names it (HW-03-2).
            delete_block([m '/CanCfg']);
            delete_block([m '/Adc1Config']);
            tc.verifyError(@() dkConfigEmit(m), 'devkit_MPC5744P:config:missing');
            add_block('devkit_MPC5744P_tlc/ADC Config', [m '/Adc1Config'], 'module', 'ADC_1');
            % Pin interlock (HW-01-4): FlexCAN_0 routes PB0, so a GPIO there stops the build check.
            h = add_block('devkit_MPC5744P_tlc/SIUL2 Digital Output', [m '/OnCanPin']);
            dk_set_params(h, 'pad', '16');
            tc.verifyError(@() dkConfigEmit(m), 'devkit_MPC5744P:resource:conflict');
            try
                dk_resource_report(m);
            catch err
                tc.verifySubstring(err.message, 'pad PB0');
                tc.verifySubstring(err.message, 'FlexCAN_0 TX');
                tc.verifySubstring(err.message, 'OnCanPin');
            end
            delete_block(h);
        end

        function outOfRangeParameterRaisesDiagnosticId(tc)
            m = 'dk_param';
            new_system(m);
            try
                dk_set_params(add_block('devkit_MPC5744P_tlc/ADC Single Conversion', [m '/adc']), 'channel', '16');
                set_param(m, 'SimulationCommand', 'update');
                tc.verifyFail('out-of-range channel accepted');
            catch err
                tc.verifySubstring(err.message, 'devkit_MPC5744P:param:outOfRange');
                tc.verifySubstring(err.message, 'channel');
            end
        end
    end

    methods
        function [y, trace] = simulate(tc, m, traceName)
            f = fullfile(tc.Work, traceName);
            if isfile(f)
                delete(f);
            end
            setenv('DK_HOST_TRACE', f);
            out = sim(m, 'ReturnWorkspaceOutputs', 'on');   % R2018a returns a SimulationOutput only when asked
            setenv('DK_HOST_TRACE', '');
            y = out.yout;
            trace = fileread(f);
        end

        function [y, trace] = runSil(tc, m, traceName)
            f = fullfile(tc.Work, traceName);
            if isfile(f)
                delete(f);
            end
            setenv('DK_HOST_TRACE', f);
            [status, msg] = system(['./' m]);
            setenv('DK_HOST_TRACE', '');
            tc.assertEqual(status, 0, msg);
            d = load(fullfile(tc.Work, [m '.mat']));
            y = d.rt_yout;
            trace = fileread(f);
        end
    end

    methods (Static)
        function msg = firstDivergence(a, b)
            if ~isequal(size(a), size(b))
                msg = 'size differs';
                return
            end
            [r, c] = find(a ~= b, 1);
            msg = sprintf('first divergent sample: row %d output %d', r, c);
        end
    end
end
