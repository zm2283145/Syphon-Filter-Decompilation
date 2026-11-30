#include "game_draft.h"
sint32 sf_CobjAddCollisionBoxGobj(sint32 owner,sint32 unused_1,sint32 unused_2,sint8 enable_bit_1,sint8 enable_bit_2)
{
    uint32 target;
    FUNCTION_MARKER(0x80073D88u,"SCUS_942.40");
    (void)unused_1;(void)unused_2;
    if(enable_bit_1){
        target=*SF_DRAFT_PTR(volatile uint32,(uint32)owner+8u);
        *SF_DRAFT_PTR(volatile uint8,target+11u)|=2u;
    }
    if(enable_bit_2){
        target=*SF_DRAFT_PTR(volatile uint32,(uint32)owner+8u);
        *SF_DRAFT_PTR(volatile uint8,target+11u)|=4u;
    }
    return 1;
}
sint32 sf_CobjRemoveCollisionBoxGobj(sint32 owner)
{
    uint32 target;
    FUNCTION_MARKER(0x80073DD8u,"SCUS_942.40");
    target=*SF_DRAFT_PTR(volatile uint32,(uint32)owner+8u);
    *SF_DRAFT_PTR(volatile uint8,target+11u)&=0xf9u;
    return 1;
}
