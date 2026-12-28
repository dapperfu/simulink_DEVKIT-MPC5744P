/* Stand-in model steps: count calls so a debugger or XCP can see them run.
 * Reference: plans/20261222_170714_freertos-runtime-wiring.md */
#include <stdint.h>
#include "standin.h"
volatile uint32_t standin_n0;
volatile uint32_t standin_n1;
void standin_initialize(void) { standin_n0 = 0U; standin_n1 = 0U; }
void standin_step0(void) { standin_n0++; }
void standin_step1(void) { standin_n1++; }
