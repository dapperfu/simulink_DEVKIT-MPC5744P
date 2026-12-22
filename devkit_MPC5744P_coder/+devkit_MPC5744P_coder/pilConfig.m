function cfg = pilConfig(transport, overrides)
% Purpose: Hold the PIL transport selection apart from the code generation path.
% Rationale: The same model runs PIL over CAN or UART with no change to the
%   algorithm, ports or wiring; only this data changes (PIL-002). Defaults and
%   bounds are documented here and validated on every call (PIL-006-2).
% Reference: Req: PIL-002, PIL-004, PIL-005, PIL-006-2, plans/20261222_125823_path-b-system-object-target.md
arguments
    transport (1,:) char {mustBeMember(transport, {'can', 'uart'})}
    overrides struct = struct()
end
board = jsondecode(fileread(fullfile(devkit_MPC5744P_coder.DriverBlock.sharedRoot(), 'board', 'board_map.json')));
cfg.transport = transport;
cfg.protocolVersion = 1;
switch transport
    case 'can'
        cfg.hostInterface = 'can0';
        cfg.controller = board.pil.can.module;
        cfg.bitRate = board.pil.can.bitRate;
        cfg.requestId = board.pil.can.requestId;
        cfg.responseId = board.pil.can.responseId;
        cfg.mailboxes = board.pil.can.mailboxes(:)';
    case 'uart'
        cfg.hostDevice = '/dev/ttyACM0';
        cfg.instance = board.pil.uart.instance;
        cfg.baudRate = board.pil.uart.baudRate;
        cfg.framing = '8N1';
end
cfg.responseTimeoutMs = 1000;
cfg.retries = 3;
cfg.connectTimeoutMs = 5000;
f = fieldnames(overrides);
for k = 1:numel(f)
    if ~isfield(cfg, f{k})
        devkit_MPC5744P_coder.diag('badEnum', 'pilConfig field', f{k}, strjoin(fieldnames(cfg)', ', '));
    end
    cfg.(f{k}) = overrides.(f{k});
end
bounds = {'responseTimeoutMs', 100, 60000; 'retries', 0, 10; 'connectTimeoutMs', 500, 60000};
for k = 1:size(bounds, 1)
    devkit_MPC5744P_coder.DriverBlock.checkRange(bounds{k, 1}, cfg.(bounds{k, 1}), bounds{k, 2}, bounds{k, 3});
end
if strcmp(transport, 'can')
    devkit_MPC5744P_coder.DriverBlock.checkRange('requestId', cfg.requestId, 0, 2047);
    devkit_MPC5744P_coder.DriverBlock.checkRange('responseId', cfg.responseId, 0, 2047);
    if cfg.requestId == cfg.responseId
        devkit_MPC5744P_coder.diag('conflict', sprintf('can%d.id:%X', cfg.controller, cfg.requestId), ...
            'PIL request', 'PIL', 'PIL response', 'PIL');
    end
end
end
