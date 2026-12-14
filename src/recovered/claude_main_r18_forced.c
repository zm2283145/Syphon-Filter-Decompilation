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

/* 0x800D0058: SortHMDs (prototype egshmd.c; SF1 game_batch9.c and SF3 SortHMDs).
 * FORCED: scratch_call_asm, load_delay_asm and four shaping_local constructs noted below.
 * Retail restores sp at 0x800D0B7C; the other two DoSortHMD arms jump to the nop at 0x800D0B80.
 * The point-source slot at +8 holds the object pointer used for the self comparison. */
#ifdef SF_PS1_MATCHING
void sub_800D0058(SfHmdCamera *camera, SfHmdList *list, int otIndex)
{
    extern uint32_t sfH_gTerrainFog __asm__("gTerrainFog");
    extern int32_t gFogFlag;
    extern SfHmdSniffer *sfH_gSnifferAnim __asm__("gSnifferAnim");
    extern uint16_t SfStreamFlags;
    extern int32_t SfWord_8011654C;
    extern void *gHMDDLA;
    extern uint8_t gDLA_none[];
    extern int32_t gInfraredColor;
    extern int32_t SfWord_80116540;
    extern SfHmdList *SfWord_8012D724;
    extern uint8_t SfByte_80116550;
    extern int32_t sfH_gImagePtr __asm__("gImagePtr");
    extern SfHmdImage sfH_gImages[] __asm__("gImages");
    extern int32_t SfWord_80116528;
    extern int32_t SfWord_80116530;
    extern uint8_t *SfWord_8011652C;
    extern int16_t gCurrentDrawBuffer;
    extern SfHmdOT sfH_hmdOtbl[] __asm__("hmdOtbl");
    extern SfHmdOT sfH_gOtbl[] __asm__("gOtbl");
    extern uint8_t *GsOUT_PACKET_P;
    extern uint32_t *sfH_gInfraredModel __asm__("gInfraredModel");
    extern char sfH_SfEgshmdSourceFile[] __asm__("SfEgshmdSourceFile");
    extern uint8_t SfData_8010E01C[];
    extern uint8_t gPCGouraudLight[];
    extern SfHmdText SfHmdOverflowText;
    extern SfHmdText sfHmdError_ __asm__("gErrorString");
    extern SfHmdObj *SfData_8012FCA8[];
    extern int32_t sfH_gPointSourceCount __asm__("gPointSourceCount");
    extern SfHmdPointSource gPointSourceArray[];
    extern void InitImages(void);
    extern void EGSDisplaySetupGTE(void *matrix);
    extern void sfH_EGSDisplayAnimateHMD(SfHmdObj *obj) __asm__("EGSDisplayAnimateHMD");
    extern int EGSDisplayOnScreen(int range, int limit);
    extern int sfH_sub_800D0028(SfHmdObj *obj) __asm__("sub_800D0028");
    extern void sfH_GsClearOt(int offset, int point, SfHmdOT *ot) __asm__("GsClearOt");
    extern void sfH_sf_ui_assert(int a, int b, char *file, int line) __asm__("sf_ui_assert");
    extern void GsSetFlatLight(int id, void *light);
    extern void sfH_DoSortHMD(uint32_t *hmd, int key, uint32_t *ot, SfHmdObj *obj) __asm__("DoSortHMD");
    extern void GsSortOt(SfHmdOT *src, SfHmdOT *dst);
    SfHmdObj *objs[6];
    int16_t depths[8];
    SfHmdObj *self;
    int k;
    int n;
    int sniper;
    int fogStart;
    int start;
    int far;
    int range;
    int fogOn;
    uint8_t *scrim;
    uint8_t infrared;
    uint8_t targetLight;
    SfHmdInfo *tgt;
    SfHmdImage *image;
    uint32_t *hmd;
    int16_t sortOffset;
    uint8_t isTgt;
    uint8_t isSelf;
    uint32_t fog;
    int index;
    int falloff;

    fog = sfH_gTerrainFog;
    fogStart = fog & 0xFFFF;
    self = gPointSourceArray[0].active;
    n = 0;
    start = fogStart;
    sniper = camera->sniper;
    k = 0;
    if (sniper)
        start = fogStart + (fogStart >> 3);
    falloff = ((int)fog >> 16) - 1; /* FORCED: shaping_local - single-use falloff temporary (inline shift count: 4096 constant scheduled first, r18r01) */
    far = start + ((4096 - start) >> falloff);
    range = far - start;
    fogOn = gFogFlag;
    scrim = 0;
    infrared = 0;
    targetLight = 0;
    image = 0;
    index = 0; /* FORCED: shaping_local - dead init of the function-scope index keeps 'index = gImagePtr' a copy (move a0,v0); without it 3376 B (r18r02) */
    tgt = sfH_gSnifferAnim->info;
    if (!sniper && (SfStreamFlags & 1))
        return;
    SfWord_8011654C = 0;
    gHMDDLA = gDLA_none;
    if (camera->flags & 0x10) {
        if (gInfraredColor != SfWord_80116540)
            infrared = 1;
        else
            targetLight = 1;
    }
    if (list && camera->sniper)
        list = SfWord_8012D724;
    if (SfByte_80116550) {
        SfByte_80116550 = 0;
        InitImages();
    }
    if (camera->flags & 0x10) {
        index = sfH_gImagePtr++;
        if (sfH_gImagePtr == 5)
            sfH_gImagePtr = 0;
        image = &sfH_gImages[index];
        image->count = 0;
    }
    for (; list; list = list->next) {
        SfHmdObj *obj = list->obj;
        uint8_t isTarget = 0;
        uint32_t flags;

        if (targetLight)
            isTarget = obj->info == tgt;
        flags = obj->info->flags;
        if ((flags & 0x400000) && obj->p24 && obj->p36 && (!(obj->flags8 & 8) || isTarget) && (!(flags & 0x2000000) || isTarget)) {
            int16_t d;
            int dist = 4500;

            if (obj->flags10 & 0x40)
                dist = 20000;
            EGSDisplaySetupGTE(obj->matrix);
            if (!isTarget)
                sfH_EGSDisplayAnimateHMD(obj);
            d = EGSDisplayOnScreen(dist, 240);
            if (d >= 1001 && !sniper)
                d = EGSDisplayOnScreen(dist, 205);
            if (obj == self) {
                SfWord_80116528 = d;
                if (sniper || (camera->flags & 0x10) || (SfStreamFlags & 1))
                    goto clear;
            }
            if (d) {
                if (n >= 6)
                    n = 5;
                objs[n++] = obj;
                depths[k++] = isTarget ? 200 : d;
            } else
                obj->pos->fade = 100;
        }
    clear:
        obj->flags8 &= 0xBF;
        obj->flags9 &= 0xDF;
    }
    /* FORCED: shaping_local - fogStart reused as the index of both later loops (own index variable: prologue spills differ, 3376 B, r18r03) */
    for (fogStart = 0; fogStart < n; fogStart++) {
        SfHmdObj *obj = objs[fogStart];
        SfHmdInfo *info = obj->info;
        SfHmdPos *pos = obj->pos;
        int ot;
        int16_t d;
        uint16_t flags;
        int16_t r, g, b;

        ot = fogStart * 4 + (sniper ? 2 : 0) + gCurrentDrawBuffer;
        isTgt = 0;
        hmd = info->hmd;
        d = depths[fogStart];
        if (targetLight)
            isTgt = info == tgt;
        flags = camera->flags;
        isSelf = obj == self;
        /* FORCED: shaping_local - authored SfColorMax helper (include/sf/main_a_inline.h) for the three colour clamps; the plain if or ?: forms give the 328-byte frame (r18s04, r18r04) */
        r = SfColorMax(pos->r);
        g = SfColorMax(pos->g);
        b = SfColorMax(pos->b);
        sortOffset = sfH_sub_800D0028(obj);
        pos->fade = 0;
        SfWord_80116530 = 1536;
        if (infrared)
            gte_ldbkdir(0, 3000, 0);
        else {
            if (fogOn && far < d && !sniper && !(obj->flags10 & 0x10)) {
                pos->fade = 100;
                continue;
            }
            if (fogOn && start < d) {
                int t = far - d;

                pos->fade = 100 - t * 100 / range;
                SfWord_80116530 = t * 1536 / range;
                gte_ldbkdir(r * t / range, g * t / range, b * t / range);
            } else if (d >= 512 && info->hmdNear) {
                int add;
                int x = 1024 - d;

                if (x < 0)
                    x = 0;
                SfWord_80116530 = x * 3;
                add = 1536 - SfWord_80116530;
                if (add > 0) {
                    r = r + add >= 4096 ? 4095 : r + add;
                    g = g + add >= 4096 ? 4095 : g + add;
                    b = b + add >= 4096 ? 4095 : b + add;
                }
                gte_ldbkdir(r, g, b);
            } else
                gte_ldbkdir(r, g, b);
        }
        sfH_GsClearOt(0, 0, &sfH_hmdOtbl[ot]);
        if (info->hmdNear && !sniper && d >= 1024)
            hmd = info->hmdNear;
        if (flags & 0x10) {
            if (infrared || isTgt) {
                scrim = GsOUT_PACKET_P;
                SfWord_8011652C = image->base + 8000;
                if (image->count == 0) {
                    image->start = image->base;
                    GsOUT_PACKET_P = image->base;
                } else
                    GsOUT_PACKET_P = image->cur;
                image->packets[image->count] = GsOUT_PACKET_P;
                image->depth[image->count++] = d >> 2;
                if (info != tgt) {
                    hmd = sfH_gInfraredModel;
                    if (hmd == 0)
                        sfH_sf_ui_assert(1, 0, sfH_SfEgshmdSourceFile, 638);
                }
            } else
                flags = (flags & 0xFFEF) | 0x8000;
        }
        if (d < 70 && isSelf && !(obj->flags11 & 0x20)) {
            if (d < 37)
                continue;
            flags |= 0x8000;
            obj->flags9 |= 0x20;
        }
        GsSetFlatLight(1, isSelf ? gPCGouraudLight : SfData_8010E01C);
        if (isTgt) {
            gte_ldbkdir(0, 0, 3072);
            sfH_DoSortHMD(hmd, 0x100000, sfH_gOtbl[otIndex].org, obj);
        } else if (*hmd & 1)
            sfH_DoSortHMD(hmd, (flags << 16) + d, sfH_hmdOtbl[ot].org + 128, obj);
        else {
            int key = (flags << 16) + d;
            uint32_t *otp = sfH_hmdOtbl[ot].org + 128;

            /* FORCED: scratch_call_asm - the scratchpad DoSortHMD call is one asm statement (stack switch, argument moves, jal, restore) clobbering the caller-saved registers; with SF_SPAD_STACK_ENTER/LEAVE around a plain call reload uses t1-t3 instead of s3/s5/s7 and the frame is 272 (r18s02) */
            __asm__(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tmove $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\tmove $7, %3\n\tjal DoSortHMD\n\tlui $29, 0x1f80\n\tlw $29, 0($29)" : : "r"(hmd), "r"(key), "r"(otp), "r"(obj) : SF_SPAD_CALL_CLOBBERS);
        }
        /* FORCED: load_delay_asm - SF_LOAD_DELAY() is the retail load-delay nop AT the join label after the scratchpad-call arm (the other two arms jump to it); the nop inside the asm template moves both j targets (2 raw words, r18s09) */
        SF_LOAD_DELAY();
        if (infrared || isTgt) {
            image->cur = GsOUT_PACKET_P;
            if (GsOUT_PACKET_P - image->start > 8000)
                sfHmdError_ = SfHmdOverflowText;
            GsOUT_PACKET_P = scrim;
            if (isTgt)
                continue;
        }
        if (!sniper && !isSelf)
            SfData_8012FCA8[SfWord_8011654C++] = obj;
        {
            int z = (d >> 2) + sortOffset;

            if (z <= 0)
                z = 1;
            sfH_hmdOtbl[ot].point = z;
        }
        GsSortOt(&sfH_hmdOtbl[ot], &sfH_gOtbl[otIndex]);
    }
    for (fogStart = 0; fogStart < SfWord_8011654C; fogStart++) {
        int c = sfH_gPointSourceCount;

        if (c >= 10)
            break;
        gPointSourceArray[c].active = 0;
        sfH_gPointSourceCount = c + 1;
        gPointSourceArray[c].obj = SfData_8012FCA8[fogStart];
    }
}
#endif

/* Camera callback at 0x80103B7C. Adapted from Claude's r18e03 and game_batch16.c.
 * FORCED: dummy_argument (retail clears a0 for the orbit call), volatile and
 * shaping_local (the saved -1; a plain scalar produces 948 B instead of 952).
 * Only the stack switch is original inline asm. Command 1 consumes XYZ, not
 * the fourth word of either packet (sub_80018D68). */
#ifdef SF_PS1_MATCHING
int32_t sub_8001EE00(void)
{
    typedef struct SfCeVec { int32_t vx, vy, vz; int32_t : 32; } SfCeVec;
    typedef struct SfCeCamera {
        uint8_t pad0[3356];
        SfCeVec moveTarget;
        uint8_t pad3372[4];
        SfCeVec moveScale;
        uint8_t moveReset;
    } SfCeCamera;
    extern SfCeCamera *sfCeCamera __asm__("gCamera");
    extern int32_t sfCeOrbit(int32_t) __asm__("sub_8001E350");
    extern int32_t sub_8001E710(int32_t *);
    extern SfCeVec SfGameCamTargetScale;
    extern void sub_8001E8A4(void);
    extern void sub_8001D9A4(void);
    extern void sub_8001E314(void);
    extern void sub_8001B51C(void);
    extern int32_t sub_80020258(void);
    extern uint8_t SfByte_8011921A;
    extern int32_t SfGameCameraAction;
    extern int32_t SfWord_801191EC;
    extern int32_t SfWord_80119394[];
    int32_t pos[4];

    if (SfByte_8011921A == 1) {
        sub_8001E8A4();
    } else {
        sub_8001D9A4();
        sub_8001E314();
        sub_8001B51C();
        sfCeOrbit(0);
        sub_8001E710(pos);
        SF_SPAD_STACK_ENTER();
        sub_80020258();
        SF_SPAD_STACK_LEAVE();
    }
    if (SfGameCameraAction == 7 && SfWord_801191EC == 0) {
        SfCeVec lo = { -1, 0, -1 };
        SfCeVec hi = { 1, 0, 1 };
        SfCeVec at;
        SfCeVec up;
        volatile int32_t k;
        SfCeVec watch;
        SfCeVec scale;

        k = -1;
        up = (SfCeVec){ 0, 1, 0 };
        sfCeCamera->moveTarget = lo;
        sfCeCamera->moveScale = hi;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 0, 5);
        sfCeCamera->moveTarget = lo;
        sfCeCamera->moveScale = hi;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 3, 5);
        scale = SfGameCamTargetScale;
        watch.vz = watch.vy = watch.vx = k;
        sfCeCamera->moveTarget = watch;
        sfCeCamera->moveScale = scale;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 2, 5);
        at.vx = 0;
        at.vy = 0x18E000;
        at.vz = 0;
        sfCeCamera->moveTarget = at;
        sfCeCamera->moveScale = up;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 6, 4);
        at.vx = 0;
        at.vy = -1;
        at.vz = 0;
        sfCeCamera->moveTarget = at;
        sfCeCamera->moveScale = up;
        sfCeCamera->moveReset = 0;
        CameraAccessMoveInfo((SfCamera *)sfCeCamera, 1, 6, 5);
    }
    if (SfWord_80119394[0] != 0 && SfWord_80119394[0] > 0)
        SfWord_80119394[0]--;
    SfByte_8011921A = 0;
    return 1;
}
#endif

#ifdef SF_PS1_MATCHING
/* TargetShoot (prototype MAP name). Both US callers pass a zero third argument.
 * FORCED: asm_barrier keeps the object live at entry and separates the shared
 * miss exit. The byte conversion and unused target direction are shaping_local.
 * The retail NPCDoNoDamage stub ignores the supplied ID (dummy_argument). */
int32_t sub_8003352C(void *object, int32_t input, int32_t unused)
{
    typedef struct SfTsVec { int32_t x, y, z; uint32_t : 32; } SfTsVec;
    typedef struct SfTsFrame { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTsFrame;
    typedef struct SfTsAnim { uint8_t unknown_00[12]; SfTsFrame *frame; } SfTsAnim;
    typedef struct SfTsMove { SfTsVec pos; } SfTsMove;
    typedef struct SfTsHealth { uint8_t unknown_00[8]; int16_t health; } SfTsHealth;
    typedef struct SfTsNpc { uint8_t unknown_00[32]; uint32_t flags; } SfTsNpc;
    typedef struct SfTsTarget {
        int16_t targetId; uint8_t unknown_02[2]; uint32_t flags; uint8_t unknown_08[80];
        int16_t value; uint8_t unknown_5A[2]; int16_t victim; int16_t extra; uint16_t fx; uint8_t unknown_62[18];
        SfTsVec hitPos; uint8_t unknown_84[16]; SfTsVec hitNormal; uint8_t unknown_A4[24];
        int16_t lastTarget; uint8_t unknown_BE[2]; int32_t tick; int32_t prevTick; int8_t hits; uint8_t unknown_C9[7]; int32_t shotTick;
    } SfTsTarget;
    typedef struct SfTsObj {
        uint8_t unknown_00[2]; int16_t id; uint8_t unknown_04[4]; SfTsAnim *anim; SfTsMove *move; uint8_t unknown_10[4];
        SfTsTarget *target; SfTsHealth *healthInfo; SfTsNpc *npc; uint8_t unknown_20[2]; uint8_t npcState;
    } SfTsObj;
    typedef struct SfTsInfo { int32_t model; uint8_t unknown_04[32]; union { uint8_t weapon; uint32_t flags; } u; uint8_t unknown_28[8]; int32_t refId; SfTsObj *runtime; uint8_t unknown_38[20]; } SfTsInfo;
    typedef struct SfTsModel { int16_t type; uint8_t unknown_02[18]; } SfTsModel;
    typedef struct SfTsKind { uint32_t unknown_00 : 3; uint32_t kind : 3; uint32_t unknown_06 : 26; uint8_t unknown_04[28]; } SfTsKind;
    typedef struct SfTsDamage { uint32_t accuracy : 6; uint32_t nearDamage : 10; uint32_t farDamage : 10; uint32_t unknown_26 : 6; uint8_t unknown_04[28]; } SfTsDamage;
    extern int32_t sfTsPlayerId __asm__("gPlayerOffset");
    extern SfTsInfo *sfTsInfos __asm__("gameObjectsInfo");
    extern SfTsModel *sfTsModels __asm__("gameObjectsModelInfo");
    extern uint16_t sfTsWeapon __asm__("gCurrentWeapon");
    extern int32_t sfTsTick __asm__("gExeTick");
    extern int16_t sfTsDefaultFx __asm__("SfHalf_80116A20");
    extern int32_t sfTsStreak __asm__("SfWord_80116938");
    extern SfTsKind sfTsKinds[] __asm__("SfWord_8010C390");
    extern SfTsDamage sfTsDamage[] __asm__("SfWord_8010C398");
    extern void sfTsRecoil(void *object, uint8_t npc) __asm__("AnimateGobjRequestShotRecoil");
    extern int32_t sfTsViewCone(int32_t id, SfTsVec *from, SfTsVec *dir, int32_t range, int32_t angle, SfTsVec *at) __asm__("TargetViewConeCheck");
    extern void sfTsRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfTsDamageGobj(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern int32_t sfTsDeathAction(int32_t weapon) __asm__("WeaponGetDeathAction");
    extern void sfTsDistance(SfTsVec *a, SfTsVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfTsRegister(void *at, void *normal, void *dir, void *texture, void *extra) __asm__("EGSDisplayRegisterDamage");
    extern void sfTsTerrain(int32_t id, int32_t *at, int32_t *normal, int32_t *dir, int32_t fx) __asm__("DamageTerrain");
    extern int32_t sfTsNoDamage(int32_t id) __asm__("NPCDoNoDamage");
    extern int32_t sfTsRand(void) __asm__("rand");
    extern uint8_t sfTsMissPoint(void *t, int32_t *from, int32_t *to, int32_t *out) __asm__("sub_800340AC");
    SfTsObj *rt = object;
    SfTsVec muzzle;
    SfTsVec me;
    SfTsVec tpos;
    SfTsVec dir;
    SfTsVec tdir;
    int32_t dist;
    SfTsTarget *target;
    SfTsObj *t;
    SfTsObj *r;
    int32_t value;
    uint16_t fx;
    int16_t weapon;
    int32_t ref;
    int32_t type;
    uint8_t visible, canHit;

    __asm__("" : : "r"(rt));
    canHit = input;
    t = 0;
    target = rt->target;
    visible = 1;
    value = target->value;
    if (rt->id == sfTsPlayerId) {
        sfTsRecoil(rt, 0);
    } else {
        sfTsRecoil(rt, 1);
    }
    fx = target->fx;
    if ((int16_t)target->fx == 0) {
        fx = sfTsDefaultFx;
    }
    weapon = rt->id != sfTsPlayerId
        ? (sfTsInfos[rt->id].u.weapon ? sfTsInfos[rt->id].u.weapon
           : ((sfTsInfos[rt->id].u.flags & 0x3000) == 0x1000 ? 19
              : ((sfTsInfos[rt->id].u.flags & 0x3000) == 0x2000 ? 20 : 0)))
        : sfTsWeapon;
    dir.x = rt->anim->frame->m[0][2];
    dir.y = rt->anim->frame->m[1][2];
    dir.z = rt->anim->frame->m[2][2];
    dir.y = -dir.y;
    me = rt->move->pos;
    if (rt->target->targetId >= 0) {
        t = sfTsInfos[rt->target->targetId].runtime;
        tdir.x = t->anim->frame->m[0][2];
        tdir.y = t->anim->frame->m[1][2];
        tdir.z = t->anim->frame->m[2][2];
        tdir.y = -tdir.y;
        tpos = t->move->pos;
        if (sfTsKinds[weapon].kind == 2) {
            visible = sfTsViewCone(rt->id, &me, &dir, 32000, 2048, &tpos);
        }
    } else {
        sfTsRequest(rt->id, 43);
    }
    target->shotTick = sfTsTick;
    if (target->extra >= 0) {
        sfTsDamageGobj(rt->id, rt->id, target->extra, sfTsDamage[weapon].farDamage, 0x892);
    }
    ref = sfTsInfos[rt->id].refId;
    if (ref >= 0 && rt->npcState == 2 && ref != target->extra && (rt->npc->flags & 0x1000000)) {
        r = sfTsInfos[ref].runtime;
        if (r->healthInfo->health > 0) {
            type = r->id == 666 ? 666 : sfTsModels[sfTsInfos[r->id].model].type;
            if (type == 55) {
                sfTsDamageGobj(rt->id, rt->id, ref, sfTsDamage[weapon].nearDamage, 0x892);
            } else {
                sfTsDamageGobj(rt->id, rt->id, ref, sfTsDamage[weapon].nearDamage, sfTsDeathAction(weapon));
                return 1;
            }
        }
    }
    if (rt->target->targetId < 0 || !visible) {
        muzzle.x = rt->anim->frame->t[0];
        muzzle.y = rt->anim->frame->t[1];
        muzzle.z = rt->anim->frame->t[2];
        muzzle.y = -muzzle.y;
        sfTsDistance(&muzzle, &target->hitPos, &dist);
        if (dist < 961) {
            ref = sfTsDamage[weapon].nearDamage;
        } else {
            ref = sfTsDamage[weapon].farDamage;
        }
        if (target->victim >= 0) {
            if (target->victim == sfTsPlayerId) {
                goto done;
            }
            sfTsDamageGobj(rt->id, rt->id, target->victim, ref, sfTsDeathAction(weapon));
            return 0;
        }
        if (weapon != 16) {
            int16_t fx16;
            int32_t id;
            void *tex;
            SfTsVec *hit;
            SfTsVec *normal;

            fx16 = fx;
            id = rt->id;
            tex = BulletTextureGet(fx16);
            hit = &target->hitPos;
            normal = &target->hitNormal;
            if (tex != 0) {
                sfTsRegister(hit, normal, &dir, tex, 0);
            }
            sfTsTerrain(id, &hit->x, &normal->x, &dir.x, fx16);
        } else {
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &dir.x, (int16_t)fx);
        }
        if (rt->id == sfTsPlayerId) {
            goto missed;
        }
        return 0;
    }
    if (target->lastTarget != target->targetId) {
        target->lastTarget = target->targetId;
        target->tick = target->prevTick = sfTsTick;
        target->hits = 0;
    } else if (rt->target->flags & 2) {
        target->prevTick = target->tick;
        target->tick = sfTsTick;
        if (++target->hits > 100) {
            target->hits = 100;
        }
    }
    if (rt->npcState == 2) {
        if (t->id == sfTsPlayerId && sfTsNoDamage(rt->id)) {
            value = 0;
        }
        if (value >= 120) {
            return value;
        }
    } else if (value >= 100 || weapon == 16) {
        return 100;
    }
    if (!canHit || value <= 0 || value < sfTsRand() % 100) {
        SfTsVec v;

        if (rt->npcState == 2) {
            SfTsObj *vic;

            vic = 0;
            if (target->victim >= 0) {
                vic = sfTsInfos[rt->target->victim].runtime;
            }
            if (vic != 0 && !(vic->npcState == 1 || vic->npcState == 2) && vic->healthInfo->health > 0) {
                int32_t saved = target->targetId;

                target->targetId = -1;
                sfTsDamageGobj(rt->id, rt->id, target->victim, sfTsDamage[weapon].farDamage, sfTsDeathAction(weapon));
                target->targetId = saved;
                goto done;
            }
            if ((rt->target->flags & 2) && target->targetId == sfTsPlayerId) {
                if (sfTsMissPoint(t, &me.x, &me.x, &v.x) == 1) {
                    int16_t fx2 = sfTsDefaultFx;
                    int32_t id = rt->id;
                    void *tex = BulletTextureGet(fx2);

                    if (tex != 0) {
                        sfTsRegister(&me, &v, &v, tex, 0);
                    }
                    sfTsTerrain(id, &me.x, &v.x, &v.x, fx2);
                }
                return 0;
            }
            if (vic == 0) {
                sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &target->hitNormal.x, (int16_t)fx);
            }
            return 0;
        }
        if (rt->target->flags & 2) {
            v.x = me.x - target->hitPos.x;
            v.y = me.y - target->hitPos.y;
            v.z = me.z - target->hitPos.z;
            target->hitPos.x += (v.x >> 4) + (sfTsRand() & 0xFF) - 127;
            target->hitPos.y += (v.y >> 4) + (sfTsRand() & 0xFF) - 127;
            target->hitPos.z += (v.z >> 4) + (sfTsRand() & 0xFF) - 127;
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &v.x, (int16_t)fx);
        } else if (target->victim >= 0) {
            if (target->victim != sfTsPlayerId) {
                muzzle.x = rt->anim->frame->t[0];
                muzzle.y = rt->anim->frame->t[1];
                muzzle.z = rt->anim->frame->t[2];
                muzzle.y = -muzzle.y;
                sfTsDistance(&muzzle, &target->hitPos, &dist);
                sfTsDamageGobj(rt->id, rt->id, target->victim,
                               dist < 961 ? sfTsDamage[weapon].nearDamage : sfTsDamage[weapon].farDamage,
                               sfTsDeathAction(weapon));
            }
        } else {
            sfTsTerrain(rt->id, &target->hitPos.x, &target->hitNormal.x, &target->hitNormal.x, (int16_t)fx);
        }
missed:
        sfTsStreak = sfTsStreak > 0 ? -1 : sfTsStreak - 1;
done:
        __asm__("" : : : "memory");
        return 0;
    }
    sfTsStreak = sfTsStreak < 0 ? 1 : sfTsStreak + 1;
    return value;
}
#endif

#ifdef SF_PS1_MATCHING
/* NPCPickNPCTarget. FORCED: shaping_local keeps the signed strafe snapshot
 * and mask live together, and the flat normal uses a full XYZ difference.
 * The empty asm_barrier preserves the second strafe read on the fallback path. */
int32_t sub_80056F8C(int32_t self)
{
    typedef struct SfNpTarget { int16_t targetId; int16_t pad02; uint32_t flags; uint8_t pad08[80]; int16_t unk58; int16_t unk5A; int16_t unk5C; } SfNpTarget;
    typedef struct SfNpHealth { uint8_t pad00[8]; int16_t health; } SfNpHealth;
    typedef struct SfNpNpc {
        SfNpcPickVec dir;
        uint8_t pad10[16];
        uint32_t flags;
        uint8_t pad24[8];
        int16_t unk2C;
        uint8_t pad2E[6];
        int16_t unk34;
        uint8_t pad36[11];
        uint8_t unk41;
        uint8_t pad42[3];
        uint8_t unk45;
        uint8_t pad46;
        uint8_t nameMsgId;
        uint8_t pad48[3];
        uint8_t unk4B;
        uint8_t pad4C[6];
        uint8_t unk52;
    } SfNpNpc;
    typedef struct SfNpCas { uint32_t flags; } SfNpCas;
    typedef struct SfNpGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfNpcPickVec *move; SfNpCas *cas; SfNpTarget *target; SfNpHealth *healthInfo; SfNpNpc *npc; } SfNpGobj;
    typedef struct SfNpInfo { uint8_t pad00[52]; SfNpGobj *runtime; uint8_t pad38[20]; } SfNpInfo;
    extern SfNpInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfPlayerOffset_ __asm__("gPlayerOffset");
    extern SfNpGobj *sfObjPlayer_ __asm__("gObjPlayer");
    extern int16_t sfSysLevel_ __asm__("gSysInfo");
    extern int32_t sfNpcList_[] __asm__("npcList");
    extern int16_t sfGetNPCIndex_ __asm__("getNPCIndex");
    extern SfNpcPickVec sfPcPos_ __asm__("pcPos");
    extern SfNpcPickVec sfFlatDir_ __asm__("D_8011CEB8");
    extern uint8_t sfSide0_ __asm__("SfNpcLiveCountSide0");
    extern uint8_t sfSide1_ __asm__("SfNpcLiveCountSide1");
    extern int16_t sfStrafeId_ __asm__("SfNpcStrafeGobjId");
    extern int16_t sfCopNearest_ __asm__("SfHalf_801167B4");
    extern int16_t sfCop2Nearest_ __asm__("SfHalf_801167B0");
    extern uint8_t sfCopKilledByPC_ __asm__("SfByte_80116976");
    extern int16_t sfXaNpc_ __asm__("SfHalf_80116ACC");
    extern void sfFuzzy_(SfNpcPickVec *a, SfNpcPickVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int32_t sfPickHostage_(int32_t self, int32_t arg) __asm__("NPCPickHostageTarget");
    extern int32_t sfKneelRelease_(uint8_t *obj) __asm__("npcRequestKneelRelease");
    extern void sfPlayXA_(int32_t id, void *a, int32_t b) __asm__("SysPlayXA");
#define NPC_SCAN_IDS(id, i)                  \
    for (; i < 6; i++) {                     \
        id = sfNpcList_[i];                  \
        if (id >= 0) {                       \
            sfGetNPCIndex_ = i + 1;          \
            break;                           \
        }                                    \
    }
#define NPC_NEXT_ID(id, i) \
    id = -1;               \
    i = sfGetNPCIndex_;    \
    NPC_SCAN_IDS(id, i)
    int32_t best = 0x7FFFFFF;
    int32_t copBest = 0x7FFFFFF;
    SfNpGobj *obj = sfInfo_[self].runtime;
    SfNpNpc *npc = obj->npc;
    int32_t target = obj->target->targetId;
    int32_t cop2Best = 0x7FFFFFF;
    SfNpcPickVec pos;
    int32_t dist;
    int32_t dist2;
    int32_t d3;
    int32_t d4;
    int32_t d5;
    int32_t id;
    int32_t i;
    int32_t j;
    SfNpGobj *o;

    if (sfSysLevel_ == 14) {
        if (obj->healthInfo->health > 0) {
            if (target < 0) {
                o = 0;
            } else {
                o = sfInfo_[target].runtime;
            }
            if (npc->flags & 0x100000) {
                if (o == 0 || o->healthInfo->health <= 0 || (o->npc != 0 && !(o->npc->flags & 0x200))) {
                    target = -1;
                    npc->flags &= ~0x100000;
                }
            } else {
                pos = *obj->move;
                sfGetNPCIndex_ = 0;
                j = 0;
                NPC_SCAN_IDS(id, j)
                sfSide0_ = 0;
                sfSide1_ = 0;
                sfFuzzy_(&pos, &sfPcPos_, &dist);
                target = -1;
                if (dist <= 480) {
                    target = sfPlayerOffset_;
                    best = dist;
                }
                while (id >= 0) {
                    o = sfInfo_[id].runtime;
                    if (o->healthInfo->health > 0 && (o->npc->flags & 1)) {
                        if (!(o->npc->nameMsgId & 1)) {
                            sfSide0_++;
                        } else {
                            sfSide1_++;
                        }
                        if ((uint8_t)!(obj->npc->nameMsgId & 1) != (uint8_t)!(o->npc->nameMsgId & 1)) {
                            sfFuzzy_(&pos, o->move, &dist);
                            if (dist < best) {
                                target = id;
                                best = dist;
                            }
                        }
                    }
                    NPC_NEXT_ID(id, i);
                }
                if (target < 0 && !(sfObjPlayer_->cas->flags & 0x200000)) {
                    target = sfPlayerOffset_;
                }
            }
            npc->unk4B = 0;
        }
    } else if (sfSysLevel_ == 13) {
        if (npc->unk52 >= 3) {
            target = -1;
            if (obj->healthInfo->health > 0) {
                SfNpcPickVec other;

                sfStrafeId_ = obj->id;
                pos = *obj->move;
                sfGetNPCIndex_ = 0;
                j = 0;
                NPC_SCAN_IDS(id, j)
                while (id >= 0) {
                    if (id != obj->id) {
                        o = sfInfo_[id].runtime;
                        other = *o->move;
                        sfFuzzy_(&pos, &other, &dist2);
                        if (o->healthInfo->health != -1) {
                            SfNpcPickVecDiffFlatNorm(&sfFlatDir_, &pos, &other);
                            if ((SfNpcPickVecDotXZ(&sfFlatDir_, &npc->dir) < 0 || dist2 < 480) && dist2 < best) {
                                target = id;
                                best = dist2;
                            }
                        }
                    }
                    NPC_NEXT_ID(id, i);
                }
                npc->unk4B = 0;
                if (target < 0) {
                    if (npc->unk41 != 0) {
                        npc->unk41 = 0;
                    }
                    return target;
                }
            }
        } else {
            int32_t strafe = sfStrafeId_;
            uint32_t mask = 0x100000;
            __asm__("" : : "r"(strafe), "r"(mask) : "memory");
            if (npc->flags & mask) {
                /* NPCDamaged stores the attacker ID before setting this bit. */
                o = sfInfo_[target].runtime;
                npc->flags |= 1;
                if (o != 0 && o->healthInfo->health > 0 && (o->npc == 0 || (o->npc->flags & 0x200))) {
                    if (target != obj->target->unk5A || obj->target->unk58 > 0) {
                        return target;
                    }
                }
                target = -1;
                npc->flags &= ~0x100000;
                npc->flags &= ~1;
                npc->nameMsgId |= 1;
            } else {
                target = sfStrafeId_;
            }
        }
    } else if (npc->flags & 0x10) {
        target = sfPickHostage_(self, 1);
    } else if (obj->healthInfo->health > 0) {
        SfNpcPickVec other;
        SfNpGobj *victim;

        if ((npc->nameMsgId & 1) && (obj->target->flags & 2) && target >= 0 && sfInfo_[target].runtime->healthInfo->health > 0) {
            return target;
        }
        victim = 0;
        if (obj->target->unk5C >= 0) {
            victim = sfInfo_[obj->target->unk5C].runtime;
        }
        npc->unk34 = 100;
        if (!(obj->npc->nameMsgId & 1) && sfCopNearest_ == self && sfCopKilledByPC_) {
            target = sfPlayerOffset_;
        } else if ((obj->npc->nameMsgId & 1) && victim != 0 &&
                   (victim->id == sfPlayerOffset_ || (!(victim->npc->nameMsgId & 1) && (victim->npc->flags & 1)))) {
            target = victim->id;
        } else {
            other = *obj->move;
            sfGetNPCIndex_ = 0;
            j = 0;
            NPC_SCAN_IDS(id, j)
            sfSide0_ = 0;
            if (obj->npc->nameMsgId & 1) {
                if (sfSysLevel_ != 3 || (obj->id & 1)) {
                    target = sfPlayerOffset_;
                    sfFuzzy_(&other, sfObjPlayer_->move, &best);
                } else {
                    target = -1;
                }
            } else {
                target = -1;
            }
            while (id >= 0) {
                o = sfInfo_[id].runtime;
                if (o->healthInfo->health > 0 && (o->npc->flags & 1)) {
                    if (!(o->npc->nameMsgId & 1)) {
                        sfSide0_++;
                        if (o->npc->unk2C < copBest) {
                            sfCopNearest_ = o->id;
                            copBest = o->npc->unk2C;
                        }
                        if (obj->npc->nameMsgId & 1) {
                            sfFuzzy_(&other, o->move, &d3);
                            if (d3 < best) {
                                target = id;
                                best = d3;
                            }
                        }
                    } else {
                        if (o->npc->unk2C < cop2Best) {
                            sfCop2Nearest_ = o->id;
                            cop2Best = o->npc->unk2C;
                        }
                        if (!(obj->npc->nameMsgId & 1)) {
                            sfFuzzy_(&other, o->move, &d4);
                            if (d4 < best) {
                                target = id;
                                best = d4;
                            }
                        }
                    }
                }
                NPC_NEXT_ID(id, i);
            }
            if (target < 0) {
                if ((obj->npc->nameMsgId & 1) || sfCopKilledByPC_) {
                    target = sfPlayerOffset_;
                } else {
                    sfKneelRelease_((uint8_t *)obj);
                    npc->unk41 = 0;
                    npc->unk45 = 0;
                    if (obj->id == sfXaNpc_) {
                        sfFuzzy_(&other, &sfPcPos_, &d5);
                        if (d5 < 640) {
                            sfPlayXA_(68, 0, 1);
                            sfXaNpc_ = -1;
                        }
                    }
                }
            }
        }
    }
    return target;
#undef NPC_SCAN_IDS
#undef NPC_NEXT_ID
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x80035D58: update joystick mode. FORCED: offset_arithmetic and a
 * shaping_local hold the object record address across the empty asm_barrier.
 * Retail clears bit 5 on the stack copies but tests the original buttons. */
void sub_80035D58(void *arg)
{
    typedef struct SfJmMode { uint8_t pad00[8]; uint8_t mode; } SfJmMode;
    typedef struct SfJmGobj { uint8_t pad00[16]; SfJmMode *cas; } SfJmGobj;
    typedef struct SfJmInfo { uint8_t pad00[52]; SfJmGobj *runtime; uint8_t pad38[20]; } SfJmInfo;
    typedef struct SfJmJoy { uint8_t pad00[24]; int32_t requested; uint8_t pad1C[324]; int32_t prevState; int32_t state; } SfJmJoy;
    typedef struct SfJmButtons { uint32_t held; uint32_t pressed; } SfJmButtons;
    typedef struct SfJmDir { SfJmButtons buttons; int32_t x, y, z; uint8_t pad14[8]; } SfJmDir;
    extern int32_t gCASJoystickGobjID;
    extern SfJmInfo *gameObjectsInfo_ __asm__("gameObjectsInfo");
    SfJmGobj *gobj;
    SfJmDir *dir;
    uint8_t active;
    int32_t i;
    uintptr_t info;
    SfJmJoy *joy = arg;

    dir = (SfJmDir *)(uintptr_t)SF_JOY_DIRECTION_BASE;
    active = 0;
    info = gCASJoystickGobjID * sizeof(SfJmInfo) + (uintptr_t)gameObjectsInfo_;
    __asm__("" : : "r"(info) : "memory");
    gobj = ((SfJmInfo *)info)->runtime;
    joy->prevState = joy->state;
    if (gobj->cas->mode == 8) {
        joy->state = 0;
        return;
    }
    for (i = 0; i < 4; i++) {
        uint32_t held = dir[i].buttons.held;
        uint32_t pressed = dir[i].buttons.pressed;
        SfJmButtons buttons;

        buttons.held = held;
        buttons.pressed = pressed;
        SF_BIT_ARRAY_CLEAR(&buttons.held, 5);
        SF_BIT_ARRAY_CLEAR(&buttons.pressed, 5);
        if (i != 3 && (held != 0 || pressed != 0) && (dir[i].x != 0 || dir[i].y != 0 || dir[i].z != 0)) {
            active = 1;
            break;
        }
    }
    if (joy->requested != 0) {
        if (active) {
            joy->state = 1;
        } else if (joy->requested == 2) {
            joy->state = 2;
        } else {
            joy->state = 3;
        }
        return;
    }
    if (!active && (uint32_t)(gobj->cas->mode - 1) < 2 && ((uint32_t)joy->state - 2u) < 2) {
        return;
    }
    joy->state = 0;
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x80031858: timed aim modifier (MrSapps/UnfilteredSyphon 8950f27,
 * target.c func_80032304). FORCED: the shaping_local current and tied
 * asm_barrier keep the profile reload available across the modifier store
 * but defer the maximum read until after that store. */
void sub_80031858(void *actor)
{
    typedef struct {
        uint8_t reserved_00[8];
        uint16_t increment;
        int16_t maximum;
        int16_t window;
    } AimTuning;
    typedef struct {
        int16_t target;
        uint8_t reserved_02[46];
        const AimTuning *tuning;
        uint8_t reserved_34[8];
        int16_t modifier;
        uint8_t reserved_3e[126];
        int16_t previousTarget;
        uint16_t reserved_be;
        uint32_t lastTick;
        uint32_t previousTick;
        uint8_t multiplier;
    } AimState;
    typedef struct {
        uint8_t reserved_00[20];
        AimState *aim;
    } AimActor;
    extern uint32_t gExeTick;
    AimState *aim = ((AimActor *)actor)->aim;
    const AimTuning *tuning = aim->tuning;
    const AimTuning *current;
    int32_t window = tuning->window;

    if (aim->previousTarget == aim->target &&
        gExeTick - aim->lastTick <= (uint32_t)window &&
        aim->lastTick - aim->previousTick <= (uint32_t)window) {
        aim->modifier = (int16_t)tuning->increment * (int8_t)aim->multiplier;
        __asm__("" : "=r"(current) : "0"(aim->tuning), "m"(aim->modifier));
        if (current->maximum < aim->modifier) {
            aim->modifier = current->maximum;
        }
        return;
    }
    aim->previousTarget = -1;
    aim->multiplier = 0;
    aim->previousTick = 0;
    aim->lastTick = 0;
    aim->modifier = 0;
}
#endif

#ifdef SF_PS1_MATCHING
/* 0x8004A55C: movement actions, turn and shadow update for iMovementUpdate5.
 * Based on Claude's retail v62r and MrSapps/UnfilteredSyphon 8950f27 movement.c.
 * FORCED: shaping_local mask and block_barrier in sfFeHolding schedule the
 * model flag check. sfFeTurnTowards keeps the mode assignment in both arms. */
int32_t sub_8004A55C(uint8_t *obj, uint8_t *ctl)
{
    extern int32_t gPlayerOffset;
    extern int32_t gCASJoystickGobjID;
    extern void sfFeRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern int32_t sfFeJoyMode(void) __asm__("GameSysJoystickGetMode");
    extern uint8_t sfFeFoundEdge(void *gobj, int32_t edge, uint8_t take) __asm__("sub_8008B164");
    extern void sfFeBank(uint8_t *gobj) __asm__("sub_8004AE84");
    extern uint32_t sfFeShadow(uint32_t shadow) __asm__("ShadowRequestDraw");
    SfFeGobj *gobj = (SfFeGobj *)obj;
    uint32_t flags = gobj->move->edgeFlags;
    SfFeCm *cm = gobj->move->charMove;

    if (flags & 0x400) {
        sfFeRequest(gobj->id, 20);
        gobj->move->edgeFlags &= ~0x400;
    } else if (flags & 0x200) {
        sfFeRequest(gobj->id, 19);
    } else if (((flags & 0x100) || (gobj->cas->flags & 0x800000)
                || ((gobj->cas->flags & 0x1000) || gobj->cas->active == 4))
               && (!(gobj->cas->flags & 0x10000) || gobj->move->velY <= -0x11F9A)
               && gobj->cas->active != 8 && sfFeJoyMode() != 6
               && !(gobj->move->edgeFlags & 0x40000)
               && sfFeFoundEdge(gobj, 6, 0)
               && (gobj->move->edgeFlags & 0xC000) == 0xC000
               && sfFeFoundEdge(gobj, 6, 1)) {
        sfFeRequest(gobj->id, 28);
    } else {
        if (gobj->move->velY <= 0
            && ((gobj->move->edgeFlags & 0x100) || (gobj->cas->flags & 0x800000)
                || (gobj->move->edgeFlags & 0x80000))
            && !(gobj->cas->flags & 0x1000) && gobj->cas->active != 8) {
            SfFeMove *move = gobj->move;
            int32_t reach = (int32_t)((uint32_t)move->floor - 192u);

            if (gobj->id == gPlayerOffset && move->top >= reach) {
                uint8_t frozen = sfFeHolding(gobj, move, ctl);

                if (frozen || (gobj->move->edgeFlags & 0x80000)) {
                    sfFeRequest(gobj->id, 51);
                } else {
                    sfFeRequest(gobj->id, 107);
                }
            } else {
                sfFeRequest(gobj->id, 51);
            }
        }
        if ((gobj->cas->flags & 0x8000) && gobj->cas->active != 12) {
            if (gobj->move->edgeFlags & 0x800) {
                sfFeRequest(gobj->id, 33);
            } else if (gobj->move->edgeFlags & 0x100000) {
                sfFeRequest(gobj->id, 63);
            }
        }
    }
    if (gobj->id == gCASJoystickGobjID && gobj->cas->active == 2 && (gobj->cas->flags & 0xC)
        && sfFeJoyMode() != 6 && sfFeFoundEdge(gobj, 3, 1)) {
        sfFeRequest(gobj->id, 94);
    }
    sfFeBank((uint8_t *)gobj);
    if (gobj->id == gCASJoystickGobjID
        && ((gobj->cas->flags & 0x1000) || gobj->cas->active == 4
            || (gobj != NULL && gobj->move != NULL && gobj->move->friendly != NULL && *gobj->move->friendly == 1))
        && gobj != NULL && gobj->move != NULL && gobj->move->charMove != NULL) {
        if ((gobj->cas->flags & 0x1000) || gobj->cas->active == 4) {
            cm->turn.x = 0u - (uint32_t)cm->lookX;
            cm->turn.y = 0u - (uint32_t)cm->lookY;
            cm->turn.z = 0u - (uint32_t)cm->lookZ;
        }
        sfFeTurnTowards(gobj, &cm->turn, 0);
    }
    if (cm->shadow) {
        sfFeShadow((uint32_t)(uintptr_t)gobj);
    }
    return 1;
}

/* 0x8006F288: first-tick callback split from CollisionGobjSetModeEdgeGrab
 * (MrSapps/UnfilteredSyphon 8950f27, collision.c). FORCED: shaping_local
 * cross pair and X/Z snapshots in sfGrabProject, separate height copy,
 * and const Y-factor views to schedule the two vector scales. */
void sub_8006F288(uint8_t *actor, void *probe)
{
    typedef struct {
        SfGbGrab grab;
        int32_t side, up, out, unused;
        uint8_t isEdge, pad[3];
        int32_t face;
    } EdgeGrab;
    typedef struct { uint8_t unknown[20]; SfGbVec pos; } Frame;
    typedef struct { uint8_t pad[12]; Frame *frame; uint8_t reserved[8]; Frame **frames; } Animation;
    typedef struct { uint8_t pad[408]; uint8_t *charMove; } Move;
    typedef struct { uint8_t pad[8]; Animation *anim; Move *move; } Gobj;
    extern int32_t grabPoint(SfGbVec *, Frame *, Frame *, SfGbVec *) __asm__("EGSFrameTransformPoint");
    extern int32_t grabPosition(Frame *, void *, SfGbVec *) __asm__("EGSFrameSetPosition");
    extern int32_t grabOrientation(Frame *, void *, SfGbVec *, int32_t) __asm__("EGSFrameSetOrientation");
    extern int32_t grabNormalize(SfGbVec *, SfGbVec *) __asm__("GTEMath_VectorNormal");
    Gobj *obj = (Gobj *)actor;
    EdgeGrab *eg = probe;
    SfGbVec n, p, fp;
    Frame local;
    SfGrabLine line;
    SfGbVec target;
    uint8_t hit;
    int32_t height;
    SfGrabEdge *edge;
    Frame *frame;
    int32_t zero;

    if (eg == NULL || obj == NULL || obj->move == NULL) {
        return;
    }
    edge = (SfGrabEdge *)(obj->move->charMove + 124);
    if (eg->face != 0) {
        if (eg->face == 1) {
            n.vx = 0u - edge->normal.vx;
            n.vy = 0u - edge->normal.vy;
            n.vz = 0u - edge->normal.vz;
        } else {
            n = edge->normal;
        }
    }
    if (eg->isEdge == 1 && !eg->grab.keepTarget) {
        frame = obj->anim->frames[eg->grab.bone];
        zero = eg->grab.offset.vx == 0 && eg->grab.offset.vy == 0 && eg->grab.offset.vz == 0;
        if (zero == 1) {
            p.vx = frame->pos.vx;
            p.vy = frame->pos.vy;
            p.vz = frame->pos.vz;
            p.vy = 0u - p.vy;
        } else {
            grabPoint(&eg->grab.offset, frame, NULL, &p);
        }
        if (eg->face != 0) {
            local.pos.pad = 0; /* SfFrame.node */
            fp.vx = obj->anim->frame->pos.vx;
            fp.vy = obj->anim->frame->pos.vy;
            fp.vz = obj->anim->frame->pos.vz;
            fp.vy = 0u - fp.vy;
            grabPosition(&local, NULL, &fp);
            grabOrientation(&local, 0, &n, 0);
            grabPoint(&p, NULL, obj->anim->frame, &p);
            grabPoint(&p, &local, NULL, &p);
        }
        line.start = p;
        line.dir = edge->normal;
        sfGrabProject(&line, edge, &hit, &target, &height);
        /* Copy only the representation: on a miss there is no height to evaluate. */
        __builtin_memcpy(&target.vy, &height, sizeof(height));
        if (hit) {
            target.vy += (uint32_t)eg->up;
            if (eg->side != 0 || eg->out != 0) {
                SfGbVec dirn;
                SfGbVec tmp;

                dirn = edge->dir;
                dirn.vy = 0;
                grabNormalize(&dirn, &dirn);
                tmp.vx = EGSMathFIXMul(dirn.vx, eg->side);
                tmp.vy = EGSMathFIXMul(dirn.vy, ((const EdgeGrab *)eg)->side);
                tmp.vz = EGSMathFIXMul(dirn.vz, eg->side);
                target.vx += (uint32_t)tmp.vx;
                target.vy += (uint32_t)tmp.vy;
                target.vz += (uint32_t)tmp.vz;
                if (eg->out != 0) {
                    SfGbVec perp;
                    SfGbVec tmp2;

                    perp.vx = 0u - dirn.vz;
                    perp.vy = 0;
                    perp.vz = dirn.vx;
                    tmp2.vx = EGSMathFIXMul(perp.vx, eg->out);
                    tmp2.vy = EGSMathFIXMul(perp.vy, ((const EdgeGrab *)eg)->out);
                    tmp2.vz = EGSMathFIXMul(perp.vz, eg->out);
                    target.vx += (uint32_t)tmp2.vx;
                    target.vy += (uint32_t)tmp2.vy;
                    target.vz += (uint32_t)tmp2.vz;
                }
            }
            eg->grab.target = target;
            eg->grab.keepTarget = 1;
            eg->grab.start.vx = frame->pos.vx;
            eg->grab.start.vy = frame->pos.vy;
            eg->grab.start.vz = frame->pos.vz;
            eg->grab.start.vy = 0u - eg->grab.start.vy;
        }
    }
    if (eg->face != 0 && obj != NULL && obj->move != NULL && obj->move->charMove != NULL) {
        *(SfGbVec *)(obj->move->charMove + 44) = n;
    }
}

/* 0x800246C0: PlayerJumpCASAnimCB provider. Team jump draft and
 * MrSapps/UnfilteredSyphon 8950f27 player.c:func_800265FC. FORCED:
 * shaping_local packed phase snapshot, separate top/height, projection
 * and XZ scale temporaries, and in-place sfJumpDivideXZ Y passthrough. */
void sub_800246C0(uint8_t *object, uint32_t mode)
{
    typedef struct JumpPhase {
        uint32_t value;
    } __attribute__((packed)) JumpPhase;
    extern const int32_t D_80010B44[5];
    extern JumpPhase D_80115E2C;
    extern void SysPlaySong(int32_t group, int32_t id, uint8_t *object, int32_t flags);
    extern void sub_8006E6A8(uint8_t *object, int32_t radius, int32_t grabRadius,
                             SfGbVec *direction, SfGbVec *origin, SfGbVec *axis,
                             uint8_t *foot, uint8_t *head, SfGbVec *offset);
#define SF_JUMP_MOVE (*(uint8_t **)(object + 12))
    SfGbVec motion;
    JumpPhase phase;
    uint8_t *jump;
    int32_t scale;

    __builtin_memcpy(&motion, D_80010B44, sizeof(motion));
    phase = D_80115E2C;
    jump = *(uint8_t **)(SF_JUMP_MOVE + 416);
    if (jump)
        jump[28] = 1;
    switch (mode) {
    case 6:
        if (jump) {
            jump[29] = 0;
            jump[30] = 0;
            jump[31] = 0;
        }
        break;
    case 7:
        if (jump && (**(uint32_t **)(object + 16) & 0x00100000)) {
            jump[29] = 0;
            jump[30] = 0;
            jump[31] = 0;
        }
        break;
    case 24: {
        uint8_t *kinematics;
        SfGbVec start, origin;
        SfGrabLine line;
        SfGbVec direction, offset;
        uint8_t hit;
        int32_t top;

        if (jump)
            __builtin_memcpy(jump + 29, &phase, sizeof(phase));
        SysPlaySong(0, 38, object, 0);
        kinematics = *(uint8_t **)(SF_JUMP_MOVE + 408);
        start = *(SfGbVec *)SF_JUMP_MOVE;
        line.start = start;
        line.dir = *(SfGbVec *)(kinematics + 156);
        __builtin_memcpy(&direction, D_80010B44, sizeof(direction));
        sub_8006E6A8(object, 48, 4, &direction,
                     (SfGbVec *)(*(uint8_t **)(SF_JUMP_MOVE + 408) + 124),
                     (SfGbVec *)(*(uint8_t **)(SF_JUMP_MOVE + 408) + 140),
                     0, 0, &offset);
        line.start.vx += (uint32_t)offset.vx;
        line.start.vy += (uint32_t)offset.vy;
        line.start.vz += (uint32_t)offset.vz;
        sfGrabProject(&line, (SfGrabEdge *)(kinematics + 124), &hit, &origin, &top);
        if (hit) {
            SfGbVec correction, delta;
            int32_t height;
            int32_t speed;

            height = *(int32_t *)(SF_JUMP_MOVE + 272);
            height = (uint32_t)top - height - 165;
            if (height < 0)
                height = 0;
            top = height;
            speed = (int32_t)(sf_math_square_root12_provider(84144u * top + 27008u) - 10518u) / 2;
            if (speed < 0)
                speed = 0;
            direction.vx = (uint32_t)start.vx - origin.vx;
            direction.vy = 0;
            direction.vz = (uint32_t)start.vz - origin.vz;
            {
                int32_t x = EGSMathFIXMul(*(int32_t *)(kinematics + 156), 8);
                int32_t z;
                correction.vy = *(int32_t *)(kinematics + 160);
                z = *(int32_t *)(kinematics + 164);
                correction.vx = x;
                correction.vz = EGSMathFIXMul(z, 8);
            }
            delta.vx = (uint32_t)correction.vx - direction.vx;
            delta.vy = (uint32_t)correction.vy - direction.vy;
            delta.vz = (uint32_t)correction.vz - direction.vz;
            motion.vx = (0u - 14462u) * delta.vx;
            motion.vy = delta.vy;
            motion.vz = (0u - 14462u) * delta.vz;
            sfJumpDivideXZ(&motion, &motion, speed);
            motion.vy -= (uint32_t)speed;
            /* A projected player jump requires the state installed by InitPlayerCollision. */
            jump[28] = 0;
        }
        break;
    }
    }
    scale = *(int32_t *)(SF_JUMP_MOVE + 260);
    if (scale != 4096) {
        motion.vx = EGSMathFIXMul(motion.vx, scale);
        motion.vy = EGSMathFIXMul(motion.vy, scale);
        motion.vz = EGSMathFIXMul(motion.vz, scale);
    }
    if (jump) {
        *(SfGbVec *)(jump + 12) = motion;
    } else if (object) {
        if (SF_JUMP_MOVE) {
            uint8_t *kinematics = *(uint8_t **)(SF_JUMP_MOVE + 408);
            if (kinematics) {
                *(int32_t *)(kinematics + 172) = 0u - motion.vz;
                *(int32_t *)(kinematics + 176) = 0u - motion.vy;
            }
        }
    }
#undef SF_JUMP_MOVE
}

/* 0x8003D100: radar blips. Claude v55k and MrSapps/UnfilteredSyphon
 * 8950f27 interface.c:func_8003D76C. FORCED: block_barrier and four matrix
 * self-copies in SfRdRadarScale, shaping_local translation self-copies
 * and box snapshot, duplicate_alias packed delta view in SfRdXYAdd. */
void sub_8003D100(void)
{
    typedef struct { int32_t x, y, z; } Move;
    typedef struct { int16_t id; uint8_t pad2[210]; int32_t threat; } Target;
    typedef struct { uint8_t pad0[82]; uint8_t mode; } Control;
    typedef struct {
        int16_t pad0, id;
        uint8_t pad4[8];
        Move *move;
        uint8_t pad16[4];
        Target *target;
        uint8_t pad24[4];
        Control *ctl;
    } Obj;
    typedef struct {
        int32_t def;
        uint8_t pad4[32];
        uint32_t flags;
        uint8_t pad40[12];
        Obj *runtime;
        uint8_t pad56[20];
    } Info;
    typedef struct { int16_t type; uint8_t pad2[18]; } Model;
    extern SfRdMatrix ***sfRdCamera __asm__("gCamera");
    extern Info *sfRdInfos __asm__("gameObjectsInfo");
    extern Model *sfRdModels __asm__("gameObjectsModelInfo");
    extern Obj *sfRdPlayer __asm__("gObjPlayer");
    extern int32_t sfRdPlayerOffset __asm__("gPlayerOffset");
    extern int32_t sfRdWindow __asm__("gInterfaceWindow");
    extern SfRdPoly4 sfRdBlips[] __asm__("SfRadarNpcBlipPolys");
    extern int16_t sfRdIds[] __asm__("SfRadarNpcIds");
    extern int32_t sfRdLevels[] __asm__("SfRadarNpcWords");
    extern SfRdPoly4 sfRdPlayerPoly __asm__("SfRadarPlayerPoly");
    extern SfRdVec sfRdBomb __asm__("mBombPosition");
    extern int32_t sfRdViral __asm__("SfViralRadarOn");
    extern uint8_t SfByte_80116976;
    extern uint8_t SfByte_80116B7C;
    extern int32_t SfWord_8011668C;
    extern void sfRdMatrixNormal(SfRdMat *a, SfRdMat *b) __asm__("MatrixNormal_0");
    extern void sfRdTranspose(SfRdMat *a, SfRdMat *b) __asm__("TransposeMatrix");
    extern void sfRdMul(SfRdMat *a, SfRdMat *b, SfRdMat *c) __asm__("MulMatrix0");
    extern void sfRdApply(SfRdMat *m, SfRdVec *a, SfRdVec *b) __asm__("ApplyMatrixLV");
    extern void sfRdAddPoly(int32_t w, SfRdPoly4 *p) __asm__("EGSDisplayAddPoly");
    extern void sfRdDeletePoly(int32_t w, SfRdPoly4 *p) __asm__("EGSDisplayDeletePoly");
    extern void sub_8003E2D4(SfRdMat *m);
    extern void sub_8003C0B0(int32_t i, SfRdVec *pos);
    extern void sub_8003BE84(int32_t i, int32_t level);
    extern void sub_8003CED0(SfRdVec *pos);
    extern void sub_8003BD80(void);
    SfRdVec pos;
    SfRdMat m, scale;
    SfRdPoly4 *box;
    int32_t i, id, type, level;
    Obj *obj;
    SfRdPoly4 *base;

    SfRdRadarScale(&scale);
    m.rows.r[0].x = (**sfRdCamera)->m[0][0];
    m.rows.r[0].y = -(**sfRdCamera)->m[0][1];
    m.rows.r[0].z = (**sfRdCamera)->m[0][2];
    m.rows.r[1].x = -(**sfRdCamera)->m[1][0];
    m.rows.r[1].y = (**sfRdCamera)->m[1][1];
    m.rows.r[1].z = -(**sfRdCamera)->m[1][2];
    m.rows.r[2].x = (**sfRdCamera)->m[2][0];
    m.rows.r[2].y = -(**sfRdCamera)->m[2][1];
    m.rows.r[2].z = (**sfRdCamera)->m[2][2];
    m.t.x = (**sfRdCamera)->t[0];
    m.t.y = 0u - (**sfRdCamera)->t[1];
    m.t.z = (**sfRdCamera)->t[2];
    m.rows.r[2].y = 0;
    m.rows.r[1].z = 0;
    m.rows.r[1].x = 0;
    m.rows.r[0].y = 0;
    m.rows.r[1].y = 0x1000;
    sfRdMatrixNormal(&m, &m);
    sfRdTranspose(&m, &m);
    m.t.x = m.t.x;
    m.t.y = m.t.y;
    m.t.z = m.t.z;
    sub_8003E2D4(&m);
    sfRdMul(&scale, &m, &m);
    base = sfRdBlips;
    for (i = 0; i < 6; i++) {
        box = &base[i];
        id = sfRdIds[i];
        if (id == -1) {
            SfRdPoly4 *p = box;

            if (box->link != 0) {
                if (box->color != 0x28503028) {
                    SfRdFadeBox(p);
                } else {
                    sfRdDeletePoly(sfRdWindow, box);
                }
            }
            continue;
        }
        obj = sfRdInfos[id].runtime;
        type = id == 666 ? 666 : sfRdModels[sfRdInfos[id].def].type;
        if ((type == 53 && !SfByte_80116976) || type == 76 || type == 92 ||
            (type == 101 && *(uint8_t *)&sfRdInfos[obj->id].flags == 0 &&
             (sfRdInfos[obj->id].flags & 0x3000) != 0x1000 && (sfRdInfos[obj->id].flags & 0x3000) != 0x2000)) {
            level = -1;
        } else {
            level = obj->target->threat & ~0xC000;
            if ((uint32_t)level > 0x1000) {
                level = (level > 0x1000) << 12;
            }
            if (obj->ctl->mode == 9 && level < 2744) {
                level = 2744;
            }
            if (obj->target->id != sfRdPlayerOffset) {
                level = 0;
            }
        }
        pos.vx = obj->move->x - (uint32_t)sfRdPlayer->move->x;
        pos.vy = obj->move->y - (uint32_t)sfRdPlayer->move->y;
        pos.vz = obj->move->z - (uint32_t)sfRdPlayer->move->z;
        sfRdApply(&m, &pos, &pos);
        sub_8003C0B0(i, &pos);
        if (type == 53 || type == 101) {
            sub_8003BE84(i, -1);
            sfRdLevels[i] = level;
        } else {
            sub_8003BE84(i, level);
        }
        SfWord_8011668C = EGSMathFIXMul(SfWord_8011668C, 0x1000 - level);
        if (box->link == 0) {
            sfRdAddPoly(sfRdWindow, box);
            box->color = 0x28FFFFFF;
            box->xy[0] = SfRdXYAdd(box->xy[0], 0xFFFEFFFE);
            box->xy[1] = SfRdXYAdd(box->xy[1], 0xFFFE0002);
            box->xy[2] = SfRdXYAdd(box->xy[2], 0x0002FFFE);
            box->xy[3] = SfRdXYAdd(box->xy[3], 0x00020002);
        }
    }
    if (SfByte_80116B7C && sfRdPlayer->target->id >= 0) {
        if (sfRdPlayerPoly.link == 0) {
            sfRdAddPoly(sfRdWindow, &sfRdPlayerPoly);
        }
    } else if (sfRdPlayerPoly.link != 0) {
        sfRdDeletePoly(sfRdWindow, &sfRdPlayerPoly);
    }
    if (sfRdViral != 0) {
        if (sfRdBomb.vx != 0 || sfRdBomb.vy != 0 || sfRdBomb.vz != 0) {
            pos.vx = sfRdBomb.vx - (uint32_t)sfRdPlayer->move->x;
            pos.vy = sfRdBomb.vy - (uint32_t)sfRdPlayer->move->y;
            pos.vz = sfRdBomb.vz - (uint32_t)sfRdPlayer->move->z;
            sfRdApply(&m, &pos, &pos);
            sub_8003CED0(&pos);
        } else {
            sub_8003CED0(0);
        }
    }
    sub_8003BD80();
}

/* 0x80097F98: team q9 face layout and codex130b corner writes.
 * FORCED: shaping_local offset is rebuilt before each vertex. The sole
 * caller at 0x80096B8C already reads actor->classification; retail's
 * later actor check does not make a null input valid. */
void *sub_80097F98(void *input)
{
    typedef struct { int32_t x, y, z, pad; } Position;
    typedef struct { int16_t x, y, z, pad; } Vertex;
    typedef struct {
        int32_t vertex_count;
        uint8_t *flags;
        Vertex *normal;
        Vertex normal_storage;
        Vertex *vertex[4];
    } FacePoly;
    typedef struct Face Face;
    struct Face {
        Face *previous, *next;
        FacePoly poly;
    };
    typedef struct { uint8_t bytes[184]; int32_t floor_y; } Movement;
    typedef struct {
        Position position;
        uint8_t bytes[392];
        Movement *movement;
    } ActorState;
    typedef struct { uint32_t flags, unknown; uint8_t type; } ActorClass;
    typedef struct { uint8_t bytes[40]; void *default_face; } ActorBounds;
    typedef struct {
        uint8_t bytes[8];
        ActorBounds *bounds;
        ActorState *state;
        ActorClass *classification;
    } Actor;
    extern Face sf_actor_face_scratch[1];
    extern Vertex sf_actor_face_vertices[][4];
    extern uint8_t sf_actor_face_flags[];
    Actor *actor = input;
    uint8_t type = actor->classification->type;
    Position origin;
    int32_t offset[3];
    int32_t i, n;

    if ((type != 4 && (actor->classification->flags & 0x00810000u) != 0x00800000u) ||
        type == 6 || !actor || !actor->state || !actor->state->movement)
        return actor->bounds->default_face;

    for (i = 0; i < 1; i++) {
        sf_actor_face_scratch[i].poly.vertex_count = 4;
        for (n = 0; n < 4; n++)
            sf_actor_face_scratch[i].poly.vertex[n] = &sf_actor_face_vertices[i][n];
        sf_actor_face_scratch[i].poly.normal = &sf_actor_face_scratch[i].poly.normal_storage;
        sf_actor_face_scratch[i].poly.flags = &sf_actor_face_flags[i];
        sf_actor_face_scratch[i].poly.normal->pad = 0;
        *sf_actor_face_scratch[i].poly.flags = 0;
        if (i - 1 >= 0)
            sf_actor_face_scratch[i].previous = &sf_actor_face_scratch[i - 1];
        else
            sf_actor_face_scratch[i].previous = 0;
        sf_actor_face_scratch[i].next = i + 1 < 1 ? &sf_actor_face_scratch[i + 1] : 0;
    }
    origin = actor->state->position;
    origin.y = actor->state->movement->floor_y;

#define SF_FACE_CORNER(index, dx, dz) \
    offset[0] = (dx); offset[1] = 0; offset[2] = (dz); \
    sf_actor_face_scratch[0].poly.vertex[index]->x = (uint32_t)origin.x + offset[0]; \
    sf_actor_face_scratch[0].poly.vertex[index]->y = origin.y + offset[1]; \
    sf_actor_face_scratch[0].poly.vertex[index]->z = (uint32_t)origin.z + offset[2]
    SF_FACE_CORNER(0, -256, -256);
    SF_FACE_CORNER(1, -256, 256);
    SF_FACE_CORNER(2, 256, 256);
    SF_FACE_CORNER(3, 256, -256);
#undef SF_FACE_CORNER

    sf_actor_face_scratch[0].poly.normal->x = 0;
    sf_actor_face_scratch[0].poly.normal->y = 4096;
    sf_actor_face_scratch[0].poly.normal->z = 0;
    return sf_actor_face_scratch;
}

/* 0x8003B320: Claude v57z4 and MrSapps/UnfilteredSyphon 8950f27
 * interface.c. FORCED: offset_arithmetic for the two icon strides,
 * shaping_local sprite/count and none, depth pointer expressions and
 * the 16-byte origin helper block (block_barrier). */
void InterfaceSetup(void)
{
    typedef struct SfIsVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfIsVec;
    typedef struct SfIsSprite { uint32_t w0; uint32_t w4; uint16_t w; uint16_t h; uint32_t w12; uint32_t w16; uint8_t r; uint8_t g; uint8_t b; uint8_t w23; uint32_t w24; uint32_t w28; uint32_t w32; uint32_t mode; uint32_t flags; } SfIsSprite;
    typedef struct SfIsTag { uint32_t addr; uint8_t r; uint8_t g; uint8_t b; uint8_t code; } SfIsTag;
    typedef struct SfIsF4 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy[4]; uint32_t pad; } SfIsF4;
    typedef struct SfIsF3 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy[3]; } SfIsF3;
    typedef struct SfIsG3 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy0; int32_t c1; int32_t xy1; int32_t c2; int32_t xy2; } SfIsG3;
    typedef struct SfIsG4 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy0; int32_t c1; int32_t xy1; int32_t c2; int32_t xy2; int32_t c3; int32_t xy3; uint32_t pad; } SfIsG4;
    typedef struct SfIsLine { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy[2]; } SfIsLine;
    typedef struct SfIsMulti { uint32_t w[3]; } SfIsMulti;
    typedef struct SfIsPoint { int16_t x; int16_t y; } SfIsPoint;
    extern const SfIsVec SfInterfaceCameraOrigin;
    extern uint8_t SfInterfaceCameraView[];
    extern SfIsSprite SfInterfaceBackdrop;
    extern SfIsG3 SfInterfaceChasePolyB;
    extern uint8_t SfWeaponRoundsText[];
    extern char SfWeaponRoundsFormat[];
    extern char SfWeaponRoundsBlank[];
    extern uint8_t SfRadarTextSprites[];
    extern SfIsF4 SfInterfaceBoxPolys[];
    extern const int32_t SfInterfaceBoxColors[];
    extern const SfIsPoint SfMeterOrigins[];
    extern SfIsF4 SfSniperBarPolys[];
    extern SfIsF3 SfSniperArrowPolys[];
    extern SfIsMulti SfWeaponIconMultis[];
    extern SfIsVec SfInterfaceChasePointer;
    extern SfIsVec mBombPosition;
    extern SfIsF4 SfRadarFramePolys[];
    extern SfIsG3 SfRadarCenterPoly;
    extern SfIsLine SfRadarLinePolys[];
    extern SfIsF4 SfRadarBlipPolys[];
    extern SfIsLine SfRadarLinePolysB[];
    extern SfIsF4 SfRadarNpcBlipPolys[];
    extern int16_t SfRadarNpcIds[];
    extern SfIsG4 SfRadarNpcArrowPolys[];
    extern int32_t SfRadarNpcWords[];
    extern SfIsF4 SfRadarPlayerPoly;
    extern SfIsG3 SfInterfaceChasePoly;
    extern char SfCountdownText[];
    extern SfIsLine SfRadarLinePolysC[];
    extern SfIsLine SfTargetCursorPolys[];
    extern long gMultiTextures[];
    extern int16_t SfHealthMeterRect[];
    extern int16_t SfHealthMeterClut[];
    extern int32_t SfViralRadarOn;
    extern void *gInterfaceWindow;
    extern int32_t SfRadarLineColor;
    extern int32_t SfRadarPolyColor;
    extern int32_t SfTargetCursorActive;
    extern int32_t SfCountdownTimer;
    extern int32_t SfCountdownStep;
    extern int32_t SfWeaponShownWeapon;
    extern uint16_t SfWeaponRoundsStringId;
    extern uint16_t SfCountdownTextId;
    extern uint16_t SfRadarTextIds[3];
    extern uint8_t SfInterfaceAnimating;
    extern int32_t SfWeaponSelectHoldCount;
    extern void isGetResolution(uint16_t *w, uint16_t *h) __asm__("EGSDeviceGraphicsGetResolution");
    extern void isCameraCreate(int32_t a, const SfIsVec *pos, int32_t b, void *view, int32_t c, int32_t d, int32_t e, void **out) __asm__("sub_800CB250");
    extern SfIsSprite *isSpriteGet(uint32_t id) __asm__("sf_ui_sprite_get");
    extern void isSuperSetXY(SfIsSprite *s, int32_t n, int32_t x, int32_t y) __asm__("SpriteSuperSetXY");
    extern void isMultiCreate(SfIsMulti *m, int32_t n, SfIsSprite *s) __asm__("sf_ui_multi_create");
    extern void isTransparency(SfIsSprite *s, int32_t mode) __asm__("EGSTextureSetSpriteTransparency");
    extern void isAddSprite(void *win, SfIsSprite *s) __asm__("EGSDisplayAddSprite");
    extern void isAddPoly(void *win, void *p) __asm__("EGSDisplayAddPoly");
    extern void isLineF(void *p, int32_t c, int32_t xy0, int32_t xy1) __asm__("EGSDisplayBuildLineF");
    extern void isPoly3F(void *p, int32_t c, int32_t xy0, int32_t xy1, int32_t xy2) __asm__("EGSDisplayBuildPoly3F");
    extern void isPoly4F(void *p, int32_t c, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3) __asm__("EGSDisplayBuildPoly4F");
    extern void isPoly3G(void *p, int32_t c0, int32_t xy0, int32_t xy1, int32_t xy2, int32_t c1, int32_t c2) __asm__("EGSDisplayBuildPoly3G");
    extern void isPoly4G(void *p, int32_t c0, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3, int32_t r, int32_t g, int32_t b) __asm__("EGSDisplayBuildPoly4G");
    extern void isSniperInit(void) __asm__("sub_8002F568");
    extern void isSpriteInitTemporary(void) __asm__("SpriteInitTemporary");
    extern void isTextInit(void *sprites, int32_t n) __asm__("sub_800848D4");
    extern uint16_t isTextAdd(char *fmt, void *sprites, int32_t x, int32_t y) __asm__("TextAddPersistentString");
    extern uint16_t isTextReplace(uint16_t id, char *text) __asm__("TextReplaceString");
    extern void isTextIntensity(uint16_t id, int32_t r, int32_t g, int32_t b) __asm__("TextSetStringIntensity");
    extern void isSetMode(int32_t mode) __asm__("InterfaceSetMode");
    extern void isRadarColors(int32_t poly, int32_t line, int32_t text) __asm__("InterfaceRadarSetColors");
    extern void isSetNpcCallback(void *cb) __asm__("InterfaceSetAddLevelSpecificNPCCallback");
    extern void isSetRadarRadius(int32_t r) __asm__("InterfaceSetRadarWorldRadius");
    extern void isPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern void isLoadImage(int16_t *rect, int16_t *pixels) __asm__("LoadImage");
#define SF_IS_OFF 0x04000400
#define SF_IS_SEMI(t) ((t)->code |= 2)
    SfIsVec pos;
    uint16_t w;
    uint16_t h;
    int32_t i, off, multi;
    int32_t j;
    int32_t n;
    SfIsSprite *spr;

    pos = SfInterfaceCameraOrigin;
    SfViralRadarOn = 0;
    SfInterfaceChasePointer.x = 0;
    SfInterfaceChasePointer.y = 0;
    SfInterfaceChasePointer.z = 0;
    mBombPosition.x = 0;
    mBombPosition.y = 0;
    mBombPosition.z = 0;
    isGetResolution(&w, &h);
    isCameraCreate(0, &pos, 1, SfInterfaceCameraView, 3, 3, 300, &gInterfaceWindow);
    ((uint16_t *)gInterfaceWindow)[3] |= 1;
    for (i = 1, multi = sizeof(SfIsMulti), off = sizeof(SfUiDescription); i < 23;
         multi += sizeof(SfIsMulti), i++, off += sizeof(SfUiDescription)) {
        const SfUiDescription *def;
        int32_t k;

        def = (const SfUiDescription *)((uint8_t *)sf_ui_descriptions + off);
        spr = isSpriteGet(def->sprite_id);
        n = def->count;
        isSuperSetXY(spr, n, 400, 400);
        isMultiCreate((SfIsMulti *)((uint8_t *)SfWeaponIconMultis + multi), n, spr);
        k = 0;
        if (n != 0) {
            SfIsSprite *s = spr;
            int32_t c = n;
            do {
                s[k].mode = 0;
                s[k].flags = 0;
            } while (++k < c);
        }
    }
    {
        SfIsSprite *bg = &SfInterfaceBackdrop;

        *bg = *isSpriteGet(0);
        bg->mode = 7;
        isTransparency(bg, 1);
        isAddSprite(gInterfaceWindow, bg);
        bg->h = 1;
        bg->w = 1;
    }
    for (i = 0; i < 2; i++) {
        isPoly4F(&SfRadarFramePolys[i], 0x503028, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
        (&SfRadarFramePolys[i])->depth = 3;
        SF_IS_SEMI(&SfRadarFramePolys[i].tag);
        SfRadarFramePolys[i].link = 0;
    }
    isPoly3G(&SfRadarCenterPoly, 0, 0x50FF67, SF_IS_OFF, SF_IS_OFF, 0x503028, 0x503028);
    SfRadarCenterPoly.depth = 4;
    SfRadarCenterPoly.link = 0;
    SF_IS_SEMI(&SfRadarCenterPoly.tag);
    for (i = 0; i < 5; i++) {
        isLineF(&SfRadarLinePolys[i], 0xE77E6B, SF_IS_OFF, SF_IS_OFF);
        (&SfRadarLinePolys[i])->depth = 2;
        SF_IS_SEMI(&SfRadarLinePolys[i].tag);
        SfRadarLinePolys[i].link = 0;
    }
    for (i = 0; i < 2; i++) {
        isPoly4F(&SfRadarBlipPolys[i], 0xE77E6B, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
        SfRadarBlipPolys[i].link = 0;
        SF_IS_SEMI(&SfRadarBlipPolys[i].tag);
    }
    SfRadarLineColor = 0xE77E6B;
    SfRadarPolyColor = 0x503028;
    for (i = 0; i < 4; i++) {
        isLineF(&SfRadarLinePolysB[i], 0xE77E6B, SF_IS_OFF, SF_IS_OFF);
        (&SfRadarLinePolysB[i])->depth = 2;
        SF_IS_SEMI(&SfRadarLinePolysB[i].tag);
        SfRadarLinePolysB[i].link = 0;
    }
    for (i = 0; i < 6; i++) {
        isPoly4F(&SfRadarNpcBlipPolys[i], 0, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
        SfRadarNpcBlipPolys[i].link = 0;
        SfRadarNpcIds[i] = -1;
        isPoly4G(&SfRadarNpcArrowPolys[i], 0x400040, 0, 0, 0, 0, 255, 255, 255);
        (&SfRadarNpcArrowPolys[i])->depth = 3;
        SF_IS_SEMI(&SfRadarNpcArrowPolys[i].tag);
        SfRadarNpcArrowPolys[i].link = 0;
        SfRadarNpcWords[i] = 0;
    }
    isPoly4F(&SfRadarPlayerPoly, 0xFFFFFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
    SfRadarPlayerPoly.depth = 1;
    SfRadarPlayerPoly.link = 0;
    isPoly3G(&SfInterfaceChasePoly, 0xFEC4C4, SfRdRadarOrigin(), 0, 0, 0x75583E, 0x75583E);

    SfInterfaceChasePoly.link = 0;
    isPoly3G(&SfInterfaceChasePolyB, 0xFEC4C4, 0, 0, 0, 0x75583E, 0x75583E);
    SfInterfaceChasePolyB.link = 0;
    SfTargetCursorActive = 0;
    isSniperInit();
    isSpriteInitTemporary();
    SfCountdownTimer = 0x7FFFFFFF;
    SfCountdownStep = 0x7FFFFFFF;
    SfWeaponShownWeapon = 0;
    isTextInit(SfWeaponRoundsText, 6);
    SfWeaponRoundsStringId = isTextAdd(SfWeaponRoundsFormat, SfWeaponRoundsText, 400, 400);
    SfWeaponRoundsStringId = isTextReplace(SfWeaponRoundsStringId, SfWeaponRoundsBlank);
    isTextIntensity(SfWeaponRoundsStringId, 208, 208, 208);
    SfCountdownTextId = 0xFFFF;
    isTextInit(SfCountdownText, 8);
    isTextInit(SfRadarTextSprites, 19);
    SfRadarTextIds[0] = 0xFFFF;
    SfRadarTextIds[1] = 0xFFFF;
    SfRadarTextIds[2] = 0xFFFF;
    for (i = 0; i < 4; i++) {
        const SfIsPoint *pt = &SfMeterOrigins[i];
        int32_t top = (uint16_t)pt->x | ((uint32_t)pt->y << 16);
        int32_t bottom = (uint16_t)pt->x | ((uint32_t)(pt->y + 4) << 16);

        isPoly4F(&SfInterfaceBoxPolys[i], SfInterfaceBoxColors[i], top, top, bottom, bottom);
        SF_IS_SEMI(&SfInterfaceBoxPolys[i].tag);
        (&SfInterfaceBoxPolys[i])->depth = 1;
        SfInterfaceBoxPolys[i].link = 0;
        isAddPoly(gInterfaceWindow, &SfInterfaceBoxPolys[i]);
        if (i > 0) {
            for (j = 0; j < 2; j++) {
                int32_t k = (i - 1) * 2 + j;
                SfIsLine *line = &SfRadarLinePolysC[k];

                isLineF(line, 0xE77E6B, SF_IS_OFF, SF_IS_OFF);
                /* Retail clears the outer index, not the line just built. */
                SfRadarLinePolysC[i].link = 0;
                isAddPoly(gInterfaceWindow, line);
                SF_IS_SEMI(&SfRadarLinePolysC[k].tag);
                line->depth = 0;
            }
        }
    }
    for (i = 0; i < 36; i++) {
        isLineF(&SfTargetCursorPolys[i], 0x106010, SF_IS_OFF, SF_IS_OFF);
        SF_IS_SEMI(&SfTargetCursorPolys[i].tag);
        SfTargetCursorPolys[i].link = 0;
    }
    for (i = 0; i < 26; i++) {
        isPoly4F(&SfSniperBarPolys[i], 0x40FF40, 0, 0, 0, 0);
        SfSniperBarPolys[i].link = 0;
    }
    for (i = 0; i < 2; i++) {
        isPoly3F(&SfSniperArrowPolys[i], 0x106010, 0, 0, 0);
        SfSniperArrowPolys[i].link = 0;
    }
    for (i = 45; i < 59; i++) {
        SfIsSprite *spr = isSpriteGet(i);

        isTransparency(isSpriteGet(i), 1);
        spr->b = 64;
        spr->g = 64;
        spr->r = 64;
        spr->flags = 0;
    }
    sf_ui_direction_first = 0;
    sf_ui_direction_second = (SfUiDirectionSprite *)isSpriteGet(51);
    isSetMode(0);
    SfInterfaceAnimating = 1;
    {
        int32_t none = -1;
        for (i = 7; i >= 0; i--) {
            gMultiTextures[i + 73] = none;
        }
    }
    isRadarColors(0x503028, 0xE77E6B, 0xD0D0D0);
    SfWeaponSelectHoldCount = -5;
    isSetNpcCallback(0);
    isSetRadarRadius(60);
    isPost(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    isLoadImage(SfHealthMeterRect, SfHealthMeterClut);
#undef SF_IS_OFF
#undef SF_IS_SEMI
}

/* 0x8007E314: AnimateProcess, team g14 and UnfilteredSyphon animate.c.
 * FORCED: scratch_call_asm for both pose calls, shaping_local pause and
 * comparison snapshots, duplicate_alias and offset_arithmetic for the
 * LOS output. The aim request begins at slot +12 and the point at +24. */
void AnimateProcess(uint8_t paused)
{
    extern AnimSlot SfAnimateSlots[];
    extern uint8_t SfAnimateAimRequests[];
    extern uint8_t sub_8007DFD4(void *slot);
    extern void sub_8007A49C(AnimSlot *slot);
    extern void sub_8007F650(AnimSlot *slot);
    extern void PlayerEdgeGrabWithLeftHand(uint8_t *gobj);
    int32_t i;
    AnimGobj *gobj;
    uint8_t action;
    int32_t p = paused;

    i = 0;
    do {
        AnimSlot *slot = &SfAnimateSlots[i];
        gobj = SfAnimateSlots[i].gobj;
        if (!SfAnimateSlots[i].active)
            continue;
        if (SfAnimateSlots[i].aimRequest) {
            if ((gobj->unk22 == 1 || gobj->unk22 == 2) && (gobj->anim->master->flags & 0x400000) &&
                !(gobj->anim->flags & 0x10) && gobj->runtime) {
                int32_t one = 1;
                if (SfAnimateSlots[i].unk14 == one) {
                    sfAn_LOSGetGobjLOSTestPoint((void *)SfAnimateSlots[i].aimPoint.vx,
                        (AnimVec *)((uintptr_t)SfAnimateAimRequests + 12 + i * sizeof(AnimSlot)));
                }
                if (sub_8007DFD4(slot) == one) {
                    if (SfAnimateSlots[i].mode == 0) {
                        if (p && !(SfAnimateSlots[i].gobj->state->flags & 0x20000)) {
                            sub_8007A49C(slot);
                            if (gobj->state->action == 8)
                                PlayerEdgeGrabWithLeftHand((uint8_t *)SfAnimateSlots[i].gobj);
                        }
                    } else {
                        SfAnimateSlots[i].unk00 = paused;
                        SF_SPAD_CALL1(sub_8007F650, slot);
                    }
                }
            }
        } else {
            action = gobj->state->action;
            if (action == 5 || action == 6 || action == 9)
                goto timers;
            if (SfAnimateSlots[i].mode == 0) {
                if (p)
                    sub_8007A49C(slot);
            } else {
                SfAnimateSlots[i].unk00 = paused;
                SF_SPAD_CALL1(sub_8007F650, slot);
            }
        }
timers:
        if (p)
            continue;
        if (SfAnimateSlots[i].aimRequest > 0)
            SfAnimateSlots[i].aimRequest--;
        if (SfAnimateSlots[i].recoilTime > 0)
            SfAnimateSlots[i].recoilTime--;
        if (SfAnimateSlots[i].hitTime > 0)
            SfAnimateSlots[i].hitTime--;
        SfAnimateSlots[i].recoil = 0;
        SfAnimateSlots[i].hit = 0;
        if (SfAnimateSlots[i].aimRequest == 0 &&
            (SfAnimateSlots[i].mode == 0 || (SfAnimateSlots[i].recoilTime == 0 && SfAnimateSlots[i].hitTime == 0))) {
            SfAnimateSlots[i].active = 0;
        }
    } while (++i < ANIM_SLOT_MAX);
}
#endif
