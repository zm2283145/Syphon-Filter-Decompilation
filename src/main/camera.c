/* SF1 unit: claude_main_r4 part 14 of 19 */
/* 0x80018014: CameraInit (prototype MAP name; UnfilteredSyphon camera.c). Clears a 3400-byte camera, applies defaults (position D_80102D70, angle D_80102D80, params D_80102D90, fov 0x2AA, priority gDefaultDisplayPriority), creates the display camera through EGSCameraCreate (EGSCameraCreate) with the next id from SfCameraInitHalfword unless one is given, sets the self motion, lead/watch frames, mode and field-of-view access, and optionally activates and shows it; returns 0 without camera or view. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t CameraInit(uint8_t *camPtr, uint8_t *display, SfOffset4 *pos, SfOffset4 *angle, int32_t fov, void *view, uint8_t priority, int32_t a7, uint8_t *mode, uint8_t *params, uint8_t activate, uint8_t show)
{
    typedef struct SfCiVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfCiVec;
    typedef struct SfCiDisplay {
        void *frame;
        uint8_t pad04[2];
        uint16_t flags;
        uint8_t pad08[12];
        int32_t id;
    } SfCiDisplay;
    typedef struct SfCiMotion {
        SfCiVec value;
        SfCiVec vel;
        SfCiVec accel;
    } SfCiMotion;
    typedef struct SfCiCam {
        SfCiDisplay *display;
        uint8_t pad04[8];
        void *frame;
        SfCiMotion pos;
        SfCiMotion angle;
        uint8_t pad070[3244];
        int32_t accessVx;
        uint8_t padD20[32];
        uint8_t apply;
    } SfCiCam;
    extern SfCiVec D_80102D70;
    extern SfCiVec D_80102D80;
    extern uint8_t D_80102D90[];
    extern uint8_t gDefaultDisplayPriority;
    extern uint16_t sfCiNextId __asm__("SfCameraInitHalfword");
    extern int32_t EGSCameraCreate(int32_t a0, void *pos, int32_t dist, void *view, int32_t priority, int32_t a5, int32_t a6, void *cam);
    extern uint8_t CameraSetMode(uint8_t *cam, uint8_t *mode, uint8_t *info);
#define cam ((SfCiCam *)camPtr)
    uint8_t ret = 1;
    uint16_t dist;
    int32_t id;
    int32_t next;

    if (cam == 0 || view == 0) {
        ret = 0;
    } else {
        memset(cam, 0, 3400);
        if (pos == 0) {
            pos = (SfOffset4 *)&D_80102D70;
        }
        if (fov < 0) {
            fov = 0x2AA;
        }
        if (priority >= 5) {
            priority = gDefaultDisplayPriority;
        }
        if (angle == 0) {
            angle = (SfOffset4 *)&D_80102D80;
        }
        if (params == 0) {
            params = D_80102D90;
        }
        EGSDisplayProjectionAngleToDistance(fov, (int32_t *)&dist);
        if (display == 0) {
            EGSCameraCreate(0, pos, dist, view, priority, 11, a7, cam);
            id = sfCiNextId;
            next = id + 1;
            cam->display->id = (int16_t)id;
            cam->display->flags |= 8;
            sfCiNextId = next;
            EGSFrameSetRotationYXZ(cam->display->frame, 0, angle);
        } else {
            cam->display = (SfCiDisplay *)display;
        }
        cam->frame = cam->display->frame;
        cam->pos.value = *(SfCiVec *)pos;
        cam->pos.vel.vx = 0;
        cam->pos.vel.vy = 0;
        cam->pos.vel.vz = 0;
        cam->pos.accel.vx = 0;
        cam->pos.accel.vy = 0;
        cam->pos.accel.vz = 0;
        cam->angle.value = *(SfCiVec *)angle;
        cam->angle.vel.vx = 0;
        cam->angle.vel.vy = 0;
        cam->angle.vel.vz = 0;
        cam->angle.accel.vx = 0;
        cam->angle.accel.vy = 0;
        cam->angle.accel.vz = 0;
        CameraSetLeadFrame((SfCamera *)cam, 0, 0);
        CameraSetWatchFrame((SfCamera *)cam, 0, 0);
        CameraSetMode(camPtr, mode, params);
        cam->accessVx = fov;
        CameraAccessMoveInfo((SfCamera *)cam, 1, 8, 0);
        cam->accessVx = fov;
        cam->apply = 1;
        CameraAccessMoveInfo((SfCamera *)cam, 1, 8, 1);
        if (activate == 1) {
            CameraActivate((SfCamera *)cam, 1);
        }
        CameraDisplay((SfCamera *)cam, show);
    }
    return ret;
#undef cam
}
#endif


/* SF1 unit: camera_calls part 5 of 7 */
int32_t CameraActivate(SfCamera *camera, uint8_t enabled)
{
    uint8_t result = 1;
    int32_t slot;
    if (enabled == 1)
        CameraActivate(camera, 0);
    if (camera == NULL)
        result = 0;
    else {
        for (slot = 0; slot < 2; ++slot) {
            if (enabled == 1) {
                if (gCameraList[slot] == 0) {
                    gCameraList[slot] = (SfAddress)(uintptr_t)camera;
                    break;
                }
            } else if (gCameraList[slot] == (SfAddress)(uintptr_t)camera) {
                gCameraList[slot] = 0;
                break;
            }
        }
        if (slot >= 2)
            result = 0;
    }
    return result;
}


/* SF1 unit: camera part 1 of 2 */
#include "sf/recovered.h"

int32_t CameraDisplay(const SfCamera *camera, uint32_t enabled)
{
    int32_t result = 1;
    SfDisplay *display;
    if (camera == NULL || (display = (SfDisplay *)(uintptr_t)camera->display) == NULL)
        result = 0;
    else {
        uint16_t flags;
        if ((uint8_t)enabled == 1)
            flags = (uint16_t)(display->flags | 1u);
        else
            flags = (uint16_t)(display->flags & 0xfffeu);
        display->flags = flags;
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


/* SF1 unit: camera_calls part 7 of 7 */
uint32_t CameraActivateAndDisplay(SfCamera *camera, uint8_t enabled)
{
    uint32_t result = (uint8_t)CameraActivate(camera, enabled);
    if (result == 1u)
        result = (uint8_t)CameraDisplay(camera, enabled);
    return result;
}

/* SF1 unit: main_a_retail part 201 of 278 */
/* CameraSetMode: retail 0x800184BC, 840 bytes; prototype 0x800180FC (SIPHON.MAP). */
uint8_t CameraSetMode(uint8_t *cam, uint8_t *mode, uint8_t *info)
{
    typedef struct {
        uint8_t kind;
        uint8_t pad[3];
        int32_t type;
        int32_t data;
        int32_t moveIndex;
        uint32_t moveType;
        int32_t target;
        int32_t targetType;
    } CamModeEntry;
    extern void EGSMiscMemcpy(void *destination, void *source, int32_t words);
    uint8_t *oldMode = 0;
    uint8_t ok = 1;
    int32_t i;
    uint8_t *dst;
    uint8_t *src;
    CamModeEntry *ent;

    if (info == 0)
        ok = (uint8_t)(*(uint8_t **)(cam + 3396) != 0);
    else
        *(uint8_t **)(cam + 3396) = info;

    if (ok == 1) {
        oldMode = *(uint8_t **)(cam + 8);
        *(uint8_t **)(cam + 8) = mode;
        for (i = 0; i < 9; i++) {
            dst = cam + 432 + i * 324;
            src = *(uint8_t **)(cam + 3396) + 8 + i * 48;
            ent = (CamModeEntry *)(*(uint8_t **)(cam + 8) + 12) + i;
            if (dst != 0 && src != 0 && ent != 0) {
                dst[0] = ent->kind;
                *(int32_t *)(dst + 4) = ent->type;
                *(int32_t *)(dst + 8) = ent->data;
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                } else {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 160) = *(int32_t *)(dst + 192) = 0x80000001;
                    *(int32_t *)(dst + 164) = *(int32_t *)(dst + 196) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 176) = *(int32_t *)(dst + 208) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 180) = *(int32_t *)(dst + 212) = 0x7FFFFFFF;
                }
                EGSMiscMemcpy(dst + 220, src, 12);
                EGSMiscMemcpy(dst + 268, src, 12);
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 140) = 0;
                } else {
                    *(int32_t *)(dst + 140) = 0;
                    *(int32_t *)(dst + 144) = 0;
                    *(int32_t *)(dst + 148) = 0;
                }
            } else {
                ok = 0;
            }
        }
    }
    if (ok == 1) {
        if (cam[2052] == 1) {
            *(int32_t *)(cam + 3356) = **(int32_t **)(cam + 3396);
            cam[3392] = 1;
            CameraAccessMoveInfo((SfCamera *)cam, 1, 5, 1);
        }
        for (i = 0; i < 9; i++) {
            uint8_t moveOk;
            uint8_t targetOk;
            int32_t moveSrc;
            int32_t targetVec;
            int32_t targetVal;
            dst = cam + 432 + i * 324;
            ent = (CamModeEntry *)(*(uint8_t **)(cam + 8) + 12) + i;
            if (ent->moveType < 2)
                moveOk = (uint8_t)CameraAccessMoveInfo((SfCamera *)cam, 0, ent->moveIndex, ent->moveType);
            else
                moveOk = 0;
            moveSrc = *(int32_t *)(cam + 3372);
            targetOk = 0;
            if (ent->target != -1 && ent->targetType != -1)
                targetOk = CameraAccessFrameInfo(cam, 0, ent->target, ent->targetType);
            targetVec = *(int32_t *)(cam + 3372);
            targetVal = *(int32_t *)(cam + 3352);
            if (moveOk == 1)
                *(int32_t *)(dst + 316) = moveSrc;
            else if (targetOk == 1 && ent->targetType != 0)
                *(int32_t *)(dst + 316) = targetVec;
            else
                *(int32_t *)(dst + 316) = 0;
            if (targetOk == 1 && ent->targetType == 0)
                *(int32_t *)(dst + 320) = targetVal;
            else
                *(int32_t *)(dst + 320) = 0;
        }
    }
    if (ok == 1 && *(uint8_t **)(cam + 8) != oldMode)
        ok = (**(uint8_t (**)(uint8_t *))*(uint8_t **)(cam + 8))(cam);
    return ok;
}


/* SF1 unit: camera_frame */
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
        CameraUpdateLeadPosition(camera);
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
        CameraUpdateWatchPosition(camera);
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

void CameraUpdateLeadPosition(SfCamera *camera)
{
    SfOffset4 position;
    if (camera->lead_frame != 0) {
#ifdef SF_PROTOTYPE_19981111
        EGSFrameTransformPoint((const SfVector3 *)&camera->lead_offset, camera->lead_frame, 0, (SfVector3 *)&position);
#else
        CameraTransformPointLevel(&camera->lead_offset, camera->lead_frame, &position);
#endif
        CameraUpdatePositionState((SfPositionState *)&camera->lead_position_9c, &position, 1);
        EGSFrameGetOrientation(camera->lead_frame, 0, (SfVector3 *)&camera->lead_orientation_fc);
    }
}

void CameraUpdateWatchPosition(SfCamera *camera)
{
    SfOffset4 position;
    if (camera->watch_frame != 0) {
#ifdef SF_PROTOTYPE_19981111
        EGSFrameTransformPoint((const SfVector3 *)&camera->watch_offset, camera->watch_frame, 0, (SfVector3 *)&position);
#else
        CameraTransformPointLevel(&camera->watch_offset, camera->watch_frame, &position);
#endif
        CameraUpdatePositionState((SfPositionState *)&camera->watch_position_128, &position, 1);
        EGSFrameGetOrientation(camera->watch_frame, 0, (SfVector3 *)&camera->watch_orientation_188);
    }
}

/* SF1 unit: camera_move */
#include "sf/recovered.h"

int32_t CameraAccessMoveInfo(SfCamera *camera, int32_t command, int32_t index, int32_t operation)
{
    SfCameraMoveChannel *channel;
    uint8_t result;
#ifdef SF_PS1_MATCHING
    channel = &camera->move_channels[index];
#else
    /* Preserve the original address wrap and computed-channel null check. */
    channel = (SfCameraMoveChannel *)(uintptr_t)((SfAddress)(uintptr_t)camera + (324u*(uint32_t)index + 432u));
#endif
    if (channel != NULL) {
        if (channel->active == 1)
            result = (uint8_t)CameraMoveChannelAccess(command, channel, operation,
                (SfCameraMoveScratch *)(uintptr_t)((SfAddress)(uintptr_t)camera + 3348u));
        else
            result = 0;
    } else
        result = 0;
    return result;
}

int32_t CameraMoveChannelAccess(int32_t command, SfCameraMoveChannel *channel, int32_t operation, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    switch (operation) {
    case 0:
        result = (uint8_t)CameraMoveAccessValue(command, &channel->value_0c, NULL, channel->word_04, scratch);
        if (command == 1) {
            channel->state_1c.word[0] = 0;
            channel->state_1c.word[1] = 0;
            channel->state_1c.word[2] = 0;
            channel->state_2c.word[0] = 0;
            channel->state_2c.word[1] = 0;
            channel->state_2c.word[2] = 0;
        }
        return result;
    case 1:
        result = (uint8_t)sub_80018C6C(command, channel, scratch);
        break;
    case 2:
        result = (uint8_t)CameraMoveAccessValue(command, &channel->value_9c, &channel->auxiliary_bc, channel->word_04, scratch);
        break;
    case 3:
        result = (uint8_t)CameraMoveAccessValue(command, &channel->value_ac, &channel->auxiliary_cc, channel->word_04, scratch);
        break;
    case 4:
        result = (uint8_t)CameraMoveAccessValue(command, &channel->value_dc, &channel->auxiliary_10c, channel->word_04, scratch);
        break;
    case 5:
        result = (uint8_t)CameraMoveAccessValue(command, &channel->value_ec, &channel->auxiliary_11c, channel->word_04, scratch);
        break;
    case 6:
        result = (uint8_t)CameraMoveAccessValue(command, &channel->value_fc, &channel->auxiliary_12c, channel->word_04, scratch);
        break;
    case 7:
        result = (uint8_t)sub_80018BCC(command, &channel->value_8c, NULL, channel->word_04, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t sub_80018BCC(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    if (command == 0)
        result = (uint8_t)CameraMoveReadValue(value, auxiliary, word, scratch);
    else
        result = 0;
    return result;
}

int32_t CameraMoveAccessValue(int32_t command, SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    switch (command) {
    case 0:
        result = (uint8_t)CameraMoveReadValue(value, auxiliary, word, scratch);
        break;
    case 1:
        result = (uint8_t)CameraMoveWriteValue(value, auxiliary, word, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}


int32_t CameraMoveReadValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    (void)auxiliary;
    if (word == 0)
        scratch->packet_08.word[0] = value->word[0];
    else if (word < 3) {
#ifdef SF_PS1_MATCHING
        scratch->packet_08 = *value;
#else
        uint32_t x = value->word[0], y = value->word[1];
        uint32_t z = value->word[2], fourth = value->word[3];
        scratch->packet_08.word[0] = x;
        scratch->packet_08.word[1] = y;
        scratch->packet_08.word[2] = z;
        scratch->packet_08.word[3] = fourth;
#endif
    } else
        result = 0;
    if (result == 1)
        scratch->source_18 = (SfAddress)(uintptr_t)value;
    return result;
}

int32_t CameraMoveWriteValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    if (word == 0) {
        value->word[0] = scratch->packet_08.word[0];
        if (scratch->enabled_2c == 1 && auxiliary != NULL)
            auxiliary->word[0] = scratch->packet_08.word[0];
    } else if (word < 3) {
        if (scratch->components_1c.word[0] == 1)
            value->word[0] = scratch->packet_08.word[0];
        if (scratch->components_1c.word[1] == 1)
            value->word[1] = scratch->packet_08.word[1];
        if (scratch->components_1c.word[2] == 1)
            value->word[2] = scratch->packet_08.word[2];
        if (scratch->enabled_2c == 1 && auxiliary != NULL) {
            if (scratch->components_1c.word[0] == 1)
                auxiliary->word[0] = scratch->packet_08.word[0];
            if (scratch->components_1c.word[1] == 1)
                auxiliary->word[1] = scratch->packet_08.word[1];
            if (scratch->components_1c.word[2] == 1)
                auxiliary->word[2] = scratch->packet_08.word[2];
        }
    } else
        result = 0;
    return result;
}

/* SF1 unit: main_a_retail part 196 of 278 */
/* CameraAccessFrameInfo: retail 0x800189FC, 116 bytes; prototype 0x8001863C (SIPHON.MAP). */
uint8_t CameraAccessFrameInfo(uint8_t *camera, int32_t frame, int32_t which, int32_t access)
{
    extern int32_t SfCameraAccessInfo(int32_t frame, uint8_t *info, int32_t access, uint8_t *current);
    uint8_t *info;
    int32_t result;
    *(uint32_t *)(camera + 3348) = *(uint32_t *)(camera + 12);
    switch (which) {
    case 0:
        info = camera + 12;
        break;
    case 1:
        info = camera + 152;
        break;
    case 2:
        info = camera + 292;
        break;
    default:
        result = 0;
        goto done;
    }
    result = SfCameraAccessInfo(frame, info, access, camera + 3348);
done:
    return (uint8_t)result;
}


/* SF1 unit: camera_orientation */
#include "sf/recovered.h"

/* Internal names and source ownership are unavailable. */

int32_t sub_80018C6C(int32_t command, SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result;
    switch ((uint32_t)command) {
    case 0:
        result = (uint8_t)CameraMoveReadValue((SfOffset4 *)channel->unknown_3c, NULL, channel->word_04, scratch);
        break;
    case 1:
        result = (uint8_t)CameraMoveSetTarget(channel, scratch);
        break;
    case 2:
        result = (uint8_t)CameraMoveSetDirection(channel, scratch);
        break;
    case 3:
        result = (uint8_t)CameraMoveAddTarget(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t CameraMoveSetTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        CameraMoveSetScalarClamped(channel, scratch);
        break;
    case 1:
        CameraMoveSetVectorClamped(channel, scratch);
        break;
    case 2:
        CameraMoveSetAngleClamped(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t CameraMoveSetDirection(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    if (channel->word_04 == 2)
        CameraMoveSetAngleFromDirection(channel, scratch);
    else
        result = 0;
    return result;
}

int32_t CameraMoveAddTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        CameraMoveAddScalar(channel, scratch);
        break;
    case 1:
        CameraMoveAddVector(channel, scratch);
        break;
    case 2:
        CameraMoveAddAngle(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t CameraMoveSetScalarClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    int32_t input;
    int32_t value;
    int32_t result = 1;
    input = (int32_t)scratch->packet_08.word[0];
    if (input < (int32_t)channel->value_9c.word[0])
        value = (int32_t)channel->value_9c.word[0];
    else {
        if ((int32_t)channel->value_ac.word[0] >= input)
            value = input;
        else
            value = (int32_t)channel->value_ac.word[0];
    }
    ((SfOffset4 *)channel->unknown_3c)->word[0] = (uint32_t)value;
    channel->value_8c.word[0] = 1;
    if (scratch->enabled_2c == 1)
        result = CameraMoveSnapToTarget(channel, NULL);
    return (uint8_t)result;
}

int32_t CameraMoveAddScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    return (uint8_t)CameraMoveSetScalarClamped(channel, scratch);
}

int32_t CameraMoveAddVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
#else
    /* A packet store can replace the next current component. Keep each
     * add in order instead of allowing a host vector load of all three. */
    volatile uint32_t *packet = scratch->packet_08.word;
    const volatile uint32_t *current = (const volatile uint32_t *)channel->unknown_3c;
    packet[0] += current[0];
    packet[1] += current[1];
    packet[2] += current[2];
#endif
    return (uint8_t)CameraMoveSetVectorClamped(channel, scratch);
}

int32_t CameraMoveAddAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
#else
    volatile uint32_t *packet = scratch->packet_08.word;
    const volatile uint32_t *current = (const volatile uint32_t *)channel->unknown_3c;
    packet[0] += current[0];
    packet[1] += current[1];
    packet[2] += current[2];
#endif
    return (uint8_t)CameraMoveSetAngleClamped(channel, scratch);
}

int32_t CameraMoveSnapToTarget(SfCameraMoveChannel *channel, SfOffset4 *components)
{
    uint8_t result = 1;
    SfOffset4 *orientation = (SfOffset4 *)channel->unknown_3c;
    SfOffset4 *state = (SfOffset4 *)(channel->unknown_3c + 0x10);
    if (channel->word_04 == 0)
        state->word[0] = orientation->word[0];
    else if (components != NULL) {
        if (components->word[0] == 1)
            state->word[0] = orientation->word[0];
        if (components->word[1] == 1)
            state->word[1] = orientation->word[1];
        if (components->word[2] == 1)
            state->word[2] = orientation->word[2];
    } else
        result = 0;
    return result;
}

/* SF1 unit: camera_setters */
#include "sf/recovered.h"

#ifndef SF_PS1_MATCHING

#define R32(a) (*(const volatile uint32_t *)(uintptr_t)(a))
#define W32(a,v) (*(volatile uint32_t *)(uintptr_t)(a) = (uint32_t)(v))
#define R8(a) (*(const volatile uint8_t *)(uintptr_t)(a))
#define LOCAL(p) ((uintptr_t)(p))
#define FRAME(f,m) EGSFrameGetMatrix((f), 0u, (m))
#define REVERSE(v,m,o) EGSGeometry_ReverseTransformVector((SfOffset4 *)(uintptr_t)(v), (m), (SfOffset4 *)(uintptr_t)(o))
#define PITCH(v,o) EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)(v), (uint32_t *)(uintptr_t)(o))
#define YAW(v,o) EGSGeometry_VectorGetXZAngleFromZAxis((SfOffset4 *)(v), (uint32_t *)(uintptr_t)(o))
#define NORMALIZE(v,o) CameraWrapAngle((v), (uint32_t *)(uintptr_t)(o))
#define DELTA(p,v,o) CameraUnwrapAngleNear((p), (v), (uint32_t *)(uintptr_t)(o))
#define SYNC(c,m) CameraMoveSnapToTarget((SfCameraMoveChannel *)(uintptr_t)(c), (SfOffset4 *)(uintptr_t)(m))
#define ANGULAR(c,s) CameraMoveSetAngleClamped((SfCameraMoveChannel *)(uintptr_t)(c), (SfCameraMoveScratch *)(uintptr_t)(s))

#endif

int32_t CameraMoveSetVectorClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING

    uint32_t matrix[8];
    int32_t input, value;
    uint8_t result = 1;
    if (((SfAddress *)channel->unknown_13c)[1] != 0) {
        EGSFrameGetMatrix(*(SfAddress *)(uintptr_t)((SfAddress *)channel->unknown_13c)[1], 0, matrix);
        EGSGeometry_ReverseTransformVector(&scratch->packet_08, matrix, &scratch->packet_08);
    }
    if (scratch->components_1c.word[0] == 1) {
        input = (int32_t)scratch->packet_08.word[0];
        if (input < (int32_t)channel->value_9c.word[0])
            value = (int32_t)channel->value_9c.word[0];
        else {
            if ((int32_t)channel->value_ac.word[0] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[0];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[0] = (uint32_t)value;
        channel->value_8c.word[0] = 1;
    }
    if (scratch->components_1c.word[1] == 1) {
        input = (int32_t)scratch->packet_08.word[1];
        if (input < (int32_t)channel->value_9c.word[1])
            value = (int32_t)channel->value_9c.word[1];
        else {
            if ((int32_t)channel->value_ac.word[1] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[1];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[1] = (uint32_t)value;
        channel->value_8c.word[1] = 1;
    }
    if (scratch->components_1c.word[2] == 1) {
        input = (int32_t)scratch->packet_08.word[2];
        if (input < (int32_t)channel->value_9c.word[2])
            value = (int32_t)channel->value_9c.word[2];
        else {
            if ((int32_t)channel->value_ac.word[2] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[2];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[2] = (uint32_t)value;
        channel->value_8c.word[2] = 1;
    }
    if (((SfAddress *)channel->unknown_13c)[0] != 0) {
        scratch->packet_08.word[0] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[0];
        scratch->packet_08.word[1] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[1];
        scratch->packet_08.word[2] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[2];
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)CameraMoveSnapToTarget(channel, &scratch->components_1c);
    return result;

#else

    uint32_t matrix[8];
    uintptr_t c = (uintptr_t)channel, s = (uintptr_t)scratch, reference;
    uint32_t axis, input_word, reference_word;
    int32_t input, lower, upper, value;
    uint8_t result = 1;
    if (R32(c + 0x140u) != 0u) {
        FRAME(R32(R32(c + 0x140u)), matrix);
        REVERSE(s + 8u, matrix, s + 8u);
    }
    for (axis = 0; axis < 3u; ++axis) {
        if (R32(s + 0x1cu + 4u*axis) == 1u) {
            input = (int32_t)R32(s + 8u + 4u*axis);
            lower = (int32_t)R32(c + 0x9cu + 4u*axis);
            if (input < lower)
                value = lower;
            else {
                upper = (int32_t)R32(c + 0xacu + 4u*axis);
                value = upper >= input ? input : upper;
            }
            W32(c + 0x3cu + 4u*axis, (uint32_t)value);
            W32(c + 0x8cu + 4u*axis, 1u);
        }
    }
    reference = R32(c + 0x13cu);
    if (reference != 0u) {
        for (axis = 0; axis < 3u; ++axis) {
            if (axis != 0u) reference = R32(c + 0x13cu);
            input_word = R32(s + 8u + 4u*axis);
            reference_word = R32(reference + 4u*axis);
            W32(s + 8u + 4u*axis, input_word - reference_word);
        }
    }
    if (R8(s + 0x2cu) == 1u)
        result = (uint8_t)SYNC(c, s + 0x1cu);
    return result;

#endif
}

int32_t CameraMoveSetAngleClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING

    int32_t input, value;
    uint32_t *position;
    uint8_t result = 1;
    if (scratch->components_1c.word[0] == 1) {
        input = (int32_t)scratch->packet_08.word[0];
        if (input < (int32_t)channel->value_9c.word[0])
            value = (int32_t)channel->value_9c.word[0];
        else {
            if ((int32_t)channel->value_ac.word[0] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[0];
        }
        scratch->packet_08.word[0] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[0]) {
            CameraWrapAngle(value, &((SfOffset4 *)channel->unknown_3c)->word[0]);
            position = &channel->value_0c.word[0];
            CameraWrapAngle((int32_t)*position, position);
            CameraUnwrapAngleNear((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[0], position);
        }
        channel->value_8c.word[0] = 1;
    }
    if (scratch->components_1c.word[1] == 1) {
        input = (int32_t)scratch->packet_08.word[1];
        if (input < (int32_t)channel->value_9c.word[1])
            value = (int32_t)channel->value_9c.word[1];
        else {
            if ((int32_t)channel->value_ac.word[1] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[1];
        }
        scratch->packet_08.word[1] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[1]) {
            CameraWrapAngle(value, &((SfOffset4 *)channel->unknown_3c)->word[1]);
            position = &channel->value_0c.word[1];
            CameraWrapAngle((int32_t)*position, position);
            CameraUnwrapAngleNear((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[1], position);
        }
        channel->value_8c.word[1] = 1;
    }
    if (scratch->components_1c.word[2] == 1) {
        input = (int32_t)scratch->packet_08.word[2];
        if (input < (int32_t)channel->value_9c.word[2])
            value = (int32_t)channel->value_9c.word[2];
        else {
            if ((int32_t)channel->value_ac.word[2] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[2];
        }
        scratch->packet_08.word[2] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[2]) {
            CameraWrapAngle(value, &((SfOffset4 *)channel->unknown_3c)->word[2]);
            position = &channel->value_0c.word[2];
            CameraWrapAngle((int32_t)*position, position);
            CameraUnwrapAngleNear((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[2], position);
        }
        channel->value_8c.word[2] = 1;
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)CameraMoveSnapToTarget(channel, &scratch->components_1c);
    return result;

#else

    uintptr_t c = (uintptr_t)channel, s = (uintptr_t)scratch, position;
    uint32_t axis;
    int32_t input, lower, upper, value, position_value, orientation_value;
    uint8_t result = 1;
    for (axis = 0; axis < 3u; ++axis) {
        if (R32(s + 0x1cu + 4u*axis) == 1u) {
            input = (int32_t)R32(s + 8u + 4u*axis);
            lower = (int32_t)R32(c + 0x9cu + 4u*axis);
            if (input < lower)
                value = lower;
            else {
                upper = (int32_t)R32(c + 0xacu + 4u*axis);
                value = upper >= input ? input : upper;
            }
            W32(s + 8u + 4u*axis, (uint32_t)value);
            if ((uint32_t)value != R32(c + 0x3cu + 4u*axis)) {
                NORMALIZE(value, c + 0x3cu + 4u*axis);
                position = c + 0x0cu + 4u*axis;
                position_value = (int32_t)R32(position);
                NORMALIZE(position_value, position);
                position_value = (int32_t)R32(position);
                orientation_value = (int32_t)R32(c + 0x3cu + 4u*axis);
                DELTA(position_value, orientation_value, position);
            }
            W32(c + 0x8cu + 4u*axis, 1u);
        }
    }
    if (R8(s + 0x2cu) == 1u)
        result = (uint8_t)SYNC(c, s + 0x1cu);
    return result;

#endif
}

int32_t CameraMoveSetAngleFromDirection(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
#ifdef SF_PS1_MATCHING

    uint32_t matrix[8];
    SfOffset4 direction;
    if (((SfAddress *)channel->unknown_13c)[1] != 0) {
        EGSFrameGetMatrix(*(SfAddress *)(uintptr_t)((SfAddress *)channel->unknown_13c)[1], 0, matrix);
        EGSGeometry_ReverseTransformVector(&scratch->packet_08, matrix, &direction);
    } else
        direction = scratch->packet_08;
    if (scratch->components_1c.word[0] == 1)
        EGSGeometryFIX_VectorGetAngleFromXZPlane(&direction, &scratch->packet_08.word[0]);
    if (scratch->components_1c.word[1] == 1) {
        if (direction.word[0] == 0 && direction.word[2] == 0)
            scratch->packet_08.word[1] = ((SfOffset4 *)channel->unknown_3c)->word[1];
        else
            EGSGeometry_VectorGetXZAngleFromZAxis(&direction, &scratch->packet_08.word[1]);
    }
    if (scratch->components_1c.word[2] == 1)
        scratch->packet_08.word[2] = ((SfOffset4 *)channel->unknown_3c)->word[2];
    if (((SfAddress *)channel->unknown_13c)[0] != 0) {
        scratch->packet_08.word[0] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[0];
        scratch->packet_08.word[1] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[1];
        scratch->packet_08.word[2] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[2];
    }
    return (uint8_t)CameraMoveSetAngleClamped(channel, scratch);

#else

    uint32_t matrix[8], direction[4];
    uintptr_t c = (uintptr_t)channel, s = (uintptr_t)scratch, reference;
    uint32_t axis, input_word, reference_word;
    if (R32(c + 0x140u) != 0u) {
        FRAME(R32(R32(c + 0x140u)), matrix);
        REVERSE(s + 8u, matrix, LOCAL(direction));
    } else {
        /* Preserve the original four-word snapshot, including incoming W. */
        direction[0] = R32(s + 8u);
        direction[1] = R32(s + 12u);
        direction[2] = R32(s + 16u);
        direction[3] = R32(s + 20u);
    }
    if (R32(s + 0x1cu) == 1u)
        PITCH(direction, s + 8u);
    if (R32(s + 0x20u) == 1u) {
        if (direction[0] == 0u && direction[2] == 0u)
            W32(s + 12u, R32(c + 0x40u));
        else
            YAW(direction, s + 12u);
    }
    if (R32(s + 0x24u) == 1u)
        W32(s + 16u, R32(c + 0x44u));
    reference = R32(c + 0x13cu);
    if (reference != 0u) {
        for (axis = 0; axis < 3u; ++axis) {
            if (axis != 0u) reference = R32(c + 0x13cu);
            input_word = R32(s + 8u + 4u*axis);
            reference_word = R32(reference + 4u*axis);
            W32(s + 8u + 4u*axis, input_word - reference_word);
        }
    }
    return (uint8_t)ANGULAR(c, s);

#endif
}

/* SF1 unit: camera_scalar part 1 of 2 */
#include "sf/recovered.h"
#ifdef SF_PS1_MATCHING
int abs(int value);
#endif

/* The inspected callers ignore v0. These authored void declarations avoid
 * assigning meaning to incidental register contents on return. */
void CameraWrapAngle(int32_t value, uint32_t *output)
{
#ifdef SF_PS1_MATCHING
    if (abs(value) > 4096)
#else
    /* MIPS negation wraps for INT_MIN; signed C abs() is undefined there. */
    uint32_t magnitude = value < 0 ? 0u - (uint32_t)value : (uint32_t)value;
    if ((int32_t)magnitude > 4096)
#endif
        EGSMath_ValueModulus(value, 4096, &value);
    if (value > 2048)
        value = (int32_t)((uint32_t)value - 4096u);
    else if (value < -2048)
        value = (int32_t)((uint32_t)value + 4096u);
    *output = (uint32_t)value;
}

void CameraUnwrapAngleNear(int32_t position, int32_t orientation, uint32_t *output)
{
    int32_t difference = (int32_t)((uint32_t)position - (uint32_t)orientation);
    if (difference > 2048)
        *output = (uint32_t)position - 4096u;
    else if (difference < -2048)
        *output = (uint32_t)position + 4096u;
    else
        *output = (uint32_t)position;
}


/* SF1 unit: demo_map_matches part 103 of 270 */
/* 0x80019768: SfCameraAccessInfo (authored name; already bound under this name for its callers). Reads or writes one camera info field by access kind through CameraSaveRestoreWord (word fields) and CameraSaveRestoreVector (vector fields); kinds 4-6 apply only when the info matches the current record and kind 8 only when it does not. Returns 1 on success, 0 when the info is empty (for kinds other than 0) or the kind is unsupported. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t SfCameraAccessInfo(int32_t frame, uint8_t *info, int32_t access, uint8_t *current)
{
    extern int32_t CameraSaveRestoreWord(int32_t mode, int32_t *value, uint8_t flag, int32_t *save);
    extern int32_t CameraSaveRestoreVector(int32_t mode, uint8_t *vector, int32_t flag, uint8_t *record);
    int32_t *value = (int32_t *)info;
    int32_t *save = (int32_t *)current;
    int32_t ok = 1;

    if (*value != 0 || access == 0) {
        switch (access) {
        case 0:
            CameraSaveRestoreWord(frame, value, 0, save);
            break;
        case 1:
            CameraSaveRestoreVector(frame, (uint8_t *)(value + 1), 0, (uint8_t *)save);
            break;
        case 2:
            CameraSaveRestoreVector(frame, (uint8_t *)(value + 5), 0, (uint8_t *)save);
            break;
        case 3:
            CameraSaveRestoreVector(frame, (uint8_t *)(value + 9), 0, (uint8_t *)save);
            break;
        case 7:
            CameraSaveRestoreVector(frame, (uint8_t *)(value + 25), 0, (uint8_t *)save);
            break;
        case 9:
            CameraSaveRestoreWord(frame, value + 33, 1, save);
            break;
        default:
            if (*value == *save) {
                switch (access) {
                case 4:
                    CameraSaveRestoreVector(frame, (uint8_t *)(value + 13), 0, (uint8_t *)save);
                    break;
                case 5:
                    CameraSaveRestoreVector(frame, (uint8_t *)(value + 17), 0, (uint8_t *)save);
                    break;
                case 6:
                    CameraSaveRestoreVector(frame, (uint8_t *)(value + 21), 0, (uint8_t *)save);
                    break;
                default:
                    ok = 0;
                    break;
                }
            } else if (access == 8) {
                CameraSaveRestoreVector(frame, (uint8_t *)(value + 29), 0, (uint8_t *)save);
            } else {
                ok = 0;
            }
            break;
        }
    } else {
        ok = 0;
    }
    return ok;
}
#endif


/* SF1 unit: demo_map_matches part 66 of 270 */
/* 0x8001987C: CameraSaveRestoreWord (authored name; counterpart unnamed in both MAPs). Two-mode save/restore helper: mode 0 records a word and its address into the save pair, mode 1 restores the saved word when the flag equals the mode; returns 1 on success and 0 otherwise. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t CameraSaveRestoreWord(int32_t mode, int32_t *value, uint8_t flag, int32_t *save)
{
    uint8_t ok = 1;

    switch (mode) {
    case 0:
        save[0] = *value;
        save[1] = (int32_t)value;
        break;
    case 1:
        if (flag == mode) {
            *value = save[0];
        } else {
            ok = 0;
        }
        break;
    default:
        ok = 0;
        break;
    }
    return ok;
}
#endif


/* SF1 unit: claude_main_r3 part 13 of 35 */
/* 0x800198CC: CameraSaveRestoreVector (retail inventory name). Mode 0 saves a 16-byte vector and its source pointer in a record; mode 1 restores it when the flag byte is 1; returns 0 for other modes or a cleared flag. Match-main round 3, reconstructed from the US retail executable. */
int32_t CameraSaveRestoreVector(int32_t mode, uint8_t *vector, int32_t flag, uint8_t *record)
{
    typedef struct SfVrVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfVrVec;
    typedef struct SfVrRec {
        uint8_t pad00[8];
        SfVrVec saved;
        SfVrVec *source;
    } SfVrRec;
    SfVrVec *vec = (SfVrVec *)vector;
    uint8_t result = 1;

    switch (mode) {
    case 0:
        ((SfVrRec *)record)->saved = *vec;
        ((SfVrRec *)record)->source = vec;
        break;
    case 1:
        if ((uint8_t)flag == 1)
            *vec = ((SfVrRec *)record)->saved;
        else
            result = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}


/* SF1 unit: demo_map_matches part 88 of 270 */
/* 0x80019954: CameraUpdateInstance (authored name; counterpart unnamed in both MAPs). Per-camera update: runs CameraUpdateLeadPosition and CameraUpdateWatchPosition on the scratchpad stack, the camera's vtable entry +4, CameraUpdateMoves on the scratchpad stack, vtable entry +8, then CameraUpdateFrameTracker on the scratchpad stack. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void CameraUpdateInstance(SfCamera *camera)
{
    typedef void (*SfCameraFn)(SfCamera *camera);

    SF_SPAD_CALL1(CameraUpdateLeadPosition, camera);
    SF_SPAD_CALL1(CameraUpdateWatchPosition, camera);
    (*(SfCameraFn *)(*(uint8_t **)((uint8_t *)camera + 8) + 4))(camera);
    SF_SPAD_CALL1(CameraUpdateMoves, camera);
    (*(SfCameraFn *)(*(uint8_t **)((uint8_t *)camera + 8) + 8))(camera);
    SF_SPAD_CALL1(CameraUpdateFrameTracker, camera);
    SF_LOAD_DELAY();
}
#endif


/* SF1 unit: position part 1 of 2 */
#include "sf/recovered.h"

void CameraUpdatePositionState(SfPositionState *state, const SfOffset4 *input, uint8_t vector)
{
    SfOffset4 previous_value, previous_velocity;
    if (!vector) {
        previous_value.word[0] = state->value_00.word[0];
        previous_velocity.word[0] = state->velocity_10.word[0];
        state->value_00.word[0] = input->word[0];
        state->velocity_10.word[0] = (state->value_00.word[0] - previous_value.word[0]) << 12;
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
    } else {
#ifdef SF_PS1_MATCHING
        previous_value = state->value_00;
        previous_velocity = state->velocity_10;
        state->value_00 = *input;
#else
        previous_value.word[0] = state->value_00.word[0];
        previous_value.word[1] = state->value_00.word[1];
        previous_value.word[2] = state->value_00.word[2];
        previous_value.word[3] = state->value_00.word[3];
        previous_velocity.word[0] = state->velocity_10.word[0];
        previous_velocity.word[1] = state->velocity_10.word[1];
        previous_velocity.word[2] = state->velocity_10.word[2];
        previous_velocity.word[3] = state->velocity_10.word[3];
        {
            uint32_t x = input->word[0], y = input->word[1];
            uint32_t z = input->word[2], fourth = input->word[3];
            state->value_00.word[0] = x;
            state->value_00.word[1] = y;
            state->value_00.word[2] = z;
            state->value_00.word[3] = fourth;
        }
#endif
        state->velocity_10.word[0] = state->value_00.word[0] - previous_value.word[0];
        state->velocity_10.word[1] = state->value_00.word[1] - previous_value.word[1];
        state->velocity_10.word[2] = state->value_00.word[2] - previous_value.word[2];
        EGSMath_VectorINTtoFIX(state->velocity_10.word, state->velocity_10.word);
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
        state->acceleration_20.word[1] = state->velocity_10.word[1] - previous_velocity.word[1];
        state->acceleration_20.word[2] = state->velocity_10.word[2] - previous_velocity.word[2];
    }
}


/* SF1 unit: transform */
#include "sf/recovered.h"

uint32_t CameraTransformPointLevel(const SfOffset4 *point, uintptr_t frame_address, SfOffset4 *output)
{
    static const SfTransformVector4 up_source = {0, 4096, 0, 0};
    const SfTransformMatrix *frame=(const SfTransformMatrix *)frame_address;
    SfTransformVector4 right;
    SfTransformVector4 up;
    SfTransformVector4 forward;
    SfTransformVector4 translation;
    SfTransformMatrix matrix;
    SfTransformMatrix reflected;
    int32_t forward_x, forward_y, forward_z, up_x, up_y, up_z;
    up = up_source;
    reflected.m[0][0] = frame->m[0][0];
    reflected.m[0][1] = -frame->m[0][1];
    reflected.m[0][2] = frame->m[0][2];
    reflected.m[1][0] = -frame->m[1][0];
    reflected.m[1][1] = frame->m[1][1];
    reflected.m[1][2] = -frame->m[1][2];
    reflected.m[2][0] = frame->m[2][0];
    reflected.m[2][1] = -frame->m[2][1];
    reflected.m[2][2] = frame->m[2][2];
    forward.x = reflected.m[0][2];
    forward.y = reflected.m[1][2];
    forward.z = reflected.m[2][2];
    if (forward.y) {
        forward.y = 0;
        sf_transform_normalize(&forward, &forward);
    }
    /* Snapshot the basis words before narrowing them into the matrix. */
    forward_z = forward.z;
    forward_x = forward.x;
    up_x = up.x;
    up_y = up.y;
    up_z = up.z;
    forward_y = forward.y;
    right.x = forward_z;
    right.y = 0;
    right.z = 0u - (uint32_t)forward_x;
    matrix.m[0][0] = (int16_t)(forward_z);
    matrix.m[1][0] = (int16_t)(0);
    matrix.m[2][0] = (int16_t)(0u - (uint32_t)forward_x);
    matrix.m[0][1] = (int16_t)(up_x);
    matrix.m[1][1] = (int16_t)(up_y);
    matrix.m[2][1] = (int16_t)(up_z);
    matrix.m[0][2] = (int16_t)(forward_x);
    matrix.m[1][2] = (int16_t)(forward_y);
    matrix.m[2][2] = (int16_t)(forward_z);
    translation.x = frame->t[0];
    translation.y = frame->t[1];
    translation.z = frame->t[2];
    translation.y = 0u - (uint32_t)translation.y;
    matrix.t[0] = translation.x;
    matrix.t[1] = translation.y;
    matrix.t[2] = translation.z;
    (void)right;
    sf_transform_apply_matrix(&matrix, point, output);
    output->word[0] += matrix.t[0];
    output->word[1] += matrix.t[1];
    return output->word[2] += matrix.t[2];
}

/* SF1 unit: demo_map_matches part 98 of 270 */
/* 0x80019E18: CameraUpdateFrameTracker (authored name; counterpart unnamed in both MAPs). Updates a camera frame tracker: copies the frame translation (y negated) into the tracked position, derives pitch and yaw from the frame's local Z axis and, when the local Y axis points down, flips both by half a turn before updating the tracked angles. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void CameraUpdateFrameTracker(void *object)
{
    typedef struct SfFrameTrackerView {
        uint8_t unknown_00[12];
        int32_t *frame_0c;
        SfPositionState position_10;
        SfPositionState angles_40;
        SfOffset4 forward_70;
    } SfFrameTrackerView;
    SfFrameTrackerView *tracker = object;
    SfOffset4 position;
    SfOffset4 angles;
    SfOffset4 up;

    position.word[0] = tracker->frame_0c[5];
    position.word[1] = tracker->frame_0c[6];
    position.word[2] = tracker->frame_0c[7];
    position.word[1] = -position.word[1];
    CameraUpdatePositionState(&tracker->position_10, &position, 1);
    EGSFrameGetLocalZ((SfMatrix32 *)tracker->frame_0c, 0, (SfVector3 *)&tracker->forward_70);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&tracker->forward_70, &angles.word[0]);
    EGSGeometry_VectorGetXZAngleFromZAxis(&tracker->forward_70, &angles.word[1]);
    angles.word[2] = 0;
    EGSFrameGetLocalY((SfMatrix32 *)tracker->frame_0c, 0, (SfVector3 *)&up);
    if ((int32_t)up.word[1] < 0) {
        if ((int32_t)angles.word[0] >= 0)
            angles.word[0] = 2048 - angles.word[0];
        else
            angles.word[0] = -2048 - angles.word[0];
        if ((int32_t)angles.word[1] >= 0)
            angles.word[1] -= 2048;
        else
            angles.word[1] += 2048;
    }
    CameraUpdatePositionState(&tracker->angles_40, &angles, 1);
}
#endif


/* SF1 unit: demo_map_matches part 118 of 270 */
/* 0x80019F24: CameraUpdateMoves (authored name; counterpart is an unnamed static camera helper in the prototype (UnfilteredSyphon camera.c func_800199A0)). Updates the camera's nine 324-byte move records at camera+432, stepping each active move through CameraUpdatePositionState and CameraMoveStepSpring. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t CameraUpdateMoves(uint8_t *cameraPtr)
{
    typedef struct SfCamMoveVec3 {
        int32_t x;
        int32_t y;
        int32_t z;
    } SfCamMoveVec3;
    typedef struct SfCamMoveRange {
        int32_t w[4];
    } SfCamMoveRange;
    typedef struct SfCameraMove {
        uint8_t active;
        uint8_t opaque01[3];
        int32_t type;
        uint8_t opaque08[52];
        SfCamMoveVec3 value;
        uint8_t opaque48[4];
        SfCamMoveVec3 target;
        uint8_t opaque58[4];
        uint8_t motion[48];
        int32_t changed[3];
        uint8_t opaque98[4];
        SfCamMoveRange min;
        SfCamMoveRange max;
        SfCamMoveRange nextMin;
        SfCamMoveRange nextMax;
        uint8_t limit[12];
        uint8_t opaqueE8[36];
        uint8_t nextLimit[12];
        uint8_t opaque118[44];
    } SfCameraMove;
    typedef struct SfCameraMoves {
        uint8_t opaque000[432];
        SfCameraMove move[9];
    } SfCameraMoves;
    extern void sfCameraMoveMotion(uint8_t *motion, SfCamMoveVec3 *value, int32_t full) __asm__("CameraUpdatePositionState");
    extern void sfCameraMoveStep(SfCameraMove *move) __asm__("CameraMoveStepSpring");
    SfCameraMoves *cam = (SfCameraMoves *)cameraPtr;
    uint8_t ret = 1;
    int32_t i;
    SfCameraMove *move;
    int32_t full;

    for (i = 0; i < 9; i++) {
        move = &cam->move[i];
        if (move != 0 && move->active == 1) {
            full = move->type != 0;
            sfCameraMoveMotion(move->motion, &move->value, full);
            sfCameraMoveStep(move);
            if (!full) {
                if (move->changed[0] == 0) {
                    move->value.x = move->target.x;
                } else {
                    move->changed[0] = 0;
                }
            } else {
                if (move->changed[0] == 0) {
                    move->value.x = move->target.x;
                } else {
                    move->changed[0] = 0;
                }
                if (move->changed[1] == 0) {
                    move->value.y = move->target.y;
                } else {
                    move->changed[1] = 0;
                }
                if (move->changed[2] == 0) {
                    move->value.z = move->target.z;
                } else {
                    move->changed[2] = 0;
                }
            }
            move->min = move->nextMin;
            move->max = move->nextMax;
            EGSMiscMemcpy(move->limit, move->nextLimit, 12);
        }
    }
    return ret;
}
#endif


/* SF1 unit: demo_map_matches part 155 of 270 */
/* 0x8001A0A4: CameraMoveStepSpring (placeholder name kept; the prototype counterpart func_80019B20 (camera.c) is unnamed in the prototype SIPHON.MAP). Camera move step: when the move is active, runs the per-component spring integrator (CameraSpringStepScalar) on X only, on all three vector components through CameraSpringStepVector or CameraSpringStepXZ (the latter followed by a Y spring), or on X/Y/Z separately, depending on the move mode, copying value/velocity/acceleration through the shared spring scratch blocks. Returns 0 for an unknown mode. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t CameraMoveStepSpring(void *moveArg)
{
    typedef struct SfCamVec4 { int32_t vx, vy, vz, pad; } SfCamVec4;
    typedef struct SfCamSpringScalarT {
        int32_t value, vel, accel, target, targetVel, targetAccel, maxVel, maxAccel, gain;
    } SfCamSpringScalarT;
    typedef struct SfCamSpringVectorT {
        SfCamVec4 value, vel, accel, target, targetVel, targetAccel;
        int32_t maxVel, maxAccel, gain;
    } SfCamSpringVectorT;
    typedef struct SfCamMoveInfo {
        uint8_t active;
        uint8_t pad01[3];
        int32_t type;
        int32_t mode;
        SfCamVec4 value, vel, accel;
        uint8_t pad3c[32];
        SfCamVec4 motionValue, motionVel, motionAccel;
        uint8_t pad8c[80];
        SfCamVec4 limit[3];
    } SfCamMoveInfo;
    extern SfCamSpringScalarT SfCamSpringScalar;
    extern SfCamSpringVectorT SfCamSpringVector;
    void CameraSpringStepScalar(SfCamSpringScalarT *);
    void CameraSpringStepVector(SfCamSpringVectorT *);
    void CameraSpringStepXZ(SfCamSpringVectorT *);
    SfCamMoveInfo *move = moveArg;
    uint8_t ret = 1;

    if (move->active == 1) {
        if (move->type == 0) {
            SfCamSpringScalar.value = move->value.vx;
            SfCamSpringScalar.vel = move->vel.vx;
            SfCamSpringScalar.accel = move->accel.vx;
            SfCamSpringScalar.target = move->motionValue.vx;
            SfCamSpringScalar.targetVel = move->motionVel.vx;
            SfCamSpringScalar.targetAccel = move->motionAccel.vx;
            SfCamSpringScalar.maxVel = move->limit[0].vx;
            SfCamSpringScalar.maxAccel = move->limit[1].vx;
            SfCamSpringScalar.gain = move->limit[2].vx;
            CameraSpringStepScalar(&SfCamSpringScalar);
            move->value.vx = SfCamSpringScalar.value;
            move->vel.vx = SfCamSpringScalar.vel;
            move->accel.vx = SfCamSpringScalar.accel;
        } else {
            switch (move->mode) {
            case 0:
                SfCamSpringVector.value = move->value;
                SfCamSpringVector.vel = move->vel;
                SfCamSpringVector.accel = move->accel;
                SfCamSpringVector.target = move->motionValue;
                SfCamSpringVector.targetVel = move->motionVel;
                SfCamSpringVector.targetAccel = move->motionAccel;
                SfCamSpringVector.maxVel = move->limit[0].vx;
                SfCamSpringVector.maxAccel = move->limit[1].vx;
                SfCamSpringVector.gain = move->limit[2].vx;
                CameraSpringStepVector(&SfCamSpringVector);
                move->value = SfCamSpringVector.value;
                move->vel = SfCamSpringVector.vel;
                move->accel = SfCamSpringVector.accel;
                break;
            case 1:
                SfCamSpringVector.value = move->value;
                SfCamSpringVector.vel = move->vel;
                SfCamSpringVector.accel = move->accel;
                SfCamSpringVector.target = move->motionValue;
                SfCamSpringVector.targetVel = move->motionVel;
                SfCamSpringVector.targetAccel = move->motionAccel;
                SfCamSpringVector.maxVel = move->limit[0].vx;
                SfCamSpringVector.maxAccel = move->limit[1].vx;
                SfCamSpringVector.gain = move->limit[2].vx;
                CameraSpringStepXZ(&SfCamSpringVector);
                move->value = SfCamSpringVector.value;
                move->vel = SfCamSpringVector.vel;
                move->accel = SfCamSpringVector.accel;
                SfCamSpringScalar.value = move->value.vy;
                SfCamSpringScalar.vel = move->vel.vy;
                SfCamSpringScalar.accel = move->accel.vy;
                SfCamSpringScalar.target = move->motionValue.vy;
                SfCamSpringScalar.targetVel = move->motionVel.vy;
                SfCamSpringScalar.targetAccel = move->motionAccel.vy;
                SfCamSpringScalar.maxVel = move->limit[0].vy;
                SfCamSpringScalar.maxAccel = move->limit[1].vy;
                SfCamSpringScalar.gain = move->limit[2].vy;
                CameraSpringStepScalar(&SfCamSpringScalar);
                move->value.vy = SfCamSpringScalar.value;
                move->vel.vy = SfCamSpringScalar.vel;
                move->accel.vy = SfCamSpringScalar.accel;
                break;
            case 2:
                SfCamSpringScalar.value = move->value.vx;
                SfCamSpringScalar.vel = move->vel.vx;
                SfCamSpringScalar.accel = move->accel.vx;
                SfCamSpringScalar.target = move->motionValue.vx;
                SfCamSpringScalar.targetVel = move->motionVel.vx;
                SfCamSpringScalar.targetAccel = move->motionAccel.vx;
                SfCamSpringScalar.maxVel = move->limit[0].vx;
                SfCamSpringScalar.maxAccel = move->limit[1].vx;
                SfCamSpringScalar.gain = move->limit[2].vx;
                CameraSpringStepScalar(&SfCamSpringScalar);
                move->value.vx = SfCamSpringScalar.value;
                move->vel.vx = SfCamSpringScalar.vel;
                move->accel.vx = SfCamSpringScalar.accel;
                SfCamSpringScalar.value = move->value.vy;
                SfCamSpringScalar.vel = move->vel.vy;
                SfCamSpringScalar.accel = move->accel.vy;
                SfCamSpringScalar.target = move->motionValue.vy;
                SfCamSpringScalar.targetVel = move->motionVel.vy;
                SfCamSpringScalar.targetAccel = move->motionAccel.vy;
                SfCamSpringScalar.maxVel = move->limit[0].vy;
                SfCamSpringScalar.maxAccel = move->limit[1].vy;
                SfCamSpringScalar.gain = move->limit[2].vy;
                CameraSpringStepScalar(&SfCamSpringScalar);
                move->value.vy = SfCamSpringScalar.value;
                move->vel.vy = SfCamSpringScalar.vel;
                move->accel.vy = SfCamSpringScalar.accel;
                SfCamSpringScalar.value = move->value.vz;
                SfCamSpringScalar.vel = move->vel.vz;
                SfCamSpringScalar.accel = move->accel.vz;
                SfCamSpringScalar.target = move->motionValue.vz;
                SfCamSpringScalar.targetVel = move->motionVel.vz;
                SfCamSpringScalar.targetAccel = move->motionAccel.vz;
                SfCamSpringScalar.maxVel = move->limit[0].vz;
                SfCamSpringScalar.maxAccel = move->limit[1].vz;
                SfCamSpringScalar.gain = move->limit[2].vz;
                CameraSpringStepScalar(&SfCamSpringScalar);
                move->value.vz = SfCamSpringScalar.value;
                move->vel.vz = SfCamSpringScalar.vel;
                move->accel.vz = SfCamSpringScalar.accel;
                break;
            default:
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#endif


/* SF1 unit: claude_main_r7_forced part 6 of 10 */
/* 0x8001A7AC: CameraSpringStepScalar (counterpart of the prototype camera.c func_8001A228, unnamed in SIPHON.MAP). Scalar camera spring step: unless at rest, the wanted velocity is the target offset times the gain, the acceleration toward it is clamped to maxAccel, the velocity is cut at zero or at the wanted value and clamped to maxVel, and the value moves by the velocity rounded away from zero from 20.12. The clamps are the prototype's two inline helpers, written as block macros over the locals' addresses. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void CameraSpringStepScalar(int32_t *springPtr)
{
    typedef struct SfCsSpring {
        int32_t value;
        int32_t vel;
        int32_t accel;
        int32_t target;
        int32_t pad10[2];
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCsSpring;
#define s ((SfCsSpring *)springPtr)
#define SF_CS_CLAMP_ABS(p, m) \
    if ((m) >= 0) { \
        if ((m) < *(p)) { \
            *(p) = (m); \
        } else if (*(p) < -(m)) { \
            *(p) = -(m); \
        } \
    }
#define SF_CS_CLAMP_ABS_ALWAYS(p, m) \
    { \
        int32_t _x = *(p); \
        int32_t _m = (m); \
        if (_m >= 0 && (_m < _x || _x < (_m = -_m))) { \
            *(p) = _m; \
        } else { \
            *(p) = _x; \
        } \
    }
    int32_t accel;
    int32_t vel;
    int32_t want;
    int32_t v;

    if (s->value == s->target && s->vel == 0 && s->accel == 0) {
        return;
    }
    want = (s->target - s->value) * s->gain;
    accel = want - s->vel;
    SF_CS_CLAMP_ABS(&accel, s->maxAccel);
    vel = s->vel + accel;
    if ((vel > 0 && want <= 0) || (vel < 0 && want >= 0)) {
        vel = 0;
    } else if ((vel > 0 && vel >= want) || (vel < 0 && vel <= want)) {
        vel = want;
    }
    SF_CS_CLAMP_ABS_ALWAYS(&vel, s->maxVel);
    s->accel = vel - s->vel;
    s->vel = vel;
    v = vel;
    if (v >= 0) {
        v += 0xFFF;
    } else {
        v -= 0xFFF;
    }
    if (v >= 0) {
        v >>= 12;
    } else {
        v = -(-v >> 12);
    }
    s->value += v;
    {
        /* FORCED: unused is never referenced; it only gives the 16-byte frame retail reserves (accel and vel at
           sp+0/4, 8 dead bytes above them), as in the prototype func_8001A228. Without it the frame is 8 bytes
           (best natural result 92/94 words, only the frame size differs). */
        int32_t unused[2];
    }
#undef SF_CS_CLAMP_ABS
#undef SF_CS_CLAMP_ABS_ALWAYS
#undef s
}
#endif


/* SF1 unit: demo_map_matches part 115 of 270 */
/* 0x8001A924: CameraSpringStepXZ (authored name; counterpart is an unnamed static camera spring helper in the prototype (UnfilteredSyphon camera.c func_8001A3A0)). Steps a camera XZ vector spring: projects target offset, velocity and acceleration onto the XZ direction to the target, runs the scalar spring step (CameraSpringStepScalar), and writes back the new velocity, acceleration and the rounded 20.12 position step. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CameraSpringStepXZ(uint8_t *springPtr)
{
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfSpringVec32;
    typedef struct {
        int32_t value;
        int32_t vel;
        int32_t accel;
        int32_t target;
        int32_t w16;
        int32_t w20;
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpring;
    typedef struct {
        SfSpringVec32 value;
        SfSpringVec32 vel;
        SfSpringVec32 accel;
        SfSpringVec32 target;
        int32_t w64[8];
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpringVec;
    extern void sfCameraSpringStep(SfCameraSpring *spring) __asm__("CameraSpringStepScalar");
    auto inline int32_t sfSpringRound(int32_t x)
    {
        x = x >= 0 ? x + 0xFFF : x - 0xFFF;
        return x >= 0 ? x >> 12 : -(-x >> 12);
    }
    SfCameraSpringVec *s = (SfCameraSpringVec *)springPtr;
    SfSpringVec32 d;
    SfSpringVec32 dir;
    SfSpringVec32 step;
    SfCameraSpring sp;

    if (s->value.vx == s->target.vx && s->vel.vx == 0 && s->accel.vx == 0 &&
        s->value.vz == s->target.vz && s->vel.vz == 0 && s->accel.vz == 0) {
        return;
    }
    d.vx = s->target.vx - s->value.vx;
    d.vy = 0;
    d.vz = s->target.vz - s->value.vz;
    if (d.vx != 0 || d.vz != 0) {
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&d, (uint32_t)(uintptr_t)&dir);
        sp.value = 0;
        sp.target = EGSMathFIXMul(d.vx, dir.vx) + EGSMathFIXMul(d.vz, dir.vz);
        sp.vel = EGSMathFIXMul(s->vel.vx, dir.vx) + EGSMathFIXMul(s->vel.vz, dir.vz);
        sp.accel = EGSMathFIXMul(s->accel.vx, dir.vx) + EGSMathFIXMul(s->accel.vz, dir.vz);
        sp.maxVel = s->maxVel;
        sp.maxAccel = s->maxAccel;
        sp.gain = s->gain;
        sfCameraSpringStep(&sp);
        step.vx = EGSMathFIXMul(dir.vx, sp.vel);
        step.vy = dir.vy;
        step.vz = EGSMathFIXMul(dir.vz, sp.vel);
    } else {
        step.vx = 0;
        step.vy = 0;
        step.vz = 0;
    }
    s->accel.vx = step.vx - s->vel.vx;
    s->accel.vy = s->accel.vy;
    s->accel.vz = step.vz - s->vel.vz;
    s->vel.vx = step.vx;
    s->vel.vy = s->vel.vy;
    s->vel.vz = step.vz;
    step.vx = sfSpringRound(step.vx);
    step.vy = sfSpringRound(step.vy);
    step.vz = sfSpringRound(step.vz);
    s->value.vx += step.vx;
    s->value.vy = s->value.vy;
    s->value.vz += step.vz;
}
#endif

/* 0x8001ABE4: CameraSpringStepVector (authored name; counterpart is an unnamed static camera spring helper in the prototype (UnfilteredSyphon camera.c func_8001A660)). Steps a camera 3D vector spring: the full XYZ form of CameraSpringStepXZ, projecting onto the unit direction to the target, running the scalar spring step (CameraSpringStepScalar) and applying the rounded velocity to the value. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CameraSpringStepVector(uint8_t *springPtr)
{
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfSpringVec32;
    typedef struct {
        int32_t value;
        int32_t vel;
        int32_t accel;
        int32_t target;
        int32_t w16;
        int32_t w20;
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpring;
    typedef struct {
        SfSpringVec32 value;
        SfSpringVec32 vel;
        SfSpringVec32 accel;
        SfSpringVec32 target;
        int32_t w64[8];
        int32_t maxVel;
        int32_t maxAccel;
        int32_t gain;
    } SfCameraSpringVec;
    extern void sfCameraSpringStep(SfCameraSpring *spring) __asm__("CameraSpringStepScalar");
    auto inline int32_t sfSpringRound(int32_t x)
    {
        x = x >= 0 ? x + 0xFFF : x - 0xFFF;
        return x >= 0 ? x >> 12 : -(-x >> 12);
    }
    SfCameraSpringVec *s = (SfCameraSpringVec *)springPtr;
    SfSpringVec32 d;
    SfSpringVec32 dir;
    SfSpringVec32 step;
    SfCameraSpring sp;

    if (s->value.vx == s->target.vx && s->vel.vx == 0 && s->accel.vx == 0 &&
        s->value.vy == s->target.vy && s->vel.vy == 0 && s->accel.vy == 0 &&
        s->value.vz == s->target.vz && s->vel.vz == 0 && s->accel.vz == 0) {
        return;
    }
    d.vx = s->target.vx - s->value.vx;
    d.vy = s->target.vy - s->value.vy;
    d.vz = s->target.vz - s->value.vz;
    if (d.vx != 0 || d.vy != 0 || d.vz != 0) {
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&d, (uint32_t)(uintptr_t)&dir);
        sp.value = 0;
        sp.target = EGSMathFIXMul(d.vx, dir.vx) + EGSMathFIXMul(d.vy, dir.vy) + EGSMathFIXMul(d.vz, dir.vz);
        sp.vel = EGSMathFIXMul(s->vel.vx, dir.vx) + EGSMathFIXMul(s->vel.vy, dir.vy) +
                 EGSMathFIXMul(s->vel.vz, dir.vz);
        sp.accel = EGSMathFIXMul(s->accel.vx, dir.vx) + EGSMathFIXMul(s->accel.vy, dir.vy) +
                   EGSMathFIXMul(s->accel.vz, dir.vz);
        sp.maxVel = s->maxVel;
        sp.maxAccel = s->maxAccel;
        sp.gain = s->gain;
        sfCameraSpringStep(&sp);
        step.vx = EGSMathFIXMul(dir.vx, sp.vel);
        step.vy = EGSMathFIXMul(dir.vy, sp.vel);
        step.vz = EGSMathFIXMul(dir.vz, sp.vel);
    } else {
        step.vx = 0;
        step.vy = 0;
        step.vz = 0;
    }
    s->accel.vx = step.vx - s->vel.vx;
    s->accel.vy = step.vy - s->vel.vy;
    s->accel.vz = step.vz - s->vel.vz;
    s->vel = step;
    step.vx = sfSpringRound(step.vx);
    step.vy = sfSpringRound(step.vy);
    step.vz = sfSpringRound(step.vz);
    s->value.vx += step.vx;
    s->value.vy += step.vy;
    s->value.vz += step.vz;
}
#endif


/* SF1 unit: claude_main_r5 part 4 of 17 */
/* 0x8001AF64: CameraSaveAndScaleDisplays (prototype MAP name CameraUpdateBeforeDisplay, paired by opcode shape; UnfilteredSyphon camera.c; the existing binding of that name sits on the restoring twin at 0x8001B040). Saves the display frame matrix and projection of both cameras into gCameraOriginalMatrices/gCameraOriginalProjections, then rescales each active camera with iCameraScale. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t CameraSaveAndScaleDisplays(void)
{
    extern uint32_t gCameraOriginalMatrices[16];
    extern int32_t gCameraOriginalProjections[2];
    extern int32_t iCameraScale(uint32_t *camera);
    int32_t i;
    SfAddress frame;

    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0) {
            frame = **(SfAddress **)(uintptr_t)gCameraList[i];
            EGSFrameGetMatrix(frame, 0, &gCameraOriginalMatrices[i * 8]);
            gCameraOriginalProjections[i] = *(uint16_t *)(*(uint8_t **)(uintptr_t)gCameraList[i] + 4);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0)
            iCameraScale((uint32_t *)(uintptr_t)gCameraList[i]);
    }
    return 1;
}
#endif


/* SF1 unit: counterpart_matches part 68 of 127 */
/* 0x8001B040: CameraUpdateBeforeDisplay (prototype and demo MAP name). Restores the saved matrix and projection of both cameras, then refreshes each active camera. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t CameraUpdateBeforeDisplay(void)
{
    extern uint32_t gCameraOriginalMatrices[16];
    extern int32_t gCameraOriginalProjections[2];
    extern void CameraUpdateInstance(SfAddress camera);
    int32_t i;

    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0) {
            EGSFrameSetMatrix(**(SfFrame ***)(uintptr_t)gCameraList[i], 0,
                              (SfMatrix32 *)&gCameraOriginalMatrices[i * 8]);
            *(int16_t *)(*(uint8_t **)(uintptr_t)gCameraList[i] + 4) = gCameraOriginalProjections[i];
        }
    }
    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0)
            CameraUpdateInstance(gCameraList[i]);
    }
    return 1;
}


/* SF1 unit: main_a_retail part 276 of 278 */
/* iCameraScale: retail 0x8001B120, 260 bytes. Name from SF2 SYPHON.MAP at 0x800313F4.
 * SF1 prototype 0x8001AB9C has the same body after relocating calls and jumps. */
int32_t iCameraScale(uint32_t *camera)
{
    extern int32_t EGSFrameGetLocalAxes(SfAddress frame, SfAddress relative, SfVector3 *x, SfVector3 *y, SfVector3 *z);
    int x[4];
    int y[4];
    int z[4];
#ifdef SF_HOST_TEST
    extern void *sf_draft_guest_ptr(uint32_t address);
#define SF_CAMERA_ADDRESS(a) ((uint8_t *)sf_draft_guest_ptr(a))
#else
#define SF_CAMERA_ADDRESS(a) ((uint8_t *)(uintptr_t)(a))
#endif
    uint32_t frame = *(uint32_t *)SF_CAMERA_ADDRESS(*camera);
    EGSFrameGetLocalAxes(frame, 0, (SfVector3 *)x, (SfVector3 *)y, (SfVector3 *)z);
    x[0] = EGSMathFIXMul(x[0], 27648);
    x[1] = EGSMathFIXMul(x[1], 27648);
    x[2] = EGSMathFIXMul(x[2], 27648);
    y[0] = EGSMathFIXMul(y[0], 27648);
    y[1] = EGSMathFIXMul(y[1], 27648);
    y[2] = EGSMathFIXMul(y[2], 27648);
    EGSFrameSetLocalAxes(SF_CAMERA_ADDRESS(frame), 0, x, y, z);
    *(uint16_t *)(SF_CAMERA_ADDRESS(*camera) + 4) = (uint16_t)((*(uint16_t *)(SF_CAMERA_ADDRESS(*camera) + 4) << 12) / 27648);
#undef SF_CAMERA_ADDRESS
    return 1;
}


/* SF1 unit: demo_map_matches part 148 of 270 */
/* 0x8001B224: CameraMapMoveToView (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8001ACA0 (gamecam.c) is unnamed in the prototype SIPHON.MAP). Game camera relative move: builds the camera's level forward vector (from the view matrix, or from the target angle while a cut is pending), derives the side vector and maps the input x/y/z move onto side, up and forward axes. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CameraMapMoveToView(void *vArg, void *outArg)
{
    typedef struct SfGcrVec { int32_t vx, vy, vz, pad; } SfGcrVec;
    typedef struct SfGcrMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGcrMat;
    typedef struct SfGcrFrame { SfGcrMat *matrix; } SfGcrFrame;
    typedef struct SfGcrCam { SfGcrFrame *frame; uint8_t pad004[2376]; int32_t angleMode; uint8_t pad950[52]; SfGcrVec angleTarget; } SfGcrCam;
    extern uint8_t sfGcrCut __asm__("SfByte_8011921A");
    extern SfGcrCam *sfGcrCamera __asm__("gCamera");
    extern void sfGcrAngleToVector(SfGcrVec *, SfGcrVec *) __asm__("EGSGeometry_AngleToVectorYX");
    extern void sfGcrNormal(SfGcrVec *, SfGcrVec *) __asm__("GTEMath_VectorNormal");
    extern int32_t sfGcrFixMul(int32_t, int32_t) __asm__("EGSMathFIXMul");
    SfGcrVec *v = vArg;
    SfGcrVec *out = outArg;
    SfGcrVec angle;
    SfGcrVec side;
    SfGcrVec fwd;
    SfGcrVec x;
    SfGcrMat m;
    int32_t *ps;
    int32_t *pf;
    int32_t up;

    if (sfGcrCut == 0) {
        m.m[0][0] = sfGcrCamera->frame->matrix->m[0][0];
        m.m[0][1] = -sfGcrCamera->frame->matrix->m[0][1];
        m.m[0][2] = sfGcrCamera->frame->matrix->m[0][2];
        m.m[1][0] = -sfGcrCamera->frame->matrix->m[1][0];
        m.m[1][1] = sfGcrCamera->frame->matrix->m[1][1];
        m.m[1][2] = -sfGcrCamera->frame->matrix->m[1][2];
        m.m[2][0] = sfGcrCamera->frame->matrix->m[2][0];
        m.m[2][1] = -sfGcrCamera->frame->matrix->m[2][1];
        m.m[2][2] = sfGcrCamera->frame->matrix->m[2][2];
        x.vx = m.m[0][0];
        x.vy = m.m[1][0];
        x.vz = m.m[2][0];
        fwd.vx = -x.vz;
        fwd.vy = 0;
        fwd.vz = x.vx;
    } else {
        if (sfGcrCamera->angleMode == 0) {
            angle.vx = sfGcrCamera->angleTarget.vx;
        } else {
            angle = sfGcrCamera->angleTarget;
        }
        sfGcrAngleToVector(&angle, &fwd);
    }
    if (fwd.vy != 0) {
        fwd.vy = 0;
        sfGcrNormal(&fwd, &fwd);
    }
    side.vx = fwd.vz;
    side.vy = 0;
    side.vz = -fwd.vx;
    ps = &side.vx;
    ps[0] = sfGcrFixMul(side.vx, v->vx);
    ps[1] = sfGcrFixMul(side.vy, v->vx);
    ps[2] = sfGcrFixMul(side.vz, v->vx);
    up = v->vy;
    pf = &fwd.vx;
    pf[0] = sfGcrFixMul(fwd.vx, v->vz);
    pf[1] = sfGcrFixMul(fwd.vy, v->vz);
    pf[2] = sfGcrFixMul(fwd.vz, v->vz);
    out->vx = 0;
    out->vy = 0;
    out->vz = 0;
    out->vx += side.vx;
    out->vy += side.vy;
    out->vz += side.vz;
    out->vy += up;
    out->vx += fwd.vx;
    out->vy += fwd.vy;
    out->vz += fwd.vz;
}
#endif


/* SF1 unit: claude_main_r1 part 22 of 29 */
/* 0x8001B51C: sub_8001B51C (retail inventory name). Copies the camera target (only its x when camera mode word 760 is zero) and passes it with the record at 0x8011921C to CameraMapMoveToView. Match-main round 2, reconstructed from the US retail executable. */
void sub_8001B51C(void)
{
    typedef struct SfCamVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfCamVec;
    typedef struct SfCamView {
        uint8_t pad000[760];
        int32_t mode;
        uint8_t pad2fc[4];
        SfCamVec target;
    } SfCamView;
    extern uint32_t SfData_8011921C;
    extern void CameraMapMoveToView(SfCamVec *point, void *out);
    SfCamVec point;

    if (((SfCamView *)gCamera)->mode == 0)
        point.x = ((SfCamView *)gCamera)->target.x;
    else
        point = ((SfCamView *)gCamera)->target;
    CameraMapMoveToView(&point, &SfData_8011921C);
}


/* SF1 unit: demo_map_matches part 268 of 270 */
#ifdef SF_PS1_MATCHING
/* 0x8001B584, apply a game camera mode. US retail reconstruction using
 * MrSapps/UnfilteredSyphon 76bbd940 GameCameraApplyMode in gamecam.c
 * with the author's permission. See docs/UPSTREAM.md.
 * FORCED: register_hint keeps the spring apply flags in s2 and s0.
 * duplicate_alias uses a typed control view and the canonical activation
 * field on the same linker symbol. shaping_local retains the initial
 * speed packet and separate mask copies. offset_arithmetic copies the
 * yaw lane at byte four. spelled_arithmetic keeps the original fixed
 * point gain rounding and signed pitch comparison. */
int32_t GameCameraApplyMode(uint32_t mode, uint8_t on, uint8_t cut)
{
    typedef struct {
        int32_t vx, vy, vz, w;
    } Quad;
    typedef struct {
        int32_t vx, vy, vz;
        uint32_t : 32;
    } Triple;
    typedef struct {
        uint8_t prefix[12];
        SfAddress frame;
    } Animation;
    typedef struct {
        uint8_t prefix[8];
        Animation *animation;
    } Actor;
    typedef struct {
        int32_t view;
        SfAddress leadFrame, watchFrame;
        uint32_t scriptType;
        Actor *primary, *target;
        Quad lead, watch;
        uint8_t cut;
        uint8_t pad[3];
    } Mode;
    typedef struct {
        Quad lead, watch, offset, angle;
        int32_t distance, fov;
        Quad yaw, maxVel, maxAccel, gain, angleMin, angleMax;
    } View;
    typedef struct {
        uint32_t index;
        Quad pos;
    } Placement;
    typedef struct {
        Placement *data;
    } Slot;
    typedef struct {
        Actor *primary, *target;
        uint8_t prefix[4];
        SfAddress fixedFrame;
        uint8_t unknown[36];
        struct {
            int32_t matrix[5];
            int32_t t[3];
            SfAddress node;
        } posFrame;
        int32_t mode;
        uint32_t scriptType;
        uint8_t rest[16];
        View *views;
        Mode *modes;
        uint8_t more[14];
        uint8_t cut;
        uint8_t end;
    } Control;
    extern Slot *SfData_80119398[];
    extern const Quad SfByte_800101D0, SfGameCamGainScale, SfGameCamTargetScale;
    extern Control mGameCam __asm__("sf_game_camera_control");
#define SF_MODE_COPY(destination, quad) __builtin_memcpy(&(destination), &(quad), sizeof(SfOffset4))
#define SF_MODE_FRAME(src, dst)                                                                                   \
    do {                                                                                                          \
        if ((src) && (src)->animation)                                                                            \
            (dst) = (src)->animation->frame;                                                                      \
    } while (0)
#define SF_MODE_GAIN(target, factor)                                                                              \
    do {                                                                                                          \
        if ((target) > 0) {                                                                                       \
            int32_t p = (uint32_t)(target) * (uint32_t)(factor);                                                  \
            if (p >= 0)                                                                                           \
                p >>= 12;                                                                                         \
            else                                                                                                  \
                p = -((int32_t)(0u - p) >> 12);                                                                   \
            target = p;                                                                                           \
        }                                                                                                         \
    } while (0)

    extern Mode *SfGameCameraModeTable;
    Mode *info = &SfGameCameraModeTable[mode];
    int32_t *modeSlot = &mGameCam.mode;
    int32_t oldMode = *modeSlot;
    View *view = &mGameCam.views[info->view];
    Quad initialSpeed = SfByte_800101D0, mask = SfByte_800101D0;
    int32_t distance = view->distance;
    Triple angleMaxAccel;
    typedef struct {
        int32_t vx, vy;
        uint32_t : 32;
        uint32_t : 32;
    } Pair;
    typedef struct {
        int32_t vx;
        uint32_t : 32;
        uint32_t : 32;
        uint32_t : 32;
    } Pitch;
    union {
        Quad position;
        Pair intent;
        Pitch pitch;
    } packet;
    union {
        Pitch scalar;
        Quad vector;
    } source;
    union {
        Quad full;
        Triple axes;
    } value;
    union {
        Quad complete;
        Triple active;
    } flags;
    Quad *gainScale;
    register uint8_t applyG __asm__("$18");
    register uint8_t applyM __asm__("$16");
    Triple watch;
    Slot *active;
    (void)on;
    /* Retail copies a second zero vector at sp+16 even though the
     * later speed request takes its values from the view. */
    (void)initialSpeed;
    mGameCam.scriptType = 0;
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;

    /* Yaw and pitch limits. */
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angleMax);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 3);
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angleMin);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 2);

    /* An active placement overrides the lead position. */
    active = SfData_80119398[0];
    if (active != 0) {
        mGameCam.modes[mode].lead = ((Placement *)active->data)->pos;
        if (mGameCam.posFrame.node == 0) {
            mGameCam.posFrame.t[0] = mGameCam.modes[mode].lead.vx;
            mGameCam.posFrame.t[1] = 0u - (uint32_t)mGameCam.modes[mode].lead.vy;
            mGameCam.posFrame.t[2] = mGameCam.modes[mode].lead.vz;
        } else {
            EGSFrameSetPosition((SfFrame *)&mGameCam.posFrame, 0, (SfVector3 *)&mGameCam.modes[mode].lead);
        }
    }

    angleMaxAccel.vx = -1;
    angleMaxAccel.vy = -1;
    angleMaxAccel.vz = -1;
    switch (mode) {
    case 4:
    case 10:
        /* look from the fixed frame at the primary */
        info->leadFrame = mGameCam.fixedFrame;
        SF_MODE_FRAME(mGameCam.primary, info->watchFrame);
        if (mode == 4) {
            angleMaxAccel.vx = 0xB60B;
            angleMaxAccel.vy = 0xB60B;
            angleMaxAccel.vz = -1;
        }
        break;

    case 2:
    case 5:
    case 11:
        /* follow the primary, watch the target */
        SF_MODE_FRAME(mGameCam.primary, info->leadFrame);
        SF_MODE_FRAME(mGameCam.target, info->watchFrame);
        angleMaxAccel.vx = 0xB60B;
        angleMaxAccel.vy = 0xB60B;
        angleMaxAccel.vz = -1;
        break;

    case 6:
    case 7:
    case 8:
    case 9:
        /* Mode 9 sets pitch only. Modes 6-8 also request yaw from the
           current angle. Copy the packet as an object representation.
           An inactive axis is not a scalar input. */
        SF_MODE_FRAME(mGameCam.primary, info->leadFrame);
        info->watchFrame = 0;
        mask.vx = 1;
        mask.vy = 0;
        mask.vz = 0;
        if (mode == 9) {
            packet.pitch.vx = view->angle.vx;
        } else {
            int32_t delta;
            mask.vx = 1;
            mask.vy = 1;
            mask.vz = 0;
            if (gCamera->move_channels[6].word_04 == 0) {
                source.scalar.vx = gCamera->move_channels[6].value_0c.word[0];
            } else
                __builtin_memcpy(&source.vector, &gCamera->move_channels[6].value_0c, sizeof(source.vector));
            delta = (uint32_t)view->angle.vx - (uint32_t)source.scalar.vx;
            if ((delta < 0 ? (int32_t)((uint32_t)source.scalar.vx - (uint32_t)view->angle.vx) : delta) < 114)
                packet.intent.vx = view->angle.vx;
            else
                packet.intent.vx = source.scalar.vx;
            /* Only vector channels consume yaw. On a scalar channel
             * this is a copy of object representation, including the
             * first word of padding, never a signed value read. */
            __builtin_memcpy((uint8_t *)&packet + 4, (uint8_t *)&source + 4, 4);
        }
        __builtin_memcpy(&gCamera->move_scratch.packet_08, &packet, 16);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = 1;
        CameraAccessMoveInfo(gCamera, 1, 6, 1);
        break;

    case 12:
        /* The first primary check and the reload both use the same
           camera control. No call can replace the pointer between
           the check and its use. */
        {
            uint32_t *script = &mGameCam.scriptType;
            *script = mGameCam.modes[mode].scriptType;
        }
        mGameCam.primary = mGameCam.modes[mode].primary;
        mGameCam.target = mGameCam.modes[mode].target;
        packet.position = mGameCam.modes[mode].lead;
        value.full = mGameCam.modes[mode].watch;
        mGameCam.cut = mGameCam.modes[mode].cut;
        switch (mGameCam.modes[mode].scriptType) {
        case 1:
            /* follow the primary, yaw/pitch along the watch direction */
            {
                Actor *prior = mGameCam.primary;
                mGameCam.target = 0;
                if (prior) {
                    Actor *src = (Actor *)sf_game_camera_control.activation_object;
                    if (src->animation)
                        info->leadFrame = src->animation->frame;
                }
            }
            info->watchFrame = 0;
            flags.active.vx = 1;
            flags.active.vy = 1;
            flags.active.vz = 0;
            SF_MODE_COPY(gCamera->move_scratch.packet_08, value.full);
            __builtin_memcpy(&gCamera->move_scratch.components_1c, &flags.active, 16);
            gCamera->move_scratch.enabled_2c = 1;
            CameraAccessMoveInfo(gCamera, 2, 6, 1);
            break;
        case 2:
            /* look from lead at the primary */
            mGameCam.target = 0;
            info->leadFrame = (SfAddress)&mGameCam.posFrame;
            if (mGameCam.primary) {
                Actor *src = (Actor *)sf_game_camera_control.activation_object;
                if (src->animation)
                    info->watchFrame = src->animation->frame;
            }
            EGSFrameSetPosition((SfFrame *)&mGameCam.posFrame, 0, (SfVector3 *)&packet.position);
            view->distance = 0;
            break;
        case 3:
            /* stand at lead, looking along the watch direction */
            mGameCam.primary = 0;
            mGameCam.target = 0;
            info->leadFrame = (SfAddress)&mGameCam.posFrame;
            info->watchFrame = 0;
            EGSFrameSetPosition((SfFrame *)&mGameCam.posFrame, 0, (SfVector3 *)&packet.position);
            flags.active.vx = 1;
            flags.active.vy = 1;
            flags.active.vz = 0;
            SF_MODE_COPY(gCamera->move_scratch.packet_08, value.full);
            __builtin_memcpy(&gCamera->move_scratch.components_1c, &flags.active, 16);
            gCamera->move_scratch.enabled_2c = 1;
            CameraAccessMoveInfo(gCamera, 2, 6, 1);
            view->distance = 0;
            break;
        case 9: {
            Actor *prior = mGameCam.primary;
            mGameCam.target = 0;
            if (prior) {
                Actor *src = (Actor *)sf_game_camera_control.activation_object;
                if (src->animation)
                    info->leadFrame = src->animation->frame;
            }
        }
            info->watchFrame = 0;
            break;
        }
        angleMaxAccel.vx = 46603;
        angleMaxAccel.vy = 46603;
        angleMaxAccel.vz = -1;
        break;

    default:
        /* follow and watch the primary */
        SF_MODE_FRAME(mGameCam.primary, info->leadFrame);
        info->watchFrame = info->leadFrame;
        if (mode == 1 || mode == 3) {
            /* pitch from the view */
            mask.vx = 1;
            mask.vy = 0;
            mask.vz = 0;
            SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angle);
            SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
            gCamera->move_scratch.enabled_2c = 1;
            CameraAccessMoveInfo(gCamera, 1, 6, 1);
            if (mode == 1) {
                angleMaxAccel.vx = 0x38E38;
                angleMaxAccel.vy = 0x38E38;
                angleMaxAccel.vz = -1;
            }
        } else {
            angleMaxAccel.vx = 0xB60B;
            angleMaxAccel.vy = 0x22222;
            angleMaxAccel.vz = -1;
        }
        break;
    }

    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 0;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &angleMaxAccel, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 5);

    mGameCam.mode = mode;
    CameraSetLeadFrame(gCamera, info->leadFrame, (SfOffset4 *)&view->lead);
    CameraSetWatchFrame(gCamera, info->watchFrame, (SfOffset4 *)&view->watch);

    /* Leaving script mode also applies the goals immediately. */
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->offset);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 1, 1);
    if (oldMode == 11) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->offset);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        CameraAccessMoveInfo(gCamera, 1, 1, 0);
    }
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angle);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 7, 1);
    if (oldMode == 11) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->angle);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        CameraAccessMoveInfo(gCamera, 1, 7, 0);
    }
    gCamera->move_scratch.packet_08.word[0] = view->distance;
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 5, 1);
    if (oldMode == 11) {
        gCamera->move_scratch.packet_08.word[0] = view->distance;
        CameraAccessMoveInfo(gCamera, 1, 5, 0);
    }
    if (view->fov >= 0) {
        gCamera->move_scratch.packet_08.word[0] = view->fov;
        gCamera->move_scratch.enabled_2c = 1;
        CameraAccessMoveInfo(gCamera, 1, 8, 1);
    }

    /* The retail view carries the full three-axis speed limit. */

    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    SF_MODE_COPY(gCamera->move_scratch.packet_08, view->yaw);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
    gCamera->move_scratch.enabled_2c = 1;
    CameraAccessMoveInfo(gCamera, 1, 6, 4);

    /* The watch point repeats the first spring coefficient on each axis. */
    mask.vx = 1;
    mask.vy = 1;
    mask.vz = 1;
    source.vector = SfGameCamGainScale;
    if (mode == 7 || mode == 8 || mode == 6) {
        gainScale = 0;
    } else {
        gainScale = &source.vector;
    }
    {
        int32_t gain = view->gain.vx, accel = view->maxAccel.vx, speed = view->maxVel.vx;
        watch.vx = gain;
        watch.vy = accel;
        watch.vz = speed;
    }

    applyG = 1;
    if (&view->gain != 0) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->gain);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyG;
        CameraAccessMoveInfo(gCamera, 1, 0, 6);
        value.full = view->gain;
        if (gainScale != 0) {
            SF_MODE_GAIN(value.full.vx, gainScale->vx);
            SF_MODE_GAIN(value.full.vy, gainScale->vy);
            SF_MODE_GAIN(value.full.vz, gainScale->vz);
        }
        SF_MODE_COPY(gCamera->move_scratch.packet_08, value.full);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyG;
        CameraAccessMoveInfo(gCamera, 1, 3, 6);
        /* Both branches load the mask used by the watch request. */
        flags.complete = SfGameCamTargetScale;
    } else {
        flags.complete = SfGameCamTargetScale;
    }
    value.axes.vx = watch.vx;
    value.axes.vy = watch.vx;
    value.axes.vz = watch.vx;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &value.axes, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, flags.complete);
    gCamera->move_scratch.enabled_2c = applyG;
    CameraAccessMoveInfo(gCamera, 1, 2, 6);

    applyM = 1;
    if (&view->maxAccel != 0) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxAccel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 0, 5);
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxAccel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 3, 5);
        flags.complete = SfGameCamTargetScale;
    } else {
        flags.complete = SfGameCamTargetScale;
    }
    value.axes.vx = watch.vy;
    value.axes.vy = watch.vy;
    value.axes.vz = watch.vy;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &value.axes, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, flags.complete);
    gCamera->move_scratch.enabled_2c = applyM;
    CameraAccessMoveInfo(gCamera, 1, 2, 5);

    if (&view->maxVel != 0) {
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxVel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 0, 4);
        SF_MODE_COPY(gCamera->move_scratch.packet_08, view->maxVel);
        SF_MODE_COPY(gCamera->move_scratch.components_1c, mask);
        gCamera->move_scratch.enabled_2c = applyM;
        CameraAccessMoveInfo(gCamera, 1, 3, 4);
    }
    flags.complete = SfGameCamTargetScale;
    value.axes.vx = watch.vz;
    value.axes.vy = watch.vz;
    value.axes.vz = watch.vz;
    __builtin_memcpy(&gCamera->move_scratch.packet_08, &value.axes, 16);
    SF_MODE_COPY(gCamera->move_scratch.components_1c, flags.complete);
    gCamera->move_scratch.enabled_2c = applyM;
    CameraAccessMoveInfo(gCamera, 1, 2, 4);

    if (cut == 1) {
        GameCameraRequestCut();
    }
    view->distance = distance;
    return 1;
#undef SF_MODE_COPY
#undef SF_MODE_FRAME
#undef SF_MODE_GAIN
}
#endif


/* SF1 unit: camera_calls part 3 of 7 */
int32_t GameCameraRequestModeBit(int32_t mode, uint8_t enabled, uint8_t *unused_option, uint32_t *context)
{
    int32_t highest;
    (void)unused_option;
    if (enabled == 0) {
        if ((sf_game_camera_control.requested_modes_64 & SF_CAMERA_MODE_BIT(mode)) == 0)
            return 0;
        sf_game_camera_control.requested_modes_64 &= ~SF_CAMERA_MODE_BIT(mode);
    } else
        sf_game_camera_control.requested_modes_64 |= SF_CAMERA_MODE_BIT(mode);
    for (highest = SF_CAMERA_MAX_REQUESTED_MODE; highest >= 0; --highest) {
        if ((sf_game_camera_control.requested_modes_64 & (1u << highest)) != 0) {
            if (mode < highest)
                return 0;
            *context = ((uint32_t *)(uintptr_t)sf_game_camera_control.mode_contexts_78)[highest];
            return 1;
        }
    }
    return 0;
}


/* SF1 unit: camera_calls part 1 of 7 */
#include "sf/recovered.h"

int32_t GameCameraRequestJoystickMode(int32_t mode, uint8_t enabled)
{
    int32_t priority = ((int32_t *)(uintptr_t)sf_game_camera_control.joystick_priorities_7c)[mode];
    int32_t highest;
    if (enabled == 0) {
        if ((sf_game_camera_control.joystick_requests_6c & SF_CAMERA_MODE_BIT(priority)) == 0)
            return 0;
        sf_game_camera_control.joystick_requests_6c &= ~SF_CAMERA_MODE_BIT(priority);
    } else
        sf_game_camera_control.joystick_requests_6c |= SF_CAMERA_MODE_BIT(priority);
    for (highest = SF_CAMERA_MAX_REQUESTED_MODE; highest >= 0; --highest) {
        if ((sf_game_camera_control.joystick_requests_6c & (1u << highest)) != 0) {
            GameSysJoystickSetMode(((int32_t *)(uintptr_t)sf_game_camera_control.joystick_modes_80)[highest]);
            sf_game_camera_control.joystick_mode_68 = ((int32_t *)(uintptr_t)sf_game_camera_control.joystick_modes_80)[highest];
            return 1;
        }
    }
    GameSysJoystickSetMode(5);
    sf_game_camera_control.joystick_mode_68 = 5;
    return 1;
}


