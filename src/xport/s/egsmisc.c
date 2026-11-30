/* Confirmed path s/egsmisc.c; placement of this routine is prefix inference. */
#include "game_draft.h"

void sf_EGSMiscMemset(uint32 destination, uint32 reserved, uint32 byte_count)
{
    FUNCTION_MARKER(0x800DE7FCu, "SCUS_942.40");
    (void)reserved;
    while (byte_count >= 4u) {
        *SF_DRAFT_PTR(uint32, destination) = 0xffffffffu;
        byte_count -= 4u;
        destination += 4u;
    }
}

/* EGSListAdd: direct prototype s/egsmisc.c:71 attribution; retail transfer. */


uint32 sf_EGSListAdd(uint32 head,uint32 data)
{
    FUNCTION_MARKER(0x800DE5E0u,"SCUS_942.40");
    /* Local PS1 RAM alias view only. Sentinel tests below use raw words. */
#define SF_LIST_RAM_ADDR(address) ((uint32)(address)<0x00200000u ? ((uint32)(address)|0x80000000u) : (uint32)(address))
#define SF_LIST_WORD(address) (*SF_DRAFT_PTR(uint32,SF_LIST_RAM_ADDR(address)))
#define SF_LIST_HALF(address) (*SF_DRAFT_PTR(uint16,SF_LIST_RAM_ADDR(address)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 state=0x8010FF38u;
#else
    const uint32 state=0x801165F8u;
#endif
    uint32 node=SF_LIST_WORD(state),next,old;
#ifdef SF_PROTOTYPE_19981111
    if (node==0)
        sf_list_add_assert_guest(1,0,0x80013854u,71);
#else
    if (node==0)
        return 0;
#endif
    next=SF_LIST_WORD(node+8u);
    SF_LIST_WORD(state)=next;
    SF_LIST_WORD(next+4u)=0;
    SF_LIST_WORD(node)=data;
    old=SF_LIST_WORD(head);
    SF_LIST_WORD(node+4u)=0;
    SF_LIST_WORD(node+8u)=old;
    old=SF_LIST_WORD(head);
#ifndef SF_PROTOTYPE_19981111
    if (old!=0)
#endif
        SF_LIST_WORD(old+4u)=node;
    SF_LIST_WORD(head)=node;
    SF_LIST_HALF(state+4u)=(uint16)(SF_LIST_HALF(state+4u)+1u);
    old=SF_LIST_WORD(head);
#undef SF_LIST_HALF
#undef SF_LIST_WORD
#undef SF_LIST_RAM_ADDR
    return old;
}

/* Direct prototype egsmisc.c:91; retail placement is a counterpart transfer. */
uint32 sf_EGSListAddToEnd(uint32 head,uint32 after,uint32 data)
{
    FUNCTION_MARKER(0x800DE644u,"SCUS_942.40");
#define SF_END_RAM(a) ((uint32)(a)<0x00200000u ? ((uint32)(a)|0x80000000u) : (uint32)(a))
#define SF_END_WORD(a) (*SF_DRAFT_PTR(uint32,SF_END_RAM(a)))
#define SF_END_HALF(a) (*SF_DRAFT_PTR(uint16,SF_END_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 state=0x8010FF38u;
#else
    const uint32 state=0x801165F8u;
#endif
    uint32 node=SF_END_WORD(state),next,old;
#ifdef SF_PROTOTYPE_19981111
    if (node==0)
        sf_list_add_assert_guest(1,0,0x80013854u,91);
#else
    if (node==0)
        return 0;
#endif
    next=SF_END_WORD(node+8u);
    SF_END_WORD(state)=next;
    SF_END_WORD(next+4u)=0;
    SF_END_WORD(node)=data;
    SF_END_WORD(node+8u)=0;
    SF_END_WORD(node+4u)=0;
    old=SF_END_WORD(head);
    if (old==0) {
        SF_END_WORD(head)=node;
    } else {
        if (after==0) {
            after=old;
            while (SF_END_WORD(after+8u)!=0)
                after=SF_END_WORD(after+8u);
        }
        SF_END_WORD(after+8u)=node;
        SF_END_WORD(node+4u)=after;
    }
    SF_END_HALF(state+4u)=(uint16)(SF_END_HALF(state+4u)+1u);
    old=SF_END_WORD(head);
#undef SF_END_HALF
#undef SF_END_WORD
#undef SF_END_RAM
    return old;
}
