#include "game_draft.h"

uint32 sf_SetVideoMode(uint32 value);
uint32 sf_GetVideoMode(void);

uint32 sf_SetVideoMode(uint32 value)
{
    FUNCTION_MARKER(0x800E4C54u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x80108d50u;
#else
    const uint32 address=0x8010f3b8u;
#endif
    uint32 previous=*SF_DRAFT_PTR(volatile uint32,address);
    *SF_DRAFT_PTR(volatile uint32,address)=value;
    return previous;
}

uint32 sf_EGSDeviceSetVideoType(uint32 value)
{
    FUNCTION_MARKER(0x800D7758u,"SCUS_942.40");
    return sf_SetVideoMode((uint32)(sint32)(sint16)value);
}

sint32 sf_EGSDeviceGetVideoType(void)
{
    FUNCTION_MARKER(0x800D777Cu,"SCUS_942.40");
    return (sint32)(sint16)sf_GetVideoMode();
}
