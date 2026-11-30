#ifndef SF_RECOVERED_FUNCTIONS_H
#define SF_RECOVERED_FUNCTIONS_H

sint32 sf_CameraGetDisplay(uint32 camera, uint32 output);
sint32 sf_CameraSetDisplayRegion(uint32 camera, uint32 region);
sint32 sf_CameraSetDisplayPriority(uint32 camera, uint32 priority);
void sf_CameraSetLeadFrameOffset(uint32 camera, uint32 offset);
void sf_CameraSetWatchFrameOffset(uint32 camera, uint32 offset);
sint32 sf_CameraSetParent(sint32 camera, sint32 parent);
sint32 sf_EGSTextureSetSpriteDimensions(uint32 sprite, uint32 width, uint32 height);

#endif
