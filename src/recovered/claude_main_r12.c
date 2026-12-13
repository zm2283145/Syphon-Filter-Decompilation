/* Claude match-main round 12 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs), each started from its MrSapps/UnfilteredSyphon prototype counterpart. Kept in its own translation unit so
   block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80092834: iSaveCreateContinue (SF2/SF3 SYPHON.MAP name of the interrupt routine SaveCreateContinue queues; prototype save.c func_80090724, a static with no MAP entry). Stores the continue point: unless the mission failed or the player is dead it preserves the player, asserts the object/generator counts, records sector, orientation (column 2 of the player frame, y negated), position (reference Y + 0x69), the six objective words and the countdown (retail: a running countdown below 600 is raised to 600), then for every level object the alive bit and the object's message-41 save words (entries with data are kept), terminates the list, copies the generator flags, the weapon save info, the counts and the level data and sets the continue flag. Retail differs from the prototype in the assert line numbers and the countdown floor. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/save.c, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stub. */
#ifdef SF_PS1_MATCHING
void iSaveCreateContinue(void)
{
    typedef struct SfSrcObject { int16_t id; int16_t data0; int32_t data1; } SfSrcObject;
    typedef struct SfSrcData {
        uint8_t sector;
        int16_t objCount;
        int16_t savedObjCount;
        int16_t generatorCount;
        int32_t weapon;
        uint32_t weaponsAvailable;
        uint8_t weapons[26][4];
        uint32_t objectives[6];
        int32_t countdown;
        int32_t internalTimer;
        int32_t exeTick;
        int32_t orient[3];
        int32_t unkA8;
        int32_t position[4];
        uint16_t health;
        uint16_t armor;
        uint16_t generators[100];
        uint32_t objAlive[20];
        SfSrcObject objects[0x82];
        uint8_t weaponInfo[0xF0];
        int32_t levelData[1];
    } SfSrcData;
    typedef struct SfSrcHealth { uint8_t pad00[8]; int16_t health; } SfSrcHealth;
    typedef struct SfSrcFrame { int16_t m[3][3]; } SfSrcFrame;
    typedef struct SfSrcAnim { uint8_t pad00[12]; SfSrcFrame *frame; } SfSrcAnim;
    typedef struct SfSrcVec { int32_t vx, vy, vz, pad; } SfSrcVec;
    typedef struct SfSrcGobj { uint8_t pad00[8]; SfSrcAnim *anim; SfSrcVec *move; uint8_t pad10[8]; SfSrcHealth *healthInfo; } SfSrcGobj;
    typedef struct SfSrcObjectives { uint8_t pad00[0x10]; uint32_t bits[6]; } SfSrcObjectives;
    extern uint8_t gMissionFailed_ __asm__("SfByte_80116B24");
    extern SfSrcGobj *sfPlayer_ __asm__("gObjPlayer");
    extern SfSrcObjectives *sfObjectives_ __asm__("SfNpcObjectiveState");
    extern int32_t sfPlayerPreserve_(void) __asm__("SavePlayerPreserve");
    extern int32_t sfRefY_(SfSrcGobj *, int32_t) __asm__("FriendlyGobjGetReferenceY");
    extern int32_t sfCountdown_(void) __asm__("InterfaceCountdownGet");
    extern void sfWeaponSave_(uint8_t *) __asm__("WeaponGetSaveInfo");
    typedef struct SfSrcInfo { uint8_t pad00[0x34]; SfSrcGobj *runtime; uint8_t pad38[20]; } SfSrcInfo;
    extern uint8_t gContinueLevel_ __asm__("SfByte_801163B1");
    extern SfSrcData sfContinue_ __asm__("SfContinueData");
    extern const char sfSaveFile_[] __asm__("SfSaveSourceFile");
    extern SfSrcInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfObjCount_ __asm__("gLevelGameObjCount");
    extern int32_t gNPCGeneratorCount;
    typedef struct SfSrcLevData { uint8_t pad00[0x8C]; int32_t sector; } SfSrcLevData;
    extern SfSrcLevData *sfLevData_ __asm__("gLevData");
    extern int16_t sfSector_ __asm__("gGabeSector");
    extern uint32_t sfTick_ __asm__("gExeTick");
    extern uint16_t *sfGens_ __asm__("generatorInfo");
    extern int32_t gSaveLevelData[];
    extern int32_t sfPlayerRestore_(void) __asm__("SavePlayerRestore");
    extern void sfAssert_(int32_t, int32_t, const char *, int32_t) __asm__("EGSDebugAssert");
    extern void sfZoom_(int32_t *, int32_t *, int32_t) __asm__("TerrainZoomAndOrient");
    extern void sfCut_(void) __asm__("GameCameraRequestCutToBehind");
    extern void sfWeaponRestore_(uint8_t *) __asm__("WeaponRestoreSaveInfo");
    extern void sfPost_(uint8_t, uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("SysPostMessage");
    int16_t saved = 0;
    int32_t i;
    SfSrcGobj *obj;
    SfSrcObject *entry;

    if (gMissionFailed_ || sfPlayer_->healthInfo->health <= 0) {
        return;
    }
    sfPlayerPreserve_();
    if (sfObjCount_ >= 640) {
        sfAssert_(1, 0, sfSaveFile_, 351);
    }
    if (gNPCGeneratorCount >= 100) {
        sfAssert_(1, 0, sfSaveFile_, 352);
    }
    sfLevData_->sector = sfContinue_.sector = sfSector_;
    sfContinue_.orient[0] = sfPlayer_->anim->frame->m[0][2];
    sfContinue_.orient[1] = sfPlayer_->anim->frame->m[1][2];
    sfContinue_.orient[2] = sfPlayer_->anim->frame->m[2][2];
    sfContinue_.orient[1] = -sfContinue_.orient[1];
    *(SfSrcVec *)sfContinue_.position = *sfPlayer_->move;
    sfContinue_.position[1] = sfRefY_(sfPlayer_, 1) + 0x69;
    if (sfObjectives_ == NULL) {
        sfAssert_(1, 0, sfSaveFile_, 366);
    }
    sfContinue_.objectives[0] = sfObjectives_->bits[0];
    sfContinue_.objectives[1] = sfObjectives_->bits[1];
    sfContinue_.objectives[2] = sfObjectives_->bits[2];
    sfContinue_.objectives[3] = sfObjectives_->bits[3];
    sfContinue_.objectives[4] = sfObjectives_->bits[4];
    sfContinue_.objectives[5] = sfObjectives_->bits[5];
    sfContinue_.countdown = (int16_t)sfCountdown_();
    if (sfContinue_.countdown != 0 && sfContinue_.countdown < 600) {
        sfContinue_.countdown = 600;
    }
    sfContinue_.objects[saved].id = -1;
    sfContinue_.objects[saved].data0 = 0;
    sfContinue_.objects[saved].data1 = 0;
    for (i = 0; i < sfObjCount_; i++) {
        obj = sfInfo_[i].runtime;
        entry = &sfContinue_.objects[saved];
        if (saved >= 0x82) {
            sfAssert_(1, 0, sfSaveFile_, 397);
        }
        if (obj != NULL) {
            if (obj->healthInfo->health > 0) {
                SF_BIT_ARRAY_SET(sfContinue_.objAlive, i);
            } else {
                SF_BIT_ARRAY_CLEAR(sfContinue_.objAlive, i);
            }
        }
        sfPost_(0x29, 5, 0xFFFE, i, (int32_t)&entry->data1, (int32_t)&entry->data0, 0, 0);
        if (entry->data0 != 0 || entry->data1 != 0) {
            saved++;
            entry->id = i;
            entry = &sfContinue_.objects[saved];
            entry->data0 = 0;
            entry->data1 = 0;
        }
    }
    for (i = saved; i < 0x82 && sfContinue_.objects[i].id != -1; i++) {
        sfContinue_.objects[i].id = -1;
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        sfContinue_.generators[i] = sfGens_[i * 8];
    }
    sfWeaponSave_(sfContinue_.weaponInfo);
    sfContinue_.savedObjCount = saved;
    sfContinue_.objCount = sfObjCount_;
    sfContinue_.generatorCount = gNPCGeneratorCount;
    for (i = 0; i <= 0; i++) {
        sfContinue_.levelData[i] = gSaveLevelData[i];
    }
    gContinueLevel_ = 1;
}
#endif

/* 0x80092D3C: SaveRestoreContinue (prototype SIPHON.MAP name, save.c). Restores the continue point: restores the player, asserts the stored counts, sets the sector, zooms the terrain to the stored position/orientation, cuts the camera behind, restores the weapon info and tick, then per level object kills objects whose alive bit is clear and posts message 42 with the stored save words (or zero words), and copies back the generator flags and level data. Retail differs from the prototype only in the assert line numbers. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/save.c, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching. */
#ifdef SF_PS1_MATCHING
int32_t SaveRestoreContinue(void)
{
    typedef struct SfSrcObject { int16_t id; int16_t data0; int32_t data1; } SfSrcObject;
    typedef struct SfSrcData {
        uint8_t sector;
        int16_t objCount;
        int16_t savedObjCount;
        int16_t generatorCount;
        int32_t weapon;
        uint32_t weaponsAvailable;
        uint8_t weapons[26][4];
        uint32_t objectives[6];
        int32_t countdown;
        int32_t internalTimer;
        int32_t exeTick;
        int32_t orient[3];
        int32_t unkA8;
        int32_t position[4];
        uint16_t health;
        uint16_t armor;
        uint16_t generators[100];
        uint32_t objAlive[20];
        SfSrcObject objects[0x82];
        uint8_t weaponInfo[0xF0];
        int32_t levelData[1];
    } SfSrcData;
    typedef struct SfSrcHealth { uint8_t pad00[8]; int16_t health; } SfSrcHealth;
    typedef struct SfSrcGobj { uint8_t pad00[0x18]; SfSrcHealth *healthInfo; } SfSrcGobj;
    typedef struct SfSrcInfo { uint8_t pad00[0x34]; SfSrcGobj *runtime; uint8_t pad38[20]; } SfSrcInfo;
    extern uint8_t gContinueLevel_ __asm__("SfByte_801163B1");
    extern SfSrcData sfContinue_ __asm__("SfContinueData");
    extern const char sfSaveFile_[] __asm__("SfSaveSourceFile");
    extern SfSrcInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfObjCount_ __asm__("gLevelGameObjCount");
    extern int32_t gNPCGeneratorCount;
    typedef struct SfSrcLevData { uint8_t pad00[0x8C]; int32_t sector; } SfSrcLevData;
    extern SfSrcLevData *sfLevData_ __asm__("gLevData");
    extern int16_t sfSector_ __asm__("gGabeSector");
    extern uint32_t sfTick_ __asm__("gExeTick");
    extern uint16_t *sfGens_ __asm__("generatorInfo");
    extern int32_t gSaveLevelData[];
    extern int32_t sfPlayerRestore_(void) __asm__("SavePlayerRestore");
    extern void sfAssert_(int32_t, int32_t, const char *, int32_t) __asm__("EGSDebugAssert");
    extern void sfZoom_(int32_t *, int32_t *, int32_t) __asm__("TerrainZoomAndOrient");
    extern void sfCut_(void) __asm__("GameCameraRequestCutToBehind");
    extern void sfWeaponRestore_(uint8_t *) __asm__("WeaponRestoreSaveInfo");
    extern void sfPost_(uint8_t, uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("SysPostMessage");
    int32_t saved = 0;
    int32_t dummy = 0;
    int32_t i;
    SfSrcGobj *obj;
    SfSrcObject *entry;

    if (!gContinueLevel_) {
        return 0;
    }
    sfPlayerRestore_();
    if (sfContinue_.objCount != sfObjCount_) {
        sfAssert_(1, 0, sfSaveFile_, 0x201);
    }
    if (sfContinue_.generatorCount != gNPCGeneratorCount) {
        sfAssert_(1, 0, sfSaveFile_, 0x202);
    }
    sfSector_ = sfLevData_->sector = sfContinue_.sector;
    sfZoom_(sfContinue_.position, sfContinue_.orient, sfContinue_.sector);
    sfCut_();
    sfWeaponRestore_(sfContinue_.weaponInfo);
    sfTick_ = sfContinue_.exeTick;
    for (i = 0; i < sfObjCount_; i++) {
        obj = sfInfo_[i].runtime;
        if (obj != NULL) {
            if (!SF_BIT_ARRAY_TEST(sfContinue_.objAlive, i)) {
                obj->healthInfo->health = -1;
            }
        }
        entry = &sfContinue_.objects[saved];
        if (entry->id == i) {
            if (saved >= sfContinue_.savedObjCount) {
                sfAssert_(1, 0, sfSaveFile_, 0x223);
            }
            sfPost_(0x2A, 5, 0xFFFE, entry->id, (int32_t)&entry->data1, (int32_t)&entry->data0, 0, 0);
            saved++;
        } else {
            sfPost_(0x2A, 5, 0xFFFE, i, (int32_t)&dummy, (int32_t)&dummy, 0, 0);
        }
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        sfGens_[i * 8] = sfContinue_.generators[i];
    }
    for (i = 0; i <= 0; i++) {
        gSaveLevelData[i] = sfContinue_.levelData[i];
    }
    return 1;
}
#endif

/* FORCED: shaping_local (publisher classification, round 8) - the per-component store goes through the AUTHORED static inline
   SfTcClampAxis (include/sf/main_a_inline.h), which has no evidence in the original program; it only reproduces retail's
   cursor reloads (plain stores: 67/97). The row is counted as forced C, not clean. */
/* 0x8003F4B0: sub_8003F4B0 (prototype interface.c func_8003FA60, a static with no MAP entry; called by the target cursor update). Keeps a target cursor point within 320 units of the cursor position: when SquareRoot0 of the offset is larger it scales each component back to 320 along the same direction. Same as the prototype. FORCED (shaping_local, see the note above); the per-component store is a small authored static inline helper (SfTcClampAxis, include/sf/main_a_inline.h), as the stores through a pointer parameter give the retail order (plain member stores let gcc interleave the cursor reloads: 67/97). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_8003F4B0(SfTcVec *pos)
{
    extern int16_t sfCursorX_ __asm__("mTargetCursorPosition");
    extern int16_t sfCursorY_ __asm__("SfHalf_801169EA");
    extern int16_t sfCursorZ_ __asm__("SfHalf_801169EC");
    extern int32_t sfSqrt_(int32_t) __asm__("SquareRoot0");
    int32_t dx = pos->vx - sfCursorX_;
    int32_t dy = pos->vy - sfCursorY_;
    int32_t dz = pos->vz - sfCursorZ_;
    int32_t dist = sfSqrt_(dx * dx + dy * dy + dz * dz);

    if (dist > 320) {
        SfTcClampAxis(&pos->vx, sfCursorX_, dx, dist);
        SfTcClampAxis(&pos->vy, sfCursorY_, dy, dist);
        SfTcClampAxis(&pos->vz, sfCursorZ_, dz, dist);
    }
}
#endif

/* 0x8008E5D4: sub_8008E5D4 (prototype pickup.c func_8008C3A4, a static with no MAP entry). Walks an elevator object's reference chain: a type-14 link triggers the end of level (sub_80017698(0), returns 1); other links except type 34 count as floors (three or more, a missing runtime or a different npcState end the walk with 0). Same as the prototype; the end-of-level exit is written before the loop (goto), as in the original layout. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/pickup.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t sub_8008E5D4(SfFlGobj *obj)
{
    extern SfFlInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern SfFlModel *sfModel_ __asm__("gameObjectsModelInfo");
    extern void sub_80017698(int32_t);
    int16_t floors = 1;
    uint16_t ref = obj->id;
    SfFlGobj *rt;
    int16_t type;

    goto start;
eol:
    sub_80017698(0);
    return 1;
start:
    while ((int16_t)(ref = sfInfo_[(int16_t)ref].refId) != -1) {
        type = (int16_t)ref != 666 ? sfModel_[sfInfo_[(int16_t)ref].modelIndex].type : 666;
        if (type == 0xE) goto eol;
        if (type != 0x22) {
            if (++floors >= 3) {
                return 0;
            }
            rt = sfInfo_[(int16_t)ref].runtime;
            if (rt == NULL || rt->npcState != obj->npcState) {
                return 0;
            }
        }
    }
    return 0;
}
#endif

/* 0x8008F8B0: sub_8008F8B0 (prototype pickup.c func_8008C534, a static with no MAP entry). Elevator arrival: reads the object position (unused, as in the prototype), plays songs 0x15 and 0x11 on the object, sets flag bit 3 and hands the object and type to sub_8008F964. Same as the prototype. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/pickup.c, used with the author's permission) as orientation. PS1-only: host builds keep their stub. */
#ifdef SF_PS1_MATCHING
void sub_8008F8B0(SfPkGobj *obj, int32_t type)
{
    extern void sfPlaySong_(int32_t, int32_t, int32_t, int32_t) __asm__("SysPlaySong");
    extern void sub_8008F964(SfPkGobj *obj, int32_t type);
    SfPkVec pos;

    pos.vx = obj->anim->frame->pos[0];
    pos.vy = obj->anim->frame->pos[1];
    pos.vz = obj->anim->frame->pos[2];
    pos.vy = -pos.vy;
    sfPlaySong_(0, 0x15, (int32_t)obj, 0);
    sfPlaySong_(0, 0x11, (int32_t)obj, 0);
    obj->flags0 |= 8;
    sub_8008F964(obj, type);
}
#endif

/* 0x800937DC: sub_800937DC (prototype shadow.c func_800915DC, a static with no MAP entry). Shadow intensity of an object whose model has flag 0x400000: the largest bounding box extent / 16 clamped to 0..255 into the three colour bytes (returns 1), else 0. Same as the prototype (its MAX/MIN macros). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/shadow.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800937DC(SfShObj *obj, uint8_t *rgb)
{
    SfShBox *box;
    int32_t level;
    int32_t c;

    if (obj->anim->model->flags & 0x400000) {
        box = obj->anim->box;
        level = SF_SHADOW_MAX3(box->x, box->y, box->z);
        level /= 16;
        c = SF_SHADOW_MAX(SF_SHADOW_MIN(level, 255), 0);
        rgb[2] = c;
        rgb[1] = c;
        rgb[0] = c;
        return 1;
    }
    return 0;
}
#endif

/* 0x8006D708: sub_8006D708 (prototype collision.c func_8006D9F4, a static with no MAP entry). Per-frame update of a pushing/held collision object: refreshes the collision state (sub_8006DAE0, sub_8006DDEC), runs the detector motion of the current (in mode 3) and secondary detectors, updates velocity and (retail: only when the anim flag 2 is set) movement, re-selects the push detector in mode 3, then offsets the active detector (SfCdActiveDetector: the grab detector, else the current one) by the object position/delta and, for the grab detector, collects contacts with sub_80096A90 and applies the push correction. Retail differs from the prototype in the callee split, the movement-update condition and the contact routine. Clean C (the prototype's never-set blocked flag stays). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/collision.c, used with the author's permission) as orientation. PS1-only: host builds keep their stub. */
#ifdef SF_PS1_MATCHING
int32_t sub_8006D708(SfCdGobj *obj)
{
    extern void sub_8006DAE0(SfCdGobj *);
    extern void sub_8006DDEC(SfCdGobj *, int32_t);
    extern void sfDetMotion_(SfCdGobj *, int32_t, SfCdDet *, void *, int32_t, SfCdVec *) __asm__("CollisionPhysicsGobj_DetectorMotion");
    extern void sfUpdVel_(SfCdGobj *, int32_t, int32_t) __asm__("MovementGobjUpdateVelocity");
    extern void sfUpdMove_(SfCdGobj *, int32_t, int32_t) __asm__("MovementGobjUpdateMovement");
    extern void sfSetPush_(SfCdGobj *, int32_t) __asm__("SfSelectLinkedEntry");
    extern void sub_80096A90(SfCdGobj *, SfCdDet *, int32_t, void *, int32_t *);
    SfCdVec pos;
    SfCdVec delta;
    SfCdInfo *info;
    SfCdDet *det;
    SfCdDet *cur;
    uint8_t blocked = 0;

    info = obj->move->coll;
    sub_8006DAE0(obj);
    sub_8006DDEC(obj, 1);
    det = info->unk20;
    if (det != NULL && obj->move->coll->mode == 3) {
        sfDetMotion_(obj, 0, det, det->records, det->unk16C, &info->unk3C);
    }
    det = info->unk30;
    if (det != NULL) {
        sfDetMotion_(obj, 0, det, det->records, det->unk16C, &info->unk3C);
    }
    sfUpdVel_(obj, 1, 0);
    if (obj->anim->flags0A & 2) {
        sfUpdMove_(obj, 1, 0);
    }
    if (obj->move->coll->mode == 3) {
        if (info->push == NULL) {
            sfSetPush_(obj, -1);
        }
        info->unk20 = info->push;
        sfSetPush_(obj, 0);
    }
    sub_8006DDEC(obj, 0);
    pos = obj->move->curPos;
    delta = obj->move->nextDelta;
    det = SfCdActiveDetector(info);
    cur = info->unk20;
    if (det != NULL) {
        det->unk13C.vx = pos.vx + det->curPos.vx;
        det->unk13C.vy = pos.vy + det->curPos.vy;
        det->unk13C.vz = pos.vz + det->curPos.vz;
        det->unk14C.vx = delta.vx + det->nextDelta.vx;
        det->unk14C.vy = delta.vy + det->nextDelta.vy;
        det->unk14C.vz = delta.vz + det->nextDelta.vz;
        det->unk15C.vx = 0;
        det->unk15C.vy = 0;
        det->unk15C.vz = 0;
        if (det != info->hold) {
            det->unk16C = 0;
            cur->unk16C = 0;
        } else {
            sub_80096A90(obj, det, 0x7FFFFFFF, cur->records, &cur->unk16C);
        }
        if (cur->unk16C != 0 && !blocked) {
            delta.vx += det->unk15C.vx;
            delta.vy += det->unk15C.vy;
            delta.vz += det->unk15C.vz;
            obj->move->nextDelta = delta;
        }
    }
    return 1;
}
#endif

/* 0x8006ED44: sub_8006ED44 (prototype collision.c func_8006EABC, a static with no MAP entry). Grab mode update: refreshes the collision state, places the grab detector at the object, ends the grab after its duration (sub_8006EC64) and otherwise (retail additions) calls the grab callback on the first tick, records the grabbed bone position as target and start once, adds the frame-transformed offset, optionally follows a moving target through sub_8006E6A8, moves the start point toward the target (halved while the CAS action is 8, else clipped to length 11) and pushes the object by 3/4 of the remaining bone offset; the tick count saturates. Retail differs from the prototype in these additions (the prototype adds the clipped delta directly). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/collision.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t sub_8006ED44(SfGbGobj *obj)
{
    extern void sub_8006DAE0(SfGbGobj *);
    extern void sub_8006DDEC(SfGbGobj *, int32_t);
    extern int32_t sub_8006EC64(SfGbGobj *, SfGbGrab *);
    extern void sub_8006E6A8(SfGbGobj *, int32_t, int32_t, SfGbVec *, SfGbVec *, SfGbVec *, int32_t, int32_t, SfGbVec *);
    extern void sfBasicReset_(void *, void *) __asm__("MovementBasicInfoReset");
    extern void sfFrameVec_(SfGbVec *, SfGbFrame *, void *, SfGbVec *) __asm__("EGSFrameTransformVector");
    extern void sfClip_(SfGbVec *, int32_t, SfGbVec *) __asm__("EGSMathINT_VectorClipToLength");
    SfGbVec fpos;
    SfGbVec off;
    SfGbVec t;
    SfGbVec r;
    SfGbVec d;
    SfGbVec e;
    SfGbFrame *frame;
    SfGbGrab *grab;

    if (obj == NULL || obj->move == NULL) {
        return 0;
    }
    if (obj->move->coll == NULL) {
        return 0;
    }
    sub_8006DAE0(obj);
    sub_8006DDEC(obj, 1);
    sub_8006DDEC(obj, 0);
    obj->move->coll->hold->unk13C.vx = obj->move->curPos.vx + obj->move->coll->hold->curPos.vx;
    obj->move->coll->hold->unk13C.vy = obj->move->curPos.vy + obj->move->coll->hold->curPos.vy;
    obj->move->coll->hold->unk13C.vz = obj->move->curPos.vz + obj->move->coll->hold->curPos.vz;
    grab = obj->move->coll->grab;
    if (grab == NULL) {
        return 0;
    }
    if (grab->duration >= 0 && grab->ticks >= grab->duration) {
        sub_8006EC64(obj, NULL);
        return 1;
    }
    if (grab->ticks == 0 && grab->callback != NULL) {
        grab->callback(obj, grab->arg);
    }
    sfBasicReset_(obj->move, NULL);
    sfBasicReset_(obj->move->rotation, NULL);
    frame = obj->anim->frames[grab->bone];
    fpos.vx = frame->pos[0];
    fpos.vy = frame->pos[1];
    fpos.vz = frame->pos[2];
    fpos.vy = -fpos.vy;
    if (grab->ticks == 0 && !grab->keepTarget) {
        grab->target = fpos;
        grab->keepTarget = 1;
        grab->start = fpos;
    }
    if (grab->offset.vx != 0 || grab->offset.vy != 0 || grab->offset.vz != 0) {
        sfFrameVec_(&grab->offset, frame, NULL, &off);
        grab->target.vx += off.vx;
        grab->target.vy += off.vy;
        grab->target.vz += off.vz;
    }
    if (grab->follow) {
        t.vx = grab->target.vx - fpos.vx;
        t.vy = grab->target.vy - fpos.vy;
        t.vz = grab->target.vz - fpos.vz;
        sub_8006E6A8(obj, 32, 4, &t, &obj->move->aux->a, &obj->move->aux->b, 0, 0, &r);
        grab->target.vx += r.vx;
        grab->target.vy += r.vy;
        grab->target.vz += r.vz;
    }
    d.vx = grab->target.vx - grab->start.vx;
    d.vy = grab->target.vy - grab->start.vy;
    d.vz = grab->target.vz - grab->start.vz;
    if (obj->cas->active == 8) {
        d.vx = SF_GB_HALVE(d.vx);
        d.vy = SF_GB_HALVE(d.vy);
        d.vz = SF_GB_HALVE(d.vz);
    } else {
        sfClip_(&d, 11, &d);
    }
    grab->start.vx += d.vx;
    grab->start.vy += d.vy;
    grab->start.vz += d.vz;
    e.vx = grab->start.vx - fpos.vx;
    e.vy = grab->start.vy - fpos.vy;
    e.vz = grab->start.vz - fpos.vz;
    e.vx *= 0xC00;
    e.vy *= 0xC00;
    e.vz *= 0xC00;
    obj->move->nextDelta.vx += e.vx;
    obj->move->nextDelta.vy += e.vy;
    obj->move->nextDelta.vz += e.vz;
    if (grab->ticks < 0x7FFFFFFF) {
        grab->ticks++;
    }
    return 1;
}
#endif

/* 0x80031488: sub_80031488 (prototype target.c func_80031F6C, a static with no MAP entry). Aim/facing score of a target pair: the angle between the shooter's heading and the bearing to the target (folded to 0..0x800; NPC shooters report it to NPCPickAimer); for the player the angle score (bonus inside 0x71, penalty past 0x400, -3000 past 0x4B0 with a kind-2 weapon); otherwise the facing score (-5000 for the radio-silenced player target, from the head-to-head bearing when the target's CAS flag 8 is set, else 0). Retail differs from the prototype in taking the target position from its frame and in testing the CAS pointer before its flags. The weapon lookup is the prototype ACT_WEAPON macro written out. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/target.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_80031488(SfAvGobj *rt)
{
    extern SfAvInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfPlayer_ __asm__("gPlayerOffset");
    extern int32_t sfCurWeapon_ __asm__("gCurrentWeapon");
    extern uint8_t sfRadio_ __asm__("gPlayerRadioFlag");
    extern SfAvWeapon sfWeapons_[] __asm__("gWeaponInfo");
    extern int32_t sfAtan2_(int32_t, int32_t) __asm__("ratan2");
    extern void sfPickAimer_(int16_t, int32_t) __asm__("NPCPickAimer");
    SfAvTarget *target = rt->target;
    SfAvGobj *other = sfInfo_[target->targetId].runtime;
    SfAvVec otherPos;
    SfAvVec myPos;
    SfAvVec diff;
    SfAvVec fwd;
    SfAvFrame *frame;
    int32_t heading;
    int32_t bearing;
    int32_t angle;
    int32_t score = 0;

    frame = rt->anim->frame;
    myPos = rt->move->pos;
    otherPos.vx = other->anim->frame->t[0];
    otherPos.vy = other->anim->frame->t[1];
    otherPos.vz = other->anim->frame->t[2];
    otherPos.vy = -otherPos.vy;
    fwd.vx = frame->m[0][2];
    fwd.vy = frame->m[1][2];
    fwd.vz = frame->m[2][2];
    fwd.vy = -fwd.vy;
    heading = sfAtan2_(fwd.vz, fwd.vx);
    diff.vz = otherPos.vz - myPos.vz;
    diff.vx = otherPos.vx - myPos.vx;
    diff.vy = otherPos.vy - myPos.vy;
    bearing = sfAtan2_(diff.vz, diff.vx);
    angle = heading - bearing;
    if (angle < 0) {
        angle += 0x1000;
    }
    if (angle > 0x800) {
        angle = 0x1000 - angle;
    }
    if (rt->npcState == 2) {
        sfPickAimer_(rt->id, angle);
    }
    if (rt->id == sfPlayer_) {
        if (angle < 0x71) {
            score = (0x71 - angle) >> 1;
        } else if (angle > 0x400) {
            score = (0x400 - angle) >> 5;
        }
        if (sfWeapons_[rt->id != sfPlayer_
                ? (sfInfo_[rt->id].w.weapon ? sfInfo_[rt->id].w.weapon
                    : (sfInfo_[rt->id].w.flags & 0x3000) == 0x1000 ? 19
                    : (sfInfo_[rt->id].w.flags & 0x3000) == 0x2000 ? 20
                    : 0)
                : sfCurWeapon_].kind == 2 && angle > 0x4B0) {
            score = -3000;
        }
        target->angleScore = score;
    } else if (sfRadio_ && other->id == sfPlayer_) {
        target->facing = -5000;
    } else if (other->cas != NULL && (other->cas->flags & 8)) {
        SfAvVec b;
        SfAvVec a;
        SfAvVec d;

        a = other->move->head;
        b = rt->move->head;
        d.vz = a.vz - b.vz;
        d.vx = a.vx - b.vx;
        d.vy = a.vy - b.vy;
        angle = bearing - sfAtan2_(d.vz, d.vx);
        if (angle < 0) {
            angle += 0x1000;
        }
        if (angle > 0x800) {
            angle = 0x1000 - angle;
        }
        if (angle > 0x400) {
            angle = 0x800 - angle;
        }
        score = -((angle * 120) >> 11);
        target->facing = score;
    } else {
        target->facing = 0;
    }
}
#endif
