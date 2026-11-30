#include "game_draft.h"

void sf_SetMIDIVolPan(uint32 volume_word,uint32 pan_word)
{
    FUNCTION_MARKER(0x800C5D58u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x8010fd7cu;
#else
    const uint32 address=0x8011641cu;
#endif
    *SF_DRAFT_PTR(volatile uint16,address)=(uint16)volume_word;
    *SF_DRAFT_PTR(volatile uint16,address+2u)=(uint16)pan_word;
}

uint32 sf_GetVideoMode(void)
{
    FUNCTION_MARKER(0x800E4C68u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x80108d50u;
#else
    const uint32 address=0x8010f3b8u;
#endif
    return *SF_DRAFT_PTR(volatile uint32,address);
}
