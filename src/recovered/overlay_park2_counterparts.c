/* PARK2.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_park2.h"

#ifdef SF_PS1_MATCHING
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
