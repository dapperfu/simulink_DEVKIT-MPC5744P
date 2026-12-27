function root = dkXcpToolsDir()
% Purpose: Install folder of the XCP tools (root of bin/xcp-a2l) for the build's A2L step.
% Rationale: The tools moved from /opt/e200-tooling to the xcp-tools Debian package
%   (/opt/xcp-tools), and a fixed path broke every build that runs xcp-a2l. The DK_XCP_TOOLS
%   environment variable wins; otherwise xcp-a2l is found on the PATH, as any installed package
%   is; /opt/xcp-tools is the last resort, so a missing tool fails with that path in the error.
% Constraints: root is the folder that holds bin/xcp-a2l, with / separators.
% Reference: Req: DP-012, plans/20261222_170714_freertos-runtime-wiring.md
root = getenv('DK_XCP_TOOLS');
if ~isempty(root)
    if ispc
        root = strrep(root, '\', '/');
    end
    return
end
if ispc
    [status, out] = system('where xcp-a2l 2>NUL');
    out = strrep(strtok(out, newline), '\', '/');   % where lists every match
else
    [status, out] = system('command -v xcp-a2l');
end
exe = strtrim(out);
if status == 0 && ~isempty(exe)
    root = fileparts(fileparts(exe));
else
    root = '/opt/xcp-tools';
end
end
