#include "game_draft.h"

uint32 sf_LevelGameObjectIsInvisibleClass(sint16 index)
{
    uint32 record,definition,model;
    sint32 kind;
    FUNCTION_MARKER(0x800172B4u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 object_word=0x8010f660u,model_word=0x80110490u;
#else
    const uint32 object_word=0x80115cccu,model_word=0x80116b98u;
#endif
    if(index!=666){
        record=*SF_DRAFT_PTR(volatile uint32,object_word)+76u*(uint32)(sint32)index;
        if(record<0x200000u)record|=0x80000000u;
        definition=*SF_DRAFT_PTR(volatile uint32,record);
        model=*SF_DRAFT_PTR(volatile uint32,model_word)+20u*definition;
        if(model<0x200000u)model|=0x80000000u;
        kind=*SF_DRAFT_PTR(volatile sint16,model);
    }else kind=666;
    switch(kind){
    case 14:case 24:case 34:case 93:case 95:case 115:case 116:case 119:
        return 1;
    default:return 0;
    }
}
