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
        __asm__("");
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

/* 0x80027094: sub_80027094 (retail-only weapon arc helper called by sub_80027584, the prototype WeaponThrowGrenade). Ballistic launch velocity from from to to: flat distance by EGSMath_VectorModulus, straight up (sqrt(2 g dy)) when the distance is 0, else the pitch from the XZ-plane angle plus the scaled pitch argument clamped to minAngle..1023; a flat shot solves the speed directly, otherwise tan = sin/cos and t = g d^2 / (2 (dy - d tan)) (split into two forms for large d), vy = sqrt(t tan^2) with the sign of tan and speed = vy / tan; the velocity is the flat direction times speed with vy. Each arm of the distance test writes the whole div/mul/mul/sqrt chain: retail cross-jumps their tails. FORCED (shaping_local x3: aim.t, the arc frame grouping, the unread arc.zero store; the last two flagged by the publisher): the temporary t lives in the address-taken angle struct (aim.t) so every intermediate is stored to the frame as in retail; a plain local t gives 224/316 (local/proto/cand/r16c05.c). Borderline (listed): the duplicated chain in both arms. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_80027094(void *fromPoint, void *toPoint, int32_t pitch, int32_t minAngle, void *velocity)
{
    typedef struct SfGaVec { int32_t vx, vy, vz, pad; } SfGaVec;
    typedef struct SfGaArc { int32_t dist; int32_t dy; int32_t zero; int32_t pad0C; int32_t speed; int32_t vy; int32_t pad18[2]; } SfGaArc;
    typedef struct SfGaAim { int32_t angle; int32_t t; } SfGaAim;
    extern void sfGaModulus_(SfGaVec *v, int32_t *out) __asm__("EGSMath_VectorModulus");
    extern int32_t sfGaSqrt_(int32_t v) __asm__("SquareRoot12");
    extern void sfGaAngle_(SfGaVec *v, int32_t *out) __asm__("EGSGeometryINT_VectorGetAngleFromXZPlane");
    extern int32_t sfGaSin_(int32_t a) __asm__("sf_rsin");
    extern int32_t sfGaCos_(int32_t a) __asm__("sub_800EA474");
    extern int32_t sfGaDiv_(int32_t a, int32_t b) __asm__("EGSMathFIXDiv");
    extern int32_t sfGaMul_(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    extern void sfGaNormal_(SfGaVec *in, SfGaVec *out) __asm__("GTEMath_VectorNormal");
#define from ((SfGaVec *)fromPoint)
#define to ((SfGaVec *)toPoint)
#define vel ((SfGaVec *)velocity)
#define GRAVITY -0x2916
#define FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
    SfGaVec delta;
    /* FORCED: shaping_local (publisher r11) - arc groups dist/dy/zero/speed/vy (with pad words) into one frame object
       whose address escapes through &arc.dist, which fixes retail's frame offsets. */
    SfGaArc arc;
    SfGaVec dir;
    SfGaVec flat;
    /* FORCED: shaping_local - the arc temporary t is grouped with the address-taken angle (aim) so it lives in the
       frame (sp+100) and every intermediate is stored there as in retail; a plain local t gives 224/316 (r16c05). */
    SfGaAim aim;
    int32_t tanv;
    int32_t den;

    delta.vx = to->vx - from->vx;
    delta.vy = to->vy - from->vy;
    delta.vz = to->vz - from->vz;
    flat = delta;
    flat.vy = 0;
    sfGaModulus_(&flat, &arc.dist);
    arc.dy = delta.vy;
    /* FORCED: shaping_local (publisher r11) - arc.zero is never read; the store only exists because arc escapes, and it
       reproduces retail's store of 0 to the frame (without it 1260/1264). */
    arc.zero = 0;
    if (arc.dist == 0) {
        arc.speed = 0;
        if (arc.dy > 0) {
            arc.vy = sfGaSqrt_(arc.dy * -GRAVITY * 2);
        } else {
            arc.vy = 0;
        }
    } else {
        sfGaAngle_(&delta, &aim.angle);
        aim.angle = -aim.angle;
        if (aim.angle > 0) {
            pitch = MAX(FIX(pitch * (1024 - aim.angle)), 0);
        } else {
            pitch = MAX(FIX(pitch << 10), 0);
        }
        aim.angle += MAX(pitch, 0);
        aim.angle = minAngle < aim.angle ? aim.angle : minAngle;
        aim.angle = MAX(MIN(aim.angle, 1023), -1023);
        if (aim.angle == 0) {
            arc.vy = 0;
            if (arc.dist * arc.dist <= 0x31D8C) {
                arc.speed = sfGaSqrt_((arc.dist * GRAVITY) * arc.dist / (arc.dy * 2));
            } else {
                arc.speed = sfGaSqrt_(arc.dist * GRAVITY / (arc.dy * 2) * arc.dist);
            }
        } else {
            tanv = sfGaDiv_(sfGaSin_(aim.angle), sfGaCos_(aim.angle));
            den = ((arc.dy << 12) - arc.dist * tanv) * 2;
            if (den >= 0) {
                den = -1;
            }
            if (arc.dist * arc.dist <= 0x31D8C) {
                aim.t = (arc.dist * GRAVITY) * arc.dist;
                aim.t = sfGaDiv_(aim.t, den);
                aim.t = sfGaMul_(aim.t, tanv);
                aim.t = sfGaMul_(aim.t, tanv);
                arc.vy = sfGaSqrt_(aim.t);
            } else {
                aim.t = arc.dist * GRAVITY;
                aim.t = sfGaDiv_(aim.t, den);
                aim.t *= arc.dist;
                aim.t = sfGaMul_(aim.t, tanv);
                aim.t = sfGaMul_(aim.t, tanv);
                arc.vy = sfGaSqrt_(aim.t);
            }
            if (tanv < 0) {
                arc.vy = -arc.vy;
            }
            arc.speed = sfGaDiv_(arc.vy, tanv);
        }
    }
    dir = delta;
    dir.vy = 0;
    sfGaNormal_(&dir, &dir);
    vel->vx = sfGaMul_(dir.vx, arc.speed);
    vel->vy = sfGaMul_(dir.vy, arc.speed);
    vel->vz = sfGaMul_(dir.vz, arc.speed);
    vel->vy = arc.vy;
#undef from
#undef to
#undef vel
#undef GRAVITY
#undef FIX
#undef MAX
#undef MIN
}
#endif

/* 0x800382B0: sub_800382B0 (prototype joystick.c func_800389E0, joystick facing control for the CAS joystick gobj). Builds the camera forward and right vectors from the camera yaw, cancels actions 5/7 while any stick is deflected, then picks the turn direction: clear, keep, face forward, follow the velocity, or strafe left/right per the side mode, with the strafe turn type 8/9 set from the strafe stick in the first-person camera; aim state 3 forces action 7 and forward facing, aim state >= 2 halves the default camera distance. FORCED (3 constructs): register_hint x2 (joy in $19, move in $20; natural best 482/513 local/proto/cand/r16d03.c) and shaping_local (the JoyGobjIsStill split into SfJpTurnIsStill/SfJpCasIsStill with an int8_t flag, include/sf/main_a_inline.h; the prototype single uint8_t helper gives 472/513 r13b05). PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_800382B0(void *joystick)
{
    typedef struct SfJpStick { SfJpVec dir; SfJpVec unit; uint8_t pad20[28]; } SfJpStick;
    typedef struct SfJpJoy { uint8_t pad000[100]; SfJpStick sticks[3]; uint8_t pad118[68]; uint32_t aimState; uint8_t pad160[4]; int32_t sideMode; int32_t camMode; } SfJpJoy;
    typedef struct SfJpCamera { uint8_t pad000[0x94C]; int32_t angleFull; uint8_t pad950[0x34]; SfJpVec angle; uint8_t pad994[0x388]; SfJpVec move; uint8_t padD2C[0x14]; uint8_t moveCommit; } SfJpCamera;
    typedef struct SfJpInfo { uint8_t pad00[0x34]; SfJpGobj *runtime; uint8_t pad38[20]; } SfJpInfo;
    extern SfJpInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t gCASJoystickGobjID;
    extern SfJpCamera *sfCamera_ __asm__("gCamera");
    extern uint8_t sfCheckMode_(int32_t mode) __asm__("GameCameraCheckMode");
    extern uint8_t sfCheckJoyMode_(int32_t mode) __asm__("GameCameraCheckJoystickMode");
    extern SfJpGobj *sfPrimary_(void) __asm__("GameCameraGetPrimaryGobj");
    extern void sfDefaultDistance_(int32_t *dist) __asm__("sub_8002062C");
    extern void sfMoveInfo_(SfJpCamera *camera, int32_t op, int32_t index, int32_t arg) __asm__("CameraAccessMoveInfo");
    /* FORCED: register_hint x2 - joy in $19 and move in $20 as retail; without them gcc swaps joy/strafe/move/action
       (natural best 482/513 r16d03, 472/513 with uint8_t still r13b05). */
    register SfJpJoy *joy __asm__("$19") = joystick;
    register SfJpStick *move __asm__("$20") = &joy->sticks[0]; /* FORCED: register_hint */
    SfJpStick *strafe = &joy->sticks[1];
    SfJpGobj *gobj = sfInfo_[gCASJoystickGobjID].runtime;
    SfJpStick *look = &joy->sticks[2];
    SfJpTurn *cm;
    uint8_t fpsCam;
    int32_t action;
    SfJpVec angle;
    SfJpVec fwd;
    SfJpVec right;

    if (gobj == NULL || gobj->move == NULL || gobj->move->turn == NULL) {
        return;
    }
    cm = gobj->move->turn;
    fpsCam = sfCheckMode_(0);
    action = GameCameraGetAction();
    if (sfCamera_->angleFull == 0) {
        angle.vx = sfCamera_->angle.vx;
    } else {
        angle = sfCamera_->angle;
    }
    angle.vx = 0;
    angle.vz = 0;
    SfJpAngleToForward(&angle, &fwd);
    right.vx = fwd.vz;
    right.vy = 0;
    right.vz = -fwd.vx;
    if ((action == 7 || action == 5) &&
        (move->unit.vx != 0 || move->unit.vy != 0 || move->unit.vz != 0 ||
         strafe->unit.vx != 0 || strafe->unit.vy != 0 || strafe->unit.vz != 0 ||
         look->unit.vx != 0 || look->unit.vy != 0 || look->unit.vz != 0)) {
        action = 0;
    }
    if (gobj->cas->active != 4 && !(gobj->cas->flags & 0x1000) &&
        !(gobj != NULL && gobj->move != NULL && gobj->move->coll != NULL && gobj->move->coll->mode == 1)) {
        if (action == 5) {
            goto clear;
        }
        if (action == 7) {
            goto done;
        }
        if (!(gobj->cas->active == 1 || gobj->cas->active == 2 || gobj->cas->active == 9)) {
            goto inactive;
        }
        if (fpsCam && cm->type == 5 && (gobj->cas->flags & 2) && gobj->cas->active != 9 &&
            !(gobj->cas->flags & 0x400) && strafe->dir.vx != 0) {
            cm->type = strafe->dir.vx > 0 ? 9 : 8;
        }
        if (joy->aimState >= 2 && sfCheckMode_(2)) {
            cm->dir.vx = -cm->vel.vx;
            cm->dir.vy = -cm->vel.vy;
            cm->dir.vz = -cm->vel.vz;
            goto done;
        }
        if ((sfCheckMode_(6) || sfCheckMode_(7) || sfCheckMode_(8) || sfCheckMode_(9)) && SfJpGobjIsStill(gobj) &&
            !(move->dir.vx != 0 || move->dir.vy != 0 || move->dir.vz != 0)) {
            goto faceFwd;
        }
        if (sfCheckJoyMode_(1) || sfPrimary_() != sfInfo_[gCASJoystickGobjID].runtime) {
            if (cm->vel.vx != 0 || cm->vel.vy != 0 || cm->vel.vz != 0) {
                goto followVel;
            }
            goto done;
        }
        if (!fpsCam || joy->camMode == 3) {
            goto clear;
        }
        if (joy->sideMode != 0) {
            if (gobj->cas->active == 9 || (gobj->cas->flags & 0x400)) {
                if (joy->sideMode == 2) {
                    cm->dir.vx = -right.vx;
                    cm->dir.vy = -right.vy;
                    cm->dir.vz = -right.vz;
                    goto done;
                }
                if (joy->sideMode == 3) {
                    cm->dir = right;
                    goto done;
                }
            } else if (SfJpTurnIsStill(gobj)) {
                goto faceFwd;
            }
        followVel:
            cm->dir = cm->vel;
            goto done;
        }
        if ((SfJpGobjIsStill(gobj) && gobj->cas->active != 9 && !(gobj->cas->flags & 0x400)) ||
            look->dir.vx != 0 || look->dir.vy != 0 || look->dir.vz != 0) {
            goto faceFwd;
        }
        goto done;
    inactive:
        if (fpsCam) {
        faceFwd:
            cm->dir = fwd;
            goto done;
        }
    clear:
        cm->dir.vx = 0;
        cm->dir.vy = 0;
        cm->dir.vz = 0;
    }
done:
    if (joy->aimState == 3) {
        action = 7;
        cm->dir = fwd;
    }
    if (joy->aimState >= 2 && (fpsCam || sfCheckMode_(2))) {
        int32_t dist;

        sfDefaultDistance_(&dist);
        dist = dist >= 0 ? dist >> 1 : -(-dist >> 1);
        sfCamera_->move.vx = dist;
        sfCamera_->moveCommit = 0;
        sfMoveInfo_(sfCamera_, 1, 5, 1);
    }
    GameCameraSetAction(action);
}
#endif
