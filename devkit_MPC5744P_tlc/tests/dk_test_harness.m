function model = dk_test_harness(model, folder)
% Purpose: Build a multirate harness that links every core block from devkit_MPC5744P_tlc.
% Rationale: One model exercises all blocks through normal simulation and host SIL with the same
%   stimulus so traces and outputs can be compared sample by sample (ST-02, ST-03, SIL-003).
% Assumptions: devkit_MPC5744P_tlc is on the path and its MEX files are built.
% Reference: Req: ST-02, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: SIL-003, plans/20261222_125834_path-a-sfunction-tlc-target.md
if nargin < 1
    model = 'dk_tlc_harness';
end
validateattributes(model, {'char'}, {}, mfilename, 'model');
if nargin < 2
    folder = pwd;
end
validateattributes(folder, {'char'}, {}, mfilename, 'folder');
lib = 'devkit_MPC5744P_tlc';
load_system(lib);
if bdIsLoaded(model)
    close_system(model, 0);
end
new_system(model);
set_param(model, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '0.01', ...
    'StopTime', '0.2', 'SaveFormat', 'Array', 'SaveOutput', 'on', 'SaveTime', 'on', ...
    'SystemTargetFile', 'grt.tlc', 'MatFileLogging', 'on', 'GenerateReport', 'off', ...
    'GenCodeOnly', 'off', 'SignalLogging', 'off');
spec = { ...
    'SIUL2 Digital Output', {'pad', '10', 'sample_time', '0.01'}; ...
    'SIUL2 Digital Input', {'pad', '0', 'pull', '1', 'sample_time', '0.01'}; ...
    'Board RGB LED Channel', {'color', '1', 'sample_time', '0.02'}; ...
    'Board User Switch', {'sw', '0', 'sample_time', '0.01'}; ...
    'Board Potentiometer', {'sample_time', '0.02'}; ...
    'ADC Single Conversion', {'module', '0', 'channel', '3', 'sample_time', '0.02'}; ...
    'PIT Channel Counter', {'channel', '1', 'period_ticks', '500', 'sample_time', '0.01'}; ...
    'STM Free-running Counter', {'sample_time', '0.01'}; ...
    'FlexCAN Transmit', {'module', '1', 'id', '256', 'dlc', '2', 'sample_time', '0.02'}; ...
    'FlexCAN Receive', {'module', '0', 'id', '291', 'id_mask', '2047', 'sample_time', '0.01'}; ...
    'LINFlexD UART Transmit', {'instance', '1', 'sample_time', '0.01'}; ...
    'LINFlexD UART Receive', {'instance', '1', 'sample_time', '0.01'}};
outIdx = 0;
for k = 1:size(spec, 1)
    dst = sprintf('%s/B%02d', model, k);
    h = add_block([lib '/' spec{k, 1}], dst, 'Position', [300, 80 * k, 420, 80 * k + 50]);
    dk_set_params(h, spec{k, 2}{:});
    ph = get_param(h, 'PortHandles');
    for i = 1:numel(ph.Inport)
        src = add_block('simulink/Sources/Counter Free-Running', sprintf('%s/In%02d_%d', model, k, i), ...
            'Position', [120, 80 * k + 25 * (i - 1), 160, 80 * k + 25 * (i - 1) + 20], ...
            'NumBits', '8', 'tsamp', spec{k, 2}{end});
        conv = add_block('simulink/Signal Attributes/Data Type Conversion', sprintf('%s/Cv%02d_%d', model, k, i), ...
            'Position', [190, 80 * k + 25 * (i - 1), 230, 80 * k + 25 * (i - 1) + 20]);
        dt = dk_input_type(spec{k, 1}, i);
        set_param(conv, 'OutDataTypeStr', dt);
        add_line(model, [get_param(src, 'Name') '/1'], [get_param(conv, 'Name') '/1']);
        if any(strcmp(spec{k, 1}, {'FlexCAN Transmit', 'LINFlexD UART Transmit'})) && i == 1
            mux = add_block('simulink/Signal Routing/Mux', sprintf('%s/Mx%02d', model, k), 'Inputs', '8', ...
                'Position', [250, 80 * k, 255, 80 * k + 50]);
            for j = 1:8
                add_line(model, [get_param(conv, 'Name') '/1'], [get_param(mux, 'Name') '/' num2str(j)]);
            end
            add_line(model, [get_param(mux, 'Name') '/1'], sprintf('B%02d/%d', k, i));
        else
            add_line(model, [get_param(conv, 'Name') '/1'], sprintf('B%02d/%d', k, i));
        end
    end
    for o = 1:numel(ph.Outport)
        outIdx = outIdx + 1;
        cv = add_block('simulink/Signal Attributes/Data Type Conversion', sprintf('%s/Oc%02d_%d', model, k, o), ...
            'OutDataTypeStr', 'double', 'Position', [470, 80 * k + 20 * (o - 1), 500, 80 * k + 20 * (o - 1) + 15]);
        add_line(model, sprintf('B%02d/%d', k, o), [get_param(cv, 'Name') '/1']);
        sel = cv;
        if any(strcmp(spec{k, 1}, {'FlexCAN Receive', 'LINFlexD UART Receive'})) && o == 1
            sel = add_block('simulink/Signal Routing/Selector', sprintf('%s/Se%02d', model, k), ...
                'InputPortWidth', '8', 'IndexParamArray', {'1'}, 'Indices', '1', ...
                'Position', [520, 80 * k, 540, 80 * k + 15]);
            add_line(model, [get_param(cv, 'Name') '/1'], [get_param(sel, 'Name') '/1']);
        end
        op = add_block('simulink/Sinks/Out1', sprintf('%s/Y%02d', model, outIdx), ...
            'Position', [580, 80 * k + 20 * (o - 1), 600, 80 * k + 20 * (o - 1) + 15]);
        add_line(model, [get_param(sel, 'Name') '/1'], [get_param(op, 'Name') '/1']);
    end
end
% Module settings for the CAN modules, the UART and the ADCs used above (HW-01-6); config blocks have no ports.
add_block([lib '/FlexCAN Config'], [model '/Can0Config'], 'Position', [700 80 840 130], ...
    'module', 'FlexCAN_0 (PB0 TX, PB1 RX)');
add_block([lib '/FlexCAN Config'], [model '/Can1Config'], 'Position', [700 160 840 210], ...
    'module', 'FlexCAN_1 (PA14 TX, PA15 RX)');
add_block([lib '/UART Config'], [model '/UartConfig'], 'Position', [700 240 840 290]);
% ADC_0 (ADC Single Conversion) and ADC_1 (potentiometer) take clock, sample phase and alignment
% from their ADC Config blocks (HW-03-2).
add_block([lib '/ADC Config'], [model '/Adc0Config'], 'Position', [700 320 840 370], 'module', 'ADC_0');
add_block([lib '/ADC Config'], [model '/Adc1Config'], 'Position', [700 400 840 450], 'module', 'ADC_1');
save_system(model, fullfile(folder, [model '.slx']));
end

function dt = dk_input_type(title, port)
switch title
    case {'SIUL2 Digital Output', 'Board RGB LED Channel'}
        dt = 'boolean';
    otherwise
        dt = 'uint8';
end
if strcmp(title, 'LINFlexD UART Transmit') && port == 2
    dt = 'uint8';
end
end
