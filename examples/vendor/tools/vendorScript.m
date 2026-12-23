function vendorScript(f, code)
% Purpose: Add a MATLAB Function block at path f with the given code.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
add_block('simulink/User-Defined Functions/MATLAB Function', f);
rt = sfroot;
chart = rt.find('-isa', 'Stateflow.EMChart', 'Path', f);
chart.Script = code;
end
