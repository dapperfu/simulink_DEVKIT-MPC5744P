function HelloWorld2_init()
% Purpose: Define every HelloWorld2 calibration parameter and measurement
%   signal in the base workspace, so the model loads and builds standalone.
% Rationale: Parameters and signals are listed as data here; the model only
%   names them. Exported globals give each one a fixed C symbol for XCP.
% Assumptions: Called by the model's PreLoadFcn and by the build script.
% Reference: plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md

% Base rate of the signal-processing task (s). A plain number, not a
% Simulink.Parameter, because a sample time is not an XCP calibration.
assignin('base', 'Ts', 0.1);

% CAN ID of the Blue LED command frame, a variable to show that CAN ID
% parameters take a number, a variable or a '0x..' string.
assignin('base', 'blueLedId', 0x0C0);

% name, value, data type, description (all are XCP calibrations)
params = {
    'tauFast',         1,     'single', 'Fast filter time constant on SW1 (s)'
    'tauSlow',         10,    'single', 'Slow filter time constant on SW1 (s)'
    'greenFreqLowHz',  0.5,   'single', 'Green LED blink frequency at pot = 0 (Hz)'
    'greenFreqHighHz', 10,    'single', 'Green LED blink frequency at pot = full scale (Hz)'
    };
for k = 1:size(params, 1)
    p = Simulink.Parameter(params{k, 2});
    p.DataType = params{k, 3};
    p.Description = params{k, 4};
    p.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', params{k, 1}, p);
end

% name, data type, description (all are XCP measurements / test points)
signals = {
    'sw1Raw',      'uint8',   'SW1 state, 0 or 1 (CAN 0x0A0)'
    'sw1Float',    'single',  'SW1 state as single, filter input'
    'sw1Filt1s',   'single',  'SW1 through tau = tauFast low-pass (CAN 0x0A1)'
    'sw1Filt10s',  'single',  'SW1 through tau = tauSlow low-pass (CAN 0x0A2)'
    'sw2Pressed',  'boolean', 'SW2 state, drives the red LED'
    'heartbeat',   'uint8',   'Heartbeat counter, wraps 255 to 0 (CAN 0x0B1)'
    'squareWave',  'uint8',   '1 Hz square wave on bit 0 (CAN 0x0B2)'
    'potRaw',      'uint16',  'Potentiometer, 12-bit ADC counts'
    'greenFreqHz', 'single',  'Green LED blink frequency from the pot (Hz)'
    'greenLed',    'boolean', 'Green LED drive level'
    'blueCmd',     'boolean', 'Blue LED command received on CAN 0x0C0, held'
    };
for k = 1:size(signals, 1)
    s = Simulink.Signal;
    s.DataType = signals{k, 2};
    s.Description = signals{k, 3};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', signals{k, 1}, s);
end
end
