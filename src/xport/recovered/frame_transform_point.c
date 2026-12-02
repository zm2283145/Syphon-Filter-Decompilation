#include "sf/frame_transform.h"
sint32 sf_EGSFrameTransformPoint(sint32 point,uint32 frame,uint32 relative,uint32 output)
{
    uint32 *out=SF_DRAFT_PTR(uint32,output);
    uint32 matrix[8];
    sint32 status;
    uint32 z;
    status=sf_EGSFrameGetMatrix(frame,relative,sf_draft_guest_address(matrix));
    (void)sf_ApplyMatrixLV(sf_draft_guest_address(matrix),(uint32)point,output);
    SF_FRAME_W32(out,0,SF_FRAME_R32(out,0)+SF_FRAME_R32(matrix,5));
    z=SF_FRAME_R32(out,2);
    SF_FRAME_W32(out,1,SF_FRAME_R32(out,1)+SF_FRAME_R32(matrix,6));
    SF_FRAME_W32(out,2,z+SF_FRAME_R32(matrix,7));
    return status;
}
