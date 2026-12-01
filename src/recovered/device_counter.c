#include "sf/recovered.h"

uint32_t EGSDeviceCounterInitSystemClock(void)
{
    sf_clock_opaque_word0 = 0;
    sf_clock_opaque_word1 = 0;
    sf_clock_opaque_byte8 = 0;
    sf_native_set_vsync(SF_CLOCK_SERVICE_WORD);
    return 0;
}
