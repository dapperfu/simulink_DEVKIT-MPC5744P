/* Stand-in for an ERT multitasking model with two rates (1 ms, 500 ms), so
 * the runtime links without Embedded Coder. Not product code.
 * Reference: plans/20261222_170714_freertos-runtime-wiring.md */
#ifndef STANDIN_H
#define STANDIN_H
void standin_initialize(void);
void standin_step0(void);
void standin_step1(void);
#endif
