#include "sf/recovered.h"

int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent)
{
    /* Reload node pointers between writes, as in the original. This also
     * preserves behavior when a node overlaps one of the frame headers. */
#ifdef SF_PS1_MATCHING
    ((SfFrameNode *)(uintptr_t)frame->node)->parent = (SfAddress)(uintptr_t)parent;
    ((SfFrameNode *)(uintptr_t)frame->node)->next_sibling =
        ((SfFrameNode *)(uintptr_t)parent->node)->first_child;
    ((SfFrameNode *)(uintptr_t)parent->node)->first_child = (SfAddress)(uintptr_t)frame;
#else
    const volatile SfFrame *frame_view = frame, *parent_view = parent;
    ((volatile SfFrameNode *)(uintptr_t)frame_view->node)->parent = (SfAddress)(uintptr_t)parent;
    ((volatile SfFrameNode *)(uintptr_t)frame_view->node)->next_sibling =
        ((const volatile SfFrameNode *)(uintptr_t)parent_view->node)->first_child;
    ((volatile SfFrameNode *)(uintptr_t)parent_view->node)->first_child = (SfAddress)(uintptr_t)frame;
#endif
    return 0;
}
