function v = dkCanId(x, extended, name, blk)
% Purpose: Numeric CAN identifier or mask from a number or a '0x..' hex string.
% Rationale: CAN ID parameters ("input": "can_id" in devkit_blocks.json) accept a number, a
%   workspace variable (already a number once evaluated) or a string such as '0x21a', which is
%   converted with hex2dec. Both paths call this one function so they accept and refuse the
%   same entries.
% Assumptions: extended is 0 (11-bit, up to 0x7FF) or 1 (29-bit, up to 0x1FFFFFFF); name and blk
%   only label the error.
% Constraints: Callable from code generation with constant inputs (Path B Nontunable properties).
% Reference: plans/20261228_184925_can-id-input-and-config-icons.md
if nargin < 4
    blk = '';
end
if extended
    limit = 536870911;
else
    limit = 2047;
end
if ischar(x) || isstring(x)
    s = char(x);
    ok = numel(s) > 2 && strcmpi(s(1:2), '0x') && all(isstrprop(s(3:end), 'xdigit'));
    if ~ok
        error('devkit:canId:format', ['%s: %s must be a number, a variable or a hex string ' ...
            'starting with 0x, not ''%s''.'], blk, name, s);
    end
    v = hex2dec(s(3:end));
elseif isnumeric(x) && isscalar(x) && isreal(x) && x >= 0 && x == floor(x)
    v = double(x);
else
    error('devkit:canId:format', ['%s: %s must be a whole number, a variable or a hex string ' ...
        'starting with 0x.'], blk, name);
end
if v > limit
    kinds = {'a standard (11-bit)', 'an extended (29-bit)'};
    error('devkit:canId:range', '%s: %s 0x%X is above 0x%X, the largest for %s identifier.', ...
        blk, name, v, limit, kinds{1 + logical(extended)});
end
end
