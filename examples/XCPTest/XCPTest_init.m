function XCPTest_init()
% Purpose: Define every XCPTest calibration parameter and measurement signal
%   in the base workspace, so the model loads and builds standalone.
% Rationale: Parameters and signals are listed as data here; the model only
%   names them. Exported globals give each one a fixed C symbol for XCP, and
%   Min/Max become the A2L calibration limits.
% Assumptions: Called by the model's PreLoadFcn and by the build script.
% Reference: plans/20261223_011024_xcptest-example-tunable-flexpwm.md

% Task periods (s). Plain numbers, not Simulink.Parameter: a sample time is
% not an XCP calibration.
assignin('base', 'TsBase', 0.001);   % XCP servers
assignin('base', 'TsApp', 0.05);     % sine, LEDs, PWM
assignin('base', 'TsHb', 1);         % heartbeat

% name, value, data type, min, max, description (all are XCP calibrations)
params = {
    'sineFreqHz', 1,      'single',  0,     10,     'Sine frequency (Hz); Nyquist at TsApp is 10 Hz'
    'sineAmp',    1,      'single',  0,     1000,   'Sine amplitude'
    'redLedOn',   false,  'boolean', [],    [],     'Red LED on'
    'greenLedOn', true,   'boolean', [],    [],     'Green LED blinks at 1 Hz when true'
    'blueLedOn',  false,  'boolean', [],    [],     'Blue LED on'
    'pwm0FreqHz', 10000,  'uint32',  10000, 100000, 'J1-01 PA11 PWM0_A0 frequency (Hz)'
    'pwm0Duty',   0.5,    'single',  0,     1,      'J1-01 PA11 PWM0_A0 duty fraction'
    'pwm1FreqHz', 50000,  'uint32',  10000, 100000, 'J1-02 PA3 PWM0_B3 frequency (Hz)'
    'pwm1Duty',   0.5,    'single',  0,     1,      'J1-02 PA3 PWM0_B3 duty fraction'
    'pwm2FreqHz', 100000, 'uint32',  10000, 100000, 'J1-04 PA4 PWM1_A2 frequency (Hz)'
    'pwm2Duty',   0.5,    'single',  0,     1,      'J1-04 PA4 PWM1_A2 duty fraction'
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

% name, data type, description (all are XCP measurements / test points)
signals = {
    'sinePhase',  'single', 'Sine phase, 0..2*pi (rad)'
    'sineOut',    'single', 'sineAmp * sin(sinePhase)'
    'heartbeat',  'uint8',  'Heartbeat counter, +1 per second, wraps 255 to 0 (CAN 0x1A1)'
    'pwm0Status', 'uint8',  'PWM0_A0 driver status (0 = OK)'
    'pwm1Status', 'uint8',  'PWM0_B3 driver status (0 = OK)'
    'pwm2Status', 'uint8',  'PWM1_A2 driver status (0 = OK)'
    'greenLed',   'boolean', 'Green LED drive level, 1 Hz square wave while greenLedOn'
    };
for k = 1:size(signals, 1)
    s = Simulink.Signal;
    s.DataType = signals{k, 2};
    s.Description = signals{k, 3};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', signals{k, 1}, s);
end
end
