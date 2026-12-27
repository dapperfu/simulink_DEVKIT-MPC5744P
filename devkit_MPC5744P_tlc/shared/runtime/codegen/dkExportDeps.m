function x = dkExportDeps(buildInfo)
% Purpose: Describe a generated model's build as a self-contained source tree:
%   every file the build uses, where its copy goes in the build folder, and
%   the build lists rewritten to point at those copies.
% Rationale: One description feeds the copier (dkExportCopy), the Makefile
%   (dkEmitMakefile) and the CMake project (dkEmitCmake), so they cannot list
%   different files. Headers come from the compiler's own dependency output,
%   so only what is included is copied.
% Assumptions: Called from dk_add_runtime after the runtime, XCP and config
%   files are in buildInfo. The compiler is at DK_LLVM.
% Constraints: Paths use / on every host, as the emitters need. A used file outside the known roots is an error.
% Reference: Req: DP-012-8, plans/20261224_154841_standalone-rtw-source-export.md
% Returns struct x:
%   model, rtw   model name, absolute build folder
%   srcs, incs   relocated sources (main last) and include folders
%   defs         defines without -D
%   cflags       compile flags (relocated)
%   lflags       link flags (relocated)
%   libs         struct array of Simulink's shared libraries (name, srcs),
%                linked after the objects as the makefile links rtwshared.a
%   cpu          target and machine flags, for the EWL build
%   ewl          EWL source root, ewl.mk and library folder (relocated)
%   copy         N-by-2 cell: absolute source, path relative to rtw
%   roots        absolute paths that must not appear in emitted files
% Relocated paths start with <R>/ (the build folder). <RTLIB> stands for the
% compiler runtime library, which each emitter asks the compiler for at build
% time, because its folder in the toolchain differs between hosts. A compiler
% header under DK_LLVM is <LLVM>/..., which is never copied or emitted.
x.model = buildInfo.ModelName;
x.rtw = slashes(buildInfo.getLocalBuildDir());
anchor = slashes(buildInfo.Settings.LocalAnchorDir);
devkit = slashes(fileparts(fileparts(fileparts(fileparts(mfilename('fullpath'))))));
root = fileparts(devkit);
host = dkHost();
llvm = host.llvm;
ewlSrc = [root '/third_party/e200_ewl2'];
ewlMk = [devkit '/shared/platform/MPC5744P/make/ewl.mk'];

% Longest prefix first. Folders marked false are referenced, not copied.
map = {
    x.rtw,                                    '<R>',               false
    [root '/build/e200_ewl2/lib'],            '<R>/build/ewl/lib', false
    [root '/third_party'],                    '<R>/third_party',   true
    slashes(matlabroot),                      '<R>/matlab',        true
    anchor,                                   '<R>/model',         true
    llvm,                                     '<LLVM>',            false
    };
% Both toolbox trees hold this function and both are on the path, so the
% copy that runs may belong to the other path than the model: map either
% tree to devkit/. A build uses only one of them.
trees = dir(fullfile(root, 'devkit_MPC5744P_*'));
trees = trees([trees.isdir]);
for k = 1:numel(trees)
    map(end + 1, :) = {[root '/' trees(k).name], '<R>/devkit', true}; %#ok<AGROW> % one row per toolbox tree
end
[~, order] = sort(cellfun(@numel, map(:, 1)), 'descend');
map = map(order, :);

srcs = resolve(buildInfo, expand(buildInfo, buildInfo.getFullFileList('source')));
% The makefile links the main object last (MAIN_SRC); keep that order.
[~, names] = fileparts(srcs);
isMain = ismember(names, {'ert_main', 'rt_main'});
srcs = unique([srcs(~isMain), srcs(isMain)], 'stable');
incs = unique(slashes(expand(buildInfo, buildInfo.getIncludePaths(true))), 'stable');
x.defs = unique(regexprep(buildInfo.getDefines(), '^-D', ''), 'stable');
cflags = splitFlags(slashes(buildInfo.getCompileFlags()));
lflags = splitFlags(slashes(expand(buildInfo, buildInfo.getLinkFlags())));
x.cpu = cflags(~cellfun(@isempty, regexp(cflags, '^(--target=|-m)', 'once')));

libs = sharedLibs(buildInfo);
libSrcs = [{}, libs.srcs];
% The file list also names the shared library sources; the makefile links
% them only through the archive, after main.
srcs = srcs(~ismember(srcs, libSrcs));
used = [headers(host, x.rtw, [srcs, libSrcs], incs, x.defs, cflags), linkScripts(lflags), ...
    ewlFiles(host, ewlSrc, ewlMk)];
used = unique(used, 'stable');

x.srcs = relocate(srcs, map);
x.libs = libs;
for k = 1:numel(libs)
    x.libs(k).srcs = relocate(libs(k).srcs, map);
end
x.incs = relocate(incs, map);
x.cflags = relocateFlags(cflags, map);
x.lflags = regexprep(relocateFlags(lflags, map), '^<LLVM>/.*/libclang_rt\.builtins[^/]*\.a$', '<RTLIB>');
if any(contains([x.cflags, x.lflags, x.incs], '<LLVM>'))
    error('devkit_MPC5744P:export:llvm', ['A build flag names a file inside the toolchain folder %s, ' ...
        'whose layout differs between hosts.'], llvm);
end
x.ewl.src = relocate({ewlSrc}, map);
x.ewl.mk = relocate({ewlMk}, map);
x.ewl.lib = '<R>/build/ewl/lib';
x.ewl.src = x.ewl.src{1};
x.ewl.mk = x.ewl.mk{1};

x.copy = cell(0, 2);
for k = 1:numel(used)
    [dst, copied] = relocateOne(used{k}, map);
    if copied
        x.copy(end + 1, :) = {used{k}, extractAfter(dst, '<R>/')};
    end
end
x.roots = unique({root, slashes(matlabroot), anchor, x.rtw});
end

function files = headers(host, rtw, srcs, incs, defs, cflags)
% Every file the compiler reads for each source, from its -M output.
cc = [host.llvm '/bin/' host.prefix 'clang' host.exe];
args = strjoin([regexprep(cflags, '^SHELL:', ''), strcat('-D', defs), strcat('"-I', incs, '"')], ' ');
dep = [tempname '.d'];
c = onCleanup(@() deleteIfThere(dep));
files = {};
for k = 1:numel(srcs)
    [status, out] = system(sprintf('%s "%s" && "%s" %s -M -MF "%s" "%s"', host.cd, rtw, cc, args, dep, srcs{k}));
    if status ~= 0
        error('devkit_MPC5744P:export:deps', 'Dependency scan of %s failed:\n%s', srcs{k}, out);
    end
    text = regexprep(fileread(dep), '\\\r?\n', ' ');
    text = regexprep(text, '^[^:]*:', '');
    % A space inside a name (C:/Program Files) is written as "\ ".
    names = regexp(strtrim(text), '(?:\\ |\S)+', 'match');
    names = slashes(strrep(names, '\ ', ' '));
    rel = cellfun(@isempty, regexp(names, absolute(), 'once'));
    names(rel) = strcat(rtw, '/', names(rel));
    files = [files, normalize(names)]; %#ok<AGROW>
end
end

function libs = sharedLibs(buildInfo)
% Simulink's shared utility libraries (rtwshared.a from slprj/.../_sharedutils):
% every C file in each link object's folder. Their own buildInfo is written
% only after PostCodeGenCommand, so they are compiled with the model's flags;
% AT-11 compares the flashed image with the Simulink build's.
libs = struct('name', {}, 'srcs', {});
all = buildInfo.LinkObj;
for k = 1:numel(all)
    lo = all(k);
    if lo.Precompiled || lo.LinkOnly || ~strcmp(lo.Group, 'SHARED_SRC_LIB')
        continue
    end
    folder = expand(buildInfo, {lo.Path});
    found = dir(fullfile(folder{1}, '*.c'));
    libs(end + 1) = struct('name', lo.Name, 'srcs', {sort(slashes(fullfile({found.folder}, {found.name})))}); %#ok<AGROW> % one per link object
end
end

function files = linkScripts(lflags)
% Linker scripts named with -T.
t = regexp(lflags, '^-T(.+)$', 'tokens', 'once');
t = t(~cellfun(@isempty, t));
files = cellfun(@(c) c{1}, t, 'UniformOutput', false);
end

function files = ewlFiles(host, ewlSrc, ewlMk)
% The EWL sources ewl.mk compiles for libc99, libm and librt, every header
% folder it searches, and ewl.mk itself.
[status, out] = system(sprintf('%s -s -f "%s" EWL_SRC="%s" EWL_PRINT="c99 m rt" print-srcs', host.make, ewlMk, ewlSrc));
if status ~= 0
    error('devkit_MPC5744P:export:ewl', 'Listing the EWL sources failed:\n%s', out);
end
files = slashes(splitlines(strtrim(out))');
for d = {'EWL_C/include', 'EWL_Runtime/include', 'EWL_C/src'}
    found = dir(fullfile(ewlSrc, d{1}, '**', '*'));
    found = found(~[found.isdir]);
    names = slashes(fullfile({found.folder}, {found.name}));
    if strcmp(d{1}, 'EWL_C/src')
        names = names(endsWith(names, {'.h', '.prefix'}));
    end
    files = [files, names]; %#ok<AGROW>
end
files = [files, {ewlMk}];
end

function out = relocate(paths, map)
% Relocated form of each path.
out = cellfun(@(p) relocateOne(p, map), paths, 'UniformOutput', false);
end

function [dst, copied] = relocateOne(path, map)
% Relocated form of one absolute path, and whether it is copied.
for k = 1:size(map, 1)
    base = map{k, 1};
    if strcmp(path, base) || startsWith(path, [base '/'])
        dst = [map{k, 2} path(numel(base) + 1:end)];
        copied = map{k, 3};
        return
    end
end
error('devkit_MPC5744P:export:outside', ['%s is used by the build but lies outside the ' ...
    'folders the export knows (build folder, toolbox, third_party, MATLAB, model folder, DK_LLVM).'], path);
end

function out = relocateFlags(flags, map)
% Relocate the absolute paths inside flags (-T/x, -I/x, SHELL:-include /x, /x),
% each with a drive letter on Windows.
out = flags;
for k = 1:numel(flags)
    [starts, ends] = regexp(flags{k}, '(?<=^|\s|^-T|^-I|^-L)([A-Za-z]:)?/[^\s"]*');
    for m = numel(starts):-1:1
        path = normalizeOne(out{k}(starts(m):ends(m)));
        out{k} = [out{k}(1:starts(m) - 1) relocateOne(path, map) out{k}(ends(m) + 1:end)];
    end
end
end

function out = normalize(paths)
% Absolute paths without . and .. parts.
out = cellfun(@normalizeOne, paths, 'UniformOutput', false);
end

function p = normalizeOne(p)
% One absolute path without . and .. parts. A drive letter is upper case,
% because the compiler and MATLAB do not agree on its case.
parts = strsplit(p, '/');
keep = {};
for k = 2:numel(parts)
    switch parts{k}
        case {'', '.'}
        case '..'
            keep(end) = [];
        otherwise
            keep{end + 1} = parts{k}; %#ok<AGROW>
    end
end
p = [upper(parts{1}) '/' strjoin(keep, '/')];
end

function out = slashes(paths)
% Paths with / separators; \ is a separator only on Windows.
out = paths;
if ispc
    out = strrep(paths, '\', '/');
end
end

function e = absolute()
% Pattern of an absolute path, with a drive letter on Windows.
e = '^([A-Za-z]:)?/';
end

function out = expand(buildInfo, in)
% Replace build tokens such as $(START_DIR) and $(MATLAB_ROOT) with paths.
out = strrep(in, '$(MATLAB_ROOT)', matlabroot);
out = strrep(out, '$(START_DIR)', buildInfo.Settings.LocalAnchorDir);
out = strrep(out, '$(RELATIVE_PATH_TO_ANCHOR)', buildInfo.Settings.LocalAnchorDir);
left = regexp(out, '\$\((\w+)\)', 'tokens');
if ~isempty([left{:}])
    error('devkit_MPC5744P:export:token', 'Unresolved build token in: %s', ...
        strjoin(cellstr(out), ' '));
end
end

function out = resolve(buildInfo, srcs)
% Give bare file names (as rtwmakecfg adds them) the full path the makefile
% finds through its source search paths.
dirs = slashes([{buildInfo.getLocalBuildDir()}, expand(buildInfo, buildInfo.getSourcePaths(true))]);
out = slashes(srcs);
for k = find(cellfun(@isempty, regexp(out, absolute(), 'once')))
    hits = strcat(dirs, '/', out{k});
    hits = hits(isfile(hits));
    if isempty(hits)
        error('devkit_MPC5744P:export:source', 'Source %s is not on any source path', srcs{k});
    end
    out{k} = hits{1};
end
out = normalize(out);
end

function f = splitFlags(in)
% Flags as a cellstr. A flag that takes a separate argument (-include X)
% becomes one "SHELL:" item, because CMake drops repeated options and would
% otherwise leave X behind alone.
f = strsplit(strtrim(strjoin(cellstr(in), ' ')));
f = f(~cellfun(@isempty, f));
paired = {'-include', '-imacros', '-isystem', '-Xlinker'};
k = 1;
while k < numel(f)
    if ismember(f{k}, paired)
        f{k} = sprintf('SHELL:%s %s', f{k}, f{k + 1});
        f(k + 1) = [];
    end
    k = k + 1;
end
end

function deleteIfThere(path)
% Delete a file if it exists.
if isfile(path)
    delete(path);
end
end
