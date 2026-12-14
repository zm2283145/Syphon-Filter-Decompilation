/* match-main round 18: FORCED rows (one routine per commit). Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x8005DE18: sub_8005DE18 = NPCIQEveryFrame (SYPHON.MAP prototype name; retail successor of the reconstruction's npc.c NPCIQEveryFrame). Per-frame NPC thinking: retail-only timer bytes (0x53/0x54/0x4C, the casAction 62 hold at 0x55) and the random XA chatter (NPCPlayRandXA every other tick parity, voice 9 excepted while flag 0x100), the awareness footstep sound (skipped for model type 92), the point-action script runner (timer 0x7FFF = one-shot doPointAction, step advance, shoot flag 0x8000), the path walker (point reached -> initPointAction, NPCRethinkNextPoint on 0x200000, NPCPickNextPoint + path controller from/to, kneel/turn actions on matching point kinds), then the movement request: NPCFaceDirection (0x1000), mode 5 chase towards the target object or the last seen position (retail adds the model-53 level 0/3 fixed goals) or the facing/normalised move direction with CAS action 72 and the retail XA line when the voice byte is 2, CASRequestAction(id, 4) and the breath particles through the level overlay (level 9 uses its own entry). FORCED (1 construct, shaping_local): a single-use temporary for the model-type test in the chase block; the plain macro test is 3 words short (natural best local/proto/cand/r18n01.c, 923/926 words). Borderline (kept): single __asm__ alias names for gameObjectsInfo/pathInfo/SfNpcViewOrigin/GTEMath_VectorNormal/EGSGeometryFIX_VectorGetAngleFromXZPlane typed locally (as in rounds 11-17); the npc+0x50 word is a union of the word and its bytes because retail tests it with a 0xFF00FF mask. Structured after the reconstruction (flag bits and the NPC layout moved in retail). PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_8005DE18(uint8_t *gobj)
{
    typedef struct SfIqVec { int32_t vx, vy, vz, pad; } SfIqVec;
    typedef struct SfIqStep { int16_t kind; uint16_t duration; int16_t randMask; uint16_t moveMode; int16_t shoot; } SfIqStep;
    typedef struct SfIqPoint { int16_t x, y, z; uint16_t flags; int16_t pad[2]; } SfIqPoint;
    typedef struct SfIqPathCtrl { uint8_t pad00[68]; uint8_t active; uint8_t pad45[3]; SfIqVec from; SfIqVec to; } SfIqPathCtrl;
    typedef struct SfIqMove { SfIqVec pos; uint8_t pad10[48]; SfIqVec unk40; SfIqVec unk50; uint8_t pad60[96]; SfIqVec rot; uint8_t padD0[92]; int32_t unk12C; uint8_t pad130[104]; SfIqPathCtrl *pathCtrl; } SfIqMove;
    typedef struct SfIqMatrix { int16_t m[3][3]; } SfIqMatrix;
    typedef struct SfIqAnim { uint8_t pad00[12]; SfIqMatrix *frame; } SfIqAnim;
    typedef struct SfIqCas { uint32_t flags; } SfIqCas;
    typedef struct SfIqTarget { int16_t targetId; int16_t pad02; uint32_t flags; } SfIqTarget;
    typedef struct SfIqNpc {
        SfIqVec dir;
        SfIqVec lastSeenPos;
        uint32_t flags;
        uint32_t pad24;
        SfIqStep *script;
        uint8_t pad2C[4];
        int16_t unk2C;
        int16_t unk2E;
        uint8_t pad34[8];
        int32_t casAction;
        uint8_t pad40;
        uint8_t unk41;
        uint8_t unk42;
        uint8_t curPoint;
        uint8_t nextPoint;
        uint8_t unk45;
        uint8_t unk46;
        uint8_t pad47;
        uint8_t awareness;
        uint8_t pad49;
        uint8_t unk4A;
        uint8_t unk4B;
        uint8_t unk4C;
        uint8_t pad4D[3];
        union { uint32_t w; struct { uint8_t xaTimer, unk51, voice, unk53; } b; } x50;
        uint8_t unk54;
        uint8_t unk55;
    } SfIqNpc;
    typedef struct SfIqGobj { int16_t pad00; int16_t id; uint32_t pad04; SfIqAnim *anim; SfIqMove *move; SfIqCas *cas; SfIqTarget *target; uint32_t pad18; SfIqNpc *npc; } SfIqGobj;
    typedef struct SfIqInfo { int32_t modelIndex; uint8_t pad04[48]; SfIqGobj *runtime; uint8_t pad38[20]; } SfIqInfo;
    extern SfIqInfo *sfIqInfo_ __asm__("gameObjectsInfo");
    extern SfIqVec SfNpcIqMoveDir;
    extern SfIqVec sfIqOrigin_ __asm__("SfNpcViewOrigin");
    extern SfIqPoint *sfIqPath_ __asm__("pathInfo");
    extern int16_t pointActionMoveMode;
    extern int16_t particleBreathFlag;
    extern void sfIqVectorNormal_(SfIqVec *in, SfIqVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfIqAngleXZ_(SfIqVec *in, SfIqVec *out) __asm__("EGSGeometryFIX_VectorGetAngleFromXZPlane");
    extern void NPCPlayRandXA(SfIqGobj *obj, int32_t kind);
    extern void NPCSound(int32_t type, void *pos, int32_t radius, int32_t id);
    extern void doPointAction(SfIqGobj *obj, int32_t kind);
    extern void initPointAction(SfIqPoint *path, SfIqGobj *obj, int32_t mode);
    extern void NPCRethinkNextPoint(SfIqGobj *obj, SfIqPoint *path);
    extern int32_t NPCPickNextPoint(SfIqGobj *obj, SfIqPoint *path, int32_t point);
    extern void npcRequestKneel(SfIqGobj *obj);
    extern void npcRequestKneelRelease(SfIqGobj *obj);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void MovementGobjRegisterCharacterMovement(SfIqGobj *obj, SfIqVec *dir, int32_t mode);
    extern void NPCFaceDirection(SfIqGobj *obj, SfIqVec *dir);
    extern void NPCRandomActions(SfIqGobj *obj);
    extern void SfOvlEntry_8014AB64(int32_t id);
    extern void SfOvlEntry_8014AC70(int32_t id);
    extern int rand(void);
    #define IQ_FIX_TO_INT(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
    #define IQ_MODEL_TYPE(id) ((id) != 666 ? gameObjectsModelInfo[sfIqInfo_[id].modelIndex].class_00 : 666)
    extern uint32_t gExeTick;
    extern int16_t gSysInfo;
#define obj ((SfIqGobj *)gobj)
    SfIqNpc *npc = obj->npc;
    int32_t mode = npc->unk46;
    SfIqVec pt;
    SfIqVec pos;
    SfIqVec off;
    int32_t step;
    int32_t kind;
    uint32_t k;
    int32_t action;
    SfIqGobj *t;

    if (npc->x50.b.unk53 != 0)
        npc->x50.b.unk53--;
    if (npc->unk54 != 0)
        npc->unk54--;
    if (npc->unk4C != 0)
        npc->unk4C--;
    if (npc->casAction == 62) {
        if (npc->unk55 != 0)
            npc->unk55--;
        else
            npc->casAction = 0;
    }
    if (npc->x50.b.xaTimer != 0) {
        if ((gExeTick & 1) == (obj->id & 1))
            npc->x50.b.xaTimer--;
    } else if (obj->npc->x50.b.voice >= 3 && npc->awareness == 2 && (npc->x50.b.voice != 9 || !(npc->flags & 0x100))) {
        NPCPlayRandXA(obj, 5);
    }
    if (npc->awareness != 0 && !((gExeTick + obj->id) & 0x1F) && IQ_MODEL_TYPE(obj->id) != 92) {
        NPCSound(5, obj->move, 960, obj->id);
    }
    if (npc->flags & 0x400) {
        step = npc->unk42;
        action = npc->script[step].kind;
        pointActionMoveMode = npc->script[step].moveMode;
        if (npc->unk2C == 0x7FFF) {
            doPointAction(obj, npc->script[step].kind);
        } else {
            npc->unk2C--;
        }
        if (npc->unk2C <= 0) {
            step++;
            if (action == 0) {
                npc->flags &= ~0x400;
                npc->unk2C = 0;
                npc->unk42 = 0;
                npc->flags = (npc->flags | 0x800) & ~0x8000;
            } else {
                npc->unk2C = npc->script[step].duration;
                if (npc->script[step].randMask != 0) {
                    npc->unk2C += npc->script[step].randMask & rand();
                }
                if (npc->script[step].shoot != 0) {
                    npc->flags |= 0x8000;
                } else {
                    npc->flags &= ~0x8000;
                }
                if (npc->flags & 0x8000) {
                    npc->unk41 = 0;
                }
                doPointAction(obj, npc->script[step].kind);
                npc->unk42 = step;
            }
        }
        SfNpcIqMoveDir = npc->dir;
        mode = pointActionMoveMode;
    }
    kind = npc->flags;
    if (!(kind & 0x400)) {
        if (sfIqPath_ == NULL) {
            mode = 5;
        } else {
            if ((kind & 0x40000) || (obj->npc->flags & 0x80000) || (kind & 0x1000)) {
                mode = 5;
            } else if (!(kind & 0x800)) {
                pt.vx = sfIqPath_[npc->curPoint].x;
                pt.vy = sfIqPath_[npc->curPoint].y;
                pt.vz = sfIqPath_[npc->curPoint].z;
                off.vx = IQ_FIX_TO_INT(obj->move->unk50.vx);
                off.vy = IQ_FIX_TO_INT(obj->move->unk50.vy);
                off.vz = IQ_FIX_TO_INT(obj->move->unk50.vz);
                pos.vx = obj->move->unk40.vx + off.vx;
                pos.vy = obj->move->unk40.vy + off.vy;
                pos.vz = obj->move->unk40.vz + off.vz;
                SfNpcIqMoveDir.vx = pt.vx - pos.vx;
                SfNpcIqMoveDir.vy = 0;
                SfNpcIqMoveDir.vz = pt.vz - pos.vz;
                if (npc->dir.vx * SfNpcIqMoveDir.vx + npc->dir.vz * SfNpcIqMoveDir.vz <= 0) {
                    npc->flags &= ~0x200000;
                    if (!(npc->flags & 0x4000) && npc->awareness != 1) {
                        initPointAction(sfIqPath_, obj, 0);
                    } else {
                        initPointAction(sfIqPath_, obj, 6);
                    }
                } else {
                    if (kind & 0x200000) {
                        NPCRethinkNextPoint(obj, sfIqPath_);
                        npc->flags &= ~0x200000;
                    }
                    k = (sfIqPath_[npc->curPoint].flags & 0xF00) >> 8;
                    if (k == (sfIqPath_[npc->nextPoint].flags & 0xF00) >> 8) {
                        if (npc->awareness == 0) {
                            if (k == 3) {
                                mode = 7;
                            }
                        } else if (k == 2) {
                            npcRequestKneelRelease(obj);
                            mode = 6;
                        }
                    }
                }
            }
            kind = npc->flags;
            if (mode != 5 && (kind & 0x800)) {
                if (!(npc->unk45 & 0x1F)) {
                    pt.vx = sfIqPath_[npc->curPoint].x;
                    pt.vy = sfIqPath_[npc->curPoint].y;
                    pt.vz = sfIqPath_[npc->curPoint].z;
                    npc->unk4B = (uint8_t)sfIqPath_[npc->curPoint].flags >> 4;
                    if (NPCPickNextPoint(obj, sfIqPath_, npc->curPoint)) {
                        pos.vx = sfIqPath_[npc->curPoint].x;
                        pos.vy = sfIqPath_[npc->curPoint].y;
                        pos.vz = sfIqPath_[npc->curPoint].z;
                        obj->move->pathCtrl->active = 1;
                        obj->move->pathCtrl->from = pt;
                        obj->move->pathCtrl->to = pos;
                        npc->dir.vx = pos.vx - sfIqOrigin_.vx;
                        npc->dir.vy = 0;
                        npc->dir.vz = pos.vz - sfIqOrigin_.vz;
                        npc->unk2E = pt.vy;
                        obj->move->unk12C = pt.vy;
                        sfIqVectorNormal_(&npc->dir, &npc->dir);
                        SfNpcIqMoveDir = npc->dir;
                        npc->flags &= ~0x800;
                        if (npc->awareness != 0) {
                            k = (sfIqPath_[npc->curPoint].flags & 0xF00) >> 8;
                            if (k == (sfIqPath_[npc->nextPoint].flags & 0xF00) >> 8) {
                                npc->unk41 = 0;
                                switch (k) {
                                case 4:
                                    npcRequestKneel(obj);
                                    break;
                                case 5:
                                    sfIqAngleXZ_(&npc->dir, &obj->move->rot);
                                    mode = 7;
                                    obj->move->rot.vy = ratan2(npc->dir.vx, npc->dir.vz);
                                    obj->move->rot.vz = 0;
                                    CASRequestAction(obj->id, 0x2E);
                                    break;
                                }
                            }
                        }
                    } else {
                        initPointAction(sfIqPath_, obj, 0);
                        mode = 5;
                        npc->unk45++;
                    }
                } else {
                    mode = 5;
                    npc->unk45++;
                }
            }
        }
    }
    kind = npc->flags;
    if (kind & 0x1000) {
        NPCFaceDirection(obj, &npc->dir);
    } else if (mode == 5) {
        if (npc->awareness == 2 && !(obj->cas->flags & 0x20000000) && (obj->target->flags & 8)) {
            int32_t tid;
            int32_t chase = 0;
            int32_t type; /* FORCED: shaping_local - single-use temporary for the model type; the plain IQ_MODEL_TYPE(obj->id) == 53 test lets fold() turn the 666 arm into a direct jump (3 words short, local/proto/cand/r18n01.c) */

            t = NULL;
            tid = obj->target->targetId;
            if (tid >= 0) {
                t = sfIqInfo_[tid].runtime;
            }
            if (t == NULL || !(obj->target->flags & 0xA)) {
                type = IQ_MODEL_TYPE(obj->id);
                if (type == 53) {
                    if (t->id == gPlayerOffset) {
                        chase = 1;
                    } else if (gSysInfo == 0) {
                        SfNpcIqMoveDir.vx = 0xDE7 - sfIqOrigin_.vx;
                        SfNpcIqMoveDir.vz = 0x1BE7 - sfIqOrigin_.vz;
                    } else if (gSysInfo == 3) {
                        SfNpcIqMoveDir.vx = 0x2C8 - sfIqOrigin_.vx;
                        SfNpcIqMoveDir.vz = -0x225C - sfIqOrigin_.vz;
                    } else {
                        SfNpcIqMoveDir.vx = 0;
                        SfNpcIqMoveDir.vz = 0;
                    }
                } else {
                    SfNpcIqMoveDir.vx = 0;
                    SfNpcIqMoveDir.vz = 0;
                }
            } else if (tid != gPlayerOffset) {
                SfNpcIqMoveDir.vx = t->move->pos.vx - sfIqOrigin_.vx;
                SfNpcIqMoveDir.vy = t->move->pos.vy - sfIqOrigin_.vy;
                SfNpcIqMoveDir.vz = t->move->pos.vz - sfIqOrigin_.vz;
                SfNpcIqMoveDir.vy = 0;
                sfIqVectorNormal_(&SfNpcIqMoveDir, &SfNpcIqMoveDir);
            } else {
                chase = 1;
            }
            if (chase) {
                SfNpcIqMoveDir.vx = npc->lastSeenPos.vx - sfIqOrigin_.vx;
                SfNpcIqMoveDir.vy = npc->lastSeenPos.vy - sfIqOrigin_.vy;
                SfNpcIqMoveDir.vz = npc->lastSeenPos.vz - sfIqOrigin_.vz;
                SfNpcIqMoveDir.vy = 0;
                sfIqVectorNormal_(&SfNpcIqMoveDir, &SfNpcIqMoveDir);
            }
            SfNpcIqMoveDir.vy = 0;
            MovementGobjRegisterCharacterMovement(obj, &SfNpcIqMoveDir, 5);
        } else {
            MovementGobjRegisterCharacterMovement(obj, NULL, 5);
        }
        if (npc->awareness == 2 && !(kind & 0x400) && npc->casAction == 0) {
            NPCRandomActions(obj);
        }
    } else {
        npc->unk4A = 0;
        pt.vx = obj->anim->frame->m[0][2];
        pt.vy = obj->anim->frame->m[1][2];
        pt.vz = obj->anim->frame->m[2][2];
        pt.vy = -pt.vy;
        if (mode == 7 && (obj->cas->flags & 2) && !(kind & 0x400) && obj->npc->casAction == 0) {
            CASRequestAction(obj->id, 0x48);
            npc->casAction = 0x48;
        }
        SfNpcIqMoveDir.vy = 0;
        sfIqVectorNormal_(&SfNpcIqMoveDir, &SfNpcIqMoveDir);
        if (npc->x50.b.voice == 9) {
            mode = 7;
        }
        MovementGobjRegisterCharacterMovement(obj, &SfNpcIqMoveDir, mode);
        if ((npc->x50.w & 0xFF00FF) == 0x20000 && obj->target->targetId != gPlayerOffset) {
            NPCPlayRandXA(obj, 3);
            npc->x50.b.xaTimer = 255;
        }
    }
    CASRequestAction(obj->id, 4);
    if (particleBreathFlag && !((gExeTick + obj->id * 4) & 0x1F)) {
        if (gSysInfo != 9) {
            SfOvlEntry_8014AB64(obj->id);
        } else {
            SfOvlEntry_8014AC70(obj->id);
        }
    }
#undef obj
#undef IQ_FIX_TO_INT
#undef IQ_MODEL_TYPE
}
#endif
