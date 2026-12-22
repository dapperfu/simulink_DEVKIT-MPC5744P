function file = build_HelloWorld_coder()
% Purpose: Regenerate HelloWorld_coder.slx next to this script.
% Rationale: The model is generated from the shared spec helloworld_build so
%   it stays functionally identical to the other backend's example.
% Reference: plans/20261222_145005_helloworld-examples.md
here = fileparts(mfilename('fullpath'));
addpath(fileparts(here));
file = helloworld_build('coder', here);
end
