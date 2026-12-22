function info = devkit_MPC5744P_coder_support()
% Purpose: Declare the supported MATLAB releases, required products and host
%   operating systems of the Path B target.
% Rationale: Data, not code, so setup and documentation read one declaration.
% Reference: Req: DP-012-1, DP-012-6, plans/20261222_125823_path-b-system-object-target.md
% Minimum supported release; later releases are supported unless listed below.
info.minRelease = '2018a';
info.minVersion = '9.4';
info.testedReleases = {'2018a', '2026b'};
% {display name, license feature, ver() name}
info.products = {
    'Simulink',        'SIMULINK',           'simulink'
    'MATLAB Coder',    'MATLAB_Coder',       'matlabcoder'
    'Simulink Coder',  'Real-Time_Workshop', 'simulinkcoder'
    'Embedded Coder',  'RTW_Embedded_Coder', 'embeddedcoder'};
info.hosts = {'glnxa64'};
info.hostNotes = 'Linux (glnxa64) is supported for all features including SocketCAN PIL. Windows and macOS are not declared: SocketCAN is Linux only and no other host was tested.';
end
