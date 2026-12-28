function dkExportBuild(buildInfo)
% Purpose: Make a generated model's build folder a self-contained source
%   tree that builds with make or CMake, without MATLAB or this repository.
% Rationale: Composes the steps: describe the build (dkExportDeps), copy the
%   files (dkExportCopy), write the Makefile and CMake project from the same
%   description, then fail if any of them names a path outside the folder.
% Assumptions: Called last in PostCodeGenCommand (dk_add_runtime), after
%   every step that adds files or flags or edits the generated sources.
% Constraints: Toolchain defaults (/opt/e200-toolchain, /opt/xcp-tools) are
%   the only absolute paths allowed in the emitted files. The folder must build
%   on either host whichever one generated it.
% Reference: Req: DP-012-8, plans/20261224_154841_standalone-rtw-source-export.md
x = dkExportDeps(buildInfo);
dkExportCopy(x);
files = [dkEmitMakefile(x), dkEmitCmake(x)];
for k = 1:numel(files)
    text = strrep(fileread(files{k}), '\', '/');
    for r = 1:numel(x.roots)
        if contains(text, x.roots{r})
            error('devkit_MPC5744P:export:absolute', ['%s names %s, outside the build folder, ' ...
                'so the folder would not build on its own.'], files{k}, x.roots{r});
        end
    end
end
end
