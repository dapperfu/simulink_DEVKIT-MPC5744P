classdef PackagingTest < matlab.unittest.TestCase
    % Purpose: Check Path B through the root entry points: repeated init from
    %   another folder, the example built and simulated, cleanup back to the
    %   starting path, argument rejection, and Path B's place in a
    %   development package.
    % Rationale: The root init, cleanup and package scripts are Path A's; this
    %   test covers what Path B ships into them. Clean install, upgrade and
    %   uninstall in a fresh profile (PK-01, PK-03) are not run here.
    % Reference: Req: PK-02, PK-04, PKG-001, PKG-001-1, LIB-003, LIB-003-2, plans/20261222_125823_path-b-system-object-target.md

    properties
        Root
    end

    methods (TestClassSetup)
        function setUp(tc)
            tc.Root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture(tc.Root));
            % EnvironmentVariableFixture is newer than R2018a, the minimum release.
            oldAllow = getenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS');
            setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', '1');
            tc.addTeardown(@() setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', oldAllow));
            tc.applyFixture(matlab.unittest.fixtures.WorkingFolderFixture);
            tc.applyFixture(matlab.unittest.fixtures.SuppressedWarningsFixture( ...
                {'Simulink:Engine:MdlFileShadowing', 'Simulink:LoadSave:FileShadowed'}));
        end
    end

    methods (Test)
        function initTwiceFromOtherFolderThenCleanup(tc)
            before = path;
            a1 = devkit_MPC5744P_init('coder');
            a2 = devkit_MPC5744P_init('coder');
            tc.verifyNotEmpty(a1);
            tc.verifyEmpty(a2, 'second init adds nothing');
            tc.verifyNotEmpty(which('devkit_MPC5744P_coder.DriverBlock'));
            tc.verifyNotEmpty(which('dk_xcp.identifier'), 'shared/xcp is on the path');
            tc.verifyNotEmpty(which('build_example'), 'tools is on the path');
            devkit_MPC5744P_cleanup('coder');
            tc.verifyEqual(path, before);
        end

        function exampleBuildsAndSimulates(tc)
            devkit_MPC5744P_init('coder');
            tc.addTeardown(@() devkit_MPC5744P_cleanup('coder'));
            m = 'devkit_MPC5744P_coder_demo';
            load_system(m);
            tc.addTeardown(@() close_system(m, 0));
            set_param(m, 'StopTime', '0.05');
            out = sim(m, 'ReturnWorkspaceOutputs', 'on');
            tc.verifyClass(out, 'Simulink.SimulationOutput');
        end

        function wrongCaseAndInvalidArgumentsLeavePathUnchanged(tc)
            before = path;
            tc.verifyError(@() devkit_MPC5744P_init('Coder'), ?MException);
            tc.verifyError(@() devkit_MPC5744P_init('both'), ?MException);
            tc.verifyEqual(path, before);
        end

        function developmentPackageShipsPathB(tc)
            % Building the .mltbx needs R2023a (MATLAB 9.14); the toolbox itself runs on R2018a.
            % isMATLABReleaseOlderThan is R2020b+, and this test must also run on R2018a.
            tc.assumeFalse(verLessThan('matlab', '9.14'), 'Packaging needs R2023a or newer'); %#ok<VERLESSMATLAB>
            out = fullfile(pwd, 'pkg');
            r = devkit_MPC5744P_package('OutDir', out);
            tc.verifyTrue(isfile(r.file));
            m = jsondecode(fileread(r.manifest));
            files = {m.files.path};
            b = files(startsWith(files, 'devkit_MPC5744P_coder/'));
            tc.verifyNotEmpty(b);
            for f = {'devkit_MPC5744P_coder/devkit_MPC5744P_coder.slx', 'devkit_MPC5744P_coder/paths.txt', ...
                    'devkit_MPC5744P_coder/shared/blocks/devkit_blocks.json', ...
                    'devkit_MPC5744P_coder/shared/xcp/+dk_xcp/identifier.m'}
                tc.verifyTrue(any(strcmp(files, f{1})), ['missing ' f{1}]);
            end
            tc.verifyFalse(any(contains(b, {'/bin/', '/slprj/', '.slxc'})), 'no build products');
            tc.verifyTrue(all(cellfun(@(h) numel(h) == 64, {m.files.sha256})), 'every file hashed');
        end
    end
end
