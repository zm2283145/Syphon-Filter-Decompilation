/* SF1 unit: overlay_chopper */
/* Authored CHOPPER overlay grouping; original translation units/types unknown. */
#include "sf/overlay_chopper.h"

/* Called before their definitions (the header declares them only outside prototype builds). */
void ChopperTimerTick(void);
void ChopperResumeState(void);

/* Authored name; no prototype MAP counterpart. */
sint32 ChopperGetWord(void)
{
    return sf_chopper_word_8014AF78;
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStopChannel13(void)
{
    if (sf_chopper_channel_state == 0x13) {
        sf_chopper_channel_state = -1;
        sub_8006BE10(0, 0x13);
    }
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStartGenerator13(void)
{
    if (sf_chopper_channel_state != 0x13) {
        sf_chopper_channel_state = 0x13;
        sub_8006BC98(0, 0x13, 0, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStopChannels(void)
{
    sub_8006BE10(0, 0x12);
    ChopperStopChannel13();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStopAll(void)
{
    ChopperStopChannels();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperPostMessage(void)
{
    sint32 id = *(sint16 *)(sf_chopper_object + 2);
    SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperSetObjectFlags(void)
{
    sf_chopper_object[0x23] |= 2;
    sf_chopper_object[0x23] &= ~1;
    sub_80073DF8(sf_chopper_object);
}

/* Authored name; no prototype MAP counterpart. */
uint8 ChopperCheckGenerator(sint32 index)
{
    uint32 generator = *(uint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
    sint32 r;
    NPCEnableGenerator(generator);
    r = NPCCheckGenerators();
    NPCDisableGenerator(generator);
    return (uint8)r;
}

/* Authored name; no prototype MAP counterpart. */
sint32 ChopperDamageObject(sint16 index)
{
    sint32 hp = *(sint16 *)(*(uint8 **)(*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34) + 0x18) + 8);
    if (hp > 0)
        sub_80069CB0(-1, sf_chopper_half_80116AB0, index, hp, 0xF);
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStartTimer(void)
{
    uint16 message;
    SysExeTickQueueTimer((void *)ChopperTimerTick, 0, 0);
    sf_chopper_byte_8014AFDA = 0;
    if (sf_chopper_status_text != sf_chopper_text_8014AF5C) {
        sf_chopper_status_text = sf_chopper_text_8014AF5C;
        message = (uint16)TextStatusMessage(sf_chopper_word_801162E4, 0);
        if (message != 0xFFFF)
            sub_800861AC(message, 1);
    }
    ChopperResumeState();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperSpawnEffect(void)
{
    uint32 n;
    if (sf_chopper_byte_8014AFCD && (sf_chopper_flags_80116A88 & 4) && (n = *(uint32 *)(sf_chopper_object + 4)) != 0) {
        if (n < 3)
            sub_8004FB1C(-1, sf_chopper_data_8014BC00, sf_chopper_data_8010B780, 0x1000, 1);
        else
            sub_8004F6DC(-1, sf_chopper_data_8014BC00, sf_chopper_data_8010B780, 0x1000, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void ChopperTimerTick(void)
{
    uint16 message;
    if ((uint8)SysSoundIsXAPlaying()) {
        SysExeTickQueueTimer((void *)ChopperTimerTick, 0x14, 0);
        return;
    }
    SysExeTickQueueTimer((void *)ChopperStartTimer, 0, 0);
    sf_chopper_byte_8014AFDA = 0;
    if (sf_chopper_status_text != sf_chopper_text_8014AF5C) {
        sf_chopper_status_text = sf_chopper_text_8014AF5C;
        message = (uint16)TextStatusMessage(sf_chopper_word_801162E4, 0);
        if (message != 0xFFFF)
            sub_800861AC(message, 1);
    }
    ChopperResumeState();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperResumeState(void)
{
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 1)) {
        ChopperRoutine_80146BBC();
        sub_8006BC98(0, 0x12, 0, 0);
    } else {
        EGSDisplayFlashlightOff(sf_chopper_light_8014BA84);
    }
    sf_chopper_object[0x23] &= ~2;
    sf_chopper_object[0x23] |= 1;
    sub_80073CD8(sf_chopper_object, 1, 0, 0);
    SysExeTickQueueTimer((void *)ChopperPostMessage, 1, 0);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperDestroyObjective(sint16 id)
{
    uint8 *flags;
    if (id == 0x29A)
        return;
    if (SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(id)->definition_00)->class_00 != 4)
        return;
    flags = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(id) + 0x34);
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 1))
        return;
    *flags |= 0x20;
    sub_8006C620(0x25, 0, 1);
    SysExeTickQueueTimer((void *)ChopperStartTimer, 0x1CC, 0);
    SysExeTickQueueTimer((void *)ChopperTimerTick, 0x14, 0);
    sf_chopper_byte_8014AFDA = 1;
    if (gObjectives) {
        if (!(*(sint32 *)(gObjectives + 0x18) & 1))
            LevelObjectiveAdd(0, -1);
        *(sint32 *)(gObjectives + 0x10) |= 1;
    }
    LevelObjectiveAdd(1, -1);
    LevelObjectiveComplete(0);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperAimAtPoint(SfChopperVec12 *point)
{
    sub_80048108(sf_chopper_object, point, 0);
    sf_chopper_aim.x = point->x - sf_chopper_origin.x;
    sf_chopper_aim.y = point->y - sf_chopper_origin.y;
    sf_chopper_aim.z = point->z - sf_chopper_origin.z;
    sub_800C720C(&sf_chopper_aim, &sf_chopper_aim);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperFireGun(void)
{
    uint8 *model;
    void *sprite;
    if (sf_chopper_byte_8014AFDB && (uint8)GameSysIsTime(sf_chopper_timer_8014B9FC[0], (sf_chopper_word_8010C658 >> 26) & 0x1F)) {
        sf_chopper_timer_8014B9FC[0] = sf_chopper_flags_80116A88;
        sub_800CCC08(*(sint32 *)(sf_chopper_object + 8), 3);
        model = *(uint8 **)(sf_chopper_object + 0x14);
        if (*(sint16 *)(model + 0x5A) >= 0) {
            sub_80069CB0(*(sint16 *)(sf_chopper_object + 2), *(sint16 *)(sf_chopper_object + 2),
                         *(sint16 *)(*(uint8 **)(sf_chopper_object + 0x14) + 0x5A), sf_chopper_half_8014AFDC,
                         (sint16)sub_80046A3C(0x16));
        } else {
            sint32 id = *(sint16 *)(sf_chopper_object + 2);
            uint8 *from = model + 0x64;
            uint8 *to = model + 0x84;
            sint32 kind = 9;
            sprite = (void *)BulletTextureGet(kind);
            if (sprite)
                EGSDisplayRegisterDamage(from, to, &sf_chopper_aim, sprite, 0);
            DamageTerrain(id, from, to, &sf_chopper_aim, kind);
        }
        sub_8006BC98(1, 9, 0, 0);
    }
}

/* SF1 unit: overlay_chopper_counterparts */
/* CHOPPER.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_chopper.h"

#ifdef SF_PS1_MATCHING
/* CHOPPER 0x80146BBC; authored name; prototype func_8014162C (flashlight on, chopper placed at its start point and aimed at the player). */
void ChopperStartApproach(void)
{
    struct SfChMove { SfChopperVec16 pos_00; };
    struct SfChPlayer { uint8 opaque00[12]; struct SfChMove *move_0c; };
    struct SfChXform { uint8 opaque00[64]; SfChopperVec16 pos_40; };
    struct SfChAnim { uint8 opaque00[8]; uint8 flags_08; };
    struct SfChObject { uint8 opaque00[8]; struct SfChAnim *anim_08; struct SfChXform *xform_0c; };
    extern SfChopperVec16 sf_chopper_start_8014BAC4;
    extern SfChopperVec16 sf_chopper_target_8014BAD4;
    extern uint8 sf_chopper_byte_8014AFD3;
    extern sint32 sf_chopper_mode_8014BBF4;
    extern struct SfChPlayer *sf_chopper_gObjPlayer_80116B9C;
    extern void sf_chopper_EGSDisplayFlashlightOn(uint8 *light);
    SfChopperVec12 pos;

    sf_chopper_EGSDisplayFlashlightOn(sf_chopper_light_8014BA84);
    ((struct SfChObject *)sf_chopper_object)->anim_08->flags_08 &= ~8;
    sf_chopper_origin = sf_chopper_start_8014BAC4;
    sf_chopper_byte_8014AFCD = 1;
    ((struct SfChObject *)sf_chopper_object)->xform_0c->pos_40 = sf_chopper_origin;
    sf_chopper_target_8014BAD4 = sf_chopper_gObjPlayer_80116B9C->move_0c->pos_00;
    pos.x = sf_chopper_target_8014BAD4.x;
    pos.y = sf_chopper_origin.y;
    pos.z = sf_chopper_target_8014BAD4.z;
    ChopperAimAtPoint(&pos);
    sf_chopper_mode_8014BBF4 = 2;
    sf_chopper_byte_8014AFD3 = 1;
}

/* CHOPPER 0x80146FEC; authored name; prototype func_8014196C (chopper object init; calls the co-resident INIT entry LevelCreateGOBJ). */
void ChopperObjectInit(sint32 id)
{
    struct SfChVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfChParams { sint32 p0; sint32 p1; sint32 p2; sint32 p3; sint32 p4; };
    struct SfChModel { uint8 opaque00[40]; sint32 flags_28; };
    struct SfChAnim { uint8 opaque00[10]; uint8 flags_0a; uint8 opaque0b[5]; struct SfChModel *model_10; uint8 opaque14[4]; struct SfChParams *params_18; };
    struct SfChTarget { uint8 opaque00[2]; sint16 unk_02; };
    struct SfChObject { uint8 opaque00; uint8 flags_01; sint16 id_02; uint8 opaque04[4]; struct SfChAnim *anim_08; uint8 opaque0c[4];
                        sint32 unk_10; struct SfChTarget *target_14; uint8 opaque18[4]; void *npc_1c; uint8 opaque20; uint8 unk_21; uint8 unk_22; };
    struct SfChNpc { uint8 opaque00[36]; sint32 tick_24; uint8 opaque28[16]; sint16 rate_38; uint8 opaque3a[6]; };
    struct SfChWeapon { uint8 opaque00[9]; uint8 clip_09; uint8 opaque0a[2]; uint32 flags_0c; uint8 opaque10[16]; };
    struct SfChRuntimeObject { uint8 opaque00[52]; struct SfChObject *gobj_34; uint8 opaque38[20]; };
    extern sint32 sf_chopper_path_start_8014BBB0;
    extern sint32 sf_chopper_radar_8014BBE0;
    extern struct SfChVec sf_chopper_dir_8014BAE4;
    extern sint32 sf_chopper_param_8014AFB8;
    extern sint32 sf_chopper_param_8014AFBC;
    extern sint32 sf_chopper_param_8014AFC0;
    extern sint32 sf_chopper_param_8014AFC4;
    extern sint32 sf_chopper_param_8014AFC8;
    extern struct SfChVec sf_chopper_vel_8014BB44;
    extern struct SfChVec sf_chopper_acc_8014BB74;
    extern struct SfChNpc sf_chopper_npc_8014B9D8;
    extern struct SfChWeapon gWeaponInfo[];
    extern sint32 sf_chopper_gSystemTick_801169A4;
    extern void sf_chopper_LevelCreateGOBJ(sint16 id, sint32 mode);
    extern void sf_chopper_LevelGetPathInfo(sint16 id, sint32 *start, sint32 *path);
    extern sint32 sf_chopper_NPCAddGobjToRadar(sint16 id);
    extern void sf_chopper_TargetInitGobj(uint8 *object, struct SfChTarget *target, sint32 a, sint32 b);
    extern void sf_chopper_MovementGobjInit(uint8 *object, sint32 mode, SfChopperVec16 *pos, struct SfChVec *dir, sint32 flags);
    extern void sf_chopper_MovementAddGobj(uint8 *object);
    extern void sf_chopper_EGSAnimSetBox(struct SfChAnim *anim, sint32 index, struct SfChVec *box);
    struct SfChVec box[2];
    sint32 pathInfo = 0;

    sf_chopper_object = (uint8 *)((struct SfChRuntimeObject *)gameObjectsInfo)[id].gobj_34;
    ((struct SfChObject *)sf_chopper_object)->unk_22 = 8;
    sf_chopper_LevelCreateGOBJ(((struct SfChObject *)sf_chopper_object)->id_02, 0);
    ((struct SfChObject *)sf_chopper_object)->unk_10 = 0;
    sf_chopper_object = (uint8 *)((struct SfChRuntimeObject *)gameObjectsInfo)[id].gobj_34;
    ((struct SfChObject *)sf_chopper_object)->flags_01 &= 0x80;
    ((struct SfChObject *)sf_chopper_object)->flags_01 |= 0;
    ((struct SfChObject *)sf_chopper_object)->anim_08->flags_0a |= 0x20;
    ((struct SfChObject *)sf_chopper_object)->anim_08->model_10->flags_28 |= 0x8000;
    ((struct SfChObject *)sf_chopper_object)->unk_21 = 0xFF;
    ((struct SfChObject *)sf_chopper_object)->anim_08->flags_0a |= 0x40;
    pathInfo = 0;
    sf_chopper_LevelGetPathInfo(((struct SfChObject *)sf_chopper_object)->id_02, &sf_chopper_path_start_8014BBB0, &pathInfo);
    sf_chopper_radar_8014BBE0 = sf_chopper_NPCAddGobjToRadar(((struct SfChObject *)sf_chopper_object)->id_02);
    sf_chopper_TargetInitGobj(sf_chopper_object, ((struct SfChObject *)sf_chopper_object)->target_14, 3, 2);
    ((struct SfChObject *)sf_chopper_object)->target_14->unk_02 = 1;
    sf_chopper_MovementGobjInit(sf_chopper_object, 0, &sf_chopper_origin, &sf_chopper_dir_8014BAE4, 0);
    sf_chopper_MovementAddGobj(sf_chopper_object);
    sf_chopper_param_8014AFB8 = ((struct SfChObject *)sf_chopper_object)->anim_08->params_18->p0;
    sf_chopper_param_8014AFC4 = ((struct SfChObject *)sf_chopper_object)->anim_08->params_18->p1;
    sf_chopper_param_8014AFC8 = ((struct SfChObject *)sf_chopper_object)->anim_08->params_18->p2;
    sf_chopper_param_8014AFBC = ((struct SfChObject *)sf_chopper_object)->anim_08->params_18->p3;
    sf_chopper_param_8014AFC0 = ((struct SfChObject *)sf_chopper_object)->anim_08->params_18->p4;
    sf_chopper_acc_8014BB74.vy = 0x1E9;
    sf_chopper_vel_8014BB44.vx = 0;
    sf_chopper_vel_8014BB44.vy = 0;
    sf_chopper_vel_8014BB44.vz = 0;
    sf_chopper_acc_8014BB74.vx = 0;
    sf_chopper_acc_8014BB74.vz = 0;
    ((struct SfChObject *)sf_chopper_object)->npc_1c = &sf_chopper_npc_8014B9D8;
    sf_chopper_npc_8014B9D8.tick_24 = sf_chopper_gSystemTick_801169A4;
    sf_chopper_npc_8014B9D8.rate_38 = gWeaponInfo[22].clip_09 * ((gWeaponInfo[22].flags_0c & 7) + 1);
    box[0].vx = -0xE0;
    box[0].vy = -0x1A0;
    box[0].vz = -0x6E0;
    box[1].vx = 0xE0;
    box[1].vy = 0x60;
    box[1].vz = 0x300;
    sf_chopper_EGSAnimSetBox(((struct SfChObject *)sf_chopper_object)->anim_08, 0, box);
}

/* CHOPPER 0x80149F20; authored name; prototype func_801447EC (pick the next attack mode; retail starts generator 13 first). */
void ChopperPickAttack(void)
{
    struct SfChObject { uint8 opaque00[4]; uint32 state_04; };
    extern sint32 sf_chopper_started_8014BBDC;
    extern sint32 sf_chopper_mode_8014BBF4;
    extern sint32 sf_chopper_timer_8014BBEC;
    extern uint8 sf_chopper_byte_8014AFCF;
    extern uint8 sf_chopper_byte_8014AFD0;
    extern uint8 sf_chopper_byte_8014AFD1;
    extern uint8 sf_chopper_byte_8014AFD3;
    extern uint8 sf_chopper_byte_8014AFD4;
    extern uint8 sf_chopper_byte_8014AFD5;
    extern uint8 sf_chopper_byte_8014AFD6;
    extern uint8 sf_chopper_byte_8014AFD7;
    extern uint8 sf_chopper_byte_8014AFD8;
    extern void ChopperStartGenerator13(void);
    extern sint32 sf_chopper_rand(void);
    sint32 mask;
    uint8 flag;

    if (sf_chopper_started_8014BBDC == 0) {
        sf_chopper_started_8014BBDC = 1;
    }
    if (((struct SfChObject *)sf_chopper_object)->state_04 != 0) {
        ChopperStartGenerator13();
        if (((struct SfChObject *)sf_chopper_object)->state_04 < 3) {
            mask = 1;
            flag = sf_chopper_byte_8014AFD0 && sf_chopper_byte_8014AFD1;
        } else {
            mask = 3;
            flag = sf_chopper_byte_8014AFCF;
        }
        if (!flag || (sf_chopper_rand() & mask) == mask) {
            if (((struct SfChObject *)sf_chopper_object)->state_04 < 3) {
                sf_chopper_mode_8014BBF4 = 1;
                sf_chopper_byte_8014AFD0 = 1;
            } else {
                sf_chopper_mode_8014BBF4 = 2;
                sf_chopper_byte_8014AFCF = 1;
            }
            goto end;
        }
    }
    sf_chopper_mode_8014BBF4 = 0;
end:
    if (sf_chopper_byte_8014AFD6) {
        sf_chopper_byte_8014AFD6 = 0;
    }
    sf_chopper_byte_8014AFD3 = 0;
    sf_chopper_byte_8014AFD4 = 0;
    sf_chopper_byte_8014AFD5 = 0;
    sf_chopper_byte_8014AFD6 = 0;
    sf_chopper_byte_8014AFD7 = 0;
    sf_chopper_byte_8014AFD8 = 0;
    sf_chopper_timer_8014BBEC = 0;
}

/* CHOPPER 0x801472E4; authored name; prototype func_80141C64 (chopper placed, armour and altitude bands set up, searchlight started). */
void ChopperBeginAttackRun(void)
{
    struct SfChHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfChXform { uint8 opaque00[20]; SfChopperVec12 pos_14; uint8 opaque20[32]; SfChopperVec16 pos_40; uint8 opaque50[112];
                       sint16 rot_c0[2]; sint32 yaw_c4; sint32 roll_c8; uint8 opaquecc[180]; sint32 radius_180; };
    struct SfChAnim { uint8 opaque00[8]; uint8 flags_08; uint8 opaque09[3]; struct SfChXform *xform_0c; };
    struct SfChObject { uint8 opaque00[2]; sint16 id_02; sint32 state_04; struct SfChAnim *anim_08; struct SfChXform *xform_0c;
                        uint8 opaque10[8]; struct SfChHealth *health_18; };
    struct SfChInfo { uint8 opaque00[4]; sint16 m_04[3][3]; uint8 opaque16[2]; sint32 t_18[3]; uint8 kind_24; uint8 opaque25[39]; };
    struct SfChObjectives { uint8 opaque00[16]; uint32 completed_10; };
    extern struct SfChObject *sfChObj __asm__("sf_chopper_object");
    extern struct SfChObject *sf_chopper_gObjPlayer_80116B9C;
    extern struct SfChInfo *sfChInfo __asm__("gameObjectsInfo");
    extern struct SfChObjectives *sfChObjectives __asm__("gObjectives");
    extern sint32 sf_chopper_light_range_8014BA9C;
    extern SfChopperVec16 sf_chopper_target_8014BAD4;
    extern SfChopperVec16 sf_chopper_dir_8014BAE4;
    extern SfChopperVec16 sf_chopper_ground_8014BAF4;
    extern SfChopperVec16 sf_chopper_gun_base_8014BB04;
    extern SfChopperVec16 sf_chopper_gun_end_8014BB14;
    extern SfChopperVec16 sf_chopper_gun_dir_8014BB24;
    extern sint32 sf_chopper_alt_8014BB90, sf_chopper_alt_8014BB94, sf_chopper_alt_8014BB98, sf_chopper_alt_8014BB9C;
    extern sint32 sf_chopper_alt_8014BBA0, sf_chopper_alt_8014BBA4, sf_chopper_alt_8014BBA8, sf_chopper_range_8014BBAC;
    extern sint32 sf_chopper_path_start_8014BBB0, sf_chopper_radius_8014BBB4, sf_chopper_radius_8014BBB8, sf_chopper_radius_8014BBBC;
    extern sint32 sf_chopper_armor_8014BBC8;
    extern sint32 sf_chopper_armor_steps_8014BBCC[4];
    extern sint32 sf_chopper_mode_8014BBF4;
    extern uint8 sf_chopper_placed_8014BBFC;
    extern sint32 sf_chopper_param_8014AFBC;
    extern void sf_chopper_SysExeTickQueueTimer(void *callback, sint32 delay, sint32 arg);
    extern void sf_chopper_InterfaceSetRadarWorldRadius(sint32 radius);
    extern void sf_chopper_WeaponReplace(struct SfChObject *object);
    extern sint32 sf_chopper_EGSMathFIXMul(sint32 a, sint32 b);
    extern void sf_chopper_EGSFrameUpdateHierarchy(void *hierarchy);
    extern void sf_chopper_EGSDisplayFlashlightInit(uint8 *light);
    extern void sf_chopper_EGSDisplayFlashlightFrame(uint8 *light, sint32 a, sint32 b);
    extern void sf_chopper_EGSDisplayFlashlightParams(uint8 *light, sint32 a, sint32 b, sint32 c);
    extern void sf_chopper_GetDistancePointToPoint(SfChopperVec16 *a, SfChopperVec16 *b, sint32 *dist);
    extern void sf_chopper_VectorGetAngleFromXZPlane(SfChopperVec16 *dir, sint16 *rot);
    extern sint32 sf_chopper_ratan2(sint32 y, sint32 x);
    struct SfChHealth *health;
    SfChopperVec16 ofs;
    SfChopperVec16 pos;
    sint32 dist;
    sint32 i;
    sint32 r;

    sf_chopper_target_8014BAD4.x = sf_chopper_gObjPlayer_80116B9C->anim_08->xform_0c->pos_14.x;
    sf_chopper_target_8014BAD4.y = sf_chopper_gObjPlayer_80116B9C->anim_08->xform_0c->pos_14.y;
    sf_chopper_target_8014BAD4.z = sf_chopper_gObjPlayer_80116B9C->anim_08->xform_0c->pos_14.z;
    sf_chopper_target_8014BAD4.y = -sf_chopper_target_8014BAD4.y;
    {
        struct SfChInfo *info = (struct SfChInfo *)(sfChObj->id_02 * sizeof(struct SfChInfo) + (uint32)sfChInfo);

        pos.x = info->t_18[0];
        pos.y = info->t_18[1];
        pos.z = info->t_18[2];
    }
    if (!sf_chopper_placed_8014BBFC)
    {
        struct SfChInfo *info;

        sf_chopper_origin = pos;
        info = (struct SfChInfo *)(sfChObj->id_02 * sizeof(struct SfChInfo) + (uint32)sfChInfo);
        sf_chopper_dir_8014BAE4.x = info->m_04[0][2];
        sf_chopper_dir_8014BAE4.y = info->m_04[1][2];
        sf_chopper_dir_8014BAE4.z = info->m_04[2][2];
    }
    sfChObj->state_04 = 0;
    health = sfChObj->health_18;
    health->armor_06 = 4000;
    health->health_08 = 4000;
    sf_chopper_armor_8014BBC8 = health->armor_06;
    sf_chopper_armor_steps_8014BBCC[0] = sf_chopper_armor_8014BBC8;
    for (i = 3; i > 0; i--)
        sf_chopper_armor_steps_8014BBCC[i] = sf_chopper_armor_8014BBC8 * (4 - i) / 4;
    sf_chopper_range_8014BBAC = 0x1D40;
    sf_chopper_alt_8014BB9C = pos.y - 0xB40;
    sf_chopper_alt_8014BBA8 = pos.y - 0x2D0;
    sf_chopper_alt_8014BBA0 = pos.y - 0x5A0;
    sf_chopper_alt_8014BBA4 = pos.y - 0x870;
    sf_chopper_alt_8014BB90 = pos.y;
    sf_chopper_alt_8014BB94 = pos.y - 0x680;
    sf_chopper_alt_8014BB98 = pos.y + 0x3C;
    r = sf_chopper_path_start_8014BBB0;
    sf_chopper_radius_8014BBBC = r >> 4;
    sf_chopper_radius_8014BBB8 = r >> 1;
    sf_chopper_radius_8014BBB4 = (r >> 1) - (r >> 3);
    sfChObj->xform_0c->radius_180 = r;
    sf_chopper_InterfaceSetRadarWorldRadius(0x14F);
    if (!sf_chopper_placed_8014BBFC)
    {
        if (sf_chopper_mode_8014BBF4 == 2)
        {
            sf_chopper_origin.y = sf_chopper_alt_8014BB9C;
            sfChObj->anim_08->flags_08 |= 8;
        }
        else
        {
            sf_chopper_GetDistancePointToPoint(&sf_chopper_origin, &sf_chopper_target_8014BAD4, &dist);
            sf_chopper_origin.y = sf_chopper_alt_8014BB90 + dist / 5;
        }
        sfChObj->xform_0c->pos_40 = sf_chopper_origin;
    }
    sf_chopper_VectorGetAngleFromXZPlane(&sf_chopper_dir_8014BAE4, sfChObj->xform_0c->rot_c0);
    sfChObj->xform_0c->yaw_c4 = sf_chopper_ratan2(sf_chopper_dir_8014BAE4.x, sf_chopper_dir_8014BAE4.z);
    sfChObj->xform_0c->roll_c8 = 0;
    sf_chopper_ground_8014BAF4 = sf_chopper_origin;
    sf_chopper_ground_8014BAF4.y = sf_chopper_target_8014BAD4.y;
    ofs.x = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.x, 0x1900);
    ofs.y = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.y, 0x1900);
    ofs.z = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.z, 0x1900);
    sf_chopper_gun_end_8014BB14.x = sf_chopper_gun_base_8014BB04.x + ofs.x;
    sf_chopper_gun_end_8014BB14.y = sf_chopper_gun_base_8014BB04.y + ofs.y;
    sf_chopper_gun_end_8014BB14.z = sf_chopper_gun_base_8014BB04.z + ofs.z;
    sfChInfo[sfChObj->id_02].kind_24 = 0x16;
    sf_chopper_WeaponReplace(sfChObj);
    sf_chopper_EGSFrameUpdateHierarchy(sfChObj->anim_08->xform_0c);
    sf_chopper_EGSDisplayFlashlightInit(sf_chopper_light_8014BA84);
    sf_chopper_EGSDisplayFlashlightParams(sf_chopper_light_8014BA84, 150, 12, 6);
    sf_chopper_light_range_8014BA9C = 40;
    sf_chopper_EGSDisplayFlashlightFrame(sf_chopper_light_8014BA84, sf_chopper_param_8014AFBC, 0);
    if (sfChObjectives != 0 && (sfChObjectives->completed_10 & 1))
    {
        sf_chopper_SysExeTickQueueTimer(ChopperStartTimer, 120, 0);
        sf_chopper_byte_8014AFDA = 1;
    }
    else
    {
        ChopperResumeState();
    }
}

/* CHOPPER 0x8014923C; authored name; prototype func_80143B88 (spins the rotors, steers the gun and searchlight; aim-ahead and look-ahead steps are nested inline helpers, as the prototype inlines iAimAhead/iLookAhead). */
void ChopperTrackTarget(uint8 visible)
{
    struct SfChHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfChObject { uint8 opaque00[24]; struct SfChHealth *health_18; };
    extern struct SfChObject *sfChObj __asm__("sf_chopper_object");
    extern uint8 sf_chopper_gun_flash_8014BA20;
    extern SfChopperVec16 sf_chopper_target_8014BAD4;
    extern SfChopperVec16 sf_chopper_ground_8014BAF4;
    extern SfChopperVec16 sf_chopper_gun_base_8014BB04;
    extern SfChopperVec16 sf_chopper_gun_end_8014BB14;
    extern SfChopperVec16 sf_chopper_gun_dir_8014BB24;
    extern SfChopperVec16 sf_chopper_rotor_8014BB44;
    extern SfChopperVec16 sf_chopper_rotor_8014BB74;
    extern sint32 sf_chopper_gun_heat_8014BB84;
    extern sint32 sf_chopper_alt_8014BB94;
    extern sint32 sf_chopper_mode_8014BBF4;
    extern void *sf_chopper_param_8014AFBC, *sf_chopper_param_8014AFC0, *sf_chopper_param_8014AFC4, *sf_chopper_param_8014AFC8;
    extern uint8 sf_chopper_firing_8014AFCC;
    extern uint8 sf_chopper_searching_8014AFCE;
    extern uint8 sf_chopper_byte_8014AFD8;
    extern uint8 sf_chopper_close_8014AFD9;
    extern sint32 sf_chopper_EGSMathFIXMul(sint32 a, sint32 b);
    extern void sf_chopper_GTEMath_VectorNormal(SfChopperVec16 *in, SfChopperVec16 *out);
    extern void sf_chopper_VectorScaleDownByPowerOf2(SfChopperVec16 *in, sint32 shift, SfChopperVec16 *out);
    extern void sf_chopper_EGSFrameSetRotationParentYXZ(void *frame, SfChopperVec16 *rot);
    extern void sf_chopper_EGSFrameLookAtPoint(void *frame, sint32 a, SfChopperVec16 *point, sint32 b);
    extern void sf_chopper_GetFuzzyXZDistancePoint2Point(SfChopperVec16 *a, SfChopperVec16 *b, sint32 *dist);
    SfChopperVec16 dir;
    SfChopperVec16 ofs;
    SfChopperVec16 aim;
    SfChopperVec16 look;
    sint32 dist;
    uint8 track;
    uint8 fire;
    auto inline void sfChAimAhead(SfChopperVec16 *out)
    {
        out->x = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.x, 0x1900);
        out->y = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.y, 0x1900);
        out->z = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.z, 0x1900);
        sf_chopper_gun_end_8014BB14.x = sf_chopper_gun_base_8014BB04.x + out->x;
        sf_chopper_gun_end_8014BB14.y = sf_chopper_gun_base_8014BB04.y + out->y;
        sf_chopper_gun_end_8014BB14.z = sf_chopper_gun_base_8014BB04.z + out->z;
    }
    auto inline void sfChLookAhead(SfChopperVec16 *out)
    {
        out->x = sf_chopper_EGSMathFIXMul(sf_chopper_aim.x, 0xC80);
        out->y = sf_chopper_EGSMathFIXMul(sf_chopper_aim.y, 0xC80);
        out->z = sf_chopper_EGSMathFIXMul(sf_chopper_aim.z, 0xC80);
        sf_chopper_ground_8014BAF4.x = sf_chopper_origin.x + out->x;
        sf_chopper_ground_8014BAF4.y = sf_chopper_origin.y + out->y;
        sf_chopper_ground_8014BAF4.z = sf_chopper_origin.z + out->z;
        sf_chopper_ground_8014BAF4.y = sf_chopper_target_8014BAD4.y;
    }
    sf_chopper_close_8014AFD9 = 0;
    track = 1;
    aim = sf_chopper_gun_end_8014BB14;
    if (sf_chopper_byte_8014AFCD)
    {
        sf_chopper_rotor_8014BB44.y += 0x11C;
        if (sf_chopper_rotor_8014BB44.y > 0x800)
            sf_chopper_rotor_8014BB44.y -= 0x1000;
        else if (sf_chopper_rotor_8014BB44.y < -0x800)
            sf_chopper_rotor_8014BB44.y += 0x1000;
        sf_chopper_rotor_8014BB74.y -= 0x11C;
        if (sf_chopper_rotor_8014BB74.y > 0x800)
            sf_chopper_rotor_8014BB74.y -= 0x1000;
        else if (sf_chopper_rotor_8014BB74.y < -0x800)
            sf_chopper_rotor_8014BB74.y += 0x1000;
        sf_chopper_EGSFrameSetRotationParentYXZ(sf_chopper_param_8014AFC4, &sf_chopper_rotor_8014BB44);
        sf_chopper_EGSFrameSetRotationParentYXZ(sf_chopper_param_8014AFC8, &sf_chopper_rotor_8014BB74);
        sf_chopper_GetFuzzyXZDistancePoint2Point(&aim, &sf_chopper_target_8014BAD4, &dist);
        if (!sf_chopper_byte_8014AFD8 || !visible)
        {
            sfChAimAhead(&ofs);
        }
        else
        {
            dir.x = sf_chopper_target_8014BAD4.x - aim.x;
            dir.y = sf_chopper_target_8014BAD4.y - aim.y;
            dir.z = sf_chopper_target_8014BAD4.z - aim.z;
            if (dist > 0xE0)
            {
                sf_chopper_VectorScaleDownByPowerOf2(&dir, 5, &ofs);
            }
            else
            {
                sf_chopper_GTEMath_VectorNormal(&dir, &dir);
                ofs.x = sf_chopper_EGSMathFIXMul(dir.x, dist >= 0x17 ? 0x17 : dist);
                ofs.y = sf_chopper_EGSMathFIXMul(dir.y, dist >= 0x17 ? 0x17 : dist);
                ofs.z = sf_chopper_EGSMathFIXMul(dir.z, dist >= 0x17 ? 0x17 : dist);
                sf_chopper_close_8014AFD9 = dist < 0x20;
            }
            sf_chopper_gun_end_8014BB14.x = aim.x + ofs.x;
            sf_chopper_gun_end_8014BB14.y = aim.y + ofs.y;
            sf_chopper_gun_end_8014BB14.z = aim.z + ofs.z;
            sf_chopper_gun_dir_8014BB24.x = sf_chopper_gun_end_8014BB14.x - sf_chopper_gun_base_8014BB04.x;
            sf_chopper_gun_dir_8014BB24.y = sf_chopper_gun_end_8014BB14.y - sf_chopper_gun_base_8014BB04.y;
            sf_chopper_gun_dir_8014BB24.z = sf_chopper_gun_end_8014BB14.z - sf_chopper_gun_base_8014BB04.z;
            sf_chopper_GTEMath_VectorNormal(&sf_chopper_gun_dir_8014BB24, &sf_chopper_gun_dir_8014BB24);
        }
        fire = 0;
        if (visible && sfChObj->health_18->health_08 > 0 && sf_chopper_gun_base_8014BB04.y >= sf_chopper_alt_8014BB94
            && (dist <= 0x1900 || sf_chopper_mode_8014BBF4 != 0))
            fire = 1;
        sf_chopper_firing_8014AFCC = fire;
        if (fire)
        {
            sf_chopper_gun_flash_8014BA20 = 2;
            sf_chopper_gun_heat_8014BB84 = 0x1000;
        }
    }
    else
    {
        sf_chopper_firing_8014AFCC = 0;
        sfChAimAhead(&ofs);
    }
    sf_chopper_EGSFrameLookAtPoint(sf_chopper_param_8014AFC0, 0, &sf_chopper_gun_end_8014BB14, 0);
    if (sf_chopper_searching_8014AFCE && visible)
    {
        look = sf_chopper_ground_8014BAF4;
        sf_chopper_GetFuzzyXZDistancePoint2Point(&look, &sf_chopper_target_8014BAD4, &dist);
        if (dist <= 0x640 || sf_chopper_mode_8014BBF4 != 0)
        {
            dir.x = sf_chopper_target_8014BAD4.x - look.x;
            dir.y = sf_chopper_target_8014BAD4.y - look.y;
            dir.z = sf_chopper_target_8014BAD4.z - look.z;
            if (dist > 0xA0)
            {
                sf_chopper_VectorScaleDownByPowerOf2(&dir, 2, &ofs);
            }
            else
            {
                sf_chopper_GTEMath_VectorNormal(&dir, &dir);
                ofs.x = sf_chopper_EGSMathFIXMul(dir.x, dist >= 0x40 ? 0x40 : dist);
                ofs.y = sf_chopper_EGSMathFIXMul(dir.y, dist >= 0x40 ? 0x40 : dist);
                ofs.z = sf_chopper_EGSMathFIXMul(dir.z, dist >= 0x40 ? 0x40 : dist);
            }
            sf_chopper_ground_8014BAF4.x = look.x + ofs.x;
            sf_chopper_ground_8014BAF4.y = look.y + ofs.y;
            sf_chopper_ground_8014BAF4.z = look.z + ofs.z;
        }
        else
        {
            sfChLookAhead(&ofs);

        }
        track = 0;
    }
    if (track)
    {
        sf_chopper_ground_8014BAF4 = sf_chopper_origin;
        sf_chopper_ground_8014BAF4.y = sf_chopper_target_8014BAD4.y;
    }
    sf_chopper_EGSFrameLookAtPoint(sf_chopper_param_8014AFBC, 0, &sf_chopper_ground_8014BAF4, 0);
}

/* CHOPPER 0x80149AC0; ChopperTargeting (prototype name); prototype 0x801442B4 (gun line-of-sight hit test and per-shot damage; retail keeps the damage in globals instead of running the prototype damage block). */
void ChopperTargeting(sint32 *mode, uint8 *active)
{
    struct SfChHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfChEye { uint8 opaque000[268]; SfChopperVec16 eye_10c; };
    struct SfChTarget { sint16 id_00; uint8 opaque02[2]; uint32 flags_04; uint8 opaque08[80]; sint16 unk_58; sint16 hit_id_5a;
                        uint8 opaque5c[4]; sint16 material_60; uint8 opaque62[2]; SfChopperVec16 hit_pos_64; uint8 opaque74[16]; SfChopperVec16 normal_84; };
    struct SfChGobj { uint8 opaque00[2]; uint16 id_02; uint8 opaque04[8]; struct SfChEye *eye_0c; uint8 opaque10[4];
                      struct SfChTarget *target_14; struct SfChHealth *health_18; uint8 opaque1c[6]; uint8 kind_22; };
    struct SfChInfo { uint8 opaque00[52]; struct SfChGobj *runtime_34; uint8 opaque38[20]; };
    struct SfChBlockerObj { uint8 opaque00[20]; uint16 id_14; };
    struct SfChBlockerPoly { uint8 opaque00[2]; sint16 material_02; };
    struct SfChBlocker { uint8 opaque00[8]; sint32 kind_08; uint8 opaque0c[60]; struct SfChBlockerObj *obj_48; struct SfChBlockerPoly *poly_4c; };
    struct SfChLos { SfChopperVec16 *from_00; SfChopperVec16 *to_04; struct SfChGobj *ignore_08; sint32 unk_0c; uint8 opaque10[12];
                     uint8 *clear_1c; SfChopperVec16 *hit_pos_20; SfChopperVec16 *normal_24; sint32 unk_28; sint32 unk_2c; sint32 unk_30; };
    extern struct SfChGobj *sfChObj __asm__("sf_chopper_object");
    extern struct SfChInfo *sfChInfo __asm__("gameObjectsInfo");
    extern struct SfChGobj *sf_chopper_gObjPlayer_80116B9C;
    extern struct SfChBlocker *sf_chopper_losBlocker_801168F0;
    extern sint32 sf_chopper_player_id_80116AB0;
    extern SfChopperVec16 sf_chopper_target_8014BAD4;
    extern SfChopperVec16 sf_chopper_gun_base_8014BB04;
    extern SfChopperVec16 sf_chopper_gun_dir_8014BB24;
    extern SfChopperVec16 sf_chopper_gun_rot_8014BB34;
    extern sint32 sf_chopper_gun_heat_8014BB84;
    extern uint8 sf_chopper_firing_8014AFCC;
    extern uint8 sf_chopper_byte_8014AFD8;
    extern uint8 sf_chopper_close_8014AFD9;
    extern sint32 sf_chopper_damage_8014AFDC;
    extern void sf_chopper_LOSPoint2Point(struct SfChLos *los);
    extern sint32 sf_chopper_EGSMathFIXMul(sint32 a, sint32 b);
    extern void sf_chopper_GTEMath_VectorNormal(SfChopperVec16 *in, SfChopperVec16 *out);
    extern void sf_chopper_GetFuzzyDistancePoint2Point(SfChopperVec16 *a, SfChopperVec16 *b, sint32 *dist);
    extern void sf_chopper_AngleToVectorYX(SfChopperVec16 *angle, SfChopperVec16 *out);
    SfChopperVec16 ofs;
    SfChopperVec16 aim;
    SfChopperVec16 hit_pos;
    SfChopperVec16 player_pos;
    struct SfChLos los;
    uint8 clear;
    sint32 dist_player;
    sint32 dist_target;
    sint32 hit_id;
    struct SfChTarget *tgt;
    struct SfChGobj *hit;
    sint32 full;

    *active = sf_chopper_byte_8014AFCD;
    sf_chopper_byte_8014AFDB = 0;
    *mode = sf_chopper_gun_heat_8014BB84;
    sfChObj->target_14->id_00 = sf_chopper_player_id_80116AB0;
    if (sf_chopper_firing_8014AFCC)
    {
        hit_id = -1;
        tgt = sfChObj->target_14;
        sf_chopper_byte_8014AFDB = 1;
        sf_chopper_damage_8014AFDC = 0;
        tgt->unk_58 = 100;
        if (!sf_chopper_byte_8014AFD8)
        {
            sf_chopper_gun_rot_8014BB34.x += 0x38;
            sf_chopper_AngleToVectorYX(&sf_chopper_gun_rot_8014BB34, &sf_chopper_gun_dir_8014BB24);
            sf_chopper_GTEMath_VectorNormal(&sf_chopper_gun_dir_8014BB24, &sf_chopper_gun_dir_8014BB24);
            ofs.x = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.x, 0x1900);
            ofs.y = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.y, 0x1900);
            ofs.z = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.z, 0x1900);
        }
        else
        {
            ofs.x = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.x, 0x1900);
            ofs.y = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.y, 0x1900);
            ofs.z = sf_chopper_EGSMathFIXMul(sf_chopper_gun_dir_8014BB24.z, 0x1900);
        }
        if (!sf_chopper_close_8014AFD9)
        {
            aim.x = sf_chopper_gun_base_8014BB04.x + ofs.x;
            aim.y = sf_chopper_gun_base_8014BB04.y + ofs.y;
            aim.z = sf_chopper_gun_base_8014BB04.z + ofs.z;
        }
        else
            aim = sf_chopper_target_8014BAD4;
        los.from_00 = &sf_chopper_gun_base_8014BB04;
        los.to_04 = &aim;
        los.ignore_08 = sfChObj;
        los.unk_0c = 0;
        los.clear_1c = &clear;
        los.hit_pos_20 = &hit_pos;
        los.normal_24 = &tgt->normal_84;
        los.unk_28 = 0;
        los.unk_2c = 0;
        los.unk_30 = 0;
        sf_chopper_LOSPoint2Point(&los);
        {
            struct SfChBlocker *blk = sf_chopper_losBlocker_801168F0;

            tgt->flags_04 = (tgt->flags_04 & ~2) | ((clear & 1) << 1);
            tgt->hit_pos_64 = hit_pos;
            if (blk != NULL)
            {
                if (blk->kind_08 == 1)
                    hit_id = blk->obj_48->id_14 & 0x3FF;
                else
                    hit_id = -1;
                {
                    sint32 m = sf_chopper_losBlocker_801168F0->poly_4c->material_02;

                    tgt->material_60 = m & 0x3F;
                }
            }
        }
        if (hit_id >= 0)
        {
            hit = sfChInfo[hit_id].runtime_34;
            if (hit->kind_22 != 2 || hit->health_18->health_08 <= 0)
                sf_chopper_damage_8014AFDC = (sf_chopper_word_8010C658 >> 6) & 0x3FF;
            else
                sf_chopper_byte_8014AFDB = 0;
        }
        else
        {
            player_pos = sf_chopper_gObjPlayer_80116B9C->eye_0c->eye_10c;
            sf_chopper_GetFuzzyDistancePoint2Point(&hit_pos, &player_pos, &dist_player);
            sf_chopper_GetFuzzyDistancePoint2Point(&hit_pos, &sf_chopper_target_8014BAD4, &dist_target);
            if (!sf_chopper_byte_8014AFD8 && (dist_player < 0x8C || dist_target < 0x8C))
            {
                full = sf_chopper_word_8010C658 >> 6;
                full &= 0x3FF;
                hit = sf_chopper_gObjPlayer_80116B9C;
                sf_chopper_damage_8014AFDC = (dist_player >= 0x46 && dist_target >= 0x46) ? full >> 2 : full >> 1;
            }
            else
            {
                sf_chopper_byte_8014AFDB = dist_player < 0x514 || dist_target < 0x514;
                hit = NULL;
            }
        }
        sfChObj->target_14->hit_id_5a = -1;
        if (sf_chopper_byte_8014AFDB && hit != NULL)
            sfChObj->target_14->hit_id_5a = hit->id_02;
    }
    else
        sfChObj->target_14->unk_58 = 0;
}

/* CHOPPER 0x8014AC70; authored name after the prototype main ParticleBreath (SIPHON.MAP); byte-identical to BASEEXT 0x8014AB64 (demo MAP label SfPuBreathB). */
void ChopperParticleBreath(sint32 id)
{
#define SHIFT_TO_ZERO(x, n) ((x) >= 0 ? (x) >> (n) : -(-(x) >> (n)))
    struct SfBrVec { sint32 vx, vy, vz; };
    struct SfBrFrame { sint16 m[3][3]; sint16 pad12; struct SfBrVec pos; };
    struct SfBrAnim { uint8 pad00[24]; struct SfBrFrame **frames; };
    struct SfBrRuntime { uint8 pad00[8]; struct SfBrAnim *anim; };
    struct SfBrObject { uint8 pad00[52]; struct SfBrRuntime *runtime; uint8 tail[20]; };
    struct SfBrGroup { uint8 pad00[28]; sint16 unk1C; sint16 head; uint8 pad20[3]; uint8 unk23; uint8 pad24[2]; uint8 unk26; };
    struct SfBrParticle {
        struct SfBrVec pos; sint32 pad0C; struct SfBrVec vel; uint8 pad1C[8];
        sint16 state; sint16 pad26; uint8 prim[56]; sint16 unk60; sint16 pad62; sint16 unk64; sint16 pad66;
    };
    extern sint32 gPlayerOffset, gParticleSmokeSize;
    extern struct SfBrObject *sf_breath_gameObjectsInfo;
    extern sint32 sf_breath_gSniperMode;
    extern struct SfBrTextures { void *sprite; uint8 unk04[12]; uint16 unk10; uint16 pad12; } sf_breath_textures_8010C254;
    extern struct SfBrParticle sf_breath_particles_80137740[];
    extern void sf_breath_LifeColorNoInfrared(sint32 life, sint32 color);
    extern struct SfBrGroup *sf_breath_iParticleExplosion(sint32 owner, struct SfBrVec *pos, sint32 count, sint32 kind, sint32 a, sint32 b, sint32 c);
    extern sint32 sf_breath_AnimSide(struct SfBrAnim *anim);
    extern sint32 sf_breath_rand(void);
    extern void sf_breath_SetSpriteTransparency(void *prim, sint32 on);
    struct SfBrVec dir;
    struct SfBrVec pos;
    struct SfBrRuntime *gobj = sf_breath_gameObjectsInfo[id].runtime;
    struct SfBrGroup *g;
    struct SfBrParticle *p;
    sint32 side;

    if (id == gPlayerOffset && sf_breath_gSniperMode) {
        return;
    }
    pos.vx = gobj->anim->frames[0]->pos.vx;
    pos.vy = gobj->anim->frames[0]->pos.vy;
    pos.vz = gobj->anim->frames[0]->pos.vz;
    pos.vy = -pos.vy + 8;
    dir.vx = gobj->anim->frames[0]->m[0][2];
    dir.vy = gobj->anim->frames[0]->m[1][2];
    dir.vz = gobj->anim->frames[0]->m[2][2];
    dir.vy = -dir.vy;
    sf_breath_LifeColorNoInfrared(8, 0x1E1E1E);
    gParticleSmokeSize = 0x10;
    g = sf_breath_iParticleExplosion(-1, &pos, 1, 0, -1, 0xFFF, 0);
    if (g != 0) {
        g->unk23 = 3;
        p = &sf_breath_particles_80137740[g->head];
        side = sf_breath_AnimSide(gobj->anim);
        g->unk26 = side;
        if (id == gPlayerOffset) {
            g->unk26 = side + 0x1E;
        }
        g->unk1C = 3;
        p->unk64 = sf_breath_textures_8010C254.unk10 - 1;
        p->vel.vx = -SHIFT_TO_ZERO(dir.vx, 10);
        p->vel.vy = -dir.vy << 2;
        p->vel.vz = -SHIFT_TO_ZERO(dir.vz, 10);
        p->pos.vx = pos.vx + (p->vel.vx << 2);
        p->pos.vy = pos.vy;
        p->pos.vz = pos.vz + (p->vel.vz << 2);
        p->state = (sf_breath_rand() & 7) + 12;
        p->unk60 = p->state;
        sf_breath_SetSpriteTransparency(p->prim, 1);
    }
#undef SHIFT_TO_ZERO
}

/* CHOPPER 0x8014A348; iChopperLevelInit (prototype name); level init: fog scrim, texture animation, search points, state reset, breath flag, callbacks, spotlight scan. */
void iChopperLevelInit(void)
{
    struct SfChVec { sint32 vx, vy, vz, pad; };
    struct SfChObjective { uint8 opaque00[16]; uint32 completed_10; uint8 opaque14[4]; sint32 added_18; };
    struct SfChObject { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; void *gobj_34; uint8 opaque38[20]; };
    struct SfChModel { sint16 type_00; uint8 opaque02[18]; };
    extern uint8 sf_chinit_fog_8014B990[];
    extern uint8 sf_chinit_anim_8014AF7C[];
    extern uint8 sf_chinit_frames_8014AF80[];
    extern sint32 sf_chinit_word_8014B9D0;
    extern uint8 sf_chinit_timers_8014AF90[];
    extern struct SfChVec sf_chinit_pt_8014BA30, sf_chinit_pt_8014BA40, sf_chinit_pt_8014BA50, sf_chinit_pt_8014BA60;
    extern sint32 sf_chinit_lights_8014BA70[4];
    extern sint32 sf_chinit_w_8014BB84, sf_chinit_w_8014BB88, sf_chinit_w_8014BB8C, sf_chinit_w_8014BB90, sf_chinit_w_8014BB9C, sf_chinit_w_8014BBA0,
        sf_chinit_w_8014BBA4, sf_chinit_w_8014BBA8, sf_chinit_w_8014BBAC, sf_chinit_w_8014BBBC, sf_chinit_w_8014BBC0, sf_chinit_w_8014BBC4,
        sf_chinit_w_8014BBC8, sf_chinit_w_8014BBDC, sf_chinit_w_8014BBE0, sf_chinit_w_8014BBE4, sf_chinit_w_8014BBE8, sf_chinit_w_8014BBEC,
        sf_chinit_w_8014BBF0, sf_chinit_w_8014BBF4;
    extern uint8 sf_chinit_b_8014AFCC, sf_chinit_b_8014AFCD, sf_chinit_b_8014AFCE, sf_chinit_b_8014AFCF, sf_chinit_b_8014AFD0, sf_chinit_b_8014AFD1,
        sf_chinit_b_8014AFD2, sf_chinit_b_8014BBF8, sf_chinit_b_8014AFD4, sf_chinit_b_8014AFD5, sf_chinit_b_8014AFD6, sf_chinit_b_8014AFD7,
        sf_chinit_b_8014AFD8, sf_chinit_b_8014AFD9, sf_chinit_b_8014AFDA;
    extern sint16 particleBreathFlag;
    extern struct SfChObjective *sf_chinit_objectives_8011699C;
    extern sint32 sf_chinit_count_80116A5C;
    extern struct SfChObject *sfChiInfo __asm__("gameObjectsInfo");
    extern struct SfChModel *sfChiModels __asm__("gameObjectsModelInfo");
    extern sint16 sf_chinit_dmgfx_80116A20;
    extern void sf_chinit_RegisterFogScrim(void *fog);
    extern void sf_chinit_InitTextureAnimation(void *anim, void *frames, sint32 a, sint32 b, sint32 c);
    extern void sf_chinit_SaveObjectivesNTimersReinit(void *timers, sint32 *timer);
    extern void sf_chinit_LevelObjectiveAdd(sint32 objective, sint32 arg);
    extern void sf_chinit_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_chinit_SetCallback8001746C(void (*cb)());
    extern void sf_chinit_UseSetComputerCallback(void (*cb)());
    extern void sf_chinit_SetUseStringCallback(void (*cb)());
    void ChopperBeginAttackRun(void);
    sint32 i;
    sint32 generator;
    sint32 type;
    sint32 ref;

    sf_chinit_RegisterFogScrim(sf_chinit_fog_8014B990);
    sf_chinit_word_8014B9D0 = 0x300;
    sf_chinit_InitTextureAnimation(sf_chinit_anim_8014AF7C, sf_chinit_frames_8014AF80, 4, 4, 0);
    sf_chinit_pt_8014BA30.vx = 0x541;
    sf_chinit_pt_8014BA50.vx = -0x37;
    sf_chinit_pt_8014BA30.vy = 0x320;
    sf_chinit_pt_8014BA50.vy = 0x320;
    sf_chinit_pt_8014BA30.vz = -0x1708;
    sf_chinit_pt_8014BA50.vz = -0x1C80;
    sf_chinit_pt_8014BA40.vx = 0x1549;
    sf_chinit_pt_8014BA60.vx = 0x1AC1;
    sf_chinit_pt_8014BA40.vy = 0x320;
    sf_chinit_pt_8014BA60.vy = 0x320;
    sf_chinit_pt_8014BA40.vz = -0xC7F;
    sf_chinit_pt_8014BA60.vz = -0x707;
    sf_chinit_w_8014BB84 = 1;
    sf_chinit_w_8014BB88 = 1;
    sf_chinit_w_8014BBF0 = -1;
    sf_chinit_w_8014BB8C = 0;
    sf_chinit_w_8014BBA8 = 0;
    sf_chinit_w_8014BBA4 = 0;
    sf_chinit_w_8014BBA0 = 0;
    sf_chinit_w_8014BB9C = 0;
    sf_chinit_w_8014BB90 = 0;
    sf_chinit_w_8014BBAC = 0;
    sf_chinit_w_8014BBC4 = 0;
    sf_chinit_w_8014BBC0 = 0;
    sf_chinit_w_8014BBBC = 0;
    sf_chinit_w_8014BBC8 = 0;
    sf_chinit_w_8014BBDC = 0;
    sf_chinit_w_8014BBE0 = 0;
    sf_chinit_w_8014BBE4 = 0;
    sf_chinit_w_8014BBEC = 0;
    sf_chinit_w_8014BBF4 = 2;
    sf_chinit_b_8014AFCC = 0;
    sf_chinit_b_8014AFCD = 0;
    sf_chinit_b_8014AFCE = 0;
    sf_chinit_b_8014AFCF = 0;
    sf_chinit_b_8014AFD0 = 0;
    sf_chinit_b_8014AFD1 = 0;
    sf_chinit_b_8014AFD2 = 0;
    sf_chinit_b_8014BBF8 = 0;
    sf_chinit_b_8014AFD4 = 0;
    sf_chinit_b_8014AFD5 = 0;
    sf_chinit_b_8014AFD6 = 0;
    sf_chinit_b_8014AFD7 = 0;
    sf_chinit_b_8014AFD8 = 0;
    sf_chinit_b_8014AFD9 = 0;
    sf_chinit_b_8014AFDA = 0;
    generator = -1;
    particleBreathFlag = 1;
    sf_chinit_SaveObjectivesNTimersReinit(sf_chinit_timers_8014AF90, 0);
    if (sf_chinit_objectives_8011699C->added_18 == 0) {
        sf_chinit_LevelObjectiveAdd(0, -1);
    }
    if (sf_chinit_objectives_8011699C != 0 && (sf_chinit_objectives_8011699C->completed_10 & 1)) {
        sf_chopper_status_text = sf_chopper_text_8014AF5C;
    }
    sf_chinit_DamageSetDestroyedCallback((void (*)())ChopperDestroyObjective);
    sf_chinit_SetCallback8001746C((void (*)())ChopperStopAll);
    sf_chinit_UseSetComputerCallback((void (*)())ChopperDamageObject);
    sf_chinit_SetUseStringCallback((void (*)())ChopperGetWord);
    for (i = 0; i < sf_chinit_count_80116A5C; i++) {
        type = i == 666 ? 666 : sfChiModels[sfChiInfo[i].model_00].type_00;
        if (type == 0x22) {
            ref = sfChiInfo[i].ref_30;
            if ((ref == 666 ? 666 : sfChiModels[sfChiInfo[ref].model_00].type_00) == 0x5F && sf_chinit_w_8014BBE4 < 4) {
                sf_chinit_lights_8014BA70[sf_chinit_w_8014BBE4] = i;
                sf_chinit_w_8014BBE4++;
            }
        } else if (type == 3) {
            generator = i;
        }
    }
    sf_chinit_w_8014BBE8 = generator;
    if (generator != -1) {
        ChopperBeginAttackRun();
    }
    sf_chinit_dmgfx_80116A20 = 3;
}

/* CHOPPER 0x8014A738; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); chopper message handler (jump table 0x801469D4 in D_CHOPPER_801469C0); retail adds ChopperFireGun to the tick. */
void CHOPPERObjDispatch(void *message)
{
    struct SfChdVec4 { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfChdVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfChdSVec { sint16 vx; sint16 vy; sint16 vz; };
    struct SfChdMsg { uint16 id_00; uint8 opaque02[6]; sint32 to_08; void *data0_0c; void *data1_10; };
    struct SfChdHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfChdXform { uint8 opaque00[64]; struct SfChdVec4 pos_40; };
    struct SfChdGobj { uint8 flags0_00; uint8 opaque01; sint16 id_02; uint32 state_04; uint8 opaque08[4]; struct SfChdXform *xform_0c;
        uint8 opaque10[8]; struct SfChdHealth *health_18; uint8 opaque1c[7]; uint8 flags23_23; };
    struct SfChdFrame { uint8 opaque00[20]; struct SfChdVec pos_14; };
    struct SfChdAnim { uint8 opaque00[12]; struct SfChdFrame *frame_0c; };
    struct SfChdPlayer { uint8 opaque00[8]; struct SfChdAnim *anim_08; };
    struct SfChdObjectives { uint8 opaque00[16]; uint32 completed_10; uint8 opaque14[4]; uint32 unk_18; };
    extern struct SfChdGobj *sf_chdisp_object_8014BA80;
    extern sint32 sf_chdisp_heat_8014BB84;
    extern sint32 sf_chdisp_lastheat_8014BB88;
    extern sint32 sf_chdisp_steps_8014BBCC[4];
    extern uint8 sf_chdisp_light_8014BA84[];
    extern struct SfChdVec4 sf_chdisp_pos_8014BC00;
    extern uint8 sf_chdisp_explodir_8010B780[];
    extern struct SfChdVec sf_chdisp_dir_8014BAE4;
    extern struct SfChdObjectives *sf_chdisp_objectives_8011699C;
    extern struct SfChdVec4 sf_chdisp_start_8014BAC4;
    extern struct SfChdPlayer *sf_chdisp_player_80116B9C;
    extern struct SfChdVec sf_chdisp_target_8014BAD4;
    extern sint32 sf_chdisp_channel_8014BBF0;
    extern sint32 sf_chdisp_mode_8014BBF4;
    extern uint8 sf_chdisp_flag_8014AFD3;
    extern uint8 sf_chdisp_placed_8014BBFC;
    extern void sf_chdisp_update_80147858(uint8 *visible);
    extern void ChopperFireGun(void);
    extern void ChopperTrackTarget(uint8 visible);
    extern void ChopperPickAttack(void);
    extern void ChopperSpawnEffect(void);
    extern void sf_chdisp_NPCRemoveDead(void);
    extern void sf_chdisp_SysSetSongVolPan(sint32 a, sint32 song, struct SfChdGobj *gobj, sint32 vol, sint32 pan);
    extern void sf_chdisp_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_chdisp_EGSDisplayFlashlightOff(void *light);
    extern void sf_chdisp_ParticleSmoke(sint32 a, void *pos, void *dir, sint32 b, sint32 c);
    extern sint32 sf_chdisp_EGSMathFIXMul(sint32 a, sint32 b);
    extern void sf_chdisp_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_chdisp_LevelDoEOL(sint32 a);
    extern void sf_chdisp_AimAtPoint(struct SfChdVec *p);
    extern void sf_chdisp_ObjectInit(sint32 id);
    struct SfChdMsg *msg = (struct SfChdMsg *)message;

    switch (msg->id_00) {
    case 10: {
        uint8 visible;

        sf_chdisp_update_80147858(&visible);
        ChopperFireGun();
        if (sf_chdisp_object_8014BA80->flags23_23 & 2) {
            break;
        }
        ChopperTrackTarget(visible);
        if (sf_chdisp_lastheat_8014BB88 != sf_chdisp_heat_8014BB84) {
            if (sf_chdisp_heat_8014BB84 == 1 && (sf_chdisp_lastheat_8014BB88 == 0xAB8 || sf_chdisp_lastheat_8014BB88 == 0x1000)) {
                ChopperPickAttack();
            }
            sf_chdisp_lastheat_8014BB88 = sf_chdisp_heat_8014BB84;
        }
        ChopperSpawnEffect();
        if (sf_chdisp_object_8014BA80->state_04 < 3) {
            sf_chdisp_NPCRemoveDead();
        }
        if (sf_chdisp_channel_8014BBF0 != -1) {
            sf_chdisp_SysSetSongVolPan(0, sf_chdisp_channel_8014BBF0, sf_chdisp_object_8014BA80, 0x7F, -1);
        }
        sf_chdisp_SysPostMessage(10, 4, sf_chdisp_object_8014BA80->id_02, sf_chdisp_object_8014BA80->id_02, 0, 0, 0, 0);
        break;
    }
    case 13: {
        sint32 hp;
        uint32 level;
        sint32 i;
        sint32 *t;

        if (sf_chdisp_object_8014BA80->health_18->health_08 > 0) {
            level = 0;
            hp = sf_chdisp_object_8014BA80->health_18->health_08;
            for (i = 3, t = &sf_chdisp_steps_8014BBCC[3]; i > 0; i--, t--) {
                if (hp < *t) {
                    level = i;
                    break;
                }
            }
            if (sf_chdisp_object_8014BA80->state_04 < level) {
                struct SfChdVec4 v;
                struct SfChdVec4 p;

                sf_chdisp_object_8014BA80->state_04 = level;
                if (level >= 3) {
                    sf_chdisp_EGSDisplayFlashlightOff(sf_chdisp_light_8014BA84);
                }
                sf_chdisp_ParticleSmoke(-1, &sf_chdisp_pos_8014BC00, sf_chdisp_explodir_8010B780, 0x1000, 1);
                v.vx = sf_chdisp_EGSMathFIXMul(sf_chdisp_dir_8014BAE4.vx, 0xC0);
                v.vy = sf_chdisp_EGSMathFIXMul(sf_chdisp_dir_8014BAE4.vy, 0xC0);
                v.vz = sf_chdisp_EGSMathFIXMul(sf_chdisp_dir_8014BAE4.vz, 0xC0);
                p.vx = sf_chdisp_pos_8014BC00.vx - v.vx;
                p.vy = sf_chdisp_pos_8014BC00.vy - v.vy;
                p.vz = sf_chdisp_pos_8014BC00.vz - v.vz;
                sf_chdisp_ParticleSmoke(-1, &p, sf_chdisp_explodir_8010B780, 0x1000, 1);
            }
        } else if (!(sf_chdisp_object_8014BA80->flags0_00 & 0x80)) {
            sf_chdisp_object_8014BA80->flags0_00 |= 0x80;
            sf_chdisp_object_8014BA80->state_04 = 4;
            if (sf_chdisp_objectives_8011699C != 0) {
                if (!(sf_chdisp_objectives_8011699C->unk_18 & 2)) {
                    sf_chdisp_LevelObjectiveAdd(1, -1);
                }
                sf_chdisp_objectives_8011699C->completed_10 |= 2;
            }
            sf_chdisp_LevelDoEOL(0);
        }
        break;
    }
    case 41: {
        struct SfChdSVec sv;

        sv.vx = sf_chdisp_pos_8014BC00.vx;
        sv.vy = sf_chdisp_pos_8014BC00.vy;
        sf_chdisp_start_8014BAC4 = sf_chdisp_pos_8014BC00;
        sv.vz = sf_chdisp_pos_8014BC00.vz;
        *(sint32 *)msg->data0_0c = (uint16)sv.vx | ((uint16)sv.vy << 16);
        *(sint16 *)msg->data1_10 = sv.vz;
        break;
    }
    case 42: {
        struct SfChdVec p;
        struct SfChdSVec sv;

        sv.vx = ((sint16 *)msg->data0_0c)[0];
        sv.vy = ((sint16 *)msg->data0_0c)[1];
        sv.vz = *(sint16 *)msg->data1_10;
        sf_chdisp_pos_8014BC00.vx = sv.vx;
        sf_chdisp_pos_8014BC00.vy = sv.vy;
        sf_chdisp_pos_8014BC00.vz = sv.vz;
        sf_chdisp_start_8014BAC4 = sf_chdisp_pos_8014BC00;
        sf_chdisp_object_8014BA80->xform_0c->pos_40 = sf_chdisp_pos_8014BC00;
        sf_chdisp_target_8014BAD4.vx = sf_chdisp_player_80116B9C->anim_08->frame_0c->pos_14.vx;
        sf_chdisp_target_8014BAD4.vy = sf_chdisp_player_80116B9C->anim_08->frame_0c->pos_14.vy;
        sf_chdisp_target_8014BAD4.vz = sf_chdisp_player_80116B9C->anim_08->frame_0c->pos_14.vz;
        sf_chdisp_target_8014BAD4.vy = -sf_chdisp_target_8014BAD4.vy;
        p.vx = sf_chdisp_target_8014BAD4.vx;
        p.vy = sf_chdisp_pos_8014BC00.vy;
        p.vz = sf_chdisp_target_8014BAD4.vz;
        sf_chdisp_AimAtPoint(&p);
        sf_chdisp_mode_8014BBF4 = 2;
        sf_chdisp_flag_8014AFD3 = 1;
        sf_chdisp_placed_8014BBFC = 1;
        break;
    }
    case 2:
        sf_chdisp_flag_8014AFD3 = 0;
        sf_chdisp_placed_8014BBFC = 0;
        sf_chdisp_ObjectInit(msg->to_08);
        break;
    }
}

/* FORCED: shaping_local (covered by the row flag; publisher note) - authored static inline helper (name and existence are a reconstruction, not prototype evidence): copies an object's placement position from gameObjectsInfo into the chopper's target spot 0x8014BB54. Inline only (emits no code of its own); supplied to the ChopperUpdateFlight row through "inline_helpers". Both retail expansions (nearest-spotlight pick and arrival over the spotlight) need it: without it the following target-height store and ChopperAimAtPoint(&spot) share the spot address register differently. */
static inline void ChopperSpotFromObject(sint16 id)
{
    struct SfChuhVec4 { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfChuhInfo { sint32 model_00; sint16 m_04[3][3]; sint16 pad16; sint32 t_18[3]; uint8 opaque24[12]; sint32 ref_30; uint8 opaque34[24]; };
    extern struct SfChuhInfo *sf_chupd_objinfo_80115CCC;
    extern struct SfChuhVec4 sf_chupd_spot_8014BB54;

    sf_chupd_spot_8014BB54.vx = sf_chupd_objinfo_80115CCC[id].t_18[0];
    sf_chupd_spot_8014BB54.vy = sf_chupd_objinfo_80115CCC[id].t_18[1];
    sf_chupd_spot_8014BB54.vz = sf_chupd_objinfo_80115CCC[id].t_18[2];
}

/* CHOPPER 0x80147858; authored name (guess: the prototype counterpart is the static func_801421D8 of MrSapps/UnfilteredSyphon chopper.c, orientation only, so SIPHON.MAP has no name for it; retail decides). Chopper flight update, called first on every tick by CHOPPERObjDispatch: refreshes the player and chopper positions, heading and gun origin; on turning toward the player picks the nearest spotlight to fly over (mode 1) or starts a strafing circle (mode 2); turns toward the player, sets the gun heat and the rotor sounds (retail: ChopperStopChannel13 / ChopperStartGenerator13 instead of the prototype song calls, and the mode-0 guard); chooses the forward speed from the approach/hover/dive boxes, hovers over the spotlight while ChopperCheckGenerator holds it, circles the player while strafing; then climbs or descends (bank angle, landing check that ends in ChopperSetObjectFlags, searchlight on/off by height) and writes velocity, rotation delta, gun heading and angles back. Uses the authored inline helper ChopperSpotFromObject (inline_helpers). FORCED (shaping_local): see the FORCED comment in the body. */
void ChopperUpdateFlight(uint8 *facingOut)
{
    struct SfChuVec4 { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfChuXform { struct SfChuVec4 cur_00; uint8 opaque10[48]; struct SfChuVec4 pos_40; sint32 vel_50[3]; uint8 opaque5c[100];
        sint32 rot_c0[3]; uint8 opaquecc[4]; sint32 rotvel_d0[3]; uint8 opaquedc[4]; struct SfChuVec4 rotdelta_e0; };
    struct SfChuAnim { uint8 opaque00[8]; uint8 flags_08; uint8 opaque09[3]; sint16 *matrix_0c; };
    struct SfChuGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint32 state_04; struct SfChuAnim *anim_08; struct SfChuXform *xform_0c; };
    struct SfChuInfo { sint32 model_00; sint16 m_04[3][3]; sint16 pad16; sint32 t_18[3]; uint8 opaque24[12]; sint32 ref_30; uint8 opaque34[24]; };
    struct SfChuFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfChuPlayer { uint8 opaque00[12]; struct SfChuVec4 *pos_0c; };
    struct SfChuObjectives { uint8 opaque00[16]; uint32 completed_10; };
    extern const struct SfChuVec4 sf_chupd_zero_801469C0;
    extern struct SfChuGobj *sf_chupd_object_8014BA80;
    extern uint8 sf_chupd_light_8014BA84[];
    extern struct SfChuPlayer *sf_chupd_player_80116B9C;
    extern struct SfChuInfo *sf_chupd_objinfo_80115CCC;
    extern struct SfChuObjectives *sf_chupd_objectives_8011699C;
    extern struct SfChuFrame *sf_chupd_lightframe_8014AFBC;
    extern struct SfChuFrame *sf_chupd_gunframe_8014AFC0;
    extern uint8 sf_chupd_up_8014AFCD;
    extern uint8 sf_chupd_lit_8014AFCE;
    extern uint8 sf_chupd_hit_8014AFD1;
    extern uint8 sf_chupd_facing_8014AFD2;
    extern uint8 sf_chupd_strafed_8014AFD3;
    extern uint8 sf_chupd_run_8014AFD4;
    extern uint8 sf_chupd_arrived_8014AFD5;
    extern uint8 sf_chupd_hover_8014AFD6;
    extern uint8 sf_chupd_leave_8014AFD7;
    extern uint8 sf_chupd_dive_8014AFD8;
    extern uint8 sf_chupd_stay_8014AFDA;
    extern uint8 sf_chupd_moving_8014BA20;
    extern struct SfChuVec4 sf_chupd_boxa_8014BA30[2];
    extern struct SfChuVec4 sf_chupd_boxb_8014BA50[2];
    extern sint32 sf_chupd_spots_8014BA70[4];
    extern struct SfChuVec4 sf_chupd_ppos_8014BAD4;
    extern struct SfChuVec4 sf_chupd_dir_8014BAE4;
    extern struct SfChuVec4 sf_chupd_gunpos_8014BB04;
    extern struct SfChuVec4 sf_chupd_gundir_8014BB24;
    extern struct SfChuVec4 sf_chupd_gunrot_8014BB34;
    extern struct SfChuVec4 sf_chupd_spot_8014BB54;
    extern struct SfChuVec4 sf_chupd_spotdir_8014BB64;
    extern sint32 sf_chupd_heat_8014BB84;
    extern sint32 sf_chupd_radius_8014BB8C;
    extern sint32 sf_chupd_alt0_8014BB90;
    extern sint32 sf_chupd_lightalt_8014BB94;
    extern sint32 sf_chupd_lowalt_8014BB98;
    extern sint32 sf_chupd_cruise_8014BB9C;
    extern sint32 sf_chupd_climb_8014BBA0;
    extern sint32 sf_chupd_bankalt_8014BBA8;
    extern sint32 sf_chupd_far_8014BBAC;
    extern sint32 sf_chupd_speed_8014BBB0;
    extern sint32 sf_chupd_divespd_8014BBB4;
    extern sint32 sf_chupd_divemax_8014BBB8;
    extern sint32 sf_chupd_farspd_8014BBBC;
    extern sint32 sf_chupd_curspd_8014BBC0;
    extern sint32 sf_chupd_vspd_8014BBC4;
    extern sint32 sf_chupd_started_8014BBDC;
    extern sint32 sf_chupd_nspots_8014BBE4;
    extern sint32 sf_chupd_spotid_8014BBE8;
    extern sint32 sf_chupd_wait_8014BBEC;
    extern sint32 sf_chupd_song_8014BBF0;
    extern sint32 sf_chupd_mode_8014BBF4;
    extern uint8 sf_chupd_side_8014BBF8;
    extern struct SfChuVec4 sf_chupd_pos_8014BC00;
    extern void sf_chupd_GetFuzzyXZDistance(struct SfChuVec4 *a, struct SfChuVec4 *b, sint32 *dist);
    extern sint32 sf_chupd_ratan2(sint32 y, sint32 x);
    extern void sf_chupd_VectorNormal(struct SfChuVec4 *in, struct SfChuVec4 *out);
    extern sint32 sf_chupd_FIXMul(sint32 a, sint32 b);
    extern void sf_chupd_IsIntersectXZPoint2UnrotBox(struct SfChuVec4 *p, struct SfChuVec4 *box, sint32 a, uint8 *inside);
    extern void sf_chupd_VectorGetAngleFromXZPlane(struct SfChuVec4 *dir, sint32 *angles);
    extern sint32 sf_chupd_rand(void);
    extern void sf_chupd_VectorRotateYXZ(struct SfChuVec4 *in, struct SfChuVec4 *angles, struct SfChuVec4 *out);
    extern void sf_chupd_MovementGobjLookAtPoint(struct SfChuGobj *gobj, struct SfChuVec4 *point, sint32 a);
    extern void sf_chupd_GetXZDistance(struct SfChuVec4 *a, struct SfChuVec4 *b, sint32 *dist);
    extern void sf_chupd_FlashlightOn(void *light);
    extern void sf_chupd_FlashlightOff(void *light);
#define SF_CHU_SHR(x, n) ((x) >= 0 ? (x) >> (n) : -((-(x)) >> (n)))
#define SF_CHU_WRAP(a) if ((a) > 0x800) { (a) -= 0x1000; } else if ((a) < -0x800) { (a) += 0x1000; }
    struct SfChuVec4 savedPos;
    struct SfChuVec4 move;
    struct SfChuVec4 savedDir;
    struct SfChuVec4 ang = sf_chupd_zero_801469C0;
    struct SfChuVec4 rotDelta = sf_chupd_zero_801469C0;
    struct SfChuVec4 tmp;
    struct SfChuVec4 pt;
    struct SfChuVec4 v;
    sint32 d[2];
    uint8 inBoxA;
    uint8 inBoxB;
    sint32 dist2;
    uint8 facing;
    uint8 far;
    uint8 approach;
    uint8 diving;
    uint8 prevLight;
    uint8 light;
    uint8 wasUp;
    sint32 speed;
    sint32 bank;
    sint32 best;
    sint32 best2;
    sint32 spot;
    sint32 i;
    sint32 lim;
    sint32 id;
    sint32 turn;
    sint32 x;
    sint32 mode;

    sf_chupd_moving_8014BA20 = 0;
    sf_chupd_heat_8014BB84 = 1;
    sf_chupd_ppos_8014BAD4 = *sf_chupd_player_80116B9C->pos_0c;
    sf_chupd_pos_8014BC00 = sf_chupd_object_8014BA80->xform_0c->cur_00;
    sf_chupd_dir_8014BAE4.vx = sf_chupd_object_8014BA80->anim_08->matrix_0c[2];
    sf_chupd_dir_8014BAE4.vy = sf_chupd_object_8014BA80->anim_08->matrix_0c[5];
    sf_chupd_dir_8014BAE4.vz = sf_chupd_object_8014BA80->anim_08->matrix_0c[8];
    sf_chupd_dir_8014BAE4.vy = -sf_chupd_dir_8014BAE4.vy;
    v.vx = SF_CHU_SHR(sf_chupd_object_8014BA80->xform_0c->rotvel_d0[0], 12);
    v.vy = SF_CHU_SHR(sf_chupd_object_8014BA80->xform_0c->rotvel_d0[1], 12);
    v.vz = SF_CHU_SHR(sf_chupd_object_8014BA80->xform_0c->rotvel_d0[2], 12);
    ang.vx = sf_chupd_object_8014BA80->xform_0c->rot_c0[0] + v.vx;
    SF_CHU_WRAP(ang.vx);
    ang.vy = sf_chupd_object_8014BA80->xform_0c->rot_c0[1] + v.vy;
    SF_CHU_WRAP(ang.vy);
    ang.vz = sf_chupd_object_8014BA80->xform_0c->rot_c0[2] + v.vz;
    SF_CHU_WRAP(ang.vz);
    sf_chupd_gunpos_8014BB04.vx = sf_chupd_gunframe_8014AFC0->x_14;
    sf_chupd_gunpos_8014BB04.vy = sf_chupd_gunframe_8014AFC0->y_18;
    sf_chupd_gunpos_8014BB04.vz = sf_chupd_gunframe_8014AFC0->z_1c;
    sf_chupd_gunpos_8014BB04.vy = -sf_chupd_gunpos_8014BB04.vy;
    sf_chupd_GetFuzzyXZDistance(&sf_chupd_pos_8014BC00, &sf_chupd_ppos_8014BAD4, &d[0]);
    far = d[0] > sf_chupd_far_8014BBAC;
    facing = (sf_chupd_ppos_8014BAD4.vx - sf_chupd_pos_8014BC00.vx) * sf_chupd_dir_8014BAE4.vx
           + (sf_chupd_ppos_8014BAD4.vz - sf_chupd_pos_8014BC00.vz) * sf_chupd_dir_8014BAE4.vz >= 0;

    if (sf_chupd_facing_8014AFD2 != facing) {
        if (facing) {
            if (!sf_chupd_run_8014AFD4 && sf_chupd_mode_8014BBF4 == 1) {
                best2 = 0x7FFFFFFF;
                best = 0x7FFFFFFF;
                spot = sf_chupd_spots_8014BA70[0];
                sf_chupd_run_8014AFD4 = 1;
                sf_chupd_arrived_8014AFD5 = 0;
                sf_chupd_hover_8014AFD6 = 0;
                sf_chupd_leave_8014AFD7 = 0;
                sf_chupd_wait_8014BBEC = 0;
                for (i = 0; i < sf_chupd_nspots_8014BBE4; i++) {
                    id = sf_chupd_spots_8014BA70[i];
                    pt.vx = sf_chupd_objinfo_80115CCC[(sint16)id].t_18[0];
                    pt.vy = sf_chupd_objinfo_80115CCC[(sint16)id].t_18[1];
                    pt.vz = sf_chupd_objinfo_80115CCC[(sint16)id].t_18[2];
                    sf_chupd_GetFuzzyXZDistance(&pt, &sf_chupd_pos_8014BC00, &d[0]);
                    if (d[0] < best) {
                        spot = id;
                        best2 = best;
                        best = d[0];
                    } else if (d[0] < best2) {
                        best2 = d[0];
                    }
                }
                id = spot;
                ChopperSpotFromObject(id);
                sf_chupd_spotdir_8014BB64.vx = sf_chupd_objinfo_80115CCC[(sint16)id].m_04[0][2];
                sf_chupd_spotdir_8014BB64.vy = sf_chupd_objinfo_80115CCC[(sint16)id].m_04[1][2];
                sf_chupd_spotdir_8014BB64.vz = sf_chupd_objinfo_80115CCC[(sint16)id].m_04[2][2];
                sf_chupd_spot_8014BB54.vy = sf_chupd_cruise_8014BB9C;
                ChopperAimAtPoint((SfChopperVec12 *)&sf_chupd_spot_8014BB54);
                sf_chupd_spotid_8014BBE8 = sf_chupd_objinfo_80115CCC[id].ref_30;
            } else if (!sf_chupd_strafed_8014AFD3 && sf_chupd_mode_8014BBF4 == 2) {
                sf_chupd_object_8014BA80->flags1_01 &= 0x80;
                sf_chupd_object_8014BA80->flags1_01 |= 0x5A;
                sf_chupd_strafed_8014AFD3 = 1;
                sf_chupd_side_8014BBF8 = sf_chupd_rand() & 1;
                sf_chupd_radius_8014BB8C = d[0];
                sf_chupd_dive_8014AFD8 = sf_chupd_started_8014BBDC != 0;
            }
        }
        sf_chupd_facing_8014AFD2 = facing;
    }
    approach = sf_chupd_run_8014AFD4 && !sf_chupd_arrived_8014AFD5;
    diving = sf_chupd_dive_8014AFD8 && sf_chupd_mode_8014BBF4 == 1;

    if (!(sf_chupd_object_8014BA80->flags1_01 & 0x7F)) {
        rotDelta.vy = 0;
        if ((facing || far) && !approach) {
            sf_chupd_moving_8014BA20 = 1;
            if (facing) {
                if (far) {
                    sf_chupd_heat_8014BB84 = 0x547;
                } else {
                    sf_chupd_heat_8014BB84 = 0xAB8;
                }
            } else {
                sf_chupd_heat_8014BB84 = 0x547;
            }
            if (!sf_chupd_run_8014AFD4) {
                if (sf_chupd_song_8014BBF0 == 0x13) {
                    if (sf_chupd_heat_8014BB84 == 0x547) {
                        ChopperStopChannel13();
                    }
                } else if (sf_chupd_up_8014AFCD && sf_chupd_heat_8014BB84 == 0xAB8 && sf_chupd_mode_8014BBF4 == 0) {
                    ChopperStartGenerator13();
                }
                tmp.vx = sf_chupd_ppos_8014BAD4.vx - sf_chupd_pos_8014BC00.vx;
                tmp.vz = sf_chupd_ppos_8014BAD4.vz - sf_chupd_pos_8014BC00.vz;
                tmp.vy = sf_chupd_ppos_8014BAD4.vy - sf_chupd_pos_8014BC00.vy;
                d[1] = sf_chupd_ratan2(tmp.vx, tmp.vz);
                d[1] -= ang.vy;
                SF_CHU_WRAP(d[1]);
                x = d[1] << 12;
                turn = SF_CHU_SHR(x, 3);
                rotDelta.vy = turn;
                if (turn > 0x38E38) {
                    rotDelta.vy = 0x38E38;
                } else if (turn < -0x38E38) {
                    rotDelta.vy = -0x38E38;
                }
            }
        }
        rotDelta.vz = SF_CHU_SHR(-rotDelta.vy * 8 - (ang.vz << 12), 3);
    }

    savedPos = sf_chupd_pos_8014BC00;
    savedDir = sf_chupd_dir_8014BAE4;
    if (sf_chupd_dir_8014BAE4.vy != 0) {
        sf_chupd_dir_8014BAE4.vy = 0;
        sf_chupd_VectorNormal(&sf_chupd_dir_8014BAE4, &sf_chupd_dir_8014BAE4);
    }

    if (sf_chupd_mode_8014BBF4 == 0) {
        move.vx = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vx, sf_chupd_speed_8014BBB0);
        move.vy = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vy, sf_chupd_speed_8014BBB0);
        move.vz = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vz, sf_chupd_speed_8014BBB0);
    } else {
        if (far) {
            speed = sf_chupd_speed_8014BBB0;
            inBoxB = 0;
            inBoxA = 0;
            sf_chupd_curspd_8014BBC0 = sf_chupd_farspd_8014BBBC;
        } else if (!approach) {
            sf_chupd_IsIntersectXZPoint2UnrotBox(&sf_chupd_pos_8014BC00, sf_chupd_boxa_8014BA30, 0, &inBoxA);
            if (facing) {
                if (inBoxA) {
                    inBoxB = 0;
                    if (diving) {
                        if (sf_chupd_hover_8014AFD6 && !sf_chupd_wait_8014BBEC) {
                            if (sf_chupd_curspd_8014BBC0 > 2) {
                                sf_chupd_curspd_8014BBC0 -= 2;
                                if (sf_chupd_curspd_8014BBC0 < 2) {
                                    sf_chupd_curspd_8014BBC0 = 2;
                                }
                            }
                        } else if (sf_chupd_leave_8014AFD7) {
                            sf_chupd_curspd_8014BBC0 += 10;
                            if (sf_chupd_curspd_8014BBC0 >= sf_chupd_divespd_8014BBB4) {
                                sf_chupd_dive_8014AFD8 = 0;
                            }
                            if (sf_chupd_curspd_8014BBC0 >= sf_chupd_speed_8014BBB0) {
                                sf_chupd_curspd_8014BBC0 = sf_chupd_speed_8014BBB0;
                            }
                        }
                        speed = sf_chupd_curspd_8014BBC0;
                    } else {
                        speed = sf_chupd_curspd_8014BBC0 = sf_chupd_speed_8014BBB0;
                    }
                } else {
                    if (!diving) {
                        sf_chupd_IsIntersectXZPoint2UnrotBox(&sf_chupd_pos_8014BC00, sf_chupd_boxb_8014BA50, 0, &inBoxB);
                    } else {
                        inBoxB = 1;
                    }
                    if (!inBoxB) {
                        speed = sf_chupd_speed_8014BBB0;
                        sf_chupd_curspd_8014BBC0 = 0;
                    } else {
                        if (sf_chupd_pos_8014BC00.vy > sf_chupd_bankalt_8014BBA8) {
                            if (!diving) {
                                lim = sf_chupd_speed_8014BBB0;
                            } else {
                                lim = sf_chupd_divemax_8014BBB8;
                            }
                            sf_chupd_curspd_8014BBC0 += 2;
                            if (lim < sf_chupd_curspd_8014BBC0) {
                                sf_chupd_curspd_8014BBC0 = lim;
                            }
                        }
                        speed = sf_chupd_curspd_8014BBC0;
                    }
                }
            } else {
                inBoxB = 0;
                speed = sf_chupd_curspd_8014BBC0 = sf_chupd_speed_8014BBB0;
            }
        } else {
            speed = sf_chupd_curspd_8014BBC0 = sf_chupd_speed_8014BBB0;
        }

        if (!(sf_chupd_object_8014BA80->flags1_01 & 0x7F)) {
            if (!approach && (!sf_chupd_hover_8014AFD6 || !inBoxA)) {
                move.vx = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vx, speed);
                move.vy = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vy, speed);
                move.vz = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vz, speed);
            } else {
                if (speed != 0) {
                    ChopperAimAtPoint((SfChopperVec12 *)&sf_chupd_spot_8014BB54);
                    sf_chupd_GetFuzzyXZDistance(&sf_chupd_spot_8014BB54, &sf_chupd_pos_8014BC00, &d[0]);
                } else {
                    d[0] = 0;
                }
                if (speed < d[0]) {
                    move.vx = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vx, speed);
                    move.vy = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vy, speed);
                    move.vz = sf_chupd_FIXMul(sf_chupd_dir_8014BAE4.vz, speed);
                } else if (approach) {
                    sf_chupd_dir_8014BAE4 = sf_chupd_spotdir_8014BB64;
                    sf_chupd_curspd_8014BBC0 = 0;
                    sf_chupd_leave_8014AFD7 = 0;
                    sf_chupd_wait_8014BBEC = 0;
                    move.vx = sf_chupd_spot_8014BB54.vx - sf_chupd_pos_8014BC00.vx;
                    move.vy = sf_chupd_spot_8014BB54.vy - sf_chupd_pos_8014BC00.vy;
                    move.vz = sf_chupd_spot_8014BB54.vz - sf_chupd_pos_8014BC00.vz;
                    sf_chupd_arrived_8014AFD5 = 1;
                    sf_chupd_hover_8014AFD6 = 1;
                    sf_chupd_dive_8014AFD8 = 1;
                    sf_chupd_VectorGetAngleFromXZPlane(&sf_chupd_dir_8014BAE4, sf_chupd_object_8014BA80->xform_0c->rot_c0);
                    sf_chupd_object_8014BA80->xform_0c->rot_c0[1] = sf_chupd_ratan2(sf_chupd_dir_8014BAE4.vx, sf_chupd_dir_8014BAE4.vz);
                    sf_chupd_object_8014BA80->xform_0c->rot_c0[2] = 0;
                    ChopperSpotFromObject(sf_chupd_spotid_8014BBE8);
                    sf_chupd_spot_8014BB54.vy = sf_chupd_lowalt_8014BB98;
                    ChopperAimAtPoint((SfChopperVec12 *)&sf_chupd_spot_8014BB54);
                } else if (sf_chupd_hover_8014AFD6) {
                    if (sf_chupd_curspd_8014BBC0 != 0) {
                        sf_chupd_curspd_8014BBC0 = 0;
                        if (ChopperCheckGenerator(sf_chupd_spotid_8014BBE8)) {
                            sf_chupd_wait_8014BBEC = (sf_chupd_rand() % 2 + 1) * 40;
                            sf_chupd_hit_8014AFD1 = 1;
                        } else {
                            sf_chupd_wait_8014BBEC = 1;
                        }
                        move.vx = sf_chupd_spot_8014BB54.vx - sf_chupd_pos_8014BC00.vx;
                        move.vy = sf_chupd_spot_8014BB54.vy - sf_chupd_pos_8014BC00.vy;
                        move.vz = sf_chupd_spot_8014BB54.vz - sf_chupd_pos_8014BC00.vz;
                    } else {
                        move.vx = 0;
                        move.vy = 0;
                        move.vz = 0;
                        if (--sf_chupd_wait_8014BBEC != 0) {
                            if (sf_chupd_wait_8014BBEC % 40 == 0 && !ChopperCheckGenerator(sf_chupd_spotid_8014BBE8)) {
                                sf_chupd_wait_8014BBEC = 1;
                            }
                        } else {
                            sf_chupd_hover_8014AFD6 = 0;
                            sf_chupd_leave_8014AFD7 = 1;
                            ChopperStartGenerator13();
                        }
                    }
                }
                if (approach) {
                    rotDelta.vy = 0;
                } else if (sf_chupd_hover_8014AFD6 || sf_chupd_leave_8014AFD7) {
                    sf_chupd_dir_8014BAE4 = sf_chupd_spotdir_8014BB64;
                    sf_chupd_VectorGetAngleFromXZPlane(&savedDir, sf_chupd_object_8014BA80->xform_0c->rot_c0);
                    sf_chupd_object_8014BA80->xform_0c->rot_c0[1] = sf_chupd_ratan2(savedDir.vx, savedDir.vz);
                    sf_chupd_object_8014BA80->xform_0c->rot_c0[2] = 0;
                }
            }
        } else {
            struct SfChuVec4 rot = { 0, sf_chupd_side_8014BBF8 ? -0xB : 0xB, 0 };

            sf_chupd_heat_8014BB84 = 0x547;
            {
                sint32 lo = (sf_chupd_object_8014BA80->flags1_01 & 0x7F) - 1;
                sint32 hi = sf_chupd_object_8014BA80->flags1_01 & 0x80;
                sf_chupd_object_8014BA80->flags1_01 = hi | (lo & 0x7F);
            }
            pt.vx = sf_chupd_ppos_8014BAD4.vx;
            pt.vy = sf_chupd_cruise_8014BB9C;
            pt.vz = sf_chupd_ppos_8014BAD4.vz;
            tmp.vx = sf_chupd_pos_8014BC00.vx - sf_chupd_ppos_8014BAD4.vx;
            tmp.vy = sf_chupd_pos_8014BC00.vy - sf_chupd_cruise_8014BB9C;
            tmp.vz = sf_chupd_pos_8014BC00.vz - sf_chupd_ppos_8014BAD4.vz;
            tmp.vy = 0;
            sf_chupd_VectorNormal(&tmp, &tmp);
            sf_chupd_VectorRotateYXZ(&tmp, &rot, &tmp);
            v.vx = sf_chupd_FIXMul(tmp.vx, sf_chupd_radius_8014BB8C);
            v.vy = sf_chupd_FIXMul(tmp.vy, sf_chupd_radius_8014BB8C);
            v.vz = sf_chupd_FIXMul(tmp.vz, sf_chupd_radius_8014BB8C);
            rotDelta.vy = 0;
            v.vx = pt.vx + v.vx;
            v.vy = pt.vy + v.vy;
            v.vz = pt.vz + v.vz;
            move.vx = v.vx - sf_chupd_pos_8014BC00.vx;
            move.vy = v.vy - sf_chupd_pos_8014BC00.vy;
            move.vz = v.vz - sf_chupd_pos_8014BC00.vz;
            sf_chupd_MovementGobjLookAtPoint(sf_chupd_object_8014BA80, &pt, 0);
        }
    }

    sf_chupd_pos_8014BC00.vx += move.vx;
    sf_chupd_pos_8014BC00.vy += move.vy;
    sf_chupd_pos_8014BC00.vz += move.vz;
    sf_chupd_GetXZDistance(&sf_chupd_pos_8014BC00, &sf_chupd_ppos_8014BAD4, &dist2);

    mode = sf_chupd_mode_8014BBF4;
    if (mode == 0) {
        sf_chupd_pos_8014BC00.vy = sf_chupd_alt0_8014BB90 + dist2 / 5;
        rotDelta.vx = SF_CHU_SHR((facing ? 0x1C71C7 : -0x71C71) - ang.vx * 0x1000, 4);
    } else {
        bank = 0;
        if (inBoxA) {
            if (facing) {
                if (sf_chupd_pos_8014BC00.vy > sf_chupd_cruise_8014BB9C && !sf_chupd_up_8014AFCD) {
                    sf_chupd_up_8014AFCD = 1;
                    sf_chupd_object_8014BA80->anim_08->flags_08 &= ~8;
                }
                if (sf_chupd_pos_8014BC00.vy >= sf_chupd_lowalt_8014BB98
                    || (sf_chupd_pos_8014BC00.vy += sf_chupd_vspd_8014BBC4, sf_chupd_lowalt_8014BB98 < sf_chupd_pos_8014BC00.vy)) {
                    sf_chupd_pos_8014BC00.vy = sf_chupd_lowalt_8014BB98;
                    sf_chupd_vspd_8014BBC4 = 0;
                }
                if (diving && sf_chupd_curspd_8014BBC0 != 0) {
                    bank = 0x38E38;
                    if (!sf_chupd_hover_8014AFD6) {
                        bank = 0x1C71C7;
                    }
                }
            } else {
                sf_chupd_vspd_8014BBC4 = 0;
                sf_chupd_pos_8014BC00.vy -= 10;
            }
        } else {
            prevLight = sf_chupd_lit_8014AFCE;
            wasUp = sf_chupd_up_8014AFCD;
            if (far || (!facing && !sf_chupd_started_8014BBDC)) {
                sf_chupd_vspd_8014BBC4 = 0;
                sf_chupd_pos_8014BC00.vy = sf_chupd_cruise_8014BB9C;
            } else if (facing && inBoxB) {
                if (sf_chupd_pos_8014BC00.vy > sf_chupd_climb_8014BBA0) {
                    if (sf_chupd_pos_8014BC00.vy > sf_chupd_bankalt_8014BBA8) {
                        bank = mode != 1 ? 0x1C71C7 : 0x71C71;
                        if (mode != 1) {
                            ChopperStartGenerator13();
                        }
                    }
                    sf_chupd_vspd_8014BBC4 -= 2;
                    if (sf_chupd_vspd_8014BBC4 < 2) {
                        sf_chupd_vspd_8014BBC4 = 2;
                    }
                    {
                        /* FORCED: shaping_local - the pointer p to the chopper height only makes retail's early la a1,0x8014BC04
                           before the 0x14 step clamp; writing sf_chupd_pos_8014BC00.vy directly: 6632/6628 bytes, 1355/1657 words. */
                        sint32 *p = &sf_chupd_pos_8014BC00.vy;
                        sint32 st = sf_chupd_vspd_8014BBC4;
                        if (st > 0x14) {
                            st = 0x14;
                        }
                        *p += st;
                        if (sf_chupd_lowalt_8014BB98 < *p) {
                            *p = sf_chupd_lowalt_8014BB98;
                        }
                    }
                } else {
                    sf_chupd_vspd_8014BBC4 += 2;
                    {
                        sint32 st = sf_chupd_vspd_8014BBC4;
                        if (st > 0x14) {
                            st = 0x14;
                        }
                        sf_chupd_pos_8014BC00.vy += st;
                    }
                }
            } else {
                sf_chupd_pos_8014BC00.vy -= 0x1E;
                bank = 0xE38E3;
                if (sf_chupd_pos_8014BC00.vy < sf_chupd_cruise_8014BB9C) {
                    sf_chupd_pos_8014BC00.vy = sf_chupd_cruise_8014BB9C;
                }
            }
            sf_chupd_up_8014AFCD = sf_chupd_pos_8014BC00.vy > sf_chupd_cruise_8014BB9C;
            if (wasUp != sf_chupd_up_8014AFCD) {
                if (sf_chupd_started_8014BBDC) {
                    if (sf_chupd_up_8014AFCD) {
                        sf_chupd_object_8014BA80->anim_08->flags_08 &= ~8;
                    } else {
                        sf_chupd_object_8014BA80->anim_08->flags_08 |= 8;
                        ChopperStopChannel13();
                    }
                } else if (sf_chupd_stay_8014AFDA || sf_chupd_objectives_8011699C == 0 || !(sf_chupd_objectives_8011699C->completed_10 & 1)) {
                    sf_chupd_up_8014AFCD = 0;
                    ChopperSetObjectFlags();
                    return;
                } else if (sf_chupd_pos_8014BC00.vy == sf_chupd_cruise_8014BB9C) {
                    sf_chupd_pos_8014BC00.vy++;
                    sf_chupd_up_8014AFCD = 1;
                    sf_chupd_object_8014BA80->xform_0c->pos_40 = sf_chupd_pos_8014BC00;
                }
            }
            if (!sf_chupd_up_8014AFCD && sf_chupd_pos_8014BC00.vy > sf_chupd_cruise_8014BB9C) {
                sf_chupd_up_8014AFCD = 1;
                sf_chupd_object_8014BA80->anim_08->flags_08 &= ~8;
            }
            v.vx = sf_chupd_lightframe_8014AFBC->x_14;
            v.vy = sf_chupd_lightframe_8014AFBC->y_18;
            v.vz = sf_chupd_lightframe_8014AFBC->z_1c;
            v.vy = -v.vy;
            light = 0;
            if (sf_chupd_object_8014BA80->state_04 < 3) {
                light = v.vy >= sf_chupd_lightalt_8014BB94;
            }
            sf_chupd_lit_8014AFCE = light;
            if (prevLight != light) {
                if (sf_chupd_up_8014AFCD) {
                    sf_chupd_FlashlightOn(sf_chupd_light_8014BA84);
                } else {
                    sf_chupd_FlashlightOff(sf_chupd_light_8014BA84);
                }
            }
        }
        rotDelta.vx = SF_CHU_SHR(bank - (ang.vx << 12), 4);
    }

    move.vx = sf_chupd_pos_8014BC00.vx - savedPos.vx;
    move.vy = sf_chupd_pos_8014BC00.vy - savedPos.vy;
    move.vz = sf_chupd_pos_8014BC00.vz - savedPos.vz;
    move.vx <<= 12;
    move.vy <<= 12;
    move.vz <<= 12;
    sf_chupd_object_8014BA80->xform_0c->vel_50[0] += move.vx;
    sf_chupd_object_8014BA80->xform_0c->vel_50[1] += move.vy;
    sf_chupd_object_8014BA80->xform_0c->vel_50[2] += move.vz;
    sf_chupd_object_8014BA80->xform_0c->rotdelta_e0 = rotDelta;
    sf_chupd_gundir_8014BB24 = savedDir;
    sf_chupd_gunrot_8014BB34 = ang;
    *facingOut = facing;
#undef SF_CHU_SHR
#undef SF_CHU_WRAP
}

#else
typedef int sf_overlay_chopper_counterparts_ps1_only;
#endif

