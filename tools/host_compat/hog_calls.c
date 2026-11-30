#include "game_draft.h"
static SfHogHook hook;
static uint32_t errors;
void sf_test_hog_hook(SfHogHook value){hook=value;errors=0;}
uint32_t sf_test_hog_errors(void){return errors;}
sint32 sf_strcmp(uint32 left,uint32 right)
{
    if (hook==NULL){++errors;return 1;}
    return (sint32)hook(left,right);
}
