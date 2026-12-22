function map = blockClasses()
% Purpose: Map each stable block ID to its Path B System object class.
% Rationale: Read from the classes' own BlockId constants, so the map cannot
%   drift from the code.
% Reference: Req: DP-002-1, LIB-002, plans/20261222_125823_path-b-system-object-target.md
pkg = meta.package.fromName('devkit_MPC5744P_coder');
map = containers.Map();
for c = pkg.ClassList'
    if c.Abstract || ~any(strcmp({c.SuperclassList.Name}, 'devkit_MPC5744P_coder.DriverBlock'))
        continue
    end
    p = c.PropertyList(strcmp({c.PropertyList.Name}, 'BlockId'));
    map(p.DefaultValue) = c.Name;
end
end
