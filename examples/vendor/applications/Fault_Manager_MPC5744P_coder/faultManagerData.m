function faultManagerData()
% Purpose: Define the XCP calibrations and measurements of Fault_Manager_MPC5744P_coder in the base
%   workspace, with the vendor example's names, types and initial values.
% Rationale: Exported globals give each one a fixed C symbol, so xcp-a2l writes A2L objects with
%   the same names as the vendor A2L and one verification spec addresses both ELFs.
% Assumptions: Called by the model's PreLoadFcn and by the builder.
% Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
% Reference: /projects/DEVKIT-MPC5744P-Examples/examples/applications/Fault_Manager_MPC5744P/src/main.c

% name, value, type: XCP calibrations (vendor CHARACTERISTIC)
params = {
    'cal_limit_low',  200,  'uint16'
    'cal_limit_high', 3900, 'uint16'
    'cal_confirm_ms', 500,  'uint16'
    'cal_heal_ms',    2000, 'uint16'
    'cal_substitute', 1000, 'uint16'
    'sim_enable',     0,    'uint8'
    'sim_buttons',    0,    'uint8'
    };
for k = 1:size(params, 1)
    p = Simulink.Parameter(params{k, 2});
    p.DataType = params{k, 3};
    p.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', params{k, 1}, p);
end

% name, type: XCP measurements (vendor MEASUREMENT)
signals = {
    'button1',           'uint8'
    'button2',           'uint8'
    'potentiometer',     'uint16'
    'led_red',           'uint8'
    'led_green',         'uint8'
    'led_blue',          'uint8'
    'inject_open',       'uint8'
    'sensor_raw',        'uint16'
    'sensor_value',      'uint16'
    'fault_state',       'uint8'
    'dtc_low_status',    'uint8'
    'dtc_high_status',   'uint8'
    'dtc_low_timer_ms',  'uint16'
    'dtc_high_timer_ms', 'uint16'
    'heal_timer_ms',     'uint16'
    'fault_count',       'uint8'
    };
for k = 1:size(signals, 1)
    s = Simulink.Signal;
    s.DataType = signals{k, 2};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', signals{k, 1}, s);
end
end
