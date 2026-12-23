function xcpUart_init()
% Purpose: Define every xcpUart calibration parameter and measurement signal
%   in the base workspace, so the model loads and builds standalone.
% Rationale: Parameters and signals are data here; the model only names them.
%   Exported globals give each a fixed C symbol for XCP.
% Assumptions: Called by the model's PreLoadFcn and by the build script.
% Reference: plans/20261223_181220_xcpuart-example-virtual-serial.md

assignin('base', 'TsBase', 0.001);   % XCP server
assignin('base', 'TsApp', 0.05);     % sine, LEDs
assignin('base', 'TsCnt', 1);        % counter

% name, value, data type, min, max, description (XCP calibrations)
params = {
    'sineFreqHz', 1,     'single',  0,  10,   'Sine frequency (Hz)'
    'sineAmp',    1,     'single',  0,  1000, 'Sine amplitude'
    'redLedOn',   false, 'boolean', [], [],   'Red LED on'
    'greenLedOn', false, 'boolean', [], [],   'Green LED on'
    'blueLedOn',  false, 'boolean', [], [],   'Blue LED on'
    };
for k = 1:size(params, 1)
    p = Simulink.Parameter(params{k, 2});
    p.DataType = params{k, 3};
    p.Min = params{k, 4};
    p.Max = params{k, 5};
    p.Description = params{k, 6};
    p.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', params{k, 1}, p);
end

% name, data type, description (XCP measurements)
signals = {
    'sinePhase', 'single', 'Sine phase, 0..2*pi (rad)'
    'sineOut', 'single', 'sineAmp * sin(2*pi*sineFreqHz*t)'
    'counter', 'uint8',  'Counter, +1 per second, wraps 255 to 0'
    };
for k = 1:size(signals, 1)
    s = Simulink.Signal;
    s.DataType = signals{k, 2};
    s.Description = signals{k, 3};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', signals{k, 1}, s);
end
end
