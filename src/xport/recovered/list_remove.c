#include "game_draft.h"

void sf_EGSListRemove(uint32 head,uint32 node)
{
    FUNCTION_MARKER(0x800DE6E0u,"SCUS_942.40");
#define SF_REMOVE_RAM(a) ((uint32)(a)<0x00200000u ? ((uint32)(a)|0x80000000u) : (uint32)(a))
#define SF_REMOVE_WORD(a) (*SF_DRAFT_PTR(uint32,SF_REMOVE_RAM(a)))
#define SF_REMOVE_HALF(a) (*SF_DRAFT_PTR(uint16,SF_REMOVE_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 state=0x8010FF38u;
#else
    const uint32 state=0x801165F8u;
#endif
    uint32 previous,next,free_head,count;
    if (node==0)
        return;
    if (SF_REMOVE_WORD(head)==0)
        return;
#ifndef SF_PROTOTYPE_19981111
    if ((node>>24)!=0x80u)
        return;
    if (((node&0x00ffffffu)-0x10000u)>0x1f0000u)
        return;
    if ((node&3u)!=0)
        return;
#endif
    previous=SF_REMOVE_WORD(node+4u);
    next=SF_REMOVE_WORD(node+8u);
    if (previous!=0)
        SF_REMOVE_WORD(previous+8u)=next;
    else
        SF_REMOVE_WORD(head)=next;
    if (next!=0)
        SF_REMOVE_WORD(next+4u)=SF_REMOVE_WORD(node+4u);
    free_head=SF_REMOVE_WORD(state);
    count=SF_REMOVE_HALF(state+4u)-1u;
    SF_REMOVE_WORD(state)=node;
    SF_REMOVE_WORD(free_head+4u)=node;
    SF_REMOVE_WORD(node+4u)=0;
    SF_REMOVE_WORD(node+8u)=free_head;
    SF_REMOVE_HALF(state+4u)=(uint16)count;
#undef SF_REMOVE_HALF
#undef SF_REMOVE_WORD
#undef SF_REMOVE_RAM
}
