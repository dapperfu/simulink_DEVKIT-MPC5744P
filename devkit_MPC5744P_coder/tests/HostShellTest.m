classdef HostShellTest < matlab.unittest.TestCase
    % Purpose: Check that the make command from dkHost runs recipes in sh when
    %   MATLAB's PATH has no sh, so mkdir -p accepts a folder that exists.
    % Rationale: gmake falls back to cmd.exe without sh, and the EWL library
    %   build then stopped on an existing object folder.
    % Constraints: Windows only, with MSYS2 or Git for Windows installed.
    % Reference: Req: DP-012

    methods (TestClassSetup)
        function windowsOnly(tc)
            tc.assumeTrue(ispc, 'Linux always has sh');
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            tc.applyFixture(matlab.unittest.fixtures.PathFixture( ...
                fullfile(root, 'devkit_MPC5744P_coder', 'shared', 'runtime', 'codegen')));
        end
    end

    methods (Test)
        function mkdirAcceptsExistingFolder(tc)
            work = tc.applyFixture(matlab.unittest.fixtures.WorkingFolderFixture).Folder;
            windows = getenv('SystemRoot');
            tc.applyFixture(matlab.unittest.fixtures.EnvironmentVariableFixture( ...
                'PATH', [fullfile(windows, 'System32') ';' windows]));
            fid = fopen('t.mk', 'w');
            fprintf(fid, 'all:\n\t@mkdir -p "obj/c99"\n');
            fclose(fid);
            host = dkHost();
            for k = 1:2 % the folder exists on the second run
                [status, out] = system([host.make ' -s -f t.mk all']);
                tc.verifyEqual(status, 0, out);
            end
            tc.verifyTrue(isfolder(fullfile(work, 'obj', 'c99')));
            tc.verifyFalse(isfolder(fullfile(work, '-p')), 'The recipe ran in cmd.exe.');
        end
    end
end
