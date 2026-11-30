#include "game_draft.h"
sint32 sf_LevelGetModel(sint32 name,uint32 output)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 global_word=0x801102fcu;
#else
    const uint32 global_word=0x801169c8u;
#endif
    sint32 result;
    FUNCTION_MARKER(0x80017270u,"SCUS_942.40");
    result=sf_EGSHogGetBlockByName((sint32)*SF_DRAFT_PTR(volatile uint32,global_word),name,output);
    if(result){
        uint32 address=output;
        if(address<0x200000u)address|=0x80000000u;
        *SF_DRAFT_PTR(volatile uint32,address)=0;
    }
    return result;
}

sint32 sf_LevelGetHMDModel(sint32 name,sint32 output)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 global_word=0x801102fcu;
#else
    const uint32 global_word=0x801169c8u;
#endif
    FUNCTION_MARKER(0x80017244u,"SCUS_942.40");
    return sf_EGSHogGetBlockByName((sint32)*SF_DRAFT_PTR(volatile uint32,global_word),name,(uint32)output);
}
