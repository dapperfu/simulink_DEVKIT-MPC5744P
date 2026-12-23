function dkCheckXcpRecords(buildInfo)
% Purpose: Fail the build when a Simulink.Parameter or Simulink.Signal used by
%   the model has no XCP record in the generated <model>_xcp.c.
% Rationale: XCP-008 forbids silently omitting a required object. A parameter
%   that is inlined, or any object whose storage class is not ExportedGlobal,
%   gets no XCP_CAL/XCP_MEAS record from dk_file_process.tlc, so the A2L would
%   not list it and the target would refuse writes to it.
% Assumptions: Runs from dk_add_runtime (PostCodeGenCommand), after the code
%   and <model>_xcp.c are generated and while the model is compiled.
% Reference: Req: XCP-008, plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md
model = buildInfo.ModelName;
records = generatedRecords(model);
problems = {};
% XCP-013 objects live in the base workspace (<model>_init.m) or a data
% dictionary; mask and model workspace variables are not XCP objects.
vars = [Simulink.findVars(model, 'SourceType', 'base workspace'); ...
    Simulink.findVars(model, 'SourceType', 'data dictionary')];
for v = reshape(vars, 1, [])
    value = Simulink.data.evalinGlobal(model, v.Name);
    if isa(value, 'Simulink.Parameter')
        kind = 'CAL';
    elseif isa(value, 'Simulink.Signal')
        kind = 'MEAS';
    else
        continue
    end
    if ~any(strcmp(records, [kind ':' v.Name]))
        problems{end + 1} = sprintf('  %s (%s, used by %s): %s', v.Name, class(value), ...
            strjoin(v.Users, ', '), reason(value)); %#ok<AGROW> one entry per failing object; few objects.
    end
end
if ~isempty(problems)
    error('devkit_MPC5744P:xcp:untunable', ...
        'XCP-008: %d object(s) in %s cannot be tuned or measured over XCP:\n%s', ...
        numel(problems), model, strjoin(problems, newline));
end
end

function records = generatedRecords(model)
% "CAL:<name>" and "MEAS:<name>" for each record in <model>_xcp.c.
file = fullfile(RTW.getBuildDir(model).BuildDirectory, [model '_xcp.c']);
if ~isfile(file)
    % dk_file_process.tlc writes the file only when there is a record.
    records = {};
    return
end
tokens = regexp(fileread(file), 'XCP_(CAL|MEAS)\((\w+)', 'tokens');
records = cellfun(@(t) [t{1} ':' t{2}], tokens, 'UniformOutput', false);
end

function text = reason(value)
% Why no record was generated for this object.
storage = value.CoderInfo.StorageClass;
if ~strcmp(storage, 'ExportedGlobal')
    text = sprintf('storage class is %s, not ExportedGlobal, so it has no addressable XCP storage', storage);
else
    text = 'no XCP record was generated for it';
end
end
