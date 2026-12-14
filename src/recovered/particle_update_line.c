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
