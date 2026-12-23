function ledBlinkXcpData()
% Purpose: Define the XCP calibrations and measurements of LED_Blink_XCP_MPC5744P_coder in the
%   base workspace, with the vendor example's names, types and initial values.
% Rationale: Exported globals give each one a fixed C symbol, so xcp-a2l writes A2L objects with
%   the same names as the vendor A2L and one verification spec addresses both ELFs.
% Assumptions: Called by the model's PreLoadFcn and by the builder.
% Reference: plans/20261223_141016_vendor-example-full-verification-reports.md
% Reference: /projects/DEVKIT-MPC5744P-Examples/examples/applications/LED_Blink_XCP_MPC5744P/description.txt

% name, value, type: XCP calibrations (vendor CHARACTERISTIC)
params = {
    'blue_rate',     1000, 'uint32'
    'blue_enabled',  true, 'boolean'
    'green_rate',    500,  'uint32'
    'green_enabled', true, 'boolean'
    'red_rate',      250,  'uint32'
    'red_enabled',   true, 'boolean'
    };
for k = 1:size(params, 1)
    p = Simulink.Parameter(params{k, 2});
    p.DataType = params{k, 3};
    p.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', params{k, 1}, p);
end

% name, type: XCP measurements (vendor MEASUREMENT)
signals = {
    'button1',       'boolean'
    'button2',       'boolean'
    'potentiometer', 'uint16'
    'blue_led',      'boolean'
    'green_led',     'boolean'
    'red_led',       'boolean'
    };
for k = 1:size(signals, 1)
    s = Simulink.Signal;
    s.DataType = signals{k, 2};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', signals{k, 1}, s);
end
end
