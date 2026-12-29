function file = build_example(outDir)
% Purpose: Generate the Path B example model used for PK-02 and as the shape
%   of the VT-04 integrated demonstration.
% Rationale: Potentiometer through a tunable gain Kp (Simulink.Parameter) to the
%   red LED threshold, the user switch to the green LED, and the scaled value
%   on CAN. The gain output is a test point for XCP measurement. The model is
%   generated so it stays consistent with the library.
% Reference: Req: PK-02, VT-04, LIB-001, plans/20261222_125823_path-b-system-object-target.md
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
if nargin < 1
    outDir = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'examples');
end
m = 'devkit_MPC5744P_coder_demo';
if bdIsLoaded(m)
    close_system(m, 0);
end
new_system(m);
closer = onCleanup(@() close_system(m, 0));
try
    cs = devkit_MPC5744P_coder.targetConfig('Runtime', 'freertos', 'Memory', 'flash');
    attachConfigSet(m, cs, true);
    setActiveConfigSet(m, cs.Name);
catch err
    warning('devkit_MPC5744P:target:setting', ...
        'Example %s keeps the default target: %s', m, err.message);
end
load_system('devkit_MPC5744P_coder');
L = 'devkit_MPC5744P_coder/';
add_block([L 'Board Potentiometer'], [m '/Pot'], 'Position', [40 40 140 80]);
add_block('simulink/Signal Attributes/Data Type Conversion', [m '/ToSingle'], 'OutDataTypeStr', 'single', 'Position', [180 45 240 75]);
add_block('simulink/Math Operations/Gain', [m '/Gain'], 'Gain', 'Kp', 'Position', [280 45 330 75]);
add_block('simulink/Logic and Bit Operations/Compare To Constant', [m '/Above'], 'relop', '>', 'const', '2048', 'Position', [380 45 440 75]);
add_block([L 'Board RGB LED Channel'], [m '/Red'], 'color', 'Red', 'Position', [500 40 600 80]);
add_block([L 'Board User Switch'], [m '/SW1'], 'sw', 'SW1', 'Position', [40 140 140 180]);
add_block([L 'Board RGB LED Channel'], [m '/Green'], 'color', 'Green', 'Position', [500 140 600 180]);
add_block('simulink/Signal Attributes/Data Type Conversion', [m '/ToU8'], 'OutDataTypeStr', 'uint8', 'SaturateOnIntegerOverflow', 'on', 'Position', [380 230 440 260]);
add_block('simulink/Math Operations/Matrix Concatenate', [m '/Pack'], 'NumInputs', '2', 'ConcatenateDimension', '1', 'Position', [460 225 480 300]);
add_block('simulink/Sources/Constant', [m '/Pad'], 'Value', 'zeros(7,1,''uint8'')', 'Position', [380 280 440 300]);
add_block([L 'FlexCAN Transmit'], [m '/CanTx'], 'id', '''0x100''', 'dlc', '1 bytes', 'Position', [520 240 620 360]);
add_block('simulink/Sinks/Terminator', [m '/Term'], 'Position', [660 290 680 310]);
add_line(m, 'Pot/1', 'ToSingle/1');
add_line(m, 'ToSingle/1', 'Gain/1');
add_line(m, 'Gain/1', 'Above/1');
add_line(m, 'Above/1', 'Red/1');
add_line(m, 'SW1/1', 'Green/1');
add_line(m, 'Gain/1', 'ToU8/1');
add_line(m, 'ToU8/1', 'Pack/1');
add_line(m, 'Pad/1', 'Pack/2');
add_line(m, 'Pack/1', 'CanTx/1');
add_line(m, 'CanTx/1', 'Term/1');
ph = get_param([m '/Gain'], 'PortHandles');
set_param(ph.Outport(1), 'TestPoint', 'on', 'Name', 'scaledPot');
% Kp lives in the base workspace from PreLoadFcn: R2018b cannot load a
% Simulink.Parameter saved in a newer model workspace.
set_param(m, 'PreLoadFcn', ['Kp = Simulink.Parameter(single(1)); ' ...
    'Kp.StorageClass = ''ExportedGlobal'';']);
evalin('base', get_param(m, 'PreLoadFcn'));
set_param(m, 'Solver', 'FixedStepDiscrete', 'FixedStep', '0.01', 'StopTime', '1');
if ~isfolder(outDir)
    mkdir(outDir);
end
file = fullfile(outDir, [m '.slx']);
save_for_release(m, file);
end
