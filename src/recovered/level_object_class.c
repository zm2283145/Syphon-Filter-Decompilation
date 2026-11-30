#include "sf/recovered.h"

uint32_t LevelGameObjectIsInvisibleClass(int16_t index)
{
    int32_t kind;
    uint32_t definition;
    if(index!=666){
        definition=SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00;
        kind=SF_LEVEL_INVISIBLE_MODEL(definition)->class_00;
    }else kind=666;
    switch(kind){
    case 14:case 24:case 34:case 93:case 95:case 115:case 116:case 119:
        return 1;
    default:return 0;
    }
}
