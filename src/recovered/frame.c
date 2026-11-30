#include "sf/recovered.h"

int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent)
{
    /* Reload node pointers between writes, as in the original. This also
     * preserves behavior when a node overlaps one of the frame headers. */
    ((SfFrameNode *)(uintptr_t)frame->node)->parent = (SfAddress)(uintptr_t)parent;
    ((SfFrameNode *)(uintptr_t)frame->node)->next_sibling =
        ((SfFrameNode *)(uintptr_t)parent->node)->first_child;
    ((SfFrameNode *)(uintptr_t)parent->node)->first_child = (SfAddress)(uintptr_t)frame;
    return 0;
}
