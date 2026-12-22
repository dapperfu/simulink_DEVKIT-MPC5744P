classdef PilConfigTest < matlab.unittest.TestCase
    % Purpose: Check PIL settings storage, host stream arguments, target build
    %   defines and identity, which need no Embedded Coder or board.
    % Rationale: The Embedded Coder classes (ConnectivityConfig, TargetFramework,
    %   Launcher) cannot be constructed here; board PIL stays PENDING (PIL-001).
    % Reference: Req: PIL-002, PIL-004, PIL-005, PIL-006, PIL-006-2, plans/20261222_125823_path-b-system-object-target.md

    methods (TestClassSetup)
        function addPaths(tc)
            root = fileparts(fileparts(mfilename('fullpath')));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(root));
        end
    end

    methods (Test)
        function transportIsStoredWithoutChangingTheModel(tc)
            m = 'dk_pilsel';
            new_system(m);
            tc.addTeardown(@() close_system(m, 0));
            nBlocks = numel(find_system(m));
            devkit_MPC5744P_coder.pil.select(m, 'can', struct('hostInterface', 'vcan0'));
            cfg = devkit_MPC5744P_coder.pil.select(m);
            tc.verifyEqual(cfg.transport, 'can');
            tc.verifyEqual(cfg.hostInterface, 'vcan0');
            tc.verifyEqual(numel(find_system(m)), nBlocks);
        end

        function hostArgsAndTargetDefinesAgree(tc)
            cfg = devkit_MPC5744P_coder.pilConfig('can');
            a = devkit_MPC5744P_coder.pil.hostArgs(cfg, 'abcdefabcdefabcd', 7);
            d = devkit_MPC5744P_coder.pil.targetDefines(cfg, 'abcdefabcdefabcd', 7);
            tc.verifyEqual(a{find(strcmp(a, '-req')) + 1}, '7F0');
            tc.verifyEqual(a{find(strcmp(a, '-rsp')) + 1}, '7F1');
            tc.verifyTrue(any(strcmp(d, 'DK_PIL_CAN_REQ_ID=0x7F0U')));
            tc.verifyTrue(any(strcmp(d, 'DK_PIL_CAN_RSP_ID=0x7F1U')));
            tc.verifyTrue(any(strcmp(d, 'DK_PIL_IDENTITY="abcdefabcdefabcd"')));
            u = devkit_MPC5744P_coder.pil.hostArgs(devkit_MPC5744P_coder.pilConfig('uart'), 'x', 1);
            tc.verifyEqual(u{find(strcmp(u, '-device')) + 1}, '/dev/ttyACM0');
            tc.verifyEqual(a{find(strcmp(a, '-identity')) + 1}, reshape(dec2hex(double('abcdefabcdefabcd'), 2)', 1, []));
        end

        function hostLibraryBuildsFromSharedSources(tc)
            lib = devkit_MPC5744P_coder.pil.hostLibrary();
            tc.verifyTrue(isfile(lib));
        end

        function identityIsSixteenCharsAndChangesPerBuild(tc)
            [i1, h1] = devkit_MPC5744P_coder.pil.identity('m');
            pause(0.01);
            i2 = devkit_MPC5744P_coder.pil.identity('m');
            tc.verifyEqual(numel(i1), 16);
            tc.verifyNotEqual(i1, i2);
            tc.verifyLessThanOrEqual(h1, double(intmax('uint32')));
        end
    end
end
