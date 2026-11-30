#ifndef SF_RECOVERED_H
#define SF_RECOVERED_H

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32) && defined(SF_HOST_TEST)
#define SF_API __declspec(dllexport)
#else
#define SF_API
#endif

/* Partial layouts recovered from memory accesses, not original type names.
 * Stored pointers retain the PlayStation's 32-bit representation on hosts.
 * Unknown fields are deliberately left opaque. */
typedef uint32_t SfAddress;

typedef struct SfOffset4 {
    uint32_t word[4];
} SfOffset4;

typedef struct SfDisplay {
    uint8_t unknown_00[8];
    uint8_t priority;
    uint8_t unknown_09[3];
    SfAddress region;
} SfDisplay;

typedef struct SfCamera {
    SfAddress display;
    uint8_t unknown_04[0x8c];
    SfAddress parent_frame;
    uint8_t unknown_94[0x78];
    SfOffset4 lead_offset;
    uint8_t unknown_11c[0x7c];
    SfOffset4 watch_offset;
} SfCamera;

typedef struct SfParentLink {
    uint8_t unknown_00[0x0c];
    SfAddress frame;
} SfParentLink;

typedef struct SfSprite {
    uint8_t unknown_00[8];
    uint16_t width;
    uint16_t height;
} SfSprite;

_Static_assert(offsetof(SfCamera, parent_frame) == 0x90, "camera parent offset");
_Static_assert(offsetof(SfCamera, lead_offset) == 0x10c, "camera lead offset");
_Static_assert(offsetof(SfCamera, watch_offset) == 0x198, "camera watch offset");
_Static_assert(offsetof(SfDisplay, region) == 0x0c, "display region offset");
_Static_assert(offsetof(SfSprite, width) == 8, "sprite width offset");

SF_API int32_t CameraGetDisplay(const SfCamera *camera, SfAddress *display);
SF_API int32_t CameraSetDisplayRegion(const SfCamera *camera, SfAddress region);
SF_API int32_t CameraSetDisplayPriority(const SfCamera *camera, uint32_t priority);
SF_API void CameraSetLeadFrameOffset(SfCamera *camera, const SfOffset4 *offset);
SF_API void CameraSetWatchFrameOffset(SfCamera *camera, const SfOffset4 *offset);
SF_API int32_t CameraSetParent(SfCamera *camera, const SfParentLink *parent);
SF_API int32_t EGSTextureSetSpriteDimensions(SfSprite *sprite, uint32_t width, uint32_t height);

#endif
