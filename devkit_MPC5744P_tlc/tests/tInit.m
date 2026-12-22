classdef tInit < matlab.unittest.TestCase
    % Purpose: Verify root initialization and cleanup behavior for Path A.
    % Reference: Req: PK-02, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: PK-04, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: LIB-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: LIB-003-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: LIB-003-2, plans/20261222_125834_path-a-sfunction-tlc-target.md

    properties
        Root
        PathBefore
        EnvBefore
    end

    methods (TestMethodSetup)
        function saveState(tc)
            tc.Root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            tc.PathBefore = path;
            tc.EnvBefore = getenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS');
            setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', '1');
            if isappdata(0, 'devkit_MPC5744P_init')
                rmappdata(0, 'devkit_MPC5744P_init');
            end
            original = path;
            tc.addTeardown(@() path(original));
            entries = strsplit(path, pathsep);
            stale = entries(contains(entries, [tc.Root filesep 'devkit_MPC5744P_']));
            if ~isempty(stale)
                rmpath(stale{:});   % start from a session where no target is initialized
            end
            addpath(tc.Root);
            tc.PathBefore = path;
            tc.addTeardown(@() setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', tc.EnvBefore));
            tc.addTeardown(@() dk_clear_appdata());
            ws = warning('off', 'devkit_MPC5744P:init:missingProduct');
            tc.addTeardown(@() warning(ws));
        end
    end

    methods (Test)
        function rejectsInvalidArguments(tc)
            for bad = {'TLC', 'Coder', 'both', 3, {'tlc'}}
                tc.verifyError(@() devkit_MPC5744P_init(bad{1}), 'devkit_MPC5744P:init:badArgument');
                tc.verifyEqual(path, tc.PathBefore);
            end
        end

        function tlcTwiceFromAnotherFolderThenCleanup(tc)
            old = cd(tempdir);
            tc.addTeardown(@() cd(old));
            added = devkit_MPC5744P_init('tlc');
            tc.verifyNotEmpty(added);
            tc.verifyTrue(any(contains(strsplit(path, pathsep), 'devkit_MPC5744P_tlc')));
            again = devkit_MPC5744P_init('tlc');
            tc.verifyEmpty(again);
            entries = strsplit(path, pathsep);
            tc.verifyEqual(numel(entries), numel(unique(entries)));
            tc.verifyNotEmpty(which('sfun_dk5744p_digital_output'));
            devkit_MPC5744P_cleanup('tlc');
            tc.verifyEqual(path, tc.PathBefore);
        end

        function noArgumentSkipsEmptyCoderTarget(tc)
            coderLib = fullfile(tc.Root, 'devkit_MPC5744P_coder', 'devkit_MPC5744P_coder.slx');
            tc.assumeFalse(isfile(coderLib), 'Path B library present; skip test applies to development checkouts.');
            tc.verifyWarning(@() devkit_MPC5744P_init(), 'devkit_MPC5744P:init:targetSkipped');
            tc.verifyError(@() devkit_MPC5744P_init('coder'), 'devkit_MPC5744P:init:targetMissing');
            devkit_MPC5744P_cleanup();
            tc.verifyEqual(path, tc.PathBefore);
        end

        function missingProductFailsWithoutOverride(tc)
            tc.assumeFalse(license('test', 'RTW_Embedded_Coder') == 1, 'All products present.');
            setenv('DEVKIT_MPC5744P_ALLOW_MISSING_PRODUCTS', '');
            tc.verifyError(@() devkit_MPC5744P_init('tlc'), 'devkit_MPC5744P:init:missingProduct');
            tc.verifyEqual(path, tc.PathBefore);
        end

        function initDoesNotSavePathOrLoadModels(tc)
            loaded = find_system('type', 'block_diagram');
            pathdef = which('pathdef');
            stamp = dir(pathdef);
            devkit_MPC5744P_init('tlc');
            tc.verifyEqual(find_system('type', 'block_diagram'), loaded);
            info = dir(pathdef);
            tc.verifyEqual(info.datenum, stamp.datenum);
            devkit_MPC5744P_cleanup('tlc');
        end
    end
end

function dk_clear_appdata()
if isappdata(0, 'devkit_MPC5744P_init')
    rmappdata(0, 'devkit_MPC5744P_init');
end
end
