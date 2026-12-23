#include "xcp.h"
#include "HelloWorld_coder.h"

/* XCP calibrations (Simulink.Parameter) and measurements (Simulink.Signal). */
extern __typeof__(BlueEnable) XCP_CAL(BlueEnable);
extern __typeof__(RedEnable) XCP_CAL(RedEnable);
