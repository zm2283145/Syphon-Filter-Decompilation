/* Authored compatibility adapters, never additional original functions. */
#include "game_draft.h"
uint32 sf_native_list_release_noop_result(uint32 head);

uint32 sf_list_remove_legacy_result(uint32 head,uint32 node)
{
#define SF_LEGACY_RAM(a) ((uint32)(a)<0x00200000u ? ((uint32)(a)|0x80000000u) : (uint32)(a))
#ifdef SF_PROTOTYPE_19981111
    const uint32 state=0x8010FF38u;
#else
    const uint32 state=0x801165F8u;
#endif
    uint32 count;
    if (node==0)
        return sf_native_list_release_noop_result(head);
    if (*SF_DRAFT_PTR(uint32,SF_LEGACY_RAM(head))==0)
        return 0;
#ifndef SF_PROTOTYPE_19981111
    if ((node>>24)!=0x80u)
        return 0x00ff0000u;
    if (((node&0x00ffffffu)-0x10000u)>0x1f0000u || (node&3u)!=0)
        return node&3u;
#endif
    sf_EGSListRemove(head,node);
    /* The final counter store is the original final memory operation.
     * Captured16-bit count minus1 isFFFFFFFF only when this field isFFFF. */
    count=*SF_DRAFT_PTR(uint16,state+4u);
#undef SF_LEGACY_RAM
    return count==0xffffu ? 0xffffffffu : count;
}

uint32 sf_list_remove_check_stream_requests(uint32 head,uint32 node)
{
    /* ONLY retail82BAC/prototype8237C: the original incoming v0 is-1.
     * This is not a default return for other callers or another input arg. */
    if (node==0) {
        sf_EGSListRemove(head,node);
        return 0xffffffffu;
    }
    return sf_list_remove_legacy_result(head,node);
}
