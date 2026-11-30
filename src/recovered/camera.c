#include "sf/recovered.h"

int32_t CameraDisplay(const SfCamera *camera, uint32_t enabled)
{
    int32_t result = 1;
    SfDisplay *display;
    if (camera != NULL && (display = (SfDisplay *)(uintptr_t)camera->display) != NULL) {
        uint16_t flags;
        if ((uint8_t)enabled == 1)
            flags = (uint16_t)(display->flags | 1u);
        else
            flags = (uint16_t)(display->flags & 0xfffeu);
        display->flags = flags;
    } else {
        result = 0;
    }
    return result;
}

/* Authored reconstruction from the supplied prototype and retail binaries.
 * Semantics are tested against MIPS execution; matching status is in the ledger.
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
    int32_t result = 0;
    if (camera != NULL && region != 0) {
        SfDisplay *display = (SfDisplay *)(uintptr_t)camera->display;
        result = 1;
        if (display != NULL)
            display->region = region;
        else
            return 0;
    }
    return result;
}

int32_t CameraSetDisplayPriority(const SfCamera *camera, uint32_t priority)
{
    int32_t result = 0;
    if (camera != NULL) {
        SfDisplay *display = (SfDisplay *)(uintptr_t)camera->display;
        result = 1;
        if (display != NULL)
            display->priority = (uint8_t)priority;
        else
            return 0;
    }
    return result;
}

void CameraSetLeadFrameOffset(SfCamera *camera, const SfOffset4 *offset)
{
#ifdef SF_PS1_MATCHING
    camera->lead_offset = *offset;
#else
    /* All four reads precede stores in the original, including aliased input. */
    uint32_t a = offset->word[0];
    uint32_t b = offset->word[1];
    uint32_t c = offset->word[2];
    uint32_t d = offset->word[3];
    camera->lead_offset.word[0] = a;
    camera->lead_offset.word[1] = b;
    camera->lead_offset.word[2] = c;
    camera->lead_offset.word[3] = d;
#endif
}

void CameraSetWatchFrameOffset(SfCamera *camera, const SfOffset4 *offset)
{
#ifdef SF_PS1_MATCHING
    camera->watch_offset = *offset;
#else
    uint32_t a = offset->word[0];
    uint32_t b = offset->word[1];
    uint32_t c = offset->word[2];
    uint32_t d = offset->word[3];
    camera->watch_offset.word[0] = a;
    camera->watch_offset.word[1] = b;
    camera->watch_offset.word[2] = c;
    camera->watch_offset.word[3] = d;
#endif
}

int32_t CameraSetParent(SfCamera *camera, const SfParentLink *parent)
{
    int32_t result = 0;
    if (camera != NULL) {
        if (parent == NULL)
            camera->parent_frame = 0;
        else
            camera->parent_frame = parent->frame;
        result = 1;
    }
    return result;
}

void GameCameraShakeModifyMagnitude(SfCameraShake *shake, const SfOffset4 *magnitude)
{
#ifdef SF_PS1_MATCHING
    shake->magnitude = *magnitude;
#else
    uint32_t x = magnitude->word[0];
    uint32_t y = magnitude->word[1];
    uint32_t z = magnitude->word[2];
    uint32_t fourth_word = magnitude->word[3];
    shake->magnitude.word[0] = x;
    shake->magnitude.word[1] = y;
    shake->magnitude.word[2] = z;
    shake->magnitude.word[3] = fourth_word;
#endif
}
