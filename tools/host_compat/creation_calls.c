#include "game_draft.h"
static SfCreationHook hook;
static uint32_t errors;
void sf_test_creation_hook(SfCreationHook value){hook=value;errors=0;}
uint32_t sf_test_creation_errors(void){return errors;}
#ifdef SF_TEXTURE_HOG_CONTRACT_TEST
sint32 sf_texture_hog_get_block_by_name_guest(sint32 archive,sint32 name,uint32 output)
{
    if (hook==NULL){++errors;return -1;}
    return (sint32)hook(0,(uint32)archive,(uint32)name,output);
}
#endif
uint32 sf_GsGetTimInfo(uint32 data,uint32 output)
{
    if (hook==NULL){++errors;return 0xffffffffu;}
    return hook(1,data,output,0);
}
