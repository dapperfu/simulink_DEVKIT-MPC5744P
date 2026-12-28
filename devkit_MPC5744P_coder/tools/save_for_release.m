function save_for_release(model, file, release)
% Purpose: Save a generated model or library in the oldest supported release format.
% Rationale: The target supports R2018a and later, so committed .slx files are
%   exported with Simulink.exportToVersion instead of the running release format.
% Constraints: The model must not depend on model workspace data that the
%   release cannot load; export would move it to a separate file.
% Reference: Req: DP-012-1, LIB-001, plans/20261222_125823_path-b-system-object-target.md
if nargin < 3
    release = 'R2018A';
end
% Every generated model gets the same clean layout, fitted to its window.
arrangeSubsystems(model);
% exportToVersion needs a saved source file with the model's own name.
src = tempname;
dst = tempname;
mkdir(src);
mkdir(dst);
save_system(model, fullfile(src, [model '.slx']));
Simulink.exportToVersion(model, fullfile(dst, [model '.slx']), release);
movefile(fullfile(dst, [model '.slx']), file, 'f');
end
