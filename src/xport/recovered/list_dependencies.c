#include "game_draft.h"
/* Unknown assertion implementation stays at its observed four-word ABI. */
void sf_list_add_assert_guest(uint32 failed,uint32 message,uint32 filename,sint32 line)
{
    const uint32 args[4]={failed,message,filename,(uint32)line};
#ifdef SF_PROTOTYPE_19981111
    (void)sf_draft_call(0x800D7854u,4,args);
#else
    (void)sf_draft_call(0x800DDC34u,4,args);
#endif
}


/* Preserve this void caller boundary without changing Remove's numeric callers. */
void sf_list_remove_guest(uint32 head,uint32 node)
{
    const uint32 args[2]={head,node};
#ifdef SF_PROTOTYPE_19981111
    (void)sf_draft_call(0x800D8384u,2,args);
#else
    (void)sf_draft_call(0x800DE6E0u,2,args);
#endif
}
