/* match-main round 16: FORCED rows (one routine per commit). Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x80020258: sub_80020258 (prototype gamecam.c func_80021BA4, camera collision clamp). Reads the camera position target, and when collision is on and the mode allows it, takes the frame info, offsets the eye by 64 while the primary's CAS action is 8, casts from the eye along the angle's forward vector (sub_800959EC) and records the hit in unk085; then stores the clamped position and a unit scale and commits move info 3. FORCED (1 construct, asm_barrier): an empty asm after the cur copy keeps retail's sfGc_.primary load below the copy stores (natural 50/175, local/proto/cand/r15f01.c). PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t sub_80020258(void)
{
    typedef struct SfGcParam { int32_t mode; uint8_t pad04[52]; SfJtVec target; } SfGcParam;
    typedef struct SfGcCamera {
        uint8_t pad000[0x1B4];
        SfGcParam pos;
        uint8_t pad1FC[0x94C - 0x1FC];
        SfGcParam angle;
        uint8_t pad994[0xD1C - 0x994];
        SfJtVec unkD1C;
        uint8_t padD2C[4];
        SfJtVec unkD30;
        uint8_t unkD40;
    } SfGcCamera;
    typedef struct SfGcState {
        SfJtGobj *primary;
        uint8_t pad004[0x54];
        int32_t mode;
        int32_t unk05C;
        uint8_t pad060[0x24];
        uint8_t collision;
        uint8_t unk085;
    } SfGcState;
    extern SfGcCamera *sfCamera_ __asm__("gCamera");
    extern SfGcState sfGc_ __asm__("sf_game_camera_control");
    extern void sfFrameInfo_(SfGcCamera *camera, int32_t frame, int32_t which, int32_t arg) __asm__("CameraAccessFrameInfo");
    extern void sfMoveInfo_(SfGcCamera *camera, int32_t op, int32_t index, int32_t arg) __asm__("CameraAccessMoveInfo");
    extern uint8_t sfCollide_(SfJtVec *from, SfJtVec *delta, SfJtVec *dir, SfJtVec *pos) __asm__("sub_800959EC");
    SfJtVec cur;
    SfJtVec pos;
    SfJtVec d;
    SfJtVec dir;
    SfJtVec angle;

    if (sfCamera_->pos.mode == 0) {
        pos.vx = sfCamera_->pos.target.vx;
    } else {
        pos = sfCamera_->pos.target;
    }
    sfGc_.unk085 = 0;
    if (sfGc_.collision && sfGc_.mode != 4 && sfGc_.mode != 11 && sfGc_.unk05C != 3) {
        int32_t which;
        int32_t frame;

        if (sfGc_.mode == 4 || sfGc_.mode == 10 || sfGc_.unk05C == 2) {
            frame = 0;
            which = 2;
        } else {
            frame = 0;
            which = 1;
        }
        sfFrameInfo_(sfCamera_, frame, which, 1);
        cur = sfCamera_->unkD1C;
        /* FORCED: asm_barrier - empty asm after the copy keeps the sfGc_.primary load below the cur stores (retail order);
           without it gcc hoists the load into the gCamera load delay slot (50/175, r15f01). */
        __asm__ volatile("");
        if (sfGc_.primary->cas->active == 8) {
            cur.vy += 64;
        }
        d.vx = pos.vx - cur.vx;
        d.vy = pos.vy - cur.vy;
        d.vz = pos.vz - cur.vz;
        if (sfCamera_->angle.mode == 0) {
            angle.vx = sfCamera_->angle.target.vx;
        } else {
            angle = sfCamera_->angle.target;
        }
        SfJoyAngleToForward(&angle, &dir);
        if (sfCollide_(&cur, &d, &dir, &pos)) {
            sfGc_.unk085 = 1;
        }
    }
    {
        SfJtVec scale;

        scale.vx = 1;
        scale.vy = 1;
        scale.vz = 1;
        sfCamera_->unkD1C = pos;
        sfCamera_->unkD30 = scale;
    }
    sfCamera_->unkD40 = 0;
    sfMoveInfo_(sfCamera_, 1, 3, 1);
    return 1;
}
#endif
