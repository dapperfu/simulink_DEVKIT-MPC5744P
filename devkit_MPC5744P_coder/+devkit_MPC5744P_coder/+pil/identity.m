function [ident, ifaceHash] = identity(model)
% Purpose: Build the firmware identity and interface hash checked by HELLO.
% Rationale: The same pair is compiled into the PIL application and passed to
%   the host rtiostream, so a board running other firmware is refused before
%   any step (PIL-006). The identity changes on every build.
% Constraints: 16 printable characters; hash is a uint32.
% Reference: Req: PIL-006, plans/20261222_125823_path-b-system-object-target.md
md = java.security.MessageDigest.getInstance('MD5');
md.update(uint8(sprintf('%s|%s', char(model), datestr(now, 'yyyymmddHHMMSSFFF')))); %#ok<TNOW1,DATST>
d = typecast(md.digest(), 'uint8');
ident = lower(reshape(dec2hex(d(1:8), 2)', 1, []));
ifaceHash = double(typecast(d(9:12), 'uint32'));
end
