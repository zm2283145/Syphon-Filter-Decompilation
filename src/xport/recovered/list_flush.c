#include "game_draft.h"

/* Descriptive module; original source-file ownership unresolved. */
void sf_EGSListFlush(uint32 head)
{
    FUNCTION_MARKER(0x800DE784u,"SCUS_942.40");
#define SF_FLUSH_RAM(a) ((uint32)(a)<0x00200000u ? ((uint32)(a)|0x80000000u) : (uint32)(a))
#define SF_FLUSH_WORD(a) (*SF_DRAFT_PTR(uint32,SF_FLUSH_RAM(a)))
    uint32 node=SF_FLUSH_WORD(head);
    while (node!=0) {
        uint32 next=SF_FLUSH_WORD(node+8u);
        sf_list_remove_guest(head,node);
        node=next;
    }
    SF_FLUSH_WORD(head)=0;
#undef SF_FLUSH_WORD
#undef SF_FLUSH_RAM
}
