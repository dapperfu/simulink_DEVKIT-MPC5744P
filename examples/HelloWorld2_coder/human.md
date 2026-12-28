This rtw output is 10 years of thinking, planning, and waiting for the tools to catch up.

- llvm-e200 toolchain, for compiling withouth gcc or paid compiler
- qemu-eabi & qemu-eabi-sil, for SIL emulation of e200 core flash files with hooks to do embedded stuffs.
- devkit-mpc5744p-sil, a GUI and SIL for the DEVKIT-MPC5744P
- simulink_DEVKIT-MPC5744P, a dual path .tlc/S-Funcn & MATLAB System Object.

CAN Works.
XCP-over-CAN Works.
The green lights blinks.

The red LED toggles. 
The blue LED respods to `cansend can0 0c0#01` to turn on light. `00` to turn it off.

Tested on SIL Bench & Actual Hardware.
