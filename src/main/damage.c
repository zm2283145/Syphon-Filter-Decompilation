/* SF1 unit: game_shape_ports part 10 of 14 */
/* 0x800671AC: same instruction shape as Syphon Filter 2 (SCUS-94451) iDamagePacketAlloc at 0x80087A58. Retail name unknown. */
uint8_t *iDamagePacketAlloc(void)
{
    extern struct SfDamagePacketView {
        uint8_t pad_00[0x1c];
        uint8_t used_1c;
        uint8_t next_1d;
        uint8_t pad_1e[2];
    } SfDamagePacketList[];
    extern uint8_t SfDamageInitByte_801167E0;
    extern uint8_t SfDamageInitByte_801167E4;
    int32_t index = SfDamageInitByte_801167E4;
    struct SfDamagePacketView *packet = 0;
    int32_t i;
    if (SfDamageInitByte_801167E0 == 16) {
        packet = &SfDamagePacketList[0];
        SfDamagePacketList[0].next_1d = 16;
        SfDamageInitByte_801167E0 = 0;
        SfDamageInitByte_801167E4 = 1;
    } else {
        for (i = 0; i < 16; i++) {
            index++;
            if (index >= 16) {
                index = 0;
            }
            if (SfDamagePacketList[index].used_1c == 0) {
                packet = &SfDamagePacketList[index];
                SfDamageInitByte_801167E4 = index;
                packet->next_1d = SfDamageInitByte_801167E0;
                SfDamageInitByte_801167E0 = index;
                break;
            }
        }
    }
    return (uint8_t *)packet;
}


/* SF1 unit: main_a_retail part 253 of 278 */
/* iDamagePacketFree: retail 0x8006725C, 56 bytes; AUTHORED name. */
void iDamagePacketFree(uint8_t *packet, int32_t prev)
{
    extern uint8_t SfDamageInitByte_801167E0;
    extern uint8_t SfDamagePacketList[];
    if (prev != 16)
        SfDamagePacketList[prev * 32 + 29] = packet[29];
    else
        SfDamageInitByte_801167E0 = packet[29];
}


/* SF1 unit: main_a_retail part 254 of 278 */
/* DamagePacketUpdate: retail 0x80067294, 436 bytes; prototype 0x800667FC (SIPHON.MAP). */
void DamagePacketUpdate(void)
{
    typedef struct SfDamagePacket {
        int32_t x_00;
        int32_t z_04;
        int16_t y_08;
        int16_t dir_0a[3];
        int16_t target_10;
        int16_t part_12;
        int16_t owner_14;
        int16_t type_16;
        int32_t damage_18;
        uint8_t timer_1c;
        uint8_t next_1d;
        uint8_t flag_1e;
        uint8_t pad_1f;
    } SfDamagePacket;
#ifdef SF_PS1_MATCHING
    extern SfDamagePacket sfDamagePacketView[] __asm__("SfDamagePacketList");
#else
    SfDamagePacket *const sfDamagePacketView = (SfDamagePacket *)(void *)SfDamagePacketList;
#endif
    extern uint8_t SfDamageInitByte_801167E0;
    extern int32_t gPlayerOffset;
    extern void iDamageShowParticle(int32_t index, int32_t a1, int32_t effect, int32_t *pos, int32_t *dir);
    extern void DamageGobjCAS2(int32_t target, int32_t owner, int32_t type, int32_t part, int32_t damage, int32_t flag,
                               SfTransformVector4 *pos, SfTransformVector4 *dir);
    extern void iDamagePacketFree(uint8_t *packet, int32_t prev);
    SfTransformVector4 pos;
    SfTransformVector4 dir;
    int32_t prev = 16;
    int32_t index = SfDamageInitByte_801167E0;

    while (index != 16) {
        SfDamagePacket *packet = &sfDamagePacketView[index];

        if (--packet->timer_1c == 0) {
            int32_t target;

            pos.x = packet->x_00;
            pos.y = packet->y_08;
            pos.z = packet->z_04;
            dir.x = packet->dir_0a[0];
            dir.y = packet->dir_0a[1];
            dir.z = packet->dir_0a[2];
            target = packet->target_10;
            if (target < 0) {
                iDamageShowParticle(packet->owner_14, 0, packet->damage_18, (int32_t *)&pos, (int32_t *)&dir);
            } else {
                uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[target] + 52);

                if (**(int32_t **)(gobj + 8) != 0 || target == gPlayerOffset) {
                    if (gobj[34] != 2 || (*(uint32_t *)(*(uint8_t **)(gobj + 28) + 32) & 0x200)) {
                        DamageGobjCAS2(packet->target_10, packet->owner_14, packet->type_16, packet->part_12,
                                       packet->damage_18, packet->flag_1e, &pos, &dir);
                    }
                }
            }
            iDamagePacketFree((uint8_t *)packet, prev);
        } else {
            prev = index;
        }
        index = packet->next_1d;
    }
}

/* SfDamageGobjRelativePoint: retail 0x80067448, 156 bytes; AUTHORED name. */
void SfDamageGobjRelativePoint(int32_t *point, uint8_t *gobj, int32_t *out)
{
    int32_t t[3];
    t[0] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 20);
    t[1] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 24);
    t[2] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 28);
    t[1] = -t[1];
    out[0] = point[0] - t[0];
    out[1] = point[1] - t[1];
    out[2] = point[2] - t[2];
}


/* SF1 unit: main_a_retail part 248 of 278 */
/* WhichBoneIsHit: retail 0x800674E4, 768 bytes; prototype 0x80066A4C (SIPHON.MAP). */
int32_t WhichBoneIsHit(uint8_t *gobj, SfOffset4 *hitDir, int32_t **bones, int32_t *part)
{
#define SF_BONE_DOT(a, b, d) (*(d) = (int32_t)(a).word[0] * (int32_t)(b).word[0] + (int32_t)(a).word[1] * (int32_t)(b).word[1] + (int32_t)(a).word[2] * (int32_t)(b).word[2], *(d) = *(d) >= 0 ? *(d) >> 12 : -(-*(d) >> 12))
    extern int32_t rightHitMinCos;
    extern int32_t leftHitMinCos;
    extern int32_t frontHitMinCos;
    extern int32_t backHitMinCos;
    extern uint8_t mWhichBoneIsHitInit;
    extern int32_t mBoneHitTorso[];
    extern int32_t mBoneHitRight[];
    extern int32_t mBoneHitLeft[];
    extern int32_t mBoneHitFrontBack[];
    extern int rand(void);
    extern int32_t rcos(int32_t angle);
    SfOffset4 dir;
    SfOffset4 side;
    SfOffset4 facing;
    int32_t dot;
    int32_t pick;
    uint32_t flags;

    pick = rand();
    flags = 0;
    facing.word[0] = (*(int16_t **)(gobj + 12))[2];
    facing.word[1] = (*(int16_t **)(gobj + 12))[5];
    facing.word[2] = (*(int16_t **)(gobj + 12))[8];
    facing.word[1] = (uint32_t)-(int32_t)facing.word[1];
    pick &= 3;
    if (mWhichBoneIsHitInit) {
        rightHitMinCos = rcos(455);
        leftHitMinCos = rcos(455);
        frontHitMinCos = rcos(739);
        backHitMinCos = rcos(739);
        mWhichBoneIsHitInit = 0;
    }
    dir = *hitDir;
    dir.word[1] = 0;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    facing.word[1] = 0;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&facing, (uint32_t)(uintptr_t)&facing);
    side.word[0] = facing.word[2];
    side.word[1] = 0;
    side.word[2] = (uint32_t)-(int32_t)facing.word[0];
    *part = 4;
    SF_BONE_DOT(dir, side, &dot);
    if (dot >= leftHitMinCos) {
        flags |= 2;
    } else if (dot <= -rightHitMinCos) {
        flags |= 1;
    }
    SF_BONE_DOT(dir, facing, &dot);
    if (dot >= backHitMinCos) {
        flags |= 8;
    } else if (dot <= -frontHitMinCos) {
        flags |= 4;
    }
    if (flags & 2) {
        *bones = mBoneHitRight;
        return (pick & 1) ? 5 : 6;
    }
    if (flags & 1) {
        *bones = mBoneHitLeft;
        return (pick & 1) ? 11 : 12;
    }
    if (flags & 0xC) {
        *bones = mBoneHitFrontBack;
        *part = 2;
        return (pick & 1) ? 14 : 13;
    }
    *bones = mBoneHitTorso;
    return mBoneHitTorso[pick];
#undef SF_BONE_DOT
}


/* SF1 unit: main_a_retail part 51 of 278 */
/* iDamageShowParticleGlassSpark: retail 0x800677E4, 104 bytes; prototype 0x80066D4C (SIPHON.MAP). */
void iDamageShowParticleGlassSpark(void * gobj, void * point, void * normal)
{
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern void ParticleHitWall(void *gobj, void *point, void *normal, uint32_t color);
    NPCSoundGobj(1, (int32_t)(uintptr_t)gobj, point, 480);
    ParticleHitWall(gobj, point, normal, 0xc0ffff);
}


/* SF1 unit: claude_main_r1 part 1 of 29 */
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
    typedef struct SfIdsSeg {
        SfTransformVector4 p0;
        SfTransformVector4 p1;
    } SfIdsSeg;
    typedef struct SfIdsBox {
        SfTransformVector4 origin;
        SfTransformVector4 axis[3];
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
    extern int32_t WhichBoneIsHit(SfIdsAnim *anim, SfTransformVector4 *dir, int32_t **bones, int32_t *count);
    extern int32_t EGSDisplayRegisterHMDDamage(void *anim, int32_t bone, int32_t *in, int32_t *out, uint8_t byVertex);
    extern uint8_t *ParticleHitFlakJacket(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal);
    extern void ParticleSparkShowerTime(void *pos, int32_t size, int32_t color, int32_t count);
    extern void ParticleHitWall(int32_t id, int32_t *pos, SfTransformVector4 *normal, uint32_t color);
    extern void ParticleWood(int32_t id, int32_t *pos, SfTransformVector4 *normal, uint32_t color);
    extern void ParticleHitSnow(int32_t id, int32_t *pos, uint32_t color);
    extern void ParticleHitWallChopper(int32_t id, int32_t *pos, SfTransformVector4 *normal, uint32_t color);
    extern void ParticleHitChopper(int32_t id, int32_t *pos, SfTransformVector4 *normal);
    extern void ParticleGlassPaneCeiling(int32_t id, int32_t gobjId, SfTransformVector4 *min, SfTransformVector4 *max);
    extern uint8_t *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir);
    extern void iDamageShowParticleGlassSpark(int32_t id, int32_t *pos, SfTransformVector4 *normal);
    extern void ParticleGlassPoint(int32_t id, int32_t gobjId, SfTransformVector4 *point);
    extern void ParticleSparkSphere(int32_t *pos, uint32_t color);
    extern void ParticleExplosion(int32_t id, int32_t *pos, SfTransformVector4 *normal, int32_t size, int32_t count);
#define SF_IDS_INFO ((SfIdsInfo *)(void *)gameObjectsInfo)
#define SF_IDS_WEAPON(info) (*(uint8_t *)&(info)->flags24)
#define SF_IDS_NPC_WEAPON(info)                                                       \
    (SF_IDS_WEAPON(info) != 0 ? SF_IDS_WEAPON(info)                                   \
     : ((info)->flags24 & 0x3000) != 0x1000 ? (((info)->flags24 & 0x3000) == 0x2000 ? 0x14 : 0) \
                                            : 0x13)
#define SF_IDS_TYPE_IS(id, t) ((id) != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == (t))
#define SF_IDS_BREAKS(g) ((g)->health->health > 0 && !((g)->flags1 & 0x80) && (g)->health->pending >= (g)->health->armor)
#define gobj ((SfIdsGobj *)(void *)(uintptr_t)gobjp)
#define normal ((SfTransformVector4 *)(void *)normalp)
    SfTransformVector4 back;
    SfTransformVector4 bonePos;
    SfIdsSeg seg;
    SfTransformVector4 dir;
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
            SfTransformVector4 line;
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
            SfTransformVector4 corners[4];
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
            SfTransformVector4 corners[8];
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
            SfTransformVector4 point;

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


/* SF1 unit: main_a_retail part 13 of 278 */
/* DamageSetDamagedCallback: retail 0x800686E4, 16 bytes; prototype 0x80067A94 (SIPHON.MAP). */
void * DamageSetDamagedCallback(void * callback)
{
    extern void * SfDamageDamagedCallback;
    void *previous = SfDamageDamagedCallback;
    SfDamageDamagedCallback = callback;
    return previous;
}


/* SF1 unit: main_a_retail part 148 of 278 */
/* DamageSetDestroyedCallback: retail 0x800686F4, 16 bytes; prototype 0x80067AA4 (SIPHON.MAP). */
uint32_t DamageSetDestroyedCallback(uint32_t callback)
{
    extern uint32_t sf_lower_damage_destroy_hook_word;
    uint32_t previous = sf_lower_damage_destroy_hook_word;
    sf_lower_damage_destroy_hook_word = callback;
    return previous;
}


/* SF1 unit: main_a_retail part 151 of 278 */
/* DamageInit: retail 0x80068704, 28 bytes; prototype 0x80067AB4 (SIPHON.MAP). */
void DamageInit(void)
{
    extern void *SfDamageDamagedCallback;
    extern uint32_t sf_lower_damage_destroy_hook_word;
    extern uint8_t SfDamageInitByte_801167E4;
    extern uint8_t SfDamageInitByte_801167E0;
    SfDamageDamagedCallback = 0;
    sf_lower_damage_destroy_hook_word = 0;
    SfDamageInitByte_801167E4 = 0;
    SfDamageInitByte_801167E0 = 16;
}


/* SF1 unit: main_a_retail part 117 of 278 */
/* DamageShowFlakJacketMsg: retail 0x80068720, 80 bytes; prototype 0x80067AD0 (SIPHON.MAP). */
void DamageShowFlakJacketMsg(uint16_t id)
{
    extern int16_t gSysInfo;
    extern char *gUseMsgs[];
    extern char * gBodyArmorHitMsg;
    extern void TextAddMarker(int32_t id, void *text, int32_t time, int32_t flags);
    char *message;
    uint32_t key = id;
    if (gSysInfo != 4)
        message = gUseMsgs[24];
    else
        message = gBodyArmorHitMsg;
    TextAddMarker(key, message, 40, 0);
}


/* SF1 unit: counterpart_matches part 117 of 128 */
/* 0x80068770: DamageGobjCAS2 (prototype MAP name). Applies one hit: works out the shooter's weapon, shows the bullet hole and impact particle, switches the hit to flak-jacket damage (kind 23) when armour absorbs it, subtracts armour or health, and on a kill requests the death CAS action (with a random 101..106 variant for some hit types), pushes the body away from the shooter or the blast origin, and calls the destroy or damaged callback before posting message 13. Retail differs from the prototype in the weapon/flak tests, the alive check and the kill impulse. SfDamageBlastOrigin (0x80135D78) is an AUTHORED name. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void DamageGobjCAS2(int16_t id, int16_t from, int16_t by, int32_t amount, int32_t kind, int32_t aimed, int32_t *pos, int32_t *normal)
{
    typedef struct SfDgc2Health {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
        uint8_t pad0a[4];
        int16_t type;
    } SfDgc2Health;
    typedef struct SfDgc2Move {
        uint8_t pad00[96];
        SfTransformVector4 velocity;
        SfTransformVector4 impulse;
    } SfDgc2Move;
    typedef struct SfDgc2Ctrl {
        uint8_t pad00[82];
        uint8_t mode;
    } SfDgc2Ctrl;
    typedef struct SfDgc2Obj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[8];
        SfDgc2Move *move;
        uint32_t *cas;
        uint8_t pad14[4];
        SfDgc2Health *health;
        SfDgc2Ctrl *ctrl;
        uint8_t pad20[2];
        uint8_t state;
    } SfDgc2Obj;
    typedef struct SfDgc2Info {
        uint8_t pad00[36];
        uint32_t flags;
        uint8_t pad28[12];
        SfDgc2Obj *runtime;
        uint8_t pad38[20];
    } SfDgc2Info;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSniperMode;
    extern int32_t gCurrentWeapon[];
    extern uint8_t gPlayerOnFireFlag;
    extern SfTransformVector4 SfDamageBlastOrigin;
    extern void *SfDamageDamagedCallback;
    extern uint32_t sf_lower_damage_destroy_hook_word;
    extern void NPCDamagedByPC(int32_t id);
    extern int32_t sub_8006090C(int32_t id, int32_t from, SfTransformVector4 *dir);
    extern void AnimateGobjElectrocute(SfDgc2Obj *gobj);
    extern void DamageShowObjectBulletHole(int16_t id, int32_t *pos, int32_t *normal);
    extern void iDamageShowParticle(int32_t index, int32_t a1, int32_t effect, int32_t *pos, int32_t *dir);
    extern void DamageShowFlakJacketMsg(int16_t id);
    extern int32_t NPCDebugGetNoDamageFlag(void);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int rand(void);
    extern uint8_t SfByte_801168D1;
    extern uint8_t SfByte_80116B7C;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void SfDamageGobjRelativePoint(int32_t *point, uint8_t *gobj, int32_t *out);
    extern void DamageDeathCAS(int16_t id, int32_t action);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void AnimateGobjRequestHit(SfDgc2Obj *gobj, SfTransformVector4 *dir, uint8_t mode);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    static const SfTransformVector4 zero = { 0, 0, 0, 0 };
    SfTransformVector4 dir;
    SfTransformVector4 push;
    SfTransformVector4 hit_dir;
    SfDgc2Info *info = (SfDgc2Info *)gameObjectsInfo;
    SfDgc2Obj *gobj = info[id].runtime;
    SfDgc2Health *health = gobj->health;
    int32_t type = health->type;
    uint8_t hurt = 1;
    int32_t weapon;
    uint8_t live;
    int32_t armor;
    int32_t killed;
    int32_t action;
    void (*cb)(int32_t, int32_t);

    if (from == gPlayerOffset && gobj->state == 2) {
        NPCDamagedByPC(id);
    }
#define SF_DGC2_REC(i) (((SfDgc2Info *)gameObjectsInfo)[i])
#define SF_DGC2_WEAPON(r) (*(uint8_t *)&(r).flags != 0 ? *(uint8_t *)&(r).flags \
    : (((r).flags & 0x3000) == 0x1000 ? 19 : (((r).flags & 0x3000) == 0x2000 ? 20 : 0)))
    if (from >= 0) {
        if (SF_DGC2_REC(from).runtime->id != gPlayerOffset) {
            weapon = SF_DGC2_WEAPON(SF_DGC2_REC(SF_DGC2_REC(from).runtime->id));
        } else {
            weapon = gCurrentWeapon[0];
        }
    } else {
        weapon = 0;
    }
    if (aimed != 0 && weapon != 16) {
        DamageShowObjectBulletHole(id, pos, normal);
    }
    if ((gobj->health->health == 0x7FFF && gobj->state == 2 && type != 18)
        || (gobj->health->armor != 0
            && (gobj->id == gPlayerOffset || (((SfDgc2Info *)gameObjectsInfo)[gobj->id].flags & 0x4000) || id == gPlayerOffset)
            && (from != gPlayerOffset || gSniperMode == 0 || amount < 0)
            && (from != -1 || type == 77)
            && (uint32_t)(weapon - 16) >= 2 && weapon != 19 && amount != 0x7FFF)) {
        kind = 23;
    } else if (gobj->state == 2
               && (gobj->id == gPlayerOffset || (((SfDgc2Info *)gameObjectsInfo)[gobj->id].flags & 0x4000))
               && type == 17) {
        gobj->health->armor = 0;
    }
    if (type != 77 && type != 18 && type != 82) {
        iDamageShowParticle(from, (int32_t)(uintptr_t)gobj, kind, pos, normal);
    }
    if ((uint16_t)(gobj->health->health + 1) < 2) {
        return;
    }
    live = 0;
    if (gobj->health->health != 0x7FFF || (type == 18 && gobj->ctrl != 0 && gobj->ctrl->mode == 9)) {
        live = 1;
    }
    if (live) {
        if (amount < 0) {
            amount = -amount;
        }
        if (kind == 23) {
            armor = gobj->health->armor;
            if (from == gPlayerOffset) {
                DamageShowFlakJacketMsg(id);
            }
            if (from != gPlayerOffset || SfByte_801168D1 == 0) {
                hurt = 0;
                armor -= amount;
            }
            if (armor <= 0) {
                armor = 0;
                if (gobj->state == 2) {
                    ((SfDgc2Info *)gameObjectsInfo)[gobj->id].flags &= ~0x4000;
                }
            }
            gobj->health->armor = armor;
        }
        if (hurt) {
            if (amount < gobj->health->health && gobj->health->health != 0x7FFF) {
                health->health -= amount;
            } else if (NPCDebugGetNoDamageFlag() && id == gPlayerOffset) {
                gobj->health->health = 150;
            } else {
                health->health = 0;
            }
        }
        if (gobj->health->health == 0) {
            if (gobj->cas != 0) {
                killed = 0;
                if (id != gPlayerOffset) {
                    action = sub_8006090C(id, from, &dir);
                    if (action) {
                        type = action;
                        killed = 1;
                    }
                } else {
                    CASRequestAction(id, 13);
                    SfByte_80116B7C = 0;
                }
                if (id != gPlayerOffset && !killed && (*gobj->cas & 2)
                    && ((uint32_t)(type - 15) < 2 || type == 18) && rand() % 100 > 40) {
                    CASRequestAction(id, rand() % 6 + 101);
                } else {
                    CASRequestAction(id, type);
                }
                if ((killed || type == 17) && (uint32_t)(gobj->state - 1) < 2) {
                    if (killed) {
                        push = dir;
                        gobj->move->velocity.x = 0;
                        gobj->move->velocity.y = 0;
                        gobj->move->velocity.z = 0;
                    } else if (from != -1) {
                        SfDamageGobjRelativePoint(pos, (uint8_t *)((SfDgc2Info *)gameObjectsInfo)[from].runtime, &dir.x);
                        dir.x = -dir.x;
                        dir.y = -dir.y;
                        dir.z = -dir.z;
                        dir.y = 0;
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
                        push.x = EGSMathFIXMul(dir.x, -0x18000);
                        push.y = EGSMathFIXMul(dir.y, -0x18000);
                        push.z = EGSMathFIXMul(dir.z, -0x18000);
                        push.y += 0x1C000;
                    } else {
                        SfDamageGobjRelativePoint(&SfDamageBlastOrigin.x, (uint8_t *)gobj, &dir.x);
                        dir.y = 0;
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
                        push.x = EGSMathFIXMul(dir.x, -0x18000);
                        push.y = EGSMathFIXMul(dir.y, -0x18000);
                        push.z = EGSMathFIXMul(dir.z, -0x18000);
                        push.y += 0x20000;
                    }
                    gobj->move->impulse.x += push.x;
                    gobj->move->impulse.y += push.y;
                    gobj->move->impulse.z += push.z;
                }
            } else {
                DamageDeathCAS(id, type);
            }
            cb = (void (*)(int32_t, int32_t))(uintptr_t)sf_lower_damage_destroy_hook_word;
        } else {
            if ((uint32_t)(gobj->state - 1) < 2) {
                hit_dir = zero;
                if (from != -1) {
                    SfDamageGobjRelativePoint(pos, (uint8_t *)((SfDgc2Info *)gameObjectsInfo)[from].runtime, &hit_dir.x);
                }
                if (gobj->id == gPlayerOffset && !gPlayerOnFireFlag) {
                    SysPlaySong(1, rand() % 5 + 53, (int32_t)(uintptr_t)gobj, 0);
                }
                if (gobj->id == gPlayerOffset) {
                    if (!gPlayerOnFireFlag) {
                        if (hit_dir.x != 0 || hit_dir.y != 0 || hit_dir.z != 0) {
                            AnimateGobjRequestHit(gobj, &hit_dir, 0);
                        } else {
                            AnimateGobjElectrocute(gobj);
                        }
                    }
                } else if (hit_dir.x != 0 || hit_dir.y != 0 || hit_dir.z != 0) {
                    AnimateGobjRequestHit(gobj, &hit_dir, 1);
                }
            }
            cb = (void (*)(int32_t, int32_t))(uintptr_t)SfDamageDamagedCallback;
        }
        if (cb != 0) {
            cb(id, by);
        }
    }
    if (live || gobj->state == 14) {
        SysPostMessage(13, 4, by, id, 0, 0, 0, 0);
    }
}
#undef SF_DGC2_REC
#undef SF_DGC2_WEAPON

/* 0x80069224: DamageGobjCAS (prototype MAP name). Hit-animation callback: picks the hit point (SfDamageHitPoint, AUTHORED name, 0x8011E670) and direction from the attacker's aim target, the sniper target or the object frame, then fires the taser effect, applies the damage now through DamageGobjCAS2 or queues a delayed packet, and clears the pending attacker ids. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void DamageGobjCAS(int16_t id, int32_t action)
{
    typedef struct SfDgcFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfDgcFrame;
    typedef struct SfDgcAnim {
        int32_t visible;
        uint8_t pad04[8];
        SfDgcFrame *frame;
        uint8_t pad10[8];
        SfDgcFrame **frames;
    } SfDgcAnim;
    typedef struct SfDgcHealth {
        uint8_t pad00[2];
        int16_t material;
        int16_t from;
        uint8_t pad06[4];
        int16_t by;
        int16_t part;
        int16_t type;
    } SfDgcHealth;
    typedef struct SfDgcTarget {
        int16_t id;
        uint8_t pad02[90];
        int16_t id2;
        uint8_t pad5e[6];
        SfTransformVector4 pos;
        SfTransformVector4 aim_pos;
        SfTransformVector4 dir;
        SfTransformVector4 aim_dir;
    } SfDgcTarget;
    typedef struct SfDgcObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfDgcAnim *anim;
        uint8_t pad0c[8];
        SfDgcTarget *target;
        SfDgcHealth *health;
        uint8_t pad1c[6];
        uint8_t state;
    } SfDgcObj;
    typedef struct SfDgcInfo {
        uint8_t pad00[52];
        SfDgcObj *runtime;
        uint8_t pad38[20];
    } SfDgcInfo;
    typedef struct SfDgcPacket {
        int32_t x;
        int32_t z;
        int16_t y;
        int16_t nx;
        int16_t ny;
        int16_t nz;
        int16_t target;
        int16_t part;
        int16_t from;
        int16_t by;
        int32_t kind;
        uint8_t delay;
        uint8_t pad1d;
        uint8_t aimed;
    } SfDgcPacket;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfTransformVector4 SfDamageHitPoint;
    extern int16_t particleTaserState;
    extern uint32_t gSniperMode;
    extern int32_t gCurrentWeapon[];
    extern SfCamera *gCamera;
    extern void *SniperGetTarget(int32_t *out);
    extern void SfDamageGobjRelativePoint(int32_t *point, uint8_t *gobj, int32_t *out);
    extern int rand(void);
    extern void ParticleTaser(int32_t *pos);
    extern int32_t ParticleDamageDelay(int32_t index, int32_t *pos);
    extern uint8_t *iDamagePacketAlloc(void);
    extern void ParticleTracer(uint8_t *gobj, int32_t *target, int32_t unused);
    SfTransformVector4 dir;
    uint8_t aimed = 0;
    SfDgcPacket *packet = 0;
    SfDgcObj *gobj = ((SfDgcInfo *)gameObjectsInfo)[id].runtime;
    SfDgcHealth *health = gobj->health;
    int32_t from = health->from;
    int32_t by = health->by;
    SfDgcObj *attacker;
    SfDgcTarget *target;
    int32_t delay;

    (void)action;
    if (gobj->anim->visible != 0 || gobj->id == gPlayerOffset) {
        if (health->type == 0x892) {
            SfDamageHitPoint.x = gobj->anim->frame->x;
            SfDamageHitPoint.y = gobj->anim->frame->y;
            SfDamageHitPoint.z = gobj->anim->frame->z;
            SfDamageHitPoint.y = -SfDamageHitPoint.y;
            dir = gobj->target->dir;
        } else if (from != -1) {
            attacker = ((SfDgcInfo *)gameObjectsInfo)[from].runtime;
            target = attacker->target;
            aimed = 1;
            if (from == gPlayerOffset && gSniperMode != 0) {
                SfDamageHitPoint = *(SfTransformVector4 *)SniperGetTarget(0);
                dir = target->dir;
            } else if (id == target->id) {
                SfDamageHitPoint = target->pos;
                dir = target->dir;
            } else if (id == target->id2) {
                SfDamageHitPoint = target->aim_pos;
                dir = target->aim_dir;
            } else {
                SfDamageHitPoint.x = gobj->anim->frame->x;
                SfDamageHitPoint.y = gobj->anim->frame->y;
                SfDamageHitPoint.z = gobj->anim->frame->z;
                SfDamageHitPoint.y = -SfDamageHitPoint.y;
                SfDamageGobjRelativePoint(&SfDamageHitPoint.x, (uint8_t *)attacker, &dir.x);
                aimed = 0;
            }
        } else {
            if ((uint32_t)(gobj->state - 1) < 2) {
                SfDamageHitPoint.x = gobj->anim->frames[rand() % 15]->x;
                SfDamageHitPoint.y = gobj->anim->frames[rand() % 15]->y;
                SfDamageHitPoint.z = gobj->anim->frames[rand() % 15]->z;
                SfDamageHitPoint.y = -SfDamageHitPoint.y;
            } else {
                SfDamageHitPoint.x = gobj->anim->frame->x;
                SfDamageHitPoint.y = gobj->anim->frame->y;
                SfDamageHitPoint.z = gobj->anim->frame->z;
                SfDamageHitPoint.y = -SfDamageHitPoint.y;
            }
            if (by != -1) {
                SfDamageGobjRelativePoint(&SfDamageHitPoint.x, (uint8_t *)((SfDgcInfo *)gameObjectsInfo)[by].runtime, &dir.x);
            } else {
                dir.x = (**(SfDgcFrame ***)gCamera)->x;
                dir.y = (**(SfDgcFrame ***)gCamera)->y;
                dir.z = (**(SfDgcFrame ***)gCamera)->z;
                dir.y = -dir.y;
                dir.x -= SfDamageHitPoint.x;
                dir.y -= SfDamageHitPoint.y;
                dir.z -= SfDamageHitPoint.z;
            }
        }
        if (from == gPlayerOffset && gCurrentWeapon[0] == 14 && particleTaserState == 0) {
            ParticleTaser(&SfDamageHitPoint.x);
        } else if (from < 0) {
            DamageGobjCAS2(id, from, by, health->part, gobj->health->material, aimed, &SfDamageHitPoint.x, &dir.x);
        } else {
            delay = ParticleDamageDelay(from, &SfDamageHitPoint.x);
            if (delay > 0) {
                packet = (SfDgcPacket *)iDamagePacketAlloc();
            }
            if (packet != 0) {
                packet->delay = delay + 1;
                packet->kind = gobj->health->material;
                packet->target = id;
                packet->from = from;
                packet->by = by;
                packet->part = health->part;
                packet->aimed = aimed;
                packet->x = SfDamageHitPoint.x;
                packet->y = SfDamageHitPoint.y;
                packet->z = SfDamageHitPoint.z;
                packet->nx = dir.x;
                packet->ny = dir.y;
                packet->nz = dir.z;
            } else {
                DamageGobjCAS2(id, from, by, health->part, gobj->health->material, aimed, &SfDamageHitPoint.x, &dir.x);
            }
            ParticleTracer((uint8_t *)((SfDgcInfo *)gameObjectsInfo)[from].runtime, &SfDamageHitPoint.x, 0);
        }
        health->by = -1;
        health->from = -1;
    }
}


/* SF1 unit: counterpart_matches part 57 of 128 */
/* 0x80069980: DamageDeathCAS (prototype MAP name). CAS death hook: marks
 * health -1, clears the player's armour and sniper mode, and re-shows the
 * detail model unless the state byte is 1 or 2. Reconstructed from US
 * retail, which drops the prototype's pickup drop, with
 * MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's
 * permission) as orientation. */
void DamageDeathCAS(int16_t id, int32_t action)
{
#ifdef SF_PS1_MATCHING
    extern int32_t sfDdcPlayer[] __asm__("gPlayerOffset");
    extern uint32_t sfDdcSniper[] __asm__("gSniperMode");
#define SF_DDC_PLAYER sfDdcPlayer[0]
#define SF_DDC_SNIPER sfDdcSniper[0]
#else
    extern int32_t gPlayerOffset;
#define SF_DDC_PLAYER gPlayerOffset
#define SF_DDC_SNIPER gSniperMode
#endif
    extern uint32_t sf_lower_sniper_mode_request(uint32_t enabled);
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#endif
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    int32_t player = SF_DDC_PLAYER;

    (void)action;
    (*(int16_t **)(gobj + 24))[4] = -1;
    if (id == player) {
        uint32_t sniper = SF_DDC_SNIPER;

        (*(int16_t **)(gobj + 24))[3] = 0;
        if (sniper) {
            sf_lower_sniper_mode_request(0);
        }
    }
    if ((uint32_t)(gobj[34] - 1) >= 2 && ((*(uint8_t **)(gobj + 8))[10] & 8)) {
        EGSAnimShowDetailDef(*(SfAnimDetail **)(gobj + 8));
    }
#undef SF_DDC_PLAYER
#undef SF_DDC_SNIPER
}


/* SF1 unit: main_a_retail part 122 of 278 */
/* DamageTerrain: retail 0x80069A40, 440 bytes; prototype 0x80068C44 (SIPHON.MAP). */
void DamageTerrain(int32_t index, int32_t * pos, int32_t * target, int32_t * dir, int32_t effect)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
    extern void ParticleGrenadeLauncher(int32_t id, int32_t *pos);
    extern void ParticleTracer(uint8_t *gobj, int32_t *pos, int32_t a2);
    extern uint8_t *iDamagePacketAlloc(void);
    extern int32_t ParticleDamageDelay(int32_t index, int32_t *pos);
    extern void iDamageShowParticle(int32_t index, int32_t a1, int32_t effect, int32_t *pos, int32_t *dir);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)gameObjectsInfo + index * 76 + 52);
    uint8_t *packet;
    (void)target;
    if (*(int16_t *)(gobj + 2) != gPlayerOffset) {
        switch (*((uint8_t *)gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36)) {
        case 0:
            goto normal;
        case 16:
            goto grenade;
        }
        goto normal;
    }
    if (gCurrentWeapon[0] != 16)
        goto normal;
grenade:
    ParticleGrenadeLauncher(*(int16_t *)(gobj + 2), pos);
    return;
normal:
    if (effect == 25) {
        ParticleTracer(gobj, pos, 0);
        return;
    }
    packet = iDamagePacketAlloc();
    if (packet != 0 && index >= 0) {
        packet[28] = (uint8_t)(ParticleDamageDelay(index, pos) + 1);
        *(int32_t *)(packet + 24) = effect;
        packet[30] = 0;
        *(int16_t *)(packet + 16) = -1;
        *(int16_t *)(packet + 20) = (int16_t)index;
        *(int32_t *)(packet + 0) = pos[0];
        *(int16_t *)(packet + 8) = (int16_t)pos[1];
        *(int32_t *)(packet + 4) = pos[2];
        *(int16_t *)(packet + 10) = (int16_t)dir[0];
        *(int16_t *)(packet + 12) = (int16_t)dir[1];
        *(int16_t *)(packet + 14) = (int16_t)dir[2];
        ParticleTracer(gobj, pos, 0);
    } else {
        iDamageShowParticle(index, 0, effect, pos, dir);
    }
}


/* SF1 unit: main_a_retail part 76 of 278 */
/* DamageShowObjectBulletHole: retail 0x80069BF8, 184 bytes; prototype 0x80068DFC (SIPHON.MAP). */
void DamageShowObjectBulletHole(int16_t index, void * point, void * normal)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void EGSDisplayRegisterDamage(void *point, void *normal, void *damage, void *texture, void *object);
    extern uint8_t SfBulletHoleDamage[16];
    uint8_t *object = *(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52);
    if (object[32] & 0x80) {
        void *texture = BulletTextureGet((uint32_t)*(int16_t *)(*(uint8_t **)(object + 24) + 2));
        if (texture != 0 && object[34] != 2)
            EGSDisplayRegisterDamage(point, normal, SfBulletHoleDamage, texture, object);
    }
}


/* SF1 unit: demo_map_matches part 58 of 270 */
/* 0x80069CB0: DamageGOBJ (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Applies damage to a game object: resolves the attacker and target records, handles invulnerability, armour and the level-specific overrides, updates health, notifies the overlay handler bound at 0x80146A5C and dispatches the death or damaged messages. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type)
{
    typedef struct SfDgHealth { int16_t h0; int16_t h2; int16_t from; int16_t h6; int16_t health; int16_t by; int16_t amount; int16_t type; } SfDgHealth;
    typedef struct SfDgAim { int16_t targetId; int16_t pad[49]; int32_t targetPos[4]; int32_t aimPos[3]; } SfDgAim;
    typedef struct SfDgTune { int32_t pad[8]; int32_t flags; } SfDgTune;
    typedef struct SfDgGobj {
        int16_t h0; int16_t id; int32_t w4; int32_t w8; int32_t w12;
        void *cas; SfDgAim *aim; SfDgHealth *health; SfDgTune *tune;
        uint8_t b32; uint8_t b33; uint8_t kind; uint8_t b35;
    } SfDgGobj;
    typedef struct SfDgInfo { int32_t model; int32_t pad[8]; uint8_t att; uint8_t pad37[15]; SfDgGobj *gobj; int32_t rest[5]; } SfDgInfo;
    typedef struct SfDgLos { int32_t pos[3]; int32_t active; } SfDgLos;
    extern SfDgInfo *sfDgInfos __asm__("gameObjectsInfo");
    extern int16_t *sfDgModels __asm__("gameObjectsModelInfo");
    extern int32_t sfDgPlayer __asm__("gPlayerOffset");
    extern int32_t sfDgWeapon __asm__("gCurrentWeapon");
    extern uint8_t SfByte_801168D1;
    extern SfDgLos mLosOverride;
    extern int16_t sfDgLevel __asm__("gSysInfo");
    extern void sfDgGrenade(int32_t from, int32_t *pos) __asm__("ParticleGrenadeLauncher");
    extern void sfDgCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfDgCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    extern void sfDgLevelHook(SfDgGobj *gobj) __asm__("SfOvlEntry_80146A5C");
    SfDgGobj *target;
    SfDgGobj *attacker;
    int32_t weapon;
    int32_t *pos;
    uint8_t special;
    int16_t scaled;

#define SF_DG_REC(g) ((uint8_t *)sfDgInfos + (g)->id * 76)
#define SF_DG_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    if (from != -1) {
        if (sfDgInfos[from].gobj->id != sfDgPlayer) {
            weapon = SF_DG_ATT(SF_DG_REC(sfDgInfos[from].gobj));
        } else {
            weapon = sfDgWeapon;
        }
    } else {
        weapon = -1;
    }
#undef SF_DG_REC
#undef SF_DG_ATT
    target = sfDgInfos[to].gobj;
    if (from != -1) {
        attacker = sfDgInfos[from].gobj;
    } else {
        attacker = 0;
    }
    if (from == sfDgPlayer && SfByte_801168D1 != 0) {
        if (to == from) {
            return;
        }
        scaled = amount * 10;
        if (amount < scaled) {
            amount = scaled;
        } else {
            amount = 32767;
        }
    }
    if (target->kind == 2 && target->tune != 0 && !(target->tune->flags & 0x200)) {
        return;
    }
    if (type != 2194 && weapon == 16) {
        if (to == attacker->aim->targetId) {
            if (to == sfDgPlayer && mLosOverride.active != 0) {
                pos = mLosOverride.pos;
            } else {
                pos = attacker->aim->targetPos;
            }
        } else {
            pos = attacker->aim->aimPos;
        }
        sfDgGrenade(from, pos);
        return;
    }
    if (by != sfDgPlayer && to != 666 && sfDgModels[sfDgInfos[to].model * 10] == 46) {
        return;
    }
    special = 0;
    if (sfDgLevel == 4 && target->health->health == 32767) {
        special = target->cas != 0;
    }
    target->health->from = from;
    target->health->by = by;
    target->health->amount = (from != -1 && (target->b32 & 0x10)) ? 0 : amount;
    target->health->type = type;
    if (target->cas != 0 && target->health->health > 0 && !special) {
        sfDgCasRequest(to, 14);
    } else {
        sfDgCas(to, 14);
        if (special) {
            sfDgLevelHook(target);
        }
    }
}
#endif


/* SF1 unit: main_a_retail part 167 of 278 */
/* DamageGOBJHierarchy: retail 0x8006A080, 240 bytes; prototype 0x80069238 (SIPHON.MAP). */
void DamageGOBJHierarchy(int16_t id, int16_t damage)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    SfLevelObjectRecord76 *info;
    uint8_t *gobj;
    int16_t child;
    info = gameObjectsInfo;
    gobj = *(uint8_t **)((uint8_t *)&info[id] + 52);
    child = (int16_t)*(int32_t *)((uint8_t *)&info[id] + 48);
    while (child != -1) {
        if (*(uint8_t **)((uint8_t *)&info[child] + 52) != 0) {
            DamageGOBJ(-1, damage, child, *(int16_t *)(*(uint8_t **)(gobj + 24) + 12), 15);
        }
        info = gameObjectsInfo;
        child = (int16_t)*(int32_t *)((uint8_t *)&info[child] + 48);
    }
}


/* SF1 unit: main_a_retail part 221 of 278 */
/* DamageDestroyAssociatedObjects: retail 0x8006A170, 328 bytes; prototype 0x80069328 (SIPHON.MAP). */
void DamageDestroyAssociatedObjects(int16_t refID, int16_t damage, int16_t type)
{
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if ((i != 666) ? (gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00 == type) : (type == i)) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[i] + 52);
            if (gobj != 0) {
                int16_t id = *(int16_t *)(gobj + 2);
                if (*(int32_t *)((uint8_t *)&gameObjectsInfo[id] + 48) == refID)
                    DamageGOBJ(-1, damage, id, *(int16_t *)(*(uint8_t **)(gobj + 24) + 8), 15);
            }
        }
    }
}


/* SF1 unit: damage_controls */
#include "sf/recovered.h"

uint32_t DamageDestroyImmediately(int32_t reason, int32_t index)
{
    uint32_t state = SF_DAMAGE_OBJECT_STATE(index);
    uint32_t hook, result;
    SF_DAMAGE_BYTE(state + 0x23u) |= 2u;
    state = SF_DAMAGE_WORD(state + 0x18u);
    hook = SF_DAMAGE_HOOK;
    result = 0xffffffffu;
    SF_DAMAGE_HALF(state + 8u) = -1;
    if (hook != 0u)
        result = SF_DAMAGE_CALL(hook, (int16_t)index, (int16_t)reason);
    return result;
}

/* SF1 unit: demo_map_matches part 189 of 270 */
/* 0x8006A330: DamageKillGobjWithKind (authored name; retail-only helper with no counterpart in either MAP). Retail-only kill helper used by DamageKillAllPeople and other kill paths: stores the damage kind in the object's health block, clears its +4 halfword, records the attacker id, sums the two health halfwords into +12 and requests CAS action 14 through DamageGobjCAS. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void DamageKillGobjWithKind(void *object, void *by, int16_t kind)
{
    typedef struct SfDkHealth { uint8_t pad00[4]; int16_t h04; uint16_t h06; uint16_t h08; uint16_t h0A; uint16_t h0C; int16_t kind; } SfDkHealth;
    typedef struct SfDkObj { uint8_t pad00[2]; int16_t id; uint8_t pad04[20]; SfDkHealth *health; } SfDkObj;
    extern void sfDkCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    SfDkObj *obj = object;

    obj->health->kind = kind;
    obj->health->h04 = -1;
    obj->health->h0A = ((SfDkObj *)by)->id;
    obj->health->h0C = obj->health->h06 + obj->health->h08;
    sfDkCas(obj->id, 14);
}
#endif

/* 0x8006A398: DamageKillAllPeople (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Kills every active object in the level: for each game-object runtime in state 1 or 2, destroys it immediately when it is a state-2 object whose NPC byte +77 is -1, otherwise kills it through DamageKillGobjWithKind with the attacker runtime and damage kind; then sets NPCEndActivationFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void DamageKillAllPeople(int32_t by, int16_t kind)
{
    typedef struct SfDkNpc { uint8_t pad00[77]; int8_t b4D; } SfDkNpc;
    typedef struct SfDkObj { uint8_t pad00[28]; SfDkNpc *npc; uint8_t pad20[2]; uint8_t state; } SfDkObj;
    typedef struct SfDkInfo { uint8_t pad00[52]; SfDkObj *runtime; uint8_t pad38[20]; } SfDkInfo;
    extern SfDkInfo *sfDkInfos __asm__("gameObjectsInfo");
    extern int32_t sfDkCount __asm__("gLevelGameObjCount");
    extern uint8_t sfDkEnd __asm__("NPCEndActivationFlag");
    extern uint32_t DamageDestroyImmediately(int32_t reason, int32_t index);
    extern void DamageKillGobjWithKind(void *object, void *by, int16_t kind);
    SfDkObj *obj;
    int32_t i;

    for (i = 0; i < sfDkCount; i++) {
        obj = sfDkInfos[i].runtime;
        if (obj != 0 && (obj->state == 1 || obj->state == 2)) {
            if (obj->state == 2 && obj->npc->b4D == -1) {
                DamageDestroyImmediately(by, i);
            } else {
                DamageKillGobjWithKind(obj, sfDkInfos[by].runtime, kind);
            }
        }
    }
    sfDkEnd = 1;
}
#endif


/* SF1 unit: claude_main_r8 part 1 of 2 */
/* Claude match-main round 8 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8006A4B8: DamageRadius (prototype SIPHON.MAP name, damage.c; the existing external binding DamageRadius used by LIGHTObjDispatch and the demo-map matches becomes this definition; inventory entry sub_8006A4B8). Radius damage: walks the displayed animations of the camera list and then the player, skips non-object animations, the owner unless self is set, dead or untargetable objects, model type 2 (except object 666) and non-NPCs for kind 18; takes the fuzzy distance from the blast centre to the object (the player uses mLosOverride while its word 3 is set), drops objects beyond outer, line-of-sight tests the player against geometry and blocking objects, then applies full damage inside inner (setting NPCs on fire and counting survivors for large kind 17 blasts) or linear falloff to outer, records the blast origin (SfDamageBlastOrigin) and returns 1 at once for kind 18. Returns the survivor count. Retail differs from the prototype in the line-of-sight and mLosOverride steps (as in SF2), the object 666 exemption and the early return. The blocking-object test is the static inline SfDamageGobjBlocksBlast from sf/main_a_inline.h (as the SF2 DamageRadius match found; written as an expression the loop hoists the 0x90000 constant). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t DamageRadius(int16_t id, int32_t *pos, int32_t damage, int32_t inner, int32_t outer, int32_t kind, uint8_t self)
{
    typedef struct SfDrFrame { uint8_t pad00[20]; int32_t x, y, z; } SfDrFrame;
    typedef struct SfDrAnim { uint8_t pad00[12]; SfDrFrame *frame; uint8_t pad10[4]; uint16_t id; } SfDrAnim;
    typedef struct SfDrNode { SfDrAnim *anim; uint8_t pad04[4]; struct SfDrNode *next; } SfDrNode;
    typedef struct SfDrDisplay { uint8_t pad00[140]; SfDrNode *anims; } SfDrDisplay;
    typedef struct SfDrHealth { uint8_t pad00[8]; int16_t health; } SfDrHealth;
    typedef struct SfDrNpc { uint8_t pad00[32]; int32_t flags; } SfDrNpc;
    typedef struct SfDrGobj {
        uint8_t pad00[8];
        SfDrAnim *anim;
        uint8_t pad0c[8];
        void *target;
        SfDrHealth *healthInfo;
        SfDrNpc *npc;
        union { uint32_t flags; struct { uint8_t pad[2]; uint8_t npcState; } b; } u;
    } SfDrGobj;
    typedef struct SfDrInfo { int32_t model; uint8_t pad04[48]; SfDrGobj *runtime; uint8_t pad38[20]; } SfDrInfo;
    typedef struct SfDrModel { int16_t type; uint8_t pad02[18]; } SfDrModel;
    typedef struct SfDrHit { uint32_t pad00; uint32_t depth; uint32_t type; uint8_t pad0c[60]; SfDrAnim *object; } SfDrHit;
    typedef struct SfDrQuery {
        SfTransformVector4 *from;
        SfTransformVector4 *to;
        int32_t a;
        int32_t b;
        int32_t pad10[3];
        uint8_t *result;
        int32_t c[5];
        int32_t pad34;
    } SfDrQuery;
    extern SfDrInfo *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfDrModel *gameObjectsModelInfo_ __asm__("gameObjectsModelInfo");
    extern SfDrDisplay **gCamera_ __asm__("gCamera");
    extern SfTransformVector4 mLosOverride_ __asm__("mLosOverride");
    extern SfTransformVector4 SfDamageBlastOrigin;
    extern uint32_t losSortedCount_ __asm__("losSortedCount");
    extern SfDrHit *losHitsSorted_[] __asm__("losHitsSorted");

    extern void _LOSPoint2Point(SfDrQuery *q);
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(SfTransformVector4 *a, SfTransformVector4 *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type);
    extern void NPCPutFireOnNPCMove(int32_t id);
    SfTransformVector4 center;
    SfTransformVector4 at;
    int32_t dist;
    SfDrGobj *gobj = gameObjectsInfo_[id].runtime;
    SfDrNode *node;
    SfDrAnim *anim;
    SfDrGobj *other;
    SfTransformVector4 *ppt;
    int32_t idx;
    uint16_t objId;
    uint8_t isNpc;
    int32_t hits = 0;
    uint8_t playerSeen = 0;
    uint8_t blocked;
    int32_t amount;

    if (pos == 0) {
        center.x = gobj->anim->frame->x;
        center.y = gobj->anim->frame->y;
        center.z = gobj->anim->frame->z;
        center.y = -center.y;
    } else {
        center = *(SfTransformVector4 *)pos;
    }
    node = (*gCamera_)->anims;
    while (node != 0 || !playerSeen) {
        if (node == 0) {
            anim = ((SfDrGobj *)gObjPlayer)->anim;
        } else {
            anim = node->anim;
        }
        objId = anim->id;
        if (objId & 0x2000) {
            idx = objId & 0x3FF;
            other = gameObjectsInfo_[idx].runtime;
            isNpc = (uint32_t)(other->u.b.npcState - 1) < 2;
            if (idx == gPlayerOffset) {
                playerSeen = 1;
            }
            if ((self || id != idx) && other->healthInfo->health > 0 && other->target != 0
                && (idx == 666 || gameObjectsModelInfo_[gameObjectsInfo_[idx].model].type != 2)
                && (kind != 18 || isNpc)) {
                if (playerSeen && mLosOverride_.pad != 0) {
                    at = mLosOverride_;
                } else {
                    at.x = anim->frame->x;
                    at.y = anim->frame->y;
                    at.z = anim->frame->z;
                    at.y = -at.y;
                }
                ppt = &at;
                EGSGeometry_GetFuzzyDistancePoint2Point_(ppt, &center, &dist);
                if (dist <= 0) {
                    dist = 1;
                }
                if (dist <= outer) {
                    blocked = 0;
                    if (idx == gPlayerOffset) {
                        SfDrQuery query;
                        uint8_t result[8];
                        uint32_t i;

                        query.from = ppt;
                        query.to = &center;
                        query.a = 0;
                        query.b = 0;
                        query.result = result;
                        query.c[0] = 0;
                        query.c[1] = 0;
                        query.c[2] = 0;
                        query.c[3] = 0;
                        query.c[4] = 0;
                        _LOSPoint2Point(&query);
                        for (i = 0; i < losSortedCount_; i++) {
                            SfDrHit *hit = losHitsSorted_[i];
                            int32_t hid;

                            if ((uint32_t)dist < hit->depth) {
                                break;
                            }
                            if (hit->type == 0) {
                                blocked = 1;
                                break;
                            }
                            hid = hit != 0 && hit->type == 1 ? hit->object->id & 0x3FF : -1;
                            if (hid != -1 && SfDamageGobjBlocksBlast(gameObjectsInfo_[hid].runtime)) {
                                blocked = 1;
                                break;
                            }
                        }
                    }
                    if (!blocked) {
                        if (dist <= inner) {
                            DamageGOBJ(-1, id, idx, damage, kind);
                            if (inner >= 0x100 && dist < inner >> 1 && kind == 17) {
                                if (isNpc && !(other->npc->flags & 4) && other->healthInfo->health != 0x7FFF) {
                                    NPCPutFireOnNPCMove(idx);
                                }
                                if (other->healthInfo->health >= 2) {
                                    hits++;
                                }
                            }
                        } else {
                            amount = damage * (outer - dist) / (outer - inner);
                            DamageGOBJ(-1, id, idx, amount > 0 ? amount : 1, kind);
                        }
                        SfDamageBlastOrigin.x = center.x;
                        SfDamageBlastOrigin.y = center.y;
                        SfDamageBlastOrigin.z = center.z;
                        if (kind == 18) {
                            return 1;
                        }
                    }
                }
            }
        }
        if (node != 0) {
            node = node->next;
        }
    }
    return hits;
}
#endif


/* SF1 unit: demo_map_matches part 245 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x8006AAF0: applies explosion damage, particles, sound flags and camera shake. */
void DamageExplosion(int32_t id, void *position, uint8_t fired)
{
    typedef struct {
        int32_t x, y, z, w;
    } SfExplosionVec;
    typedef struct {
        uint8_t pad00[82];
        uint8_t effect_mode;
    } SfDamageAnim;
    typedef struct {
        uint8_t pad00[28];
        SfDamageAnim *anim;
    } SfDamageRuntime;
    typedef struct {
        uint8_t pad00[52];
        SfDamageRuntime *runtime;
        uint8_t pad38[20];
    } SfDamageObject;
    extern SfDamageObject *sfExplosionObjects __asm__("gameObjectsInfo");
    extern const SfExplosionVec sfExplosionDir __asm__("SfEffectTemplate_800120B4");
    extern const SfExplosionVec SfExplosionShake_800120C4;
    extern uint32_t SfWord_8010C5F8;
    extern int32_t gPlayerOffset;
    extern uint8_t npcGrenadeLandedCheck;
    extern void sfExplosionWeaponFired(int32_t id, int32_t weapon) __asm__("WeaponDoFiredCallback");
    extern int32_t DamageRadius(int32_t id, int32_t *position, int32_t damage,
                               int32_t inner, int32_t outer, int32_t kind, int32_t self);
    extern void ParticleExplosion(int32_t id, int32_t *position, int32_t *direction,
                                  int32_t size, int32_t count);
    extern void ParticleFire(int32_t id, int32_t *position, int32_t radius, uint32_t color,
                            int32_t a4, int32_t a5, int32_t a6);
    extern void GameCameraShakeStart(uint8_t *shake, int32_t magnitude, int32_t duration,
                                    int32_t *amplitude, uint8_t *frame, int32_t *position);
    SfExplosionVec direction = sfExplosionDir;
    SfExplosionVec shake = SfExplosionShake_800120C4;
    int32_t inner = 640;
    int32_t outer = 640;
    int32_t apply;
    int32_t damaged;

    if (fired) {
        sfExplosionWeaponFired(id, 19);
        if (id != -1) {
            SfDamageAnim *anim = sfExplosionObjects[id].runtime->anim;
            if (anim && anim->effect_mode == 9) {
                inner = 320;
                outer = 320;
            }
        }
    }
    apply = 1;
    damaged = DamageRadius((int16_t)id, position, (SfWord_8010C5F8 >> 6) & 0x3ff,
                           inner, outer, 17, apply);
    if (damaged > 0 || !fired)
        ParticleExplosion(666, position, &direction.x, 4096, apply);
    else
        ParticleExplosion(-1, position, &direction.x, 4096, apply);
    if (damaged > 0)
        ParticleFire(-1, position, 4096, (uint32_t)-1, 0, 50, 75);
    GameCameraShakeStart(0, 5, 1, &shake.x, 0, position);
    if (fired) {
        int32_t player = gPlayerOffset;
        uint8_t flags = npcGrenadeLandedCheck;
        npcGrenadeLandedCheck = id == player ? flags & ~1 : flags & ~2;
    }
}
#endif


/* SF1 unit: demo_map_matches part 240 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x8006ACEC: advances the timed gas effect and clears its flag at expiry. */
void DamageGasCloudTick(void *argument)
{
    typedef struct {
        int32_t position[4];
        int32_t object_id;
        uint32_t remaining;
        uint8_t variant;
    } SfTimedEffect;
    extern uint32_t SfEffectConfig_8010C618;
    extern int32_t gPlayerOffset;
    extern uint8_t npcGrenadeLandedCheck;
    extern int32_t rand(void);
    extern int32_t sfEffectRadius(int32_t id, void *position, int32_t damage,
                                  int32_t inner, int32_t outer, int32_t kind,
                                  int32_t self) __asm__("DamageRadius");
    extern void SysExeTickQueueTimer(void *callback, int32_t delay, int32_t data);
    SfTimedEffect *effect = argument;

    if (effect->remaining != 0) {
        int32_t radius = 384 - (((200 - effect->remaining) * 3) >> 1);
        uint32_t delay;
        sfEffectRadius((int16_t)effect->object_id, effect, (SfEffectConfig_8010C618 >> 6) & 0x3ff,
                       radius, radius, 18, 1);
        delay = rand() % 3 + 2;
        if (effect->remaining >= delay) {
            effect->remaining -= delay;
        } else {
            delay = effect->remaining;
            effect->remaining = 0;
        }
        SysExeTickQueueTimer((void *)DamageGasCloudTick, delay, (int32_t)(uintptr_t)effect);
    } else if (effect->variant) {
        int32_t id = effect->object_id;
        int32_t player = gPlayerOffset;
        uint8_t flags = npcGrenadeLandedCheck;
        npcGrenadeLandedCheck = id == player ? flags & ~1 : flags & ~2;
    }
}
#endif

#ifdef SF_PS1_MATCHING
/* Retail 0x8006AE14: starts the gas effect and schedules its first tick. */
void DamageGasCloudStart(int32_t object_id, void *position, uint8_t variant)
{
    typedef struct {
        int32_t x, y, z, w;
    } SfEffectVector;
    typedef struct {
        SfEffectVector position;
        int32_t object_id;
        uint32_t remaining;
        uint8_t variant;
    } SfTimedEffect;
    extern const SfEffectVector SfEffectTemplate_800120B4;
    extern SfTimedEffect SfEffectState_8011E880;
    extern uint32_t SfEffectConfig_8010C618;
    extern int32_t sfEffectRadius(int32_t id, void *position, int32_t damage,
                                  int32_t inner, int32_t outer, int32_t kind,
                                  int32_t self) __asm__("DamageRadius");
    extern int16_t sfEffectSong(int32_t type, int32_t song, int32_t source,
                                 int32_t position) __asm__("SysPlaySong");
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern uint8_t *sfEffectExplosion(int32_t id, void *position, int32_t vector,
                                       int32_t size, int32_t big) __asm__("ParticleExplosion");
    extern uint8_t *sfEffectFire(int32_t owner, void *position, int32_t radius,
                                  int32_t color, int32_t red, int32_t green,
                                  int32_t blue) __asm__("ParticleFire");
    extern void SysExeTickQueueTimer(void *callback, int32_t delay, int32_t data);
    extern void DamageGasCloudTick(void *argument);
    SfEffectVector initial;
    SfEffectVector *location = position;

    initial = SfEffectTemplate_800120B4;
    sfEffectRadius((int16_t)object_id, position, (SfEffectConfig_8010C618 >> 6) & 0x3ff,
                   384, 384, 18, 1);
    sfEffectSong(1, 29, 0, (int32_t)(uintptr_t)position);
    NPCSoundGobj(1, object_id, position, 960);
    sfEffectExplosion(-1, position, (int32_t)(uintptr_t)&initial, 1024, 0);
    sfEffectFire(-1, position, 5120, 0x203c5a14, 100, 0, 100);
    SfEffectState_8011E880.position.x = location->x;
    SfEffectState_8011E880.position.y = location->y;
    SfEffectState_8011E880.position.z = location->z;
    SfEffectState_8011E880.object_id = object_id;
    SfEffectState_8011E880.remaining = 195;
    SfEffectState_8011E880.variant = variant;
    SysExeTickQueueTimer((void *)DamageGasCloudTick, 5, (int32_t)(uintptr_t)&SfEffectState_8011E880);
}
#endif


