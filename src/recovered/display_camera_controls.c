#include "sf/recovered.h"

int32_t EGSCameraGetFrame(SfAddress *frame)
{
    *frame = gCameraArray.frame_00;
    return 0;
}

void EGSDisplaySetAmbientLight(uint32_t red, uint32_t green, uint32_t blue)
{
    gAmbientLight = (blue << 16) + (green << 8) + red;
}
