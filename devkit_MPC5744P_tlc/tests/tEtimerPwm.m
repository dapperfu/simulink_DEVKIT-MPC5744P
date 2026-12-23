classdef tEtimerPwm < matlab.unittest.TestCase
    % Purpose: Verify the eTimer PWM Output block's mask and build-time rules in both paths.
    % Rationale: The output dropdown lists only routed channel and pin pairs, and the chosen pair
    %   claims its channel and pad, so a second user of either stops the build naming both blocks;
    %   the 16 MHz clock has no MOTC_CLK, so it rejects the block (HW-05-2).
    % Assumptions: devkit_MPC5744P_init sets up the path under test; both libraries tag blocks with
    %   their spec ID (DK-0031 eTimer PWM, DK-0016 eTimer Capture, DK-0003 RGB LED, DK-0111 Clock
    %   Config).
    % Reference: Req: HW-05-2, plans/20261223_025308_vendor-example-coder-remakes.md

    properties (ClassSetupParameter)
        Target = {'tlc', 'coder'}
    end

    properties
        Lib
        Model = 'dk_etmpwm'
    end

    methods (TestClassSetup)
        function setup(tc, Target)
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            p = path;
            tc.addTeardown(@() path(p));
            addpath(root);
            env = getenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS');
            setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', '1');
            tc.addTeardown(@() setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', env));
            ws = warning('off', 'devkit_MPC5744P:init:missingProduct');
            tc.addTeardown(@() warning(ws));
            devkit_MPC5744P_init(Target);
            tc.addTeardown(@() devkit_MPC5744P_cleanup(Target));
            tc.Lib = ['devkit_MPC5744P_' Target];
            load_system(tc.Lib);
        end
    end

    methods (TestMethodSetup)
        function newModel(tc)
            if bdIsLoaded(tc.Model)
                close_system(tc.Model, 0);
            end
            new_system(tc.Model);
            tc.addTeardown(@() close_system(tc.Model, 0));
        end
    end

    methods
        function blk = add(tc, id, name, varargin)
            % Add library block id as name and pick each named dropdown by a label fragment.
            src = find_system(tc.Lib, 'SearchDepth', 1, 'Tag', id);
            blk = [tc.Model '/' name];
            add_block(src{1}, blk);
            m = Simulink.Mask.get(blk);
            for k = 1:2:numel(varargin)
                o = m.getParameter(varargin{k}).TypeOptions;
                hit = o(contains(o, varargin{k + 1}));
                tc.assertNumElements(hit, 1, sprintf('%s: one option with "%s"', varargin{k}, varargin{k + 1}));
                set_param(blk, varargin{k}, hit{1});
            end
        end

        function passes(tc)
            tc.verifyWarningFree(@() dkConfigEmit(tc.Model));
        end

        function stops(tc, id, text)
            err = [];
            try
                dkConfigEmit(tc.Model);
            catch err
            end
            tc.assertNotEmpty(err, 'the build did not stop');
            tc.verifyEqual(err.identifier, id);
            tc.verifySubstring(err.message, text);
        end
    end

    methods (Test)
        function outputListsOnlyRoutedPairs(tc)
            blk = tc.add('DK-0031', 'pwm');
            o = Simulink.Mask.get(blk).getParameter('output').TypeOptions;
            tc.verifyNumElements(o, 33);
            tc.verifyTrue(any(strcmp(o, 'eTimer_0 ETC5 on PC12')));
            tc.verifyFalse(any(contains(o, 'ETC5 on PA8')));   % PA8 carries eTimer_0 ETC4 only as input
            f = Simulink.Mask.get(blk).getParameter('frequency_hz').TypeOptions;
            tc.verifyTrue(startsWith(f{1}, '50 Hz') && startsWith(f{end}, '100 kHz'));
        end

        function pwmAlonePasses(tc)
            tc.add('DK-0031', 'pwm', 'output', 'on PC12');
            tc.passes();
        end

        function padSharedWithLedConflicts(tc)
            tc.add('DK-0031', 'pwm', 'output', 'on PC12');
            tc.add('DK-0003', 'green', 'color', 'Green');
            tc.stops('devkit_MPC5744P:resource:conflict', 'pad:44');
        end

        function channelSharedWithCaptureConflicts(tc)
            tc.add('DK-0031', 'pwm', 'output', 'on PC12');
            tc.add('DK-0016', 'cap', 'module', 'eTimer_0', 'channel', 'Channel 5');
            tc.stops('devkit_MPC5744P:resource:conflict', 'etimer:0.5');
        end

        function noMotorClockAt16MHz(tc)
            tc.add('DK-0031', 'pwm', 'output', 'on PC12');
            tc.add('DK-0111', 'clock', 'sysclk', '16 MHz');
            tc.stops('devkit_MPC5744P:config:clock', [tc.Model '/pwm needs a clock']);
        end
    end
end
