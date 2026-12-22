function defs = targetDefines(cfg, ident, iface)
% Purpose: Build defines for src/pil/dk_rtiostream_port_mpc5744p.c.
% Rationale: The PIL route is selected at build time from the same settings
%   as the host arguments, so both ends agree (PIL-002, PIL-007).
% Reference: Req: PIL-002, PIL-004, PIL-005, PIL-006, PIL-007, plans/20261222_125823_path-b-system-object-target.md
defs = {sprintf('DK_PIL_IDENTITY="%s"', ident), sprintf('DK_PIL_IFACE_HASH=%uU', iface)};
if strcmp(cfg.transport, 'can')
    defs = [defs, {'DK_PIL_TRANSPORT_CAN', sprintf('DK_PIL_CAN_MODULE=%uU', cfg.controller), ...
        sprintf('DK_PIL_CAN_BITRATE=%uU', cfg.bitRate), sprintf('DK_PIL_REQ_ID=0x%XU', cfg.requestId), ...
        sprintf('DK_PIL_RSP_ID=0x%XU', cfg.responseId)}];
else
    defs = [defs, {'DK_PIL_TRANSPORT_UART', sprintf('DK_PIL_UART_INSTANCE=%uU', cfg.instance), ...
        sprintf('DK_PIL_UART_BAUD=%uU', cfg.baudRate)}];
end
end
