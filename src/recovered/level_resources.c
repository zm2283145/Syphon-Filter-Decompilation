#include "sf/recovered.h"
uint32_t LevelGetModel(const char *name,uint32_t *output)
{
    uint32_t result=EGSHogGetBlockByName(SF_LEVEL_PERM_HOG,name,output);
    if(result)*SF_HOG_OUTPUT(output)=0;
    return result;
}

uint32_t LevelGetHMDModel(const char *name,uint32_t *output)
{
    return EGSHogGetBlockByName(SF_LEVEL_PERM_HOG,name,output);
}
