#include "sf/recovered.h"

/* Authored reconstruction from the supplied prototype and retail binaries.
 * Semantics are tested against MIPS execution; compiler matching is pending.
 * Original names are supplied by the prototype linker map. */

int32_t CameraGetDisplay(const SfCamera *camera, SfAddress *display)
{
    if (camera == NULL || display == NULL)
        return 0;
    *display = camera->display;
    return 1;
}

int32_t CameraSetDisplayRegion(const SfCamera *camera, SfAddress region)
{
    SfDisplay *display;
    if (camera == NULL || region == 0)
        return 0;
    display = (SfDisplay *)(uintptr_t)camera->display;
    if (display == NULL)
        return 0;
    display->region = region;
    return 1;
}

int32_t CameraSetDisplayPriority(const SfCamera *camera, uint32_t priority)
{
    SfDisplay *display;
    if (camera == NULL)
        return 0;
    display = (SfDisplay *)(uintptr_t)camera->display;
    if (display == NULL)
        return 0;
    display->priority = (uint8_t)priority;
    return 1;
}

void CameraSetLeadFrameOffset(SfCamera *camera, const SfOffset4 *offset)
{
    /* All four reads precede stores in the original, including aliased input. */
    uint32_t a = offset->word[0];
    uint32_t b = offset->word[1];
    uint32_t c = offset->word[2];
    uint32_t d = offset->word[3];
    camera->lead_offset.word[0] = a;
    camera->lead_offset.word[1] = b;
    camera->lead_offset.word[2] = c;
    camera->lead_offset.word[3] = d;
}

void CameraSetWatchFrameOffset(SfCamera *camera, const SfOffset4 *offset)
{
    uint32_t a = offset->word[0];
    uint32_t b = offset->word[1];
    uint32_t c = offset->word[2];
    uint32_t d = offset->word[3];
    camera->watch_offset.word[0] = a;
    camera->watch_offset.word[1] = b;
    camera->watch_offset.word[2] = c;
    camera->watch_offset.word[3] = d;
}

int32_t CameraSetParent(SfCamera *camera, const SfParentLink *parent)
{
    if (camera == NULL)
        return 0;
    camera->parent_frame = parent == NULL ? 0 : parent->frame;
    return 1;
}
