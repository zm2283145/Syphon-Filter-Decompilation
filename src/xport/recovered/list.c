#include "game_draft.h"

/* Function identities are known; original translation-unit ownership is not. */
uint32 sf_EGSListCount(uint32 node)
{
    uint32 count = 0;
    FUNCTION_MARKER(0x800DE7DCu, "SCUS_942.40");
    while (node != 0u) {
        node = *SF_DRAFT_PTR(uint32, node + 8u);
        ++count;
    }
    return count;
}

sint32 sf_EGSListFind(uint32 head, uint32 wanted_node, sint32 value)
{
    uint32 node;
    FUNCTION_MARKER(0x800DE5A0u, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, head);
    while (node != 0u) {
        if (node == wanted_node || *SF_DRAFT_PTR(uint32, node) == (uint32)value)
            return 1;
        node = *SF_DRAFT_PTR(uint32, node + 8u);
    }
    return 0;
}
