function id = identifier(parts, maxLen)
% Purpose: Turn scoped model names into one ASAP2 identifier.
% Rationale: Both paths call this with the same model-level parts (scope,
%   name or the DP-002-1 block ID, port), never a library path, so Path A and
%   Path B builds of one model give identical A2L names (XCP-004-1). Characters
%   outside [A-Za-z0-9_] become '_'; a name that would be too long keeps its
%   head and ends in '_' plus the CRC-32 of the full name, so it stays unique
%   and deterministic (XCP-004-2).
% Assumptions: Moved unchanged from Path B (devkit_MPC5744P_coder/+devkit_MPC5744P_coder/+xcp/identifier.m); shared/ is now the owner and both paths call dk_xcp.identifier.
% Constraints: maxLen defaults to 1024, the ASAM MCD-2 MC identifier limit.
% Reference: Req: XCP-004, XCP-004-1, XCP-004-2, plans/20261222_125834_path-a-sfunction-tlc-target.md
if nargin < 2
    maxLen = 1024;
end
parts = cellstr(parts);
full = strjoin(parts, '.');
id = regexprep(strjoin(parts, '_'), '[^A-Za-z0-9_]', '_');
if isempty(id) || ~isletter(id(1)) && id(1) ~= '_'
    id = ['_' id];
end
if numel(id) > maxLen
    id = sprintf('%s_%08X', id(1:maxLen - 9), crc32(uint8(full)));
end
end

function c = crc32(bytes)
c = uint32(hex2dec('FFFFFFFF'));
poly = uint32(hex2dec('EDB88320'));
for b = bytes(:)'
    c = bitxor(c, uint32(b));
    for k = 1:8
        if bitand(c, 1)
            c = bitxor(bitshift(c, -1), poly);
        else
            c = bitshift(c, -1);
        end
    end
end
c = bitxor(c, uint32(hex2dec('FFFFFFFF')));
end
