#include "game_draft.h"
/* Required guest declarations are supplied separately for the shared header. */

void sf_CameraSetLeadFrame(uint32 camera, uint32 frame, uint32 offset)
{
    FUNCTION_MARKER(0x80018804u, "SCUS_942.40");
    if (camera != 0u) {
        *SF_DRAFT_PTR(uint32, camera + 0x98u) = frame;
        if (offset != 0u) {
            uint32 x = *SF_DRAFT_PTR(uint32, offset);
            uint32 y = *SF_DRAFT_PTR(uint32, offset + 4u);
            uint32 z = *SF_DRAFT_PTR(uint32, offset + 8u);
            uint32 fourth = *SF_DRAFT_PTR(uint32, offset + 12u);
            *SF_DRAFT_PTR(uint32, camera + 0x10cu) = x;
            *SF_DRAFT_PTR(uint32, camera + 0x110u) = y;
            *SF_DRAFT_PTR(uint32, camera + 0x114u) = z;
            *SF_DRAFT_PTR(uint32, camera + 0x118u) = fourth;
        }
        sf_CameraUpdateLeadPosition(camera);
        *SF_DRAFT_PTR(uint32, camera + 0xacu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xb0u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xb4u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xbcu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xc0u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xc4u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xdcu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xe0u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xe4u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xecu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xf0u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0xf4u) = 0;
    }
}

void sf_CameraSetWatchFrame(uint32 camera, uint32 frame, uint32 offset)
{
    FUNCTION_MARKER(0x8001888cu, "SCUS_942.40");
    if (camera != 0u) {
        *SF_DRAFT_PTR(uint32, camera + 0x124u) = frame;
        if (offset != 0u) {
            uint32 x = *SF_DRAFT_PTR(uint32, offset);
            uint32 y = *SF_DRAFT_PTR(uint32, offset + 4u);
            uint32 z = *SF_DRAFT_PTR(uint32, offset + 8u);
            uint32 fourth = *SF_DRAFT_PTR(uint32, offset + 12u);
            *SF_DRAFT_PTR(uint32, camera + 0x198u) = x;
            *SF_DRAFT_PTR(uint32, camera + 0x19cu) = y;
            *SF_DRAFT_PTR(uint32, camera + 0x1a0u) = z;
            *SF_DRAFT_PTR(uint32, camera + 0x1a4u) = fourth;
        }
        sf_CameraUpdateWatchPosition(camera);
        *SF_DRAFT_PTR(uint32, camera + 0x138u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x13cu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x140u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x148u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x14cu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x150u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x168u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x16cu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x170u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x178u) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x17cu) = 0;
        *SF_DRAFT_PTR(uint32, camera + 0x180u) = 0;
    }
}

void sf_CameraUpdateLeadPosition(uint32 camera)
{
    uint32 position[4];
    FUNCTION_MARKER(0x80019D60u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, camera + 0x98u) != 0u) {
        uint32 temporary = sf_draft_guest_address(position);
#ifdef SF_PROTOTYPE_19981111
        sf_EGSFrameTransformPoint((sint32)(camera + 0x10cu), *SF_DRAFT_PTR(uint32, camera + 0x98u), 0u, temporary);
#else
        sf_CameraTransformPointLevel((sint32)(camera + 0x10cu), (sint32)*SF_DRAFT_PTR(uint32, camera + 0x98u), temporary);
#endif
        sf_CameraUpdatePositionState(camera + 0x9cu, temporary, 1);
        sf_EGSFrameGetOrientation(*SF_DRAFT_PTR(uint32, camera + 0x98u), 0u, camera + 0xfcu);
    }
}

void sf_CameraUpdateWatchPosition(uint32 camera)
{
    uint32 position[4];
    FUNCTION_MARKER(0x80019DBCu, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, camera + 0x124u) != 0u) {
        uint32 temporary = sf_draft_guest_address(position);
#ifdef SF_PROTOTYPE_19981111
        sf_EGSFrameTransformPoint((sint32)(camera + 0x198u), *SF_DRAFT_PTR(uint32, camera + 0x124u), 0u, temporary);
#else
        sf_CameraTransformPointLevel((sint32)(camera + 0x198u), (sint32)*SF_DRAFT_PTR(uint32, camera + 0x124u), temporary);
#endif
        sf_CameraUpdatePositionState(camera + 0x128u, temporary, 1);
        sf_EGSFrameGetOrientation(*SF_DRAFT_PTR(uint32, camera + 0x124u), 0u, camera + 0x188u);
    }
}
