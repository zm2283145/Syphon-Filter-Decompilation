#include "sf/path_point.h"

#ifndef SF_PROTOTYPE_19981111
int32_t PathSetPositionToPoint(void *actor, uint32_t point)
{
    SfVector3 position;
    uint32_t object;
    (void)sf_lower_path_coordinate(actor, point, &position);
    object = SF_PATH_INPUT_WORD(actor, 8u);
    return EGSFrameSetPosition(SF_PATH_FRAME(SF_PATH_WORD(object + 12u)), 0u, &position);
}
#endif
