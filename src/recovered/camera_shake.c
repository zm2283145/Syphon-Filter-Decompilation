#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US 0x8001F1B8. Adapted from MrSapps/UnfilteredSyphon 8950f27, gamecam.c
 * func_8001EF10 (with permission), and the team's game_batch12.c. The distance
 * block uses the C magnitude idiom from sub_80088EFC, not prototype assembly.
 * FORCED: shaping_local (vector slots and snapshots), volatile Y loads,
 * asm_barrier (keep eyeX live), spelled_arithmetic (vibration scale). */
void sub_8001F1B8(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfShakeVec;
    typedef struct {
        int16_t m[3][3];
        struct { int32_t vx, vy, vz; } pos;
        SfAddress node;
    } SfShakeFrame;
    typedef struct { SfShakeFrame **display; } SfShakeCamera;
    typedef struct {
        uint8_t active;
        int32_t magnitude, duration;
        SfShakeVec axis;
        SfShakeFrame *frame;
    } SfShakePulse;
    typedef struct SfShakeNode {
        SfShakePulse *data;
        struct SfShakeNode *prev, *next;
    } SfShakeNode;
    typedef struct {
        uint8_t prefix[164];
        uint32_t head;
        uint8_t slots[5][68];
        int8_t signs[3];
    } SfShakeControl;
    extern SfShakeControl control __asm__("sf_game_camera_control");
    extern const SfShakeVec shakeZero __asm__("SfByte_800101D0");
    extern SfShakeCamera *camera __asm__("gCamera");
    extern int32_t rand(void);
    union { SfShakeVec v; SfVector3 position; } eye;
    union { SfShakeVec v; int32_t words[4]; } offset;
    SfShakeVec right, side, alongRight, alongSide, amp, base, total;
    SfShakeNode *node, *next;
    SfShakePulse *shake;
    int32_t len;
    uint8_t any;
    int32_t v, r;

#define SHAKE_FADE(dist) ((int32_t)((uint32_t)(dist) + 0x100u) <= 0x1000 ? (int32_t)(0xF00u - (uint32_t)(dist)) : 0)
#define SHAKE_HALF(x) ((x) >= 0 ? (x) >> 1 : -((int32_t)(0u - (uint32_t)(x)) >> 1))
#define SHAKE_SIGN(out, x) { \
        int32_t product = (x); \
        int32_t sign; \
        if (product > 0) { \
            sign = 1; \
        } else { \
            sign = product >> 31; \
        } \
        out = sign; \
    }
    offset.v = shakeZero;
    eye.v.vx = (*camera->display)->pos.vx;
    eye.v.vy = (*camera->display)->pos.vy;
    eye.v.vz = (*camera->display)->pos.vz;
    eye.v.vy = (int32_t)(0u - (uint32_t)eye.v.vy);
    any = 0;
    node = (SfShakeNode *)(uintptr_t)control.head;
    if (node != NULL) {
        any = 1;
        do {
            shake = node->data;
            next = node->next;
            if (shake->magnitude == 0) {
                shake->axis.vx = EGSMathFIXMul(shake->axis.vx, 0xD99);
                shake->axis.vy = EGSMathFIXMul(shake->axis.vy, 0xD99);
                shake->axis.vz = EGSMathFIXMul(shake->axis.vz, 0xD99);
            }
            {
                struct { int16_t m[3][3]; int32_t t[3]; } m;
                m.m[0][0] = (*camera->display)->m[0][0];
                m.m[0][1] = -(*camera->display)->m[0][1];
                m.m[0][2] = (*camera->display)->m[0][2];
                m.m[1][0] = -(*camera->display)->m[1][0];
                m.m[1][1] = (*camera->display)->m[1][1];
                m.m[1][2] = -(*camera->display)->m[1][2];
                m.m[2][0] = (*camera->display)->m[2][0];
                m.m[2][1] = -(*camera->display)->m[2][1];
                m.m[2][2] = (*camera->display)->m[2][2];
                right.vx = m.m[0][0];
                right.vy = m.m[1][0];
                right.vz = m.m[2][0];
                side.vx = -m.m[2][0];
                side.vy = 0;
                side.vz = m.m[0][0];
            }
            amp.vx = (int32_t)((uint32_t)control.signs[0] * shake->axis.vx * (rand() % 4096)) / 4096;
            amp.vy = (int32_t)((uint32_t)control.signs[1] * shake->axis.vy);
            amp.vz = (int32_t)((uint32_t)control.signs[2] * shake->axis.vz * (rand() % 4096)) / 4096;
            __builtin_memcpy(&base, &amp, sizeof(base));
            if (shake->frame != NULL) {
                SfShakeVec src, unused, d, a;
                int32_t t, dist;
                int32_t dx, dy, dz, ax, ay, az, sy, sz;
                int32_t eyeX, eyeY, eyeZ;
                SfShakeFrame *frame;

                src.vx = shake->frame->pos.vx;
                eyeX = eye.v.vx;
                eyeZ = eye.v.vz;
                frame = shake->frame;
                dx = (int32_t)((uint32_t)src.vx - eyeX);
                sy = ((volatile SfShakeFrame *)frame)->pos.vy;
                __asm__ volatile("" : "=r"(eyeX) : "0"(eyeX));
                eyeY = ((volatile SfShakeVec *)&eye.v)->vy;
                ax = (int32_t)(dx < 0 ? -(long long)dx : (long long)dx);
                a.vx = ax;
                src.vy = sy;
                sy = (int32_t)(0u - (uint32_t)sy);
                dy = (int32_t)((uint32_t)sy - eyeY);
                sz = shake->frame->pos.vz;
                ay = (int32_t)(dy < 0 ? -(long long)dy : (long long)dy);
                a.vy = ay;
                src.vy = sy;
                d.vx = dx;
                d.vy = dy;
                src.vz = sz;
                dz = (int32_t)((uint32_t)sz - eyeZ);
                az = (int32_t)(dz < 0 ? -(long long)dz : (long long)dz);
                d.vz = dz;
                a.vz = az;
                if (a.vx < a.vy) {
                    t = a.vx;
                    a.vx = a.vy;
                    a.vy = t;
                }
                if (a.vx < a.vz) {
                    t = a.vx;
                    a.vx = a.vz;
                    a.vz = t;
                }
                dist = (int32_t)((uint32_t)a.vx + ((int32_t)((uint32_t)a.vy + a.vz) >> 2));
                amp.vx = EGSMathFIXMul(amp.vx, SHAKE_FADE(dist));
                amp.vy = EGSMathFIXMul(amp.vy, SHAKE_FADE(dist));
                amp.vz = EGSMathFIXMul(amp.vz, SHAKE_FADE(dist));
            }
            alongRight.vx = EGSMathFIXMul(right.vx, amp.vx);
            alongRight.vy = EGSMathFIXMul(right.vy, amp.vx);
            alongRight.vz = EGSMathFIXMul(right.vz, amp.vx);
            alongRight.vx = SHAKE_HALF(alongRight.vx);
            alongRight.vy = SHAKE_HALF(alongRight.vy);
            alongRight.vz = SHAKE_HALF(alongRight.vz);
            if (alongRight.vx == 0 && base.vx > 0) {
                SHAKE_SIGN(alongRight.vx, (int32_t)((uint32_t)right.vx * base.vx));
            }
            if (alongRight.vz == 0 && base.vx < 0) {
                SHAKE_SIGN(alongRight.vz, (int32_t)((uint32_t)right.vz * base.vx));
            }
            alongSide.vx = EGSMathFIXMul(side.vx, amp.vz);
            alongSide.vy = EGSMathFIXMul(side.vy, amp.vz);
            alongSide.vz = EGSMathFIXMul(side.vz, amp.vz);
            alongSide.vx = SHAKE_HALF(alongSide.vx);
            alongSide.vy = SHAKE_HALF(alongSide.vy);
            alongSide.vz = SHAKE_HALF(alongSide.vz);
            if (alongSide.vx == 0 && base.vz < 0) {
                SHAKE_SIGN(alongSide.vx, (int32_t)((uint32_t)right.vx * base.vz));
            }
            if (alongSide.vz == 0 && base.vz > 0) {
                SHAKE_SIGN(alongSide.vz, (int32_t)((uint32_t)right.vz * base.vz));
            }
            total.vx = (int32_t)((uint32_t)alongRight.vx + alongSide.vx);
            total.vy = (int32_t)((uint32_t)alongRight.vy + alongSide.vy);
            total.vz = (int32_t)((uint32_t)alongRight.vz + alongSide.vz);
            total.vy = SHAKE_HALF(amp.vy);
            if (total.vy == 0 && base.vy > 0)
                total.vy = 1;
            offset.v.vx = (int32_t)((uint32_t)offset.v.vx + total.vx);
            offset.v.vy = (int32_t)((uint32_t)offset.v.vy + total.vy);
            offset.v.vz = (int32_t)((uint32_t)offset.v.vz + total.vz);
            if (shake->magnitude > 0)
                shake->magnitude--;
            if (shake->magnitude == 0 && shake->axis.vx == 0 && shake->axis.vy == 0 &&
                shake->axis.vz == 0) {
                shake->active = 0;
                sf_stream_list_remove(&control.head, (uint32_t)(uintptr_t)node);
            }
            node = next;
        } while (node != NULL);
    }
    eye.v.vx = (int32_t)((uint32_t)eye.v.vx + offset.v.vx);
    eye.v.vy = (int32_t)((uint32_t)eye.v.vy + offset.v.vy);
    eye.v.vz = (int32_t)((uint32_t)eye.v.vz + offset.v.vz);
    if ((*camera->display)->node == 0) {
        (*camera->display)->pos.vx = eye.v.vx;
        (*camera->display)->pos.vy = (int32_t)(0u - (uint32_t)eye.v.vy);
        (*camera->display)->pos.vz = eye.v.vz;
    } else {
        EGSFrameSetPosition((SfFrame *)*camera->display, 0, &eye.position);
    }
    if (any) {
        offset.v.vx = ((uint32_t)offset.v.vx << 11) + ((uint32_t)offset.v.vx << 9) + ((uint32_t)offset.v.vx << 8);
        offset.v.vy = ((uint32_t)offset.v.vy << 11) + ((uint32_t)offset.v.vy << 9) + ((uint32_t)offset.v.vy << 8);
        offset.v.vz = ((uint32_t)offset.v.vz << 11) + ((uint32_t)offset.v.vz << 9) + ((uint32_t)offset.v.vz << 8);
        EGSMathINT_VectorModulus(offset.words, &len);
        r = (int32_t)sf_math_square_root0_provider((uint32_t)len);
        len = r;
        {
            uint8_t inRange = r < 0x100;
            if (!inRange || r >= 0x39) {
                v = inRange ? r : 0xFF;
            } else {
                v = 0x38;
            }
        }
        len = v;
        EGSDeviceControllerVibrate(1, (uint8_t)v, 2);
    }
    control.signs[0] = -control.signs[0];
    control.signs[1] = -control.signs[1];
    control.signs[2] = -control.signs[2];
#undef SHAKE_SIGN
#undef SHAKE_HALF
#undef SHAKE_FADE
}
#endif
