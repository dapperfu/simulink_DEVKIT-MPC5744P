function indent_files(files)
% Purpose: Smart indent MATLAB files with MATLAB's own indenter before commit.
% Rationale: The Editor API is unavailable in the headless MCP session, so this
%   uses indentcode, the engine behind Editor smart indent, with the user's
%   Editor indent preferences.
% Constraints: Only rewrites a file when its indentation changes.
% Reference: .claude/rules/matlab/matlab-indent.md
files = cellstr(files);
for k = 1:numel(files)
    f = files{k};
    old = fileread(f);
    new = indentcode(old);
    if ~strcmp(old, new)
        fid = fopen(f, 'w');
        cleaner = onCleanup(@() fclose(fid));
        fwrite(fid, new, 'char');
        clear cleaner
    end
end
end
