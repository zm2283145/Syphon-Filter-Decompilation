#include "game_draft.h"
#include "sf/recovered.h"
static SfListRemoveHook remove_hook;
static uint32_t remove_errors;
void sf_test_list_set_remove_hook(SfListRemoveHook hook){remove_hook=hook;remove_errors=0;}
uint32_t sf_test_list_remove_errors(void){return remove_errors;}
void sf_list_remove(uint32_t *head,uint32_t node)
{
    if (remove_hook==NULL){++remove_errors;return;}
    remove_hook((uintptr_t)head,node);
}
void sf_list_remove_guest(uint32 head,uint32 node)
{
    if (remove_hook==NULL){++remove_errors;return;}
    remove_hook((uintptr_t)head,node);
}
