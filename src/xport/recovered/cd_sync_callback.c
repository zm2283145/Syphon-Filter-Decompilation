#include "game_draft.h"
uint32 sf_CdSyncCallback(uint32 callback_word)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 word=0x8010e658u;
#else
    const uint32 word=0x80114cc0u;
#endif
    uint32 previous;
    FUNCTION_MARKER(0x800ED598u,"SCUS_942.40");
    previous=*SF_DRAFT_PTR(volatile uint32,word);
    *SF_DRAFT_PTR(volatile uint32,word)=callback_word;
    return previous;
}
