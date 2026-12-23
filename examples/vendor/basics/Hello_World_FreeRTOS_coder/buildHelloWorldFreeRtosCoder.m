function file = buildHelloWorldFreeRtosCoder()
% Purpose: Regenerate Hello_World_FreeRTOS_coder.slx, the Path B remake of the vendor
%   basics/Hello_World_FreeRTOS example.
% Rationale: The vendor's three FreeRTOS tasks each toggle one RGB colour after vTaskDelay; here
%   each is a rate of one model. The red, green and blue toggles also drive PA0, PA1 and PA2,
%   which the vendor sets high at initialization and then to the LED net level (low while lit).
% Assumptions: devkit_MPC5744P_init('coder') has run.
% Reference: plans/20261223_025308_vendor-example-coder-remakes.md
% Reference: /projects/DEVKIT-MPC5744P-Examples/examples/basics/Hello_World_FreeRTOS/description.txt
here = fileparts(mfilename('fullpath'));
addpath(fullfile(fileparts(fileparts(here)), 'tools'));
m = vendorModel('Hello_World_FreeRTOS_coder', 1e-3);
vendorToggle(m, 'Red task 2000 ms', [40 40], 2.0, {'Red', 'PA[0]'}, [true false], [false true]);
vendorToggle(m, 'Green task 1000 ms', [40 140], 1.0, {'Green', 'PA[1]'}, [true false], [false true]);
vendorToggle(m, 'Blue task 4000 ms', [40 240], 4.0, {'Blue', 'PA[2]'}, [true false], [false true]);
file = vendorSave(m, here);
end
