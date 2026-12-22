function args = hostArgs(cfg, ident, iface)
% Purpose: rtIOStreamOpen arguments for shared/pil/rtiostream_dk_host.c.
% Rationale: One place turns the PIL settings into the host stream options, so
%   the test harness and Embedded Coder pass the same values (PIL-002).
% Reference: Req: PIL-002, PIL-004, PIL-005, PIL-006-2, plans/20261222_125823_path-b-system-object-target.md
% The host takes the 16 identity bytes as 32 hex digits and the hash in hex.
args = {'-transport', cfg.transport, '-identity', reshape(dec2hex(double(ident), 2)', 1, []), ...
    '-iface', dec2hex(iface), ...
    '-timeout', sprintf('%u', cfg.responseTimeoutMs), '-retries', sprintf('%u', cfg.retries)};
if strcmp(cfg.transport, 'can')
    args = [args, {'-if', cfg.hostInterface, '-req', dec2hex(cfg.requestId), '-rsp', dec2hex(cfg.responseId)}];
else
    args = [args, {'-device', cfg.hostDevice, '-baud', sprintf('%u', cfg.baudRate)}];
end
end
