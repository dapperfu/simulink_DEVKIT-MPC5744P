#include "xcp.h"
#include "HelloWorld2_coder.h"

/* XCP calibrations (Simulink.Parameter) and measurements (Simulink.Signal). */
extern __typeof__(greenFreqHighHz) XCP_CAL(greenFreqHighHz);
extern __typeof__(greenFreqLowHz) XCP_CAL(greenFreqLowHz);
extern __typeof__(tauFast) XCP_CAL(tauFast);
extern __typeof__(tauSlow) XCP_CAL(tauSlow);
extern __typeof__(sw1Float) XCP_MEAS(sw1Float, "xcp");
extern __typeof__(sw1Filt1s) XCP_MEAS(sw1Filt1s, "xcp");
extern __typeof__(sw1Filt10s) XCP_MEAS(sw1Filt10s, "xcp");
extern __typeof__(greenFreqHz) XCP_MEAS(greenFreqHz, "xcp");
extern __typeof__(potRaw) XCP_MEAS(potRaw, "xcp");
extern __typeof__(heartbeat) XCP_MEAS(heartbeat, "xcp");
extern __typeof__(sw1Raw) XCP_MEAS(sw1Raw, "xcp");
extern __typeof__(squareWave) XCP_MEAS(squareWave, "xcp");
extern __typeof__(sw2Pressed) XCP_MEAS(sw2Pressed, "xcp");
extern __typeof__(greenLed) XCP_MEAS(greenLed, "xcp");
extern __typeof__(blueCmd) XCP_MEAS(blueCmd, "xcp");
