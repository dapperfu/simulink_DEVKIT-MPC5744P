function file = buildHelloTickFreeRtosTlc()
% Purpose: Regenerate HelloTick_FreeRTOS_tlc.slx next to this script.
% Rationale: The model comes from the shared specification hellotick_build so the four
%   HelloTick examples stay identical apart from backend and runtime.
% Reference: Req: HT-001, plans/20261224_162120_hellotick-xcp-examples.md
here = fileparts(mfilename('fullpath'));
addpath(fileparts(here));
file = hellotick_build('tlc', 'FreeRTOS', here);
end
