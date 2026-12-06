/* Claude match-main round 1 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with counterpart_matches.c. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#endif

/* 0x8006784C: iDamageShowParticle (prototype MAP name; counterpart 0x80066DB4 in the Nov 11 1998 prototype).
   Impact effects and sounds of a hit by surface kind (jump table 0x800120D4, kinds 1..24). Retail differs from
   the prototype: kind 1 without a target shows a reversed-normal gobj hit, kind 17 shares the ceiling-glass path,
   unbreakable (armor 0x7FFF) ceiling glass shows a wall hit, wall glass always plays its sound (as the player
   when there is no shooter), wood/snow sounds are randomly thinned, kind 9 also handles NPC state 7, kind 23
   plays a random flak sound, and kind 10 picks song 28 for class-114 objects. Reconstructed from US retail with
   MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void iDamageShowParticle(int32_t id, int32_t gobjp, int32_t kind, int32_t *pos, int32_t *normalp)
{
    typedef struct SfIdsVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfIdsVec;
    typedef struct SfIdsSeg {
        SfIdsVec p0;
        SfIdsVec p1;
    } SfIdsSeg;
    typedef struct SfIdsBox {
        SfIdsVec origin;
        SfIdsVec axis[3];
    } SfIdsBox;
    typedef struct SfIdsFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfIdsFrame;
    typedef struct SfIdsAnim {
        uint8_t pad00[12];
        SfIdsFrame *frame;
        uint8_t pad10[8];
        SfIdsFrame **frames;
    } SfIdsAnim;
    typedef struct SfIdsHealth {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
        uint8_t pad0a[2];
        int16_t pending;
    } SfIdsHealth;
    typedef struct SfIdsGobj {
        uint8_t pad00;
        uint8_t flags1;
        int16_t id;
        uint8_t pad04[4];
        SfIdsAnim *anim;
        uint8_t pad0c[12];
        SfIdsHealth *health;
        uint8_t pad1c[6];
        uint8_t npcState;
    } SfIdsGobj;
    typedef struct SfIdsInfo {
        uint32_t definition;
        uint8_t pad04[32];
        uint32_t flags24;
        uint8_t pad28[12];
        SfIdsGobj *runtime;
        uint8_t pad38[20];
    } SfIdsInfo;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
    extern uint32_t gSniperMode;
    extern int32_t gSniperBonesHit;
    extern int32_t gCurrentWeapon[];
    extern uint8_t gPlayerOnFireFlag;
    extern int rand(void);
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern void SysPlaySong(int32_t song, int32_t channel, void *gobj, int32_t *pos);
    extern uint8_t *ParticleHitGobj(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal);
    extern int32_t WhichBoneIsHit(SfIdsAnim *anim, SfIdsVec *dir, int32_t **bones, int32_t *count);
    extern int32_t EGSDisplayRegisterHMDDamage(void *anim, int32_t bone, int32_t *in, int32_t *out, uint8_t byVertex);
    extern uint8_t *ParticleHitFlakJacket(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal);
    extern void ParticleSparkShowerTime(void *pos, int32_t size, int32_t color, int32_t count);
    extern void ParticleHitWall(int32_t id, int32_t *pos, SfIdsVec *normal, uint32_t color);
    extern void ParticleWood(int32_t id, int32_t *pos, SfIdsVec *normal, uint32_t color);
    extern void ParticleHitSnow(int32_t id, int32_t *pos, uint32_t color);
    extern void ParticleHitWallChopper(int32_t id, int32_t *pos, SfIdsVec *normal, uint32_t color);
    extern void ParticleHitChopper(int32_t id, int32_t *pos, SfIdsVec *normal);
    extern void ParticleGlassPaneCeiling(int32_t id, int32_t gobjId, SfIdsVec *min, SfIdsVec *max);
    extern uint8_t *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir);
    extern void iDamageShowParticleGlassSpark(int32_t id, int32_t *pos, SfIdsVec *normal);
    extern void ParticleGlassPoint(int32_t id, int32_t gobjId, SfIdsVec *point);
    extern void ParticleSparkSphere(int32_t *pos, uint32_t color);
    extern void ParticleExplosion(int32_t id, int32_t *pos, SfIdsVec *normal, int32_t size, int32_t count);
#define SF_IDS_INFO ((SfIdsInfo *)(void *)gameObjectsInfo)
#define SF_IDS_WEAPON(info) (*(uint8_t *)&(info)->flags24)
#define SF_IDS_NPC_WEAPON(info)                                                       \
    (SF_IDS_WEAPON(info) != 0 ? SF_IDS_WEAPON(info)                                   \
     : ((info)->flags24 & 0x3000) != 0x1000 ? (((info)->flags24 & 0x3000) == 0x2000 ? 0x14 : 0) \
                                            : 0x13)
#define SF_IDS_TYPE_IS(id, t) ((id) != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == (t))
#define SF_IDS_BREAKS(g) ((g)->health->health > 0 && !((g)->flags1 & 0x80) && (g)->health->pending >= (g)->health->armor)
#define gobj ((SfIdsGobj *)(void *)(uintptr_t)gobjp)
#define normal ((SfIdsVec *)(void *)normalp)
    SfIdsVec back;
    SfIdsVec bonePos;
    SfIdsSeg seg;
    SfIdsVec dir;
    SfIdsGobj *shooter;
    uint16_t weapon;
    int32_t *bones;
    int32_t count;
    int32_t bone;
    int32_t i;
    switch (kind) {
    case 1:
        if (gobj == NULL) {
            back.x = -normal->x;
            back.y = -normal->y;
            back.z = -normal->z;
            ParticleHitGobj(id, -1, pos, &back.x);
            break;
        }
        if (gSniperMode == 0) {
            if (id < 0) {
                break;
            }
            shooter = SF_IDS_INFO[id].runtime;
            weapon = id != gPlayerOffset ? SF_IDS_NPC_WEAPON(&SF_IDS_INFO[shooter->id]) : gCurrentWeapon[0];
            seg.p1.x = shooter->anim->frame->x;
            seg.p1.y = shooter->anim->frame->y;
            seg.p1.z = shooter->anim->frame->z;
            seg.p1.y = -seg.p1.y;
            seg.p0.x = gobj->anim->frame->x;
            seg.p0.y = gobj->anim->frame->y;
            seg.p0.z = gobj->anim->frame->z;
            seg.p0.y = -seg.p0.y;
            dir.x = seg.p0.x - seg.p1.x;
            dir.y = seg.p0.y - seg.p1.y;
            dir.z = seg.p0.z - seg.p1.z;
            bone = WhichBoneIsHit(gobj->anim, &dir, &bones, &count);
            bonePos.x = gobj->anim->frames[bone]->x;
            bonePos.y = gobj->anim->frames[bone]->y;
            bonePos.z = gobj->anim->frames[bone]->z;
            bonePos.y = -bonePos.y;
            if ((uint16_t)(weapon - 6) < 2) {
                for (i = 0; i < count; i++) {
                    EGSDisplayRegisterHMDDamage(gobj->anim, bones[i], &dir.x, &bonePos.x, 0);
                }
            } else {
                EGSDisplayRegisterHMDDamage(gobj->anim, bone, &dir.x, &bonePos.x, 0);
            }
            ParticleHitGobj(id, gobj->id, &bonePos.x, &normal->x);
        } else {
            SfIdsVec line;
            int32_t bits;
            SfIdsGobj *sniper;

            if (id < 0) {
                break;
            }
            sniper = SF_IDS_INFO[id].runtime;
            seg.p1.x = sniper->anim->frame->x;
            seg.p1.y = sniper->anim->frame->y;
            seg.p1.z = sniper->anim->frame->z;
            seg.p1.y = -seg.p1.y;
            seg.p0.x = gobj->anim->frame->x;
            seg.p0.y = gobj->anim->frame->y;
            seg.p0.z = gobj->anim->frame->z;
            seg.p0.y = -seg.p0.y;
            line.x = seg.p0.x - seg.p1.x;
            line.y = seg.p0.y - seg.p1.y;
            line.z = seg.p0.z - seg.p1.z;
            bits = gSniperBonesHit;
            for (i = 0; i < 15; i++) {
                if (bits & 1) {
                    EGSDisplayRegisterHMDDamage(gobj->anim, i, &line.x, pos, 1);
                }
                bits >>= 1;
            }
            ParticleHitGobj(id, gobj->id, pos, &normal->x);
        }
        break;
    case 23:
        NPCSoundGobj(1, id, pos, 0x640);
        if (gobj->id != gPlayerOffset || !gPlayerOnFireFlag) {
            SysPlaySong(2, rand() % 4 + 19, 0, pos);
        }
        ParticleHitFlakJacket(id, gobj->id, pos, &normal->x);
        break;
    case 4:
        if (id == -1) {
            break;
        }
        if (gobj == NULL || gobj->health->health > 0) {
            NPCSoundGobj(1, id, pos, 0x1E0);
            ParticleSparkShowerTime(pos, 0x40, 0xFFFF, (rand() & 7) + 4);
            SysPlaySong(2, rand() % 4, 0, pos);
            break;
        }
        /* fallthrough */
    case 2:
    case 7:
    case 15:
    default:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitWall(id, pos, normal, 0xC0FFFF);
        SysPlaySong(2, rand() % 4, 0, pos);
        break;
    case 11:
    case 14:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleWood(id, pos, normal, 0x3C3232);
        if (id == gPlayerOffset || (rand() & 1)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 13:
    case 20:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleWood(id, pos, normal, 0x20303C);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 3:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitSnow(id, pos, 0x808080);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 19:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitSnow(id, pos, 0x80);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 9:
        if (id == -1) {
            break;
        }
        if (gobj == NULL || (gobj->npcState != 7 && gobj->npcState != 8)) {
            ParticleHitWallChopper(id, pos, normal, 0xEAF7);
            NPCSoundGobj(1, id, pos, 0x3E80);
            SysPlaySong(2, rand() % 4, 0, pos);
        } else {
            if (gobj->npcState == 8) {
                ParticleHitChopper(id, pos, normal);
                NPCSoundGobj(1, id, pos, 0x1900);
            } else {
                ParticleHitWall(id, pos, normal, 0xC0FFFF);
                NPCSoundGobj(1, id, pos, 0x640);
            }
            SysPlaySong(2, rand() % 4 + 12, 0, pos);
        }
        break;    case 17:
        if (gobj == NULL) {
            break;
        }
        /* fallthrough */
    case 5:
        if (gobj == NULL) {
            break;
        }
        if (gobj->health->armor == 0x7FFF) {
            ParticleHitWall(id, pos, normal, 0xC0FFFF);
            SysPlaySong(1, 0x11, 0, pos);
            break;
        }
        if (SF_IDS_BREAKS(gobj)) {
            SfIdsVec corners[4];
            SfIdsBox box;

            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0xC80);
            }
            EGSCollideGetTransformedBox((uint8_t *)gobj->anim, 0, &box);
            corners[0] = box.origin;
            corners[1].x = box.origin.x + box.axis[0].x;
            corners[1].y = box.origin.y + box.axis[0].y;
            corners[1].z = box.origin.z + box.axis[0].z;
            corners[2].x = box.origin.x + box.axis[2].x;
            corners[2].y = box.origin.y + box.axis[2].y;
            corners[2].z = box.origin.z + box.axis[2].z;
            corners[3].x = box.axis[0].x + corners[2].x;
            corners[3].y = box.axis[0].y + corners[2].y;
            corners[3].z = box.axis[0].z + corners[2].z;
            EGSGeometry_GetBoundingBox(corners, (void *)(uintptr_t)4, &seg.p0.x);
            ParticleGlassPaneCeiling(id, gobj->id, &seg.p0, &seg.p1);
            SysPlaySong(0, kind == 5 ? 3 : 4, gobj, 0);
            gobj->flags1 |= 0x80;
            break;
        }
        goto glassSpark;
    case 6:
    case 22:
        if (gobj == NULL) {
            break;
        }
        if (SF_IDS_BREAKS(gobj)) {
            SfIdsVec corners[8];
            SfIdsSeg bounds;
            SfIdsBox box;

            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0xC80);
            } else {
                NPCSoundGobj(1, gPlayerOffset, pos, 0xC80);
            }
            EGSCollideGetTransformedBox((uint8_t *)gobj->anim, 0, &box);
            corners[0] = box.origin;
            corners[1].x = box.origin.x + box.axis[0].x;
            corners[1].y = box.origin.y + box.axis[0].y;
            corners[1].z = box.origin.z + box.axis[0].z;
            corners[2].x = box.origin.x + box.axis[2].x;
            corners[2].y = box.origin.y + box.axis[2].y;
            corners[2].z = box.origin.z + box.axis[2].z;
            corners[3].x = box.axis[0].x + corners[2].x;
            corners[3].y = box.axis[0].y + corners[2].y;
            corners[3].z = box.axis[0].z + corners[2].z;
            corners[4].x = corners[0].x + box.axis[1].x;
            corners[4].y = corners[0].y + box.axis[1].y;
            corners[4].z = corners[0].z + box.axis[1].z;
            corners[5].x = corners[1].x + box.axis[1].x;
            corners[5].y = corners[1].y + box.axis[1].y;
            corners[5].z = corners[1].z + box.axis[1].z;
            corners[6].x = corners[2].x + box.axis[1].x;
            corners[6].y = corners[2].y + box.axis[1].y;
            corners[6].z = corners[2].z + box.axis[1].z;
            corners[7].x = corners[3].x + box.axis[1].x;
            corners[7].y = corners[3].y + box.axis[1].y;
            corners[7].z = corners[3].z + box.axis[1].z;
            EGSGeometry_GetBoundingBox(corners, (void *)(uintptr_t)8, &bounds.p0.x);
            ParticleGlassPaneWall(id, (uint8_t *)gobj, &bounds.p0.x, &bounds.p1.x, &normal->x);
            SysPlaySong(0, 4, gobj, 0);
            gobj->flags1 |= 0x80;
            break;
        }
    glassSpark:
        if (SF_IDS_TYPE_IS(gobj->id, 52)) {
            SysPlaySong(0, 3, gobj, 0);
            iDamageShowParticleGlassSpark(id, pos, normal);
        }
        break;
    case 10:
        if (gobj == NULL) {
            break;
        }
        if (SF_IDS_BREAKS(gobj)) {
            SfIdsVec point;

            point.x = gobj->anim->frame->x;
            point.y = gobj->anim->frame->y;
            point.z = gobj->anim->frame->z;
            point.y = -point.y;
            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0x280);
            }
            ParticleGlassPoint(id, gobj->id, &point);
            SysPlaySong(0, !SF_IDS_TYPE_IS(gobj->id, 114) ? 3 : 28, gobj, 0);
            gobj->flags1 |= 0x80;
        }
        break;
    case 21:
        if (id == -1) {
            break;
        }
        iDamageShowParticleGlassSpark(id, pos, normal);
        if (gobj != NULL) {
            SysPlaySong(0, 3, gobj, 0);
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        break;
    case 12:
    case 16:
    case 24:
        ParticleSparkSphere(pos, 0x3214);
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        break;
    case 8:
        if (gobj->health->health > 0) {
            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0x7D00);
            }
            ParticleExplosion(id, pos, normal, 0x1000, 1);
        }
        break;
    case 18:
        break;
    }
#undef SF_IDS_INFO
#undef SF_IDS_WEAPON
#undef SF_IDS_NPC_WEAPON
#undef SF_IDS_TYPE_IS
#undef SF_IDS_BREAKS
#undef gobj
#undef normal
}

/* 0x8001625C: sub_8001625C (retail inventory name; no MAP name applied). Letterbox reset: unless the radio flag is set or the game camera is in mode 11, switches the letterbox mode off (GameSysSetLetterBoxMode(0)). Reconstructed from the US retail executable. */
void sub_8001625C(void)
{
    extern uint8_t gPlayerRadioFlag;
    extern int32_t GameCameraGetMode(void);
    extern void GameSysSetLetterBoxMode(int32_t mode);

    if (gPlayerRadioFlag == 0 && GameCameraGetMode() != 11) {
        GameSysSetLetterBoxMode(0);
    }
}

/* 0x8002EAF8: sub_8002EAF8 (retail inventory name; no MAP name applied). Clears the off-axis terms m[0][1], m[2][1], m[1][0] and m[1][2] of the object frame matrix and renormalises it in place (MatrixNormal_0). Reconstructed from the US retail executable. */
void sub_8002EAF8(uint8_t *gobj)
{
    int16_t *m;

    m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    m[1] = 0;
    m[7] = 0;
    m[3] = 0;
    m[5] = 0;
    MatrixNormal_0(m, m);
}

/* 0x8002F568: sub_8002F568 (retail inventory name; no MAP name applied). Resets a block of small-data state: -1 / 0xFFFF markers, three cleared words, sniper mode off and a set byte flag. Reconstructed from the US retail executable. */
void sub_8002F568(void)
{
    extern int32_t SfWord_8011664C;
    extern uint16_t SfHalf_80115E98;
    extern int32_t SfWord_80116648;
    extern int32_t SfWord_80116650;
    extern int32_t SfWord_80116654;
    extern uint8_t SfByte_80116925;

    SfWord_8011664C = -1;
    SfHalf_80115E98 = 0xFFFF;
    SfWord_80116648 = 0;
    SfWord_80116650 = 0;
    SfWord_80116654 = 0;
    gSniperMode = 0;
    SfByte_80116925 = 1;
}

/* 0x8002F598: sub_8002F598 (retail inventory name; no MAP name applied). Returns the highest set bit index (2..0) of the small-data mask word 0x80116654, or -1 when none of the low three bits is set. Reconstructed from the US retail executable. */
int32_t sub_8002F598(void)
{
    extern int32_t SfWord_80116654;
    int32_t i;

    i = 2;
    while (!((SfWord_80116654 >> i) & 1)) {
        i--;
        if (i < 0) {
            break;
        }
    }
    return i;
}

/* 0x80031918: sub_80031918 (retail inventory name; no MAP name applied). Resets a targeting record (called twice by TargetCalcProb): index -1, cleared flags/counters, 0x80000000 sentinel and the current gExeTick. Reconstructed from the US retail executable. */
void sub_80031918(uint8_t *obj)
{
    extern int32_t gExeTick;
    int32_t tick;

    tick = gExeTick;
    *(int16_t *)(obj + 188) = -1;
    obj[200] = 0;
    *(int32_t *)(obj + 196) = 0;
    *(int32_t *)(obj + 192) = 0;
    *(int16_t *)(obj + 88) = 0;
    *(int32_t *)(obj + 164) = 0;
    *(uint32_t *)(obj + 168) = 0x80000000u;
    *(int32_t *)(obj + 204) = tick;
}

/* 0x8006D6E0: sub_8006D6E0 (retail inventory name; no MAP name applied). Queues an excite song: stores the channel and song id, clears the played flag, sets a 60-tick delay and records gSystemTick (called by WHOUSE with 0, 0x18). Reconstructed from the US retail executable. */
void sub_8006D6E0(int32_t channel, int32_t song)
{
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern uint8_t SfByte_80116818;
    extern int32_t SfWord_8011680C;
    extern int32_t SfWord_80116808;
    extern int32_t gSystemTick;

    SfSoundExciteSongChannel = channel;
    SfSoundExciteSongId = song;
    SfByte_80116818 = 0;
    SfWord_8011680C = 60;
    SfWord_80116808 = gSystemTick;
}

/* 0x80014D24: sub_80014D24 (retail inventory name). Sets the level number (gSysInfo[0]), forcing 0 when it is 21 or more, after clearing byte 0x801163B1 and calling SysHalt(4). Reconstructed from the US retail executable. */
void sub_80014D24(uint32_t level)
{
    extern uint16_t gSysInfo[];
    extern uint8_t SfByte_801163B1;
    extern void SysHalt(int32_t code);

    if (level >= 21) {
        level = 0;
    }
    SfByte_801163B1 = 0;
    SysHalt(4);
    gSysInfo[0] = level;
}

/* 0x80016A14: ValidateHMD (SF2/SF3 SYPHON.MAP name ValidateHMD, already bound at this address). Nonzero when the level object has a runtime whose word 12 (HMD) is set. Reconstructed from the US retail executable. */
uint8_t ValidateHMD(int32_t id)
{
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    uint8_t *runtime;

    runtime = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    return runtime != 0 && *(int32_t *)(runtime + 12) != 0;
}

/* 0x80017844: sub_80017844 (retail inventory name). One-shot restart request: sets the small-data latch, deletes the bomb marker, resets the interface mode and queues LevelDoRestart through sub_800CA780(1, 8, LevelDoRestart). Reconstructed from the US retail executable. */
void sub_80017844(void)
{
    extern uint8_t SfByte_80115CCA;
    extern void InterfaceDeleteBomb(void);
    extern void InterfaceSetMode(int32_t mode);
    extern void LevelDoRestart(void);
    extern void sub_800CA780(int32_t a, int32_t b, void (*callback)(void));

    if (SfByte_80115CCA == 0) {
        SfByte_80115CCA = 1;
        InterfaceDeleteBomb();
        InterfaceSetMode(0);
        sub_800CA780(1, 8, LevelDoRestart);
    }
}

/* 0x8002E344: sub_8002E344 (retail inventory name). Clears object flag bit 1, hides its fire particle (ParticleFireHide on the object id) and calls sub_8002AFB4. Reconstructed from the US retail executable. */
void sub_8002E344(uint8_t *obj)
{
    extern void ParticleFireHide(int32_t id);
    extern void sub_8002AFB4(uint8_t *obj);

    if (obj[0] & 2) {
        obj[0] &= ~2;
        ParticleFireHide(*(int16_t *)(obj + 2));
        sub_8002AFB4(obj);
    }
}

/* 0x80034734: sub_80034734 (retail inventory name). Clears joystick bindings 9..15 of one pad in mJoyBtnInfo. Reconstructed from the US retail executable. */
void sub_80034734(int32_t pad)
{
    uint32_t i;
    uint8_t *binding;

    for (i = 9; i < 16; i++) {
        binding = (uint8_t *)&mJoyBtnInfo[pad][i];
        *(int32_t *)(binding + 0) = 0;
        *(int32_t *)(binding + 4) = 0;
        binding[8] = 0;
        *(int32_t *)(binding + 12) = 0;
        *(int16_t *)(binding + 20) = 0;
    }
}

/* 0x8006C0E8: sub_8006C0E8 (retail inventory name). Plays song handle SfSongHandles[song] with PlaySoundVolPan and halfword volume, pan and pitch. Reconstructed from the US retail executable. */
void sub_8006C0E8(int32_t song, int16_t vol, int16_t pan, int16_t pitch)
{
    extern int32_t SfSongHandles[];
    extern void PlaySoundVolPan(int32_t handle, int32_t vol, int32_t pan, int32_t pitch);

    PlaySoundVolPan(SfSongHandles[song], vol, pan, pitch);
}

/* 0x80020B70: sub_80020B70 (retail inventory name). Takes an entry from sub_800208F4, unlinks it from the list at 0x80119398 with EGSListRemove and marks its first word -1; returns 1, or 0 when none is available. Reconstructed from the US retail executable. */
int32_t sub_80020B70(void)
{
    extern int32_t **sub_800208F4(void);
    extern uint32_t SfData_80119398[];
    int32_t **node;

    node = sub_800208F4();
    if (node == 0) {
        return 0;
    }
    EGSListRemove(SfData_80119398, (uint32_t)(uintptr_t)node);
    **node = -1;
    return 1;
}

/* 0x8003559C: JoystickGobjIsInPureStrafe (prototype/SIPHON.MAP name already bound at this address). Nonzero when the object is the joystick-controlled one, the joystick control mode is not 5 and word 0x8010BCA0 is 2 or 3. Reconstructed from the US retail executable. */
int32_t JoystickGobjIsInPureStrafe(uint8_t *gobj)
{
    extern int32_t gCASJoystickGobjID;
    extern int32_t SfWord_8010BCA0;

    if (*(int16_t *)(gobj + 2) != gCASJoystickGobjID) {
        return 0;
    }
    if (sf_joystick_control.mode == 5) {
        return 0;
    }
    return (uint32_t)(SfWord_8010BCA0 - 2) < 2;
}
