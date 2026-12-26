function file = humantrampoline_build(backend)
% Purpose: Make HumanTrampolineTLC or HumanTrampolineCoder from the hand-drawn HumanTrampoline
%   model: red LED pulses every 1 s, green every 2 s, on the Trampoline runtime.
% Rationale: The source model mixed Path A library blocks with the Path B target. Each copy now
%   uses one backend's blocks and that backend's target, so neither needs the other library.
% Assumptions: devkit_MPC5744P_init() has put both libraries on the path.
% Constraints: Block positions, lines and parameters come from HumanTrampoline.slx unchanged.
% Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
arguments
    backend (1,:) char {mustBeMember(backend, {'tlc', 'coder'})}
end
here = fileparts(mfilename('fullpath'));
src = 'HumanTrampoline';
names = struct('tlc', 'HumanTrampolineTLC', 'coder', 'HumanTrampolineCoder');
m = names.(backend);
lib = ['devkit_MPC5744P_' backend];
outDir = fullfile(here, m);
for n = {m, src}
    if bdIsLoaded(n{1})
        close_system(n{1}, 0);
    end
end
load_system(fullfile(here, src, [src '.slx']));
load_system(lib);
if ~isfolder(outDir)
    mkdir(outDir);
end
file = fullfile(outDir, [m '.slx']);
save_system(src, file);
closer = onCleanup(@() close_system(m, 0));

% Point every DEVKIT library link at the chosen backend, keeping the dialog values. replace_block
% swaps all blocks with one reference at once, so record every block's values before any swap.
linked = find_system(m, 'LookUnderMasks', 'none', 'FollowLinks', 'off', 'Type', 'Block');
linked = linked(startsWith(get_param(linked, 'ReferenceBlock'), 'devkit_MPC5744P_'));
vals = cellfun(@dialogValues, linked, 'UniformOutput', false);
refs = unique(get_param(linked, 'ReferenceBlock'));
for k = 1:numel(refs)
    newRef = [lib refs{k}(strfind(refs{k}, '/'):end)];
    if ~strcmp(refs{k}, newRef)
        replace_block(m, 'ReferenceBlock', refs{k}, newRef, 'noprompt');
    end
end
for k = 1:numel(linked)
    f = fieldnames(vals{k});
    for j = 1:numel(f)
        set_param(linked{k}, f{j}, vals{k}.(f{j}));
    end
end

if strcmp(backend, 'tlc')
    set_param(m, 'SystemTargetFile', 'devkit_MPC5744P_tlc.tlc');
    set_param(m, 'DkRuntime', 'Trampoline', 'DkMemory', 'Flash');
else
    cs = devkit_MPC5744P_coder.targetConfig('Runtime', 'trampoline', 'Memory', 'flash');
    attachConfigSet(m, cs, true);
    setActiveConfigSet(m, cs.Name);
end
set_param(m, 'Solver', 'FixedStepDiscrete', 'FixedStep', 'auto');
save_system(m, file);
end

function vals = dialogValues(blk)
% Char-valued mask parameters of a block, by name.
vals = struct();
dp = get_param(blk, 'DialogParameters');
if ~isstruct(dp)
    return
end
f = fieldnames(dp);
for j = 1:numel(f)
    v = get_param(blk, f{j});
    if ischar(v)
        vals.(f{j}) = v;
    end
end
end
