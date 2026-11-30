#include "game_draft.h"

sint32 sf_EGSFrameLinkParent(sint32 frame, sint32 parent)
{
    uint32 child_node, parent_node;
    FUNCTION_MARKER(0x800CBF10u, "SCUS_942.40");
    child_node = *SF_DRAFT_PTR(uint32, (uint32)frame + 0x20u);
    *SF_DRAFT_PTR(uint32, child_node + 0x20u) = (uint32)parent;
    parent_node = *SF_DRAFT_PTR(uint32, (uint32)parent + 0x20u);
    child_node = *SF_DRAFT_PTR(uint32, (uint32)frame + 0x20u);
    *SF_DRAFT_PTR(uint32, child_node + 0x24u) = *SF_DRAFT_PTR(uint32, parent_node + 0x28u);
    parent_node = *SF_DRAFT_PTR(uint32, (uint32)parent + 0x20u);
    *SF_DRAFT_PTR(uint32, parent_node + 0x28u) = (uint32)frame;
    return 0;
}
