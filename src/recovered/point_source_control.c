#include "sf/recovered.h"

uint32_t EGSDisplayPointSourceOn(uint32_t slot)
{
    uint32_t node;
    if (SF_POINT_CONTROL(slot)->node || !SF_POINT_CONTROL(slot)->frame)
        return 0;
    node = EGSListAdd(gPointSourceList, slot);
    SF_POINT_CONTROL(slot)->node = node;
    return 1;
}

uint32_t EGSDisplayPointSourceOff(uint32_t slot)
{
    uint32_t node;
    node = SF_POINT_CONTROL(slot)->node;
    if (!node)
        return 0;
    EGSListRemove(gPointSourceList, node);
    SF_POINT_CONTROL(slot)->node = 0;
    return 1;
}
