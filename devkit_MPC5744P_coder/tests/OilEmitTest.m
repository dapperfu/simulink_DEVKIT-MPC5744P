classdef OilEmitTest < matlab.unittest.TestCase
    % Purpose: Unit test of dkOilEmit (part of AT-12): the OIL has one task and one alarm per
    %   rate in rate-monotonic priority and one ISR2 per interrupt, goil accepts it for target
    %   ppc/mpc5744p, and the glue lists the kernel objects in rate order.
    % Assumptions: goil is at DK_GOIL or build/tools/goil/goil (dkGoilFetch); the goil step
    %   is skipped when it is not.
    % Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md

    properties (TestParameter)
        rateCount = {1, 3, 6}
    end

    methods (TestClassSetup)
        function addCodegen(tc)
            tc.applyFixture(matlab.unittest.fixtures.PathFixture( ...
                fullfile(repoRoot(), 'devkit_MPC5744P_coder', 'shared', 'runtime', 'codegen')));
        end
    end

    methods (Test)
        function onePriorityPerRate(tc, rateCount)
            [oil, glue] = dkOilEmit(spec(rateCount));
            for i = 0:rateCount - 1
                tc.verifySubstring(oil, sprintf('TASK dk_rate%d { PRIORITY = %d;', i, 1 + rateCount - i));
                tc.verifySubstring(oil, sprintf('ACTIVATETASK { TASK = dk_rate%d; }', i));
                tc.verifySubstring(glue, sprintf('dk_rt_tpl_step(%dU);', i));
            end
            tc.verifySubstring(glue, sprintf('dk_tpl_rate_count = %dU;', rateCount));
            tc.verifySubstring(oil, 'ISR dk_isr_uart1_rx { CATEGORY = 2; PRIORITY = 1; SOURCE = linflex1_rxi; };');
            tc.verifySubstring(glue, sprintf('ISR(dk_isr_uart1_rx)\n{\n    dk_uart_rx_isr1();'));
        end

        function rejectsRateCountOutsideRuntime(tc)
            tc.verifyError(@() dkOilEmit(spec(0)), 'dk:oilRates');
            tc.verifyError(@() dkOilEmit(spec(7)), 'dk:oilRates');
        end

        function goilAcceptsTheOil(tc, rateCount)
            goil = getenv('DK_GOIL');
            if isempty(goil)
                goil = fullfile(repoRoot(), 'build', 'tools', 'goil', 'goil');
            end
            tc.assumeTrue(isfile(goil), 'goil is not installed (dkGoilFetch)');
            work = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            writelines(dkOilEmit(spec(rateCount)), fullfile(work, 'm.oil'));
            [status, out] = system(sprintf(['cd "%s" && "%s" -q -t=ppc/mpc5744p ' ...
                '--templates="%s/" --project=tpl m.oil'], work, goil, ...
                fullfile(repoRoot(), 'third_party', 'trampoline-e200', 'goil', 'templates')));
            tc.verifyEqual(status, 0, out);
            tc.verifyTrue(isfile(fullfile(work, 'tpl', 'tpl_app_config.c')));
        end
    end
end

function s = spec(n)
s = struct('name', 'm', 'rateCount', n, 'isrs', struct('name', 'dk_isr_uart1_rx', ...
    'source', 'linflex1_rxi', 'handler', 'dk_uart_rx_isr1', 'priority', 1));
end

function root = repoRoot()
root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
end
