function file = dbcGenerator(model, file)
% dbcGenerator Write a CAN DBC file from a model's CAN Transmit blocks.
%   FILE = dbcGenerator(MODEL) writes <build dir>/<MODEL>.dbc.
%   FILE = dbcGenerator(MODEL, FILE) writes FILE.
%
% Purpose: Describe every frame the firmware sends, so a bus tool decodes
%   it without hand-written DBC files.
% Rationale: Path A (S-Function sfun_dk5744p_can_transmit) and Path B
%   (MATLAB System devkit_MPC5744P_coder.CanTransmit) expose the same mask
%   parameters (module, id, extended, dlc), so one reader serves both.
%   The line into a block's data port names the message. When that line
%   comes from a Mux, Concatenate, Bus Creator or Byte Pack, each named
%   input is one signal, packed Intel (little endian) in port order with
%   byte alignment 1. Any other source gives one signal per element of
%   the named line (<name>_<k> for a vector).
% Assumptions: Called from dk_add_runtime (PostCodeGenCommand) while the
%   model is compiled; called alone it compiles the model itself.
% Constraints: Fails (devkit_MPC5744P:dbc:*) on an unnamed or invalid
%   signal name, a layout longer than the DLC, a duplicate identifier or
%   a data type DBC cannot describe.
% Reference: plans/20261224_110320_dbc-generator.md
arguments
    model (1, :) char
    file (1, :) char = ''
end
load_system(model);
if isempty(file)
    file = fullfile(RTW.getBuildDir(model).BuildDirectory, [model '.dbc']);
end
if strcmp(get_param(model, 'SimulationStatus'), 'stopped')
    feval(model, [], [], [], 'compile');
    cleanup = onCleanup(@() feval(model, [], [], [], 'term'));
end
messages = cellfun(@readMessage, transmitBlocks(model));
checkIds(messages);
writeDbc(file, model, messages);
end

function blocks = transmitBlocks(model)
% Path A and Path B CAN Transmit blocks, sorted by path for a stable file.
opts = {'LookUnderMasks', 'all', 'FollowLinks', 'on'};
a = find_system(model, opts{:}, 'BlockType', 'S-Function', ...
    'FunctionName', 'sfun_dk5744p_can_transmit');
b = find_system(model, opts{:}, 'BlockType', 'MATLABSystem', ...
    'System', 'devkit_MPC5744P_coder.CanTransmit');
% The Path A S-Function sits under its masked subsystem; read the mask.
a = cellfun(@(p) get_param(p, 'Parent'), a, 'UniformOutput', false);
blocks = sort([a; b]);
end

function msg = readMessage(block)
% One frame: identifier, DLC, module and its signals.
msg.block = block;
msg.module = get_param(block, 'module');
msg.id = double(slResolve(get_param(block, 'id'), block));
msg.extended = startsWith(get_param(block, 'extended'), 'Extended');
msg.dlc = sscanf(get_param(block, 'dlc'), '%d');
ph = get_param(dataPortBlock(block), 'PortHandles');
line = get_param(ph.Inport(1), 'Line');
if line == -1
    error('devkit_MPC5744P:dbc:unconnected', 'CAN Transmit %s has no data input.', block);
end
msg.name = lineName(line, block);
src = get_param(line, 'SrcBlockHandle');
if isPacker(src)
    sph = get_param(src, 'PortHandles');
    msg.signals = [];
    for k = 1:numel(sph.Inport)
        in = get_param(sph.Inport(k), 'Line');
        if in == -1
            error('devkit_MPC5744P:dbc:unconnected', 'Input %d of %s (feeding %s) is not connected.', ...
                k, getfullname(src), block);
        end
        msg.signals = [msg.signals, signalsOf(lineName(in, block), get_param(in, 'SrcPortHandle'), block)];
    end
else
    msg.signals = signalsOf(msg.name, get_param(line, 'SrcPortHandle'), block);
end
bits = 0;
for k = 1:numel(msg.signals)
    msg.signals(k).start = bits;
    bits = bits + msg.signals(k).bits;
end
if bits > 8 * msg.dlc
    error('devkit_MPC5744P:dbc:overflow', '%s packs %d bytes into %s, whose DLC is %d.', ...
        msg.name, bits / 8, block, msg.dlc);
end
end

function b = dataPortBlock(block)
% The block whose input port 1 is the data port (the S-Function under a Path A mask).
if strcmp(get_param(block, 'BlockType'), 'SubSystem')
    s = find_system(block, 'LookUnderMasks', 'all', 'FollowLinks', 'on', 'SearchDepth', 1, ...
        'BlockType', 'S-Function', 'FunctionName', 'sfun_dk5744p_can_transmit');
    b = s{1};
else
    b = block;
end
end

function name = lineName(line, block)
% The line's own name, which must be a DBC identifier.
name = get_param(line, 'Name');
src = getfullname(get_param(line, 'SrcBlockHandle'));
if isempty(name)
    error('devkit_MPC5744P:dbc:unnamedSignal', ...
        'The signal from %s into CAN Transmit %s has no name. Name the line; it becomes the DBC name.', ...
        src, block);
end
if isempty(regexp(name, '^[A-Za-z_][A-Za-z0-9_]*$', 'once'))
    error('devkit_MPC5744P:dbc:badName', ...
        'Signal name "%s" (from %s into %s) is not a DBC identifier: use letters, digits and _.', ...
        name, src, block);
end
end

function tf = isPacker(h)
% Blocks whose inputs are laid out one after another in the data bytes.
type = get_param(h, 'BlockType');
tf = any(strcmp(type, {'Mux', 'Concatenate', 'BusCreator'}));
if ~tf && strcmp(get_param(h, 'Mask'), 'on')
    tf = contains(get_param(h, 'MaskType'), 'Byte Pack', 'IgnoreCase', true);
end
end

function sigs = signalsOf(name, port, block)
% One signal per element of the compiled signal on PORT.
type = get_param(port, 'CompiledPortDataType');
width = prod(get_param(port, 'CompiledPortDimensions'));
width = max(width(end), 1);
[bits, signed, float] = typeInfo(type, name, block);
sigs = struct('name', {}, 'bits', {}, 'signed', {}, 'float', {}, 'type', {}, 'start', {});
for k = 1:width
    n = name;
    if width > 1
        n = sprintf('%s_%d', name, k - 1);
    end
    sigs(k) = struct('name', n, 'bits', bits, 'signed', signed, 'float', float, 'type', type, 'start', 0);
end
end

function [bits, signed, float] = typeInfo(type, name, block)
% Size in bits and kind of a built-in data type.
table = {'boolean', 8, false, false; 'uint8', 8, false, false; 'int8', 8, true, false; ...
    'uint16', 16, false, false; 'int16', 16, true, false; 'uint32', 32, false, false; ...
    'int32', 32, true, false; 'single', 32, true, true; 'double', 64, true, true};
row = find(strcmp(table(:, 1), type), 1);
if isempty(row)
    error('devkit_MPC5744P:dbc:type', ...
        'Signal %s into %s has data type %s; use a built-in integer, boolean, single or double.', ...
        name, block, type);
end
[bits, signed, float] = table{row, 2:4};
end

function checkIds(messages)
% Each identifier once: a DBC cannot describe one ID with two layouts.
ids = [messages.id] + 2^31 * [messages.extended];
[~, first] = unique(ids, 'stable');
dup = setdiff(1:numel(ids), first);
if ~isempty(dup)
    other = messages(find(ids == ids(dup(1)), 1));
    error('devkit_MPC5744P:dbc:duplicateId', 'CAN ID 0x%X is sent by both %s and %s.', ...
        messages(dup(1)).id, other.block, messages(dup(1)).block);
end
names = {messages.name};
[~, first] = unique(names, 'stable');
dup = setdiff(1:numel(names), first);
if ~isempty(dup)
    error('devkit_MPC5744P:dbc:duplicateName', 'Message name %s is used by more than one CAN Transmit block.', ...
        names{dup(1)});
end
end

function writeDbc(file, model, messages)
% The DBC text: header, one BO_ per frame with its SG_ lines, comments, float types.
node = 'DK5744P';
out = {'VERSION ""', '', 'NS_ :', '    CM_', '    SIG_VALTYPE_', '', 'BS_:', '', ['BU_: ' node], ''};
comments = {sprintf('CM_ "Generated by dbcGenerator from %s. Do not edit.";', model)};
valtypes = {};
for m = messages
    id = m.id + 2^31 * m.extended;
    out{end + 1} = sprintf('BO_ %d %s: %d %s', id, m.name, m.dlc, node); %#ok<AGROW> few frames.
    for s = m.signals
        [lo, hi] = limits(s);
        out{end + 1} = sprintf(' SG_ %s : %d|%d@1%s (1,0) [%s|%s] "" Vector__XXX', ...
            s.name, s.start, s.bits, sign(s), lo, hi); %#ok<AGROW>
        if s.float
            valtypes{end + 1} = sprintf('SIG_VALTYPE_ %d %s : %d;', id, s.name, 1 + (s.bits == 64)); %#ok<AGROW>
        end
    end
    out{end + 1} = ''; %#ok<AGROW>
    comments{end + 1} = sprintf('CM_ BO_ %d "%s on %s";', id, strrep(m.block, '"', ''''), m.module); %#ok<AGROW>
end
text = strjoin([out, comments, {''}, valtypes, {''}], newline);
fid = fopen(file, 'w');
if fid < 0
    error('devkit_MPC5744P:dbc:write', 'Cannot write %s.', file);
end
closer = onCleanup(@() fclose(fid));
fwrite(fid, text);
end

function c = sign(s)
c = '+';
if s.signed
    c = '-';
end
end

function [lo, hi] = limits(s)
% Physical range of a raw signal with factor 1 and offset 0.
if s.float
    lo = '0'; hi = '0';
elseif strcmp(s.type, 'boolean')
    lo = '0'; hi = '1';
elseif s.signed
    lo = sprintf('%d', -2^(s.bits - 1)); hi = sprintf('%d', 2^(s.bits - 1) - 1);
else
    lo = '0'; hi = sprintf('%d', 2^s.bits - 1);
end
end
