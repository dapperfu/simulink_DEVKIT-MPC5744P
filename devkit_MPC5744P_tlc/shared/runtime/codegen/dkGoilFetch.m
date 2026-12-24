function exe = dkGoilFetch(dkRoot)
% Purpose: Path of the goil OIL compiler, downloading it on first use.
% Rationale: The Trampoline README publishes a prebuilt goil and its MD5. The
%   link and checksum are read from that README at run time so they are never
%   copied into this code. DK_GOIL wins when set.
% Constraints: Linux x86_64 host; unzip on the PATH; network on first use only.
% Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
exe = getenv('DK_GOIL');
if ~isempty(exe)
    return
end
dest = fullfile(dkRoot, 'build', 'tools', 'goil');
exe = fullfile(dest, 'goil');
if isfile(exe)
    return
end
readme = fullfile(dkRoot, 'third_party', 'trampoline-e200', 'README.md');
[url, md5] = goilSource(fileread(readme), 'goil-linux-64.zip');
if ~isfolder(dest)
    mkdir(dest);
end
zipFile = fullfile(dest, 'goil-linux-64.zip');
websave(zipFile, url);
[~, out] = system(sprintf('md5sum "%s"', zipFile));
got = strtok(out);
if ~strcmpi(got, md5)
    delete(zipFile);
    error('dk:goilMd5', 'goil-linux-64.zip MD5 %s does not match %s in %s', got, md5, readme);
end
unzip(zipFile, dest);
found = dir(fullfile(dest, '**', 'goil'));
found = found(~[found.isdir]);
if isempty(found)
    error('dk:goilMissing', 'No goil executable inside %s', zipFile);
end
if ~strcmp(fullfile(found(1).folder, 'goil'), exe)
    movefile(fullfile(found(1).folder, 'goil'), exe);
end
setPermissions(filePermissions(exe), 'UserExecute', true);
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
