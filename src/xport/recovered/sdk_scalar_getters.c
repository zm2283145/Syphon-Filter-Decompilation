#include "game_draft.h"
uint32 sf_CheckCallback(void)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 word=0x80107c4au;
#else
    const uint32 word=0x8010e2b2u;
#endif
    FUNCTION_MARKER(0x800E42D8u,"SCUS_942.40");
    return *SF_DRAFT_PTR(volatile uint16,word);
}

uint32 sf_CdStatus(void)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 word=0x8010e664u;
#else
    const uint32 word=0x80114cccu;
#endif
    FUNCTION_MARKER(0x800ED414u,"SCUS_942.40");
    return *SF_DRAFT_PTR(volatile uint8,word);
}
