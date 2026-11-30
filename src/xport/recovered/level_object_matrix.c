#include "game_draft.h"
#include "../../../include/sf/matrix32.h"
sint32 sf_LevelGetGameObjectMatrix(sint32 index,uint32 output)
{
#ifdef SF_PROTOTYPE_19981111
    const uint32 count_word=0x80110388u,table_word=0x8010f660u;
#else
    const uint32 count_word=0x80116a5cu,table_word=0x80115cccu;
#endif
    uint32 record;
    FUNCTION_MARKER(0x8001704Cu,"SCUS_942.40");
    if(index>=*SF_DRAFT_PTR(volatile sint32,count_word) || index<0)return 0;
    record=*SF_DRAFT_PTR(volatile uint32,table_word)+76u*(uint32)index;
    if(record<0x200000u)record|=0x80000000u;
    sf_get_matrix_copy(SF_DRAFT_PTR(SfMatrix32,output),(uint8 *)SF_DRAFT_PTR(SfMatrix32,record)+4u,4);
    return 1;
}
