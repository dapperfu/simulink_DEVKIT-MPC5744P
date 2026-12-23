function freeRtosXcpData()
% Purpose: Define the XCP calibrations and measurements of FreeRTOS_XCP_MPC5744P_coder in the
%   base workspace, with the vendor example's names, types and initial values.
% Rationale: Exported globals give each one a fixed C symbol, so xcp-a2l writes A2L objects with
%   the same names as the vendor A2L and one verification spec addresses both ELFs.
% Assumptions: Called by the model's PreLoadFcn and by the builder.
% Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
% Reference: /projects/DEVKIT-MPC5744P-Examples/examples/applications/FreeRTOS_XCP_MPC5744P/src/main.c

% name, value, type: XCP calibrations (vendor CHARACTERISTIC)
params = {
    'led_red_enable',   1, 'uint8'
    'led_green_enable', 1, 'uint8'
    'led_blue_enable',  1, 'uint8'
    };
for k = 1:size(params, 1)
    p = Simulink.Parameter(params{k, 2});
    p.DataType = params{k, 3};
    p.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', params{k, 1}, p);
end

% name, type: XCP measurements (vendor MEASUREMENT)
signals = {
    'counter',   'uint8'
    'adc_raw',   'uint16'
    'led_color', 'uint8'
    };
for k = 1:size(signals, 1)
    s = Simulink.Signal;
    s.DataType = signals{k, 2};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', signals{k, 1}, s);
end
end
