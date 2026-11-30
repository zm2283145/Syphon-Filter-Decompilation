/* Typed guest/native boundaries. These adapters supply no math algorithm. */
#include "sf/recovered.h"
#include "game_draft.h"
#ifdef SF_GET_MATRIX_CALLER_CONTRACT_TEST
sint32 sf_EGSFrameGetMatrix(uint32 frame,uint32 relative,sint32 matrix)
{return EGSFrameGetMatrix(frame,relative,SF_DRAFT_PTR(uint32,(uint32)matrix));}
#endif

uint32 sf_ApplyTransposeMatrixLV(uint32 matrix,uint32 input,uint32 output)
{
    SfOffset4 *result=ApplyTransposeMatrixLV(SF_DRAFT_PTR(uint32,matrix),SF_DRAFT_PTR(SfOffset4,input),SF_DRAFT_PTR(SfOffset4,output));
    return sf_draft_guest_address(result);
}
#ifdef SF_SETTER_MATH_CONTRACT_TEST
sint32 sf_EGSGeometryFIX_VectorGetAngleFromXZPlane(uint32 input,uint32 output)
{return EGSGeometryFIX_VectorGetAngleFromXZPlane(SF_DRAFT_PTR(SfOffset4,input),SF_DRAFT_PTR(uint32,output));}
#endif
#ifdef SF_SETTER_MATH_CONTRACT_TEST
sint32 sf_EGSGeometry_VectorGetXZAngleFromZAxis(uint32 input,uint32 output)
{return EGSGeometry_VectorGetXZAngleFromZAxis(SF_DRAFT_PTR(SfOffset4,input),SF_DRAFT_PTR(uint32,output));}
#endif
