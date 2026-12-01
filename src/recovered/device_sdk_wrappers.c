#include "sf/recovered.h"

int32_t EGSDeviceGraphicsGetDrawingEnvironment(uint32_t *output)
{
    *output = SF_DRAWENV_WORD;
    return 0;
}

uint32_t EGSDeviceCdInit(void)
{
    CdInit();
    sf_CdControl(14u, 128, 0);
    return 0;
}
