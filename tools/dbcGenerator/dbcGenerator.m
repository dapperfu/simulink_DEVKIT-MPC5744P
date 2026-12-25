function file = dbcGenerator(model, file)
% dbcGenerator Write a CAN DBC file from a model's CAN Transmit, CAN Receive
%   and XCP Server on CAN blocks.
%   FILE = dbcGenerator(MODEL) writes <build dir>/<MODEL>.dbc.
%   FILE = dbcGenerator(MODEL, FILE) writes FILE.
%
% Purpose: Describe every CAN frame the firmware uses, so a bus tool decodes
%   it without hand-written DBC files.
% Rationale: Path A (S-Function sfun_dk5744p_can_transmit / can_receive /
%   xcp_can) and Path B (MATLAB System CanTransmit / CanReceive / XcpCan)
%   expose the same mask parameters, so one reader serves both.
%   The line into a transmit block's data port names the message. When that line
%   comes from a Mux, Concatenate, Bus Creator or Byte Pack, each named
%   input is one signal, packed Intel (little endian) in port order with
%   byte alignment 1. An input built by Bitwise OR, an all-plus Sum, a
%   left shift or a power-of-two Gain is bit packed: it is traced back
%   to each leaf bit, which shall be named, and placed at its shifted
%   offset inside that input's bytes. Any other source gives one signal per element of
%   the named line (<name>_<k> for a vector). A packer input driven by a Constant block
%   is padding: it fills the block's fixed 8-byte input past the DLC and is not a signal.
%   A receive frame is named from the data output line and is always DLC 8.
%   XCP CRO and DTO are 8-byte frames with one opaque 64-bit signal.
% Assumptions: Called from dk_add_runtime (PostCodeGenCommand) while the
%   model is compiled; called alone it compiles the model itself.
% Constraints: Fails (devkit_MPC5744P:dbc:*) on an unnamed or invalid
%   signal name, a layout longer than the DLC, a duplicate identifier,
%   a received ID that is also transmitted, or a data type DBC cannot describe.
% Reference: plans/20261224_110320_dbc-generator.md
% Reference: Req: IRS009, plans/20261225_014957_library-tofix-closeout.md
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
messages = collectMessages(model);
checkIds(messages);
writeDbc(file, model, messages);
end

function messages = collectMessages(model)
% Transmit frames, then receive frames, then XCP CRO/DTO, each group sorted by path.
messages = emptyMessages();
for b = transmitBlocks(model)'
    messages(end + 1) = readMessage(b{1}); %#ok<AGROW> one frame per CAN block; few frames.
end
for b = receiveBlocks(model)'
    messages(end + 1) = readReceive(b{1}); %#ok<AGROW> one frame per CAN block; few frames.
end
for b = xcpCanBlocks(model)'
    pair = readXcp(b{1});
    messages(end + 1) = pair(1); %#ok<AGROW> CRO then DTO.
    messages(end + 1) = pair(2); %#ok<AGROW>
end
end

function messages = emptyMessages()
messages = struct('block', {}, 'module', {}, 'id', {}, 'extended', {}, 'dlc', {}, ...
    'name', {}, 'signals', {}, 'dir', {});
end

function blocks = transmitBlocks(model)
% Path A and Path B CAN Transmit blocks, sorted by path for a stable file.
opts = {'LookUnderMasks', 'all', 'FollowLinks', 'on'};
a = find_system(model, opts{:}, 'BlockType', 'S-Function', ...
    'FunctionName', 'sfun_dk5744p_can_transmit');
b = find_system(model, opts{:}, 'BlockType', 'MATLABSystem', ...
    'System', 'devkit_MPC5744P_coder.CanTransmit');
% The Path A S-Function carries the mask itself, so it is read directly.
blocks = sort([a; b]);
end

function blocks = receiveBlocks(model)
% Path A and Path B CAN Receive blocks, sorted by path for a stable file.
% Reference: Req: IRS009, plans/20261225_014957_library-tofix-closeout.md
opts = {'LookUnderMasks', 'all', 'FollowLinks', 'on'};
a = find_system(model, opts{:}, 'BlockType', 'S-Function', ...
    'FunctionName', 'sfun_dk5744p_can_receive');
b = find_system(model, opts{:}, 'BlockType', 'MATLABSystem', ...
    'System', 'devkit_MPC5744P_coder.CanReceive');
blocks = sort([a; b]);
end

function blocks = xcpCanBlocks(model)
% Path A and Path B XCP Server on CAN blocks, sorted by path for a stable file.
% Reference: Req: IRS009, plans/20261225_014957_library-tofix-closeout.md
opts = {'LookUnderMasks', 'all', 'FollowLinks', 'on'};
a = find_system(model, opts{:}, 'BlockType', 'S-Function', ...
    'FunctionName', 'sfun_dk5744p_xcp_can');
b = find_system(model, opts{:}, 'BlockType', 'MATLABSystem', ...
    'System', 'devkit_MPC5744P_coder.XcpCan');
blocks = sort([a; b]);
end

function msg = readMessage(block)
% One frame: identifier, DLC, module and its signals.
msg.block = block;
msg.module = get_param(block, 'module');
msg.id = double(slResolve(get_param(block, 'id'), block));
msg.extended = startsWith(get_param(block, 'extended'), 'Extended');
msg.dlc = sscanf(get_param(block, 'dlc'), '%d');
msg.dir = 'tx';
ph = get_param(block, 'PortHandles');
line = get_param(ph.Inport(1), 'Line');
if line == -1
    error('devkit_MPC5744P:dbc:unconnected', 'CAN Transmit %s has no data input.', block);
end
msg.name = lineName(line, block);
src = get_param(line, 'SrcBlockHandle');
msg.signals = [];
bits = 0;
used = 0;
if isPacker(src)
    sph = get_param(src, 'PortHandles');
    for k = 1:numel(sph.Inport)
        in = inputLine(sph.Inport(k), block);
        if isPadding(in)
            % Reference: Req: IRS009, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
            bits = bits + 8 * get_param(get_param(in, 'SrcPortHandle'), 'CompiledPortWidth');
            continue
        elseif isBitPacked(in)
            [sigs, width] = bitFields(in, block);
            sigs = shift(sigs, bits);
        else
            sigs = signalsOf(lineName(in, block), get_param(in, 'SrcPortHandle'), block);
            [sigs, width] = sequential(sigs, 0);
            sigs = shift(sigs, bits);
        end
        msg.signals = [msg.signals, sigs];
        bits = bits + width;
        used = bits;
    end
else
    [msg.signals, used] = sequential(signalsOf(msg.name, get_param(line, 'SrcPortHandle'), block), 0);
end
if used > 8 * msg.dlc
    error('devkit_MPC5744P:dbc:overflow', '%s packs %d bytes into %s, whose DLC is %d.', ...
        msg.name, used / 8, block, msg.dlc);
end
end

function msg = readReceive(block)
% One received frame: identifier from the mask, signals from the data output line.
% Reference: Req: IRS009, plans/20261225_014957_library-tofix-closeout.md
msg.block = block;
msg.module = get_param(block, 'module');
msg.id = double(slResolve(get_param(block, 'id'), block));
msg.extended = startsWith(get_param(block, 'extended'), 'Extended');
msg.dlc = 8;
msg.dir = 'rx';
ph = get_param(block, 'PortHandles');
line = get_param(ph.Outport(1), 'Line');
if line == -1
    error('devkit_MPC5744P:dbc:unconnected', 'CAN Receive %s has no data output.', block);
end
msg.name = lineName(line, block);
msg.signals = sequential(signalsOf(msg.name, ph.Outport(1), block), 0);
end

function pair = readXcp(block)
% CRO (received) and DTO (transmitted) frames of one XCP Server on CAN block.
% Reference: Req: IRS009, plans/20261225_014957_library-tofix-closeout.md
module = get_param(block, 'module');
extended = startsWith(get_param(block, 'extended'), 'Extended');
cro = double(slResolve(get_param(block, 'cro_id'), block));
dto = double(slResolve(get_param(block, 'dto_id'), block));
pair = emptyMessages();
pair(1) = xcpFrame(block, module, cro, extended, 'XCP_CRO', 'XCP_CRO', 'rx');
pair(2) = xcpFrame(block, module, dto, extended, 'XCP_DTO', 'XCP_DTO', 'tx');
end

function msg = xcpFrame(block, module, id, extended, name, signal, dir)
% One 8-byte XCP frame with a single opaque 64-bit payload.
msg.block = block;
msg.module = module;
msg.id = id;
msg.extended = extended;
msg.dlc = 8;
msg.name = name;
msg.dir = dir;
msg.signals = struct('name', signal, 'bits', 64, 'signed', false, 'float', false, ...
    'type', 'uint64', 'start', 0);
end

function [sigs, bits] = sequential(sigs, bits)
% Lay whole signals one after another from bit BITS; BITS returns the end.
for k = 1:numel(sigs)
    sigs(k).start = bits;
    bits = bits + sigs(k).bits;
end
end

function sigs = shift(sigs, bits)
% Move bit fields by BITS, the start of their packed container.
for k = 1:numel(sigs)
    sigs(k).start = sigs(k).start + bits;
end
end

function line = inputLine(port, block)
% The line into an input port, which must be connected.
line = get_param(port, 'Line');
if line == -1
    error('devkit_MPC5744P:dbc:unconnected', 'Input %d of %s (feeding %s) is not connected.', ...
        get_param(port, 'PortNumber'), getfullname(get_param(port, 'Parent')), block);
end
end

function tf = isBitPacked(line)
% True when the line is built by OR, add, shift or scale of other signals.
h = get_param(line, 'SrcBlockHandle');
[kind, ~] = bitStage(h);
while strcmp(kind, 'pass')
    ph = get_param(h, 'PortHandles');
    in = get_param(ph.Inport(1), 'Line');
    if in == -1
        break
    end
    h = get_param(in, 'SrcBlockHandle');
    [kind, ~] = bitStage(h);
end
tf = any(strcmp(kind, {'branch', 'shift'}));
end

function [kind, n] = bitStage(h)
% How a block moves bits: branch (OR, all-plus Sum), shift by N (left
% shift, power-of-two gain), pass (type conversion) or leaf.
% Reference: plans/20261224_110320_dbc-generator.md
n = 0;
kind = 'leaf';
switch get_param(h, 'BlockType')
    case 'S-Function'
        if strcmp(get_param(h, 'Mask'), 'on') && strcmp(get_param(h, 'MaskType'), 'Bitwise Operator') ...
                && strcmp(get_param(h, 'logicop'), 'OR') && strcmp(get_param(h, 'UseBitMask'), 'off')
            kind = 'branch';
        end
    case 'Sum'
        signs = regexprep(get_param(h, 'Inputs'), '\|', '');
        if all(signs == '+') || ~isempty(regexp(signs, '^\d+$', 'once'))
            kind = 'branch';
        end
    case 'ArithShift'
        % Bidirectional (the default) shifts left for a positive count.
        n = double(slResolve(get_param(h, 'BitShiftNumber'), h));
        if strcmp(get_param(h, 'BitShiftNumberSource'), 'Dialog') && isscalar(n) && n >= 0 ...
                && any(strcmp(get_param(h, 'BitShiftDirection'), {'Left', 'Bidirectional'}))
            kind = 'shift';
        end
    case 'Gain'
        g = double(slResolve(get_param(h, 'Gain'), h));
        if isscalar(g) && g >= 1 && log2(g) == round(log2(g))
            kind = 'shift';
            n = log2(g);
        end
    case 'DataTypeConversion'
        kind = 'pass';
end
end

function [sigs, width] = bitFields(line, block)
% One signal per named leaf bit of a bit-packed container line, with its
% bit offset inside the container; WIDTH is the container's size in bits.
width = typeInfo(get_param(get_param(line, 'SrcPortHandle'), 'CompiledPortDataType'), ...
    get_param(line, 'Name'), block);
leaves = walkBits(line, 0, block, struct('name', {}, 'type', {}, 'offset', {}));
[~, order] = sort([leaves.offset]);
leaves = leaves(order);
sigs = struct('name', {}, 'bits', {}, 'signed', {}, 'float', {}, 'type', {}, 'start', {});
for k = 1:numel(leaves)
    leaf = leaves(k);
    [bits, signed, float] = typeInfo(leaf.type, leaf.name, block);
    if float
        error('devkit_MPC5744P:dbc:type', 'Bit field %s into %s is %s; bit fields must be integer or boolean.', ...
            leaf.name, block, leaf.type);
    end
    if strcmp(leaf.type, 'boolean')
        bits = 1;
    end
    limit = width;
    if k < numel(leaves)
        limit = leaves(k + 1).offset;
        if limit == leaf.offset
            error('devkit_MPC5744P:dbc:bitOverlap', 'Bit fields %s and %s into %s both start at bit %d.', ...
                leaf.name, leaves(k + 1).name, block, leaf.offset);
        end
    end
    if leaf.offset >= width
        error('devkit_MPC5744P:dbc:overflow', 'Bit field %s into %s starts at bit %d of a %d-bit container.', ...
            leaf.name, block, leaf.offset, width);
    end
    bits = min(bits, limit - leaf.offset);
    sigs(k) = struct('name', leaf.name, 'bits', bits, 'signed', signed, 'float', false, ...
        'type', leaf.type, 'start', leaf.offset);
end
end

function leaves = walkBits(line, offset, block, leaves)
% Follow LINE upstream through OR, add, shift, gain and conversion blocks,
% adding each named leaf line with its accumulated bit offset.
h = get_param(line, 'SrcBlockHandle');
[kind, n] = bitStage(h);
if strcmp(kind, 'leaf')
    name = lineName(line, block, 'devkit_MPC5744P:dbc:unnamedBit');
    type = get_param(get_param(line, 'SrcPortHandle'), 'CompiledPortDataType');
    leaves(end + 1) = struct('name', name, 'type', type, 'offset', offset);
    return
end
ph = get_param(h, 'PortHandles');
for k = 1:numel(ph.Inport)
    leaves = walkBits(inputLine(ph.Inport(k), block), offset + n, block, leaves);
end
end

function name = lineName(line, block, id)
% The line's own name, which must be a DBC identifier.
if nargin < 3
    id = 'devkit_MPC5744P:dbc:unnamedSignal';
end
name = get_param(line, 'Name');
src = getfullname(get_param(line, 'SrcBlockHandle'));
if isempty(name)
    what = 'signal';
    if endsWith(id, 'unnamedBit')
        what = 'bit packed';
    end
    error(id, 'The %s from %s at CAN block %s has no name. Name the line; it becomes the DBC name.', ...
        what, src, block);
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
dims = get_param(port, 'CompiledPortDimensions');
% CompiledPortDimensions is [number of dimensions, size of each].
width = prod(dims(2:end));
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
% A received ID that is also transmitted is an error (IRS009).
% Reference: Req: IRS009, plans/20261225_014957_library-tofix-closeout.md
if isempty(messages)
    return
end
ids = [messages.id] + 2^31 * [messages.extended];
[~, first] = unique(ids, 'stable');
dup = setdiff(1:numel(ids), first);
if ~isempty(dup)
    other = messages(find(ids == ids(dup(1)), 1));
    error('devkit_MPC5744P:dbc:duplicateId', 'CAN ID 0x%X is used by both %s and %s.', ...
        messages(dup(1)).id, other.block, messages(dup(1)).block);
end
tx = ids(strcmp({messages.dir}, 'tx'));
rx = ids(strcmp({messages.dir}, 'rx'));
clash = intersect(tx, rx);
if ~isempty(clash)
    error('devkit_MPC5744P:dbc:rxTxId', 'CAN ID 0x%X is both received and transmitted.', ...
        messages(find(ids == clash(1), 1)).id);
end
names = {messages.name};
[~, first] = unique(names, 'stable');
dup = setdiff(1:numel(names), first);
if ~isempty(dup)
    error('devkit_MPC5744P:dbc:duplicateName', 'Message name %s is used by more than one CAN block.', ...
        names{dup(1)});
end
end

function writeDbc(file, model, messages)
% The DBC text: header, one BO_ per frame with its SG_ lines, comments, float types.
node = 'DK5744P';
out = {'VERSION ""', '', 'NS_ :', '    CM_', '    SIG_VALTYPE_', '', 'BS_:', '', ['BU_: ' node], ''};
comments = {sprintf('CM_ "Generated by dbcGenerator from %s. Do not edit.";', model)};
valtypes = {};
for m = messages(:)'
    id = m.id + 2^31 * m.extended;
    if strcmp(m.dir, 'rx')
        sender = 'Vector__XXX';
        receiver = node;
    else
        sender = node;
        receiver = 'Vector__XXX';
    end
    out{end + 1} = sprintf('BO_ %d %s: %d %s', id, m.name, m.dlc, sender); %#ok<AGROW> few frames.
    for s = m.signals
        [lo, hi] = limits(s);
        out{end + 1} = sprintf(' SG_ %s : %d|%d@1%s (1,0) [%s|%s] "" %s', ...
            s.name, s.start, s.bits, sign(s), lo, hi, receiver); %#ok<AGROW>
        if s.float
            valtypes{end + 1} = sprintf('SIG_VALTYPE_ %d %s : %d;', id, s.name, 1 + (s.bits == 64)); %#ok<AGROW>
        end
    end
    out{end + 1} = ''; %#ok<AGROW>
    if startsWith(m.name, 'XCP_')
        comments{end + 1} = sprintf('CM_ BO_ %d "XCP protocol payload on %s (%s)";', ...
            id, m.module, strrep(m.block, '"', '''')); %#ok<AGROW>
    else
        comments{end + 1} = sprintf('CM_ BO_ %d "%s on %s";', id, strrep(m.block, '"', ''''), m.module); %#ok<AGROW>
    end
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
elseif s.bits == 64
    lo = '0'; hi = '18446744073709551615';
else
    lo = '0'; hi = sprintf('%d', 2^s.bits - 1);
end
end

function tf = isPadding(line)
% True when a Constant block drives the line: bytes after the last signal, not sent past the DLC.
tf = strcmp(get_param(get_param(line, 'SrcBlockHandle'), 'BlockType'), 'Constant');
end
