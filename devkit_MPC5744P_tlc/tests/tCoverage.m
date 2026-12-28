classdef tCoverage < matlab.unittest.TestCase
    % Purpose: Verify the coverage matrix checker accepts the shipped matrix and rejects bad rows.
    % Reference: Req: DP-005-1, plans/20261222_125834_path-a-sfunction-tlc-target.md
    % Reference: Req: VT-08, plans/20261222_125834_path-a-sfunction-tlc-target.md

    properties
        Matrix
        Tmp
    end

    methods (TestMethodSetup)
        function setup(tc)
            here = fileparts(mfilename('fullpath'));
            p = addpath(fullfile(fileparts(here), 'tools'));
            tc.addTeardown(@() path(p));
            tc.Matrix = fullfile(fileparts(fileparts(here)), 'shared', 'coverage', 'coverage_matrix.csv');
            tc.Tmp = tempname;
            mkdir(fullfile(tc.Tmp, 'shared', 'coverage'));
            mkdir(fullfile(tc.Tmp, 'shared', 'blocks'));
            copyfile(fullfile(fileparts(tc.Matrix), 'coverage_schema.json'), fullfile(tc.Tmp, 'shared', 'coverage'));
            copyfile(fullfile(fileparts(fileparts(here)), 'shared', 'blocks', 'block_id_map.json'), fullfile(tc.Tmp, 'shared', 'blocks'));
            tc.addTeardown(@() rmdir(tc.Tmp, 's'));
        end
    end

    methods (Test)
        function shippedMatrixIsValid(tc)
            tc.verifyEmpty(dk_check_coverage(tc.Matrix));
        end

        function everyHardwareRowHasADisposition(tc)
            T = readtable(tc.Matrix, 'TextType', 'char', 'Delimiter', ',');
            rows = arrayfun(@(k) sprintf('HW-%02d', k), 1:15, 'UniformOutput', false);
            tc.verifyEmpty(setdiff(rows, T.hw_row));
        end

        function rejectsBadRows(tc)
            txt = fileread(tc.Matrix);
            lines = splitlines(strtrim(txt));
            cases = { ...
                strrep(lines{2}, ',implemented', ',maybe'), 'unknown disposition'; ...
                strrep(lines{2}, ',DK-0001,', ',DK-9999,'), 'not in block_id_map'; ...
                strrep(lines{2}, 'ST-01;', 'ST-99;'), 'does not exist'; ...
                strrep(lines{2}, 'spec-v1.2', 'spec-v0.9'), 'differs from baseline'; ...
                regexprep(lines{2}, '^C-0001,HW-01,', 'C-0001,,'), 'missing hw_row'};
            for k = 1:size(cases, 1)
                f = fullfile(tc.Tmp, 'shared', 'coverage', 'coverage_matrix.csv');
                fid = fopen(f, 'w');
                fprintf(fid, '%s\n%s\n', lines{1}, cases{k, 1});
                fclose(fid);
                problems = dk_check_coverage(f);
                tc.verifyTrue(any(contains(problems, cases{k, 2})), cases{k, 2});
            end
        end
    end
end
