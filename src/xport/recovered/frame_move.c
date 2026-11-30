#include "game_draft.h"

sint32 sf_EGSFrameSetPositionLocal(uint32 frame,uint32 position)
{
    FUNCTION_MARKER(0x800DC978u,"SCUS_942.40");
    return sf_EGSFrameSetPosition(frame,frame,position);
}

sint32 sf_EGSFrameMove(uint32 frame,uint32 relative,uint32 delta)
{
    uint32 position[3];
    uint32 temporary=sf_draft_guest_address(position);
    sint32 result;
    FUNCTION_MARKER(0x800DC9D8u,"SCUS_942.40");
    result=sf_EGSFrameGetPosition(frame,relative,temporary);
    *SF_DRAFT_PTR(volatile uint32,temporary)+=*SF_DRAFT_PTR(volatile uint32,delta);
    *SF_DRAFT_PTR(volatile uint32,temporary+4u)+=*SF_DRAFT_PTR(volatile uint32,delta+4u);
    *SF_DRAFT_PTR(volatile uint32,temporary+8u)+=*SF_DRAFT_PTR(volatile uint32,delta+8u);
    if(!result)result=sf_EGSFrameSetPosition(frame,relative,temporary);
    return result;
}

sint32 sf_EGSFrameMoveLocal(uint32 frame,uint32 delta)
{
    FUNCTION_MARKER(0x800DCA6Cu,"SCUS_942.40");
    return sf_EGSFrameMove(frame,frame,delta);
}
