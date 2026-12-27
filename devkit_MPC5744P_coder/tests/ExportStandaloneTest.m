classdef ExportStandaloneTest < matlab.unittest.TestCase
    % Purpose: AT-11. Check that every generated Coder and TLC example's build folder builds
    %   on its own: copied alone outside the repository, make and CMake each produce the ELF,
    %   HEX and A2L, the emitted build files name no path outside the folder, the HEX equals
    %   the Simulink build's, and the build fails without xcp-a2l. HelloWorld2's standalone ELF
    %   is also run in QEMU against the Simulink ELF.
    % Rationale: The examples' build folders are the artifacts users clone, so the test builds
    %   exactly those, with a minimal environment (env -i) so nothing leaks in from MATLAB.
    % Assumptions: Each example was built with slbuild after the export was added, so its
    %   build folder and <model>.hex are current. The toolchain is at DK_LLVM or
    %   the host's default (dkHost), xcp-a2l is installed, and for the QEMU test vcan7 is up and the
    %   e200 QEMU is at DK_QEMU or its workstation default.
    % Constraints: Builds run in temporary folders; the examples are not changed.
    % Reference: Req: DP-012-8, plans/20261224_154841_standalone-rtw-source-export.md

    properties (TestParameter)
        rtw = listExamples()
    end

    methods (Test)
        function buildsAloneWithMakeAndCmake(tc, rtw)
            [anchor, name] = fileparts(rtw);
            model = modelName(rtw);
            work = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            dst = fullfile(work, name);
            copySource(rtw, dst);

            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            for f = {'Makefile', 'CMakeLists.txt', 'dk_vle_toolchain.cmake'}
                text = fileread(fullfile(dst, f{1}));
                for r = strrep({root, matlabroot, anchor}, '\', '/')
                    tc.verifyFalse(contains(text, r{1}), sprintf('%s names %s', f{1}, r{1}));
                end
            end

            [status, out] = run(dst, 'make -j8');
            tc.assertEqual(status, 0, out);
            [status, out] = run(dst, 'cmake -G "Unix Makefiles" -S . -B build/cmake && cmake --build build/cmake -j8');
            tc.assertEqual(status, 0, out);
            for out = {fullfile(dst, 'build'), fullfile(dst, 'build', 'cmake')}
                for ext = {'.elf', '.hex', '.a2l'}
                    tc.verifyTrue(isfile(fullfile(out{1}, [model ext{1}])), [out{1} ' has no ' model ext{1}]);
                end
            end

            simulinkHex = fullfile(anchor, [model '.hex']);
            tc.assertTrue(isfile(simulinkHex), ['No Simulink build output ' simulinkHex]);
            expected = fileread(simulinkHex);
            tc.verifyEqual(fileread(fullfile(dst, 'build', [model '.hex'])), expected, ...
                'The make build flashes a different image than the Simulink build.');
            tc.verifyEqual(fileread(fullfile(dst, 'build', 'cmake', [model '.hex'])), expected, ...
                'The CMake build flashes a different image than the Simulink build.');

            % Without xcp-a2l the A2L step must fail, not be skipped.
            delete(fullfile(dst, 'build', [model '.a2l']));
            [status, out] = run(dst, 'make XCP_A2L=');
            tc.verifyNotEqual(status, 0, 'make succeeded without xcp-a2l');
            tc.verifySubstring(out, 'xcp-a2l not found');
        end

        function helloWorld2RunsInQemu(tc)
            root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
            example = fullfile(root, 'examples', 'HelloWorld2_coder');
            canIf = 'vcan7';
            [~, link] = system(['ip link show ' canIf]);
            tc.assumeTrue(contains(link, canIf), [canIf ' is not up']);
            qemu = getenv('DK_QEMU');
            if isempty(qemu)
                qemu = '/projects/qemu/qemu-powerpc-e200-eabi/build/qemu-system-e200';
            end
            work = tc.applyFixture(matlab.unittest.fixtures.TemporaryFolderFixture).Folder;
            dst = fullfile(work, 'HelloWorld2_coder_dk5744p_coder_rtw');
            copySource(fullfile(example, 'HelloWorld2_coder_dk5744p_coder_rtw'), dst);
            [status, out] = run(dst, 'make -j8');
            tc.assertEqual(status, 0, out);
            % The Simulink ELF stands in as the reference side of the pair.
            [status, out] = system(sprintf(['DK_QEMU="%s" python3 "%s" --vendor "%s" --model "%s" ' ...
                '--out-dir "%s" --ms 2500 --can-if %s'], qemu, fullfile(root, 'tools', 'sil_pair', 'sil_pair.py'), ...
                fullfile(example, 'HelloWorld2_coder.elf'), ...
                fullfile(dst, 'build', 'HelloWorld2_coder.elf'), fullfile(work, 'sil'), canIf));
            tc.verifyEqual(status, 0, out);
        end
    end
end

function copySource(rtw, dst)
% Copy a build folder without its build outputs.
copyfile(rtw, dst);
if isfolder(fullfile(dst, 'build'))
    rmdir(fullfile(dst, 'build'), 's');
end
delete(fullfile(dst, '*.o'));
end

function [status, out] = run(folder, command)
% Run a shell command in folder. Linux gets a minimal environment; Windows
% programs need more of theirs, so there only DK_LLVM is set.
host = dkHost();
if ispc
    old = getenv('DK_LLVM');
    restore = onCleanup(@() setenv('DK_LLVM', old));
    setenv('DK_LLVM', host.llvm);
    [status, out] = system(sprintf('cd /d "%s" && %s 2>&1', folder, command));
else
    env = sprintf('env -i PATH=/usr/bin:/bin HOME="%s" DK_LLVM="%s"', tempdir, host.llvm);
    [status, out] = system(sprintf('cd "%s" && %s bash -c ''%s'' 2>&1', folder, env, command));
end
end

function m = modelName(rtw)
% The model of a build folder: the .mk Simulink writes there is <model>.mk.
mk = dir(fullfile(rtw, '*.mk'));
[~, m] = fileparts(mk(1).name);
end

function list = listExamples()
% Every example build folder that holds a standalone Makefile, by folder name.
root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
found = dir(fullfile(root, 'examples', '**', '*_rtw', 'Makefile'));
found = found(~contains({found.folder}, [filesep 'slprj' filesep]));
list = struct();
for k = 1:numel(found)
    [~, key] = fileparts(found(k).folder);
    list.(matlab.lang.makeValidName(key)) = found(k).folder;
end
if isempty(fieldnames(list))
    list = struct('none', '');
end
end
