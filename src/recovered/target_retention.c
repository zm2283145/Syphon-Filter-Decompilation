#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x80031F2C: validates a target and checks the player's view cone. */
uint8_t sub_80031F2C(void *object, int32_t id, int32_t narrow)
{
    typedef struct TargetCameraMatrix {
        int16_t m[3][3];
    } TargetCameraMatrix;
    typedef struct TargetRuntimeFrame {
        int32_t present;
        uint8_t pad04[8];
        TargetCameraMatrix *matrix;
        uint8_t pad10[8];
        uint8_t *detail;
    } TargetRuntimeFrame;
    typedef struct TargetCas {
        uint32_t flags;
    } TargetCas;
    typedef struct TargetState {
        int16_t id;
        int16_t pad02;
        uint32_t flags;
    } TargetState;
    typedef struct TargetHealth {
        uint8_t pad00[8];
        int16_t value;
    } TargetHealth;
    typedef struct TargetRuntime {
        int16_t unknown;
        int16_t id;
        uint32_t pad04;
        TargetRuntimeFrame *frame;
        SfOffset4 *position;
        TargetCas *cas;
        TargetState *state;
        TargetHealth *health;
        uint8_t pad1c[7];
        uint8_t flags;
    } TargetRuntime;
    typedef struct TargetInfo {
        uint8_t pad00[52];
        TargetRuntime *runtime;
        uint8_t pad38[20];
    } TargetInfo;
    extern TargetInfo *objects __asm__("gameObjectsInfo");
    extern TargetCameraMatrix ***camera __asm__("gCamera");
    extern int32_t gPlayerOffset;
    extern uint8_t SfByte_80116B7C;
    extern int32_t checkTargetCone(int32_t, SfOffset4 *, SfOffset4 *,
                                   int32_t, int32_t, SfOffset4 *) __asm__("TargetViewConeCheck");
    TargetRuntime *target = objects[id].runtime;
    int32_t result = 0;
    uint8_t mode = narrow;
    SfOffset4 aimPoint, selfPoint;
    union {
        SfOffset4 point;
        SfVector3 orientation;
    } forward;
    SfOffset4 basis;
    SfTransformMatrix rotation;
    uint32_t heading;
#define self ((TargetRuntime *)object)

    if (target->state->flags & 1) {
        if (target->flags & 2) {
            return 0;
        }
        selfPoint = *self->position;
        aimPoint = *target->position;
        if (!target->frame->present) {
            return 0;
        }
    } else {
        return 0;
    }
    if (self->id == gPlayerOffset) {
        rotation.m[0][0] = (**camera)->m[0][0];
        rotation.m[0][1] = -(**camera)->m[0][1];
        rotation.m[0][2] = (**camera)->m[0][2];
        rotation.m[1][0] = -(**camera)->m[1][0];
        rotation.m[1][1] = (**camera)->m[1][1];
        rotation.m[1][2] = -(**camera)->m[1][2];
        rotation.m[2][0] = (**camera)->m[2][0];
        rotation.m[2][1] = -(**camera)->m[2][1];
        rotation.m[2][2] = (**camera)->m[2][2];
        basis.word[0] = rotation.m[0][0];
        basis.word[1] = rotation.m[1][0];
        basis.word[2] = rotation.m[2][0];
        forward.point.word[0] = -basis.word[2];
        forward.point.word[1] = 0;
        forward.point.word[2] = basis.word[0];
    } else if (self->cas->flags & 0x100000) {
        uint32_t z;

        forward.point.word[0] = self->frame->matrix->m[0][2];
        forward.point.word[1] = self->frame->matrix->m[1][2];
        z = self->frame->matrix->m[2][2];
        forward.point.word[1] = -forward.point.word[1];
        forward.point.word[2] = z;
    } else {
        EGSFrameGetOrientation(*(SfAddress *)(self->frame->detail + 56), 0,
                               &forward.orientation);
        forward.point.word[0] = -forward.point.word[0];
        forward.point.word[1] = -forward.point.word[1];
        forward.point.word[2] = -forward.point.word[2];
    }
    forward.point.word[1] = 0;
    EGSGeometry_VectorGetXZAngleFromZAxis(&forward.point, &heading);
    if (self->id == gPlayerOffset) {
        int32_t fov;

        if (target->health->value <= 0) {
            if (!SfByte_80116B7C) {
                result = 0;
                target->state->flags &= ~1;
                goto done;
            }
        } else if (!SfByte_80116B7C && !(target->state->flags & 0x10)) {
            result = 0;
            goto done;
        }
        fov = SfByte_80116B7C ? 2048 : 625;
        if (mode == 0) {
            fov = 4096;
        }
        result = checkTargetCone(gPlayerOffset, &selfPoint, &forward.point,
                                 32000, fov, &aimPoint);
        if (SfByte_80116B7C && (uint8_t)result == 0) {
            result = 3;
        }
    }
done:
#undef self
    return result;
}
#endif
