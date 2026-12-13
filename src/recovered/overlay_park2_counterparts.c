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

/* PARK2 0x80147004; prototype SIPHON.MAP name BOSSObjDispatch (prototype park2.c) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Boss (Gabe's flamethrower boss) message dispatcher: per-frame action, attack timer and flame, taunt XA lines and the player-hit counter; init (GOBJ, HMD cache, NPC block, CAS, display pools); damage; activate/deactivate with the linked object. 41-entry switch table 0x80146834 (cases 2..42) with the 4-byte alignment pad. FORCED (scratch_call_asm): the scratchpad-stack calls are asm (see the FORCED comment in the body). */
void BOSSObjDispatch(void *message)
{
    struct SfBoMsg { uint16 id; uint8 pad02[6]; sint32 to; };
    struct SfBoMatrix { sint16 m[3][3]; sint16 pad; sint32 t[3]; };
    struct SfBoNode { uint8 pad00[52]; void *frame; };
    struct SfBoAnim { uint8 pad00[9]; uint8 unk09; uint8 pad0A[2]; void *unk0C; uint8 pad10[8]; void *unk18; };
    struct SfBoNpc { uint8 pad00[16]; uint8 unk10[16]; uint32 flags; uint8 pad24[14]; sint16 unk32; };
    struct SfBoTarget { sint16 id; sint16 pad02; sint32 flags; };
    struct SfBoHealth { uint8 pad00[8]; sint16 health; };
    struct SfBoRt { uint8 pad00[2]; sint16 linkedId; uint8 pad04[4]; struct SfBoAnim *anim; uint8 pad0C[8]; struct SfBoTarget *target;
        struct SfBoHealth *healthInfo; struct SfBoNpc *npc; uint8 flags20; uint8 pad21[2]; uint8 flags23; };
    struct SfBoObject { uint8 pad00[48]; sint32 refId; struct SfBoRt *runtime; uint8 tail[20]; };
    struct SfBoLight { sint32 on; uint8 pad04[48]; };
    extern struct SfBoRt *sf_boss_rt_8014A3FC;
    extern sint32 sf_boss_xa_8014A400, sf_boss_taunt_8014A3F0, sf_boss_timer_8014A3F4, sf_boss_hits_8014A3F8, sf_boss_linked_8014A3E4;
    extern struct SfBoLight sf_boss_light_8014A648;
    extern uint8 sf_boss_xa_80148F24[], sf_boss_xa_80148ED8[], sf_boss_xa_80148F70[];
    extern sint32 sf_boss_xadelay_80148F6C, sf_boss_xanext_80148F68, sf_boss_xaend_80148F1C;
    extern uint32 sf_boss_xalen_80148F20;
    extern char sf_boss_file_80146824[];
    extern sint16 sf_boss_npcid_80116AAE;
    extern sint32 sf_boss_gExeTick, sf_boss_hitsnow_80116938;
    extern struct SfBoObject *sf_boss_gameObjectsInfo;
    extern sint32 gPlayerOffset;
    extern struct SfBoRt *sf_boss_player_80116B9C;
    extern uint8 sf_boss_anims_80127DC0[];
    extern void sf_boss_NPCDoAction(struct SfBoRt *rt);
    extern void sf_boss_func_80147A8C(void);
    extern uint8 sf_boss_Park2BossAttackTimer(void);
    extern void sf_boss_func_8014844C(void *pos);
    extern void sf_boss_XA(void *list, struct SfBoRt *rt);
    extern uint8 sf_boss_SysSoundIsXAPlaying(void);
    extern void sf_boss_SysStopXA(void);
    extern void sf_boss_EGSDisplayPointSourceOff(struct SfBoLight *light);
    extern void sf_boss_SysStopSong(sint32 a, sint32 b);
    extern void sf_boss_SysPlaySong(sint32 a, sint32 b, struct SfBoRt *c, sint32 d);
    extern void sf_boss_LevelCreateGOBJ(sint16 id, void *anims);
    extern void sf_boss_EGSDisplayHMDCache(struct SfBoAnim *anim, sint32 n);
    extern struct SfBoNpc *sf_boss_EGSMemMalloc(sint32 size);
    extern void sf_boss_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern void sf_boss_NPCGobjInit(struct SfBoRt *rt);
    extern void sf_boss_BossCASInit(struct SfBoRt *rt, sint32 a, sint32 b);
    extern void sf_boss_LevelGetGameObjectMatrix(sint16 id, struct SfBoMatrix *m);
    extern void sf_boss_Park2InitializeDisplayPools(void);
    extern void sf_boss_CASRequestAction(sint16 id, sint32 action);
    extern void sf_boss_NPCDoDamage(struct SfBoRt *rt);
    extern void sf_boss_NPCActivate(uint16 id);
    extern void sf_boss_NPCDeactivate(uint16 id);
/* FORCED: scratch_call_asm. The scratchpad-stack calls are written as asm holding the stack switch, the argument move and the jal
   (the assembler adds the delay-slot nop) plus the restore, with the caller-saved clobber list (macro shape of the UnfilteredSyphon
   reconstruction header include/scratch.h SCRATCH_CALL0/SCRATCH_CALL1, which is not prototype source). Retail evidence that the
   original call sat inside its asm: every scratch call leaves the jal delay slot as a nop although the argument move could fill it
   (0x8014707C-0x80147084, 0x801470B8-0x801470BC, 0x8014747C-0x80147484, 0x80147510-0x80147518, 0x801475DC-0x801475E4), and the
   argument is held in a callee-saved register across the switch (s0/s2: 0x8014704C, 0x80147464, 0x801474F0, 0x801475BC).
   Natural attempt: stack switch only as asm (SPAD_ENTER/SPAD_LEAVE) with plain C calls (cand p2_boss_c.c): gcc fills each delay slot
   with the move, keeps the argument in a caller-saved register, the frame is 56 bytes instead of 64 and the jump table differs
   (best natural 13/395 words). */
#define SCRATCH_CLOBBERS "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory"
#define SCRATCH_ENTER ".set noat\n\tlui $1, 0x1F80\n\tsw $29, 0($1)\n\tlui $29, 0x1F80\n\tori $29, $29, 0x3E0\n\t"
#define SCRATCH_LEAVE "lui $29, 0x1F80\n\tlw $29, 0($29)\n\t.set at"
#define SCRATCH_CALL0(fn) __asm__(SCRATCH_ENTER "jal " #fn "\n\t" SCRATCH_LEAVE : : : SCRATCH_CLOBBERS)
#define SCRATCH_CALL1(fn, arg) __asm__(SCRATCH_ENTER "move $4, %0\n\tjal " #fn "\n\t" SCRATCH_LEAVE : : "r"(arg) : SCRATCH_CLOBBERS)
#define msg ((struct SfBoMsg *)message)
    struct SfBoMatrix mat;
    struct SfBoRt *boss;
    struct SfBoRt *rt;
    struct SfBoTarget *target;
    struct SfBoLight *light;
    sint32 id;
    sint32 i;

    switch (msg->id) {
    case 10:
        boss = sf_boss_rt_8014A3FC;
        if (!(boss->flags23 & 2)) {
            SCRATCH_CALL1(sf_boss_NPCDoAction, boss);
        }
        boss->npc->flags &= ~0x10000;
        SCRATCH_CALL0(sf_boss_func_80147A8C);
        if (sf_boss_Park2BossAttackTimer() & 0xFF) {
            sf_boss_func_8014844C(sf_boss_rt_8014A3FC->npc->unk10);
            if (sf_boss_xa_8014A400 == 2) {
                sf_boss_XA(sf_boss_xa_80148F24, sf_boss_rt_8014A3FC);
            } else {
                if (sf_boss_SysSoundIsXAPlaying() & 0xFF) {
                    sf_boss_SysStopXA();
                }
                sf_boss_XA(sf_boss_xa_80148ED8, sf_boss_rt_8014A3FC);
                sf_boss_xanext_80148F68 = sf_boss_gExeTick + sf_boss_xadelay_80148F6C;
            }
            sf_boss_xa_8014A400 = 2;
            sf_boss_rt_8014A3FC->npc->flags |= 0x80000;
            break;
        }
        sf_boss_rt_8014A3FC->npc->flags &= ~0x80000;
        target = sf_boss_rt_8014A3FC->target;
        if (target->id == gPlayerOffset && sf_boss_player_80116B9C->healthInfo->health > 0) {
            if (!(target->flags & 2)) {
                if (++sf_boss_taunt_8014A3F0 > 100) {
                    sf_boss_taunt_8014A3F0 = 0;
                    sf_boss_XA(sf_boss_xa_80148F70, sf_boss_rt_8014A3FC);
                }
                sf_boss_xa_8014A400 = 0;
            } else {
                sf_boss_taunt_8014A3F0 = 0;
                sf_boss_XA(sf_boss_xa_80148F24, sf_boss_rt_8014A3FC);
                sf_boss_xa_8014A400 = 1;
                sf_boss_xaend_80148F1C = sf_boss_gExeTick + (sf_boss_xalen_80148F20 >> 1);
            }
        }
        light = &sf_boss_light_8014A648;
        if (light->on != 0) {
            sf_boss_EGSDisplayPointSourceOff(light);
            sf_boss_SysStopSong(0, 0x12);
            sf_boss_SysPlaySong(0, 0x13, sf_boss_rt_8014A3FC, 0);
        }
        break;
    case 2:
        sf_boss_LevelCreateGOBJ(msg->to, sf_boss_anims_80127DC0);
        sf_boss_rt_8014A3FC = sf_boss_gameObjectsInfo[msg->to].runtime;
        sf_boss_EGSDisplayHMDCache(sf_boss_rt_8014A3FC->anim, 151);
        if ((sf_boss_rt_8014A3FC->npc = sf_boss_EGSMemMalloc(0x58)) == 0) {
            sf_boss_EGSDebugAssert(1, 0, sf_boss_file_80146824, 671);
        }
        sf_boss_NPCGobjInit(sf_boss_rt_8014A3FC);
        sf_boss_BossCASInit(sf_boss_rt_8014A3FC, 2, 0);
        sf_boss_LevelGetGameObjectMatrix(sf_boss_rt_8014A3FC->linkedId, &mat);
        sf_boss_rt_8014A3FC->npc->unk32 = mat.t[1];
        sf_boss_rt_8014A3FC->flags20 |= 0x40;
        sf_boss_taunt_8014A3F0 = 0;
        sf_boss_timer_8014A3F4 = 180;
        sf_boss_hits_8014A3F8 = 0;
        sf_boss_Park2InitializeDisplayPools();
        sf_boss_rt_8014A3FC->healthInfo->health = 0x7FFF;
        sf_boss_linked_8014A3E4 = 0;
        sf_boss_CASRequestAction(sf_boss_rt_8014A3FC->linkedId, 5);
        sf_boss_xa_8014A400 = 0;
        sf_boss_npcid_80116AAE = sf_boss_rt_8014A3FC->linkedId;
        break;
    case 13:
    case 32:
        SCRATCH_CALL1(sf_boss_NPCDoDamage, sf_boss_rt_8014A3FC);
        break;
    case 6:
        SCRATCH_CALL1(sf_boss_NPCActivate, (uint16)sf_boss_rt_8014A3FC->linkedId);
        if (sf_boss_linked_8014A3E4 == 0) {
            id = msg->to;
            for (i = id - 1; i >= 0; i--) {
                rt = sf_boss_gameObjectsInfo[i].runtime;
                if (sf_boss_gameObjectsInfo[rt->linkedId].refId == id) {
                    rt->anim->unk0C = ((struct SfBoNode *)sf_boss_rt_8014A3FC->anim->unk18)->frame;
                    rt->anim->unk18 = 0;
                    rt->anim->unk09 = 0x11;
                    rt->anim->unk18 = sf_boss_rt_8014A3FC->anim;
                    break;
                }
            }
            sf_boss_linked_8014A3E4 = 1;
        }
        break;
    case 5:
        SCRATCH_CALL1(sf_boss_NPCDeactivate, (uint16)sf_boss_rt_8014A3FC->linkedId);
        break;
    case 41:
    case 42:
        return;
    }
    if (sf_boss_hitsnow_80116938 != sf_boss_hits_8014A3F8) {
        sf_boss_hits_8014A3F8 = sf_boss_hitsnow_80116938;
    }
#undef msg
#undef SCRATCH_CALL0
#undef SCRATCH_CALL1
#undef SCRATCH_ENTER
#undef SCRATCH_LEAVE
#undef SCRATCH_CLOBBERS
}

#else
typedef int sf_overlay_park2_counterparts_ps1_only;
#endif
