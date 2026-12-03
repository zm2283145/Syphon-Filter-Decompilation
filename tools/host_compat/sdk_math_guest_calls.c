/* Explicit unverified SDK hooks bridge guest32 to resolved native pointers. */
#include "game_draft.h"
#include "sf/recovered.h"
#if !defined(SF_FRAME_SDK_CONTRACT_TEST) && !defined(SF_REAL_FRAME_TRANSFORM_POINT)
sint32 sf_EGSFrameTransformPoint(sint32 input,uint32 from,uint32 to,uint32 output)
{
    return EGSFrameTransformPoint(SF_DRAFT_PTR(SfVector3,(uint32)input),from,to,SF_DRAFT_PTR(SfVector3,output));
}
#endif
#ifdef SF_PROTOTYPE_19981111
/* Prototype builds: the retail-only exact guest (src/xport/recovered/main_b_guest.c) is not linked. */
sint32 sf_EGSMath_MatrixInvert(uint32 input,uint32 output)
{
    return EGSMath_MatrixInvert(SF_DRAFT_PTR(SfFrame,input),SF_DRAFT_PTR(SfMatrix32,output));
}
#endif
uint32 sf_ApplyMatrixLV(uint32 matrix,uint32 input,uint32 output)
{
    return (uint32)ApplyMatrixLV(SF_DRAFT_PTR(SfMatrix32,matrix),SF_DRAFT_PTR(SfVector3,input),SF_DRAFT_PTR(SfVector3,output));
}
sint32 sf_TransposeMatrix(uint32 input,sint32 output)
{
    return TransposeMatrix(SF_DRAFT_PTR(SfMatrix32,input),SF_DRAFT_PTR(SfMatrix32,(uint32)output));
}
uint32 sf_MulMatrix0(uint32 left,uint32 right,uint32 output)
{
    return (uint32)MulMatrix0(SF_DRAFT_PTR(SfMatrix32,left),SF_DRAFT_PTR(SfMatrix32,right),SF_DRAFT_PTR(SfMatrix32,output));
}
