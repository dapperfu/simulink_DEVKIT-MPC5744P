function lib = hostLibrary()
% Purpose: Build, when missing or older than its sources, and return the host
%   rtiostream shared library from the vendored shared/pil sources.
% Rationale: The library is the same shared C both paths use (PIL-006-1); it
%   needs rtiostream.h from this MATLAB, so it is built here rather than shipped.
% Constraints: Linux host with gcc.
% Reference: Req: PIL-002, PIL-006-1, plans/20261222_125823_path-b-system-object-target.md
root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
pil = fullfile(root, 'shared', 'pil');
srcs = fullfile(pil, {'rtiostream_dk_host.c', 'dk_pil_host_link.c', 'dk_pil_stream.c', 'dk_pil_proto.c'});
outDir = fullfile(root, 'bin');
lib = fullfile(outDir, ['libdk_rtiostream_host' system_dependent('GetSharedLibExt')]);
newest = max(cellfun(@modified, srcs));
if isfile(lib) && modified(lib) >= newest
    return
end
if ~isfolder(outDir)
    mkdir(outDir);
end
inc = fullfile(matlabroot, 'toolbox', 'coder', 'rtiostream', 'src');
cmd = sprintf('gcc -std=c99 -O2 -fPIC -shared -I"%s" -I"%s" %s -o "%s"', pil, inc, ...
    strjoin(strcat('"', srcs, '"'), ' '), lib);
[st, out] = system(cmd);
if st ~= 0
    error('devkit_MPC5744P:pil:hostLibrary', 'Building %s failed: %s', lib, out);
end
end

function t = modified(file)
d = dir(file);
t = d.datenum;
end
