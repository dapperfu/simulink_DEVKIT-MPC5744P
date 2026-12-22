classdef tPackage < matlab.unittest.TestCase
    % Purpose: Verify toolbox packaging, manifest, release rejection and install/uninstall.
    % Reference: Req: PK-01, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: PK-03, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: PKG-001, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: PKG-001-1, plans/20261222_125834_path-a-sfunction-tlc-target.md

    properties
        Root
        Out
        Result
    end

    methods (TestClassSetup)
        function buildDevelopmentPackage(tc)
            tc.Root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            tc.Out = tempname;
            tc.assumeFalse(verLessThan('matlab', '9.14'), ...
                'Packaging is a maintainer step on R2023a or newer; the toolbox itself runs on R2018a.');
            p = addpath(tc.Root);
            tc.addTeardown(@() path(p));
            tc.addTeardown(@() rmdir(tc.Out, 's'));
            ws = warning('off', 'all');
            tc.addTeardown(@() warning(ws));
            tc.Result = devkit_MPC5744P_package('OutDir', tc.Out, 'Version', '0.1.0');
        end
    end

    methods (Test)
        function stagedOutsideSourceAndNoBuildProducts(tc)
            tc.verifyFalse(startsWith(tc.Result.stage, tc.Root));
            tc.verifyTrue(isfile(tc.Result.file));
            tc.verifyEmpty(dir(fullfile(tc.Result.stage, '**', 'slprj')));
            tc.verifyEmpty(dir(fullfile(tc.Result.stage, '**', '*_rtw')));
            tc.verifyNotEmpty(dir(fullfile(tc.Result.stage, 'devkit_MPC5744P_tlc', 'sfun', ['*.' mexext])));
        end

        function manifestListsEveryFileWithHash(tc)
            m = jsondecode(fileread(tc.Result.manifest));
            tc.verifyEqual(m.kind, 'development');
            tc.verifyEqual(m.version, '0.1.0');
            tc.verifyEqual(m.source_commit, tc.Result.commit);
            d = dir(fullfile(tc.Result.stage, '**', '*'));
            n = nnz(~[d.isdir]) - 1; % manifest itself is not listed
            tc.verifyEqual(numel(m.files), n);
            tc.verifyTrue(all(cellfun(@(h) numel(h) == 64, {m.files.sha256})));
            tc.verifyEqual(m.libraries.tlc, 'populated');
        end

        function sharedSourcesPinned(tc)
            pin = strtrim(fileread(fullfile(tc.Result.stage, 'devkit_MPC5744P_tlc', 'shared', 'PINNED_REVISION')));
            tc.verifyEqual(pin, tc.Result.commit);
            coderPin = fullfile(tc.Root, 'devkit_MPC5744P_coder', 'shared', 'PINNED_REVISION');
            if isfile(coderPin)
                staged = fileread(fullfile(tc.Result.stage, 'devkit_MPC5744P_coder', 'shared', 'PINNED_REVISION'));
                tc.verifyEqual(staged, fileread(coderPin), 'Path B PINNED_REVISION must ship unchanged.');
            end
        end

        function releaseRejectsMissingOrEmptyLibraryAndEvidence(tc)
            ws = warning('off', 'all');
            tc.addTeardown(@() warning(ws));
            if strcmp(tc.Result.libraries.coder, 'missing')
                tc.verifyError(@() devkit_MPC5744P_package('Kind', 'release', 'OutDir', [tc.Out '_r']), ...
                    'devkit_MPC5744P:package:missingLibrary');
            elseif strcmp(tc.Result.libraries.coder, 'empty')
                tc.verifyError(@() devkit_MPC5744P_package('Kind', 'release', 'OutDir', [tc.Out '_r']), ...
                    'devkit_MPC5744P:package:emptyLibrary');
            else
                tc.verifyError(@() devkit_MPC5744P_package('Kind', 'release', 'OutDir', [tc.Out '_r']), ...
                    'devkit_MPC5744P:package:evidence');
            end
            if isfolder([tc.Out '_r'])
                rmdir([tc.Out '_r'], 's');
            end
        end

        function rejectsNonSemverVersion(tc)
            tc.verifyError(@() devkit_MPC5744P_package('Version', '1.0'), 'devkit_MPC5744P:package:badVersion');
        end

        function installThenUninstallLeavesNoPaths(tc)
            rmpath(tc.Root);
            tc.addTeardown(@() addpath(tc.Root));
            tc.applyFixture(matlab.unittest.fixtures.WorkingFolderFixture);  % the current folder must not shadow the installed copy
            before = path;
            tb = matlab.addons.toolbox.installToolbox(tc.Result.file);
            installed = which('devkit_MPC5744P_init');
            tc.verifyNotEmpty(installed);
            tc.verifyFalse(startsWith(installed, tc.Root));
            again = matlab.addons.toolbox.installToolbox(tc.Result.file);
            tc.verifyEqual(again.Guid, tb.Guid);
            matlab.addons.toolbox.uninstallToolbox(tb);
            entries = setdiff(strsplit(path, pathsep), strsplit(before, pathsep));
            tc.verifyEmpty(entries(contains(entries, 'devkit_MPC5744P')));
            tbs = matlab.addons.toolbox.installedToolboxes;
            if ~isempty(tbs)
                tc.verifyFalse(any(strcmp({tbs.Guid}, tb.Guid)));
            end
        end
    end
end
