function m = manifest(model, file, transport)
% Purpose: Write the machine-readable XCP manifest for a model build.
% Rationale: The manifest maps each selected object to its identifier,
%   access, model path, type, shape and acquisition event (XCP-009). Final
%   addresses and byte lengths come from the linked ELF (XCP-010), which needs
%   the PowerPC build; until then they are recorded as PENDING, never guessed.
% Reference: Req: XCP-009, XCP-010, XCP-011, plans/20261222_125823_path-b-system-object-target.md
if nargin < 3
    transport = devkit_MPC5744P_coder.pilConfig('can');
end
inv = devkit_MPC5744P_coder.xcp.discover(model);
for k = 1:numel(inv)
    inv(k).address = 'PENDING';
    inv(k).byteLength = 'PENDING';
    [inv(k).type, inv(k).shape] = typeOf(inv(k));
    inv(k).event = eventOf(inv(k));
end
m = struct('schema', 'devkit-xcp-manifest', 'version', 1, 'model', model, ...
    'build', 'PENDING', 'transport', transport, 'objects', inv);
if nargin >= 2 && ~isempty(file)
    fid = fopen(file, 'w');
    closer = onCleanup(@() fclose(fid));
    fwrite(fid, jsonencode(m), 'char');
end
end

function [t, s] = typeOf(e)
t = 'PENDING';
s = [];
if strcmp(e.kind, 'calibration')
    if isempty(e.scope)
        p = evalin('base', e.name);
    else
        p = getVariable(get_param(e.scope, 'ModelWorkspace'), e.name);
    end
    t = p.DataType;
    if strcmp(t, 'auto')
        t = class(p.Value);
    end
    s = size(p.Value);
end
end

function ev = eventOf(e)
% Measurements are sampled on their producer's rate; the rate is known only
% after compilation, so the event names the producing block.
if strcmp(e.kind, 'measurement')
    ev = e.modelPath;
else
    ev = '';
end
end
