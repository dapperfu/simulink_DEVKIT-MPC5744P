function objs = dk_tlc_register_pil(transport, varargin)
% Purpose: Register the DEVKIT-MPC5744P board for Embedded Coder PIL over UART or CAN.
% Rationale: The target framework offers TCP and RS232 channels only, so both transports run through
%   dk_pil_bridge (TCP on 127.0.0.1) to the board link, keeping one protocol for both (PIL-002).
% Assumptions: Embedded Coder is installed for PIL to run; registration itself needs only MATLAB.
% Constraints: Not run against a board here; PIL-A-CAN and PIL-A-UART remain PENDING (plan OI list).
% Reference: Req: PIL-002, plans/20261222_125834_path-a-sfunction-tlc-target.md
% Reference: Req: PIL-004, plans/20261222_125834_path-a-sfunction-tlc-target.md
if ~any(strcmp(transport, {'uart', 'can'}))
    error('devkit_MPC5744P:param:badValue', 'transport must be ''uart'' or ''can'', not ''%s''.', transport);
end
if isempty(meta.package.fromName('target'))
    error('devkit_MPC5744P:pil:noTargetFramework', ...
        'This MATLAB release has no target framework for PIL registration. Use a newer release with Embedded Coder.');
end
opts = struct('Port', 17725, 'Device', '/dev/ttyUSB0', 'Interface', 'can0', 'Register', true);
for k = 1:2:numel(varargin)
    opts.(varargin{k}) = varargin{k + 1};
end
root = fileparts(fileparts(mfilename('fullpath')));
bridge = fullfile(root, 'shared', 'bin', 'dk_pil_bridge');
if strcmp(transport, 'uart')
    linkArgs = sprintf('-transport uart -device %s', opts.Device);
else
    linkArgs = sprintf('-transport can -if %s', opts.Interface);
end
name = ['DEVKIT-MPC5744P PIL ' upper(transport)];

board = target.create('Board', 'Name', name);
board.Processors = target.get('Processor', 'Freescale-32-bit PowerPC');

tool = target.create('SystemCommandExecutionTool', 'Name', [name ' bridge']);
tool.StartCommand = target.create('Command', 'String', bridge, ...
    'Arguments', [{num2str(opts.Port)} strsplit(linkArgs)]);
tool.HostOperatingSystemSupport = target.HostOperatingSystemSupport.LinuxOnly;

channel = target.create('TCPChannel', 'Name', [name ' channel']);
channel.IPAddress = '127.0.0.1';
channel.Port = num2str(opts.Port);
iface = target.create('CommunicationInterface', 'Name', [name ' interface']);
iface.Channel = 'TCPChannel';
board.CommunicationInterfaces = iface;

conn = target.create('TargetConnection', 'Name', [name ' connection']);
conn.Target = board;
conn.CommunicationChannel = channel;

objs = struct('Board', board, 'Tool', tool, 'Connection', conn);
if opts.Register
    target.add([board tool conn], 'UserInstall', true, 'SuppressOutput', true);
end
end
