function file = buildHelloWorldCoder()
% Purpose: Regenerate Hello_World_coder.slx, the Path B remake of the vendor basics/Hello_World
%   example: the core stays on the 16 MHz internal RC oscillator, CLKOUT0 gives IRC / 10 =
%   1.6 MHz on PB6, and the red LED is lit.
% Assumptions: devkit_MPC5744P_init('coder') has run.
% Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
here = fileparts(mfilename('fullpath'));
addpath(fullfile(fileparts(fileparts(here)), 'tools'));
file = vendorRedClockout('Hello_World_coder', here, '16 MHz', 'IRC 16 MHz / 10 ');
end
