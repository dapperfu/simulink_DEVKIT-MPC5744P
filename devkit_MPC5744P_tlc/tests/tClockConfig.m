classdef tClockConfig < matlab.unittest.TestCase
    % Purpose: Verify the build-time rules of the Clock Config block in both paths.
    % Rationale: dkConfigEmit applies the option rules of devkit_blocks.json; each case puts one
    %   combination on a scratch model and checks that the build passes or stops with the right
    %   error, so a rule that silently stops firing is caught.
    % Assumptions: devkit_MPC5744P_init sets up the path under test; both libraries tag blocks with
    %   their spec ID.
    % Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md

    properties (ClassSetupParameter)
        Target = {'tlc', 'coder'}
    end

    properties
        Lib
        Model = 'dk_clkcfg'
    end

    properties (Constant)
        Irc = '16 MHz (internal RC, no PLL; bridge 8 MHz)'
        Pll = '160 MHz (PLL0 from the 40 MHz crystal; bridge 40 MHz)'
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
            tc.add('DK-0111', 'clk');
        end
    end

    methods
        function add(tc, id, name)
            src = find_system(tc.Lib, 'SearchDepth', 1, 'Tag', id);
            add_block(src{1}, [tc.Model '/' name]);
        end

        function set(tc, name, param, label)
            set_param([tc.Model '/' name], param, label);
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
        function defaultAndIrcAlonePass(tc)
            tc.passes();
            tc.set('clk', 'sysclk', tc.Irc);
            tc.passes();
        end

        function ircRejectsPllClockedBlock(tc)
            tc.set('clk', 'sysclk', tc.Irc);
            tc.add('DK-0005', 'pot');
            tc.add('DK-0110', 'adccfg');
            tc.set('adccfg', 'module', 'ADC_1');
            tc.stops('devkit_MPC5744P:config:clock', [tc.Model '/pot needs a clock']);
            tc.set('clk', 'sysclk', tc.Pll);
            tc.passes();
        end

        function clkoutClaimsPb6(tc)
            tc.set('clk', 'clkout', 'XOSC 40 MHz / 10 = 4 MHz');
            tc.passes();
            tc.add('DK-0001', 'dout');
            m = Simulink.Mask.get([tc.Model '/dout']);
            pad = m.getParameter('pad');
            tc.set('dout', 'pad', pad.TypeOptions{contains(pad.TypeOptions, 'PB[6]')});
            tc.stops('devkit_MPC5744P:resource:conflict', 'PB6');
            tc.set('clk', 'clkout', 'Off (PB6 stays free)');
            tc.passes();
        end

        function pllClkoutNeedsPll(tc)
            tc.set('clk', 'sysclk', tc.Irc);
            tc.set('clk', 'clkout', 'PLL0 160 MHz / 10 = 16 MHz');
            tc.stops('devkit_MPC5744P:config:clock', 'needs System clock');
            tc.set('clk', 'clkout', 'IRC 16 MHz / 10 = 1.6 MHz');
            tc.passes();
        end

        function ircRejectsDspiRateBridgeCannotMake(tc)
            tc.set('clk', 'sysclk', tc.Irc);
            tc.add('DK-0104', 'spicfg');
            tc.set('spicfg', 'baud', '10 Mbit/s');
            tc.stops('devkit_MPC5744P:config:clock', '"10 Mbit/s", which needs System clock');
            tc.set('spicfg', 'baud', '1 Mbit/s');
            tc.passes();
        end

        function absentClockConfigMeans160MHz(tc)
            delete_block([tc.Model '/clk']);
            tc.add('DK-0104', 'spicfg');
            tc.set('spicfg', 'baud', '10 Mbit/s');
            tc.passes();
        end
    end
end
