function shots = arrangeSubsystemsShots(stage, models)
% Purpose: Render the top level and every own subsystem of the committed models
%   to docs/arrangeSubsystem/<stage>/, for the before and after page.
% Rationale: Both stages use one naming scheme, so scripts/gen_arrange_docs.py
%   pairs the images by file name.
% Assumptions: devkit_MPC5744P_init has put both block libraries on the path.
% Constraints: Models are loaded, drawn and closed without saving.
arguments
    stage (1,:) char {mustBeMember(stage, {'before', 'after'})}
    models (1,:) cell = trackedModels()
end
root = fileparts(fileparts(mfilename('fullpath')));
outDir = fullfile(root, 'docs', 'arrangeSubsystem', stage);
if ~isfolder(outDir)
    mkdir(outDir);
end
shots = {};
for k = 1:numel(models)
    file = fullfile(root, models{k});
    [folder, m] = fileparts(file);
    oldPath = addpath(folder);
    restorePath = onCleanup(@() path(oldPath));
    load_system(file);
    systems = ownSystems(m);
    for s = 1:numel(systems)
        name = regexprep(strrep(systems{s}, '/', '__'), '[^\w-]+', '_');
        png = fullfile(outDir, [name '.png']);
        print(['-s' systems{s}], '-dpng', '-r110', png);
        shots{end + 1} = png; %#ok<AGROW> the subsystem count is not known in advance
    end
    close_system(m, 0);
    clear restorePath
end
end

function models = trackedModels()
% Every model and library that git tracks, relative to the project root.
root = fileparts(fileparts(mfilename('fullpath')));
[status, out] = system(sprintf('git -C "%s" ls-files "*.slx"', root));
if status ~= 0
    error('devkit_MPC5744P:docs:git', 'git ls-files failed: %s', out);
end
models = reshape(splitlines(strtrim(out)), 1, []);
end
