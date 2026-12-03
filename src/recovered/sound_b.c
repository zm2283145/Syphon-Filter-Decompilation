#include "sf/recovered.h"

/* Retail MAIN sound wrappers (main-b). Names from prototype SIPHON.MAP. */

void ResetMIDICallback(void)
{
    SoundSeqCallback(-1, 0, 0);
}

void ReverbOff(void)
{
    gReverbOn = 0;
    gReverbWaiting = 0;
    SsUtSetReverbDepth(0, 0);
}

void ReverbOn(void)
{
    gReverbOn = 1;
    gReverbWaiting = 0;
    SsUtSetReverbDepth(gRevDepth, gRevDepth);
}
