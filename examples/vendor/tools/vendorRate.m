function s = vendorRate(m, name, xy, ts)
% Purpose: Add an empty atomic subsystem that runs at rate ts, for one vendor task or handler.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
s = [m '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [200 60]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
set_param(s, 'TreatAsAtomicUnit', 'on', 'SystemSampleTime', ts);
end
