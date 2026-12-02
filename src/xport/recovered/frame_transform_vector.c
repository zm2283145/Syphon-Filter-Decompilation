#include "sf/frame_transform.h"
sint32 sf_EGSFrameTransformVector(sint32 point,uint32 frame,uint32 relative,sint32 output)
{
    char matrix[32];
    sint32 status;
    status=sf_EGSFrameGetRotationMatrix(frame,relative,sf_draft_guest_address(matrix));
    (void)sf_ApplyMatrixLV(sf_draft_guest_address(matrix),(uint32)point,(uint32)output);
    return status;
}
