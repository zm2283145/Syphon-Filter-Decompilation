#ifndef SF_RECOVERED_FUNCTIONS_H
#define SF_RECOVERED_FUNCTIONS_H

sint32 sf_CameraGetDisplay(uint32 camera, uint32 output);
sint32 sf_CameraSetDisplayRegion(uint32 camera, uint32 region);
sint32 sf_CameraSetDisplayPriority(uint32 camera, uint32 priority);
void sf_CameraSetLeadFrameOffset(uint32 camera, uint32 offset);
void sf_CameraSetWatchFrameOffset(uint32 camera, uint32 offset);
sint32 sf_CameraSetParent(sint32 camera, sint32 parent);
sint32 sf_EGSTextureSetSpriteDimensions(uint32 sprite, uint32 width, uint32 height);
uint32 sf_EGSAnimGetBox(uint32 animation, uint32 reserved, uint32 output);
uint32 sf_EGSAnimSetBox(uint32 animation, uint32 reserved, uint32 input);

/* main-b retail-only guest entries (recovered/main_b_guest.c). */
void sf_EGSDisplayBuildTile1(uint32 packet, uint32 color, uint32 xy);
uint32 sf_EGSDisplayHAStart2(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
uint32 sf_EGSDisplayHAStart(uint32 a1, uint32 a2, uint32 a3);
uint32 sf_EGSFrameRotateLocalYXZ(uint32 frame, uint32 angles);
uint32 sf_EGSFrameSetRotationLocalYXZ(uint32 frame, uint32 angles);
uint32 sf_EGSFrameSetIdentityRotationMatrix(uint32 frame, uint32 reference);
uint32 sf_EGSFrameSetIdentityMatrix(uint32 frame, uint32 reference);
uint32 sf_EGSGeometry_TransformVector(uint32 input, uint32 matrix, uint32 output);
uint32 sf_EGSDeviceControllerStop(void);
sint32 sf_recovered_callbacks(uint32 target, uint32 argc, const uint32 *args, uint32 *result);
sint32 sf_sub_80018BCC(sint32 command, uint32 value, uint32 auxiliary, uint32 word, uint32 scratch);
void sf_TargetClear(uint32 owner);
void sf_GameCameraShakeModifyMagnitude(uint32 shake, uint32 magnitude);
sint32 sf_EGSFileGetFileSize(uint32 file, uint32 size);
uint32 sf_EGSListCount(uint32 node);
void sf_EGSMiscMemset(uint32 destination, uint32 reserved, uint32 byte_count);
sint32 sf_EGSMath_VectorNegate(uint32 source, uint32 output);
#endif
