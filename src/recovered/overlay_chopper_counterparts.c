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

#else
typedef int sf_overlay_chopper_counterparts_ps1_only;
#endif
