#include "game_draft.h"

sint32 sf_EGSFrameGetLocalX(uint32 frame,uint32 relative,uint32 output)
{
    uint32 matrix[8];
    uint32 temporary=sf_draft_guest_address(matrix);
    FUNCTION_MARKER(0x800DCACCu,"SCUS_942.40");
    sf_EGSFrameGetRotationMatrix(frame,relative,temporary);
    *SF_DRAFT_PTR(volatile uint32,output)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary);
    *SF_DRAFT_PTR(volatile uint32,output+4u)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+6u);
    *SF_DRAFT_PTR(volatile uint32,output+8u)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+12u);
    return 0;
}

sint32 sf_EGSFrameGetLocalY(uint32 frame,uint32 relative,uint32 output)
{
    uint32 matrix[8];
    uint32 temporary=sf_draft_guest_address(matrix);
    FUNCTION_MARKER(0x800DCB1Cu,"SCUS_942.40");
    sf_EGSFrameGetRotationMatrix(frame,relative,temporary);
    *SF_DRAFT_PTR(volatile uint32,output)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+2u);
    *SF_DRAFT_PTR(volatile uint32,output+4u)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+8u);
    *SF_DRAFT_PTR(volatile uint32,output+8u)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+14u);
    return 0;
}

sint32 sf_EGSFrameGetLocalZ(uint32 frame,uint32 relative,uint32 output)
{
    uint32 matrix[8];
    uint32 temporary=sf_draft_guest_address(matrix);
    FUNCTION_MARKER(0x800DCB6Cu,"SCUS_942.40");
    sf_EGSFrameGetRotationMatrix(frame,relative,temporary);
    *SF_DRAFT_PTR(volatile uint32,output)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+4u);
    *SF_DRAFT_PTR(volatile uint32,output+4u)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+10u);
    *SF_DRAFT_PTR(volatile uint32,output+8u)=(uint32)(sint32)*SF_DRAFT_PTR(volatile sint16,temporary+16u);
    return 0;
}
