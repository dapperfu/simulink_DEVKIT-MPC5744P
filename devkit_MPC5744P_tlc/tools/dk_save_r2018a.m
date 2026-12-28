function dk_save_r2018a(model, file)
% Purpose: Save a generated model or library so that R2018a, the toolbox minimum, can open it.
% Rationale: A model saved in the build release does not open in older releases;
%   Simulink.exportToVersion writes an R2018a file. The model is saved to a temporary folder
%   first because export needs a saved model, then the export replaces the target file.
% Constraints: The model is closed afterwards, since the open copy no longer matches the file.
% Reference: plans/20261222_125834_path-a-sfunction-tlc-target.md

% Every generated model gets the same clean layout, fitted to its window.
arrangeSubsystems(model);
src = tempname;
dst = tempname;
mkdir(src);
mkdir(dst);
cleanup = onCleanup(@() cellfun(@(d) rmdir(d, 's'), {src, dst}));
save_system(model, fullfile(src, [model '.slx']));
Simulink.exportToVersion(model, fullfile(dst, [model '.slx']), 'R2018A');
close_system(model, 0);
movefile(fullfile(dst, [model '.slx']), file, 'f');
end
