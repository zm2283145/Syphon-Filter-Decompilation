#include "game_draft.h"
void sf_texture_list_remove_guest(uint32 head,uint32 node)
{
    sf_EGSListRemove(head,node);
}
void sf_texture_delete_sprite_guest(uint32 window,uint32 sprite)
{
    const uint32 args[2]={window,sprite};
#ifdef SF_PROTOTYPE_19981111
    (void)sf_draft_call(0x800C2AC4u,2,args);
#else
    (void)sf_draft_call(0x800C7B68u,2,args);
#endif
}
