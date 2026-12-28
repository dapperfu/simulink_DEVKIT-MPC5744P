function objects = dkXcpObjects(model)
% Purpose: List the XCP objects of a model: each Simulink.Parameter it uses is
%   a calibration (CAL) and each Simulink.Signal a measurement (MEAS).
% Rationale: One definition of "XCP object" for the code wrapper, the XCP-008
%   check and the XCP setup files, so they cannot disagree.
% Assumptions: The model is loaded. XCP-013 objects live in the base workspace
%   (<model>_init.m) or a data dictionary; mask and model workspace variables
%   are not XCP objects.
% Reference: Req: XCP-008, XCP-013, plans/20261222_202657_helloworld2-coder-freertos-can-xcp.md
vars = [Simulink.findVars(model, 'SourceType', 'base workspace'); ...
    Simulink.findVars(model, 'SourceType', 'data dictionary')];
objects = struct('name', {}, 'kind', {}, 'value', {}, 'users', {});
for v = reshape(vars, 1, [])
    value = Simulink.data.evalinGlobal(model, v.Name);
    if isa(value, 'Simulink.Parameter')
        kind = 'CAL';
    elseif isa(value, 'Simulink.Signal')
        kind = 'MEAS';
    else
        continue
    end
    objects(end + 1) = struct('name', v.Name, 'kind', kind, 'value', value, ...
        'users', {reshape(v.Users, 1, [])}); %#ok<AGROW> one entry per XCP object; few objects.
end
[~, order] = sort({objects.name});
objects = objects(order);
end
