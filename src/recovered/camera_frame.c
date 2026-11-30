#include "sf/recovered.h"

void CameraSetLeadFrame(SfCamera *camera, SfAddress frame, const SfOffset4 *offset)
{
    if (camera != NULL) {
        camera->lead_frame = frame;
        if (offset != NULL) {
#ifdef SF_PS1_MATCHING
            camera->lead_offset = *offset;
#else
            uint32_t x=offset->word[0], y=offset->word[1], z=offset->word[2], fourth=offset->word[3];
            camera->lead_offset.word[0]=x;
            camera->lead_offset.word[1]=y;
            camera->lead_offset.word[2]=z;
            camera->lead_offset.word[3]=fourth;
#endif
        }
        sub_80019D60(camera);
        camera->lead_state_ac.word[0]=0;
        camera->lead_state_ac.word[1]=0;
        camera->lead_state_ac.word[2]=0;
        camera->lead_state_bc.word[0]=0;
        camera->lead_state_bc.word[1]=0;
        camera->lead_state_bc.word[2]=0;
        camera->lead_state_dc.word[0]=0;
        camera->lead_state_dc.word[1]=0;
        camera->lead_state_dc.word[2]=0;
        camera->lead_state_ec.word[0]=0;
        camera->lead_state_ec.word[1]=0;
        camera->lead_state_ec.word[2]=0;
    }
}

void CameraSetWatchFrame(SfCamera *camera, SfAddress frame, const SfOffset4 *offset)
{
    if (camera != NULL) {
        camera->watch_frame = frame;
        if (offset != NULL) {
#ifdef SF_PS1_MATCHING
            camera->watch_offset = *offset;
#else
            uint32_t x=offset->word[0], y=offset->word[1], z=offset->word[2], fourth=offset->word[3];
            camera->watch_offset.word[0]=x;
            camera->watch_offset.word[1]=y;
            camera->watch_offset.word[2]=z;
            camera->watch_offset.word[3]=fourth;
#endif
        }
        sub_80019DBC(camera);
        camera->watch_state_138.word[0]=0;
        camera->watch_state_138.word[1]=0;
        camera->watch_state_138.word[2]=0;
        camera->watch_state_148.word[0]=0;
        camera->watch_state_148.word[1]=0;
        camera->watch_state_148.word[2]=0;
        camera->watch_state_168.word[0]=0;
        camera->watch_state_168.word[1]=0;
        camera->watch_state_168.word[2]=0;
        camera->watch_state_178.word[0]=0;
        camera->watch_state_178.word[1]=0;
        camera->watch_state_178.word[2]=0;
    }
}

void sub_80019D60(SfCamera *camera)
{
    SfOffset4 position;
    if (camera->lead_frame != 0) {
#ifdef SF_PROTOTYPE_19981111
        EGSFrameTransformPoint((const SfVector3 *)&camera->lead_offset, camera->lead_frame, 0, (SfVector3 *)&position);
#else
        sub_80019B94(&camera->lead_offset, camera->lead_frame, &position);
#endif
        sub_80019A3C((SfPositionState *)&camera->lead_position_9c, &position, 1);
        EGSFrameGetOrientation(camera->lead_frame, 0, (SfVector3 *)&camera->lead_orientation_fc);
    }
}

void sub_80019DBC(SfCamera *camera)
{
    SfOffset4 position;
    if (camera->watch_frame != 0) {
#ifdef SF_PROTOTYPE_19981111
        EGSFrameTransformPoint((const SfVector3 *)&camera->watch_offset, camera->watch_frame, 0, (SfVector3 *)&position);
#else
        sub_80019B94(&camera->watch_offset, camera->watch_frame, &position);
#endif
        sub_80019A3C((SfPositionState *)&camera->watch_position_128, &position, 1);
        EGSFrameGetOrientation(camera->watch_frame, 0, (SfVector3 *)&camera->watch_orientation_188);
    }
}
