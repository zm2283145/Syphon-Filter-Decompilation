/* match-main round 17: FORCED rows (one routine per commit). Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x8007A49C: sub_8007A49C (retail successor of the reconstruction's animate.c func_80079950, simple-mode aim tracking). Turns the spine, head and arms of a character towards slot->aimPoint, smoothing the angles kept in gobj->runtime->aim (per-limb ticks, previous root/spine angles in extra[]), with recoil and hit reactions (hit dots negated in action 8), one-handed upper arm/forearm/hand and two-handed hand/wrist chains. FORCED (27 constructs): asm_barrier x1 (after crouched = 0), block_barrier x5 (four empty/temp-only nesting levels and a (void)0 statement end), shaping_local x20 (15 AnimUse address-takes, 1 AnimSetS32 pointer store, 4 unused padding vectors), spelled_arithmetic x1 (the zero recoil kick pair); all reproduce gcc 2.7.2 temp-slot layout or scheduling (natural best 2570/3790 aligned words, local/proto/cand/r17n01.c). Types and helpers in include/sf/main_a_inline.h. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_8007A49C(AnimSlot *slot) {
    AnimVec targetAng;
    AnimVec step;
    AnimVec rest;
    AnimMatrix rootM;
    AnimMatrix baseM;
    AnimMatrix boneM;
    AnimMatrix armM;
    AnimVec bonePos;
    AnimVec toTarget;
    AnimVec rootAng;
    AnimVec spineAng;
    AnimVec armAng;
    AnimVec spineOfs;
    AnimVec local;
    AnimMatrix rotM;
    AnimMatrix m;
    AnimMatrix restM;
    AnimVec spineAim;
    int32_t aimType;
    uint8_t twoHanded;
    uint8_t aiming;
    uint8_t recoil;
    uint8_t hit;
    AnimFrame *headBone;
    AnimFrame *foreArm;
    AnimFrame *hand;
    uint8_t turnBody;
    uint8_t crouched;
    AnimGobj *gobj;
    AnimVec *target;
    AnimAimState *aim;
    AnimMatrix *root;
    AnimFrame *base;
    AnimFrame *spine;
    AnimFrame *upperArm;
    AnimCharState *state;

    crouched = 0;
    __asm__("");  /* FORCED: asm_barrier - keeps the crouched = 0 store ahead of the first load */
    aiming = slot->aimRequest != 0;
    gobj = slot->gobj;
    aimType = slot->aimType;
    twoHanded = slot->aimTwoHanded;
    state = gobj->state;
    target = &slot->aimPoint;
    recoil = slot->recoil;
    hit = slot->hit;
    if (state->action == 1) {
        crouched = (state->flags >> 3) & 1;
    }
    spineAim = SfAnimZeroVec;
    if (gobj == NULL || gobj->runtime == NULL || gobj->runtime->aim == NULL) {
        return;
    }
    aim = gobj->runtime->aim;

    sfAn_EGSFrameUpdateHierarchy(gobj->anim->frame);
    root = gobj->anim->frame;
    base = gobj->anim->bones[14];
    spine = gobj->anim->bones[13];
    headBone = gobj->anim->bones[0];
    upperArm = gobj->anim->bones[11];
    foreArm = gobj->anim->bones[9];
    hand = gobj->anim->bones[8];
    GET_MATRIX_YUP(root, &rootM);
    AnimMatrixFacing(&rootM, &rootAng);
    rest.vx = -gobj->anim->restRot[13][0];
    rest.vy = gobj->anim->restRot[13][1];
    rest.vz = -gobj->anim->restRot[13][2];
    AnimRotMatrix(&rest, &restM);

    /* restart the smoothing of anything not updated last frame */
    if (sfAn_gSystemTick != aim->tick[0] + 1) {
        aim->ang[AIM_SPINE] = rootAng;
    }
    if (sfAn_gSystemTick != aim->tick[1] + 1) {
        aim->ang[AIM_HEAD] = rootAng;
    }
    if (sfAn_gSystemTick != aim->tick[2] + 1) {
        aim->ang[AIM_UPPER_ARM] = rootAng;
        aim->ang[AIM_FOREARM] = rootAng;
    }

    /* always 0 as written; the original tests it in several places */
    turnBody = 0;
    if (twoHanded && aimType != 2) {
        turnBody = aimType == 2;
    }

    GET_MATRIX_YUP(&base->local, &baseM);
    sfAn_MulMatrix0(&baseM, &restM, &boneM);
    AnimMatrixFlipXZ(&baseM);
    AnimMatrixFlipXZ(&boneM);

    /* spine */
    {
        AnimVec cur;
        AnimVec want;
        AnimVec ang;

        AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
        aim->tick[0] = sfAn_gSystemTick;
        AnimMatrixAngles(&boneM, &spineAng);
        AIM_ANGLES(upperArm, bonePos, toTarget, targetAng, target);
        targetAng.vx = 0;
        ANGLE_SUB(cur, aim->ang[AIM_SPINE], rootAng);
        ANGLE_SUB(want, targetAng, rootAng);
        if (twoHanded && aiming) {
            if (crouched) {
                int32_t yaw;

                if (want.vy >= 0) {
                    yaw = want.vy - 0x2E3;
                    if (yaw < 0) {
                        yaw = 0;
                    }
                } else {
                    yaw = want.vy + 0x2E3;
                    if (yaw > 0) {
                        yaw = 0;
                    }
                }
                want.vy = yaw;
            } else if (aimType == 1) {
                if (want.vy > 0) {
                    want.vy = want.vy / 3;
                } else if (want.vy < 0) {
                    want.vy = want.vy * 120 / 180;
                }
            }
        }
        spineAim = want;
        ANGLE_SUB(spineOfs, spineAng, rootAng);
        cur.vx += spineOfs.vx;
        cur.vy += spineOfs.vy;
        cur.vz += spineOfs.vz;
        want.vx += spineOfs.vx;
        want.vy += spineOfs.vy;
        want.vz += spineOfs.vz;
        if (recoil) {
            if (aimType == 2) {
                cur.vx -= 0x40;
                cur.vy += 0x63;
            } else {
                cur.vx -= 0x38;
                cur.vy += 0x63;
            }
        }
        if (!twoHanded || !aiming) {
            want = spineOfs;
        }
        if (hit) {
            AnimVec fwd;
            AnimVec side;
            AnimVec dir;
            {  /* FORCED: block_barrier - inner block only for temp-slot levels */
                AnimMatrix hitM;
                AnimSVec r;
                int32_t dot[2];
            ang.vx = aim->ang[AIM_SPINE].vx + spineOfs.vx;
            ang.vy = aim->ang[AIM_SPINE].vy + spineOfs.vy;
            ang.vz = aim->ang[AIM_SPINE].vz + spineOfs.vz;
            r.vx = -ang.vx;
            r.vy = ang.vy;
            r.vz = -ang.vz;
            sfAn_RotMatrixYXZ(&r, &hitM);
            side.vy = 0;
            hitM.m[0][1] = -hitM.m[0][1];
            hitM.m[1][2] = -hitM.m[1][2];
            hitM.m[1][0] = -hitM.m[1][0];
            hitM.m[2][1] = -hitM.m[2][1];
            fwd.vx = hitM.m[0][2];
            fwd.vy = hitM.m[1][2];
            fwd.vz = hitM.m[2][2];
            side.vx = hitM.m[2][2];
            side.vz = -hitM.m[0][2];
            dir = slot->hitDir;
            dot[0] = dir.vx * fwd.vx + dir.vy * fwd.vy + dir.vz * fwd.vz;
            dot[0] = SHIFT_DOWN(dot[0], 12);
            dot[1] = dir.vx * side.vx + dir.vy * side.vy + dir.vz * side.vz;
            AnimSetS32(&dot[1], SHIFT_DOWN(dot[1], 12));  /* FORCED: shaping_local - scalar store lets sched sink it under the state load */
            if (gobj->state->action == 8) {
                dot[1] = -dot[1];
                dot[0] = -dot[0];
            }
            if (dot[0] <= 0) {
                cur.vx -= 0x38;
                if (dot[1] > 0) {
                    cur.vy -= 0x71;
                } else {
                    cur.vy += 0x71;
                }
            } else {
                cur.vx += 0x71;
                if (dot[1] <= 0) {
                    cur.vy -= 0x71;
                } else {
                    cur.vy += 0x71;
                }
            }
            }
            (void)0;  /* FORCED: block_barrier - extra statement end (temp-slot level promotion) */
        }
        CLAMP(cur.vx, -0x2AA, 0x2AA);
        CLAMP(cur.vy, -0x271, 0x271);
        CLAMP(want.vx, -0x2AA, 0x2AA);
        CLAMP(want.vy, -0x271, 0x271);
        step.vx = want.vx - cur.vx;
        step.vy = want.vy - cur.vy;
        step.vz = want.vz - cur.vz;
        step.vx = SHIFT_DOWN(step.vx, 2);
        step.vy = SHIFT_DOWN(step.vy, 2);
        cur.vx += step.vx;
        cur.vy += step.vy;
        cur.vz += step.vz;
        aim->ang[AIM_SPINE].vx = cur.vx - spineOfs.vx;
        aim->ang[AIM_SPINE].vy = cur.vy - spineOfs.vy;
        aim->ang[AIM_SPINE].vz = cur.vz - spineOfs.vz;
        ANGLE_ADD(aim->ang[AIM_SPINE], aim->ang[AIM_SPINE], rootAng);
        aim->ang[AIM_SPINE].vz = 0;
        {
        AnimMatrix headRest;

        local.vz = 0;
        local.vx = cur.vx - spineOfs.vx;
        local.vy = cur.vy - spineOfs.vy;
        if (!turnBody) {
            AnimRotMatrix(&local, &rotM);
            sfAn_MulMatrix0(&rootM, &rotM, &m);
        } else {
            local.vy += rootAng.vy;
            AnimRotMatrix(&local, &m);
        }
        {
            rest.vx = -gobj->anim->restRot[14][0];
            rest.vy = gobj->anim->restRot[14][1];
            rest.vz = -gobj->anim->restRot[14][2];
            AnimRotMatrix(&rest, &headRest);
            sfAn_MulMatrix0(&m, &headRest, &m);
        }
        sfAn_MulMatrix0(&m, &restM, &m);
        AnimMatrixFlipXZ(&m);
        AnimMatrixFlipXZ(&m);
        sfAn_EGSFrameSetRotationMatrix(spine, 0, &m);
        AnimMatrixFlipXZ(&m);
        }
    }

    sfAn_EGSFrameUpdateNode(spine);
    GET_MATRIX_YUP(&spine->local, &boneM);
    AnimMatrixFlipXZ(&boneM);
    AnimMatrixFacing(&boneM, &spineAng);

    /* head */
    if (aiming) {
        AnimVec cur;
        AnimVec want;
        AnimVec drift;
        AnimVec ofs;

        AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&drift);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&ofs);  /* FORCED: shaping_local - address taken only for the frame layout */
        aim->tick[1] = sfAn_gSystemTick;
        sfAn_EGSFrameUpdateNode(headBone);
        AIM_ANGLES(headBone, bonePos, toTarget, targetAng, target);
        ANGLE_SUB(drift, spineAng, aim->extra[1]);
        ANGLE_SUB(cur, aim->ang[AIM_HEAD], aim->extra[1]);
        cur.vx -= drift.vx;
        cur.vy -= drift.vy;
        cur.vz -= drift.vz;
        ANGLE_SUB(ofs, spineAng, aim->ang[AIM_SPINE]);
        ANGLE_SUB(want, targetAng, aim->ang[AIM_SPINE]);
        want.vx -= ofs.vx;
        want.vy -= ofs.vy;
        want.vz -= ofs.vz;
        if (turnBody && spineAng.vx > 0) {
            AnimVec pos;
            int32_t distTarget;
            int32_t distHead;

            GET_POS_YUP(root, pos);
            sfAn_EGSGeometryINT_GetXZDistancePoint2Point(&pos, target, &distTarget);
            sfAn_EGSGeometryINT_GetXZDistancePoint2Point(&pos, &bonePos, &distHead);
            if (distTarget < distHead + 0x20) {
                want.vx = 0;
                want.vy = 0;
                want.vz = 0;
                want.vy = rootAng.vy - spineAng.vy;
                WRAP_ANGLE(want.vy);
            }
        }
        if (!slot->aimArg && slot->aimType) {
            cur.vx += 0x38;
        }
        if (recoil) {
            if (aimType != 2) {
                cur.vx += 0x1C;
                cur.vy += 0x31;
            } else {
                cur.vx += 0x40;
                cur.vy += 0x31;
            }
        }
        CLAMP(cur.vx, -0x2AA, 0x2AA);
        CLAMP(cur.vy, -0x31C, 0x31C);
        CLAMP(want.vx, -0x2AA, 0x2AA);
        CLAMP(want.vy, -0x31C, 0x31C);
        step.vx = want.vx - cur.vx;
        step.vy = want.vy - cur.vy;
        step.vz = want.vz - cur.vz;
        step.vx = SHIFT_DOWN(step.vx, 2);
        step.vy = SHIFT_DOWN(step.vy, 2);
        cur.vx += step.vx;
        cur.vy += step.vy;
        cur.vz += step.vz;
        ANGLE_ADD(aim->ang[AIM_HEAD], cur, spineAng);
        aim->ang[AIM_HEAD].vz = 0;
        AnimRotMatrix(&aim->ang[AIM_HEAD], &m);
        {
            AnimVec x, y, z;

            GET_COLUMNS(&m, x, y, z);
            NEGATE_VEC(x);
            NEGATE_VEC(z);
            SET_COLUMNS(&m, x, y, z);
        }
        sfAn_EGSFrameSetRotationMatrix(headBone, 0, &m);
        {
            AnimVec x, y, z;

            GET_COLUMNS(&m, x, y, z);
            NEGATE_VEC(x);
            NEGATE_VEC(z);
            SET_COLUMNS(&m, x, y, z);
        }
    }

    /* arms */
    if (aiming) {
        if (aimType == 1) {
            AnimVec unused;
            AnimVec prevArm;
            AnimVec cur;
            AnimVec want;
            AnimVec drift;
            AnimVec ofs;
            AnimVec elbow;
            int32_t bend;
            int32_t dist;

            /* one-handed: upper arm, forearm and hand */
            prevArm = aim->ang[AIM_UPPER_ARM];
            AnimUse(&unused);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&drift);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&ofs);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&elbow);  /* FORCED: shaping_local - address taken only for the frame layout */
            GET_POS_YUP(root, bonePos);
            toTarget.vx = target->vx - bonePos.vx;
            toTarget.vy = target->vy - bonePos.vy;
            toTarget.vz = target->vz - bonePos.vz;
            toTarget.vy -= 0xC0;
            VECTOR_ANGLES(toTarget, targetAng);
            /* FORCED: shaping_local (publisher r11) - this angle is never read: the computation and its frame store exist
               only because 'unused' is address-taken (AnimUse above); retail computes it. */
            ANGLE_SUB(unused, targetAng, rootAng);
            aim->tick[2] = sfAn_gSystemTick;
            sfAn_EGSFrameUpdateNode(upperArm);
            AIM_ANGLES(upperArm, bonePos, toTarget, targetAng, target);
            ANGLE_SUB(drift, spineAng, aim->extra[1]);
            ANGLE_SUB(cur, aim->ang[AIM_UPPER_ARM], aim->extra[1]);
            cur.vx -= drift.vx;
            cur.vy -= drift.vy;
            cur.vz -= drift.vz;
            ANGLE_SUB(ofs, spineAng, aim->ang[AIM_SPINE]);
            ANGLE_SUB(want, targetAng, aim->ang[AIM_SPINE]);
            want.vx -= ofs.vx;
            want.vy -= ofs.vy;
            want.vz -= ofs.vz;
            {  /* FORCED: block_barrier - empty nesting level (temp-slot levels) */
            {  /* FORCED: block_barrier - empty nesting level (temp-slot levels) */
            {
            AnimVec elbowDir;

            AIM_DELTA(upperArm, bonePos, elbowDir, target);
            elbowDir.vy -= 0x40;
            {  /* FORCED: block_barrier - empty nesting level (temp-slot levels) */
                {
                    AnimVec elbowAng;
                    AnimVec padE0;  /* FORCED: shaping_local - unused padding vector (frame layout) */
                    AnimVec padE1;  /* FORCED: shaping_local - unused padding vector (frame layout) */

            VECTOR_ANGLES(elbowDir, elbowAng);
            ANGLE_SUB(elbow, elbowAng, aim->ang[AIM_SPINE]);
                }
            }
            {
                int32_t v = DEG_TO_ANGLE(SF_AN_MIN(40, SF_AN_MAX(30 - ANGLE_TO_DEG(elbow.vy / 5), 20)));

                if (slot->aimArg) {
                    bend = v;
                } else if (elbow.vx < 0 && crouched) {
                    bend = 0xE3;
                } else {
                    bend = 0x71;
                }
            }
            if (elbow.vx < 0 && elbow.vy < 0) {
                int32_t t = -elbow.vy * 80 / 90 - 0x31C;
                int32_t lim;

                lim = 0x71;
                if (t < 0x72) {
                    lim = t;
                }
                if (want.vx + bend < lim) {
                    bend = lim - want.vx;
                }
            }
            want.vx += bend;
            want.vy += 0xAA;
            if (recoil) {
                cur.vx += 0xE;
                cur.vy += 0x1A;
            }
            CLAMP(cur.vx, -0x31C, 0x31C);
            CLAMP(cur.vy, -0x238, 0x638);
            CLAMP(want.vx, -0x31C, 0x31C);
            CLAMP(want.vy, -0x238, 0x638);
            step.vx = want.vx - cur.vx;
            step.vy = want.vy - cur.vy;
            step.vz = want.vz - cur.vz;
            step.vx = step.vx * 7 / 16;
            step.vy = step.vy * 7 / 16;
            cur.vx += step.vx;
            cur.vy += step.vy;
            cur.vz += step.vz;
            ANGLE_ADD(aim->ang[AIM_UPPER_ARM], cur, spineAng);
            aim->ang[AIM_UPPER_ARM].vz = -0x155;
            AnimRotMatrix(&aim->ang[AIM_UPPER_ARM], &m);
            AnimMatrixToArm(&m);
            sfAn_EGSFrameSetRotationMatrix(upperArm, 0, &m);
            AnimMatrixFromArm(&m);
            }
            }
            }

            sfAn_EGSFrameUpdateNode(upperArm);
            GET_MATRIX_YUP(&upperArm->local, &armM);
            AnimMatrixFromArm(&armM);
            AnimMatrixFacing(&armM, &armAng);
            sfAn_EGSFrameUpdateNode(foreArm);
            AIM_ANGLES(foreArm, bonePos, toTarget, targetAng, target);
            {
                AnimVec cur;
                AnimVec want;
                AnimVec armOfs;

                AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
                AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
                AnimUse(&armOfs);  /* FORCED: shaping_local - address taken only for the frame layout */
                ANGLE_SUB(armOfs, armAng, prevArm);
                ANGLE_SUB(cur, aim->ang[AIM_FOREARM], prevArm);
                cur.vx -= armOfs.vx;
                cur.vy -= armOfs.vy;
                cur.vz -= armOfs.vz;
                ANGLE_SUB(want, targetAng, armAng);
                {
                AnimVec pos;

                GET_POS_YUP(&upperArm->local, pos);
                sfAn_EGSGeometry_GetFuzzyDistancePoint2Point(target, &pos, &dist);
                }
                if (dist < 0x61) {
                    want.vx = -bend;
                    want.vy = -0xAA;
                }
                if (recoil) {
                    cur.vx -= 0x55;
                    cur.vy += 0x1A;
                }
                CLAMP(cur.vx, -0x6AA, 0);
                CLAMP(cur.vy, -0x400, 0);
                CLAMP(want.vx, -0x6AA, 0);
                CLAMP(want.vy, -0x400, 0);
                step.vx = want.vx - cur.vx;
                step.vy = want.vy - cur.vy;
                step.vz = want.vz - cur.vz;
                step.vx = step.vx * 7 / 16;
                step.vy = step.vy * 7 / 16;
                cur.vx += step.vx;
                cur.vy += step.vy;
                cur.vz += step.vz;
                ANGLE_ADD(aim->ang[AIM_FOREARM], cur, armAng);
                aim->ang[AIM_FOREARM].vz = -0x2AA;
                AnimRotMatrix(&aim->ang[AIM_FOREARM], &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(y);
                    NEGATE_VEC(z);
                    SET_COLUMNS(&m, y, z, x);
                }
                sfAn_EGSFrameSetRotationMatrix(foreArm, 0, &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(x);
                    NEGATE_VEC(y);
                    SET_COLUMNS(&m, z, x, y);
                }
            }
            {
                sfAn_EGSFrameUpdateNode(hand);
                {
                    AnimVec handAng;

                    handAng = aim->ang[AIM_FOREARM];
                    handAng.vz = -0x400;
                    AnimRotMatrix(&handAng, &m);
                    {
                        AnimVec x, y, z;
                        GET_COLUMNS(&m, x, y, z);
                        NEGATE_VEC(y);
                        NEGATE_VEC(z);
                        SET_COLUMNS(&m, y, z, x);
                    }
                    sfAn_EGSFrameSetRotationMatrix(hand, 0, &m);
                    {
                        AnimVec x, y, z;
                        GET_COLUMNS(&m, x, y, z);
                        NEGATE_VEC(x);
                        NEGATE_VEC(y);
                        SET_COLUMNS(&m, z, x, y);
                    }
                }
            }
        } else if (aimType == 2) {
            AnimVec cur;
            AnimVec want;
            AnimVec ofs2;
            AnimFrame *wrist;
            int32_t dist;

            /* two-handed weapon: the hand bone leads, the wrist follows */
            aim->tick[2] = sfAn_gSystemTick;
            sfAn_EGSFrameUpdateNode(hand);
            AIM_ANGLES(hand, bonePos, toTarget, targetAng, target);
            ANGLE_SUB(ofs2, rootAng, aim->extra[0]);
            ANGLE_SUB(cur, aim->ang[AIM_UPPER_ARM], aim->extra[0]);
            cur.vx -= ofs2.vx;
            cur.vy -= ofs2.vy;
            cur.vz -= ofs2.vz;
            ANGLE_SUB(want, targetAng, rootAng);
            if (want.vy < 0 && spineAim.vy > 0x71) {
                want.vy += 0x1000;
            } else if (want.vy > 0 && spineAim.vy < -0x71) {
                want.vy -= 0x1000;
            }
            if (recoil) {
                cur.vx += 0;  /* FORCED: spelled_arithmetic - zero recoil kick kept as retail's load/add/store */
                cur.vy += 0;
            }
            CLAMP(cur.vx, -0x31C, 0x31C);
            CLAMP(cur.vy, -0x400, 0x400);
            CLAMP(want.vx, -0x31C, 0x31C);
            CLAMP(want.vy, -0x400, 0x400);
            step.vx = want.vx - cur.vx;
            step.vy = want.vy - cur.vy;
            step.vz = want.vz - cur.vz;
            step.vx = step.vx * 7 / 16;
            step.vy = step.vy * 7 / 16;
            cur.vx += step.vx;
            cur.vy += step.vy;
            cur.vz += step.vz;
            ANGLE_ADD(aim->ang[AIM_UPPER_ARM], cur, rootAng);
            aim->ang[AIM_UPPER_ARM].vz = -0x400;
            AnimRotMatrix(&aim->ang[AIM_UPPER_ARM], &m);
            {
                AnimVec x, y, z;
                GET_COLUMNS(&m, x, y, z);
                NEGATE_VEC(y);
                NEGATE_VEC(z);
                SET_COLUMNS(&m, y, z, x);
            }
            sfAn_EGSFrameSetRotationMatrix(hand, 0, &m);
            {
                AnimVec x, y, z;
                GET_COLUMNS(&m, x, y, z);
                NEGATE_VEC(x);
                NEGATE_VEC(y);
                SET_COLUMNS(&m, z, x, y);
            }

            {
                AnimVec handPos;
                AnimVec wristPos;
                AnimVec dir;
                AnimVec axis;

                wrist = gobj->anim->bones[3];
                sfAn_EGSFrameUpdateNode(wrist);
                GET_POS_YUP(&wrist->local, wristPos);
                GET_POS_YUP(&hand->local, handPos);
                axis.vx = m.m[0][2];
                axis.vy = m.m[1][2];
                axis.vz = m.m[2][2];
                axis.vx = sfAn_EGSMathFIXMul(axis.vx, 0x26);
                axis.vy = sfAn_EGSMathFIXMul(axis.vy, 0x26);
                axis.vz = sfAn_EGSMathFIXMul(axis.vz, 0x26);
                handPos.vx += axis.vx;
                handPos.vy += axis.vy;
                handPos.vz += axis.vz;
                sfAn_EGSGeometry_GetFuzzyDistancePoint2Point(&wristPos, &handPos, &dist);
                if (dist < 3) {
                    handPos.vx -= axis.vx;
                    handPos.vy -= axis.vy;
                    handPos.vz -= axis.vz;
                }
                dir.vx = handPos.vx - wristPos.vx;
                dir.vy = handPos.vy - wristPos.vy;
                dir.vz = handPos.vz - wristPos.vz;
                sfAn_EGSGeometry_VectorToRotationMatrix(&dir, 0, &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(x);
                    NEGATE_VEC(z);
                    SET_COLUMNS(&m, y, z, x);
                }
                sfAn_EGSFrameSetRotationMatrix(wrist, 0, &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(y);
                    NEGATE_VEC(z);
                    SET_COLUMNS(&m, z, x, y);
                }
            }
        } else {
            rest.vx = -gobj->anim->restRot[11][0];
            rest.vy = gobj->anim->restRot[11][1];
            rest.vz = -gobj->anim->restRot[11][2];
            sfAn_EGSFrameSetRotationParentYXZ(upperArm, &rest);
            rest.vx = -gobj->anim->restRot[9][0];
            rest.vy = gobj->anim->restRot[9][1];
            rest.vz = -gobj->anim->restRot[9][2];
            sfAn_EGSFrameSetRotationParentYXZ(foreArm, &rest);
            rest.vx = -gobj->anim->restRot[8][0];
            rest.vy = gobj->anim->restRot[8][1];
            rest.vz = -gobj->anim->restRot[8][2];
            sfAn_EGSFrameSetRotationParentYXZ(hand, &rest);
        }
    }
    sfAn_EGSFrameUpdateHierarchy(gobj->anim->frame);
    aim->extra[0] = rootAng;
    aim->extra[1] = spineAng;
}
#endif

/* 0x8007F650: sub_8007F650 (retail successor of the reconstruction's animate.c func_8007E650, aim-mode pose helper). AnimateProcess sets slot->unk00 to its paused flag and calls this for non-zero slot modes. When paused, it applies recoil and hit kicks to the spine and head bones and stores the clamped aim angle in slot->aimAngle. Otherwise it rotates the aiming arm bone (11 one-handed, 8 two-handed) to that stored angle and updates the frame hierarchy. FORCED (4 constructs): block_barrier x1 (six empty loop levels around the aimAngle store), shaping_local x2 (the two-word facing array and an unused 16-byte vector), spelled_arithmetic x1 (the negate-twice recoil and hit kicks). Each is marked below. Natural best 535/542 words. A later cleanup should replace them. Types and helpers in include/sf/main_a_inline.h. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_8007F650(AnimSlot *slot) {
    AnimVec spineOfs;
    AnimVec headOfs;
    AnimVec forward;
    int32_t facing[2]; /* FORCED: shaping_local - only facing[0] is used; the array keeps it in a stack slot */
    uint8_t aiming;
    AnimGobj *gobj;
    int32_t aimType;
    int32_t kick;
    uint8_t paused;

    gobj = slot->gobj;
    paused = slot->unk00;
    if (!((gobj->unk22 == 1 || gobj->unk22 == 2) && (gobj->anim->master->flags & 0x400000) &&
          !(gobj->anim->flags & 0x10) && gobj->runtime)) {
        return;
    }
    spineOfs = SfAnimZeroVec;
    headOfs = SfAnimZeroVec;
    aimType = slot->aimType;
    aiming = 0;
    if (slot->aimRequest) {
        aiming = aimType == 1 || aimType == 2;
    }
    /* Facing direction: the root frame's third column, with Y negated */
    forward.vx = gobj->anim->frame->m[0][2];
    forward.vy = gobj->anim->frame->m[1][2];
    forward.vz = gobj->anim->frame->m[2][2];
    forward.vy = -forward.vy;
    if (paused) {
        /* Pass 1: accumulate recoil, hit and aim offsets for the spine and head bones */
        if (slot->recoilTime && aiming) {
            /* FORCED: spelled_arithmetic - the negated constants and the negate keep retail's subtraction */
            kick = -0x4F;
            if (aimType == 1) {
                kick = -0x38;
            }
            kick = -kick;
            kick = (kick * slot->recoilTime) / 10;
            spineOfs.vx += kick;
            if (aimType == 1) {
                kick = 0x4F;
                headOfs.vx += (slot->recoilTime * kick) / 10;
            }
        }
        if (slot->hitTime) {
            /* The spine kick's sign follows the hit direction's dot product with the facing direction */
            kick = -0xAA;
            facing[0] = (uint32_t)slot->hitDir.vx * forward.vx + (uint32_t)slot->hitDir.vz * forward.vz;
            if (facing[0] > 0) {
                kick = 0xAA;
            }
            kick = -kick;
            kick = (kick * slot->hitTime) / 10;
            spineOfs.vx += kick;
        }
        if (aiming) {
            if (slot->unk14 == 2) {
                AnimVec bonePos;
                AnimVec delta;
                AnimVec ang;
                AnimVec cur;
                AnimVec diff;
                AnimFrame *bone;

                /* aiming guarantees aimType is 1 (one-handed) or 2 (two-handed), so bone is set */
                bone = 0;
                cur = SfAnimZeroVec;
                if (aimType == 1) {
                    bone = gobj->anim->bones[11];
                } else if (aimType == 2) {
                    bone = gobj->anim->bones[8];
                }
                bonePos.vx = bone->local.t[0];
                bonePos.vy = bone->local.t[1];
                bonePos.vz = bone->local.t[2];
                bonePos.vy = 0u - (uint32_t)bonePos.vy;
                delta.vx = slot->aimPoint.vx - (uint32_t)bonePos.vx;
                delta.vy = slot->aimPoint.vy - (uint32_t)bonePos.vy;
                delta.vz = slot->aimPoint.vz - (uint32_t)bonePos.vz;
                ang.vy = sfAn_ratan2(delta.vx, delta.vz);
                sfAn_EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &ang);
                ang.vz = 0;
                cur.vy = sfAn_ratan2(forward.vx, forward.vz);
                diff.vx = ang.vx - cur.vx;
                WRAP_ANGLE(diff.vx);
                diff.vy = ang.vy - cur.vy;
                WRAP_ANGLE(diff.vy);
                diff.vz = ang.vz - cur.vz;
                WRAP_ANGLE(diff.vz);
                /* Turn at most 45 degrees either side of the facing direction */
                if (diff.vy < -0x200) {
                    diff.vy = -0x200;
                } else if (diff.vy > 0x200) {
                    diff.vy = 0x200;
                }
                if (aimType == 2) {
                    spineOfs.vx += -diff.vx / 2;
                }
                ang.vx = cur.vx + diff.vx;
                ang.vy = cur.vy + diff.vy;
                ang.vz = cur.vz + diff.vz;
                if (aimType == 1) {
                    ang.vx += 0x38;
                }
                ang.vz -= 0x400;
                /* FORCED: block_barrier - six empty loop levels raise slot's use weight so gcc 2.7.2
                 * gives slot s0 and aiming s1 as retail does (one to five levels leave them swapped) */
                do {
                do {
                do {
                do {
                do {
                do {
                slot->aimAngle = ang;
                } while (0);
                } while (0);
                } while (0);
                } while (0);
                } while (0);
                } while (0);
            } else {
                aiming = 0;
            }
        }
        if (spineOfs.vx != 0 || spineOfs.vy != 0 || spineOfs.vz != 0) {
            {
            AnimVec rot;

            rot.vx = -gobj->anim->restRot[13][0];
            rot.vy = gobj->anim->restRot[13][1];
            rot.vz = -gobj->anim->restRot[13][2];
            rot.vx += spineOfs.vx;
            rot.vy += spineOfs.vy;
            rot.vz += spineOfs.vz;
            sfAn_EGSFrameSetRotationParentYXZ(gobj->anim->bones[13], &rot);
            }
        }
        if (headOfs.vx != 0 || headOfs.vy != 0 || headOfs.vz != 0 || (aiming && aimType == 1)) {
            AnimVec rot;

            rot.vx = 0x71;
            rot.vy = 0;
            rot.vz = 0;
            rot.vx += headOfs.vx;
            rot.vy += headOfs.vy;
            rot.vz += headOfs.vz;
            sfAn_EGSFrameSetRotationParentYXZ(gobj->anim->bones[9], &rot);
        }
    } else {
        /* Pass 2: point the aiming arm along the stored aim angle, then refresh the hierarchy */
        if (aiming) {
            AnimVec unused; /* FORCED: shaping_local - 16 bytes that put m and ang at retail's stack offsets */
            AnimMatrix m;
            AnimVec ang;
            AnimFrame *bone;

            bone = 0;
            ang = slot->aimAngle;
            if (aimType == 1) {
                bone = gobj->anim->bones[11];
            } else if (aimType == 2) {
                bone = gobj->anim->bones[8];
            }
            /* Only m.m is written here. m.t stays indeterminate; see the 8007F650 note in docs/BYTEMATCH.md */
            AnimRotMatrix(&ang, &m);
            if (aimType == 1) {
                goto toArm;
            }
            if (aimType == 2) {
                AnimVec x, y, z;

            toArm:
                GET_COLUMNS(&m, x, y, z);
                NEGATE_VEC(y);
                NEGATE_VEC(z);
                SET_COLUMNS(&m, y, z, x);
            }
            if (bone->world == 0) {
                bone->local.m[0][0] = m.m[0][0];
                bone->local.m[0][1] = -m.m[0][1];
                bone->local.m[0][2] = m.m[0][2];
                bone->local.m[1][0] = -m.m[1][0];
                bone->local.m[1][1] = m.m[1][1];
                bone->local.m[1][2] = -m.m[1][2];
                bone->local.m[2][0] = m.m[2][0];
                bone->local.m[2][1] = -m.m[2][1];
                bone->local.m[2][2] = m.m[2][2];
            } else {
                sfAn_EGSFrameSetRotationMatrix(bone, 0, &m);
            }
        }
        sfAn_EGSFrameUpdateHierarchy(gobj->anim->frame);
    }
}
#endif
