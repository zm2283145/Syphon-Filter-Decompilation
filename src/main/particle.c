/* SF1 unit: main_a_retail part 260 of 278 */
/* debug: retail 0x8004BBA8, 8 bytes; prototype 0x8004C4A4 (SIPHON.MAP). */
void debug(void)
{
}


/* SF1 unit: counterpart_matches part 90 of 127 */
#undef SF_TIN_CAMERA_ADDRESS
#undef SF_TIN_RECORDS

/* 0x8004BBB0: ParticleInit (prototype and demo MAP name). Sizes the particle group pool by level (80 groups for level 16, 88 for level 1, otherwise 40), allocates and asserts it, links each group into the free state, marks all 160 particles free, resets the particle counters and retail-only state words, creates the grenade-launcher light frames and point sources, and posts the particle-ready message. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ParticleInit(void)
{
    typedef struct SfPiGroup {
        uint8_t pad_00[22];
        int16_t unk16;
        uint8_t pad_18[6];
        int16_t head;
        int16_t id;
        uint8_t pad_22[2];
        uint8_t unk24;
        uint8_t unk25;
        uint8_t unk26;
        uint8_t unk27;
        uint8_t index;
        uint8_t pad_29[11];
    } SfPiGroup;
    typedef struct SfPiParticle {
        uint8_t pad_00[36];
        int16_t state;
        uint8_t pad_26[66];
    } SfPiParticle;
    typedef struct SfPiLight {
        uint8_t pad_00[44];
        int32_t frame;
    } SfPiLight;
    extern uint16_t gSysInfo[];
    extern int32_t SfParticleGroupCount;
    extern uint8_t *group;
    extern uint8_t *groupUpdateList;
    extern int16_t groupUpdateListIndex;
    extern int16_t numActiveGroups;
    extern int16_t SfParticleActiveCount;
    extern int16_t SfParticleDefaultFloor;
    extern int16_t particleTaserState;
    extern uint8_t *SfTracerGroup;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfPiFireLight __asm__("SfFireLightGroup");
#else
    extern uint8_t **sf_host_fire_light_group(void);
#define sfPiFireLight (*sf_host_fire_light_group())
#endif
    extern uint8_t *SfPrevFireLightGroup;
    extern const char SfParticleSourceFile[];
    extern int16_t SfHalf_801166EC;
    extern int16_t SfHalf_801166FC;
    extern int16_t particleBreathFlag;
    extern uint8_t particleFireWaveFlag;
    extern int32_t SfWord_801166E0;
    extern int32_t SfWord_80116B80;
    extern uint8_t SfByte_80116ACE;
#ifdef SF_PS1_MATCHING
    extern SfPiParticle sfPiPool[] __asm__("SfParticlePool");
    extern SfPiLight sfPiLights[] __asm__("SfGrenadeLauncherLight");
    extern int32_t sfPiFrameCreate(int32_t *frame) __asm__("EGSFrameCreate");
#else
#define sfPiPool ((SfPiParticle *)sf_draft_guest_ptr(0x80137740u))
#define sfPiLights ((SfPiLight *)sf_draft_guest_ptr(0x8011CDD8u))
#define sfPiFrameCreate(frame) EGSFrameCreate((void **)(void *)(frame), 0)
#endif
    int32_t i;

    SfParticleGroupCount = 40;
    if ((int16_t)gSysInfo[0] == 16) {
        SfParticleGroupCount = 80;
    } else if ((int16_t)gSysInfo[0] == 1) {
        SfParticleGroupCount = 88;
    }
    group = EGSMemMalloc(SfParticleGroupCount * sizeof(SfPiGroup));
    if (group == 0) {
        sf_ui_assert(1, 0, SfParticleSourceFile, 242);
    }
    groupUpdateList = EGSMemMalloc(SfParticleGroupCount + 1);
    if (groupUpdateList == 0) {
        sf_ui_assert(1, 0, SfParticleSourceFile, 244);
    }
    for (i = 0; i < SfParticleGroupCount; i++) {
        ((SfPiGroup *)group)[i].head = -1;
        ((SfPiGroup *)group)[i].unk24 = 0xFF;
        ((SfPiGroup *)group)[i].unk27 = 0;
        ((SfPiGroup *)group)[i].unk25 = 0;
        ((SfPiGroup *)group)[i].unk26 = 0;
        ((SfPiGroup *)group)[i].id = -1;
        ((SfPiGroup *)group)[i].unk16 = 0;
        ((SfPiGroup *)group)[i].index = i;
        groupUpdateList[i] = 0xFF;
    }
    groupUpdateList[SfParticleGroupCount] = 0xFF;
    groupUpdateListIndex = 0;
    SfHalf_801166EC = 0;
    for (i = 0; i < 160; i++) {
        sfPiPool[i].state = -0x8000;
    }
    SfHalf_801166FC = 0;
    numActiveGroups = 0;
    SfParticleActiveCount = 0;
    SfParticleDefaultFloor = 0;
    particleBreathFlag = 0;
    particleFireWaveFlag = 0;
    sfPiFireLight = 0;
    SfPrevFireLightGroup = 0;
    particleTaserState = 0;
    SfTracerGroup = 0;
    SfWord_801166E0 = 0;
    SfWord_80116B80 = 0;
    SfByte_80116ACE = 0;
    for (i = 0; i < 2; i++) {
        EGSDisplayPointSourceInit((int32_t)(uintptr_t)&sfPiLights[i]);
        sfPiFrameCreate(&sfPiLights[i].frame);
        EGSDisplayPointSourceFrame((int32_t)(uintptr_t)&sfPiLights[i], sfPiLights[i].frame);
        EGSDisplayPointSourceParams((int32_t)(uintptr_t)&sfPiLights[i], 100, 0x20FFFFFF);
    }
    SysPostMessage(16, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#ifndef SF_PS1_MATCHING
#undef sfPiPool
#undef sfPiLights
#undef sfPiFrameCreate
#undef sfPiFireLight
#endif

/* 0x8004C0E8: ParticlePoolAllocate (prototype and demo MAP name). Finds a free particle group, applies the per-frame count throttles unless the retail-only smoke flag bit is set, claims the requested number of free particles from the 160-entry pool, links them into the group and returns it (or the caller-supplied group). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags)
{
    typedef struct SfPpGroup {
        uint8_t pad_00[30];
        int16_t head;
        uint8_t pad_20[20];
    } SfPpGroup;
    typedef struct SfPpParticle {
        uint8_t pad_00[36];
        int16_t state;
        int16_t next;
        uint8_t pad_28[64];
    } SfPpParticle;
    extern int32_t SfParticleGroupCount;
    extern uint8_t *group;
    extern int16_t numActiveGroups;
    extern int16_t SfParticleActiveCount;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfHalf_801166EC;
    extern int16_t SfHalf_801166FC;
    extern void particleGroupAdd(uint8_t *grp);
#ifdef SF_PS1_MATCHING
    extern SfPpParticle sfPpPool[] __asm__("SfParticlePool");
#else
#define sfPpPool ((SfPpParticle *)sf_draft_guest_ptr(0x80137740u))
#endif
    SfPpGroup *found = 0;
    int32_t n = 0;
    int32_t first = -1;
    int32_t last = 0;
    int32_t i;

    if (flags == 0) {
        if (numActiveGroups < SfParticleGroupCount) {
            for (i = 0; i < SfParticleGroupCount; i++) {
                if (++SfHalf_801166FC >= SfParticleGroupCount) {
                    SfHalf_801166FC = 0;
                }
                if (((SfPpGroup *)group)[SfHalf_801166FC].head == -1) {
                    found = &((SfPpGroup *)group)[SfHalf_801166FC];
                    break;
                }
            }
        }
    } else {
        found = (SfPpGroup *)(uintptr_t)flags;
    }
    if (found != 0) {
        if (!(gParticleSmokeSize & 0x100000)) {
            if (count > 8 && SfParticleActiveCount + count > 128) {
                count >>= 2;
            }
            if (count > 3 && SfParticleActiveCount + count > 120) {
                count >>= 1;
            }
        }
        for (i = SfHalf_801166EC; i < 160; i++) {
            if (sfPpPool[i].state == -0x8000) {
                if (first < 0) {
                    first = i;
                } else {
                    sfPpPool[last].next = i;
                }
                n++;
                SfParticleActiveCount++;
                last = i;
                if (n == count) {
                    break;
                }
            }
        }
        if (first >= 0) {
            if (flags == 0) {
                sfPpPool[last].next = -1;
                particleGroupAdd((uint8_t *)found);
            } else {
                sfPpPool[last].next = found->head;
            }
            found->head = first;
            if (SfHalf_801166EC < last) {
                SfHalf_801166EC = last;
            }
        } else {
            return 0;
        }
    }
    return (uint8_t *)found;
}

/* SF1 unit: main_a_retail part 228 of 278 */
/* particleGroupAdd: retail 0x8004BE10, 64 bytes; prototype 0x8004C704 (SIPHON.MAP). */
void particleGroupAdd(uint8_t * grp)
{
    extern uint8_t * groupUpdateList;
    extern int16_t groupUpdateListIndex;
    extern int16_t numActiveGroups;
    groupUpdateList[groupUpdateListIndex] = grp[40];
    grp[41] = (uint8_t)groupUpdateListIndex;
    groupUpdateListIndex++;
    numActiveGroups++;
}

/* particleGroupDelete: retail 0x8004BE50, 140 bytes; prototype 0x8004C744 (SIPHON.MAP). */
void particleGroupDelete(uint8_t * grp)
{
    extern uint8_t * groupUpdateList;
    extern int16_t groupUpdateListIndex;
    extern int16_t numActiveGroups;
    extern uint8_t * group;
    groupUpdateListIndex--;
    numActiveGroups--;
    groupUpdateList[grp[41]] = groupUpdateList[groupUpdateListIndex];
    group[groupUpdateList[groupUpdateListIndex] * 52 + 41] = grp[41];
    groupUpdateList[groupUpdateListIndex] = 255;
}


/* SF1 unit: demo_map_matches part 31 of 270 */
/* 0x80050DD4: ParticleFuse (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns a fuse spark/smoke burst at a point with random lifetime and colour fade. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleFuse(int32_t *pos)
{
    typedef struct SfFuseVec { int32_t x, y, z, pad; } SfFuseVec;
    extern int rand(void);
    extern int32_t gParticleSmokeSize;
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, void *owner);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfFuseVec dir = { 0, 0, 0, 0 };
    SfFuseVec mask = { 7, 7, 7, 0 };
    int32_t c;
    uint8_t *g;

    ParticleInitEmitterMask(pos, (const int32_t *)&mask);
    c = (rand() & 0x3F) + 100;
    ParticleInitLifeColorFade(3, ((c << 16) + (c << 8)) | c);
    gParticleSmokeSize = 0x430;
    ParticleInitDirection((const SfVector3 *)&dir, 0x1FF, 0);
    g = ParticlePoolAllocate(4, NULL);
    if (g != NULL) {
        g[35] = 8;
        *(int16_t *)(g + 28) = 0;
        *(int16_t *)(g + 26) = 0;
        *(int32_t *)(g + 44) = 9;
        *(int32_t *)(g + 48) = 0;
        ParticleStart(g, 4);
        g[36] = 3;
    }
}
#endif

/* 0x8004BEDC: ParticleFree (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Unlinks a particle from its group's chain and returns it to the pool; frees the group when it empties. Retail checks update type 8, sets draw type 5 and the -0x8000 state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleFree(void *grp, void *particle, int32_t prev, int32_t index)
{
    typedef struct SfFreeGroup {
        int32_t opaque00;
        int32_t flags;
        uint8_t opaque08[14];
        int16_t unk16;
        uint8_t opaque18[6];
        int16_t head;
        int16_t id;
        uint8_t opaque22[2];
        uint8_t unk24;
        uint8_t unk25;
        uint8_t unk26;
        uint8_t unk27;
        uint8_t opaque28[4];
        int32_t updateType;
        int32_t drawType;
    } SfFreeGroup;
    typedef struct SfFreeParticle { uint8_t opaque00[36]; int16_t state; int16_t next; uint8_t prim[64]; } SfFreeParticle;
    extern SfCamera *sfFreeCamera[] __asm__("gCamera");
    extern SfFreeGroup *sfFreeGroupBase __asm__("group");
    extern SfFreeGroup *sfFreeFireLightGroup __asm__("SfFireLightGroup");
    extern SfFreeParticle sfFreePool[] __asm__("SfParticlePool");
    extern int16_t SfParticleActiveCount;
    extern int16_t SfHalf_801166EC;
    extern uint16_t SfHalf_801166FC;
    extern void particleGroupDelete(void *grp);
    SfAddress display;

    CameraGetDisplay(sfFreeCamera[0], &display);
    if (((SfFreeGroup *)grp)->updateType != 8) {
        if (((SfFreeGroup *)grp)->drawType != 4) {
            EGSDisplayDeletePoly((SfDisplayView *)display, (uint32_t *)((SfFreeParticle *)particle)->prim);
        } else if (((SfFreeGroup *)grp)->unk25) {
            EGSDisplayDeleteSprite((SfDisplayView *)display, (SfDisplaySprite *)((SfFreeParticle *)particle)->prim);
        }
    }
    ((SfFreeParticle *)particle)->state = -0x8000;
    SfParticleActiveCount--;
    if (index == ((SfFreeGroup *)grp)->head) {
        ((SfFreeGroup *)grp)->head = ((SfFreeParticle *)particle)->next;
        if (((SfFreeGroup *)grp)->head < 0) {
            SfHalf_801166FC = ((SfFreeGroup *)grp - sfFreeGroupBase) / sizeof(SfFreeGroup);
            ((SfFreeGroup *)grp)->unk16 = 0;
            ((SfFreeGroup *)grp)->unk27 = 0;
            ((SfFreeGroup *)grp)->unk25 = 0;
            ((SfFreeGroup *)grp)->unk26 = 0;
            ((SfFreeGroup *)grp)->drawType = 5;
            if (sfFreeFireLightGroup == (SfFreeGroup *)grp) {
                sfFreeFireLightGroup = NULL;
            }
            ((SfFreeGroup *)grp)->id = -1;
            ((SfFreeGroup *)grp)->unk24 = 0xFF;
            ((SfFreeGroup *)grp)->flags = 0;
            particleGroupDelete(grp);
        }
    } else {
        sfFreePool[prev].next = ((SfFreeParticle *)particle)->next;
    }
    ((SfFreeParticle *)particle)->next = -1;
    if (index < SfHalf_801166EC) {
        SfHalf_801166EC = index;
    }
}
#endif


/* SF1 unit: demo_map_matches part 19 of 270 */
/* 0x8004C06C: ParticleGroupFree (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Walks a particle group's pool chain and frees every particle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleGroupFree(uint8_t *group)
{
    typedef struct SfPoolParticle { uint8_t opaque00[38]; int16_t next; uint8_t opaque28[64]; } SfPoolParticle;
    extern SfPoolParticle SfParticlePool[];
    extern void ParticleFree(uint8_t *group, SfPoolParticle *particle, int32_t a2, int32_t index);
    int32_t i;
    int32_t next;
    SfPoolParticle *p;

    for (i = *(int16_t *)(group + 30); i >= 0; i = next) {
        p = &SfParticlePool[i];
        next = p->next;
        ParticleFree(group, p, i, i);
    }
}
#endif


/* SF1 unit: particle_initializers */
#include "sf/recovered.h"

void ParticleInitEmitterPoint(const SfOffset4 *point)
{
    sf_particle_emitter_kind=0;
#ifdef SF_PS1_MATCHING
    sf_particle_emitter_point=*point;
#else
    uint32_t x,y,z,fourth;
    x=PARTICLE_INPUT(const SfOffset4,point)->word[0];
    y=PARTICLE_INPUT(const SfOffset4,point)->word[1];
    z=PARTICLE_INPUT(const SfOffset4,point)->word[2];
    PARTICLE_POINT(0)=x;PARTICLE_POINT(1)=y;PARTICLE_POINT(2)=z;
    fourth=PARTICLE_INPUT(const SfOffset4,point)->word[3];
    PARTICLE_POINT(3)=fourth;
 #endif
}

void ParticleInitLifeColorNoInfrared(uint32_t life,uint32_t color)
{
    sf_particle_life_word=life;
    sf_particle_color_word=color;
    sf_particle_fade_word=0;
}

void ParticleInitDirection(const SfVector3 *direction,int32_t spread,uint32_t mode)
{
    uint32_t z,result;
    PARTICLE_DIRECTION(0)=PARTICLE_INPUT(const SfVector3,direction)->word[0]-PARTICLE_SRA(spread,1);
    PARTICLE_DIRECTION(1)=PARTICLE_INPUT(const SfVector3,direction)->word[1]-PARTICLE_SRA(spread,1);
    z=PARTICLE_INPUT(const SfVector3,direction)->word[2];
    sf_particle_spread_word=PARTICLE_SRA(spread,8);
    sf_particle_direction_mode=mode;
    result=z-PARTICLE_SRA(spread,1);PARTICLE_DIRECTION(2)=result;
}

void ParticleInitNegativeDirection(const SfVector3 *direction,int32_t spread,uint32_t mode)
{
    uint32_t z,result;
    PARTICLE_DIRECTION(0)=(0u-PARTICLE_INPUT(const SfVector3,direction)->word[0])-PARTICLE_SRA(spread,1);
    PARTICLE_DIRECTION(1)=(0u-PARTICLE_INPUT(const SfVector3,direction)->word[1])-PARTICLE_SRA(spread,1);
    z=PARTICLE_INPUT(const SfVector3,direction)->word[2];
    sf_particle_spread_word=PARTICLE_SRA(spread,8);
    sf_particle_direction_mode=mode;
    result=(0u-z)-PARTICLE_SRA(spread,1);PARTICLE_DIRECTION(2)=result;
}

/* SF1 unit: main_a_retail part 26 of 278 */
/* ParticleFindGroup: retail 0x8004FCB4, 108 bytes; prototype 0x8005080C (SIPHON.MAP). */
void * ParticleFindGroup(int32_t id)
{
    extern int32_t SfParticleGroupCount;
    extern uint8_t * group;
    typedef struct Group { uint8_t opaque_00[30]; int16_t state_1e; int16_t id_20; uint8_t opaque_22[18]; } Group;
    int32_t i;
    Group *found = 0;
    for (i = 0; i < SfParticleGroupCount; i++) {
        Group *entry = &((Group *)group)[i];
        if (entry->state_1e >= 0 && entry->id_20 == id) {
            found = entry;
            break;
        }
    }
    return found;
}

/* ParticleInitEmitterMask: retail 0x8004C38C, 136 bytes; prototype 0x8004CC60 (SIPHON.MAP). */
void ParticleInitEmitterMask(const int32_t * origin, const int32_t * mask)
{
    extern int32_t SfParticleEmitterMaskFlag;
    extern SfEmitterVec4 SfParticleEmitterMask;
    extern int32_t SfParticleEmitterOrigin[4];
    SfParticleEmitterMaskFlag = 1;
    SfParticleEmitterMask = *(const SfEmitterVec4 *)mask;
    SfParticleEmitterOrigin[0] = origin[0] - (SfParticleEmitterMask.x >> 1);
    SfParticleEmitterOrigin[1] = origin[1] - (SfParticleEmitterMask.y >> 1);
    SfParticleEmitterOrigin[2] = origin[2] - (SfParticleEmitterMask.z >> 1);
}


/* SF1 unit: main_a_retail part 181 of 278 */
/* ParticleUpdateGrenadeLauncher: retail 0x80050980, 304 bytes; prototype 0x800513D4 (SIPHON.MAP). */
void ParticleUpdateGrenadeLauncher(uint8_t *particle)
{
    extern SfMainAParticle SfParticlePool[];
    extern int32_t rsin(int32_t angle);
    extern int rand(void);
    extern void ParticleHitWall(void *gobj, void *point, void *normal, uint32_t color);
    extern void EGSDisplayPointSourceParams(int32_t a1, int16_t a2, int32_t a3);
    extern int32_t SfGrenadeLauncherLight[];
    int32_t *data = (int32_t *)&SfParticlePool[*(int16_t *)(particle + 30)];
    int32_t pos[3];
    int32_t s;
    int32_t color;
    data[0] += data[4];
    data[1] += data[5];
    data[2] += data[6];
    *(int16_t *)((uint8_t *)data + 98) += *(int16_t *)((uint8_t *)data + 100);
    s = *(int16_t *)(particle + 26) * rsin(*(int16_t *)((uint8_t *)data + 98));
    pos[0] = data[0] >> 12;
    pos[1] = (data[1] + s) >> 12;
    pos[2] = data[2] >> 12;
    color = (((rand() & 0x7f) + 32) << 8) + 255;
    ParticleHitWall((void *)-1, pos, data + 4, (uint32_t)color);
    EGSDisplayPointSourceParams((int32_t)(uintptr_t)SfGrenadeLauncherLight, 100, color);
    EGSFrameSetPosition((SfFrame *)(uintptr_t)SfGrenadeLauncherLight[11], 0, (const SfVector3 *)pos);
}

/* ParticleInitEmitterXZPlane: retail 0x8004C414, 436 bytes; prototype 0x8004CCE8 (SIPHON.MAP). */
void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, int32_t *size)
{
    extern int32_t SfParticleEmitterMaskFlag;
    extern SfEmitterVec4 SfParticleEmitterMask;
    extern int32_t SfParticleEmitterOrigin[4];
    extern int32_t SfParticleEmitterEnd[4];
    extern int32_t SfParticleEmitterLineSlope;
    int32_t dx = p2[0] - p1[0];
    int32_t dz = p2[2] - p1[2];
    if (dx == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = 0;
        mask[1] = size[1];
        mask[2] = size[2];
        center[0] = p1[0];
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = (p1[2] + p2[2]) >> 1;
        ParticleInitEmitterMask(center, mask);
    } else if (dz == 0) {
        int32_t center[4];
        int32_t mask[4];
        mask[0] = size[0];
        mask[1] = size[1];
        mask[2] = 0;
        center[0] = (p1[0] + p2[0]) >> 1;
        center[1] = (p1[1] + p2[1]) >> 1;
        center[2] = p1[2];
        ParticleInitEmitterMask(center, mask);
    } else {
        int32_t slope = (dz << 8) / dx;
        SfParticleEmitterMaskFlag = 3;
        *(SfEmitterVec4 *)SfParticleEmitterOrigin = *(SfEmitterVec4 *)p1;
        *(SfEmitterVec4 *)SfParticleEmitterEnd = *(SfEmitterVec4 *)p2;
        SfParticleEmitterMask.x = 127;
        SfParticleEmitterMask.y = size[1];
        SfParticleEmitterLineSlope = slope;
    }
}


/* SF1 unit: main_a_retail part 18 of 278 */
/* ParticleInitAngle: retail 0x8004C5C8, 20 bytes; prototype 0x8004CE9C (SIPHON.MAP). */
void ParticleInitAngle(int32_t x, int32_t y, int32_t z)
{
    extern int32_t SfParticleAngle0;
    extern int32_t SfParticleAngle1;
    extern int32_t SfParticleAngle2;
    SfParticleAngle0 = x;
    SfParticleAngle1 = y;
    SfParticleAngle2 = z;
}


/* SF1 unit: main_a_retail part 23 of 278 */
/* ParticleInitLifeColor: retail 0x8004C5F0, 100 bytes; prototype 0x8004CEC4 (SIPHON.MAP). */
void ParticleInitLifeColor(uint32_t life, uint32_t color)
{
    extern uint32_t gSniperModeWords[];
    extern uint32_t SfParticleLife;
    extern uint32_t SfParticleColor;
    extern uint32_t SfParticleColorAux;
    extern int32_t gCurrentWeapon[];
    SfParticleLife = life;
    if (gSniperModeWords[0] != 0 && gCurrentWeapon[0] == 12)
        SfParticleColor = ((int32_t)(((color >> 16) & 0xff) + ((int32_t)(color & 0xff00) >> 8) + (color & 0xff)) >> 2) << 8;
    else
        SfParticleColor = color;
    SfParticleColorAux = 0;
}


/* SF1 unit: main_a_retail part 132 of 278 */
/* ParticleInitLifeColorFade: retail 0x8004C654, 184 bytes; prototype 0x8004CF28 (SIPHON.MAP). */
void ParticleInitLifeColorFade(int32_t life, uint32_t color)
{
    extern uint32_t gSniperModeWords[];
    extern int32_t gCurrentWeapon[];
    extern uint32_t SfParticleLife;
    extern uint32_t SfParticleColor;
    extern uint32_t SfParticleColorAux;
    int32_t shift = 0;
    SfParticleLife = life;
    if (gSniperModeWords[0] != 0 && gCurrentWeapon[0] == 12)
        color = (int32_t)(((color >> 16) & 0xff) + ((int32_t)(color & 0xff00) >> 8) + (color & 0xff)) >> 2 << 8;
    SfParticleColor = color;
    SF_GTE_LZC(shift, life);
    shift = 31 - shift;
    SfParticleColorAux = ((((int32_t)(color & 0xff0000) - ((int32_t)(color & 0xff0000) >> 2)) >> shift) & 0xff0000)
        | ((((int32_t)(color & 0xff00) - ((int32_t)(color & 0xff00) >> 2)) >> shift) & 0xff00)
        | ((((int32_t)(color & 0xff) - ((int32_t)(color & 0xff) >> 2)) >> shift) & 0xff);
}


/* SF1 unit: counterpart_matches part 54 of 127 */
#undef SF_ISD_WIDTH
#undef SF_ISD_HEIGHT
#undef SF_ISD_FIRST
#undef SF_ISD_SECOND
#undef SF_ISD_BARS
#undef SF_ISD_GOBJ
#undef SF_ISD_BONES
#undef SF_ISD_INFO
#undef SF_ISD_TICK
#undef SF_ISD_LOCK_MSG
#undef SF_ISD_HEAD_MSG
#undef SF_ISD_WEAPON_MSG
#undef SF_ISD_HAND_MSG
#undef SF_ISD_BODY_MSG
#undef SF_ISD_LIMB_MSG
#undef SF_ISD_TARGET_FMT
#undef SF_ISD_ZOOM_FMT
#undef SF_ISD_SPRINTF

/* 0x8004C7B0: ParticleStart (prototype MAP name). Spawns every particle of
 * a group from the emitter, direction, life and colour words set up by the
 * ParticleInit* calls. Structure adapted from MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) and re-derived
 * against US retail: retail reads the group flags from gParticleSmokeSize
 * and does not clear bit 0x40 of the sprite packet. gCamera is read through
 * a cast so gcc 2.7 treats it as a scalar load (sched1 may hoist it above
 * the group stores); the empty asm keeps the LineF colour load after the
 * 400 argument, as upstream also needed. */
void ParticleStart(uint8_t *group, int32_t count)
{
    typedef struct SfPsVec { int32_t x, y, z, pad; } SfPsVec;
    typedef struct SfPsDir { int32_t x, y, z; } SfPsDir;
    typedef struct SfPsParticle {
        SfPsVec pos;
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint32_t prim[11];
        uint8_t pad_54[2];
        int16_t size;
        uint8_t pad_58[4];
        int16_t half;
        uint8_t pad_5e[4];
        int16_t spin;
        int16_t drift;
        uint8_t pad_66[2];
    } SfPsParticle;
    typedef struct SfPsGroup {
        uint32_t fade;
        uint32_t flags;
        uint8_t pad_08[22];
        int16_t head;
        uint8_t pad_20[2];
        uint8_t life_half;
        uint8_t pad_23[13];
        uint32_t draw_type;
    } SfPsGroup;
    extern int rand(void);
#ifdef SF_PS1_MATCHING
    extern int32_t SfParticleLife;
    extern uint32_t SfParticleColor;
    extern uint32_t SfParticleColorAux;
    extern int32_t gParticleSmokeSize;
    extern int32_t SfParticleEmitterLineSlope;
    extern int32_t SfParticleEmitterMaskFlag;
    extern int32_t SfParticleAngle0;
    extern int32_t SfParticleAngle1;
    extern int32_t SfParticleAngle2;
    extern int32_t sfPsSpread __asm__("sf_particle_spread_word");
    extern int32_t sfPsShift __asm__("sf_particle_direction_mode");
    extern SfPsVec sfPsOrigin __asm__("SfParticleEmitterOrigin");
    extern SfPsVec sfPsEnd __asm__("SfParticleEmitterEnd");
    extern SfPsVec sfPsMask __asm__("SfParticleEmitterMask");
    extern SfPsDir sfPsDir __asm__("sf_particle_direction");
    extern SfPsParticle sfPsPool[] __asm__("SfParticlePool");
    extern SfCamera *sfPsCamera[] __asm__("gCamera");
    extern uint8_t *sfPsTextures[] __asm__("gMultiTextures");
    extern void sfPsBuildPoly3F(uint32_t *packet, uint32_t color, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayBuildPoly3F");
    extern void sfPsBuildLineF(uint32_t *packet, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfPsBuildLineG(uint32_t *packet, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
#define SF_PS_LIFE SfParticleLife
#define SF_PS_COLOR SfParticleColor
#define SF_PS_FADE SfParticleColorAux
#define SF_PS_FLAGS gParticleSmokeSize
#define SF_PS_SLOPE SfParticleEmitterLineSlope
#define SF_PS_KIND SfParticleEmitterMaskFlag
#define SF_PS_ANGLE0 SfParticleAngle0
#define SF_PS_ANGLE1 SfParticleAngle1
#define SF_PS_ANGLE2 SfParticleAngle2
#define SF_PS_SPREAD sfPsSpread
#define SF_PS_SHIFT sfPsShift
#define SF_PS_ORIGIN sfPsOrigin
#define SF_PS_END sfPsEnd
#define SF_PS_MASK sfPsMask
#define SF_PS_DIR sfPsDir
#define SF_PS_POOL sfPsPool
#define SF_PS_CAMERA (*(SfCamera **)&sfPsCamera)
#define SF_PS_TEXTURE sfPsTextures[5]
#define SF_PS_POLY3F(prim, c, a, b, d) sfPsBuildPoly3F(prim, c, a, b, d)
#define SF_PS_LINEF(prim, c, a, b) sfPsBuildLineF(prim, c, a, b)
#define SF_PS_LINEG(prim, c, a, b, d) sfPsBuildLineG(prim, c, a, b, d)
#define SF_PS_BARRIER() __asm__("" : "=m"(display))
#else
    extern uint8_t *SfHostParticlePool(void);
    extern long gMultiTextures[];
#define SF_PS_WORD(address) ((int32_t)PARTICLE_HOST_WORD(address))
#define SF_PS_HOST_VEC(type, address) (*(type *)(void *)&sf_particle_host_words[((address) - 0x80100000u) / 4u])
#define SF_PS_LIFE SF_PS_WORD(0x801166D0u)
#define SF_PS_COLOR ((uint32_t)SF_PS_WORD(0x801166D4u))
#define SF_PS_FADE ((uint32_t)SF_PS_WORD(0x801166D8u))
#define SF_PS_FLAGS SF_PS_WORD(0x8011697Cu)
#define SF_PS_SLOPE SF_PS_WORD(0x80116710u)
#define SF_PS_KIND SF_PS_WORD(0x80116714u)
#define SF_PS_ANGLE0 SF_PS_WORD(0x80116718u)
#define SF_PS_ANGLE1 SF_PS_WORD(0x8011671Cu)
#define SF_PS_ANGLE2 SF_PS_WORD(0x80116720u)
#define SF_PS_SPREAD SF_PS_WORD(0x80116724u)
#define SF_PS_SHIFT SF_PS_WORD(0x80116728u)
#define SF_PS_ORIGIN SF_PS_HOST_VEC(SfPsVec, 0x8011CE48u)
#define SF_PS_END SF_PS_HOST_VEC(SfPsVec, 0x8011CE58u)
#define SF_PS_MASK SF_PS_HOST_VEC(SfPsVec, 0x8011CE68u)
#define SF_PS_DIR SF_PS_HOST_VEC(SfPsDir, 0x8011CE78u)
#define SF_PS_POOL ((SfPsParticle *)(void *)SfHostParticlePool())
#define SF_PS_CAMERA gCamera
#define SF_PS_TEXTURE ((uint8_t *)&gMultiTextures[5])
#define SF_PS_POLY3F(prim, c, a, b, d) EGSDisplayBuildPoly3F((uint32_t)(uintptr_t)(prim), (int32_t)(c), a, b, d)
#define SF_PS_LINEF(prim, c, a, b) EGSDisplayBuildLineF((uint32_t)(uintptr_t)(prim), (int32_t)(c), a, b)
#define SF_PS_LINEG(prim, c, a, b, d) EGSDisplayBuildLineG((uint32_t)(uintptr_t)(prim), (int32_t)(c), a, b, (int32_t)(d))
#define SF_PS_BARRIER() ((void)0)
#endif
#define g ((SfPsGroup *)group)
    SfAddress display;
    int32_t shift;
    uint32_t *prim;
    int32_t i;
    SfPsParticle *p;
    int16_t size;
    int32_t odd = rand() & 1;
    int32_t n = count;

    i = g->head;
    g->flags = SF_PS_FLAGS;
    g->life_half = SF_PS_LIFE >> 1;
    g->fade = SF_PS_FADE;
    shift = odd + 2;
    CameraGetDisplay(SF_PS_CAMERA, &display);
    while (i >= 0) {
        p = &SF_PS_POOL[i];
        if (SF_PS_KIND == 1) {
            p->pos.x = SF_PS_ORIGIN.x + (SF_PS_MASK.x & rand());
            p->pos.y = SF_PS_ORIGIN.y + (SF_PS_MASK.y & rand());
            p->pos.z = SF_PS_ORIGIN.z + (SF_PS_MASK.z & rand());
        } else if (SF_PS_KIND == 0) {
            p->pos = SF_PS_ORIGIN;
        } else {
            p->pos.x = SF_PS_ORIGIN.x + (rand() & SF_PS_MASK.x) * (SF_PS_END.x - SF_PS_ORIGIN.x) / SF_PS_MASK.x;
            p->pos.y = SF_PS_ORIGIN.y - (SF_PS_MASK.y & rand());
            p->pos.z = SF_PS_ORIGIN.z + (((p->pos.x - SF_PS_ORIGIN.x) * SF_PS_SLOPE) >> 8);
        }
        if (SF_PS_SPREAD != 0) {
            p->vx = SF_PS_DIR.x + ((SF_PS_SPREAD & rand()) << 8) >= 0
                ? (SF_PS_DIR.x + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT)
                : -(-(SF_PS_DIR.x + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT));
            p->vy = (SF_PS_DIR.y + ((SF_PS_SPREAD & rand()) << 8)) << SF_PS_SHIFT;
            p->vz = SF_PS_DIR.z + ((SF_PS_SPREAD & rand()) << 8) >= 0
                ? (SF_PS_DIR.z + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT)
                : -(-(SF_PS_DIR.z + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT));
        } else {
            p->vx = SF_PS_DIR.x >> (12 - SF_PS_SHIFT);
            p->vy = SF_PS_DIR.y << SF_PS_SHIFT;
            p->vz = SF_PS_DIR.z >> (12 - SF_PS_SHIFT);
        }
        p->pos.x += p->vx;
        p->pos.y += p->vy >> 12;
        p->pos.z += p->vz;
        p->life = SF_PS_LIFE + (n >> shift);
        n--;
        if (g->draw_type < 2) {
            p->color = SF_PS_COLOR;
            p->spin = rand();
            size = (SF_PS_ANGLE1 & rand()) - (SF_PS_ANGLE1 >> 1) + SF_PS_ANGLE0;
            p->size = size;
            p->half = (size >> 1) + 0x800;
            p->drift = (SF_PS_ANGLE2 & rand()) - (SF_PS_ANGLE2 >> 1);
            prim = p->prim;
            if (g->flags & 0x8000) {
                do {
                    EGSDisplayBuildPoly3FT(prim, SF_PS_COLOR, 400, 0, 400, 0, 400, 0);
                } while (0);
            } else {
                do {
                    SF_PS_POLY3F(prim, SF_PS_COLOR, 400, 400, 400);
                } while (0);
            }
        } else if (g->draw_type == 4) {
            EGSTextureCreateSprite(SF_PS_TEXTURE, (uint8_t *)p->prim, 128, 128, 0, 0);
            p->color = SF_PS_COLOR;
            goto next;
        } else if (g->draw_type == 2) {
            int32_t c = SF_PS_COLOR;
            SF_PS_BARRIER();
            prim = p->prim;
            SF_PS_LINEF(prim, c, 400, 400);
        } else if (g->draw_type == 3) {
            prim = p->prim;
            p->color = SF_PS_COLOR;
            SF_PS_LINEG(prim, 0, 400, 400, SF_PS_COLOR);
        } else {
            goto next;
        }
        do { do { do { do {
            EGSDisplayAddPoly((SfDisplayView *)(uintptr_t)display, prim);
        } while (0); } while (0); } while (0); } while (0);
    next:
        do { do { do { do {
            i = p->next;
        } while (0); } while (0); } while (0); } while (0);
    }
#undef g
#undef SF_PS_LIFE
#undef SF_PS_COLOR
#undef SF_PS_FADE
#undef SF_PS_FLAGS
#undef SF_PS_SLOPE
#undef SF_PS_KIND
#undef SF_PS_ANGLE0
#undef SF_PS_ANGLE1
#undef SF_PS_ANGLE2
#undef SF_PS_SPREAD
#undef SF_PS_SHIFT
#undef SF_PS_ORIGIN
#undef SF_PS_END
#undef SF_PS_MASK
#undef SF_PS_DIR
#undef SF_PS_POOL
#undef SF_PS_CAMERA
#undef SF_PS_TEXTURE
#undef SF_PS_POLY3F
#undef SF_PS_LINEF
#undef SF_PS_LINEG
#undef SF_PS_BARRIER
#ifndef SF_PS1_MATCHING
#undef SF_PS_WORD
#undef SF_PS_HOST_VEC
#endif
}

/* 0x800549DC: ParticleDisplayPolyWorld (prototype MAP name). Draws debris
 * particles as world-space triangles spinning in the XY (mode 3) or ZY
 * (mode 6) plane, freeing a particle when any vertex falls behind the
 * camera. Structure adapted from MrSapps/UnfilteredSyphon (upstream
 * 8950f27, used with the author's permission) and re-derived against US
 * retail, which drops the prototype's per-particle frame counter. The
 * do/while(0) around the colour load keeps it ahead of the mode test. */
void ParticleDisplayPolyWorld(uint8_t *group)
{
    typedef struct SfWorldVertex { int16_t angle; int16_t radius; int16_t offset; } SfWorldVertex;
    typedef struct SfWorldParticle {
        int32_t x, y, z;
        uint8_t pad_0c[20];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint8_t prim[40];
        SfWorldVertex verts[3];
        int16_t angle;
        uint8_t pad_64[4];
    } SfWorldParticle;
    typedef struct SfWorldPoly { uint32_t tag; int32_t depth; uint8_t pad_08[4]; uint32_t rgb; int32_t xy[6]; } SfWorldPoly;
    typedef struct SfWorldVec { int32_t x, y, z, pad; } SfWorldVec;
#ifdef SF_PS1_MATCHING
    extern SfWorldParticle sfWorldPool[] __asm__("SfParticlePool");
#define SF_WORLD_POOL sfWorldPool
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_WORLD_POOL ((SfWorldParticle *)(void *)SfHostParticlePool())
#endif
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t rcos(int32_t angle);
    extern int32_t rsin(int32_t angle);
    SfWorldVec screen;
    SfWorldVec v;
    SfWorldVec w;
    SfWorldParticle *p;
    SfWorldPoly *poly;
    int32_t angle;
    int32_t i;
    int32_t prev;
    uint32_t color;
    int32_t xy2;
    int32_t xy0;
    int32_t xy1;
    int32_t depth;
    int32_t bias;

    prev = 0;
    i = *(int16_t *)(group + 30);
    xy2 = 0x7FFFFFFF;
    while (i >= 0) {
        p = &SF_WORLD_POOL[i];
        angle = p->angle;
        if (p->life > 0) {
            if (p->life < *(uint8_t *)(group + 34))
                p->color -= *(uint32_t *)group;
            do {
                color = p->color;
            } while (0);
            if (*(uint8_t *)(group + 37) == 3) {
                v.x = p->x + ((p->verts[0].radius * rcos(angle + p->verts[0].angle)) >> 12);
                v.y = p->y + ((p->verts[0].radius * rsin(angle + p->verts[0].angle)) >> 12);
                v.z = p->z + p->verts[0].offset;
                EGSDisplayTransformWorldToScreen(&v, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                xy0 = (uint16_t)screen.x - (screen.y << 16);
                v.x = p->x + ((p->verts[1].radius * rcos(angle + p->verts[1].angle)) >> 12);
                v.y = p->y + ((p->verts[1].radius * rsin(angle + p->verts[1].angle)) >> 12);
                v.z = p->z + p->verts[1].offset;
                EGSDisplayTransformWorldToScreen(&v, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                xy1 = (uint16_t)screen.x - (screen.y << 16);
                v.x = p->x + ((p->verts[2].radius * rcos(angle + p->verts[2].angle)) >> 12);
                v.y = p->y + ((p->verts[2].radius * rsin(angle + p->verts[2].angle)) >> 12);
                v.z = p->z + p->verts[2].offset;
                EGSDisplayTransformWorldToScreen(&v, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                prev = i;
                xy2 = (uint16_t)screen.x - (screen.y << 16);
            } else if (*(uint8_t *)(group + 37) == 6) {
                w.z = p->z + ((p->verts[0].radius * rcos(angle + p->verts[0].angle)) >> 12);
                w.y = p->y + ((p->verts[0].radius * rsin(angle + p->verts[0].angle)) >> 12);
                w.x = p->x + p->verts[0].offset;
                EGSDisplayTransformWorldToScreen(&w, (int32_t *)&screen);
                xy0 = (uint16_t)screen.x - (screen.y << 16);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                w.z = p->z + ((p->verts[1].radius * rcos(angle + p->verts[1].angle)) >> 12);
                w.y = p->y + ((p->verts[1].radius * rsin(angle + p->verts[1].angle)) >> 12);
                w.x = p->x + p->verts[1].offset;
                EGSDisplayTransformWorldToScreen(&w, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                xy1 = (uint16_t)screen.x - (screen.y << 16);
                w.z = p->z + ((p->verts[2].radius * rcos(angle + p->verts[2].angle)) >> 12);
                w.y = p->y + ((p->verts[2].radius * rsin(angle + p->verts[2].angle)) >> 12);
                w.x = p->x + p->verts[2].offset;
                EGSDisplayTransformWorldToScreen(&w, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                } else {
                    prev = i;
                    xy2 = (uint16_t)screen.x - (screen.y << 16);
                }
            }
        done:
            if (xy2 != 0x7FFFFFFF) {
                if (*(uint32_t *)(group + 4) & 0x8000) {
                    poly = (SfWorldPoly *)p->prim;
                    if (color & 0xFF000000)
                        poly->rgb = (color & 0xFFFFFF) | 0x24000000;
                    else
                        poly->rgb = color | 0x24000000;
                    if (*(uint32_t *)(group + 4) & 0x200)
                        ((uint8_t *)&poly->rgb)[3] |= 2;
                    poly->xy[0] = xy0;
                    poly->xy[2] = xy1;
                    poly->xy[4] = xy2;
                    depth = (screen.z >> 2) - (screen.z >> 4);
                    depth += (bias = *(int8_t *)(group + 38) - 16);
                    if (depth >= 0)
                        poly->depth = depth;
                    else
                        poly->depth = 0;
                } else {
                    poly = (SfWorldPoly *)p->prim;
                    if (color & 0xFF000000)
                        poly->rgb = (color & 0xFFFFFF) | 0x20000000;
                    else
                        poly->rgb = color | 0x20000000;
                    if (*(uint32_t *)(group + 4) & 0x200)
                        ((uint8_t *)&poly->rgb)[3] |= 2;
                    poly->xy[0] = xy0;
                    poly->xy[1] = xy1;
                    poly->xy[2] = xy2;
                    depth = (screen.z >> 2) - (screen.z >> 4);
                    depth += (bias = *(int8_t *)(group + 38) - 16);
                    if (depth >= 0)
                        poly->depth = depth;
                    else
                        poly->depth = 0;
                }
            }
        }
        i = p->next;
    }
#undef SF_WORLD_POOL
}

/* 0x800540DC: ParticleDisplayPolyFlat4 (prototype MAP name). Draws glows
 * as camera-facing sprites sized by the group's projected height, adding or
 * deleting the sprites when the glow comes into or leaves view. Structure
 * adapted from MrSapps/UnfilteredSyphon (upstream 8950f27, used with the
 * author's permission) and re-derived against US retail, which halves the
 * flicker height, scales it by the camera height word and applies the
 * depth-fog helper EGSDisplayFogPrimColor under group flag 0x200000. The inline
 * origin helpers (GNU nested inline functions on the PS1 build) keep gcc 2.7's
 * loop pass from hoisting the origin address. */
void ParticleDisplayPolyFlat4(uint8_t *group)
{
#ifdef SF_PS1_MATCHING
    auto inline int16_t SfGlowOriginX(void) { return POSITION.x - 0xC0; }
    auto inline int16_t SfGlowOriginY(void) { return POSITION.y - 0x78; }
    auto inline int16_t SfGlowScreenY(int32_t y) { y = -y; return y - SfGlowOriginY(); }
#else
#define SfGlowOriginX() ((int16_t)(POSITION.x - 0xC0))
#define SfGlowOriginY() ((int16_t)(POSITION.y - 0x78))
#define SfGlowScreenY(y) ((int16_t)(-(int32_t)(y) - SfGlowOriginY()))
#endif
    typedef struct SfGlowSprite {
        uint32_t tag;
        int16_t x, y;
        uint8_t pad_08[12];
        uint8_t r, g, b;
        uint8_t pad_17[5];
        int16_t w, h;
        uint8_t pad_20[4];
        int32_t depth;
    } SfGlowSprite;
    typedef struct SfGlowParticle {
        int32_t x, y, z;
        uint8_t pad_0c[20];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint8_t prim[58];
        int16_t angle;
        uint8_t pad_64[4];
    } SfGlowParticle;
    typedef struct SfGlowVec { int32_t x, y, z, pad; } SfGlowVec;
    typedef struct SfGlowMatrix { int16_t m[3][3]; int32_t t[3]; } SfGlowMatrix;
#ifdef SF_PS1_MATCHING
    extern SfGlowParticle sfGlowPool[] __asm__("SfParticlePool");
    extern int16_t ***sfGlowCamera[] __asm__("gCamera");
    extern int32_t sfGlowTick[] __asm__("gSystemTick");
#define SF_GLOW_POOL sfGlowPool
#define SF_GLOW_CAMERA sfGlowCamera[0]
#define SF_GLOW_TICK sfGlowTick[0]
#else
    extern uint8_t *SfHostParticlePool(void);
    extern uint32_t gSystemTick[];
#define SF_GLOW_POOL ((SfGlowParticle *)(void *)SfHostParticlePool())
#define SF_GLOW_CAMERA ((int16_t ***)(void *)gCamera)
#define SF_GLOW_TICK ((int32_t)gSystemTick[0])
#endif
#define SF_GLOW_MATRIX (*SF_GLOW_CAMERA[0])
#define SF_GLOW_SPRITE(q) ((SfGlowSprite *)(q)->prim)
    extern int32_t SfParticleGlowPhase;
    extern int32_t SfParticleGlowCount;
    extern int16_t SfCameraHeightAbs;
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t rcos(int32_t angle);
    extern uint32_t EGSDisplayFogPrimColor(uint32_t primitive, int32_t depth);
    SfGlowVec screen;
    SfAddress display[2];
    SfGlowVec pos;
    SfGlowVec up;
    SfGlowMatrix m;
    SfAddress display2[6];
    int32_t i;
    int32_t height;
    int32_t infrared;
    int32_t prev;
    int32_t added;
    int32_t scale;
    int32_t top;
    int32_t w;
    int32_t depth;
    int32_t bias;
    int16_t h;
    int32_t dy;
    SfGlowParticle *p;
    SfGlowParticle *q;
    SfGlowParticle *e;
    SfGlowParticle *f;
    SfGlowSprite *sprite;

    CameraGetDisplay((const SfCamera *)SF_GLOW_CAMERA, display);
    i = *(int16_t *)(group + 30);
    height = *(uint8_t *)(group + 35);
    infrared = ((uint8_t *)(uintptr_t)display[0])[6] & 0x10;
    m.m[0][0] = SF_GLOW_MATRIX[0];
    m.m[0][1] = -SF_GLOW_MATRIX[1];
    m.m[0][2] = SF_GLOW_MATRIX[2];
    m.m[1][0] = -SF_GLOW_MATRIX[3];
    m.m[1][1] = SF_GLOW_MATRIX[4];
    m.m[1][2] = -SF_GLOW_MATRIX[5];
    m.m[2][0] = SF_GLOW_MATRIX[6];
    m.m[2][1] = -SF_GLOW_MATRIX[7];
    m.m[2][2] = SF_GLOW_MATRIX[8];
    prev = 0;
    added = 0;
    height *= 16;
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    p = &SF_GLOW_POOL[i];
    pos.x = p->x + ((up.x * height) >> 12);
    pos.y = p->y + ((up.y * height) >> 12);
    pos.z = p->z + ((up.z * height) >> 12);
    EGSDisplayTransformWorldToScreen(&pos, (int32_t *)&screen);
    scale = 0;
    if (screen.z > 0 && (uint32_t)(screen.x + 0xFF) < 0x1FF) {
        scale = screen.y;
        EGSDisplayTransformWorldToScreen(p, (int32_t *)&screen);
        if (screen.y >= scale) {
            scale = 0;
        } else {
            top = scale - screen.y;
            scale = top << 6;
            if (*(int32_t *)group >= 0 && *(int16_t *)(group + 28) == 3)
                scale = top << 7;
            if (scale > 0x7FFF)
                scale = 0x7FFF;
        }
    }
    if (*(uint8_t *)(group + 37) == 0) {
        if (scale != 0) {
            added = 1;
            *(uint8_t *)(group + 37) = 1;
        }
    } else if (scale == 0) {
        CameraGetDisplay((const SfCamera *)SF_GLOW_CAMERA, display2);
        for (i = *(int16_t *)(group + 30); i >= 0; i = e->next) {
            e = &SF_GLOW_POOL[i];
            EGSDisplayDeleteSprite((SfDisplayView *)(uintptr_t)display2[0], (SfDisplaySprite *)e->prim);
        }
        *(uint8_t *)(group + 37) = 0;
        return;
    }
    while (i >= 0) {
        q = &SF_GLOW_POOL[i];
        sprite = SF_GLOW_SPRITE(q);
        if (i != *(int16_t *)(group + 30))
            EGSDisplayTransformWorldToScreen(q, (int32_t *)&screen);
        if (screen.z <= 0) {
            if (*(int16_t *)(group + 32) < 0) {
                ParticleFree(group, q, prev, i);
                goto next;
            }
        } else {
            if (*(int16_t *)(group + 28) == 1) {
                SfParticleGlowCount++;
                SfParticleGlowPhase += (rcos(SF_GLOW_TICK) + 0x2000) >> 6;
                SF_GLOW_SPRITE(q)->w = scale + ((scale * rcos(SfParticleGlowPhase * ((SfParticleGlowCount + 1) & 1))) >> 14);
                h = (scale + ((scale * rcos(SfParticleGlowPhase * ((SfParticleGlowCount + 1) & 3))) >> 15)) >> 1;
                SF_GLOW_SPRITE(q)->h = h;
                h += (h * (4096 - SfCameraHeightAbs)) >> 12;
                SF_GLOW_SPRITE(q)->h = h;
                dy = (h >> 8) - 0x78;
                SF_GLOW_SPRITE(q)->x = screen.x - SfGlowOriginX();
                SF_GLOW_SPRITE(q)->y = -screen.y - dy - POSITION.y;
            } else {
                w = scale;
                if (*(int32_t *)group < 0 && q->angle == 3 && w < 0x4000)
                    w *= 2;
                sprite->x = screen.x - SfGlowOriginX();
                sprite->y = SfGlowScreenY(screen.y);
                sprite->w = w;
                sprite->h = w;
            }
            depth = (screen.z >> 2) - (screen.z >> 4);
            depth += (bias = *(int8_t *)(group + 38) - 16);
            if (depth >= 0)
                sprite->depth = depth;
            else
                sprite->depth = 0;
            do {
                sprite->tag &= 0x7FFFFFFF;
            } while (0);
            if (infrared) {
                sprite->r = 0;
                sprite->g = (uint32_t)(((uint8_t *)&q->color)[2] + ((uint8_t *)&q->color)[1] + ((uint8_t *)&q->color)[0]) >> 2;
                sprite->b = 0;
            } else {
                sprite->r = q->color;
                sprite->g = q->color >> 8;
                sprite->b = ((uint16_t *)&q->color)[1];
            }
            if (*(uint32_t *)(group + 4) & 0x200000)
                EGSDisplayFogPrimColor((uint32_t)(uintptr_t)sprite, screen.z);
        }
        prev = i;
    next:
        i = q->next;
    }
    if (added) {
        for (i = *(int16_t *)(group + 30); i >= 0; i = f->next) {
            f = &SF_GLOW_POOL[i];
            EGSDisplayAddSprite((SfDisplayView *)(uintptr_t)display[0], (SfDisplaySprite *)f->prim);
        }
    }
#undef SF_GLOW_SPRITE
#undef SF_GLOW_MATRIX
#undef SF_GLOW_TICK
#undef SF_GLOW_CAMERA
#undef SF_GLOW_POOL
#ifndef SF_PS1_MATCHING
#undef SfGlowScreenY
#undef SfGlowOriginY
#undef SfGlowOriginX
#endif
}

/* 0x80050ED8: ParticleHitSnow (prototype MAP name). Spawns a burst of
 * snow flecks and a fading puff at the hit point; class-3 models get the
 * larger burst. Reconstructed from the US retail code (which drops the
 * prototype's floor-height test and parks the first burst 32 units above
 * the hit) with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the
 * author's permission) as orientation. The mask and direction vectors are
 * compiler-generated .rodata copies. */
void *ParticleHitSnow(int32_t id, int32_t *pos, int32_t unused)
{
    typedef struct SfSnowVec { int32_t x, y, z, pad; } SfSnowVec;
    typedef struct SfSnowGroup { uint8_t pad_00[26]; int16_t wind; int16_t floor; uint8_t pad_1e[5]; uint8_t kind; uint8_t pad_24[8]; int32_t update; int32_t draw; } SfSnowGroup;
    extern int32_t gParticleSmokeSize;
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#endif
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    int32_t big = 0;
    SfSnowVec mask = { 7, 7, 7, 0 };
    SfSnowVec dir = { 0, 4096, 0, 0 };
    SfSnowVec *pMask = &mask;
    SfSnowVec *pDir = &dir;
    int32_t speed;
    int32_t count;
    SfSnowGroup *g;

    (void)unused;
    if (id != 666) {
        big = gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 3;
    }
    ParticleInitEmitterPoint((const SfOffset4 *)pos);
    ParticleInitLifeColor(16, 0xA08282);
    gParticleSmokeSize = 0x692;
    speed = big + 3;
    ParticleInitDirection((const SfVector3 *)pDir, 0x1FFF, speed);
    count = big * 8 + 8;
    g = (SfSnowGroup *)ParticlePoolAllocate(count, 0);
    if (g != 0) {
        g->kind = 3;
        g->floor = pos[1] - 32;
        g->wind = -0x1000;
        g->update = 7;
        g->draw = 3;
        ParticleStart((uint8_t *)g, count);
    }
    ParticleInitEmitterMask(pos, (const int32_t *)pMask);
    gParticleSmokeSize = 0x630;
    ParticleInitDirection((const SfVector3 *)pDir, 0x1FFF, speed);
    ParticleInitLifeColorFade(4, 0xFFFFFF);
    g = (SfSnowGroup *)ParticlePoolAllocate(count, 0);
    if (g != 0) {
        g->kind = 3;
        g->update = 7;
        g->floor = 0;
        g->wind = 0;
        g->draw = 3;
        ParticleStart((uint8_t *)g, count);
    }
    return g;
}


/* SF1 unit: demo_map_matches part 55 of 270 */
/* 0x8004CD24: ParticleDamageDelay (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Returns the frame delay before a shot's damage lands: zero for sniper-mode player rifles, melee attitudes and unarmed models, otherwise the distance from the shooter's weapon tip (or a muzzle point projected from the gun frame) to the target, scaled by 1/128 for weapon 16 and (d-512)/512 otherwise. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t ParticleDamageDelay(int32_t id, int32_t *target)
{
    extern uint8_t *sfPddInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfPddModels __asm__("gameObjectsModelInfo");
    extern int32_t sfPddPlayer __asm__("gPlayerOffset");
    extern int32_t sfPddSniper __asm__("gSniperMode");
    extern int32_t sfPddWeapon __asm__("gCurrentWeapon");
    extern void sfPddTip(uint8_t *gobj, int32_t *tip) __asm__("WeaponGetTip");
    extern int32_t sfPddMul(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    extern void sfPddDist(int32_t *a, int32_t *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
#define SF_PDD_REC(g) (sfPddInfos + *(int16_t *)((g) + 2) * 76)
#define SF_PDD_ATT(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    int32_t tip[3];
    int32_t dir[3];
    int32_t dist;
    uint8_t *gobj;
    uint8_t *gun;
    int32_t att;
    int32_t delay;

    gobj = *(uint8_t **)(sfPddInfos + id * 76 + 52);
    att = SF_PDD_ATT(SF_PDD_REC(gobj));
    if (sfPddSniper && id == sfPddPlayer && (att == 12 || att == 13 || att == 18)) {
        return 0;
    }
    if (att == 6 || att == 7) {
        return 0;
    }
    if ((gobj[34] == 1 || gobj[34] == 2)
        && (id == sfPddPlayer || (*(int32_t *)(*(uint8_t **)(gobj + 28) + 32) & 0x200))) {
        sfPddTip(gobj, tip);
    } else {
        if (*(int16_t *)(gobj + 2) == 666) {
            return 0;
        }
        if (*(int16_t *)(sfPddModels + *(int32_t *)SF_PDD_REC(gobj) * 20) != 3) {
            return 0;
        }
        gun = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 16);
        tip[0] = *(int32_t *)(gun + 20);
        tip[1] = *(int32_t *)(gun + 24);
        tip[2] = *(int32_t *)(gun + 28);
        tip[1] = -tip[1];
        dir[0] = *(int16_t *)(gun + 4);
        dir[1] = *(int16_t *)(gun + 10);
        dir[2] = *(int16_t *)(gun + 16);
        dir[1] = -dir[1];
        dir[0] = sfPddMul(dir[0], 256);
        dir[1] = sfPddMul(dir[1], 256);
        dir[2] = sfPddMul(dir[2], 256);
        tip[0] += dir[0];
        tip[1] += dir[1];
        tip[2] += dir[2];
    }
    sfPddDist(tip, target, &dist);
    if ((*(int16_t *)(gobj + 2) != sfPddPlayer ? SF_PDD_ATT(SF_PDD_REC(gobj)) : sfPddWeapon) != 16) {
        delay = (dist - 512) >> 9;
    } else {
        delay = dist >> 7;
    }
    if (delay < 0) {
        delay = 0;
    }
    return delay;
#undef SF_PDD_REC
#undef SF_PDD_ATT
}
#endif


/* SF1 unit: claude_main_r3 part 14 of 35 */
/* 0x8004D044: ParticleTaserRandomizeColor (retail inventory name). Gives the four taser particle groups (gTaserGobjID | i<<12 | 0x4000) a random colour word 0x8000FF00 | (rand()&31)<<16. Match-main round 3, reconstructed from the US retail executable. */
void ParticleTaserRandomizeColor(void)
{
    extern int16_t gTaserGobjID;
    extern void *ParticleFindGroup(int32_t id);
    extern int rand(void);
    uint32_t *found;
    int32_t i;

    for (i = 0; i < 4; i++) {
        found = (uint32_t *)ParticleFindGroup(gTaserGobjID | (i << 12) | 0x4000);
        if (found != 0)
            *found = ((rand() & 31) << 16) | 0x8000FF00;
    }
}


/* SF1 unit: game_shape_ports part 9 of 14 */
/* 0x8004D0CC: same instruction shape as Syphon Filter 2 (SCUS-94451) ParticleTaserRetract at 0x8006E064. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (bracket). */
void ParticleTaserRetract(void)
{
    extern short particleTaserState;
    extern uint32_t mPointSrcLights[];
    if (particleTaserState != 3) {
        particleTaserState = 3;
        if (mPointSrcLights[1])
            EGSDisplayPointSourceOff((uint32_t)(uintptr_t)&mPointSrcLights[1]);
    }
}

/* 0x8004D114: same instruction shape as Syphon Filter 2 (SCUS-94451) ParticleTaserSetTarget at 0x8006E0AC. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (bracket). */
void ParticleTaserSetTarget(int unused, int bone)
{
    extern char taserTargetBone;
    (void)unused;
    if (bone < 0)
        taserTargetBone = 0;
    else
        taserTargetBone = bone;
}


/* SF1 unit: demo_map_matches part 13 of 270 */
/* 0x8004D134: ParticleTaserGetDestination (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Taser destination: with a live target model, copies the current frame position (selected by taserTargetBone) and negates y, lowering it by 8 unless sniper mode (SfTaserSniperMode) is on; otherwise uses SniperGetTarget in sniper mode or the camera vector. Retail tests the target before the sniper flag, unlike the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleTaserGetDestination(uint8_t *target, int32_t *out)
{
    typedef struct SfTaserVec { int32_t v[4]; } SfTaserVec;
    extern uint8_t *SfTaserShooter;
    extern uint8_t taserTargetBone;
    extern uint8_t SfTaserSniperMode;
    extern SfTaserVec *SniperGetTargetVec(int16_t *) __asm__("SniperGetTarget");
    int16_t tmp[4];
    uint32_t idx;

    if (target != NULL && *(uint8_t **)(target + 8) != NULL
        && *(uint8_t ***)(*(uint8_t **)(target + 8) + 24) != NULL) {
        idx = taserTargetBone;
        out[0] = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(target + 8) + 24))[idx] + 20);
        out[1] = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(target + 8) + 24))[idx] + 24);
        out[2] = *(int32_t *)((*(uint8_t ***)(*(uint8_t **)(target + 8) + 24))[idx] + 28);
        out[1] = -out[1];
        if (!SfTaserSniperMode) {
            out[1] -= 8;
        }
    } else if (SfTaserSniperMode) {
        *(SfTaserVec *)out = *SniperGetTargetVec(tmp);
    } else {
        *(SfTaserVec *)out = *(SfTaserVec *)(*(uint8_t **)(SfTaserShooter + 20) + 116);
    }
}
#endif


/* SF1 unit: counterpart_matches part 51 of 127 */
/* 0x800546F0: ParticleUpdateGlass (prototype MAP name). Moves falling glass particles;
   particles that reach the floor spawn a small shard burst and are freed. */
void ParticleUpdateGlass(uint8_t *group)
{
    typedef struct SfGlassParticle {
        int32_t x, y, z, pad_0c;
        int32_t vx, vy, vz;
        uint8_t pad_1c[10];
        int16_t next;
        uint8_t pad_28[4];
        int32_t depth;
        uint8_t pad_30[46];
        int16_t fade;
        uint8_t pad_60[2];
        int16_t spin;
        int16_t spin_rate;
        uint8_t pad_66[2];
    } SfGlassParticle;
    extern SfGlassParticle SfParticlePool[];
    extern int16_t SfParticleActiveCount;
    extern int rand(void);
    extern int32_t gParticleSmokeSize;
    extern int32_t sub_800EA474(int32_t angle);
    extern int32_t rsin(int32_t angle);
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    int32_t mask[4] = { 31, 31, 31 };
    int32_t pos[4];
    int32_t screen[4];
    int32_t prev = 0;
    int32_t index = *(int16_t *)(group + 30);
    while (index >= 0) {
        SfGlassParticle *p = &SfParticlePool[index];
        int32_t next = p->next;
        if (p->y < *(int16_t *)(group + 28)) {
            if (!(index & 1) && SfParticleActiveCount + 12 < 120) {
                uint8_t *shards;
                p->vy = ~p->vy >> 3;
                pos[0] = p->x;
                pos[1] = *(int16_t *)(group + 28);
                pos[2] = p->z;
                ParticleInitEmitterMask(pos, mask);
                ParticleInitAngle(1365, 3, 0);
                ParticleInitLifeColor(8, 0xEF9F9F);
                gParticleSmokeSize = 802;
                ParticleInitDirection((const SfVector3 *)&p->vx, 2047, 0);
                shards = ParticlePoolAllocate(6, 0);
                if (shards != 0) {
                    int32_t j;
                    shards[35] = 4;
                    *(int16_t *)(shards + 26) = -10518;
                    *(int16_t *)(shards + 28) = 0;
                    *(int32_t *)(shards + 44) = 9;
                    *(int32_t *)(shards + 48) = 0;
                    ParticleStart(shards, 6);
                    *(int16_t *)(shards + 26) = 0;
                    shards[38] = group[38];
                    j = *(int16_t *)(shards + 30);
                    while (j >= 0) {
                        int32_t angle = rand();
                        SfGlassParticle *q = &SfParticlePool[j];
                        int32_t depth;
                        q->vx = sub_800EA474(angle) >> 8;
                        q->vy = 0;
                        q->vz = rsin(angle) >> 8;
                        EGSDisplayTransformWorldToScreen(q, screen);
                        {
                        int32_t z = screen[2];
                        int32_t bias;
                        depth = (z >> 2) - (z >> 4);
                        bias = *(int8_t *)(group + 38) - 16;
                        depth += bias;
                        if (depth >= 0)
                            q->depth = depth;
                        else
                            q->depth = 0;
                        }
                        j = q->next;
                    }
                }
            }
            ParticleFree(group, p, prev, index);
        } else {
            prev = index;
            if (p->vy >= 0)
                p->y += p->vy >> 12;
            else
                p->y -= -p->vy >> 12;
            p->spin += p->spin_rate;
            p->fade -= 3;
            p->x += p->vx;
            p->z += p->vz;
            p->vy += *(int16_t *)(group + 26);
        }
        index = next;
    }
}

/* 0x8004D278: ParticleTaser (prototype and demo MAP name). Updates the taser wire:
   tracks the shooter tip and target bone, extends or retracts the wire
   and emits its spark segments. */
void ParticleTaser(int32_t *pos)
{
    typedef struct SfTaserVec { int32_t x, y, z, pad; } SfTaserVec;
    typedef struct SfTaserBone { uint8_t pad_00[20]; int32_t x, y, z; } SfTaserBone;
#ifdef SF_PS1_MATCHING
    extern int16_t sfTaserTargetId[] __asm__("gTaserGobjID");
    extern uint8_t *sfTaserObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfTaserPlayer[] __asm__("gObjPlayer");
    extern uint8_t *sfTaserShooterSrc[] __asm__("gObjPlayer");
    extern uint8_t *sfTaserAnimSrc[] __asm__("gObjPlayer");
    extern uint32_t sfTaserSniper[] __asm__("gSniperMode");
#define SF_TASER_TARGET sfTaserTargetId[0]
#define SF_TASER_OBJECTS sfTaserObjects[0]
#define SF_TASER_PLAYER sfTaserPlayer[0]
#define SF_TASER_PLAYER2 sfTaserShooterSrc[0]
#define SF_TASER_PLAYER3 sfTaserAnimSrc[0]
#define SF_TASER_SNIPER sfTaserSniper[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gTaserGobjID;
    extern uint8_t *gObjPlayer;
#define SF_TASER_TARGET ((int16_t)gTaserGobjID)
#define SF_TASER_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_TASER_PLAYER gObjPlayer
#define SF_TASER_PLAYER2 gObjPlayer
#define SF_TASER_PLAYER3 gObjPlayer
#define SF_TASER_SNIPER gSniperMode
#endif
    extern SfTaserVec SfTaserTip;
    extern SfTaserVec SfTaserTipStart;
    extern int32_t SfTaserDirection[];
    extern int16_t SfTaserLength;
    extern int16_t SfTaserLengthStart;
    extern int16_t SfTaserSegments;
    extern uint8_t *SfTaserGroup;
    extern uint8_t *SfTaserShooter;
    extern uint8_t SfTaserPlayerAnim;
    extern uint8_t SfTaserSniperMode;
    extern uint8_t taserTargetBone;
    extern int16_t particleTaserState;
    extern int32_t gParticleSmokeSize;
    extern int32_t SfGrenadeLauncherLight[];
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern void EGSDisplayPointSourceParams(int32_t a1, int16_t a2, int32_t a3);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfTaserVec dir;
    SfTaserVec target;
    int32_t dist;
    uint8_t *gobj = 0;
    uint8_t *group;
    if (SF_TASER_TARGET >= 0)
        gobj = *(uint8_t **)(SF_TASER_OBJECTS + SF_TASER_TARGET * 76 + 52);
    WeaponGetTip(SF_TASER_PLAYER, &SfTaserTip.x);
    SfTaserShooter = SF_TASER_PLAYER2;
    SfTaserSniperMode = SF_TASER_SNIPER;
    if (gobj != 0) {
        target.x = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone]->x;
        target.y = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone]->y;
        target.z = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone]->z;
        target.y = -target.y;
    } else {
        target = *(SfTaserVec *)pos;
    }
    dir.x = SfTaserTip.x - target.x;
    dir.y = SfTaserTip.y - target.y;
    dir.z = SfTaserTip.z - target.z;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&SfTaserTip, (uint32_t)(uintptr_t)&target,
                                            (uint32_t)(uintptr_t)&dist);
    if (dist > 2560)
        SfTaserSegments = 128;
    else
        SfTaserSegments = dist / 20;
    SfTaserDirection[0] = -dir.x >> 4;
    SfTaserDirection[1] = -dir.y >> 4;
    SfTaserDirection[2] = -dir.z >> 4;
    SfTaserLength = dist >> 8;
    if (SfTaserLength < 0)
        SfTaserLength = 0;
    gParticleSmokeSize = 0x100000;
    SfTaserLengthStart = SfTaserLength;
    ParticleInitEmitterPoint((const SfOffset4 *)&target);
    ParticleInitLifeColor(1, 0xFFFFFF);
    ParticleInitDirection((const SfVector3 *)SfTaserDirection, 0, 0);
    group = ParticlePoolAllocate(32, 0);
    if (group != 0) {
        group[35] = 10;
        *(int32_t *)(group + 44) = 5;
        *(int16_t *)(group + 28) = 0;
        *(int16_t *)(group + 26) = 0;
        *(int32_t *)(group + 48) = 3;
        ParticleStart(group, 32);
        group[39] = 0;
        *(int8_t *)(group + 38) = -5;
        SfTaserTipStart = SfTaserTip;
        particleTaserState = 1;
        SfTaserGroup = group;
        EGSFrameSetPosition((SfFrame *)(uintptr_t)SfGrenadeLauncherLight[11], 0, (const SfVector3 *)&SfTaserTip);
        EGSDisplayPointSourceParams((int32_t)(uintptr_t)SfGrenadeLauncherLight, 100, 0xFF0000);
        if (SfGrenadeLauncherLight[0] == 0)
            EGSDisplayPointSourceOn((uint32_t)(uintptr_t)SfGrenadeLauncherLight);
    }
    SfTaserPlayerAnim = *(uint16_t *)(*(uint8_t **)(SF_TASER_PLAYER3 + 20) + 96);
#undef SF_TASER_TARGET
#undef SF_TASER_OBJECTS
#undef SF_TASER_PLAYER
#undef SF_TASER_PLAYER2
#undef SF_TASER_PLAYER3
#undef SF_TASER_SNIPER
}

/* 0x8004F378: iParticleExplosion (prototype MAP name). Allocates and seeds a burst
   particle group around a world position. */
uint8_t *iParticleExplosion(int32_t unused, int32_t *pos, int32_t count, int32_t type, int32_t id, int32_t size, int32_t range)
{
    typedef struct SfBurstParticle
    {
        uint8_t pad_00[4];
        int32_t y;
        uint8_t pad_08[12];
        int32_t vel_y;
        uint8_t pad_18[12];
        int16_t frame;
        int16_t next;
        uint8_t sprite[56];
        int16_t frame_start;
        int16_t texture;
        int16_t frame_base;
        uint8_t pad_66[2];
    } SfBurstParticle;
    extern long gMultiTextures[];
    extern int rand(void);
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
#ifdef SF_PS1_MATCHING
    extern SfBurstParticle sfBurstPool[] __asm__("SfParticlePool");
#define SF_BURST_POOL sfBurstPool
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_BURST_POOL ((SfBurstParticle *)(void *)SfHostParticlePool())
#endif
#define SF_BURST_FRAMES(t) (*(int16_t *)((uint8_t *)gMultiTextures + (t) * 12))
    int32_t mask[3];
    int32_t cam[3];
    int32_t dir[4] = { 0, 0, 0, 0 };
    uint8_t *group;
    SfBurstParticle *p;
    int32_t index;
    int32_t next;
    int32_t base;
    int32_t mode;
    int32_t size64;

    (void)unused;
    cam[0] = *(int32_t *)(**(uint8_t ***)gCamera + 20);
    cam[1] = *(int32_t *)(**(uint8_t ***)gCamera + 24);
    cam[2] = *(int32_t *)(**(uint8_t ***)gCamera + 28);
    cam[1] = -cam[1];
    if (id < 0)
    {
        dir[0] = pos[0] - cam[0];
        dir[1] = pos[1] - cam[1];
        dir[2] = pos[2] - cam[2];
        GTEMath_VectorNormal((uint32_t)(uintptr_t)dir, (uint32_t)(uintptr_t)dir);
        range = 1023;
        dir[0] = -dir[0] >> 5;
        dir[1] = -dir[1] >> 5;
        dir[2] = -dir[2] >> 5;
    }
    size64 = size << 6;
    mask[2] = mask[1] = mask[0] = (size64 - size) >> 12;
    ParticleInitEmitterMask(pos, mask);
    ParticleInitDirection((const SfVector3 *)dir, range, 0);
    group = ParticlePoolAllocate(count, 0);
    if (group != 0)
    {
        group[35] = 0x80;
        *(int16_t *)(group + 26) = -size << 8;
        *(int16_t *)(group + 28) = 0;
        *(int32_t *)(group + 44) = 0;
        *(int32_t *)(group + 48) = 4;
        ParticleStart(group, count);
        index = *(int16_t *)(group + 30);
        group[35] = (size64 + (size << 5)) >> 12;
        group[37] = 0;
        if (type == 0)
        {
            if (id < 0)
            {
                *(int16_t *)(group + 28) = 2;
                base = SF_BURST_FRAMES(2) - 1;
            }
            else
            {
                *(int16_t *)(group + 28) = 2;
                base = SF_BURST_FRAMES(2) - 5;
            }
            mode = 1;
        }
        else if (type == 3)
        {
            *(int16_t *)(group + 28) = 1;
            base = SF_BURST_FRAMES(1) - 1;
            mode = 1;
            *(int16_t *)(group + 26) = 0;
        }
        else
        {
            *(int16_t *)(group + 28) = type == 1 ? 3 : 4;
            base = SF_BURST_FRAMES(*(int16_t *)(group + 28)) - 1;
            mode = 3;
        }
        for (; index >= 0; index = next)
        {
            p = &SF_BURST_POOL[index];
            next = p->next;
            if (p->y < pos[1])
                p->y = pos[1] * 2 - p->y;
            p->vel_y = p->vel_y < 0 ? -p->vel_y : p->vel_y;
            p->frame = (rand() & 7) + base;
            p->frame_start = p->frame;
            EGSTextureSetSpriteTransparency((SfSprite *)p->sprite, mode);
            p->frame_base = base;
            p->texture = *(int16_t *)(group + 28);
        }
        *(int16_t *)(group + 8) = PARTICLE_POINT(0);
        *(int16_t *)(group + 10) = PARTICLE_POINT(1);
        *(int16_t *)(group + 12) = PARTICLE_POINT(2);
        *(int16_t *)(group + 32) = id;
        *(int32_t *)group = 0;
        *(int8_t *)(group + 38) = -16;
    }
    return group;
#undef SF_BURST_FRAMES
#undef SF_BURST_POOL
}

/* 0x8004F6DC: ParticleExplosion (prototype MAP name). Spawns the explosion smoke and
   fire groups for an object or world position and plays its sound. */
uint8_t *ParticleExplosion(int32_t id, int32_t *pos, int32_t unused, int32_t size, int32_t big)
{
    typedef struct SfExplosionParticle
    {
        int32_t x;
        int32_t y;
        int32_t z;
        uint8_t pad_0c[4];
        int32_t vx;
        int32_t vy;
        int32_t vz;
        uint8_t pad_1c[76];
    } SfExplosionParticle;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfParticleActiveCount;
    extern int rand(void);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern uint8_t *iParticleExplosion(int32_t unused, int32_t *pos, int32_t count, int32_t type, int32_t id, int32_t size, int32_t range);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfBlastObjects[] __asm__("gameObjectsInfo");
    extern SfLevelModelRecord20 *sfBlastModels[] __asm__("gameObjectsModelInfo");
    extern uint8_t ***sfBlastCamera[] __asm__("gCamera");
    extern SfExplosionParticle sfBlastPool[] __asm__("SfParticlePool");
#define SF_BLAST_OBJECTS sfBlastObjects[0]
#define SF_BLAST_MODELS sfBlastModels[0]
#define SF_BLAST_CAMERA sfBlastCamera[0]
#define SF_BLAST_POOL sfBlastPool
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint8_t *SfHostParticlePool(void);
#define SF_BLAST_OBJECTS gameObjectsInfo
#define SF_BLAST_MODELS gameObjectsModelInfo
#define SF_BLAST_CAMERA ((uint8_t ***)gCamera)
#define SF_BLAST_POOL ((SfExplosionParticle *)(void *)SfHostParticlePool())
#endif
    int32_t v[3];
    uint8_t *group;
    int32_t obj;
    int32_t on_object = 0;
    int32_t count;
    int32_t i;
    uint8_t ***cam;

    (void)unused;
    obj = id;
    if (id == 666)
        obj = -1;
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    gParticleSmokeSize = 16;
    count = 1;
    if (big)
        count = 3;
    if (obj >= 0 && obj != 666
        && *(int16_t *)&SF_BLAST_MODELS[*(int32_t *)&SF_BLAST_OBJECTS[obj]] == 108)
    {
        on_object = 1;
        obj = -1;
    }
    group = iParticleExplosion(obj, pos, count, 0, 0, size, 0);
    if (group != 0)
    {
        *(uint32_t *)group = 0x80000F00;
        if (on_object)
        {
            SF_BLAST_POOL[*(int16_t *)(group + 30)].x = pos[0];
            SF_BLAST_POOL[*(int16_t *)(group + 30)].y = pos[1];
            SF_BLAST_POOL[*(int16_t *)(group + 30)].z = pos[2];
            SF_BLAST_POOL[*(int16_t *)(group + 30)].vx = 0;
            SF_BLAST_POOL[*(int16_t *)(group + 30)].vy = -0x8000;
            SF_BLAST_POOL[*(int16_t *)(group + 30)].vz = 0;
        }
        if (big)
        {
            SysPlaySong(0, 0, 0, (int32_t)(uintptr_t)pos);
            *(uint32_t *)(group + 4) |= 0x80000;
            if (id == 666 && SfParticleActiveCount + 24 < 120)
            {
                ParticleInitLifeColorNoInfrared(16, 0xFFFFFF);
                gParticleSmokeSize = 0x810;
                for (i = 0; i < (rand() & 1) + 2; i++)
                {
                    group = iParticleExplosion(-1, pos, 9, 0, 666, 256, 0);
                    if (group != 0)
                    {
                        v[0] = (rand() & 0xFFF) - 2047;
                        v[2] = (rand() & 0xFFF) - 2047;
                        v[1] = 0;
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)v, (uint32_t)(uintptr_t)v);
                        *(int16_t *)(group + 14) = v[0] >> 2;
                        cam = SF_BLAST_CAMERA;
                        *(int16_t *)(group + 18) = v[2] >> 2;
                        v[0] = *(int32_t *)(**cam + 20);
                        v[1] = *(int32_t *)(**cam + 24);
                        v[2] = *(int32_t *)(**cam + 28);
                        v[1] = -v[1];
                        v[0] -= pos[0];
                        v[1] -= pos[1];
                        v[2] -= pos[2];
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)v, (uint32_t)(uintptr_t)v);
                        *(int16_t *)(group + 14) += v[0] >> 1;
                        *(int16_t *)(group + 18) += v[2] >> 1;
                        *(int16_t *)(group + 14) >>= 1;
                        *(int16_t *)(group + 18) >>= 1;
                        *(int16_t *)(group + 16) = ((rand() & 0x1FF) + 700) * 2;
                        *(int16_t *)(group + 26) = -10518;
                        *(uint32_t *)group = 0x800007FF;
                    }
                }
            }
        }
    }
    return group;
#undef SF_BLAST_OBJECTS
#undef SF_BLAST_MODELS
#undef SF_BLAST_CAMERA
#undef SF_BLAST_POOL
}

/* 0x8005554C: ParticleDisplayPolyFlat (prototype and demo MAP name). Advances each
   live flat particle, frees expired ones and emits its depth-sorted
   flat-shaded triangle. */
void ParticleDisplayPolyFlat(uint8_t *group)
{
    typedef struct SfFlatParticle {
        int32_t x, y, z;
        uint8_t pad_0c[20];
        uint32_t color;
        uint8_t pad_24[2];
        int16_t next;
        uint32_t tag;
        int32_t depth;
        uint8_t pad_30[4];
        uint32_t rgb;
        int32_t xy0;
        int32_t xy1;
        int32_t xy2;
        uint8_t pad_44[18];
        int16_t spread1;
        uint8_t pad_58[4];
        int16_t spread2;
        uint8_t pad_5e[4];
        int16_t angle;
        uint8_t pad_64[4];
    } SfFlatParticle;
    typedef struct SfFlatPoly { uint32_t tag; int32_t depth; uint8_t pad_08[4]; uint32_t rgb; int32_t xy0, xy1, xy2; } SfFlatPoly;
    typedef struct SfFlatVec { int32_t x, y, z, pad; } SfFlatVec;
#ifdef SF_PS1_MATCHING
    extern SfFlatParticle sfFlatPool[] __asm__("SfParticlePool");
    extern uint32_t sfFlatTick[] __asm__("gSystemTick");
    extern uint32_t sfFlatSniper[] __asm__("gSniperMode");
    extern int32_t sfFlatWeapon[] __asm__("gCurrentWeapon");
#define SF_FLAT_POOL sfFlatPool
#define SF_FLAT_TICK sfFlatTick[0]
#define SF_FLAT_SNIPER sfFlatSniper[0]
#define SF_FLAT_WEAPON sfFlatWeapon[0]
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_FLAT_POOL ((SfFlatParticle *)(void *)SfHostParticlePool())
    extern uint32_t gSystemTick[];
    extern int32_t gCurrentWeapon[];
#define SF_FLAT_TICK gSystemTick[0]
#define SF_FLAT_SNIPER gSniperMode
#define SF_FLAT_WEAPON gCurrentWeapon[0]
#endif
    extern int32_t SfParticleShift;
    extern int32_t getShift(int32_t size);
    extern int32_t ParticleUpdateMovement(uint8_t *group, SfFlatParticle *p);
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t rcos(int32_t angle);
    extern int32_t rsin(int32_t angle);
    SfFlatVec top;
    SfFlatVec screen;
    SfFlatVec center;
    int32_t i = *(int16_t *)(group + 30);
    int32_t prev;
    int32_t next;
    int32_t size = *(uint8_t *)(group + 35);
    int32_t depth;
    int32_t bias;
    int32_t color;
    int32_t angle;
    int32_t x;
    int32_t y;
    SfFlatParticle *p;
    SfFlatPoly *poly;
    SfFlatParticle *first = &SF_FLAT_POOL[i];

    EGSDisplayTransformWorldToScreen(first, (int32_t *)&screen);
    top.x = first->x;
    prev = 0;
    top.y = first->y + size;
    size = screen.y;
    top.z = first->z;
    EGSDisplayTransformWorldToScreen(&top, (int32_t *)&screen);
    size = screen.y - size;
    if (*(uint8_t *)(group + 36) < size)
        size = *(uint8_t *)(group + 36);
    SfParticleShift = getShift(size);
    while (i >= 0) {
        p = &SF_FLAT_POOL[i];
        angle = p->angle;
        next = p->next;
        if (*(int32_t *)(group + 44) == 9 && !ParticleUpdateMovement(group, p)) {
            ParticleFree(group, p, prev, i);
            goto cont;
        }
        poly = (SfFlatPoly *)&p->tag;
        if (p->color & 0xFF000000)
            poly->rgb = (p->color & 0xFFFFFF) | 0x20000000;
        else {
            do {
                poly->rgb = p->color | 0x20000000;
            } while (0);
        }
        if ((*(uint32_t *)(group + 4) & 2) && !((SF_FLAT_TICK + i) & 0xF)) {
            color = 0xFFFFFF;
            if (SF_FLAT_SNIPER && SF_FLAT_WEAPON == 12)
                color = 0xFF00;
            poly->rgb = color | 0x20000000;
        }
        EGSDisplayTransformWorldToScreen(p, (int32_t *)&center);
        if (center.z <= 0) {
            ParticleFree(group, p, prev, i);
        } else {
            if (!(*(uint32_t *)(group + 4) & 0x100)) {
                depth = (center.z >> 2) - (center.z >> 4) + (bias = *(int8_t *)(group + 38) - 16);
                if (depth >= 0)
                    poly->depth = depth;
                else
                    poly->depth = 0;
            }
            x = center.x + (rcos(angle) >> (12 - SfParticleShift));
            y = center.y + (rsin(angle) >> (12 - SfParticleShift));
            poly->xy0 = -(y << 16) + (uint16_t)x;
            x = center.x + (rcos(angle + p->spread1) >> (12 - SfParticleShift));
            y = center.y + (rsin(angle + p->spread1) >> (12 - SfParticleShift));
            poly->xy1 = -(y << 16) + (uint16_t)x;
            x = center.x + (rcos(angle + p->spread2) >> (12 - SfParticleShift));
            y = center.y + (rsin(angle + p->spread2) >> (12 - SfParticleShift));
            poly->xy2 = -(y << 16) + (uint16_t)x;
            if (*(uint32_t *)(group + 4) & 0x200)
                ((uint8_t *)&poly->rgb)[3] |= 2;
            prev = i;
        }
    cont:
        i = next;
    }
}


/* SF1 unit: particle_update_line */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US 0x8004D5C4. Claude's put15 draft and MrSapps/UnfilteredSyphon
 * 8950f27 particle.c:ParticleUpdateTaser, used with permission.
 * FORCED: the tick/brightness and wave/depth snapshots share lifetimes;
 * separate bias and packed color locals, far aliases and runtime offsets
 * retain the US allocation. The fourth vector word is copied with the tip. */
void ParticleUpdateTaser(uint8_t *unused)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct {
        uint32_t tag, depth, pad08, rgbc0, xy0, rgb1, xy1;
    } Line;
    typedef struct {
        uint8_t pad00[36];
        int16_t state, next;
        Line line;
        uint8_t pad44[36];
    } Particle;
    typedef struct {
        uint8_t pad00[26];
        int16_t wind, floor, head;
        uint8_t pad20[3];
        int8_t unk23, unk24;
        uint8_t pad25;
        int8_t depthBias;
        uint8_t pad27[5];
        int32_t updateType, drawType;
    } Group;
    extern int16_t particleTaserState;
    extern uint8_t *SfTaserShooter;
    extern int16_t targetId[] __asm__("gTaserGobjID");
    extern SfLevelObjectRecord76 *objects[] __asm__("gameObjectsInfo");
    extern Vec SfTaserTip, SfTaserTipStart;
    extern int32_t SfTaserDirection[];
    extern int32_t SfGrenadeLauncherLight[];
    extern Group *activeGroup __asm__("SfTaserGroup");
    extern int16_t SfTaserLength, SfTaserLengthStart, SfTaserSegments;
    extern int32_t SfTaserSagAmp, SfTaserSwingAmp;
    extern uint32_t SfTaserWavePhase;
    extern int16_t SfTaserSagStart;
    extern int32_t playerId[] __asm__("gPlayerOffset");
    extern uint32_t tick[] __asm__("gSystemTick");
    extern Particle pool[] __asm__("SfParticlePool");
    extern uint8_t SfTaserPlayerAnim;
    extern int16_t SfParticleDefaultFloor;
    extern int32_t gParticleSmokeSize;
    extern void ParticleTaserGetDestination(uint8_t *target, int32_t *out);
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(void *world, void *screen);
    /* As in SfFireLightParams, the bounded intensity arrives in a full argument word. */
    extern void lineLight(int32_t light, int32_t intensity, int32_t color) __asm__("EGSDisplayPointSourceParams");
    extern uint8_t *ParticleHitWall(int32_t id, SfOffset4 *pos, uint8_t *normal, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern void NPCSoundGobj(int32_t kind, int32_t id, void *pos, int32_t volume);
    Vec screen, pos, cur, dir;
    int32_t prev = 0;
    int32_t bright = 100;
    uint8_t *target = 0;
    int32_t i = 0;
    int32_t idx;
    int16_t n;
    int32_t by, angle, angleStep, sag, swing, phase2, phase, phaseStep;
    int32_t px, py, pz, bx, bz;
    int32_t scale, amp, shift, k, drop, wave, bias, color, sample;
    Particle *p;
    Line *line;
    Group *g;
    int32_t flag, floor, count;

    if (particleTaserState != 3 && *(int16_t *)(*(uint8_t **)(SfTaserShooter + 24) + 8) <= 0) {
        particleTaserState = 3;
    }
    if (targetId[0] >= 0) {
        target = *(uint8_t **)((uint8_t *)&objects[0][targetId[0]] + 52);
    }
    if (particleTaserState != 3) {
        ParticleTaserGetDestination(target, &SfTaserTipStart.x);
    }
    dir.x = SfTaserTip.x - SfTaserTipStart.x;
    dir.y = SfTaserTip.y - SfTaserTipStart.y;
    dir.z = SfTaserTip.z - SfTaserTipStart.z;
    GTEMath_VectorNormal((uintptr_t)&dir, (uintptr_t)&dir);
    SfTaserDirection[0] = -dir.x >> 4;
    SfTaserDirection[1] = -dir.y >> 4;
    SfTaserDirection[2] = -dir.z >> 4;
    lineLight((int32_t)(uintptr_t)SfGrenadeLauncherLight,
              rand() % 64 + 90, ((rand() & 0x7F) + 127) << 16);
    idx = activeGroup->head;
    cur = SfTaserTip;
    if (SfTaserLengthStart > 0) {
        n = --SfTaserLengthStart;
        px = n * SfTaserTip.x / SfTaserLength + (SfTaserLength - n) * SfTaserTipStart.x / SfTaserLength;
        py = n * SfTaserTip.y / SfTaserLength + (SfTaserLength - n) * SfTaserTipStart.y / SfTaserLength;
        pz = n * SfTaserTip.z / SfTaserLength + (SfTaserLength - n) * SfTaserTipStart.z / SfTaserLength;
        angle = 512;
        angleStep = ((SfTaserLength - n) << 5) / SfTaserLength;
        SfTaserSwingAmp = 0;
        SfTaserWavePhase = 0;
        swing = 0;
        SfTaserTipStart.x = px;
        SfTaserTipStart.y = py;
        SfTaserTipStart.z = pz;
        SfTaserSagAmp = SfTaserSegments * 2;
        sag = SfTaserSagAmp;
        SfTaserSagStart = sag;
        if (particleTaserState == 3) {
            SfTaserLengthStart = 0;
        } else if (n <= 0) {
            SfTaserSwingAmp = SfTaserSegments;
            if (!(rand() & 1)) {
                SfTaserSwingAmp = -SfTaserSwingAmp;
            }
            particleTaserState = 2;
            NPCSoundGobj(1, playerId[0], &SfTaserTipStart, 480);
        }
    } else {
        if (particleTaserState == 1) {
            particleTaserState = 2;
            NPCSoundGobj(1, playerId[0], &SfTaserTipStart, 480);
        }
        angle = 512;
        angleStep = 32;
        if (SfTaserSagAmp > 0) {
            SfTaserSagAmp -= SfTaserSagAmp >> 4;
        }
        if (SfTaserSwingAmp > 0) {
            SfTaserSwingAmp -= SfTaserSagAmp >> 4;
        }
        sag = (SfTaserSagAmp * rsin(SfTaserWavePhase)) >> 12;
        swing = (SfTaserSwingAmp * rsin(SfTaserWavePhase)) >> 12;
        SfTaserWavePhase += ((SfTaserSegments >> 1) * 4096) / 360;
    }
    sample = tick[0];
    phase2 = (sample & 0x7F) * (128 - SfTaserSegments / 2);
    phase = phase2;
    phaseStep = ((SfTaserSegments >> 2) * 4096) / 360;
    while (idx >= 0) {
        int32_t next;

        p = &pool[idx];
        next = p->next;
        if (particleTaserState == 3) {
            if (--p->state == 0) {
                ParticleFree(activeGroup, p, prev, idx);
                SfTaserSwingAmp = 256;
            } else {
                prev = idx;
            }
        }
        if (p->state != -32768) {
            line = &p->line;
            if (i < 8) {
                amp = swing / (8 - i);
                scale = sag;
            } else if (i >= 30 && particleTaserState == 2) {
                shift = (i - 29) * 2;
                scale = sag >> shift;
                amp = swing >> shift;
            } else {
                scale = sag;
                amp = swing;
            }
            k = 31 - i;
            pos = cur;
            bx = k * SfTaserTip.x / 31 + i * SfTaserTipStart.x / 31;
            by = k * SfTaserTip.y / 31 + i * SfTaserTipStart.y / 31;
            bz = k * SfTaserTip.z / 31 + i * SfTaserTipStart.z / 31;
            angle += angleStep;
            cur.x = bx + ((amp / 16) * rsin(phase) >> 12);
            cur.z = bz + ((amp / 16) * rcos(phase) >> 12);
            drop = (scale * (rsin(angle) - rsin(512))) >> 12;
            wave = (amp * rsin(phase2)) >> 12;
            cur.y = by + (drop + wave / 16);
            sample = drop + wave;
            phase2 += phaseStep;
            phase += phaseStep * 2;
            color = (bright << 16) + (bright << 8) + bright;
            if (color & 0xFF000000) {
                line->rgbc0 = (color & 0xFFFFFF) | 0x50000000;
            } else {
                line->rgbc0 = color | 0x50000000;
            }
            if (sample <= 0) {
                bright = (sample >> 1) + 100;
            } else {
                bright = sample + 100;
                if (bright > 200) {
                    bright = 255;
                }
            }
            if (bright < 0) {
                bright = 0;
            }
            line->rgb1 = (bright << 16) + (bright << 8) + bright;
            EGSDisplayTransformWorldToScreen(&pos, &screen.x);
            if (screen.z > 0) {
                line->xy0 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                EGSDisplayTransformWorldToScreen(&cur, &screen.x);
                if (screen.z > 0) {
                    line->xy1 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                    wave = screen.z;
                    color = (wave >> 2) - (wave >> 4);
                    bias = activeGroup->depthBias - 16;
                    color += bias;
                    if (color >= 0) {
                        line->depth = color;
                    } else {
                        line->depth = 0;
                    }
                } else {
                    line->xy0 = line->xy1 = 0x04000400;
                }
            } else {
                line->xy0 = line->xy1 = 0x04000400;
            }
            prev = idx;
        }
        i++;
        idx = next;
    }
    if (activeGroup->head < 0) {
        particleTaserState = 0;
        return;
    }
    if (particleTaserState == 2) {
        if (target != 0) {
            flag = tick[0] & 1;
        } else {
            flag = SfTaserSegments > 64;
        }
        if (SfTaserPlayerAnim != 25) {
            if (!flag) {
                g = (Group *)ParticleHitWall(-1, (SfOffset4 *)&cur, (uint8_t *)SfTaserDirection, 0xFFC8C8);
            } else {
                Vec zero = {0, 0, 0, 0};

                if (target != 0) {
                    floor = SfTaserTipStart.y - 96;
                    if (SfParticleDefaultFloor < floor) {
                        floor = SfParticleDefaultFloor;
                    }
                    count = (rand() & 1) + 1;
                } else {
                    floor = SfParticleDefaultFloor;
                    count = (rand() & 3) + 3;
                }
                gParticleSmokeSize = 64;
                ParticleInitEmitterPoint((const SfOffset4 *)&SfTaserTipStart);
                ParticleInitLifeColorFade(24, 0xFFC8C8);
                ParticleInitDirection((const SfVector3 *)&zero, 2047, 0);
                g = (Group *)ParticlePoolAllocate(count, 0);
                if (g == 0) {
                    return;
                }
                g->unk23 = 3;
                g->wind = -10518;
                g->floor = floor;
                g->updateType = 9;
                g->drawType = 0;
                ParticleStart((uint8_t *)g, count);
            }
            if (g != 0) {
                g->depthBias = -5;
                g->unk24 = 3;
            }
        }
    }
}
#endif

/* SF1 unit: counterpart_matches part 102 of 127 */
/* 0x800536C0: ParticleUpdateExplosion (prototype MAP name). Per-frame update for an explosion/fire particle group: steps the three-stage fade word (stage counters in bits 16-23, 8-15 and 0-7), hands the scene fire light to the group while its middle stage burns and releases it at the end, drifts moving groups toward the floor with a darkening smoke tint, respawns expired particles with a random lifetime around the group origin (camera-anchored, directional or radial velocity by group flags), selects the animation frame texture for each sprite, and integrates velocity with optional drag. The camera-anchored branch reads the view matrix through the pointer at 0x801166F8 (AUTHORED name SfParticleViewMatrixRef). Retail builds the frame division with the assembler divide checks (--expand-div). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ParticleUpdateExplosion(uint8_t *group)
{
    typedef struct SfExpVec { int32_t x, y, z, pad; } SfExpVec;
    typedef struct SfExpSprite {
        uint32_t attribute;
        int16_t x, y;
        uint16_t w, h;
        uint16_t tpage;
        uint8_t u, v;
        int16_t cx, cy;
        uint8_t r, g, b, pad_17;
        int16_t mx, my;
    } SfExpSprite;
    typedef struct SfExpParticle {
        SfExpVec pos;
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint8_t prim[56];
        int16_t span;
        int16_t set;
        int16_t frames;
        uint8_t pad_66[2];
    } SfExpParticle;
    typedef struct SfExpGroup {
        uint32_t fade;
        uint32_t flags;
        int16_t x, y, z;
        int16_t dx, dy, dz;
        uint8_t pad_14[6];
        int16_t wind;
        int16_t kind;
        int16_t head;
        int16_t id;
        uint8_t pad_22;
        uint8_t size;
    } SfExpGroup;
    typedef struct SfExpTexture {
        uint8_t pad_00[12];
        uint32_t pmode;
        int16_t px, py;
        uint16_t pw, ph;
        uint8_t pad_18[4];
        uint16_t cx, cy;
        uint8_t pad_20[12];
    } SfExpTexture;
    typedef struct SfExpMulti { int16_t frames; uint8_t pad_02[6]; SfExpTexture *tex; } SfExpMulti;
    typedef struct SfExpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfExpMatrix;
    extern int rand(void);
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern int16_t SfFireLightScale;
    extern int16_t SfParticleDefaultFloor;
    extern SfExpMatrix **SfParticleViewMatrixRef;
#ifdef SF_PS1_MATCHING
    extern SfExpParticle sfExpPool[] __asm__("SfParticlePool");
#define SF_EXP_POOL sfExpPool
    extern SfExpGroup *sfExpFireGroup __asm__("SfFireLightGroup");
#define SF_EXP_FIRE_GROUP sfExpFireGroup
    extern SfExpVec sfExpFirePos __asm__("SfFireLightPos");
#define SF_EXP_FIRE_POS sfExpFirePos
    extern SfExpMulti sfExpMulti[] __asm__("gMultiTextures");
#define SF_EXP_MULTI sfExpMulti
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_EXP_POOL ((SfExpParticle *)(void *)SfHostParticlePool())
    extern uint8_t **sf_host_fire_light_group(void);
#define SF_EXP_FIRE_GROUP (*(SfExpGroup **)(void *)sf_host_fire_light_group())
    extern int32_t *sf_host_fire_light_pos(void);
#define SF_EXP_FIRE_POS (*(SfExpVec *)(void *)sf_host_fire_light_pos())
    extern long gMultiTextures[];
#define SF_EXP_MULTI ((SfExpMulti *)gMultiTextures)
#endif
#define g ((SfExpGroup *)group)
    SfExpVec cam;
    SfExpVec dir;
    SfExpParticle *p;
    int32_t prev = 0;
    int32_t set = 0;
    int32_t i = g->head;
    uint32_t fade = g->fade;
    int32_t next;
    int32_t j;
    int32_t c;
    int32_t min;
    int32_t col;
    int32_t range;
    int32_t spread;
    int32_t offset;
    int32_t frame;
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t vy;
    int32_t drag;
    SfExpSprite *sprite;
    SfExpTexture *tex;

    if ((int32_t)fade < 0) {
        if (fade & 0xFF0000) {
            set = 3;
            g->fade = fade - 0x10000;
        } else if (fade & 0xFF00) {
            set = 2;
            if ((fade & 0xFF00) != 0xFF00) {
                g->fade = fade - 0x100;
            }
            if (!(g->flags & 0x800)) {
                if ((g->id & 0x3FFF) < 0xFFF && SF_EXP_FIRE_GROUP != g
                    && (SF_EXP_FIRE_GROUP == 0 || !(SF_EXP_FIRE_GROUP->flags & 0x80000))) {
                    SF_EXP_FIRE_GROUP = g;
                    SfFireLightScale = g->size;
                    SF_EXP_FIRE_POS = SF_EXP_POOL[i].pos;
                }
                if (g->id == 0) {
                    SF_EXP_FIRE_POS = SF_EXP_POOL[i].pos;
                }
            }
        } else {
            set = 3;
            if ((fade & 0xFF) != 0xFF && fade != 0x80000000) {
                g->fade = fade - 1;
            }
            if (SF_EXP_FIRE_GROUP == g) {
                SF_EXP_FIRE_GROUP = 0;
            }
        }
    }
    if ((g->flags & 0x800) && g->kind != 1) {
        g->x += g->dx >= 0 ? g->dx >> 6 : -(-g->dx >> 6);
        g->y += g->dy >= 0 ? g->dy >> 6 : -(-g->dy >> 6);
        g->z += g->dz >= 0 ? g->dz >> 6 : -(-g->dz >> 6);
        g->dy += g->wind >> 7;
        if (g->y < SfParticleDefaultFloor) {
            g->fade = 0x80000000;
            g->y = SfParticleDefaultFloor;
        }
        min = 100;
        for (c = j = g->head; c >= 0; c = p->next) {
            p = &SF_EXP_POOL[c];
            if (--p->life < min) {
                j = c;
                min = p->life;
            }
        }
        SF_EXP_POOL[j].life = 0;
        col = (g->y - SfParticleDefaultFloor) >> 1;
        if (col >= 256) {
            col = 255;
        }
        SF_EXP_POOL[j].color = (col << 16) | (col << 8) | col;
    }
    while (i >= 0) {
        p = &SF_EXP_POOL[i];
        p->life--;
        next = p->next;
        if (g->id >= 0) {
            if (p->life > 0) {
                goto show;
            }
            if (g->fade == 0x80000000) {
                ParticleFree(g, p, prev, i);
                i = next;
                continue;
            }
            if ((int32_t)g->fade < 0) {
                p->set = set;
                if (set == 3) {
                    EGSTextureSetSpriteTransparency((SfSprite *)p->prim, 3);
                    p->frames = SF_EXP_MULTI[3].frames - 1;
                } else {
                    if (!(g->flags & 0x800)) {
                        EGSTextureSetSpriteTransparency((SfSprite *)p->prim, 1);
                    } else {
                        EGSTextureSetSpriteTransparency((SfSprite *)p->prim, 3);
                    }
                    p->frames = SF_EXP_MULTI[set].frames - 5;
                }
                if (!(g->fade & 0xFFFF00)) {
                    g->size -= g->size >> 4;
                }
            }
            p->life = p->span = p->frames + (rand() & 7);
            range = g->size * 127;
            spread = range >> 7;
            p->pos.x = (spread & rand()) - (offset = range >> 8) + g->x;
            p->pos.z = (spread & rand()) - offset + g->z;
            if (g->flags & 0x2000) {
                cam.x = (*SfParticleViewMatrixRef)->t[0];
                cam.y = (*SfParticleViewMatrixRef)->t[1];
                cam.z = (*SfParticleViewMatrixRef)->t[2];
                cam.y = -cam.y;
                dir.x = (*SfParticleViewMatrixRef)->m[0][2];
                dir.y = (*SfParticleViewMatrixRef)->m[1][2];
                dir.z = (*SfParticleViewMatrixRef)->m[2][2];
                dir.y = -dir.y;
                p->pos.x = cam.x + (dir.x >> 4);
                p->pos.z = cam.z + (dir.z >> 4);
                p->pos.y = cam.y + (dir.y >> 4);
                if (g->x < 0) {
                    p->pos.x -= dir.z >> 5;
                    p->pos.z += dir.x >> 5;
                }
                if (g->x > 0) {
                    p->pos.x += dir.z >> 5;
                    p->pos.z -= dir.x >> 5;
                }
                p->vx = (rand() & 0xF) - 7;
                p->vy = ((rand() & 0xF) - 7) << 12;
                p->vz = (rand() & 0xF) - 7;
            } else if (g->flags & 0x40000) {
                if (g->kind != 1) {
                    p->pos.y = (spread & rand()) - offset + g->y;
                    spread = range >> 9;
                    p->vx = g->dx + (spread & rand()) - (range >> 10);
                    p->vy = (g->dy + (spread & rand()) - (range >> 10)) << 12;
                    p->vz = g->dz + (spread & rand()) - (range >> 10);
                }
            } else {
                range >>= 9;
                p->pos.y = (spread & rand()) + g->y;
                p->vx = (offset & rand()) - range;
                p->vy = (offset & rand()) << 10;
                p->vz = (offset & rand()) - range;
            }
        } else if (p->life <= 0) {
            ParticleFree(g, p, prev, i);
            i = next;
            continue;
        }
    show:
        frame = p->frames * p->life / p->span;
        sprite = (SfExpSprite *)p->prim;
        if ((int32_t)g->fade >= 0) {
            set = g->kind;
        } else {
            set = p->set;
        }
        tex = &SF_EXP_MULTI[set].tex[p->frames - frame];
        mode = tex->pmode & 3;
        shift = 2 - mode;
        tpage = GetTPage(mode, 0, tex->px, tex->py) & 0x1F;
        if (tpage < 16) {
            sprite->u = (tex->px - tpage * 64) << shift;
        } else {
            sprite->u = (tex->px - (tpage - 16) * 64) << shift;
        }
        sprite->v = tex->py;
        sprite->tpage = tpage;
        sprite->w = tex->pw << shift;
        sprite->h = tex->ph;
        sprite->mx = sprite->w >> 1;
        sprite->my = sprite->h >> 1;
        sprite->cx = tex->cx;
        sprite->cy = tex->cy;
        sprite->attribute |= 0x80000000 | (mode << 24);
        if (!(g->flags & 0x800) && g->kind != 1) {
            p->pos.x += p->vx;
            p->pos.y += (vy = p->vy + g->wind) >= 0 ? vy >> 12 : -(-vy >> 12);
            p->pos.z += p->vz;
            if (g->flags & 0x10) {
                drag = (g->flags & 0x1000) ? 4 : 2;
                p->vx -= (p->vx + 1) >> drag;
                p->vy -= (p->vy + 1) >> drag;
                p->vz -= (p->vz + 1) >> drag;
            }
        }
        prev = i;
        i = next;
    }
#undef g
#undef SF_EXP_MULTI
#undef SF_EXP_POOL
#undef SF_EXP_FIRE_GROUP
#undef SF_EXP_FIRE_POS
}

/* 0x8004E1F0: ParticleTracer (prototype MAP name). Emits gunfire tracer particles: finds the muzzle tip (WeaponGetTip for the player, the gun model matrix for armed NPCs), aims a normalised direction at the target, spawns a gouraud tracer line every N shots by the weapon fire-rate bits, and for the player also ejects a lit shell-casing particle from the hand bone. SfTracerDir (0x8011CDB8) and SfTracerTip (0x8011CDC8) are AUTHORED names for the static direction and tip vectors. Retail builds the shot-rate modulo with the assembler divide checks (--expand-div). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ParticleTracer(uint8_t *gobj, int32_t *target, int32_t unused)
{
    typedef struct SfTrVec { int32_t x, y, z, pad; } SfTrVec;
    typedef struct SfTrMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTrMat;
    typedef struct SfTrAnim { int32_t active; uint8_t pad_04[20]; SfTrMat **frames; int16_t *light; } SfTrAnim;
    typedef struct SfTrNpc { uint8_t pad_00[32]; uint32_t flags; uint8_t pad_24[20]; int16_t shots; } SfTrNpc;
    typedef struct SfTrGobj {
        uint8_t pad_00[2];
        int16_t id;
        uint8_t pad_04[4];
        SfTrAnim *anim;
        uint8_t pad_0c[16];
        SfTrNpc *npc;
        uint8_t pad_20[2];
        uint8_t state;
    } SfTrGobj;
    typedef struct SfTrGroup {
        uint8_t pad_00[26];
        int16_t wind;
        int16_t floor;
        int16_t head;
        uint8_t pad_20[6];
        uint8_t fade;
        uint8_t pad_27[5];
        int32_t update;
        int32_t draw;
    } SfTrGroup;
    typedef struct SfTrParticle {
        SfTrVec pos;
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint32_t prim[10];
        int16_t wx, wy, wz;
        uint8_t pad_56[10];
        int16_t frames;
        int16_t seed;
        int16_t scale;
        uint8_t pad_66[2];
    } SfTrParticle;
    typedef struct SfTrWpn { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[16]; } SfTrWpn;
    extern int16_t SfParticleActiveCount;
    extern int16_t SfParticleDefaultFloor;
    extern uint8_t *SfTracerGroup;
    extern int32_t SfWord_801166E0;
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern int rand(void);
#ifdef SF_PS1_MATCHING
    extern SfTrParticle sfTrPool[] __asm__("SfParticlePool");
    extern uint8_t *sfTrObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfTrModels[] __asm__("gameObjectsModelInfo");
    extern int32_t sfTrCurrent[] __asm__("gCurrentWeapon");
    extern SfTrWpn sfTrWpn[] __asm__("gWeaponInfo");
    extern SfTrVec sfTrDir __asm__("SfTracerDir");
    extern SfTrVec sfTrTip __asm__("SfTracerTip");
    extern void *sfTrCamera[] __asm__("gCamera");
    extern uint32_t sfTrSniper[] __asm__("gSniperMode");
    extern int32_t sfTrPlayer[] __asm__("gPlayerOffset");
    extern void sfTrGetDisplay(void *camera, uint32_t *display) __asm__("CameraGetDisplay");
    extern void sfTrNormal(SfTrVec *in, SfTrVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfTrLineG(uint32_t *packet, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
    extern void sfTrLineF(uint32_t *packet, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfTrAddPoly(uint32_t display, uint32_t *poly) __asm__("EGSDisplayAddPoly");
#define SF_TR_ABS(x) __builtin_abs(x)
#define SF_TR_POOL sfTrPool
#define SF_TR_OBJECTS sfTrObjects[0]
#define SF_TR_MODELS sfTrModels[0]
#define SF_TR_CURRENT sfTrCurrent[0]
#define SF_TR_WPN sfTrWpn
#define SF_TR_DIR sfTrDir
#define SF_TR_TIP sfTrTip
#define SF_TR_GET_DISPLAY(d) sfTrGetDisplay(sfTrCamera[0], (d))
#define SF_TR_SNIPER sfTrSniper[0]
#define SF_TR_PLAYER sfTrPlayer[0]
#define SF_TR_NORMAL(v) sfTrNormal((v), (v))
#define SF_TR_LINE_G(p, c) sfTrLineG((p), 0, 400, 400, (c))
#define SF_TR_LINE_F(p, c) sfTrLineF((p), (c), 400, 400)
#define SF_TR_ADD_POLY(d, p) sfTrAddPoly((d), (p))
#else
    extern uint8_t *SfHostParticlePool(void);
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gCurrentWeapon[];
    extern uint8_t gWeaponInfo[];
    extern uint32_t gSniperMode;
    extern int32_t gPlayerOffset;
    extern int32_t *sf_host_tracer_vec(int32_t which);
    extern void sf_host_tracer_display(uint32_t *display);
    extern void sf_host_tracer_line(uint32_t *packet, uint32_t color, int32_t gouraud);
    extern void sf_host_tracer_add_poly(uint32_t display, uint32_t *poly);
#define SF_TR_ABS(x) ((x) < 0 ? -(x) : (x))
#define SF_TR_POOL ((SfTrParticle *)(void *)SfHostParticlePool())
#define SF_TR_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_TR_MODELS ((uint8_t *)gameObjectsModelInfo)
#define SF_TR_CURRENT gCurrentWeapon[0]
#define SF_TR_WPN ((SfTrWpn *)(void *)gWeaponInfo)
#define SF_TR_DIR (*(SfTrVec *)(void *)sf_host_tracer_vec(0))
#define SF_TR_TIP (*(SfTrVec *)(void *)sf_host_tracer_vec(1))
#define SF_TR_GET_DISPLAY(d) sf_host_tracer_display((d))
#define SF_TR_SNIPER gSniperMode
#define SF_TR_PLAYER gPlayerOffset
#define SF_TR_NORMAL(v) GTEMath_VectorNormal((uint32_t)(uintptr_t)(v), (uint32_t)(uintptr_t)(v))
#define SF_TR_LINE_G(p, c) sf_host_tracer_line((p), (c), 1)
#define SF_TR_LINE_F(p, c) sf_host_tracer_line((p), (c), 0)
#define SF_TR_ADD_POLY(d, p) sf_host_tracer_add_poly((d), (p))
#endif
#define SF_TR_RECORD(i) (SF_TR_OBJECTS + (i) * 76)
#define SF_TR_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#define g ((SfTrGobj *)gobj)
    uint32_t display;
    int32_t dist;
    int32_t id;
    int32_t kind;
    int32_t steps;
    int32_t shots;
    int32_t rate;
#ifdef SF_PS1_MATCHING
    /* Placement hint only (no instructions): retail keeps the light level in $20. */
    register int32_t light __asm__("$20");
#else
    int32_t light;
#endif
    int32_t light9;
    int32_t c;
    int32_t tmp;
    int32_t floor;
    SfTrGroup *group;
    SfTrParticle *line;
    SfTrParticle *p;
    SfTrMat *gun;
    SfTrVec *tip;
    uint32_t *prim;

    (void)unused;
    id = g->id;
    kind = SF_TR_INDEX(SF_TR_RECORD(id));
    if (SF_TR_SNIPER && id == SF_TR_PLAYER
        && (kind == 12 || kind == 13 || kind == 18)) {
        return;
    }
    if (kind == 6 || kind == 7) {
        return;
    }
    SF_TR_GET_DISPLAY(&display);
    if ((g->state == 1 || g->state == 2) && g->anim->active != 0 && (g->npc->flags & 0x200)) {
        WeaponGetTip(gobj, &SF_TR_TIP.x);
    } else if (id != 666 && *(int16_t *)(SF_TR_MODELS + *(int32_t *)SF_TR_RECORD(id) * 20) == 3) {
        struct { int32_t x, y, z, pad; } dir;

        gun = g->anim->frames[4];
        SF_TR_TIP.x = gun->t[0];
        SF_TR_TIP.y = gun->t[1];
        SF_TR_TIP.z = gun->t[2];
        SF_TR_TIP.y = -SF_TR_TIP.y;
        dir.x = gun->m[0][2];
        dir.y = gun->m[1][2];
        dir.z = gun->m[2][2];
        dir.y = -dir.y;
        dir.x = EGSMathFIXMul(dir.x, 256);
        dir.y = EGSMathFIXMul(dir.y, 256);
        dir.z = EGSMathFIXMul(dir.z, 256);
        SF_TR_TIP.x += dir.x;
        SF_TR_TIP.y += dir.y;
        SF_TR_TIP.z += dir.z;
    } else {
        return;
    }
    SF_TR_DIR.x = SF_TR_TIP.x - target[0];
    SF_TR_DIR.y = SF_TR_TIP.y - target[1];
    SF_TR_DIR.z = SF_TR_TIP.z - target[2];
    SF_TR_NORMAL(&SF_TR_DIR);
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&SF_TR_TIP, (uint32_t)(uintptr_t)target, (uint32_t)(uintptr_t)&dist);
    SF_TR_DIR.x = -SF_TR_DIR.x >> 3;
    SF_TR_DIR.y = -SF_TR_DIR.y >> 3;
    SF_TR_DIR.z = -SF_TR_DIR.z >> 3;
    steps = (dist - 512) >> 9;
    if (g->npc != 0) {
        shots = SF_TR_ABS(g->npc->shots);
        rate = SF_TR_WPN[SF_TR_INDEX(SF_TR_RECORD(g->id))].flags >> 11;
    } else {
        rate = SF_TR_WPN[SF_TR_CURRENT].flags >> 11;
        shots = g->npc->shots;
    }
    rate &= 7;
    if (steps >= 0 && id != SF_TR_PLAYER && rate > 0 && shots % rate == 0) {
        group = (SfTrGroup *)ParticlePoolAllocate(1, (int32_t)(uintptr_t)SfTracerGroup);
        if (group != 0) {
            group->update = 4;
            group->draw = 3;
            line = &SF_TR_POOL[group->head];
            line->vx = SF_TR_DIR.x;
            line->vy = SF_TR_DIR.y << 12;
            SfTracerGroup = (uint8_t *)group;
            line->vz = SF_TR_DIR.z;
            group->fade = 0;
            SF_TR_TIP.x = target[0] - steps * SF_TR_DIR.x;
            SF_TR_TIP.y = target[1] - steps * SF_TR_DIR.y;
            SF_TR_TIP.z = target[2] - steps * SF_TR_DIR.z;
            line->wx = SF_TR_TIP.x - SF_TR_DIR.x;
            line->wy = SF_TR_TIP.y - SF_TR_DIR.y;
            line->wz = SF_TR_TIP.z - SF_TR_DIR.z;
            line->life = steps + 2;
            line->pos = SF_TR_TIP;
            line->color = 0x96C8;
            prim = line->prim;
            if (SF_TR_SNIPER && SF_TR_CURRENT == 12) {
                line->color = 0x9600;
            }
            SF_TR_LINE_G(prim, line->color);
            SF_TR_ADD_POLY(display, prim);
        }
    }
    if (id == SF_TR_PLAYER && SfParticleActiveCount + 24 < 120 && !(SF_TR_SNIPER && SF_TR_CURRENT == 12)) {
        c = g->anim->light[2] + g->anim->light[3] + g->anim->light[4];
        light = c >> 1;
        if (light > 4096) {
            light = 4096;
        }
        {
            struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } mt;

            tip = &SF_TR_TIP;
            tip->x = g->anim->frames[8]->t[0];
            tip->y = g->anim->frames[8]->t[1];
            tip->z = g->anim->frames[8]->t[2];
            tip->y = -tip->y + 8;
            mt.m[0][0] = g->anim->frames[8]->m[0][0];
            mt.m[0][1] = -g->anim->frames[8]->m[0][1];
            mt.m[0][2] = g->anim->frames[8]->m[0][2];
            mt.m[1][0] = -g->anim->frames[8]->m[1][0];
            mt.m[1][1] = g->anim->frames[8]->m[1][1];
            mt.m[1][2] = -g->anim->frames[8]->m[1][2];
            mt.m[2][0] = g->anim->frames[8]->m[2][0];
            mt.m[2][1] = -g->anim->frames[8]->m[2][1];
            mt.m[2][2] = g->anim->frames[8]->m[2][2];
            SF_TR_DIR.x = mt.m[0][1];
            SF_TR_DIR.y = mt.m[1][1];
            SF_TR_DIR.z = mt.m[2][1];
        }
        SF_TR_DIR.x = -SF_TR_DIR.x;
        SF_TR_DIR.y = -SF_TR_DIR.y;
        SF_TR_DIR.z = -SF_TR_DIR.z;
        tmp = SF_TR_DIR.z << 3;
        light9 = light * 9;
        SF_TR_DIR.y = (rand() & 0x1FFF) | 0x8000;
        SF_TR_DIR.z = (rand() & 0x1FFF) - (SF_TR_DIR.x << 3);
        light = light9 >> 8;
        SF_TR_DIR.x = tmp + (rand() & 0x1FFF);
        group = (SfTrGroup *)ParticlePoolAllocate(1, SfWord_801166E0);
        if (group != 0) {
            struct { int32_t x, y, z, pad; } hand;
#ifdef SF_PS1_MATCHING
            /* Placement hint only: retail forms the shell packet pointer in $a0 before the colour. */
            register uint32_t *shell __asm__("$4");
#else
            uint32_t *shell;
#endif

            p = &SF_TR_POOL[group->head];
            hand.x = g->anim->frames[7]->t[0];
            hand.y = g->anim->frames[7]->t[1];
            hand.z = g->anim->frames[7]->t[2];
            hand.y = -hand.y;
            SfWord_801166E0 = (int32_t)(uintptr_t)group;
            floor = SfParticleDefaultFloor;
            if (hand.y + 32 < floor) {
                floor = hand.y + 32;
            }
            group->wind = -0x2000;
            group->update = 6;
            group->floor = floor;
            group->draw = 2;
            p->pos = *tip;
            p->life = 60;
            p->vx = SF_TR_DIR.x >> 12;
            p->vy = SF_TR_DIR.y;
            p->vz = SF_TR_DIR.z >> 12;
            p->seed = rand() & 0x7FF;
            p->scale = 256;
            p->frames = 7;
            shell = p->prim;
            c = light9 >> 10;
            SF_TR_LINE_F(shell, (c << 16) + ((light - c) << 8) + light);
            SF_TR_ADD_POLY(display, p->prim);
        }
    }
#ifdef SF_PS1_MATCHING
    /* Empty barrier (no instructions): retail keeps the step count live to the end. */
    __asm__("" : : "r"(steps));
#endif
#undef g
#undef SF_TR_ADD_POLY
#undef SF_TR_ABS
#undef SF_TR_CURRENT
#undef SF_TR_DIR
#undef SF_TR_GET_DISPLAY
#undef SF_TR_INDEX
#undef SF_TR_LINE_F
#undef SF_TR_LINE_G
#undef SF_TR_MODELS
#undef SF_TR_NORMAL
#undef SF_TR_OBJECTS
#undef SF_TR_PLAYER
#undef SF_TR_POOL
#undef SF_TR_RECORD
#undef SF_TR_SNIPER
#undef SF_TR_TIP
#undef SF_TR_WPN
}


/* SF1 unit: counterpart_matches part 110 of 127 */
/* 0x8004EC5C: ParticleHitGobj (prototype MAP name). Emits the 20-particle spark burst for a bullet hitting an object, along the impact normal, skipped for the player while scoped. Retail takes the side offset from sub_800D0028 for live objects, biases it by the camera facing for the player and widens the smoke size for objects. Non-player objects above the default particle floor that are not badly hurt add a heavier debris burst; the player instead adds a dust burst when in CAS state 2. gCamera and gPlayerOffset are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticleHitGobj(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal)
{
    typedef struct SfHitVec { int32_t x, y, z, pad; } SfHitVec;
    typedef struct SfHitGroup { uint8_t pad_00[20]; int16_t id; } SfHitGroup;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfHitObjects[] __asm__("gameObjectsInfo");
    extern uint32_t sfHitSniper[] __asm__("gSniperMode");
#define SF_HIT_OBJECTS sfHitObjects[0]
#define SF_HIT_SNIPER sfHitSniper[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSniperMode;
#define SF_HIT_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_HIT_SNIPER gSniperMode
#endif
    extern int32_t gPlayerOffset;
#define SF_HIT_PLAYER gPlayerOffset
#define SF_HIT_FRAME (**(uint8_t ***)gCamera)
    extern int32_t gParticleSmokeSize;
    extern int16_t SfParticleDefaultFloor;
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfHitVec n;
    SfHitVec at;
    SfHitVec view;
    uint8_t *gobj;
    int32_t side;
    int32_t behind;
    uint8_t *group;
    uint8_t *dust;
    int32_t life;
    int32_t kind;
    int32_t hp;

    side = -16;
    behind = 0;
    gobj = 0;
    if (id >= 0) {
        gobj = *(uint8_t **)(SF_HIT_OBJECTS + id * 76 + 52);
    }
    if (SF_HIT_SNIPER && id == SF_HIT_PLAYER) {
        return 0;
    }
    if (gobj != 0) {
        side = (int16_t)sub_800D0028(*(uint8_t **)(gobj + 8));
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)normal, (uint32_t)(uintptr_t)&n);
    at.x = pos[0] + (n.x >> 10);
    at.y = pos[1] + (n.y >> 10);
    at.z = pos[2] + (n.z >> 10);
    ParticleInitEmitterPoint((const SfOffset4 *)&at);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(15, 200);
    if (id == SF_HIT_PLAYER) {
        view.x = *(int16_t *)(SF_HIT_FRAME + 4);
        view.y = *(int16_t *)(SF_HIT_FRAME + 10);
        view.z = *(int16_t *)(SF_HIT_FRAME + 16);
        view.y = -view.y;
        behind = 8;
        if (n.x * view.x + n.z * view.z > 0) {
            side += 50;
        } else {
            side -= 20;
        }
    }
    ParticleInitDirection((const SfVector3 *)&n, 8191, 1);
    gParticleSmokeSize = behind | (gobj != 0 ? 0x10430 : 0x430);
    group = ParticlePoolAllocate(20, 0);
    if (group != 0) {
        group[35] = 8;
        *(int16_t *)(group + 26) = -1024;
        life = 7;
        kind = 3;
        *(int16_t *)(group + 28) = SfParticleDefaultFloor;
        *(int32_t *)(group + 44) = life;
        *(int32_t *)(group + 48) = kind;
        ParticleStart(group, 20);
        if (chain < 0 || gobj == 0) {
            return group;
        }
        ((SfHitGroup *)group)->id = (int16_t)id;
        if (id != SF_HIT_PLAYER) {
            hp = *(int16_t *)(*(uint8_t **)(gobj + 24) + 12);
            group[38] = (uint8_t)side;
            if (hp < 51 && hp < *(int16_t *)(*(uint8_t **)(gobj + 24) + 8)) {
                return group;
            }
            if (SfParticleDefaultFloor < at.y) {
                ParticleInitLifeColor(12, 200);
                gParticleSmokeSize = 0x10490;
                ParticleInitDirection((const SfVector3 *)&n, 32767, 0);
                dust = ParticlePoolAllocate(8, 0);
                if (dust != 0) {
                    dust[35] = 3;
                    *(int16_t *)(dust + 28) = SfParticleDefaultFloor;
                    *(int16_t *)(dust + 26) = -5259;
                    *(int32_t *)(dust + 44) = life;
                    *(int32_t *)(dust + 48) = kind;
                    ParticleStart(dust, 8);
                    dust[38] = (uint8_t)side;
                    *(int16_t *)(dust + 20) = (int16_t)id;
                }
            }
        } else {
            group[38] = (uint8_t)side;
            if (!(**(uint32_t **)(gobj + 16) & 2)) {
                return group;
            }
            ParticleInitEmitterPoint((const SfOffset4 *)&at);
            ParticleInitAngle(1365, 0, 255);
            ParticleInitLifeColorFade(8, 128);
            gParticleSmokeSize = 0x20228;
            ParticleInitDirection((const SfVector3 *)&n, 511, 0);
            dust = ParticlePoolAllocate(6, 0);
            if (dust != 0) {
                dust[35] = 6;
                *(int16_t *)(dust + 26) = -16;
                *(int16_t *)(dust + 28) = 0;
                *(int32_t *)(dust + 44) = 9;
                *(int32_t *)(dust + 48) = 0;
                ParticleStart(dust, 6);
                dust[38] = (uint8_t)side;
                *(int16_t *)(dust + 20) = (int16_t)id;
            }
        }
    }
    return group;
#undef SF_HIT_OBJECTS
#undef SF_HIT_SNIPER
#undef SF_HIT_PLAYER
#undef SF_HIT_FRAME
}


/* SF1 unit: counterpart_matches part 108 of 127 */
/* 0x8004F048: ParticleHitFlakJacket (prototype MAP name). Emits a spark burst off a hit object's flak jacket along the impact normal, skipped for the player while scoped. Retail takes the side offset from sub_800D0028 for live objects, biases it by the camera facing for the player, widens the smoke size for objects, and records the object id, type and side before the chain test; a dust burst follows when the object is in CAS state 2. gCamera is reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticleHitFlakJacket(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal)
{
    typedef struct SfFlakVec { int32_t x, y, z, pad; } SfFlakVec;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfFlakObjects[] __asm__("gameObjectsInfo");
    extern uint32_t sfFlakSniper[] __asm__("gSniperMode");
    extern int32_t sfFlakPlayer[] __asm__("gPlayerOffset");
#define SF_FLAK_OBJECTS sfFlakObjects[0]
#define SF_FLAK_SNIPER sfFlakSniper[0]
#define SF_FLAK_PLAYER sfFlakPlayer[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSniperMode;
    extern int32_t gPlayerOffset;
#define SF_FLAK_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_FLAK_SNIPER gSniperMode
#define SF_FLAK_PLAYER gPlayerOffset
#endif
#define SF_FLAK_FRAME (**(uint8_t ***)gCamera)
    extern int32_t gParticleSmokeSize;
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfFlakVec at;
    SfFlakVec n;
    SfFlakVec view;
    uint8_t *gobj;
    int32_t side;
    int32_t behind;
    uint8_t *group;
    uint8_t *dust;

    side = 0;
    behind = 0;
    gobj = 0;
    if (id >= 0) {
        gobj = *(uint8_t **)(SF_FLAK_OBJECTS + id * 76 + 52);
    }
    if (SF_FLAK_SNIPER && id == SF_FLAK_PLAYER) {
        return 0;
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)normal, (uint32_t)(uintptr_t)&n);
    at.x = pos[0] + (n.x >> 10);
    at.y = pos[1] + (n.y >> 10);
    at.z = pos[2] + (n.z >> 10);
    ParticleInitEmitterPoint((const SfOffset4 *)&at);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(8, 0x406080);
    if (gobj != 0) {
        side = (int16_t)sub_800D0028(*(uint8_t **)(gobj + 8));
    }
    if (id == SF_FLAK_PLAYER) {
        view.x = *(int16_t *)(SF_FLAK_FRAME + 4);
        view.y = *(int16_t *)(SF_FLAK_FRAME + 10);
        view.z = *(int16_t *)(SF_FLAK_FRAME + 16);
        view.y = -view.y;
        behind = 8;
        if (n.x * view.x + n.z * view.z > 0) {
            side += 50;
        } else {
            side -= 20;
        }
    }
    gParticleSmokeSize = behind | (gobj != 0 ? 0x10420 : 0x420);
    ParticleInitDirection((const SfVector3 *)&n, 8191, 2);
    group = ParticlePoolAllocate(8, 0);
    if (group != 0) {
        group[35] = 5;
        *(int16_t *)(group + 26) = -64;
        *(int32_t *)(group + 44) = 7;
        *(int16_t *)(group + 28) = 0;
        *(int32_t *)(group + 48) = 3;
        ParticleStart(group, 8);
        *(int16_t *)(group + 20) = (int16_t)id;
        group[36] = 3;
        group[38] = (uint8_t)side;
        if (chain >= 0) {
            if (!(**(uint32_t **)(gobj + 16) & 2)) {
                return group;
            }
            ParticleInitEmitterPoint((const SfOffset4 *)&at);
            ParticleInitAngle(1365, 0, 255);
            ParticleInitLifeColorFade(5, 0x808080);
            gParticleSmokeSize = behind | (gobj != 0 ? 0x20220 : 0x220);
            ParticleInitDirection((const SfVector3 *)&n, 511, 0);
            dust = ParticlePoolAllocate(6, 0);
            if (dust != 0) {
                dust[35] = 6;
                *(int16_t *)(dust + 26) = -16;
                *(int16_t *)(dust + 28) = 0;
                *(int32_t *)(dust + 44) = 9;
                *(int32_t *)(dust + 48) = 0;
                ParticleStart(dust, 6);
                dust[38] = (uint8_t)side;
                *(int16_t *)(dust + 20) = (int16_t)id;
            }
        }
    }
    return group;
#undef SF_FLAK_OBJECTS
#undef SF_FLAK_SNIPER
#undef SF_FLAK_PLAYER
#undef SF_FLAK_FRAME
}


/* SF1 unit: main_a_retail part 85 of 278 */
/* ParticleSmokeFade: retail 0x80050114, 100 bytes; prototype 0x80050C3C (SIPHON.MAP). */
int32_t ParticleSmokeFade(int16_t id)
{
    extern int rand(void);
    uint32_t *particle;
    int32_t result = 0;
    particle = (uint32_t *)ParticleFindGroup(id);
    if (particle != 0) {
        result = rand();
        *particle = ((result & 31) + 10) | 0x80000000u;
        result = 1;
    }
    return result;
}

/* ParticleFireFade: retail 0x80050178, 128 bytes; prototype 0x80050CA0 (SIPHON.MAP). */
int32_t ParticleFireFade(int16_t id)
{
    extern int rand(void);
    uint32_t *particle;
    int32_t result = 0;
    particle = (uint32_t *)ParticleFindGroup(id);
    if (particle != 0) {
        int32_t time = rand();
        *particle = (((time & 31) + 10) << 8 | ((rand() & 31) + 10)) | 0x80000000u;
        result = 1;
    }
    return result;
}

/* ParticleSmoke: retail 0x8004FB1C, 132 bytes; prototype 0x80050674 (SIPHON.MAP). */
void ParticleSmoke(int32_t x, int32_t y, int32_t unused, int32_t scale, int32_t count)
{
    extern int32_t gParticleSmokeSize;
    extern void *iParticleExplosion(int32_t x, int32_t y, int32_t kind, int32_t count, int32_t life, int32_t scale, int32_t flags);
    (void)unused;
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    gParticleSmokeSize = 16;
    iParticleExplosion(x, y, 2, count, -1, scale, 0);
}


/* SF1 unit: claude_main_r4 part 2 of 19 */
/* 0x8004FBA0: ParticleFire (prototype MAP name ParticleFire; UnfilteredSyphon particle.c; kept under its existing binding name used by LIGHTObjDispatch and the counterpart callers). Seeds the smoke life colour (grey 0x808080 for a negative colour), sets gParticleSmokeSize 16 and spawns a type-2 burst through iParticleExplosion (owner, position, radius; flag 1 unless both red and green are zero); a created group gets the fade word 0x80000000 | r<<16 | g<<8 | b with each channel clamped to 254. Returns the group. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t *ParticleFire(int32_t owner, int32_t *position, int32_t radius, int32_t color, int32_t red, int32_t green, int32_t blue)
{
    typedef struct SfPfGroup {
        uint32_t fade;
    } SfPfGroup;
    extern int32_t gParticleSmokeSize;
    extern uint8_t *iParticleExplosion(int32_t unused, int32_t *pos, int32_t count, int32_t type, int32_t id, int32_t size, int32_t range);
    int32_t flag = 1;
    uint8_t *group;

    if (red == 0)
        flag = green == 0;
    if (color < 0)
        ParticleInitLifeColorNoInfrared(16, 0x808080);
    else
        ParticleInitLifeColorNoInfrared(16, color);
    gParticleSmokeSize = 16;
    group = iParticleExplosion(owner, position, 2, flag, 666, radius, 0);
    if (group != 0) {
        if (red >= 255)
            red = 254;
        if (green >= 255)
            green = 254;
        if (blue >= 255)
            blue = 254;
        ((SfPfGroup *)group)->fade = 0x80000000 | ((red & 0xFF) << 16) | ((green & 0xFF) << 8) | (blue & 0xFF);
    }
    return group;
}
#endif


/* SF1 unit: demo_map_matches part 226 of 270 */
/* Retail 0x8004FD20, 856 bytes. ParticleFireShow (prototype SIPHON.MAP at
 * 0x80050878; prototype-oriented particle.c). Uses path points when available
 * to seed a linked particle group and velocity/lifetime progression; otherwise
 * emits at the supplied position. Retail selects level 19, uses constructor
 * word 0x201010 in the fallback, raises its y by 112 for sizes at least 410,
 * and sets group byte 0x26 to 12 for type 3. The group pointer is returned.
 * The fallback reads input x before writing the constructor word and input z
 * after adjusting y, preserving the observed memory order. Path allocation
 * checks, variable division traps and the four-word velocity copy (including
 * the original unwritten vector component) remain in their retail order.
 * Path speed is a required out-parameter whose result this routine ignores.
 * Group/node/type/member names are authored views; complete allocations remain
 * unknown and no independent Data credit is added. Native drafts and shared
 * headers are unchanged. Reconstructed from US retail with MrSapps/
 * UnfilteredSyphon (upstream 8950f27, used with the author's permission) as
 * orientation. */
#ifdef SF_PS1_MATCHING
void *ParticleFireShow(int16_t id,void *position,int32_t size,int32_t type)
{
    typedef struct SfFireVec { int32_t x,y,z,pad; } SfFireVec;
    typedef struct SfFirePoint { int16_t x,y,z,pad; } SfFirePoint;
    typedef struct SfFirePath { int32_t count; SfFirePoint *points; } SfFirePath;
    typedef struct SfFireGroup { uint32_t fade; uint8_t opaque04[10]; int16_t dx,dy,dz; uint8_t opaque14[6]; int16_t wind; uint8_t opaque1C[2]; int16_t head; uint8_t opaque20[6]; uint8_t byte26,byte27; } SfFireGroup;
    typedef struct SfFireNode { uint8_t opaque00[16]; SfFireVec velocity; uint8_t opaque20[4]; int16_t state,next; uint8_t opaque28[56]; int16_t life; uint8_t opaque62[6]; } SfFireNode;
    extern int32_t gLevelGameObjCount,gParticleSmokeSize;
    extern int16_t gSysInfo;
    extern SfFireNode sfFirePool[] __asm__("SfParticlePool");
    extern uint8_t sfFirePath(int32_t,int32_t *,SfFirePath **) __asm__("LevelGetPathInfo");
    extern void sfFireColor(int32_t,int32_t) __asm__("ParticleInitLifeColorNoInfrared");
    extern SfFireGroup *sfFireExplosion(int32_t,SfFireVec *,int32_t,int32_t,int32_t,int32_t,int32_t) __asm__("iParticleExplosion");
    extern int32_t rand(void);
    int32_t pathSpeed;
    SfFirePath *path=0;
    SfFireGroup *group;
    int32_t divisor,life,i;
    SfFireNode *particle;
    if(id<gLevelGameObjCount) sfFirePath(id,&pathSpeed,&path);
    if(path!=0) {
        SfFireVec v;
        sfFireColor(16,0x808080);
        v.x=path->points[0].x;
        v.y=path->points[0].y;
        v.z=path->points[0].z;
        gParticleSmokeSize=0x41010;
        if(gSysInfo!=19 || type!=0) {
            divisor=9;
            if(gSysInfo==19) size>>=1;
            group=sfFireExplosion(-1,&v,9,type,id,size>>1,0);
        } else {
            group=sfFireExplosion(-1,&v,2,0,0,size+size/2,0);
            group->byte27=(rand()&15)+(rand()&7);
            divisor=2;
            group->fade=!(id&1) ? 0x801F7F7F : 0x80007F7F;
        }
        if(group!=0) {
            v.x=(path->points[1].x-v.x)>>4;
            v.y=(path->points[1].y-v.y)<<8;
            v.z=(path->points[1].z-v.z)>>4;
            life=1;
            for(i=group->head;i>=0;i=particle->next) {
                particle=&sfFirePool[i];
                particle->velocity=v;
                particle->life=18;
                particle->state=life;
                life+=particle->life/divisor;
            }
            group->dx=v.x;
            group->dy=v.y>>12;
            group->dz=v.z;
            group->wind=0;
        }
    } else {
        SfFireVec p;
        SfFireVec *pos=position;
        sfFireColor(16,0x808080);
        p.x=pos->x;
        gParticleSmokeSize=0x201010;
        p.y=pos->y;
        if(size>=410) p.y+=112;
        p.z=pos->z;
        group=sfFireExplosion(-1,&p,2,type,id,size,0);
        if(type==3 && group!=0) group->byte26=12;
    }
    return group;
}
#endif


/* SF1 unit: main_a_retail part 126 of 278 */
/* ParticleFireHide: retail 0x80050078, 156 bytes; prototype 0x80050BA0 (SIPHON.MAP). */
void ParticleFireHide(int16_t id)
{
    typedef SfMainAParticle Particle;
    extern Particle SfParticlePool[];
    extern void *ParticleFindGroup(int32_t id);
    extern void ParticleFree(void *owner, void *particle, int32_t flags, int32_t index);
    uint8_t *fire = (uint8_t *)ParticleFindGroup(id);
    if (fire != 0) {
        int32_t index = *(int16_t *)(fire + 30);
        while (index >= 0) {
            Particle *particle = &SfParticlePool[index];
            int32_t next = particle->next_26;
            ParticleFree(fire, particle, 0, index);
            index = next;
        }
        *(int16_t *)(fire + 32) = -1;
    }
}

/* ParticleNPCFireHide: retail 0x8005042C, 160 bytes; prototype 0x80050E60 (SIPHON.MAP). */
void ParticleNPCFireHide(int32_t id)
{
    typedef SfMainAParticle Particle;
    extern Particle SfParticlePool[];
    extern void *ParticleFindGroup(int32_t id);
    extern void ParticleFree(void *owner, void *particle, int32_t flags, int32_t index);
    uint8_t *fire = (uint8_t *)ParticleFindGroup((int16_t)(id | 0x4000));
    if (fire != 0) {
        int32_t index = *(int16_t *)(fire + 30);
        while (index >= 0) {
            Particle *particle = &SfParticlePool[index];
            int32_t next = particle->next_26;
            ParticleFree(fire, particle, 0, index);
            index = next;
        }
        *(int16_t *)(fire + 32) = -1;
    }
}


/* SF1 unit: demo_map_matches part 6 of 270 */
/* 0x800501F8: ParticleIsNPCOnFire (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Returns 1 when the character's fire particle group (ParticleFindGroup with id | 0x4000) exists and its middle 16 flag bits are in 1..0xFF00, otherwise 0. The existing retail binding sub_800501F8 is kept as a caller alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t ParticleIsNPCOnFire(int32_t id)
{
    extern void *ParticleFindGroup(int32_t id);
    int32_t onFire = 0;
    int32_t *fire = (int32_t *)ParticleFindGroup((int16_t)(id | 0x4000));

    if (fire != 0) {
        int32_t v = *fire & 0xFFFF00;
        if (v > 0 && v <= 0xFF00)
            onFire = 1;
    }
    return onFire;
}
#endif


/* SF1 unit: demo_map_matches part 43 of 270 */
/* 0x80050258: ParticleNPCFireShow (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns the burning-NPC explosion particle group tinted for taser or fire and seeded from the NPC's animation frame; retail frees the next live particle group when the pool is exhausted for the player. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleNPCFireShow(int32_t id, int32_t a1, int32_t a2)
{
    typedef struct SfNfsGroup { uint8_t pad00[30]; int16_t head; uint8_t pad20[20]; } SfNfsGroup;
    typedef struct SfNfsParticle { uint8_t pad00[36]; int16_t state; uint8_t pad26[66]; } SfNfsParticle;
    extern uint8_t *sfNfsInfos __asm__("gameObjectsInfo");
    extern int32_t sfNfsPlayer __asm__("gPlayerOffset");
    extern int16_t sfNfsTaser __asm__("gTaserGobjID");
    extern int32_t sfNfsSmokeSize __asm__("gParticleSmokeSize");
    extern int32_t sfNfsGroupCount __asm__("SfParticleGroupCount");
    extern int16_t sfNfsGroupNext __asm__("SfHalf_801166FC");
    extern SfNfsGroup *sfNfsGroups __asm__("group");
    extern SfNfsParticle sfNfsPool[] __asm__("SfParticlePool");
    extern void sfNfsInitLife(int32_t life, int32_t color) __asm__("ParticleInitLifeColorNoInfrared");
    extern uint8_t *sfNfsExplosion(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) __asm__("iParticleExplosion");
    extern int32_t sfNfsAnimFrame(void *anim) __asm__("sub_800D0028");
    extern void sfNfsGroupFree(void *grp) __asm__("ParticleGroupFree");
    extern int rand(void);
    int32_t obj = id & 0xFFF;
    int32_t taser = obj == sfNfsTaser;
    uint8_t *g;
    uint8_t *gobj;
    void *anim;
    SfNfsGroup *grp;
    int32_t i;
    int32_t j;
    int32_t head;

    sfNfsInitLife(16, 0x808080);
    sfNfsSmokeSize = 16;
    g = sfNfsExplosion(-1, a1, 2, taser, (int16_t)(id | 0x4000), a2, 0);
    if (g != 0) {
        gobj = *(uint8_t **)(sfNfsInfos + obj * 76 + 52);
        *(uint32_t *)g = taser == 1 ? 0x80FF0000 : 0x8000FF00;
        g[39] = rand() & 0xF;
        anim = *(void **)(gobj + 8);
        if (anim != 0) {
            g[38] = sfNfsAnimFrame(anim) + 15;
        }
    } else if (obj == sfNfsPlayer) {
        j = sfNfsGroupNext;
        for (i = 0; i < sfNfsGroupCount; i++) {
            j++;
            if (j >= sfNfsGroupCount) {
                j = 1;
            }
            grp = &sfNfsGroups[j];
            head = grp->head;
            if (head >= 0 && sfNfsPool[head].state != -0x8000) {
                sfNfsGroupFree(grp);
                return;
            }
        }
    }
}
#endif


/* SF1 unit: main_a_retail part 92 of 278 */
/* ParticleNPCFireFade: retail 0x800504CC, 184 bytes; prototype 0x80050F00 (SIPHON.MAP). */
void ParticleNPCFireFade(int32_t id)
{
    extern int32_t gPlayerOffset;
    extern void *ParticleFindGroup(int32_t id);
    extern int32_t rand(void);
    int32_t *fire = (int32_t *)ParticleFindGroup((int16_t)(id | 0x4000));
    if (fire != 0) {
        if (*fire >= 0 || (*fire & 0xff00) == 0xff00) {
            if ((id & 0xfff) == gPlayerOffset) {
                *fire = 0x8000001F;
            } else {
                int32_t a = rand();
                *fire = (((a & 31) + 10) << 8) | ((rand() & 31) + 10) | 0x80000000;
            }
        }
    }
}


/* SF1 unit: counterpart_matches part 84 of 127 */
#undef SF_ROUNDS_WEAPONS

/* 0x80050584: ParticleNPCFireMove (prototype and demo MAP name). Finds the NPC fire particle group, mirrors the new position into the fire light when it owns it, moves every particle by a quarter of the group displacement, refreshes the light level from the owner animation and stores the new group position. Returns 1 when no group exists. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t ParticleNPCFireMove(uint16_t id, int32_t *pos)
{
    typedef struct SfFireGroup {
        uint8_t pad_0[8];
        int16_t x;
        int16_t y;
        int16_t z;
        uint8_t pad_e[16];
        int16_t head;
        uint8_t pad_20[6];
        uint8_t light;
    } SfFireGroup;
    typedef struct SfFireParticle {
        int32_t x;
        int32_t y;
        int32_t z;
        uint8_t pad_c[26];
        int16_t next;
        uint8_t pad_28[64];
    } SfFireParticle;
    typedef struct SfFireRuntime { uint8_t pad_0[8]; uint8_t *anim; } SfFireRuntime;
    typedef struct SfFireObject { uint8_t pad_0[52]; SfFireRuntime *runtime; uint8_t pad_38[20]; } SfFireObject;
    extern void *ParticleFindGroup(int32_t id);
    extern SfFireGroup *SfFireLightGroup;
    typedef struct SfFireVec { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfFireVec;
    extern SfFireVec SfFireLightPos;
#ifdef SF_PS1_MATCHING
    extern SfFireParticle sfFirePool[] __asm__("SfParticlePool");
#define SF_NFM_POOL sfFirePool
    extern SfFireObject *sfFireObjects __asm__("gameObjectsInfo");
#define SF_NFM_OBJECTS sfFireObjects
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_NFM_POOL ((SfFireParticle *)(void *)SfHostParticlePool())
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_NFM_OBJECTS ((SfFireObject *)gameObjectsInfo)
#endif
    int32_t notFound = 0;
    SfFireGroup *g;
    int32_t i;
    SfFireParticle *p;
    uint8_t *anim;

    g = (SfFireGroup *)ParticleFindGroup((int16_t)(id | 0x4000));
    if (g != 0) {
        i = g->head;
        if (g == SfFireLightGroup) {
            SfFireLightPos = *(SfFireVec *)pos;
        }
        for (; i >= 0; i = p->next) {
            p = &SF_NFM_POOL[i];
            p->x += (pos[0] - g->x) >> 2;
            p->y += (pos[1] - g->y) >> 2;
            p->z += (pos[2] - g->z) >> 2;
        }
        anim = SF_NFM_OBJECTS[id & 0xFFF].runtime->anim;
        if (anim != 0) {
            g->light = sub_800D0028(anim) + 15;
        }
        g->x = pos[0];
        g->y = pos[1];
        g->z = pos[2];
    } else {
        notFound = 1;
    }
    return notFound;
}

/* SF1 unit: main_a_retail part 245 of 278 */
/* ParticleWood: retail 0x80051530, 340 bytes; prototype 0x80051F78 (SIPHON.MAP). */
uint8_t *ParticleWood(int32_t unused, const SfOffset4 *point, const SfVector3 *normal, uint32_t color)
{
    extern int32_t gParticleSmokeSize;
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *particle, int32_t count);
    extern int rand(void);
    SfOffset4 n;
    uint8_t *particle;
    (void)unused;
    ParticleInitEmitterPoint(point);
    GTEMath_VectorNormal((uint32_t)(uintptr_t)normal, (uint32_t)(uintptr_t)&n);
    ParticleInitEmitterPoint(point);
    ParticleInitLifeColorFade(5, color);
    gParticleSmokeSize = 32;
    ParticleInitNegativeDirection((const SfVector3 *)&n, 32767, 0);
    particle = ParticlePoolAllocate(8, 0);
    if (particle != 0) {
        particle[35] = 3;
        *(int32_t *)(particle + 44) = 7;
        *(int16_t *)(particle + 28) = 0;
        *(int16_t *)(particle + 26) = 0;
        *(int32_t *)(particle + 48) = 3;
        ParticleStart(particle, 8);
        ParticleInitAngle(1365, 0, 255);
        ParticleInitLifeColorFade(10, color);
        ParticleInitNegativeDirection((const SfVector3 *)&n, ((rand() & 3) << 16) | 0xfff, 0);
        particle = ParticlePoolAllocate((rand() & 3) + 1, 0);
        if (particle != 0) {
            particle[35] = 10;
            *(int16_t *)(particle + 26) = -10518;
            *(int16_t *)(particle + 28) = 0;
            *(int32_t *)(particle + 44) = 9;
            *(int32_t *)(particle + 48) = 0;
            ParticleStart(particle, (rand() & 3) + 1);
            particle[36] = 3;
        }
    }
    return particle;
}

/* ParticleGrenadeLauncher: retail 0x80050724, 604 bytes; prototype 0x80051178 (SIPHON.MAP). */
void ParticleGrenadeLauncher(int32_t id, int32_t *target)
{
    extern uint32_t gameObjectsInfoWords[];
    extern SfMainAParticle SfParticlePool[];
    extern int32_t SfGrenadeLauncherLight[];
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern void EGSDisplayPointSourceParams(int32_t a1, int16_t a2, int32_t a3);
    SfOffset4 dir;
    int32_t tip[4];
    int32_t dist;
    int32_t steps;
    uint8_t *particle;
    uint8_t *data;
    WeaponGetTip(*(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + id * 76 + 52), tip);
    dir.word[0] = target[0] - tip[0];
    dir.word[1] = target[1] - tip[1];
    dir.word[2] = target[2] - tip[2];
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)tip, (uint32_t)(uintptr_t)target, (uint32_t)(uintptr_t)&dist);
    steps = dist / 128;
    if (steps <= 0)
        steps = 1;
    dir.word[0] <<= 7;
    dir.word[1] <<= 7;
    dir.word[2] <<= 7;
    particle = ParticlePoolAllocate(1, 0);
    if (particle != 0) {
        *(int16_t *)(particle + 8) = (int16_t)target[0];
        *(int16_t *)(particle + 10) = (int16_t)target[1];
        *(int16_t *)(particle + 12) = (int16_t)target[2];
        *(int16_t *)(particle + 22) = -1;
        *(int32_t *)(particle + 44) = 8;
        *(int32_t *)(particle + 48) = 5;
        *(int16_t *)(particle + 24) = (int16_t)id;
        particle[39] = (uint8_t)steps;
        data = (uint8_t *)&SfParticlePool[*(int16_t *)(particle + 30)];
        ((int32_t *)data)[0] = tip[0] << 12;
        ((int32_t *)data)[1] = tip[1] << 12;
        ((int32_t *)data)[2] = tip[2] << 12;
        *(SfOffset4 *)(data + 16) = dir;
        *(int16_t *)(data + 36) = 1;
        EGSFrameSetPosition((SfFrame *)(uintptr_t)SfGrenadeLauncherLight[11], 0, (const SfVector3 *)tip);
        EGSDisplayPointSourceParams((int32_t)(uintptr_t)SfGrenadeLauncherLight, 100, 0xffff);
        if (SfGrenadeLauncherLight[0] == 0)
            EGSDisplayPointSourceOn((uint32_t)(uintptr_t)SfGrenadeLauncherLight);
        *(int16_t *)(particle + 26) = (int16_t)(dist >> 5);
        *(int16_t *)(data + 98) = 0;
        *(int16_t *)(data + 100) = (int16_t)(2048 / steps);
    }
}


/* SF1 unit: demo_map_matches part 263 of 270 */
/* ParticleFireWaveDeath (prototype 0x80051504). Claude's SF1 draft with
 * MrSapps/UnfilteredSyphon 76bbd94's display-camera view (used with permission).
 * CameraGetDisplay supplies the camera, whose first field points to the frame.
 * The fourth word of each XYZ vector is padding, not a velocity component. */
#ifdef SF_PS1_MATCHING
void ParticleFireWaveDeath(void)
{
    typedef struct SfFwVec { int32_t vx, vy, vz; uint32_t : 32; } SfFwVec;
    typedef struct SfFwMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFwMat;
    typedef struct SfFwDisplay { SfFwMat *frame; } SfFwDisplay;
    typedef struct SfFwPart {
        uint8_t pad00[16];
        SfFwVec vel;
        uint8_t pad20[4];
        int16_t state;
        int16_t next;
        uint8_t pad28[56];
        int16_t life;
        uint8_t pad62[6];
    } SfFwPart;
    typedef struct SfFwGroup {
        uint32_t fade;
        uint8_t pad04[4];
        int16_t x;
        uint8_t pad0a[16];
        int16_t wind;
        uint8_t pad1c[2];
        int16_t head;
        uint8_t pad20[6];
        int8_t depthBias;
    } SfFwGroup;
    extern void EGSDisplaySetFlashTime(int32_t time);
    extern uint8_t particleFireWaveFlag;
    extern int32_t gParticleSmokeSize;
    extern SfFwDisplay *SfParticleViewMatrixRef;
    extern int16_t SfParticleDefaultFloor;
    extern SfFwPart SfParticlePool[];
    extern SfFwGroup *iParticleExplosion(int32_t, SfFwVec *, int32_t, int32_t, int32_t, int32_t, int32_t);
    SfFwVec pos;
    SfFwVec vel;
    SfFwVec step;
    SfFwGroup *g;
    SfFwPart *p;
    int32_t n;
    int32_t i;
    int32_t delay;

    if (particleFireWaveFlag == 0) {
        pos.vx = SfParticleViewMatrixRef->frame->t[0];
        pos.vy = SfParticleViewMatrixRef->frame->t[1];
        pos.vz = SfParticleViewMatrixRef->frame->t[2];
        pos.vy = (int32_t)(0u - (uint32_t)pos.vy);
        vel.vx = SfParticleViewMatrixRef->frame->m[0][2];
        vel.vy = SfParticleViewMatrixRef->frame->m[1][2];
        vel.vz = SfParticleViewMatrixRef->frame->m[2][2];
        particleFireWaveFlag = 1;
        vel.vy = -vel.vy;
        pos.vx = (uint32_t)pos.vx + (vel.vx >> 2);
        pos.vy = SfParticleDefaultFloor;
        pos.vz = (uint32_t)pos.vz + (vel.vz >> 2);
        ParticleInitLifeColorNoInfrared(16, 0x808080);
        gParticleSmokeSize = 0x3010;
        step.vx = -(vel.vz >> 3);
        step.vz = vel.vx >> 3;
        pos.vx = (uint32_t)pos.vx - step.vx;
        pos.vz = (uint32_t)pos.vz - step.vz;
        vel.vx = -vel.vx >> 7;
        vel.vz = -vel.vz >> 7;
        vel.vy = -vel.vy * 32;
        for (n = 0; n < 3; n++) {
            pos.vx = (uint32_t)pos.vx + step.vx;
            pos.vz = (uint32_t)pos.vz + step.vz;
            g = iParticleExplosion(-1, &pos, 3, -1, 0, 0x800, 0);
            if (g != 0) {
                delay = 1;
                for (i = g->head; i >= 0; i = p->next) {
                    p = &SfParticlePool[i];
                    p->vel = vel;
                    p->life = 12;
                    p->state = delay;
                    delay += p->life / 3;
                }
                g->x = n - 1;
                g->wind = 0;
                g->depthBias = -127;
                g->fade = 0x8000FF00;
            }
        }
        EGSDisplaySetFlashTime(100);
    }
}
#endif


/* SF1 unit: demo_map_matches part 22 of 270 */
/* 0x80050D1C: ParticleHitWall (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns an 8-particle wall-hit burst at a point along the negated surface normal. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t *ParticleHitWall(int32_t unused, SfOffset4 *pos, uint8_t *normal, uint32_t color)
{
    typedef struct SfHitWallVector { int32_t x, y, z, pad; } SfHitWallVector;
    extern uint32_t gSystemTick[];
    extern int32_t gParticleSmokeSize;
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, void *owner);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfHitWallVector n;
    uint8_t *g;

    GTEMath_VectorNormal((uint32_t)normal, (uint32_t)&n);
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColorFade((gSystemTick[0] & 1) | 4, color);
    gParticleSmokeSize = 32;
    ParticleInitNegativeDirection((SfVector3 *)&n, 0x7FFF, 0);
    g = ParticlePoolAllocate(8, NULL);
    if (g != NULL) {
        g[35] = 3;
        *(int32_t *)(g + 44) = 7;
        *(int16_t *)(g + 28) = 0;
        *(int16_t *)(g + 26) = 0;
        *(int32_t *)(g + 48) = 3;
        ParticleStart(g, 8);
    }
    return g;
}
#endif


/* SF1 unit: main_a_retail part 43 of 278 */
/* ParticleHitWallChopper: retail 0x800510E4, 32 bytes; prototype 0x80051B48 (SIPHON.MAP). */
void ParticleHitWallChopper(void * first, void * second)
{
    extern void ParticleHitSnow(void *first, void *second, int32_t mode);
    ParticleHitSnow(first, second, 0);
}


/* SF1 unit: main_a_retail part 156 of 278 */
/* ParticleHitChopper: retail 0x80051104, 156 bytes; prototype 0x80051B68 (SIPHON.MAP). */
uint8_t *ParticleHitChopper(int32_t unused, const SfOffset4 *point, const SfVector3 *direction)
{
    extern int32_t gParticleSmokeSize;
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *particle, int32_t count);
    uint8_t *particle;
    (void)unused;
    ParticleInitEmitterPoint(point);
    ParticleInitLifeColorFade(20, 0x50b4ff);
    gParticleSmokeSize = 48;
    ParticleInitNegativeDirection(direction, 32767, 3);
    particle = ParticlePoolAllocate(20, 0);
    if (particle != 0) {
        particle[35] = 3;
        *(int16_t *)(particle + 26) = -4096;
        *(int32_t *)(particle + 44) = 7;
        *(int16_t *)(particle + 28) = 0;
        *(int32_t *)(particle + 48) = 3;
        ParticleStart(particle, 20);
    }
    return particle;
}


/* SF1 unit: counterpart_matches part 36 of 127 */
/* 0x800511A0: ParticleFindFloor (prototype MAP name). Returns the first per-level floor height (minus 96) whose height-128 lies
   below y; levels 21+ use the default floor. */
int32_t ParticleFindFloor(int32_t y)
{
    extern uint16_t gSysInfo[];
    extern int16_t SfParticleDefaultFloor;
    extern uint8_t SfParticleFloorCounts[];
    extern int16_t SfParticleFloorHeights[][7];
    int32_t floor;
    int32_t i;
    int32_t count;
    int16_t *heights;

    if (gSysInfo[0] < 21) {
        count = SfParticleFloorCounts[(int16_t)gSysInfo[0]];
        floor = y;
        i = 0;
        heights = SfParticleFloorHeights[(int16_t)gSysInfo[0]];
        for (; i < count; i++) {
            if (heights[i] - 128 < y) {
                floor = heights[i] - 96;
                break;
            }
        }
    } else {
        floor = SfParticleDefaultFloor;
    }
    return floor;
}


/* SF1 unit: demo_map_matches part 37 of 270 */
/* 0x8005123C: ParticleSparkShower (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Spawns a spark shower at a point: finds the floor below (offset in the level type 8 case), aims the burst up and seeds random spark velocities and colours. Retail uses update type 7. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void *ParticleSparkShower(int32_t *pos, int32_t size, int32_t color)
{
    typedef struct SfPssVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPssVec;
    typedef struct SfPssGroup {
        uint8_t pad00[26];
        int16_t wind;
        int16_t floor;
        uint8_t pad1E[5];
        uint8_t unk23;
        uint8_t pad24[2];
        int8_t unk26;
        uint8_t pad27[5];
        int32_t updateType;
        int32_t drawType;
    } SfPssGroup;
    extern int16_t sfPssLevel[] __asm__("gSysInfo");
    extern int16_t SfParticleActiveCount;
    extern int32_t gParticleSmokeSize;
    extern int rand(void);
    extern int32_t ParticleFindFloor(int32_t y);
    extern void ParticleInitEmitterMask(int32_t *pos, SfPssVec *mask);
    extern void ParticleInitLifeColorFade(int32_t life, int32_t color);
    extern SfPssGroup *ParticlePoolAllocate(int32_t count, void *arg);
    extern void ParticleStart(SfPssGroup *group, int32_t count);
    SfPssGroup *g = 0;
    SfPssVec dir = {0, 4096, 0, 0};
    SfPssVec mask;
    int32_t floor;

    size--;
    mask.z = size;
    mask.y = size;
    mask.x = size;
    if (SfParticleActiveCount + 16 < 120) {
        if (sfPssLevel[0] == 8) {
            floor = pos[1] - 96;
            floor = ParticleFindFloor(floor);
        } else {
            floor = ParticleFindFloor(pos[1]);
        }
        ParticleInitEmitterMask(pos, &mask);
        ParticleInitLifeColorFade((rand() & 0x1F) + 4, color);
        gParticleSmokeSize = 1104;
        ParticleInitDirection((const SfVector3 *)&dir, ((rand() & 3) << 15) | 0x7FFF, 0);
        g = ParticlePoolAllocate((rand() & 7) + 1, 0);
        if (g != 0) {
            g->unk23 = 2;
            g->wind = -10518;
            g->updateType = 7;
            g->floor = floor;
            g->drawType = 3;
            ParticleStart(g, (rand() & 7) + 1);
            g->unk26 = -20;
        }
    }
    return g;
}
#endif


/* SF1 unit: main_a_retail part 55 of 278 */
/* ParticleSparkShowerTime: retail 0x800513AC, 132 bytes; prototype 0x80051DF4 (SIPHON.MAP). */
void ParticleSparkShowerTime(void * first, void * second, void * third, int32_t count)
{
    extern uint8_t *ParticleSparkShower(void *first, void *second, void *third);
    int32_t i;
    for (i = 0; i < count; i++) {
        uint8_t *particle = ParticleSparkShower(first, second, third);
        if (particle != 0)
            particle[39] = (uint8_t)i;
    }
}


/* SF1 unit: main_a_retail part 237 of 278 */
/* ParticleSparkSphere: retail 0x80051430, 256 bytes; prototype 0x80051E78 (SIPHON.MAP). */
uint8_t *ParticleSparkSphere(const SfOffset4 * point, uint32_t color)
{
    extern int32_t gParticleSmokeSize;
    extern uint16_t SfParticleDefaultFloor;
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *particle, int32_t count);
    extern int rand(void);
    SfOffset4 direction = { { 0, 0, 0, 0 } };
    typedef struct { uint8_t pad00[26]; int16_t speed_1a; int16_t floor_1c; uint8_t pad1e[5]; uint8_t kind_23; uint8_t pad24[8]; int32_t life_2c; int32_t flags_30; } SfSparkView;
    uint8_t *particle;
    gParticleSmokeSize = 16528;
    ParticleInitEmitterPoint(point);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(40, color);
    ParticleInitDirection((const SfVector3 *)&direction, ((rand() & 3) << 15) | 0x7fff, 0);
    particle = ParticlePoolAllocate((rand() & 15) + 4, 0);
    if (particle != 0) {
        SfSparkView *view = (SfSparkView *)particle;
        view->kind_23 = 8;
        view->speed_1a = -5259;
        view->life_2c = 9;
        view->flags_30 = 0;
        view->floor_1c = (int16_t)SfParticleDefaultFloor;
        ParticleStart(particle, (rand() & 15) + 4);
        particle[36] = 3;
    }
    return particle;
}


/* SF1 unit: demo_map_matches part 130 of 270 */
/* 0x80051684: ParticleSparkFence (prototype SIPHON.MAP name at the aligned position (prototype 0x800520CC); retail derives the kind from sub_800D0028). Spawns fence sparks toward the player: normalises the horizontal vector from the hit point to the player, emits ParticleHitWall with colour 0xFFC8C8 and stores the player-animation-derived kind (sub_800D0028 + 28) in the group byte at +38. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleSparkFence(int32_t *pos)
{
    typedef struct SfSparkVector {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfSparkVector;
    extern uint8_t *ParticleHitWall(int32_t unused, SfOffset4 *pos, uint8_t *normal, uint32_t color);
    SfSparkVector dir;
    SfSparkVector target;
    int32_t kind;
    uint8_t *particle;

    kind = (int16_t)sub_800D0028(*(uint8_t **)(gObjPlayer + 8)) + 28;
    target = **(SfSparkVector **)(gObjPlayer + 12);
    target.vy = pos[1];
    dir.vx = target.vx - pos[0];
    dir.vy = target.vy - pos[1];
    dir.vz = target.vz - pos[2];
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    particle = ParticleHitWall(-1, (SfOffset4 *)pos, (uint8_t *)&dir, 0xFFC8C8);
    if (particle != NULL) {
        particle[38] = kind;
    }
}
#endif

/* 0x80051768: ParticleElectricalSparkShow (prototype SIPHON.MAP name at the aligned position (prototype 0x800521DC)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleElectricalSparkShow(void)
{
}
#endif

/* 0x80051770: ParticleElectricalSparkHide (prototype SIPHON.MAP name at the aligned position (prototype 0x800521E4)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleElectricalSparkHide(void)
{
}
#endif

/* 0x80051778: ParticleElectricalSpark (prototype SIPHON.MAP name at the aligned position (prototype 0x800521EC)). Emits an electrical spark burst at a point: 1-8 particles with a life of 5-12, a fixed upward direction from rodata, smoke size 32, and wind -0x2000. Returns the particle group. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t *ParticleElectricalSpark(int32_t unused, const SfOffset4 *pos, uint32_t color)
{
    extern SfOffset4 SfData_80011F60;
    extern int32_t gParticleSmokeSize;
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *particle, int32_t count);
    extern int rand(void);
    SfOffset4 dir = SfData_80011F60;
    int32_t count;
    int32_t life;
    uint8_t *particle;

    ParticleInitEmitterPoint(pos);
    count = (rand() & 7) + 1;
    life = (rand() & 7) + 5;
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(life, color);
    gParticleSmokeSize = 32;
    ParticleInitDirection((const SfVector3 *)&dir, 2047, 0);
    particle = ParticlePoolAllocate(count, 0);
    if (particle != 0) {
        particle[35] = 8;
        *(int16_t *)(particle + 26) = -8192;
        *(int32_t *)(particle + 44) = 7;
        *(int16_t *)(particle + 28) = 0;
        *(int32_t *)(particle + 48) = 3;
        ParticleStart(particle, count);
    }
    return particle;
}
#endif


/* SF1 unit: particle_glass */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x80051878 (ParticleGlassPoint in the prototype MAP). */
uint8_t *ParticleGlassPoint(int32_t source, int32_t object, const SfOffset4 *point)
{
    typedef struct {
        int32_t model;
        uint8_t unused04[48];
        uint8_t *runtime;
        uint8_t unused38[20];
    } ObjectInfo;
    typedef struct {
        int16_t kind;
        uint8_t unused02[18];
    } ModelInfo;
    typedef struct {
        uint8_t unused00[26];
        int16_t gravity, floor;
        uint8_t unused1e[5], size, colorMode, unused25;
        int8_t fade;
        uint8_t unused27[5];
        int32_t renderMode, extra;
    } Group;
    extern ObjectInfo *infos __asm__("gameObjectsInfo");
    extern ModelInfo *models __asm__("gameObjectsModelInfo");
    extern int32_t glassColors[];
    extern int32_t gParticleSmokeSize;
    extern int16_t SfParticleDefaultFloor;
    extern int32_t ParticleFindFloor(int32_t);
    extern uint8_t *ParticlePoolAllocate(int32_t, int32_t);
    extern void ParticleStart(uint8_t *, int32_t);
    extern int rand(void);
    auto inline void startBlueGroup(Group *group, const SfOffset4 *point, uint8_t size)
    {
        int16_t floor;
        group->size = size;
        floor = point->word[1] - 16;
        group->gravity = -10518;
        group->renderMode = 9;
        group->extra = 0;
        group->floor = floor;
        ParticleStart((uint8_t *)group, 8);
    }
    const SfOffset4 *position = point;
    int32_t direction[4] = {0, 4096, 0, 0};
    const SfVector3 *dir = (const SfVector3 *)direction;
    ObjectInfo *info = (ObjectInfo *)(object * sizeof(ObjectInfo) + (uintptr_t)infos);
    uint8_t *record = info->runtime;
    Group *g;
    int32_t normalFloor;

    if (object != 666) {
        int16_t kind = models[info->model].kind;
        if (kind == 77) {
            ParticleInitEmitterPoint(position);
            ParticleInitAngle(512, 255, 255);
            ParticleInitLifeColor(12, 0x204080);
            gParticleSmokeSize = 642;
            ParticleInitDirection(dir, 32767, 2);
            g = (Group *)ParticlePoolAllocate(8, 0);
            if (g)
                startBlueGroup(g, position, 4);
            direction[1] = 8192;
            ParticleInitAngle(1365, 0, 255);
            ParticleInitLifeColor(7, 0x6080C0);
            ParticleInitDirection(dir, 4095, 1);
            g = (Group *)ParticlePoolAllocate(8, 0);
            if (g) {
                startBlueGroup(g, position, 5);
                g->colorMode = 3;
            }
            goto finish;
        } else if (kind == 85) {
            int32_t mask[4] = {7, 63, 7, 0};
            int32_t floor;
            direction[1] = 16384;
            ParticleInitEmitterMask((const int32_t *)position, mask);
            ParticleInitAngle(1365, 255, 255);
            ParticleInitLifeColor(10, 0x102040);
            gParticleSmokeSize = 128;
            floor = ((const int32_t *)position)[1] - 64;
            if (SfParticleDefaultFloor < floor)
                floor = SfParticleDefaultFloor;
            ParticleInitDirection(dir, 32767, 1);
            g = (Group *)ParticlePoolAllocate(20, 0);
            if (g) {
                g->size = 5;
                g->gravity = -10518;
                g->floor = floor;
                g->renderMode = 9;
                g->extra = 0;
                ParticleStart((uint8_t *)g, 20);
                g->fade = -10;
            }
            ParticleInitLifeColor(10, 0x0A152A);
            g = (Group *)ParticlePoolAllocate(20, 0);
            if (g) {
                g->size = 5;
                g->gravity = -10518;
                g->floor = floor;
                g->renderMode = 9;
                g->extra = 0;
                ParticleStart((uint8_t *)g, 20);
                g->colorMode = 3;
                g->fade = -10;
            }
            goto finish;
        } else if (kind == 114) {
            int32_t mask[4] = {31, 63, 31, 0};
            int32_t color = glassColors[infos[object].model];
            ParticleInitEmitterMask((const int32_t *)position, mask);
            ParticleInitAngle(1365, 0, 255);
            ParticleInitLifeColorFade(4, color);
            gParticleSmokeSize = 48;
            ParticleInitDirection(dir, 65535, 2);
            g = (Group *)ParticlePoolAllocate(20, 0);
            if (g) {
                g->size = 8;
                g->gravity = -5259;
                g->floor = 0;
                g->renderMode = 9;
                g->extra = 0;
                ParticleStart((uint8_t *)g, 20);
                g->colorMode = 2;
            }
            ParticleInitLifeColorFade(4, color + (color >> 1));
            gParticleSmokeSize = 32;
            g = (Group *)ParticlePoolAllocate(20, 0);
            if (g) {
                g->size = 8;
                g->gravity = -3506;
                g->floor = 0;
                g->renderMode = 9;
                g->extra = 0;
                ParticleStart((uint8_t *)g, 20);
                g->colorMode = 1;
            }
            goto finish;
        }
    }
    ParticleInitEmitterPoint(position);
    normalFloor = ParticleFindFloor(((const int32_t *)position)[1]);
    ParticleInitAngle(512, 255, 255);
    ParticleInitLifeColor(12, 0xEF9F9F);
    gParticleSmokeSize = 514;
    ParticleInitDirection((const SfVector3 *)direction, 32767, 0);
    g = (Group *)ParticlePoolAllocate(16, 0);
    if (g) {
        g->size = 8;
        g->gravity = -10518;
        g->floor = normalFloor;
        g->renderMode = 3;
        g->extra = 0;
        ParticleStart((uint8_t *)g, 16);
    }
    if (*record & 2) {
        Group *dust;
        ParticleInitAngle(1365, 0, 255);
        ParticleInitLifeColorFade(8, 65535);
        gParticleSmokeSize = 2;
        ParticleInitDirection((const SfVector3 *)direction, 65535, 1);
        dust = (Group *)ParticlePoolAllocate((rand() & 15) + 15, 0);
        if (dust) {
            dust->size = 3;
            dust->gravity = -5259;
            dust->floor = normalFloor;
            dust->renderMode = 9;
            dust->extra = 0;
            ParticleStart((uint8_t *)dust, (rand() & 15) + 15);
        }
    }
finish:
    return (uint8_t *)g;
}
#endif

/* SF1 unit: claude_main_r4 part 11 of 19 */
/* 0x80055298: ParticleUpdateLineMeter (prototype MAP name; UnfilteredSyphon particle.c). Line-meter particle update: walks the group's particles in SfParticlePool, follows the group's object (flag 0x10000), projects the particle before and after ParticleUpdateMovement into the line primitive (depth biased by the group), frees particles that died or left the screen, and sets the line colours (white flash every 16 ticks for flag 2, halved second colour for 0x400, semi-transparency for 0x200). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void ParticleUpdateLineMeter(uint8_t *group)
{
    typedef struct SfLmVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfLmVec;
    typedef struct SfLmGroup {
        uint32_t fade;
        uint32_t flags;
        uint8_t pad08[12];
        int16_t gobjId;
        uint8_t pad16[8];
        int16_t head;
        uint8_t pad20[6];
        int8_t unk26;
    } SfLmGroup;
    typedef struct SfLmLine {
        uint32_t tag;
        int32_t z;
        uint32_t pad08;
        union {
            uint32_t word;
            struct {
                uint8_t r;
                uint8_t g;
                uint8_t b;
                uint8_t code;
            } c;
        } rgbc0;
        uint32_t xy0;
        uint32_t rgb1;
        uint32_t xy1;
    } SfLmLine;
    typedef struct SfLmParticle {
        SfLmVec pos;
        SfLmVec vel;
        int32_t color;
        int16_t state;
        int16_t next;
        uint8_t prim[64];
    } SfLmParticle;
    typedef struct SfLmMove {
        SfLmVec pos;
        SfLmVec vel;
    } SfLmMove;
    typedef struct SfLmObj {
        uint8_t pad00[12];
        SfLmMove *move;
    } SfLmObj;
    typedef struct SfLmInfo {
        int32_t type;
        uint8_t pad04[48];
        SfLmObj *runtime;
        uint8_t pad38[20];
    } SfLmInfo;
    extern SfLmInfo *sfLmInfos __asm__("gameObjectsInfo");
    extern SfLmParticle SfParticlePool[];
    extern uint32_t gSystemTick;
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, void *particle);
#define g ((SfLmGroup *)group)
    SfLmVec screen;
    int32_t prev = 0;
    int32_t i = g->head;
    int32_t next;
    SfLmParticle *p;
    SfLmLine *line;
    SfLmMove *move;
    int32_t depth;
    int32_t bias;
    uint32_t color;

    while (i >= 0) {
        p = &SfParticlePool[i];
        next = p->next;
        if (g->flags & 0x10000) {
            move = sfLmInfos[g->gobjId].runtime->move;
            p->pos.vx += move->vel.vx >> 13;
            p->pos.vy += move->vel.vy >> 13;
            p->pos.vz += move->vel.vz >> 13;
        }
        EGSDisplayTransformWorldToScreen(&p->pos, &screen.vx);
        line = (SfLmLine *)p->prim;
        if (screen.vz <= 0 || !ParticleUpdateMovement(group, p)) {
            goto free;
        }
        line->xy1 = (uint16_t)screen.vx - (screen.vy << 16);
        depth = (screen.vz >> 2) - (screen.vz >> 4);
        depth += (bias = g->unk26 - 16);
        if (depth >= 0) {
            line->z = depth;
        } else {
            line->z = 0;
        }
        EGSDisplayTransformWorldToScreen(&p->pos, &screen.vx);
        if (screen.vz <= 0) {
        free:
            ParticleFree(group, p, prev, i);
            i = next;
        } else {
            color = p->color;
            if ((g->flags & 2) && !((gSystemTick + i) & 0xF)) {
                color = 0xFFFFFF;
            }
            line->xy0 = (uint16_t)screen.vx - (screen.vy << 16);
            if (color & 0xFF000000) {
                line->rgbc0.word = (color & 0xFFFFFF) | 0x50000000;
            } else {
                line->rgbc0.word = color | 0x50000000;
            }
            if (g->flags & 0x400) {
                line->rgb1 = (uint32_t)(p->color & 0xFEFEFE) >> 1;
            } else {
                line->rgb1 = p->color;
            }
            prev = i;
            if (g->flags & 0x200) {
                line->rgbc0.c.code |= 2;
            }
            i = next;
        }
    }
#undef g
}
#endif

/* 0x80051E08: particleGlassTexture (prototype MAP name; UnfilteredSyphon particle.c). Maps three glass-pane vertices to texture u/v within the current glass texture (SfHalf_80116750..80116774: tpage, clut, origin, size and pane extent) and stores the CLUT and tpage words of the polygon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail object layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void particleGlassTexture(uint8_t *polyPtr, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    typedef struct SfGtUV {
        uint8_t u;
        uint8_t v;
        uint16_t attr;
    } SfGtUV;
    typedef struct SfGtPoly {
        uint8_t pad00[20];
        SfGtUV uv0;
        uint8_t pad18[4];
        SfGtUV uv1;
        uint8_t pad20[4];
        SfGtUV uv2;
    } SfGtPoly;
    extern int16_t SfHalf_80116750;
    extern int16_t SfHalf_80116754;
    extern int16_t SfHalf_80116758;
    extern int16_t SfHalf_8011675C;
    extern int16_t SfHalf_80116760;
    extern int16_t SfHalf_80116764;
    extern int16_t SfHalf_80116768;
    extern int16_t SfHalf_8011676C;
    extern int16_t SfHalf_80116770;
    extern int16_t SfHalf_80116774;
#define poly ((SfGtPoly *)polyPtr)
    SfGtUV *uv;
    int32_t page;
    int32_t u;
    int32_t v;

    u = SfHalf_80116758 + (x0 - SfHalf_80116768) * SfHalf_80116760 / SfHalf_80116770;
    v = SfHalf_8011675C + SfHalf_80116764 - (y0 - SfHalf_8011676C) * SfHalf_80116764 / SfHalf_80116774;
    uv = &poly->uv0;
    page = SfHalf_80116750 & 0x1F;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = SfHalf_80116754;
    u = SfHalf_80116758 + (x1 - SfHalf_80116768) * SfHalf_80116760 / SfHalf_80116770;
    v = SfHalf_8011675C + SfHalf_80116764 - (y1 - SfHalf_8011676C) * SfHalf_80116764 / SfHalf_80116774;
    uv = &poly->uv1;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
    uv->attr = SfHalf_80116750;
    u = SfHalf_80116758 + (x2 - SfHalf_80116768) * SfHalf_80116760 / SfHalf_80116770;
    v = SfHalf_8011675C + SfHalf_80116764 - (y2 - SfHalf_8011676C) * SfHalf_80116764 / SfHalf_80116774;
    uv = &poly->uv2;
    uv->u = (u - (page < 16 ? page << 6 : (page - 16) << 6)) * 2;
    uv->v = v;
#undef poly
}
#endif


/* SF1 unit: demo_map_matches part 151 of 270 */
/* 0x800520B0: ParticleBuildGlass (placeholder name kept because ParticleGlassPaneWall and ParticleGlassPaneCeiling bind it by this name; the prototype SIPHON.MAP names the counterpart ParticleBuildGlass (particle.c)). Glass shard build: places a shard at the centroid-weighted point of the pane corner, edge and centre vectors, scales the third corner by a random 8..23/8 factor, optionally textures the shard polygon (particleGlassTexture), and stores each corner as angle (ratan2), radius (SquareRoot0) and depth in the XY plane (type 3) or ZY plane (type 6), clearing the spin. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleBuildGlass(void *shardArg, void *aArg, void *bArg, void *cArg, int32_t plane, int32_t textured)
{
    typedef struct SfPbgVec { int32_t vx, vy, vz, pad; } SfPbgVec;
    typedef struct SfPbgShard { int32_t pos[3]; uint8_t pad0c[28]; uint8_t poly[40]; int16_t corner[3][3]; int16_t spin; } SfPbgShard;
    extern int32_t sfPbgRand(void) __asm__("rand");
    extern void sfPbgTexture(void *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("particleGlassTexture");
    extern int32_t sfPbgAtan2(int32_t, int32_t) __asm__("ratan2");
    extern int32_t sfPbgSqrt(int32_t) __asm__("SquareRoot0");
    SfPbgShard *shard = shardArg;
    SfPbgVec *a = aArg;
    SfPbgVec *b = bArg;
    SfPbgVec *c = cArg;
    int32_t tx, ty, tz;
    int32_t cx, cy, cz;
    int32_t x0, y0, z0;
    int32_t x1, y1, z1;
    int32_t x2, y2, z2;
    int32_t scale;

    tx = (a->vx + (b->vx >> 1) + c->vx) >> 1;
    ty = (a->vy + (b->vy >> 1) + c->vy) >> 1;
    tz = (a->vz + (b->vz >> 1) + c->vz) >> 1;
    shard->pos[0] = cx = (a->vx + (b->vx >> 1) + tx) >> 1;
    shard->pos[1] = cy = (a->vy + (b->vy >> 1) + ty) >> 1;
    shard->pos[2] = cz = (a->vz + (b->vz >> 1) + tz) >> 1;
    x0 = a->vx - cx;
    y0 = a->vy - cy;
    z0 = a->vz - cz;
    x1 = x0 + b->vx;
    y1 = y0 + b->vy;
    z1 = z0 + b->vz;
    scale = (sfPbgRand() & 0xF) + 8;
    x2 = (tx - cx) * scale >> 3;
    y2 = (ty - cy) * scale >> 3;
    z2 = (tz - cz) * scale >> 3;
    if (plane == 3) {
        if (textured) {
            sfPbgTexture(shard->poly, cx + x0, cy + y0, cx + x1, cy + y1, cx + x2, cy + y2);
        }
        shard->corner[0][0] = sfPbgAtan2(y0, x0);
        shard->corner[0][1] = sfPbgSqrt(y0 * y0 + x0 * x0);
        shard->corner[0][2] = z0;
        shard->corner[1][0] = sfPbgAtan2(y1, x1);
        shard->corner[1][1] = sfPbgSqrt(y1 * y1 + x1 * x1);
        shard->corner[1][2] = z1;
        shard->corner[2][0] = sfPbgAtan2(y2, x2);
        shard->corner[2][1] = sfPbgSqrt(y2 * y2 + x2 * x2);
        shard->corner[2][2] = z2;
    } else if (plane == 6) {
        if (textured) {
            sfPbgTexture(shard->poly, cz + z0, cy + y0, cz + z1, cy + y1, cz + z2, cy + y2);
        }
        shard->corner[0][0] = sfPbgAtan2(y0, z0);
        shard->corner[0][1] = sfPbgSqrt(y0 * y0 + z0 * z0);
        shard->corner[0][2] = x0;
        shard->corner[1][0] = sfPbgAtan2(y1, z1);
        shard->corner[1][1] = sfPbgSqrt(y1 * y1 + z1 * z1);
        shard->corner[1][2] = x1;
        shard->corner[2][0] = sfPbgAtan2(y2, z2);
        shard->corner[2][1] = sfPbgSqrt(y2 * y2 + z2 * z2);
        shard->corner[2][2] = x2;
    }
    shard->spin = 0;
}
#endif


/* SF1 unit: demo_map_matches part 270 of 270 */
#ifdef SF_PS1_MATCHING
/* US pane particle range mask. Compared with ParticleRangeMask in
 * MrSapps/UnfilteredSyphon 76bbd940 particle.c with the author's permission.
 * FORCED: register_hint binds the GTE output to v1. The asm_barrier keeps
 * extent and the initial return value live. spelled_arithmetic preserves
 * the nontrapping negate even for INT_MIN. gte_lzc_asm covers only the
 * approved SF_GTE_LZC at 0x80052460 through 0x8005246F. */
int32_t ParticleRangeMask(int32_t extent)
{
    register int32_t leadingBits __asm__("$3");
    int32_t result = 0;

    if (extent < 0)
        extent = (int32_t)(0u - (uint32_t)extent);
    if (extent > 0) {
        __asm__("" : "=r"(extent) : "0"(extent), "r"(result));
        leadingBits = 0;
        SF_GTE_LZC(leadingBits, extent);
        /* Retail performs the transfer but never uses its result. */
        result = 0x7fffffff;
    }
    return result;
}
#endif

/* SF1 unit: counterpart_matches part 124 of 127 */
/* 0x80052480: ParticleGlassPaneWall (prototype MAP name; counterpart 0x80052DC8). Shatters a glass pane: optionally binds the model texture (tpage, clut and texture window halfs at gp+2792..2828), builds the emitter plane from the pane extents, pushes away from the shooter unless the pane is a fixed class-49 object, spawns the shard group and two dust puffs, then seeds the pane edge shards through ParticleBuildGlass with a random fall speed and spin. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir)
{
    typedef struct SfPaneVec
    {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPaneVec;

    typedef struct SfPaneTexture
    {
        int16_t x;
        int16_t y;
        int16_t w;
        int16_t h;
        uint16_t clut_x;
        uint16_t clut_y;
        uint8_t pad_0c[4];
    } SfPaneTexture;

    typedef struct SfPaneParticle
    {
        uint8_t pad_00[20];
        int32_t vel_y;
        uint8_t pad_18[14];
        int16_t next;
        uint8_t pad_28[60];
        int16_t spin;
        uint8_t pad_66[2];
    } SfPaneParticle;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
#ifdef SF_PS1_MATCHING
    extern SfPaneParticle sfPanePool[] __asm__("SfParticlePool");
#define SF_PANE_POOL sfPanePool
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_PANE_POOL ((SfPaneParticle *)(void *)SfHostParticlePool())
#endif
    extern int16_t SfParticleActiveCount;
    extern int16_t SfParticleDefaultFloor;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfHalf_80116750;
    extern int16_t SfHalf_80116754;
    extern int16_t SfHalf_80116758;
    extern int16_t SfHalf_8011675C;
    extern int16_t SfHalf_80116760;
    extern int16_t SfHalf_80116764;
    extern int16_t SfHalf_80116768;
    extern int16_t SfHalf_8011676C;
    extern int16_t SfHalf_80116770;
    extern int16_t SfHalf_80116774;
    extern int rand(void);
    extern int32_t iegsDisplay_800CF5AC(int32_t texture, void *out);
    extern int32_t ParticleFindFloor(int32_t y);
    extern int32_t ParticleRangeMask(int32_t extent);
    extern void ParticleBuildGlass(void *particle, void *pos, void *edge, void *center, int32_t plane, int32_t textured);
    extern void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, int32_t *size);
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
#define SF_PANE_FIXED(id) ((id) != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 49)
    SfPaneVec center;
    SfPaneVec size;
    SfPaneVec push = { 0, 0, 0, 0 };
    SfPaneVec delta;
    SfPaneTexture tex;
    SfPaneVec pos;
    SfPaneVec edge;
    int32_t plane;
    int32_t rows;
    int32_t cols;
    int32_t textured = 0;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t spin;
    int32_t dx, dy, dz;
    int32_t floor;
    uint8_t *g;
    uint8_t *dust;
    SfPaneParticle *p;
    int32_t i;
    int32_t n;
    int32_t r;
    int32_t s;
    int32_t s2;
    uint8_t *frame;
    int32_t id;
    int32_t flag;
    int32_t count;
    uint8_t *model;

    id = *(int16_t *)(obj + 2);
    flag = 0;
    if (obj != 0) {
        model = *(uint8_t **)(*(uint8_t **)(obj + 8) + 16);
        if ((*(uint32_t *)(model + 40) & 0x4000000) && iegsDisplay_800CF5AC(*(int32_t *)(model + 32), &tex) == 0) {
            SfHalf_80116758 = tex.x;
            SfHalf_8011675C = tex.y;
            SfHalf_80116760 = tex.w - 1;
            SfHalf_80116764 = tex.h - 1;
            SfHalf_80116750 = GetTPage(1, 1, tex.x, tex.y);
            textured = 0x8000;
            SfHalf_80116754 = (tex.clut_y << 6) | ((tex.clut_x >> 4) & 0x3F);
        }
    }
    dx = abs(max[0] - min[0]);
    dy = max[1] - min[1];
    if (SF_PANE_FIXED(id)) {
        floor = dy > 0 ? min[1] : max[1];
    } else {
        floor = dy > 0 ? min[1] : max[1];
        if (shooter == gPlayerOffset && SfParticleDefaultFloor < floor - 32)
            flag = 16;
        floor = ParticleFindFloor(floor);
    }
    dz = abs(max[2] - min[2]);
    size.x = ParticleRangeMask(dx);
    size.y = ParticleRangeMask(dy);
    size.z = ParticleRangeMask(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    if (shooter >= 0) {
        frame = *(uint8_t **)((uint8_t *)&gameObjectsInfo[shooter] + 52);
        pos.x = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(frame + 8) + 12) + 20);
        pos.y = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(frame + 8) + 12) + 24);
        pos.z = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(frame + 8) + 12) + 28);
        pos.y = -pos.y;
        delta.x = pos.x - center.x;
        delta.y = pos.y - center.y;
        delta.z = pos.z - center.z;
    } else {
        delta = *(SfPaneVec *)dir;
    }
    if (dz < dx) {
        plane = 3;
        if (!SF_PANE_FIXED(id))
            push.z = delta.z > 0 ? -0x4000 : 0x4000;
        if (textured) {
            SfHalf_80116768 = min[0];
            SfHalf_8011676C = min[1];
            SfHalf_80116770 = dx;
            SfHalf_80116774 = dy;
        }
    } else {
        plane = 6;
        if (!SF_PANE_FIXED(id))
            push.x = delta.x > 0 ? -0x4000 : 0x4000;
        if (textured) {
            SfHalf_80116768 = min[2];
            SfHalf_8011676C = min[1];
            SfHalf_80116770 = dz;
            SfHalf_80116774 = dy;
        }
    }
    rows = (rand() & 1) + 2;
    cols = rows - (rand() & 1);
    if (cols < 2)
        cols = 1;
    ParticleInitEmitterXZPlane(min, max, &size.x);
    ParticleInitAngle(1365, 0, 0);
    if (textured == 0)
        ParticleInitLifeColor(1, 0xEF9F9F);
    else
        ParticleInitLifeColor(1, 0x3F3F3F);
    gParticleSmokeSize = textured | 0x202;
    ParticleInitDirection((const SfVector3 *)&push, 511, 0);
    count = (rows + cols) * 2;
    g = ParticlePoolAllocate(count, 0);
    if (g != 0) {
        g[35] = 16;
        *(int16_t *)(g + 26) = -10518;
        *(int32_t *)(g + 44) = 3;
        *(int16_t *)(g + 28) = floor;
        *(int32_t *)(g + 48) = 1;
        ParticleStart(g, count);
        g[38] = flag;
    }
    if (SfParticleActiveCount + 12 < 120) {
        ParticleInitEmitterMask(&center.x, &size.x);
        ParticleInitAngle(512, 3, 31);
        gParticleSmokeSize = 642;
        ParticleInitDirection((const SfVector3 *)&push, 0, 0);
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust[35] = size.y >> 3;
            *(int16_t *)(dust + 26) = -10646;
            *(int16_t *)(dust + 28) = floor;
            *(int32_t *)(dust + 44) = 9;
            *(int32_t *)(dust + 48) = 0;
            ParticleStart(dust, 6);
            dust[38] = flag;
        }
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust[35] = size.y >> 3;
            *(int16_t *)(dust + 26) = -10262;
            *(int16_t *)(dust + 28) = floor;
            *(int32_t *)(dust + 44) = 9;
            *(int32_t *)(dust + 48) = 0;
            ParticleStart(dust, 6);
            dust[38] = flag;
        }
    }
    if (g != 0 && (i = *(int16_t *)(g + 30)) >= 0) {
        g[37] = plane;
        spin = (rand() & 0x3F) - 31;
        stepY = (max[1] - min[1]) / rows;
        pos.y = min[1];
        for (n = 0; n < rows; n++) {
            p = &SF_PANE_POOL[i];
            r = (rand() & 7) + 7;
            pos.x = min[0];
            pos.z = min[2];
            edge.x = 0;
            edge.z = 0;
            edge.y = r * stepY >> 4;
            ParticleBuildGlass(p, &pos, &edge, &center, plane, textured);
            p->vel_y = ((rand() & 0xF) + 1) << 11;
            s = spin >> (r & 1);
            p->spin = s;
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
            p = &SF_PANE_POOL[i];
            pos.x = max[0];
            pos.z = max[2];
            ParticleBuildGlass(p, &pos, &edge, &center, plane, textured);
            pos.y += stepY;
            p->spin = s;
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
        }
        stepX = (max[0] - min[0]) / cols;
        stepZ = (max[2] - min[2]) / cols;
        pos.x = min[0];
        pos.z = min[2];
        for (n = 0; n < cols; n++) {
            p = &SF_PANE_POOL[i];
            pos.y = min[1];
            r = (rand() & 7) + 7;
            edge.y = 0;
            edge.x = r * stepX >> 4;
            edge.z = r * stepZ >> 4;
            ParticleBuildGlass(p, &pos, &edge, &center, plane, textured);
            p->vel_y = ((rand() & 0xF) + 1) << 11;
            s2 = spin >> (r & 1);
            p->spin = s2;
            pos.y = max[1];
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
            p = &SF_PANE_POOL[i];
            ParticleBuildGlass(p, &pos, &edge, &center, plane, textured);
            pos.x += stepX;
            pos.z += stepZ;
            p->spin = s2;
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
        }
    }
    return g;
#undef SF_PANE_FIXED
#undef SF_PANE_POOL
}


/* SF1 unit: claude_main_r5 part 13 of 17 */
/* 0x80052EF8: ParticleGlassPaneCeiling (prototype MAP name, shape 0.998; UnfilteredSyphon particle.c). Shatters a ceiling glass pane: floor from the object's path (or ParticleFindFloor), texture mode for object type 0x56, a falling-shard group of 2*(rows+cols) particles plus two dust groups when the pool has room, then builds rows x cols shard pairs with ParticleBuildGlass (prototype ParticleBuildGlass). SF1 retail uses update types 3/9 and its own wind constants. --expand-div for the checked divisions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
uint8_t *ParticleGlassPaneCeiling(int32_t unused, int32_t id, int32_t *minPtr, int32_t *maxPtr)
{
    typedef struct SfGcVec {
        int32_t vx, vy, vz, pad;
    } SfGcVec;
    typedef struct SfGcPoint {
        int16_t x, y, z, pad;
    } SfGcPoint;
    typedef struct SfGcPath {
        int32_t unk00;
        SfGcPoint *points;
    } SfGcPath;
    typedef struct SfGcParticle {
        uint8_t pad00[20];
        int32_t velY;
        uint8_t pad18[14];
        int16_t next;
        uint8_t pad28[60];
        int16_t spin;
        uint8_t pad66[2];
    } SfGcParticle;
    typedef struct SfGcGroup {
        uint8_t pad00[26];
        int16_t wind;
        int16_t floor;
        int16_t head;
        uint8_t pad20[3];
        uint8_t size;
        uint8_t pad24;
        uint8_t unk25;
        uint8_t pad26[6];
        int32_t updateType;
        int32_t drawType;
    } SfGcGroup;
    extern int32_t LevelGetPathInfo(int32_t id, int32_t *velocity, SfGcPath **path);
    extern int32_t ParticleFindFloor(int32_t y);
    extern int32_t ParticleRangeMask(int32_t value);
    extern void ParticleInitEmitterMask(SfGcVec *origin, SfGcVec *mask);
    extern void ParticleInitAngle(int32_t angle, int32_t a1, int32_t a2);
    extern void ParticleInitLifeColor(int32_t life, int32_t color);
    extern SfGcGroup *ParticlePoolAllocate(int32_t count, void *owner);
    extern void ParticleStart(SfGcGroup *group, int32_t count);
    extern void ParticleBuildGlass(SfGcParticle *p, SfGcVec *pos, SfGcVec *edge, SfGcVec *center, int32_t type, int32_t textured);
    extern int rand(void);
    extern int16_t SfHalf_80116768;
    extern int16_t SfHalf_8011676C;
    extern int16_t SfHalf_80116770;
    extern int16_t SfHalf_80116774;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfParticleActiveCount;
    extern SfGcVec SfData_8010C888;
    extern SfGcParticle SfParticlePool[];
#define min ((SfGcVec *)minPtr)
#define max ((SfGcVec *)maxPtr)
#define GOBJ_TYPE(i) ((i) == 666 ? 666 : gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00)
    SfGcVec center;
    SfGcVec size;
    int32_t velocity;
    SfGcPath *path;
    int32_t rows;
    int32_t cols;
    int32_t textured;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t spin;
    int32_t dx, dy, dz;
    int32_t floor;
    SfGcGroup *g;
    SfGcGroup *dust;
    SfGcParticle *p;
    int32_t i;
    int32_t n;
    int32_t r;
    int32_t s;
    int32_t s2;

    path = 0;
    LevelGetPathInfo(id, &velocity, &path);
    textured = 0;
    if (path != 0) {
        floor = path->points[1].y;
    } else {
        floor = ParticleFindFloor(min->vy);
    }
    if (GOBJ_TYPE(id) == 0x56) {
        textured = 0x8000;
        floor = -0x1BC;
    }
    dx = __builtin_abs(max->vx - min->vx);
    dy = __builtin_abs(max->vy - min->vy);
    dz = __builtin_abs(max->vz - min->vz);
    size.vx = ParticleRangeMask(dx);
    size.vy = ParticleRangeMask(dy);
    size.vz = ParticleRangeMask(dz);
    center.vx = (min->vx + max->vx) >> 1;
    center.vy = (min->vy + max->vy) >> 1;
    center.vz = (min->vz + max->vz) >> 1;
    if (textured) {
        SfHalf_80116770 = dx;
        SfHalf_80116774 = dz;
        SfHalf_80116768 = min->vx;
        SfHalf_8011676C = min->vz;
    }
    rows = (rand() & 3) + 1;
    cols = (rand() & 3) + 1;
    ParticleInitEmitterMask(&center, &size);
    ParticleInitAngle(0x555, 0, 0);
    ParticleInitLifeColor(1, 0xEF9F9F);
    gParticleSmokeSize = textured | 0x202;
    ParticleInitDirection((const SfVector3 *)&SfData_8010C888, 0, 0);
    g = ParticlePoolAllocate((rows + cols) * 2, 0);
    if (g != 0) {
        g->size = 16;
        g->wind = -0x2916;
        g->updateType = 3;
        g->floor = floor;
        g->drawType = 1;
        ParticleStart(g, (rows + cols) * 2);
    }
    if (SfParticleActiveCount + 12 < 0x78) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        gParticleSmokeSize = 0x282;
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust->size = size.vx >> 4;
            dust->wind = -0x2996;
            dust->floor = floor;
            dust->updateType = 9;
            dust->drawType = 0;
            ParticleStart(dust, 6);
        }
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust->size = size.vx >> 3;
            dust->floor = floor;
            dust->wind = -0x2816;
            dust->updateType = 9;
            dust->drawType = 0;
            ParticleStart(dust, 6);
        }
    }
    if (g != 0 && (i = g->head) >= 0) {
        SfGcVec pos;
        SfGcVec edge;

        g->unk25 = 3;
        spin = (rand() & 0x3F) - 0x1F;
        stepY = (max->vy - min->vy) / rows;
        stepX = (max->vx - min->vx) / rows;
        pos.vx = min->vx;
        pos.vy = min->vy;
        for (n = 0; n < rows; n++) {
            p = &SfParticlePool[i];
            pos.vz = min->vz;
            r = (rand() & 7) + 7;
            edge.vz = 0;
            edge.vx = r * stepX >> 4;
            edge.vy = r * stepY >> 4;
            ParticleBuildGlass(p, &pos, &edge, &center, 3, textured);
            p->velY = ((rand() & 0xF) + 1) << 11;
            s = spin >> (r & 1);
            p->spin = s;
            pos.vz = max->vz;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
            p = &SfParticlePool[i];
            ParticleBuildGlass(p, &pos, &edge, &center, 3, textured);
            pos.vx += stepX;
            pos.vy += stepY;
            p->velY = ((rand() & 0xF) + 1) << 11;
            p->spin = s;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
        }
        stepY = (max->vy - min->vy) / cols;
        stepZ = (max->vz - min->vz) / cols;
        pos.vy = min->vy;
        pos.vz = min->vz;
        for (n = 0; n < cols; n++) {
            p = &SfParticlePool[i];
            pos.vx = min->vx;
            r = (rand() & 7) + 7;
            edge.vx = 0;
            edge.vy = r * stepY >> 4;
            edge.vz = r * stepZ >> 4;
            ParticleBuildGlass(p, &pos, &edge, &center, 6, textured);
            p->velY = ((rand() & 0xF) + 1) << 11;
            s2 = spin >> (r & 1);
            p->spin = s2;
            pos.vx = max->vx;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
            p = &SfParticlePool[i];
            ParticleBuildGlass(p, &pos, &edge, &center, 6, textured);
            pos.vy += stepY;
            pos.vz += stepZ;
            p->velY = ((rand() & 0xF) + 1) << 11;
            p->spin = s2;
            i = SfParticlePool[i].next;
            if (i < 0) {
                return (uint8_t *)g;
            }
        }
    }
    return (uint8_t *)g;
#undef min
#undef max
#undef GOBJ_TYPE
}
#endif


/* SF1 unit: claude_main_r7_forced part 3 of 10 */
/* 0x80054FBC: ParticleUpdateMovement (prototype MAP name; UnfilteredSyphon particle.c). Shared particle step: ages and fades the particle, follows the group's object, integrates velocity (wind SfData_8012FA20 for flag 0x4000, gravity, drag for 0x10) and below the floor either kills, bounces with random spread (0x40) or stops it; returns 0 when it died. FORCED (block_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t ParticleUpdateMovement(uint8_t *group, void *particle)
{
    typedef struct SfPmVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfPmVec;
    typedef struct SfPmGroup {
        uint32_t fade;
        uint32_t flags;
        uint8_t pad08[12];
        int16_t gobjId;
        uint8_t pad16[4];
        int16_t wind;
        int16_t unk1C;
        uint8_t pad1E[4];
        uint8_t unk22;
    } SfPmGroup;
    typedef struct SfPmParticle {
        SfPmVec pos;
        SfPmVec vel;
        int32_t color;
        int16_t state;
    } SfPmParticle;
    typedef struct SfPmMove {
        SfPmVec pos;
        SfPmVec vel;
    } SfPmMove;
    typedef struct SfPmObj {
        uint8_t pad00[12];
        SfPmMove *move;
    } SfPmObj;
    typedef struct SfPmInfo {
        int32_t type;
        uint8_t pad04[48];
        SfPmObj *runtime;
        uint8_t pad38[20];
    } SfPmInfo;
    extern SfPmInfo *sfPmInfos __asm__("gameObjectsInfo");
    extern SfPmVec SfData_8012FA20;
#define g ((SfPmGroup *)group)
#define p ((SfPmParticle *)particle)
    uint32_t flags = g->flags;
    int32_t alive = 1;
    SfPmMove *move;
    int16_t life;
    int32_t half;
    int32_t quarter;
    int32_t r0;
    int32_t r1;
    int32_t vy;

    if (!(flags & 0x80)) {
        p->state--;
    }
    if (p->state == 0) {
        goto dead;
    }
    if (p->state < g->unk22) {
        p->color -= g->fade;
    }
    if (g->flags & 0x20000) {
        move = sfPmInfos[g->gobjId].runtime->move;
        p->pos.vx += move->vel.vx >> 12;
        p->pos.vy += move->vel.vy >> 12;
        p->pos.vz += move->vel.vz >> 12;
    }
    p->pos.vy += p->vel.vy >= 0 ? p->vel.vy >> 12 : -(-p->vel.vy >> 12);
    p->pos.vx += p->vel.vx;
    p->pos.vz += p->vel.vz;
    if (flags & 0x4000) {
        p->pos.vx += SfData_8012FA20.vx >> 5;
        p->pos.vz += SfData_8012FA20.vz >> 5;
    }
    p->vel.vy += g->wind;
    if (flags & 0x10) {
        p->vel.vx -= (p->vel.vx + 1) >> 4;
        p->vel.vz -= (p->vel.vz + 1) >> 4;
    }
    if (!(flags & 0x20) && p->pos.vy < g->unk1C) {
        if (flags & 0x80) {
        dead:
            alive = 0;
        } else if (flags & 0x40) {
            life = p->state;
            {
                int32_t rnd = rand() & life;

                /* FORCED: the empty do-while is a block barrier that keeps the rand() mask ahead of the
                   vel.vx load as in retail; without it the two loads swap (best natural result 181/183). */
                do {
                } while (0);
                vy = p->vel.vx;
                half = life >> 1;
                p->vel.vx = (vy >> 1) + rnd - half;
            }
            p->vel.vz = (p->vel.vz >> 1) + (rand() & life) - half;
            r0 = rand();
            r1 = rand() & half;
            quarter = life >> 2;
            vy = p->vel.vy >> ((r0 & 1) + 1);
            vy = vy >= 0 ? vy : -vy;
            vy += r1;
            vy -= quarter;
            p->vel.vy = vy;
            p->pos.vy = g->unk1C;
        } else {
            p->pos.vy = g->unk1C;
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
        }
    }
    return alive;
#undef g
#undef p
}
#endif


/* SF1 unit: upstream_named_reuse part 10 of 30 */
sint32 getShift(sint32 a1)
{
    FUNCTION_MARKER(0x80055530u, "SCUS_942.40");

    int i;

    for (i = 0; a1 > 0; ++i)
        a1 >>= 1;
    return i - 1;
}


/* SF1 unit: main_a_retail part 252 of 278 */
/* ParticleUpdateTracer: retail 0x800558C0, 524 bytes; prototype 0x8005732C (SIPHON.MAP). */
void ParticleUpdateTracer(uint8_t *tracers)
{
    typedef SfMainAParticle Particle;
    typedef struct { int32_t x; int32_t y; int32_t z; } SfTracerVec;
    extern Particle SfParticlePool[];
    extern uint8_t *SfTracerGroup;
    extern void ParticleFree(void *owner, void *particle, int32_t flags, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(void *world, void *screen);
    SfTracerVec scr;
    SfTracerVec tail;
    int32_t index = *(int16_t *)(tracers + 30);
    int32_t prev = 0;
#define SF_FIX_SHR(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))

    while (index >= 0) {
        uint8_t *p = (uint8_t *)&SfParticlePool[index];
        int32_t next = ((Particle *)p)->next_26;
        if (--*(int16_t *)(p + 36) == 0) {
            ParticleFree(tracers, p, prev, index);
        } else {
            int32_t c;
            tail.x = *(int16_t *)(p + 80);
            tail.y = *(int16_t *)(p + 82);
            tail.z = *(int16_t *)(p + 84);
            EGSDisplayTransformWorldToScreen(p, &scr);
            if (scr.z > 0) {
                *(int32_t *)(p + 64) = (uint16_t)scr.x - (scr.y << 16);
                EGSDisplayTransformWorldToScreen(&tail, &scr);
                if (scr.z > 0) {
                    *(int32_t *)(p + 56) = (uint16_t)scr.x - (scr.y << 16);
                    {
                        int32_t z = scr.z;
                        int32_t b = *(int8_t *)(tracers + 38) - 16;
                        c = (z >> 2) - (z >> 4);
                        c += b;
                    }
                    if (c >= 0)
                        *(int32_t *)(p + 44) = c;
                    else
                        *(int32_t *)(p + 44) = 0;
                } else {
                    *(int32_t *)(p + 64) = 0x04000400;
                    *(int32_t *)(p + 56) = 0x04000400;
                }
            } else {
                *(int32_t *)(p + 64) = 0x04000400;
                *(int32_t *)(p + 56) = 0x04000400;
            }
            *(int32_t *)(p + 0) += *(int32_t *)(p + 16);
            *(int16_t *)(p + 80) = (int16_t)(*(int16_t *)(p + 80) + *(int32_t *)(p + 16));
            c = SF_FIX_SHR(*(int32_t *)(p + 20));
            *(int32_t *)(p + 4) += c;
            *(int16_t *)(p + 82) = (int16_t)(*(int16_t *)(p + 82) + c);
            *(int32_t *)(p + 8) += *(int32_t *)(p + 24);
            *(int16_t *)(p + 84) = (int16_t)(*(int16_t *)(p + 84) + *(int32_t *)(p + 24));
            prev = index;
        }
        index = next;
    }
#undef SF_FIX_SHR
    if (*(int16_t *)(tracers + 30) < 0)
        SfTracerGroup = 0;
}


/* SF1 unit: demo_map_matches part 50 of 270 */
/* 0x80055ACC: ParticleUpdateShell (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Updates spent shell-casing particles: applies gravity and drift, projects them for depth sorting, and frees each casing when it reaches the floor, remembering the last freed one. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleUpdateShell(void *grp)
{
    typedef struct SfPusVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfPusVec;
    typedef struct SfPusGroup { uint8_t pad00[26]; int16_t wind; int16_t floor; int16_t head; uint8_t pad20[6]; int8_t bias; uint8_t pad27[13]; } SfPusGroup;
    typedef struct SfPusParticle { SfPusVec pos; SfPusVec vel; uint8_t pad20[4]; int16_t state; int16_t next; uint8_t pad28[4]; int32_t z; uint8_t pad30[8]; int32_t xy0; int32_t xy1; uint8_t pad40[34]; int16_t angle; int16_t step; uint8_t pad66[2]; } SfPusParticle;
    extern SfPusParticle sfPusPool[] __asm__("SfParticlePool");
    extern void *sfPusLanded __asm__("SfWord_801166F4");
    extern int32_t sfPusActive __asm__("SfWord_801166E0");
    extern int32_t sfPusCos(int32_t a) __asm__("rcos");
    extern int32_t sfPusSin(int32_t a) __asm__("rsin");
    extern void sfPusProject(void *world, SfPusVec *screen) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfPusFree(void *g, void *p, int32_t prev, int32_t i) __asm__("ParticleFree");
    SfPusGroup *g = grp;
    SfPusVec screen;
    SfPusVec tip;
    int32_t prev = 0;
    int32_t i = g->head;
    int32_t next;
    SfPusParticle *p;
    int32_t depth;
    int32_t bias;

    while (i >= 0) {
        p = &sfPusPool[i];
        next = p->next;
        if (--p->state == 0) {
            goto free;
        }
        p->angle += p->step;
        tip.x = p->pos.x + (sfPusCos(p->angle) >> 10);
        tip.y = p->pos.y;
        tip.z = p->pos.z + (sfPusSin(p->angle) >> 10);
        p->angle += p->step;
        sfPusProject(p, &screen);
        if (screen.z > 0) {
            p->xy1 = (uint16_t)screen.x - (screen.y << 16);
            sfPusProject(&tip, &screen);
            if (screen.z > 0) {
                p->xy0 = (uint16_t)screen.x - (screen.y << 16);
                depth = (screen.z >> 2) - (screen.z >> 4);
                depth += (bias = g->bias - 16);
                if (depth >= 0) {
                    p->z = depth;
                } else {
                    p->z = 0;
                }
            }
        }
        if (screen.z <= 0) {
        free:
            sfPusFree(g, p, prev, i);
        } else {
            p->pos.x += p->vel.x;
            p->vel.y += g->wind;
            p->pos.y += p->vel.y >> 12;
            p->pos.z += p->vel.z;
            if (p->pos.y < g->floor) {
                sfPusFree(g, p, prev, i);
                sfPusLanded = p;
            } else {
                prev = i;
            }
        }
        i = next;
    }
    if (g->head < 0) {
        sfPusActive = 0;
    }
}
#endif


/* SF1 unit: main_a_retail part 187 of 278 */
/* ssUpdateAndDisplay: retail 0x80055D14, 124 bytes; prototype 0x80057858 (SIPHON.MAP). */
void ssUpdateAndDisplay(uint8_t *ss)
{
    extern void (*updateFunc[9])(void *);
    extern void (*drawFunc[5])(void *);
    int32_t kind = *(int32_t *)(ss + 44);
    if (kind != 9)
        updateFunc[kind](ss);
    kind = *(int32_t *)(ss + 48);
    if (kind != 5 && drawFunc[kind] != 0)
        drawFunc[kind](ss);
}


/* SF1 unit: main_a_retail part 258 of 278 */
/* ParticleUpdateFireLight: retail 0x80055D90, 460 bytes; prototype 0x800578D4 (SIPHON.MAP). */
void ParticleUpdateFireLight(void)
{
    extern uint8_t *SfFireLightGroup;
    extern uint8_t *SfPrevFireLightGroup;
    extern int16_t SfFireLightScale;
    extern uint8_t SfFireLightFader;
    extern uint8_t SfFireLightBlastMark;
    extern uint8_t SfFireLight[48];
    extern int32_t SfFireLightPos[4];
    extern int32_t rand(void);
#ifdef SF_PS1_MATCHING
    extern void SfFireLightParams(uint8_t *light, int32_t radius, uint32_t color) __asm__("EGSDisplayPointSourceParams");
#else
    extern void EGSDisplayPointSourceParams(int32_t a1, int16_t a2, int32_t a3);
#define SfFireLightParams(light, radius, color) EGSDisplayPointSourceParams((int32_t)(uintptr_t)(light), (int16_t)(radius), (int32_t)(color))
#endif
    int32_t v;
    uint32_t color;

    if (SfFireLightGroup != SfPrevFireLightGroup) {
        SfFireLightBlastMark = 0;
        if (SfFireLightGroup != 0) {
            if (SfPrevFireLightGroup == 0) {
                if (*(int32_t *)SfFireLight == 0)
                    EGSDisplayPointSourceOn((uint32_t)(uintptr_t)SfFireLight);
                SfFireLightFader = 4;
            }
        } else {
            SfFireLightFader = 16;
        }
        SfPrevFireLightGroup = SfFireLightGroup;
    }
    if (SfFireLightGroup != 0) {
        if (SfFireLightFader != 0)
            SfFireLightFader--;
        v = ((4 - SfFireLightFader) << 5) + (rand() & 0x1F);
        color = ((v / 2 + (rand() & 0x1F)) << 8) + v;
        SfFireLightFader = 4;
        if (*(uint32_t *)(SfFireLightGroup + 4) & 0x80000) {
            color |= 0x80000000;
            *(uint32_t *)(SfFireLightGroup + 4) &= ~0x80000;
            SfFireLightBlastMark = 1;
        }
        SfFireLightParams(SfFireLight, SfFireLightScale * 2 + 100, color);
        EGSFrameSetPosition((SfFrame *)(uintptr_t)*(uint32_t *)(SfFireLight + 44), 0, (const SfVector3 *)SfFireLightPos);
    } else {
        if (SfFireLightFader != 0) {
            v = SfFireLightFader * 8 + 15;
            SfFireLightFader--;
            SfFireLightParams(SfFireLight, SfFireLightScale * 2 + 100, (((uint32_t)v >> 1) << 8) + v);
        }
        if (SfFireLightFader == 0 && *(int32_t *)SfFireLight != 0) {
            EGSDisplayPointSourceOff((uint32_t)(uintptr_t)SfFireLight);
            SfPrevFireLightGroup = 0;
        }
    }
#ifndef SF_PS1_MATCHING
#undef SfFireLightParams
#endif
}


/* SF1 unit: demo_map_matches part 162 of 270 */
/* 0x80055F5C: ParticleUpdate (prototype SIPHON.MAP name ParticleUpdate at 0x80057A90 (particle.c); retail adds the overlay breath puff, the taser sniper-mode tip and the camera-height tracking). Per-frame particle manager update: clears the pending song request, triggers the player's breath puff overlay effect every 32 ticks when particleBreathFlag is set and the player is eligible, updates damage packets and fire lights, detonates pending grenade-launcher groups and advances in-flight ones, positions the taser tip light, refreshes the default particle floor from the player's ground height, sets up the world-to-screen transform from the active camera, runs every live group's update and draw on the scratchpad stack, plays any requested song and finally posts message 16. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void ParticleUpdate(void)
{
    typedef struct SfPuVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfPuVec;
    typedef struct SfPuGroup {
        uint8_t pad00[8];
        int16_t x;
        int16_t y;
        int16_t z;
        uint8_t pad0e[8];
        int16_t pending;
        int16_t owner;
        uint8_t pad1a[4];
        int16_t head;
        uint8_t pad20[7];
        uint8_t delay;
        uint8_t pad28[4];
        int32_t updateType;
        uint8_t pad30[4];
    } SfPuGroup;
    typedef struct SfPuParticle {
        uint8_t pad[104];
    } SfPuParticle;
    typedef struct SfPuLight {
        int32_t on;
        uint8_t pad04[40];
        void *frame;
    } SfPuLight;
    typedef struct SfPuBone {
        uint8_t pad00[20];
        int32_t vx;
        int32_t vy;
        int32_t vz;
    } SfPuBone;
    typedef struct SfPuAnim {
        uint8_t pad00[24];
        SfPuBone **bones;
    } SfPuAnim;
    typedef struct SfPuHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfPuHealth;
    typedef struct SfPuPlayer {
        uint8_t pad00[8];
        SfPuAnim *anim;
        uint8_t pad0c[12];
        SfPuHealth *health;
    } SfPuPlayer;
    typedef struct SfPuMove {
        uint8_t pad000[300];
        int32_t floor;
    } SfPuMove;
    typedef struct SfPuRuntime {
        uint8_t pad00[12];
        SfPuMove *move;
    } SfPuRuntime;
    typedef struct SfPuInfo {
        uint8_t pad00[52];
        SfPuRuntime *runtime;
        uint8_t pad38[20];
    } SfPuInfo;
    typedef struct SfPuFrame {
        int16_t m[3][3];
    } SfPuFrame;
    typedef struct SfPuDisplay {
        uint8_t pad00[6];
        uint16_t flags;
    } SfPuDisplay;
    extern int abs(int);
    extern void SfPuBreathA(int32_t player) __asm__("SfOvlEntry_8014AB64");
    extern void SfPuBreathB(int32_t player) __asm__("SfOvlEntry_8014AC70");
    extern void SfPuDamageUpdate(void) __asm__("DamagePacketUpdate");
    extern void SfPuFireLight(void) __asm__("ParticleUpdateFireLight");
    extern void SfPuFree(SfPuGroup *g, SfPuParticle *p, int32_t flag, int32_t index) __asm__("ParticleFree");
    extern void SfPuLightOff(SfPuLight *light) __asm__("EGSDisplayPointSourceOff");
    extern void SfPuExplode(int32_t id, void *pos, uint8_t kind) __asm__("DamageExplosion");
    extern void SfPuGrenade(SfPuGroup *g) __asm__("ParticleUpdateGrenadeLauncher");
    extern void SfPuTip(SfPuPlayer *player, SfPuVec *tip) __asm__("WeaponGetTip");
    extern void SfPuFramePos(void *frame, int32_t mode, SfPuVec *pos) __asm__("EGSFrameSetPosition");
    extern void SfPuGetDisplay(void *camera, void **out) __asm__("CameraGetDisplay");
    extern void SfPuSetupView(void *view) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void SfPuSong(int32_t a, int32_t b, int32_t c, int32_t d) __asm__("SysPlaySong");
    extern void SfPuPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern SfPuPlayer *SfPuObjPlayer __asm__("gObjPlayer");
    extern int32_t SfPuSniperMode __asm__("gSniperMode");
    extern int32_t SfPuWeapon __asm__("gCurrentWeapon");
    extern int32_t SfPuPlayerOffset __asm__("gPlayerOffset");
    extern int32_t SfPuExeTick __asm__("gExeTick");
    extern int16_t SfPuSysInfo __asm__("gSysInfo");
    extern SfPuInfo *SfPuObjects __asm__("gameObjectsInfo");
    extern SfPuDisplay *SfPuSniperCam __asm__("gSniperCam");
    extern void **SfPuCamera __asm__("gCamera");
    extern int32_t SfPuSongArg __asm__("SfWord_801166F4");
    extern int16_t SfPuCount __asm__("numActiveGroups");
    extern uint8_t *SfPuList __asm__("groupUpdateList");
    extern SfPuGroup *SfPuGroups __asm__("group");
    extern int16_t SfPuTaser __asm__("particleTaserState");
    extern int16_t SfPuFloor __asm__("SfParticleDefaultFloor");
    extern int16_t SfPuHeight __asm__("SfCameraHeightAbs");
    extern void *SfPuView __asm__("SfParticleViewMatrixRef");
    extern SfPuParticle SfPuPool[64] __asm__("SfParticlePool");
    extern SfPuLight SfPuLauncherLight __asm__("SfGrenadeLauncherLight");
    extern SfPuVec SfPuTaserTip __asm__("SfTaserTip");
    extern SfPuVec SfPuTaserStart __asm__("SfTaserTipStart");
    SfPuVec pos;
    SfPuVec base;
    extern int16_t particleBreathFlag;
    int32_t i;
    int32_t index;
    int32_t id;
    int32_t floor;
    SfPuGroup *g;
    void *camera;
    SfPuFrame *frame;

    SfPuSongArg = 0;
    if (particleBreathFlag && SfPuObjPlayer->health->health > 0 &&
        (!SfPuSniperMode || (SfPuWeapon != 12 && SfPuWeapon != 13 && SfPuWeapon != 18)) &&
        !((SfPuExeTick + SfPuPlayerOffset * 4) & 0x1F)) {
        if (SfPuSysInfo != 9) {
            SfPuBreathA(SfPuPlayerOffset);
        } else {
            SfPuBreathB(SfPuPlayerOffset);
        }
    }
    SfPuDamageUpdate();
    SfPuFireLight();
    if (SfPuCount > 0) {
        for (i = 0; SfPuList[i] != 0xFF; i++) {
            g = &SfPuGroups[SfPuList[i]];
            if (g->head >= 0) {
                if (g->delay == 0) {
                    if (g->pending != 0) {
                        if (g->updateType == 8) {
                            id = g->owner;
                            pos.vx = g->x;
                            pos.vy = g->y;
                            pos.vz = g->z;
                            SfPuFree(g, &SfPuPool[g->head], 0, g->head);
                            i--;
                            if (SfPuLauncherLight.on) {
                                SfPuLightOff(&SfPuLauncherLight);
                            }
                            SfPuExplode(id, &pos, 1);
                        }
                        g->pending = 0;
                    }
                } else if (g->updateType == 8) {
                    SfPuGrenade(g);
                }
            }
        }
        if (SfPuTaser) {
            if (!SfPuSniperMode) {
                SfPuTip(SfPuObjPlayer, &SfPuTaserTip);
            } else {
                SfPuTaserTip.vx = SfPuObjPlayer->anim->bones[11]->vx;
                SfPuTaserTip.vy = SfPuObjPlayer->anim->bones[11]->vy;
                SfPuTaserTip.vz = SfPuObjPlayer->anim->bones[11]->vz;
                SfPuTaserTip.vy = -SfPuTaserTip.vy;
                base.vx = SfPuObjPlayer->anim->bones[5]->vx;
                base.vy = SfPuObjPlayer->anim->bones[5]->vy;
                base.vz = SfPuObjPlayer->anim->bones[5]->vz;
                base.vy = -base.vy;
                SfPuTaserTip.vx += SfPuTaserTip.vx - base.vx;
                SfPuTaserTip.vz += SfPuTaserTip.vz - base.vz;
                SfPuTaserTip.vy -= 0x40;
            }
            SfPuFramePos(SfPuLauncherLight.frame, 0, &SfPuTaserStart);
        }
        floor = SfPuObjects[SfPuPlayerOffset].runtime->move->floor;
        if (floor > -0x7D00) {
            SfPuFloor = floor;
        }
        if (SfPuSniperCam->flags & 1) {
            camera = &SfPuSniperCam;
        } else {
            camera = SfPuCamera;
        }
        i = 0;
        SfPuGetDisplay(camera, &SfPuView);
        base.vx = (*(SfPuFrame **)*SfPuCamera)->m[0][2];
        base.vy = (*(SfPuFrame **)*SfPuCamera)->m[1][2];
        base.vz = (*(SfPuFrame **)*SfPuCamera)->m[2][2];
        base.vy = -base.vy;
        SfPuHeight = abs(base.vy);
        SfPuSetupView(SfPuView);
        for (; SfPuList[i] != 0xFF;) {
            index = SfPuList[i];
            g = &SfPuGroups[index];
            if (g->head >= 0) {
                if (g->delay) {
                    g->delay--;
                } else {
                    SF_SPAD_CALL1(ssUpdateAndDisplay, g);
                }
            }
            if (index == SfPuList[i]) {
                i++;
            }
        }
        if (SfPuSongArg) {
            SfPuSong(2, 0x17, 0, SfPuSongArg);
        }
    }
    SfPuPost(0x10, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#endif


/* SF1 unit: demo_map_matches part 228 of 270 */
/* Retail 0x8005653C: BASEEXT and PARK forward two words to this entry.
 * Only the low byte of the second word reaches the particle state byte. */
#ifdef SF_PS1_MATCHING
void sub_8005653C(int32_t value, int32_t byte)
{
    extern uint8_t SfByte_80116ACE;

    (void)value;
    SfByte_80116ACE = (uint8_t)byte;
}
#endif


