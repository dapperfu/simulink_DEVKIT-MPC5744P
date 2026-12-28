function exe = dkGoilFetch(dkRoot)
% Purpose: Path of the goil OIL compiler, downloading it on first use.
% Rationale: The Trampoline README publishes a prebuilt goil and its MD5. The
%   link and checksum are read from that README at run time so they are never
%   copied into this code. DK_GOIL wins when set.
% Constraints: 64-bit Linux or Windows host with md5sum on the PATH; network on first use only.
% Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
exe = getenv('DK_GOIL');
if ~isempty(exe)
    return
end
dest = fullfile(dkRoot, 'build', 'tools', 'goil');
if ispc
    archive = 'goil-windows.zip';
    program = 'goil.exe';
else
    archive = 'goil-linux-64.zip';
    program = 'goil';
end
exe = fullfile(dest, program);
if isfile(exe)
    return
end
readme = fullfile(dkRoot, 'third_party', 'trampoline-e200', 'README.md');
[url, md5] = goilSource(fileread(readme), archive);
if ~isfolder(dest)
    mkdir(dest);
end
zipFile = strrep(fullfile(dest, archive), filesep, '/');   % md5sum marks names that hold a backslash
websave(zipFile, url);
[~, out] = system(sprintf('md5sum "%s"', zipFile));
got = strtok(out);
if ~strcmpi(got, md5)
    delete(zipFile);
    error('dk:goilMd5', '%s MD5 %s does not match %s in %s', archive, got, md5, readme);
end
unzip(zipFile, dest);
found = dir(fullfile(dest, '**', program));
found = found(~[found.isdir]);
if isempty(found)
    error('dk:goilMissing', 'No goil executable inside %s', zipFile);
end
if ~strcmp(fullfile(found(1).folder, program), exe)
    movefile(fullfile(found(1).folder, program), exe);
end
if ~ispc
    setPermissions(filePermissions(exe), 'UserExecute', true);
end
end

function [url, md5] = goilSource(text, name)
% The README has one "[name](url)" link line and one "MD5 (name) = hex" line.
url = regexp(text, ['\[' regexptranslate('escape', name) '\]\((\S+?)\)'], 'tokens', 'once');
md5 = regexp(text, ['MD5 \(' regexptranslate('escape', name) '\) = ([0-9a-f]{32})'], 'tokens', 'once');
if isempty(url) || isempty(md5)
    error('dk:goilReadme', 'Trampoline README has no link or MD5 line for %s', name);
end
url = [url{1} '/download'];
md5 = md5{1};
end
