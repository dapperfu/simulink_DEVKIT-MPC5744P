function blk = vendorPin(parent, name, xy, pin, initHigh)
% Purpose: Add the output block that drives one vendor LED or pad, inheriting its rate.
% Rationale: Board RGB LED channels take a colour ("Red"); any other pad takes its SIUL2 name
%   ("PA[4]") on a Digital Output, whose level before the first step is initHigh. The status
%   output is terminated.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
lib = 'devkit_MPC5744P_coder/';
blk = [parent '/' name];
if any(strcmp(pin, {'Red', 'Green', 'Blue'}))
    add_block([lib 'Board RGB LED Channel'], blk, 'Position', [xy xy + [120 50]]);
    vendorPopup(blk, 'color', pin);
else
    add_block([lib 'SIUL2 Digital Output'], blk, 'Position', [xy xy + [120 50]]);
    vendorPopup(blk, 'pad', [pin ' ']);
    if nargin > 4 && initHigh
        vendorPopup(blk, 'init_level', 'High');
    end
end
set_param(blk, 'sample_time', '-1');
t = [parent '/' name ' status'];
add_block('simulink/Sinks/Terminator', t, 'Position', [xy + [160 15] xy + [180 35]]);
add_line(parent, [name '/1'], [name ' status/1']);
end
