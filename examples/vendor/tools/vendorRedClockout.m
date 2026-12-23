function file = vendorRedClockout(name, outDir, sysclk, clkout)
% Purpose: Build a Hello_World style remake: the red LED lit steadily and CLKOUT0 on PB6.
% Rationale: Vendor Hello_World and Hello_World_PLL differ only in the system clock and the
%   CLKOUT source; the Clock Config block sets both, and a 1 s rate holds the red LED on.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
m = vendorModel(name, 1e-3);
cfg = [m '/Clock Config'];
src = find_system('devkit_MPC5744P_coder', 'SearchDepth', 1, 'Tag', 'DK-0111');
add_block(src{1}, cfg, 'Position', [300 40 460 100]);
vendorPopup(cfg, 'sysclk', sysclk);
vendorPopup(cfg, 'clkout', clkout);
s = vendorRate(m, 'Red LED on', [40 40], '1');
add_block('simulink/Sources/Constant', [s '/On'], 'Value', 'true', 'Position', [40 50 70 80]);
vendorPin(s, 'Red', [140 40], 'Red');
add_line(s, 'On/1', 'Red/1');
file = vendorSave(m, outDir);
end
