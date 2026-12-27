function h = dkHost()
% Purpose: What the code generation steps need to know about the host: where
%   the LLVM PowerPC VLE toolchain is and how its programs, GNU make and the
%   system shell are named.
% Rationale: The Windows toolchain has no powerpc-unknown-eabi- prefix on its
%   program names and another default folder. One function holds those
%   differences for the build on this machine. The emitted Makefile and CMake
%   project do not use it: they choose on the machine that builds them.
% Constraints: Windows needs sh and the usual file tools on the PATH (MSYS2 or
%   Git for Windows). MATLAB's own gmake is used there, because MSYS make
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
        'make', ['"' fullfile(matlabroot, 'bin', 'win64', 'gmake.exe') '"'], ...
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
