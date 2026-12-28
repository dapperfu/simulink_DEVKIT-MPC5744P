function h = dkHost()
% Purpose: What the code generation steps need to know about the host: where
%   the LLVM PowerPC VLE toolchain is and how its programs, GNU make and the
%   system shell are named.
% Rationale: The Windows toolchain has no powerpc-unknown-eabi- prefix on its
%   program names and another default folder. One function holds those
%   differences for the build on this machine. The emitted Makefile and CMake
%   project do not use it: they choose on the machine that builds them.
% Constraints: Windows needs sh and the usual file tools from MSYS2 or Git for
%   Windows. They need not be on the PATH: the make command adds their folder
%   for that one call. Without sh, gmake runs recipes in cmd.exe, where
%   mkdir -p makes a folder named -p and fails on a folder that exists.
%   MATLAB's own gmake is used there, because MSYS make
%   writes /c/... paths that the native compiler cannot open.
% Reference: Req: DP-012, DP-012-8
% Returns struct h:
%   llvm    toolchain folder with / separators, from DK_LLVM or the default
%   prefix  what precedes clang, llvm-ar, ... in <llvm>/bin
%   exe     extension of host programs
%   make    GNU make command, quoted for system()
%   cd      command that changes folder, also across drives
%   null    the null device
if ispc
    h = struct('llvm', 'C:/e200-toolchain', 'prefix', '', 'exe', '.exe', ...
        'make', [shellPath() '"' fullfile(matlabroot, 'bin', 'win64', 'gmake.exe') '"'], ...
        'cd', 'cd /d', 'null', 'NUL');
else
    h = struct('llvm', '/opt/e200-toolchain', 'prefix', 'powerpc-unknown-eabi-', 'exe', '', ...
        'make', 'make', 'cd', 'cd', 'null', '/dev/null');
end
env = getenv('DK_LLVM');
if ~isempty(env)
    h.llvm = env;
end
if ispc
    h.llvm = strrep(h.llvm, '\', '/');
end
end

function p = shellPath()
% cmd.exe prefix that puts a folder with sh on the PATH, or '' if it has one.
p = '';
if onPath('sh.exe')
    return
end
folders = {'C:\msys64\usr\bin', fullfile(getenv('ProgramFiles'), 'Git', 'usr', 'bin')};
% A Git for Windows installed elsewhere: <git>\cmd\git.exe is on the PATH.
[found, git] = onPath('git.exe');
if found
    folders{end + 1} = fullfile(fileparts(fileparts(git)), 'usr', 'bin');
end
for f = folders
    if isfile(fullfile(f{1}, 'sh.exe'))
        p = sprintf('set "PATH=%s;%%PATH%%" && ', f{1});
        return
    end
end
error('devkit_MPC5744P:host:noShell', ['GNU make needs sh.exe, which is not on the PATH or in:\n%s\n' ...
    'Install MSYS2 or Git for Windows, or add the folder of its sh.exe to the PATH.'], strjoin(folders, newline));
end

function [found, file] = onPath(name)
% Whether a program is in a PATH folder, and its full name.
found = false;
file = '';
for f = strsplit(getenv('PATH'), pathsep)
    file = fullfile(strrep(f{1}, '"', ''), name);
    if ~isempty(f{1}) && isfile(file)
        found = true;
        return
    end
end
end
