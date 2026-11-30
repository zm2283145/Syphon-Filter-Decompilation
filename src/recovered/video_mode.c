#include "sf/recovered.h"

uint32_t SetVideoMode(uint32_t value)
{
    uint32_t previous=sf_video_mode_word[0];
    sf_video_mode_word[0]=value;
    return previous;
}

uint32_t EGSDeviceSetVideoType(uint32_t value)
{
    return SetVideoMode((uint32_t)(int32_t)(int16_t)value);
}

int32_t EGSDeviceGetVideoType(void)
{
    return (int16_t)GetVideoMode();
}
