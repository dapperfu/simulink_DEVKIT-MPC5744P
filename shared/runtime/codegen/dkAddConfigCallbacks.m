function dkAddConfigCallbacks(lib, spec)
% Purpose: Attach the dkConfigFeedback callbacks to the library's config blocks and to every I/O
%   block that claims a pin, resource or configurable module.
% Rationale: Links inherit block callbacks and mask parameter callbacks from the library, so
%   setting them here gives every placed block the edit-time feedback of HW-01-8 and the live pin
%   warning of HW-01-4 in both paths without breaking the link. Each parameter a resource template
%   names ({pad}, {module}, {channel}) refreshes the model when it changes, and DeleteFcn frees the
%   block's pins. The call is guarded so a model still opens when the shared codegen folder is not
%   on the path.
% Assumptions: Run by both library builders after the I/O and config blocks are added; spec is
%   devkit_blocks.json decoded by jsondecode; blocks carry their ID in Tag.
% Reference: Req: HW-01-8, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
call = @(event) sprintf('if exist(''dkConfigFeedback'', ''file''), dkConfigFeedback(gcbh, "%s"); end', event);
for c = asCell(spec.config_blocks)
    b = c{1};
    for blk = reshape(find_system(lib, 'SearchDepth', 1, 'Tag', b.id), 1, [])
        set_param(blk{1}, 'CopyFcn', call(""), 'NameChangeFcn', call(""), 'DeleteFcn', call("delete"));
        setParamCallbacks(blk{1}, cellfun(@(p) p.name, asCell(b.params), 'UniformOutput', false), call(""));
    end
end
for i = asCell(spec.blocks)
    b = i{1};
    if isempty(resourceList(b))
        continue
    end
    params = claimed(b);
    for blk = reshape(find_system(lib, 'SearchDepth', 1, 'Tag', b.id), 1, [])
        set_param(blk{1}, 'LoadFcn', call(""), 'InitFcn', call("init"), 'CopyFcn', call("copy"), ...
            'NameChangeFcn', call(""), 'DeleteFcn', call("delete"));
        setParamCallbacks(blk{1}, params, call(""));
    end
end
end

function setParamCallbacks(blk, names, cb)
% Mask parameter callbacks where the block's mask exposes the parameter (Path A masks and config
% blocks). A MATLAB System block's dialog comes from its class, so Path B I/O blocks rely on
% LoadFcn and InitFcn instead.
if strcmp(get_param(blk, 'BlockType'), 'MATLABSystem')
    return
end
m = Simulink.Mask.get(blk);
if isempty(m)
    return
end
for n = reshape(names, 1, [])
    p = m.getParameter(n{1});
    if ~isempty(p)
        p.Callback = cb;
    end
end
end

function p = claimed(b)
% Names of the parameters block b's resource templates use ({pad}, {module}); may be empty.
p = {};
r = resourceList(b);
if ~isempty(r)
    p = unique(cellfun(@(t) t{1}, regexp(strjoin(r, ' '), '\{(\w+)\}', 'tokens'), 'UniformOutput', false));
end
end

function c = asCell(s)
if isempty(s)
    c = {};
elseif iscell(s)
    c = reshape(s, 1, []);
else
    c = num2cell(reshape(s, 1, []));
end
end

function r = resourceList(b)
% Resource claims of block spec b as a row cell; a block without claims decodes as [].
if isempty(b.resources)
    r = {};
else
    r = reshape(cellstr(b.resources), 1, []);
end
end
