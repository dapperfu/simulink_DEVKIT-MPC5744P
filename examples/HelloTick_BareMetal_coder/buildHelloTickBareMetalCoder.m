function file = buildHelloTickBareMetalCoder()
% Purpose: Regenerate HelloTick_BareMetal_coder.slx next to this script.
% Rationale: The model comes from the shared specification hellotick_build so the four
%   HelloTick examples stay identical apart from backend and runtime.
% Reference: Req: HT-001, plans/20261224_162120_hellotick-xcp-examples.md
here = fileparts(mfilename('fullpath'));
addpath(fileparts(here));
file = hellotick_build('coder', 'BareMetal', here);
end
