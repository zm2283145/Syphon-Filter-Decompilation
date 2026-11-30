#include "sf/recovered.h"
uint32_t EGSDeviceGraphicsGetResolution(uint16_t *width_output,uint16_t *height_output)
{
    *(volatile uint16_t *)width_output=sf_device_resolution_width;
    *(volatile uint16_t *)height_output=sf_device_resolution_height;
    return 0;
}
