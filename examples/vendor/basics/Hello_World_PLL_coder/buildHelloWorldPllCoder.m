function file = buildHelloWorldPllCoder()
% Purpose: Regenerate Hello_World_PLL_coder.slx, the Path B remake of the vendor
%   basics/Hello_World_PLL example: PLL0 runs the core at 160 MHz, CLKOUT0 gives PLL0 / 10 =
%   16 MHz on PB6, and the red LED is lit.
% Assumptions: devkit_MPC5744P_init('coder') has run.
% Reference: Req: HW-12-2, plans/20261223_025308_vendor-example-coder-remakes.md
here = fileparts(mfilename('fullpath'));
addpath(fullfile(fileparts(fileparts(here)), 'tools'));
file = vendorRedClockout('Hello_World_PLL_coder', here, '160 MHz', 'PLL0 160 MHz / 10 ');
end
