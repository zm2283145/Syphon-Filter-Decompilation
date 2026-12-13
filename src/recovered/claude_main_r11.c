/* Claude match-main round 11 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80065FA0: NPCDeactivate (prototype SIPHON.MAP name, npc.c; FORCED match, see the FORCED: comment at the hostage test; the existing external binding becomes this definition). Takes an active NPC out of play: clears the pop-remove id (retail also records the generator id and tick), drops it from the radar, and for generated NPCs (id >= SfHalf_801168C4) clears the object word at +0x2C and, while alive, re-arms its generator (enables a stopped one or marks it pending) and bumps the generator population; when the linked object is a class-28 (hostage) model and the NPC is dead calls sub_8008D6E8; then the prototype sequence (display cache off, movement, weapon drop, collision boxes, LOS, NPC list, fire hide, dead-body flag, hostage deactivation), the cop deactivate callback (retail drops the prototype type test), clears target bit 0, drops the player target lock and the strafe/flee ids, and returns NPCGetNumActive(). FORCED (shaping_local): the hostage test reads the 0/1 flag through an (int16_t) cast that only steers codegen (gives the retail move; best natural form 119/258). The second link lookup uses its own block-scope link variable (reusing ref shifts the registers). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/npc.c, used with the author's permission) as orientation; Copilot draft round153-npc-deactivate.c compared. PS1-only: the body builds only for PS1 matching; host builds keep their existing binding. */
#ifdef SF_PS1_MATCHING
int32_t NPCDeactivate(int32_t id)
{
    typedef struct SfNdTarget { int16_t targetId; uint16_t pad02; uint32_t flags; } SfNdTarget;
    typedef struct SfNdHealth { uint8_t pad00[8]; int16_t health; } SfNdHealth;
    typedef struct SfNdNpc { uint8_t pad00[32]; uint32_t flags; } SfNdNpc;
    typedef struct SfNdGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        void *anim;
        uint8_t pad0C[8];
        SfNdTarget *target;
        SfNdHealth *healthInfo;
        SfNdNpc *npc;
        uint8_t pad20[3];
        uint8_t flags23;
    } SfNdGobj;
    typedef struct SfNdInfo { uint32_t type; uint8_t pad04[40]; uint32_t unk2C; int32_t refId; SfNdGobj *runtime; uint8_t pad38[20]; } SfNdInfo;
    typedef struct SfNdModel { int16_t cls; uint8_t pad02[18]; } SfNdModel;
    typedef struct SfNdGen { uint16_t flags; uint8_t pad02[14]; } SfNdGen;
    typedef struct SfNdGenIndex { uint8_t index; uint8_t pad01[2]; } SfNdGenIndex;
    extern SfNdInfo *info_ __asm__("gameObjectsInfo");
    extern SfNdModel *model_ __asm__("gameObjectsModelInfo");
    extern SfNdGen *gens_ __asm__("generatorInfo");
    extern SfNdGenIndex genIndex_[] __asm__("SfData_8012D688");
    extern SfNdGobj *player_ __asm__("gObjPlayer");
    extern void (*callback_)(int16_t) __asm__("sf_npc_cop_deactivate_callback_word");
    extern int16_t NPCPopRemoveID, SfHalf_80116B44, SfNpcGenLastId;
    extern int16_t SfHalf_801168C4, SfHalf_80116ACC, SfNpcStrafeGobjId, SfInt16_801167A0;
    extern uint32_t gExeTick, SfNpcGenLastTick;
    extern int32_t gNpcAllOnRadarFlag;
    extern void InterfaceRemoveNPC(int32_t id);
    extern uint32_t NPCEnableGenerator(uint32_t index);
    extern void sub_8008D6E8(SfNdGobj *obj);
    extern void EGSDisplayHMDCache_(void *anim, int32_t on) __asm__("EGSDisplayHMDCache");
    extern void MovementRemoveGobj_(SfNdGobj *obj) __asm__("MovementRemoveGobj");
    extern void WeaponDrop_(SfNdGobj *obj, int32_t mode) __asm__("WeaponDrop");
    extern void CobjRemoveBulletCollisionBoxGobj_(SfNdGobj *obj) __asm__("CobjRemoveBulletCollisionBoxGobj");
    extern void CobjRemoveCollisionBoxGobj_(SfNdGobj *obj) __asm__("CobjRemoveCollisionBoxGobj");
    extern void NPCSetLOSFirstSeen_(SfNdGobj *obj, int32_t a, int32_t b) __asm__("NPCSetLOSFirstSeen");
    extern void NPCListDelete_(SfNdGobj *obj) __asm__("NPCListDelete");
    extern void NPCPutFireOnNPCHide_(int32_t id) __asm__("NPCPutFireOnNPCHide");
    extern void npcHostageSetActivation_(SfNdGobj *obj, int32_t on) __asm__("npcHostageSetActivation");
    extern void TargetAcquire_(SfNdGobj *obj, int32_t mode) __asm__("TargetAcquire");
    extern int32_t NPCGetNumActive(void);
    SfNdGobj *obj = info_[id].runtime;
    SfNdNpc *npc = obj->npc;
    uint32_t flags;
    int32_t ref;
    int32_t hostage;
    SfNdGobj *linked;

    if (npc->flags & 0x200) {
        if (npc != NULL) {
            if (NPCPopRemoveID == id) {
                NPCPopRemoveID = -1;
                SfNpcGenLastId = SfHalf_80116B44;
                SfNpcGenLastTick = gExeTick;
            }
            if (gNpcAllOnRadarFlag) {
                InterfaceRemoveNPC(obj->id);
            }
            if (id >= SfHalf_801168C4) {
                info_[id].unk2C = 0;
                if (obj->healthInfo->health > 0) {
                    int32_t index = genIndex_[id - SfHalf_801168C4].index;
                    SfNdGen *gen = &gens_[index];

                    if ((gen->flags & 0x7FF) == 0) {
                        if (!(gen->flags & 0x8000)) {
                            gen->flags |= 0x4000;
                        } else {
                            NPCEnableGenerator(index);
                        }
                    }
                    gen->flags = (gen->flags & 0xF800) | (((gen->flags & 0x7FF) + 1) & 0x7FF);
                }
            }
            ref = info_[obj->id].refId;
            hostage = 0;
            if (ref != -1 && ref != 666) {
                hostage = model_[info_[ref].type].cls == 28;
            }
            /* FORCED: (shaping_local) the (int16_t) cast on the 0/1 hostage flag only steers codegen: it gives the retail sltiu $5 + move $2,$5 test (int16_t/uint8_t/char/uint16_t declarations, if-assigned and ternary forms and an int16_t inline helper all give 116/259 or worse; plain int32_t gives 119/258). */
            if ((int16_t)hostage && obj->healthInfo->health <= 0) {
                sub_8008D6E8(obj);
            }
            EGSDisplayHMDCache_(obj->anim, 0);
            MovementRemoveGobj_(obj);
            WeaponDrop_(obj, 0);
            CobjRemoveBulletCollisionBoxGobj_(obj);
            if (npc->flags & 0x20000) {
                CobjRemoveCollisionBoxGobj_(obj);
                npc->flags &= ~0x20000;
            }
            NPCSetLOSFirstSeen_(obj, 0, 0);
            NPCListDelete_(obj);
            flags = npc->flags;
            npc->flags = flags & ~0x200;
            if (flags & 4) {
                NPCPutFireOnNPCHide_(id);
            }
            if (!(npc->flags & 0x20) && obj->healthInfo->health == -1) {
                obj->flags23 |= 2;
            }
            {
                int32_t link = info_[obj->id].refId;

                linked = info_[link].runtime;
                if (link >= 0 && linked != NULL && linked->npc != NULL) {
                    npcHostageSetActivation_(obj, 0);
                }
            }
            if (SfHalf_80116ACC == id) {
                SfHalf_80116ACC = -1;
            }
        }
        if (callback_ != NULL) {
            callback_(id);
        }
    }
    obj->target->flags &= ~1;
    if (id == player_->target->targetId) {
        TargetAcquire_(player_, 2);
    }
    if (obj->id == SfNpcStrafeGobjId) {
        SfNpcStrafeGobjId = -1;
    }
    if (obj->id == SfInt16_801167A0) {
        SfInt16_801167A0 = -1;
    }
    return NPCGetNumActive();
}
#endif
