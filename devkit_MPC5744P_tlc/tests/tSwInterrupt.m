classdef tSwInterrupt < matlab.unittest.TestCase
    % Purpose: Verify the build-time rules of the Software Interrupt blocks in both paths.
    % Rationale: A trigger whose channel has no handler, or two handlers on one channel, must stop
    %   the build naming the blocks (HW-11-2); each case puts one combination on a scratch model.
    % Assumptions: devkit_MPC5744P_init sets up the path under test; both libraries tag blocks with
    %   their spec ID (DK-0029 trigger, DK-0030 handler).
    % Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md

    properties (ClassSetupParameter)
        Target = {'tlc', 'coder'}
    end

    properties
        Lib
        Model = 'dk_swi'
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
        function add(tc, id, name, channel)
            src = find_system(tc.Lib, 'SearchDepth', 1, 'Tag', id);
            add_block(src{1}, [tc.Model '/' name]);
            m = Simulink.Mask.get([tc.Model '/' name]);
            ch = m.getParameter('channel');
            set_param([tc.Model '/' name], 'channel', ch.TypeOptions{channel});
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
        function handlerAloneAndPairPass(tc)
            tc.add('DK-0030', 'isr', 1);
            tc.passes();
            tc.add('DK-0029', 'raise', 1);
            tc.passes();
        end

        function triggerNeedsHandlerOnItsChannel(tc)
            tc.add('DK-0029', 'raise', 3);
            tc.stops('devkit_MPC5744P:resource:missing', [tc.Model '/raise (DK-0029) needs swi:3']);
            tc.add('DK-0030', 'isr', 2);
            tc.stops('devkit_MPC5744P:resource:missing', 'swi:3');
            tc.add('DK-0030', 'isr3', 3);
            tc.passes();
        end

        function twoHandlersOnOneChannelConflict(tc)
            tc.add('DK-0030', 'isrA', 5);
            tc.add('DK-0030', 'isrB', 5);
            tc.stops('devkit_MPC5744P:resource:conflict', 'swi:5');
        end

        function channelZeroIsNotOffered(tc)
            tc.add('DK-0030', 'isr', 1);
            m = Simulink.Mask.get([tc.Model '/isr']);
            ch = m.getParameter('channel');
            tc.verifyNumElements(ch.TypeOptions, 15);
            tc.verifyTrue(startsWith(ch.TypeOptions{1}, 'SWI 1 '));
        end
    end
end
