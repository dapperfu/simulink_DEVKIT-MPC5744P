function vendorPopup(blk, param, text)
% Purpose: Select the dropdown entry of a block parameter whose label contains text.
% Rationale: Labels carry units and pins ("PA[4] (4)"); builders name the part that matters.
% Constraints: Exactly one label must match, so a renamed option fails loudly.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
opts = get_param(blk, 'MaskStyles');
names = get_param(blk, 'MaskNames');
k = strcmp(names, param);
assert(any(k), 'devkit_MPC5744P:vendor:param', '%s has no parameter %s.', blk, param);
labels = regexp(regexprep(opts{k}, '^popup\((.*)\)$', '$1'), '\|', 'split');
hit = labels(contains(labels, text));
assert(isscalar(hit), 'devkit_MPC5744P:vendor:option', ...
    '%s %s: %d options contain "%s".', blk, param, numel(hit), text);
set_param(blk, param, hit{1});
end
