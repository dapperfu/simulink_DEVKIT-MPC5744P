function [claims, needs] = dkResourceClaims(model, raw)
% Purpose: List every resource and pad claimed by the devkit blocks of a model, in either path.
% Rationale: Claims are expanded from the resource templates in devkit_blocks.json, config blocks
%   included. Board aliases resolve to their pad or ADC channel, so an alias and its raw resource
%   are one claim (HW-02-1). A claim found in pad_routes (canmod:0, spics:0.4, adcch:1.6) also
%   claims each pad that module, chip select or channel routes, with the function it routes there,
%   so pads routed inside init functions take part in the pin interlock (HW-01-4).
% Assumptions: The model is loaded; devkit blocks carry their block ID in Tag. raw, when given, is
%   devkit_blocks.json decoded by jsondecode.
%   A chosen option may carry claims of its own (Clock Config: every CLKOUT0 choice but Off claims
%   PB6), so a pad that only some settings use is claimed only then (HW-12-2).
%   A template starting with ? is a need, not a claim: the block needs another block to claim that
%   resource (a Software Interrupt Trigger needs a Software Interrupt on its channel, HW-11-2). Needs
%   are returned in needs (resource, blockPath, blockId, hint) and never conflict.
% Constraints: A pad claim of 65535 (Not used) claims nothing. claims has fields resource, shared,
%   value, blockPath, blockId and pad (pad name, or '' for other resources).
% Reference: Req: HW-01-4, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: DP-009-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-02-1, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-03-2, plans/20261223_003204_hal-peripheral-audit-fixes.md
% Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
% Reference: Req: HW-11-2, plans/20261223_025308_vendor-example-coder-remakes.md
% Reference: Req: IRS012, plans/20261225_014957_library-tofix-closeout.md
blocksDir = fullfile(fileparts(fileparts(fileparts(mfilename('fullpath')))), 'blocks');
if nargin < 2
    raw = jsondecode(fileread(fullfile(blocksDir, 'devkit_blocks.json')));
end
spec = dkConfigSpec(raw);
entries = [values(spec.io), spec.planned, spec.cfg];
byId = containers.Map(cellfun(@(b) b.id, entries, 'UniformOutput', false), entries);
board = boardAliases(fullfile(blocksDir, 'c', 'dk_board.h'));
names = padNames(fullfile(blocksDir, 'pins.json'));
claims = struct('resource', {}, 'shared', {}, 'value', {}, 'blockPath', {}, 'blockId', {}, 'pad', {});
needs = struct('resource', {}, 'blockPath', {}, 'blockId', {}, 'hint', {});
for blk = reshape(find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', ...
        'Regexp', 'on', 'Tag', '^DK-\d{4}$'), 1, [])
    id = get_param(blk{1}, 'Tag');
    if ~isKey(byId, id)
        continue
    end
    e = byId(id);
    for r = [resourceList(e), optionClaims(e, blk{1})]
        [res, val] = strtok(expand(r{1}, blk{1}, asCell(e.params)), '=');
        if startsWith(res, '?')
            needs(end + 1) = struct('resource', res(2:end), 'blockPath', blk{1}, 'blockId', id, ...
                'hint', e.needs_hint); %#ok<AGROW> one per triggering block.
            continue
        end
        res = resolveAlias(res, board);
        if strcmp(res, 'pad:65535')
            continue
        end
        claims(end + 1) = claim(res, val, blk{1}, id, names); %#ok<AGROW> few claims per model.
        key = matlab.lang.makeValidName(res);
        if isfield(raw.pad_routes, key)
            for p = reshape(asCell(raw.pad_routes.(key)), 1, [])
                claims(end + 1) = claim(sprintf('pad:%d', p{1}.pad), ['=' p{1}.function], ...
                    blk{1}, id, names); %#ok<AGROW> two or three pads per routed claim.
            end
        end
    end
end
claims = etimerPwmHelpers(model, claims, names);
end

function claims = etimerPwmHelpers(model, claims, names)
% Purpose: Reserve a spare eTimer channel for each PWM that can run below 20 Hz.
% Rationale: Below 20 Hz the driver uses that channel as the 32-bit low word.
%   freq_hz can retune any eTimer PWM into that range, so every DK-0031 claims
%   a helper. The pick order matches the target driver.
% Reference: Req: IRS012, plans/20261225_014957_library-tofix-closeout.md
order = [0 1 2 5 3 4];
for blk = reshape(find_system(model, 'LookUnderMasks', 'all', 'FollowLinks', 'on', ...
        'Tag', 'DK-0031'), 1, [])
    own = '';
    for c = claims
        if strcmp(c.blockPath, blk{1}) && startsWith(c.resource, 'etimer:')
            own = c.resource;
            break
        end
    end
    tok = regexp(own, '^etimer:(\d+)\.(\d+)$', 'tokens', 'once');
    if isempty(tok)
        continue
    end
    module = tok{1};
    self = str2double(tok{2});
    helper = [];
    for ch = order
        if ch == self
            continue
        end
        key = sprintf('etimer:%s.%d', module, ch);
        if ~any(strcmp({claims.resource}, key))
            helper = ch;
            break
        end
    end
    if isempty(helper)
        % No spare channel: claim the PWM's own channel again is ignored as a
        % same-block pair, so claim channel 0..5 of this module until one
        % already owned by another block reports the conflict.
        for ch = order
            key = sprintf('etimer:%s.%d', module, ch);
            if any(strcmp({claims.resource}, key))
                helper = ch;
                break
            end
        end
    end
    claims(end + 1) = claim(sprintf('etimer:%s.%d', module, helper), '', blk{1}, 'DK-0031', names); %#ok<AGROW>
end
end

function c = claim(res, val, blk, id, names)
pad = '';
tok = regexp(res, '^pad:(\d+)$', 'tokens', 'once');
if ~isempty(tok)
    n = str2double(tok{1});
    pad = sprintf('MSCR%d', n);
    if isKey(names, n)
        pad = names(n);
    end
end
c = struct('resource', res, 'shared', ~isempty(val), 'value', erase(val, '='), ...
    'blockPath', blk, 'blockId', id, 'pad', pad);
end

function t = expand(template, blk, params)
% Replace each {name} with the block's numeric value of that parameter.
t = template;
for q = params
    token = ['{' q{1}.name '}'];
    if contains(t, token)
        t = strrep(t, token, sprintf('%d', dkParamValue(blk, q{1})));
    end
end
end

function m = boardAliases(headerFile)
d = regexp(fileread(headerFile), '#define\s+DK_BOARD_(\w+)\s+(\d+)U', 'tokens');
m = containers.Map();
for i = 1:numel(d)
    m(d{i}{1}) = str2double(d{i}{2});
end
end

function m = padNames(pinsFile)
p = jsondecode(fileread(pinsFile)).pads;
if ~iscell(p)
    p = num2cell(p);
end
m = containers.Map(cellfun(@(x) x.mscr, p), cellfun(@(x) x.name, p, 'UniformOutput', false));
end

function name = resolveAlias(name, board)
colors = {'RED', 'GREEN', 'BLUE'};
tok = regexp(name, '^pad:board\.led\.(\d+)$', 'tokens', 'once');
if ~isempty(tok)
    name = sprintf('pad:%d', board(['LED_' colors{str2double(tok{1}) + 1} '_PAD']));
    return
end
tok = regexp(name, '^pad:board\.sw\.(\d+)$', 'tokens', 'once');
if ~isempty(tok)
    name = sprintf('pad:%d', board(sprintf('SW%d_PAD', str2double(tok{1}) + 1)));
    return
end
if strcmp(name, 'adcch:board.pot')
    name = sprintf('adcch:%d.%d', board('POT_ADC_MODULE'), board('POT_ADC_CH'));
end
if strcmp(name, 'adcmod:board.pot')
    name = sprintf('adcmod:%d', board('POT_ADC_MODULE'));
end
end

function r = optionClaims(b, blk)
% Claims carried by the options the block has chosen, as a row cell.
r = {};
for q = asCell(b.params)
    if ~isfield(q{1}, 'options') || isempty(q{1}.options)
        continue
    end
    o = asCell(q{1}.options);
    hit = o(cellfun(@(x) x.value == dkParamValue(blk, q{1}), o));
    if ~isempty(hit) && isfield(hit{1}, 'claims') && ~isempty(hit{1}.claims)
        r = [r, reshape(cellstr(hit{1}.claims), 1, [])]; %#ok<AGROW> one or two per block.
    end
end
end

function r = resourceList(b)
% Resource templates of block spec b as a row cell; an entry without claims decodes as [].
if ~isfield(b, 'resources') || isempty(b.resources)
    r = {};
else
    r = reshape(cellstr(b.resources), 1, []);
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
