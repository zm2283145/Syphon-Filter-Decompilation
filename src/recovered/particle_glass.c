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
