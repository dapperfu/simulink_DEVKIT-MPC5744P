classdef tDiagnostics < matlab.unittest.TestCase
    % Purpose: Every devkit_MPC5744P message ID raised by either path is in the shared catalog.
    % Reference: Req: DP-016-2, plans/20261222_125834_path-a-sfunction-tlc-target.md

    methods (Test)
        function everyUsedIdIsCatalogued(tc)
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            cat = jsondecode(fileread(fullfile(root, 'shared', 'blocks', 'diagnostics.json')));
            known = {cat.diagnostics.id};
            files = [dir(fullfile(root, 'devkit_MPC5744P_*', '**', '*.m')); dir(fullfile(root, 'devkit_MPC5744P_*', '**', '*.c')); ...
                dir(fullfile(root, 'shared', '**', '*.m')); dir(fullfile(root, 'shared', '**', '*.c')); ...
                dir(fullfile(root, 'devkit_MPC5744P_*.m'))];
            used = {};
            for f = reshape(files, 1, [])
                used = [used, regexp(fileread(fullfile(f.folder, f.name)), 'devkit_MPC5744P:[a-zA-Z]+:[a-zA-Z]+', 'match')]; %#ok<AGROW>
            end
            tc.verifyEmpty(setdiff(unique(used), known));
        end
    end
end
