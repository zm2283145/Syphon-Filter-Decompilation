#include "game_draft.h"
uint32 sf_ApplyTransposeMatrixLV(uint32 matrix, uint32 input, uint32 output);
sint32 sf_EGSGeometry_ReverseTransformVector(sint32 input, sint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2338u, "SCUS_942.40");
    sf_ApplyTransposeMatrixLV((uint32)matrix, (uint32)input, output);
    return 0;
}

#include "game_draft.h"
sint32 sf_EGSGeometryFIX_VectorGetAngleFromXZPlane(uint32 input,uint32 output)
{
    sint32 horizontal;
    FUNCTION_MARKER(0x800E0C00u,"SCUS_942.40");
    sf_EGSMathFIX_VectorGetXZComponent(input,sf_draft_guest_address(&horizontal));
    *SF_DRAFT_PTR(volatile uint32,output)=0u-(uint32)sf_ratan2(*SF_DRAFT_PTR(volatile sint32,input+4u),horizontal);
    return 0;
}
sint32 sf_EGSGeometry_VectorGetXZAngleFromZAxis(uint32 input,uint32 output)
{
    sint32 x,z;
    FUNCTION_MARKER(0x800E0D14u,"SCUS_942.40");
    x=*SF_DRAFT_PTR(volatile sint32,input);
    z=*SF_DRAFT_PTR(volatile sint32,input+8u);
    *SF_DRAFT_PTR(volatile uint32,output)=(uint32)sf_ratan2(x,z);
    return 0;
}
