function lib = hostLibrary()
% Purpose: Path of the host rtiostream shared library; fail clearly when it is missing.
% Reference: Req: PIL-002, plans/20261222_125823_path-b-system-object-target.md
root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
lib = fullfile(root, 'src', 'pil', 'bin', ['libdk_rtiostream_host' system_dependent('GetSharedLibExt')]);
if ~isfile(lib)
    devkit_MPC5744P_coder.diag('missingFile', [lib ' (run: make -C src/pil host-lib)']);
end
end
