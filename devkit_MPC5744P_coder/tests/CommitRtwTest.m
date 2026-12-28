classdef CommitRtwTest < matlab.unittest.TestCase
    % Purpose: Unit test of dkCommitRtw: it commits a build folder's source and
    %   nothing else, honours .gitignore, and makes no commit when there is no
    %   change, no repository or the folder is ignored.
    % Reference: Req: DP-012-11

    properties
        repo
    end

    methods (TestClassSetup)
        function addCodegen(tc)
            tc.applyFixture(matlab.unittest.fixtures.PathFixture( ...
                fullfile(repoRoot(), 'devkit_MPC5744P_coder', 'shared', 'runtime', 'codegen')));
        end
    end

    methods (TestMethodSetup)
        function makeRepo(tc)
            tc.repo = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            gitRun(tc, 'init -q');
            gitRun(tc, 'config user.name test');
            gitRun(tc, 'config user.email test@example.invalid');
            write(fullfile(tc.repo, 'other.txt'), 'x');
            gitRun(tc, 'add other.txt');
        end
    end

    methods (Test)
        function commitsSourceOnly(tc)
            rtw = tc.rtwFolder('m_grt_rtw');
            tc.verifyTrue(dkCommitRtw(rtw, 'm'));
            files = splitlines(strtrim(gitRun(tc, 'show --name-only --format= HEAD')));
            tc.verifyEqual(sort(files), sort({'m_grt_rtw/.gitignore'; 'm_grt_rtw/Makefile'; 'm_grt_rtw/m.c'}));
            % other.txt was staged before and stays staged, uncommitted.
            tc.verifySubstring(gitRun(tc, 'diff --cached --name-only'), 'other.txt');
        end

        function noCommitWithoutChange(tc)
            rtw = tc.rtwFolder('m_grt_rtw');
            dkCommitRtw(rtw, 'm');
            tc.verifyFalse(dkCommitRtw(rtw, 'm'));
            write(fullfile(rtw, 'm.o'), 'obj');
            tc.verifyFalse(dkCommitRtw(rtw, 'm'));
        end

        function exportedSharedUtilitiesCommitted(tc)
            % Simulink's shared utilities are copied to model/slprj/ and the
            % build reads them; the build folder's own slprj/ is a cache. The
            % parent .gitignore excludes both, as this repository's does.
            write(fullfile(tc.repo, '.gitignore'), sprintf('**/slprj/**\n'));
            rtw = fullfile(tc.repo, 'm_grt_rtw');
            mkdir(fullfile(rtw, 'slprj'));
            write(fullfile(rtw, 'slprj', 'cache.c'), 'int c;');
            src = fullfile(tc.repo, 'rtwtypes.h');
            write(src, 'typedef int T;');
            shared = 'model/slprj/target/_sharedutils/rtwtypes.h';
            dkExportCopy(struct('rtw', rtw, 'copy', {{src, shared}}));
            tc.verifyTrue(dkCommitRtw(rtw, 'm'));
            files = splitlines(strtrim(gitRun(tc, 'show --name-only --format= HEAD')));
            tc.verifyEqual(sort(files), sort({'m_grt_rtw/.dk_export_manifest'; ...
                'm_grt_rtw/.gitignore'; ['m_grt_rtw/' shared]}));
        end

        function ignoredFolderSkipped(tc)
            write(fullfile(tc.repo, '.gitignore'), 'build/');
            rtw = tc.rtwFolder(fullfile('build', 'm_grt_rtw'));
            tc.verifyFalse(dkCommitRtw(rtw, 'm'));
        end

        function outsideRepositorySkipped(tc)
            tmp = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            tc.verifyFalse(dkCommitRtw(tmp, 'm'));
        end
    end

    methods
        function rtw = rtwFolder(tc, name)
            rtw = fullfile(tc.repo, name);
            mkdir(rtw);
            write(fullfile(rtw, '.gitignore'), sprintf('*.o\n'));
            write(fullfile(rtw, 'm.c'), 'int x;');
            write(fullfile(rtw, 'Makefile'), 'all:');
            write(fullfile(rtw, 'm.o'), 'obj');
        end

        function out = gitRun(tc, args)
            host = dkHost();
            [status, out] = system(sprintf('git --no-pager -C "%s" %s < %s', tc.repo, args, host.null));
            tc.assertEqual(status, 0, out);
        end
    end
end

function write(path, text)
fid = fopen(path, 'w');
fwrite(fid, text);
fclose(fid);
end

function r = repoRoot()
r = fileparts(fileparts(fileparts(mfilename('fullpath'))));
end
