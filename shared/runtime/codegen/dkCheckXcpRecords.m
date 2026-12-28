function dkCheckXcpRecords(buildInfo)
% Purpose: Fail the build when a Simulink.Parameter or Simulink.Signal used by
%   the model has no XCP wrapper in the generated C files.
% Rationale: XCP-008 forbids silently omitting a required object. A parameter
%   that is inlined, or any object whose storage class is not ExportedGlobal,
%   has no definition for dkWrapXcpDefinitions to wrap, so the A2L would not
%   list it and the target would refuse writes to it.
% Assumptions: Runs from dk_add_runtime (PostCodeGenCommand), after
%   dkWrapXcpDefinitions and while the model is compiled.
% Reference: Req: XCP-008, plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md
model = buildInfo.ModelName;
objects = dkXcpObjects(model);
if isempty(objects)
    return
end
records = generatedRecords(model);
problems = {};
for o = objects
    if ~any(strcmp(records, [o.kind ':' o.name]))
        problems{end + 1} = sprintf('  %s (%s, used by %s): %s', o.name, class(o.value), ...
            strjoin(o.users, ', '), reason(o.value)); %#ok<AGROW> one entry per failing object; few objects.
    end
end
if ~isempty(problems)
    error('devkit_MPC5744P:xcp:untunable', ...
        'XCP-008: %d object(s) in %s cannot be tuned or measured over XCP:\n%s', ...
        numel(problems), model, strjoin(problems, newline));
end
end

function records = generatedRecords(model)
% "CAL:<name>" and "MEAS:<name>" for each XCP wrapper in the generated C files.
records = {};
for f = reshape(dir(fullfile(RTW.getBuildDir(model).BuildDirectory, '*.c')), 1, [])
    tokens = regexp(fileread(fullfile(f.folder, f.name)), 'XCP_(CAL|MEAS)\((\w+)', 'tokens');
    records = [records, cellfun(@(t) [t{1} ':' t{2}], tokens, 'UniformOutput', false)]; %#ok<AGROW> few files.
end
end

function text = reason(value)
% Why no wrapper was generated for this object.
storage = value.CoderInfo.StorageClass;
if ~strcmp(storage, 'ExportedGlobal')
    text = sprintf('storage class is %s, not ExportedGlobal, so it has no addressable XCP storage', storage);
else
    text = 'no definition of it was found in the generated code to wrap';
end
end
