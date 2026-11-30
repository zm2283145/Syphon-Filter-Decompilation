/* Isolated test contracts; canonical ListRemove is never replaced here. */
#include "game_draft.h"
#include "sf/recovered.h"
static SfStreamHook remove_hook,cd_hook;
static uint32 errors;
void sf_test_stream_hooks(SfStreamHook remove,SfStreamHook cd)
{ remove_hook=remove;cd_hook=cd;errors=0; }
uint32 sf_test_stream_errors(void){return errors;}
uint32 sf_CdControlF(uint8 command,uint32 parameter)
{
    if(cd_hook==NULL){++errors;return 0;}
    return cd_hook(command,parameter);
}
#ifdef SF_STREAM_REMOVE_CONTRACT_TEST
void sf_stream_list_remove_guest(uint32 head,uint32 node)
{
    if(remove_hook==NULL){++errors;return;}
    (void)remove_hook(head,node);
}
void sf_stream_list_remove(uint32_t *head,uint32_t node)
{ sf_stream_list_remove_guest(sf_draft_guest_address(head),node); }
#endif
