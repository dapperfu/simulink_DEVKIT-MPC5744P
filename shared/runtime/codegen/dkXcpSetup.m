function files = dkXcpSetup(model, outDir)
% Purpose: Write a model's XCP setup files: one manifest per XCP server block
%   (<model>_xcp_<transport>.json) and a connection summary for the XCP tool
%   (<model>_xcp_connection.md).
% Rationale: Shared by both libraries so the tlc and coder outputs are described
%   the same way. Objects come from dkXcpObjects (Simulink.Parameter is a
%   calibration, Simulink.Signal a measurement), the same list the code
%   wrapper uses. Transport settings are read from the XCP server blocks, and
%   addresses, types, sizes and DAQ events from <model>.a2l, which xcp-a2l resolves
%   against the linked ELF (XCP-010), so nothing here is hand-edited (XCP-003).
% Assumptions: The model and its .a2l/.elf sit in the same folder; the target
%   build has run. Without an A2L, address, type and size stay PENDING.
% Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
% Reference: Req: XCP-003, XCP-009, XCP-013, plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md
arguments
    model (1,:) char
    outDir (1,:) char = ''
end
if ~bdIsLoaded(model)
    load_system(model);
end
here = fileparts(get_param(model, 'FileName'));
if isempty(outDir)
    outDir = fullfile(here, 'xcp');
end
if ~isfolder(outDir)
    mkdir(outDir);
end
a2l = readA2l(fullfile(here, [model '.a2l']));
build = buildId(fullfile(here, [model '.elf']));
objects = arrayfun(@(o) describe(o, a2l), dkXcpObjects(model));
transports = xcpBlocks(model);
files = {};
for t = transports
    file = fullfile(outDir, sprintf('%s_xcp_%s.json', model, t.name));
    manifest = struct('schema', 'devkit-xcp-manifest', 'version', 1, 'model', model, ...
        'build', build, 'transport', t.settings, 'objects', objects);
    writeText(file, jsonencode(manifest, 'PrettyPrint', true));
    files{end + 1} = file; %#ok<AGROW> one file per XCP block; few blocks.
end
files{end + 1} = fullfile(outDir, sprintf('%s_xcp_connection.md', model));
writeText(files{end}, connection(model, build, transports, objects));
end

function o = describe(x, a2l)
% Manifest entry for one XCP object.
o = struct('kind', '', 'name', x.name, 'access', '', 'users', {x.users}, ...
    'address', 'PENDING', 'byteLength', 'PENDING', 'type', 'PENDING', 'event', '');
if strcmp(x.kind, 'CAL')
    o.kind = 'calibration';
    o.access = 'read-write';
else
    o.kind = 'measurement';
    o.access = 'read';
    o.event = 'PENDING';
end
if isKey(a2l, x.name)
    e = a2l(x.name);
    o.address = e.address;
    o.type = e.type;
    o.byteLength = e.size;
    if strcmp(x.kind, 'MEAS')
        o.event = e.event;
    end
end
end

function map = readA2l(file)
% Name -> address, A2L type, byte size and DAQ event, for each CHARACTERISTIC and MEASUREMENT.
map = containers.Map();
if ~isfile(file)
    return
end
text = fileread(file);
sizes = struct('UBYTE', 1, 'SBYTE', 1, 'UWORD', 2, 'SWORD', 2, 'ULONG', 4, 'SLONG', 4, ...
    'A_UINT64', 8, 'A_INT64', 8, 'FLOAT32_IEEE', 4, 'FLOAT64_IEEE', 8);
cal = regexp(text, '/begin CHARACTERISTIC (\w+) "[^"]*" VALUE (0x[0-9A-Fa-f]+) RL_(\w+)', 'tokens');
for k = 1:numel(cal)
    map(cal{k}{1}) = entry(cal{k}{2}, cal{k}{3}, sizes, '');
end
list = regexp(text, '/begin EVENT "([^"]*)" "[^"]*" (\d+)', 'tokens');
events = containers.Map(cellfun(@(e) e{2}, list, 'UniformOutput', false), ...
    cellfun(@(e) e{1}, list, 'UniformOutput', false));
meas = regexp(text, ['/begin MEASUREMENT (\w+) "[^"]*" (\w+)[^\n]*\n\s*ECU_ADDRESS (0x[0-9A-Fa-f]+)' ...
    '.*?FIXED_EVENT_LIST EVENT (\d+).*?/end MEASUREMENT'], 'tokens');
for k = 1:numel(meas)
    map(meas{k}{1}) = entry(meas{k}{3}, meas{k}{2}, sizes, events(meas{k}{4}));
end
end

function e = entry(address, type, sizes, event)
e = struct('address', address, 'type', type, 'size', 'PENDING', 'event', event);
if isfield(sizes, type)
    e.size = sizes.(type);
end
end

function id = buildId(elf)
% SHA-256 of the linked ELF, so a manifest names the firmware it describes.
id = 'PENDING';
if isfile(elf)
    fid = fopen(elf, 'r');
    bytes = fread(fid, Inf, '*uint8');
    fclose(fid);
    md = java.security.MessageDigest.getInstance('SHA-256');
    digest = typecast(int8(md.digest(bytes)), 'uint8');
    id = ['sha256:' lower(reshape(dec2hex(digest, 2).', 1, []))];
end
end

function t = xcpBlocks(model)
% XCP server blocks of either library, with their dialog settings as text.
blocks = find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', ...
    'RegExp', 'on', 'ReferenceBlock', '/XCP Server on (CAN|UART)$');
t = struct('name', {}, 'block', {}, 'settings', {});
for k = 1:numel(blocks)
    ref = get_param(blocks{k}, 'ReferenceBlock');
    kind = lower(regexp(ref, '(CAN|UART)$', 'match', 'once'));
    settings = struct('block', blocks{k}, 'transport', kind);
    for p = reshape(fieldnames(get_param(blocks{k}, 'DialogParameters')), 1, [])
        if ~strcmp(p{1}, 'SimulateUsing')
            settings.(p{1}) = get_param(blocks{k}, p{1});
        end
    end
    name = kind;
    if any(strcmp({t.name}, name))
        name = sprintf('%s_%s', kind, matlab.lang.makeValidName(get_param(blocks{k}, 'Name')));
    end
    t(end + 1) = struct('name', name, 'block', blocks{k}, 'settings', settings); %#ok<AGROW> few XCP blocks.
end
end

function text = connection(model, build, transports, objects)
% Human-readable settings for configuring the XCP master.
lines = {sprintf('# %s XCP connection settings', model), '', ...
    sprintf('Generated by dkXcpSetup from %s.slx. Do not edit.', model), '', ...
    sprintf('Firmware: %s', build), ''};
for t = transports
    lines = [lines, {sprintf('## XCP on %s (%s)', upper(t.settings.transport), t.block), '', ...
        '| Setting | Value |', '|---|---|'}]; %#ok<AGROW> few transports.
    for f = reshape(setdiff(fieldnames(t.settings), {'block', 'transport'}, 'stable'), 1, [])
        v = t.settings.(f{1});
        if any(strcmp(f{1}, {'cro_id', 'dto_id'}))
            v = sprintf('0x%03X', str2double(v));
        end
        lines{end + 1} = sprintf('| %s | %s |', f{1}, v); %#ok<AGROW> few settings.
    end
    lines{end + 1} = ''; %#ok<AGROW> one blank line per transport.
end
lines = [lines, {'## Objects', '', '| Kind | Name | Access | Address | Type | Bytes | Event |', ...
    '|---|---|---|---|---|---|---|'}];
for o = objects
    lines{end + 1} = sprintf('| %s | %s | %s | %s | %s | %s | %s |', o.kind, o.name, o.access, ...
        o.address, o.type, num2str(o.byteLength), o.event); %#ok<AGROW> one row per object.
end
text = strjoin(lines, newline);
end

function writeText(file, text)
fid = fopen(file, 'w');
closer = onCleanup(@() fclose(fid));
fprintf(fid, '%s\n', text);
end
