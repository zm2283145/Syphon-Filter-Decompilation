#ifndef SF_FRAME_TRANSFORM_H
#define SF_FRAME_TRANSFORM_H
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"
/* Authored access views and bridge declarations; original formal types unknown. */
SF_API int32_t EGSFrameGetLocalAxes(SfAddress frame,SfAddress relative,SfVector3 *x_axis,SfVector3 *y_axis,SfVector3 *z_axis);
SF_API int32_t EGSFrameTransformVector(const SfVector3 *point,SfAddress frame,SfAddress relative,SfVector3 *output);
SF_API sint32 sf_EGSFrameGetLocalAxes(uint32 frame,uint32 relative,uint32 x_axis,uint32 y_axis,uint32 z_axis);
SF_API sint32 sf_EGSFrameTransformPoint(sint32 point,uint32 frame,uint32 relative,uint32 output);
SF_API sint32 sf_EGSFrameTransformVector(sint32 point,uint32 frame,uint32 relative,sint32 output);
#ifdef SF_PS1_MATCHING
#define sf_draft_guest_address(pointer) ((uint32)(uintptr_t)(pointer))
#define sf_EGSFrameGetRotationMatrix(frame,relative,output) EGSFrameGetRotationMatrix((SfMatrix32 *)(uintptr_t)(frame),(SfMatrix32 *)(uintptr_t)(relative),(SfMatrix32 *)(uintptr_t)(output))
#define sf_EGSFrameGetMatrix(frame,relative,output) EGSFrameGetMatrix((frame),(relative),(uint32_t *)(uintptr_t)(output))
#define sf_ApplyMatrixLV(matrix,point,output) ApplyMatrixLV((SfMatrix32 *)(uintptr_t)(matrix),(const SfVector3 *)(uintptr_t)(point),(SfVector3 *)(uintptr_t)(output))
#else
/* Preserve each existing retained provider's word carrier declaration. */
sint32 sf_EGSFrameGetRotationMatrix(uint32 frame,uint32 relative,uint32 output);
sint32 sf_EGSFrameGetMatrix(uint32 frame,uint32 relative,sint32 output);
uint32 sf_ApplyMatrixLV(uint32 matrix,uint32 point,uint32 output);
#endif
#endif
