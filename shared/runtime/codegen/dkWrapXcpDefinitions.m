function dkWrapXcpDefinitions(buildInfo)
% Purpose: Put the XCP wrapper on the definition of every XCP object in the
%   generated C files: XCP_MEAS for Simulink.Signal, XCP_CAL for
%   Simulink.Parameter, and include xcp.h where a wrapper is added.
% Rationale: GRT cannot apply a custom storage class, so the wrapper is added
%   to the generated source after code generation. xcp-c's macros end in a
%   static record, so a definition with an initializer or array bounds cannot
%   take the macro inline; those get the record on the line above, through
%   __typeof__ of the declaration in <model>.h. Plain scalar definitions are
%   wrapped in place. Each measurement names the DAQ event of the rate that
%   computes it (dk_file_process.tlc), so the A2L shows where it runs.
% Assumptions: Runs from dk_add_runtime (PostCodeGenCommand) on freshly
%   generated files. Definitions are at file scope, start in column 0 and are
%   declared extern in <model>.h, as GRT writes ExportedGlobal data.
% Constraints: Objects whose storage is not ExportedGlobal have no definition
%   to wrap; dkCheckXcpRecords then fails the build (XCP-008).
% Reference: Req: XCP-012-5, reqs/sss/SSS-003_xcp_calibration_measurement.sdoc
% Reference: Req: XCP-005, XCP-006, XCP-013, plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md
model = buildInfo.ModelName;
objects = dkXcpObjects(model);
if isempty(objects)
    return
end
buildDir = RTW.getBuildDir(model).BuildDirectory;
xcpDir = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'xcp', 'c', 'xcp-c');
buildInfo.addIncludePaths(xcpDir, 'DK_XCP');
objects = nameEvents(objects, buildDir, model);
for f = reshape(dir(fullfile(buildDir, '*.c')), 1, [])
    file = fullfile(f.folder, f.name);
    text = fileread(file);
    wrapped = text;
    for o = objects
        wrapped = wrapOne(wrapped, o);
    end
    if ~strcmp(wrapped, text)
        wrapped = addInclude(wrapped, model);
        fid = fopen(file, 'w');
        fwrite(fid, wrapped);
        fclose(fid);
    end
end
end

function objects = nameEvents(objects, buildDir, model)
% Add the DAQ event of each measurement, from the list dk_file_process.tlc wrote.
[objects.event] = deal('');
rows = regexp(fileread(fullfile(buildDir, 'dk_xcp_events.txt')), '(\w+) (\S+)', 'tokens');
rows = vertcat(cell(0, 2), rows{:});
for k = find(strcmp({objects.kind}, 'MEAS'))
    event = rows(strcmp(rows(:, 1), objects(k).name), 2);
    if isempty(event) || strcmp(event{1}, 'none')
        event = regexp(fileread(fullfile(buildDir, 'ert_main.c')), '"(event_[^"]+)"', 'tokens', 'once');
        warning('devkit_MPC5744P:xcp:noRate', ['%s in %s is not computed at a model rate; ' ...
            'its DAQ event is the base rate, %s.'], objects(k).name, model, event{1});
    end
    objects(k).event = event{1};
end
end

function text = wrapOne(text, o)
% Wrap the file-scope definition of one object, if this file defines it.
name = regexptranslate('escape', o.name);
if contains(text, ['XCP_' o.kind '(' o.name])
    return
end
if strcmp(o.kind, 'MEAS')
    macro = sprintf('XCP_MEAS(%s, "%s")', o.name, o.event);
else
    macro = sprintf('XCP_CAL(%s)', o.name);
end
% "type name;" at column 0: wrap in place.
plain = ['(?m)^(?!extern\b)([A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*[ \t]+)' name '[ \t]*;'];
[s, e] = regexp(text, plain, 'once');
if ~isempty(s)
    def = text(s:e);
    type = regexprep(def, ['[ \t]*' name '[ \t]*;$'], '');
    text = [text(1:s - 1) type ' ' macro ';' text(e + 1:end)];
    return
end
% "type name = ...;" or "type name[n]...": record on the line above.
other = ['(?m)^(?!extern\b)[A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*[ \t]+' name '[ \t]*[=\[]'];
s = regexp(text, other, 'once');
if ~isempty(s)
    record = sprintf('extern __typeof__(%s) %s;\n', o.name, macro);
    text = [text(1:s - 1) record text(s:end)];
end
end

function text = addInclude(text, model)
% Include xcp.h after the model header, or before the first include.
if contains(text, '#include "xcp.h"')
    return
end
anchor = sprintf('#include "%s.h"\n', model);
k = strfind(text, anchor);
if isempty(k)
    k = regexp(text, '(?m)^#include', 'once');
    text = [text(1:k - 1) sprintf('#include "xcp.h"\n') text(k:end)];
else
    k = k(1) + numel(anchor);
    text = [text(1:k - 1) sprintf('#include "xcp.h"\n') text(k:end)];
end
end
