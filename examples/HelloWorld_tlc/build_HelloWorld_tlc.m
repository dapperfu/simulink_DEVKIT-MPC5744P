function file = build_HelloWorld_tlc()
% Purpose: Regenerate HelloWorld_tlc.slx next to this script.
% Rationale: The model is generated from the shared spec helloworld_build so
%   it stays functionally identical to the other backend's example.
% Reference: plans/20261222_145005_helloworld-examples.md
here = fileparts(mfilename('fullpath'));
addpath(fileparts(here));
file = helloworld_build('tlc', here);
end
