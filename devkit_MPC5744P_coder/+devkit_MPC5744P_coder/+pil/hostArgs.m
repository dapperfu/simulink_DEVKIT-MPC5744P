function args = hostArgs(cfg, ident, iface)
% Purpose: rtIOStreamOpen arguments for src/pil/dk_rtiostream_host.c.
% Rationale: One place turns the PIL settings into the host stream options, so
%   the test harness and Embedded Coder pass the same values (PIL-002).
% Reference: Req: PIL-002, PIL-004, PIL-005, PIL-006-2, plans/20261222_125823_path-b-system-object-target.md
args = {'-transport', cfg.transport, '-identity', ident, '-iface', sprintf('%u', iface), ...
    '-timeout', sprintf('%u', cfg.responseTimeoutMs), '-retries', sprintf('%u', cfg.retries)};
if strcmp(cfg.transport, 'can')
    args = [args, {'-dev', cfg.hostInterface, '-req', dec2hex(cfg.requestId), '-rsp', dec2hex(cfg.responseId)}];
else
    args = [args, {'-dev', cfg.hostDevice, '-baud', sprintf('%u', cfg.baudRate)}];
end
end
