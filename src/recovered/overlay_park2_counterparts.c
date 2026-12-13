/* PARK2.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_park2.h"

#ifdef SF_PS1_MATCHING
/* PARK2 0x80146958; class 66 carries a signed link to the recipient. */
void Park2TriggerLinkedBlast(void *object, int32_t attacker)
{
    typedef struct {
        int16_t fields[8];
    } Health;
    typedef struct {
        uint8_t reserved[2];
        int16_t id;
        uint8_t before_health[20];
        Health *health;
    } Object;
    typedef struct {
        uint8_t prefix[48];
        int32_t linked_id;
        Object *runtime;
        uint8_t tail[20];
    } Record;
    extern const Record *sf_park2_blast_objects_80115CCC;
    extern uint8_t sf_park2_blast_mission_failed_80116B24;
    extern uint32_t D_PARK2_80148DFC[17];
    extern void Park2SpawnObjectBlast(const void *object);
    extern void sf_park2_blast_freeze(void *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void SysStopXA(void);
    extern void SysSoundPlayRandTimeLimitedNoRepeatGobjXA(void *, void *);
    Object *linked;
    int16_t linked_id = sf_park2_blast_objects_80115CCC[((Object *)object)->id].linked_id;

    sf_park2_blast_freeze(object, 40);
    Park2SpawnObjectBlast(object);
    linked = sf_park2_blast_objects_80115CCC[linked_id].runtime;
    linked->health->fields[2] = attacker;
    linked->health->fields[5] = attacker;
    linked->health->fields[6] = 0;
    linked->health->fields[7] = 89;
    CASRequestAction(linked_id, 14);
    if (!sf_park2_blast_mission_failed_80116B24)
        SysStopXA();
    SysSoundPlayRandTimeLimitedNoRepeatGobjXA(D_PARK2_80148DFC, linked);
}

/* PARK2 0x80147630; indexed texture loop from MrSapps/UnfilteredSyphon 76bbd940. */
void Park2InitializeDisplayPools(void)
{
    typedef struct {
        uint32_t first;
        uint8_t packet[44];
    } QuadSlot;
    typedef struct {
        uint32_t flags;
        void *frame;
        uint32_t rest[9];
    } PointSource;
    typedef struct {
        uint8_t bytes[44];
    } Texture;
    typedef struct {
        void *frame;
        uint32_t rest[2];
    } FrameSlot;
    extern void sf_park2_BuildPoly4FT(QuadSlot *, uint32_t, uint32_t, uint32_t,
                                     uint32_t, uint32_t, Texture *, int32_t);
    extern int32_t sf_park2_FrameCreate(void **);
    extern void sf_park2_PointSourceInit(PointSource *);
    extern void sf_park2_PointSourceFrame(PointSource *, void *);
    extern QuadSlot sf_park2_quads_8014AB20[72];
    extern Texture *sf_park2_textures_8010C260;
    extern FrameSlot sf_park2_frames_8014BD48[72];
    extern uint32_t sf_park2_group_flags_8014B8A0[5];
    extern PointSource sf_park2_groups_8014A598[5];
    extern void *sf_park2_point_frames_8014A678[9];
    extern PointSource sf_park2_points_8014A40C[9];
    struct Animation { uint32_t reserved[3]; void *frame; };
    struct Boss { uint32_t reserved[2]; struct Animation *animation; };
    extern struct Boss *sf_park2_scene_8014A3FC;
    int32_t i;
    QuadSlot *quad = sf_park2_quads_8014AB20;

    for (i = 0; i < 72; ++i, ++quad) {
        sf_park2_BuildPoly4FT(quad, 0, 0, 0, 0, 0, &sf_park2_textures_8010C260[2 + (i & 3)], 1);
        quad->first = 0;
    }

    for (i = 0; i < 72; ++i) {
        sf_park2_FrameCreate(&sf_park2_frames_8014BD48[i].frame);
        if ((i & 15) == 3) {
            int32_t group = i >> 4;
            PointSource *source = &sf_park2_groups_8014A598[group];
            sf_park2_group_flags_8014B8A0[group] = 0;
            sf_park2_PointSourceInit(source);
            sf_park2_PointSourceFrame(source, sf_park2_frames_8014BD48[i].frame);
        }
    }

    for (i = 0; i < 9; ++i) {
        sf_park2_FrameCreate(&sf_park2_point_frames_8014A678[i]);
        sf_park2_points_8014A40C[i].frame = sf_park2_point_frames_8014A678[i];
        sf_park2_PointSourceInit(&sf_park2_points_8014A40C[i]);
    }
    sf_park2_PointSourceInit(&sf_park2_groups_8014A598[4]);
    sf_park2_groups_8014A598[4].frame = sf_park2_scene_8014A3FC->animation->frame;
}

/* PARK2 0x801477E0; pool indexing adapted from MrSapps/UnfilteredSyphon 76bbd940. */
void Park2RetireFireSegment(int32_t segment, SfVector3 *position, SfDisplayView *view)
{
    struct Point { int32_t x, y, z; };
    struct Light { uint32_t handle; SfFrame *frame; uint8_t opaque08[36]; };
    struct Runtime { uint8_t flags; uint8_t opaque01[3]; int32_t active, word08; };
    struct Record {
        uint8_t opaque00[24];
        struct Point pos;
        uint8_t opaque24[16];
        struct Runtime *runtime;
        uint8_t opaque38[20];
    };
    struct Poly { uint32_t words[12]; };
    extern int32_t sf_park2_fire_keys[9];
    extern struct Light sf_park2_fire_lights[9], sf_park2_fade_lights[5];
    extern struct Poly sf_park2_fire_polys[72];
    extern uint8_t sf_park2_fire_effect_slot;
    extern uint16_t sf_park2_fire_tick;
    extern int16_t sf_park2_fire_effect_first;
    extern struct Record *sf_park2_fire_objects;
    extern int32_t ParticleFireFade(int16_t);
    extern void *ParticleFireShow(int16_t, void *, int32_t, int32_t);
    extern uint32_t EGSDisplayPointSourceOn(uint32_t);
    extern uint32_t EGSDisplayPointSourceOff(uint32_t);
    extern void sub_8002AFB4(int);
    extern void sub_8002AF78(int);
    int32_t fire;

    if ((segment & 7) == 0) {
        int32_t *key;
        int32_t *handles = sf_park2_fire_keys;
        fire = segment >> 3;
        key = handles + fire;
        if (*key)
            ParticleFireFade((int16_t)*key);
        {
            int32_t id = 0x7fff0000 | sf_park2_fire_tick;
            *key = id;
            if (ParticleFireShow((int16_t)id, position, 2048, 0)) {
                struct Light *light;
                struct Runtime *runtime;
                int32_t effect;
                if (!sf_park2_fire_lights[fire].frame->node) {
                    sf_park2_fire_lights[fire].frame->x_14 = position->word[0];
                    sf_park2_fire_lights[fire].frame->y_18 = -position->word[1];
                    sf_park2_fire_lights[fire].frame->z_1c = position->word[2];
                } else {
                    EGSFrameSetPosition(sf_park2_fire_lights[fire].frame, 0, position);
                }
                {
                    struct Light *lights = sf_park2_fire_lights;
                    light = lights + fire;
                }
                if (!light->handle)
                    EGSDisplayPointSourceOn((uint32_t)(uintptr_t)light);
                if (++sf_park2_fire_effect_slot >= 3)
                    sf_park2_fire_effect_slot = 0;
                effect = sf_park2_fire_effect_slot + sf_park2_fire_effect_first;
                runtime = sf_park2_fire_objects[effect].runtime;
                if (runtime->active)
                    sub_8002AFB4((int)(uintptr_t)runtime);
                runtime->word08 = 0;
                sf_park2_fire_objects[effect].pos.x = position->word[0];
                sf_park2_fire_objects[effect].pos.y = position->word[1] + 96u;
                sf_park2_fire_objects[effect].pos.z = position->word[2];
                runtime->active = 1;
                runtime->flags |= 0x40;
                sub_8002AF78((int)(uintptr_t)runtime);
            } else {
                *key = 0;
            }
        }
    }
    fire = segment >> 4;
    if ((segment & 15) == 3) {
        struct Light *lights = sf_park2_fade_lights;
        struct Light *light = lights + fire;
        if (light->handle)
            EGSDisplayPointSourceOff((uint32_t)(uintptr_t)light);
    }
    EGSDisplayDeletePoly(view, sf_park2_fire_polys[segment].words);
}

/* PARK2 0x801468D8; authored name. The model's Y coordinate has the opposite sign. */
void Park2SpawnObjectBlast(const void *object)
{
    typedef struct {
        uint8 opaque00[20];
        sint32 x, y, z;
    } Model;
    typedef struct {
        uint8 opaque00[12];
        const Model *model_0c;
    } Reference;
    typedef struct {
        uint8 opaque00[8];
        const Reference *reference_08;
    } Object;
    extern uint32 D_PARK2_80148DA8[4];
    extern uint8 *sf_park2_particle_explosion(sint32, sint32 *, sint32, sint32, sint32);
    const Object *source = object;
    sint32 point[4];

    point[0] = source->reference_08->model_0c->x;
    point[1] = source->reference_08->model_0c->y;
    point[2] = source->reference_08->model_0c->z;
    point[1] = 0u - (uint32)point[1];
    sf_park2_particle_explosion(-1, point, (sint32)(uintptr_t)D_PARK2_80148DA8, 1433, 1);
}

/* PARK2 0x80146A5C; authored name. */
void Park2PlayEncounterLine(void *object)
{
    extern uint32 D_PARK2_80148E40[19];
    extern void SysSoundPlayRandTimeLimitedNoRepeatGobjXA(void *, void *);

    SysSoundPlayRandTimeLimitedNoRepeatGobjXA(D_PARK2_80148E40, object);
}

/* PARK2 0x80146CA8; prototype SIPHON.MAP name iPark2Init (level init; retail also clears 0x8014A408). */
void iPark2Init(void)
{
    struct SfP2Objectives { uint8 opaque00[8]; sint32 count_08; uint8 opaque0c[24]; sint32 done_24; };
    struct SfP2Model { uint8 opaque00[40]; sint32 flags_28; };
    struct SfP2Anim { uint8 opaque00[16]; struct SfP2Model *model_10; };
    struct SfP2Runtime { uint8 opaque00[8]; struct SfP2Anim *anim_08; };
    struct SfP2Object { uint8 opaque00[52]; struct SfP2Runtime *gobj_34; uint8 opaque38[20]; };
    extern sint32 sf_park2_gLevelGameObjCount_80116A5C;
    extern struct SfP2Objectives *sf_park2_gObjectives_8011699C;
    extern sint16 sf_park2_gDefaultLevelDmgFX_80116A20;
    extern uint8 sf_park2_objectives_80148D80[];
    extern uint8 sf_park2_byte_8014A408;
    extern void sf_park2_SaveObjectivesNTimersReinit(void *objectives, sint32 mode);
    extern void sf_park2_LevelObjectiveAdd(sint32 objective, sint32 arg);
    extern void sf_park2_DamageSetDamagedCallback(void *callback);
    extern void sf_park2_DamageSetDestroyedCallback(void *callback);
    extern void sf_park2_WeaponSetWeaponFiredCallback(void *callback);
    struct SfP2Model *model;
    sint32 count;
    sint32 i;
    sint32 j;

    sf_park2_byte_8014A404 = 0;
    sf_park2_SaveObjectivesNTimersReinit(sf_park2_objectives_80148D80, 0);
    sf_park2_LevelObjectiveAdd(0, -1);
    if (sf_park2_gObjectives_8011699C != 0) {
        count = sf_park2_gObjectives_8011699C->count_08;
        for (i = 0; i < count; i++) {
            if (sf_park2_gObjectives_8011699C != 0) {
                sf_park2_gObjectives_8011699C->done_24 |= 1 << i;
            }
        }
    }
    sf_park2_DamageSetDamagedCallback(Park2BombDamaged);
    sf_park2_DamageSetDestroyedCallback(Park2ObjectTrigger);
    sf_park2_WeaponSetWeaponFiredCallback(Park2MessageOnCode);
    for (j = 0; j < sf_park2_gLevelGameObjCount_80116A5C; j++) {
        if ((j != 666 ? gameObjectsModelInfo[gameObjectsInfo[j].definition_00].class_00 : 666) == 0x42) {
            model = ((struct SfP2Object *)gameObjectsInfo)[j].gobj_34->anim_08->model_10;
            model->flags_28 |= 0x10000;
            break;
        }
    }
    sf_park2_gDefaultLevelDmgFX_80116A20 = 11;
    sf_park2_byte_8014A408 = 0;
}

#else
typedef int sf_overlay_park2_counterparts_ps1_only;
#endif
