#ifndef SF_TEST_GAME_DRAFT_H
#define SF_TEST_GAME_DRAFT_H
#include <stdint.h>
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef int32_t sint32;
#define SF_DRAFT_PTR(type, address) ((type *)(uintptr_t)(uint32)(address))
#define FUNCTION_MARKER(address, binary) ((void)0)
#if defined(_WIN32)
#define SF_TEST_EXPORT __declspec(dllexport)
#else
#define SF_TEST_EXPORT
#endif
SF_TEST_EXPORT sint32 sf_CameraGetDisplay(uint32 camera, uint32 output);
SF_TEST_EXPORT sint32 sf_CameraSetDisplayRegion(uint32 camera, uint32 region);
SF_TEST_EXPORT sint32 sf_CameraSetDisplayPriority(uint32 camera, uint32 priority);
SF_TEST_EXPORT void sf_CameraSetLeadFrameOffset(uint32 camera, uint32 offset);
SF_TEST_EXPORT void sf_CameraSetWatchFrameOffset(uint32 camera, uint32 offset);
SF_TEST_EXPORT sint32 sf_CameraSetParent(sint32 camera, sint32 parent);
SF_TEST_EXPORT sint32 sf_EGSTextureSetSpriteDimensions(uint32 sprite, uint32 width, uint32 height);
#endif
