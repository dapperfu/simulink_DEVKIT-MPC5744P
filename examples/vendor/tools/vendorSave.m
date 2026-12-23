function file = vendorSave(m, outDir)
% Purpose: Save a vendor remake next to its builder in the release format and close it.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
root = fileparts(fileparts(fileparts(fileparts(mfilename('fullpath')))));
addpath(fullfile(root, 'devkit_MPC5744P_coder', 'tools'));
file = fullfile(outDir, [m '.slx']);
save_for_release(m, file, 'R2026A');
close_system(m, 0);
end
