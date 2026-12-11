#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x800659B8 (NPCActivate in the prototype MAP). */
int32_t NPCActivate(int32_t id)
{
    typedef struct {
        uint8_t unused00[11], runtimeFlags, unused0c[10];
        int16_t refresh;
    } Actor;
    typedef struct {
        uint8_t unused00[6];
        int16_t state;
    } Status;
    typedef struct {
        uint8_t unused00[16];
        SfOffset4 focus;
        uint32_t flags;
        uint8_t unused24[18];
        int16_t timer;
        uint8_t unused38[11], alert, unused44[3], wakeDelay, burnMode;
        uint8_t unused49[5], offset, cooldown, counter, unused51, behavior;
    } NPC;
    typedef struct {
        uint8_t flags, unused01;
        int16_t id;
        uint8_t unused04[4];
        Actor *actor;
        uint32_t unused0c;
        uint32_t *casFlags;
        uint32_t unused14;
        Status *status;
        NPC *npc;
        uint8_t unused20, fogRange;
    } Object;
    typedef struct {
        int32_t model;
        uint8_t unused04[32];
        uint32_t flags;
        uint8_t unused28[8];
        int32_t hostage;
        Object *object;
        uint8_t unused38[20];
    } ObjectInfo;
    typedef struct {
        int16_t kind;
        uint8_t unused02[18];
    } Model;
    extern ObjectInfo *infos __asm__("gameObjectsInfo");
    extern Model *models __asm__("gameObjectsModelInfo");
    extern SfOffset4 playerPosition __asm__("pcPos");
    extern int16_t level[] __asm__("gSysInfo");
    extern int16_t firstSpecial[] __asm__("gLevelSpecificNpcID");
    extern int16_t secondSpecial[] __asm__("gLevelSpecificNpcID2");
    extern uint8_t levelAlert[] __asm__("gNPCLevelAlertFlag");
    extern int16_t specialTimer __asm__("SfInt16_80116A22");
    extern int32_t showRadar __asm__("gNpcAllOnRadarFlag");
    extern int32_t playerId[] __asm__("gPlayerOffset");
    extern void MovementAddGobj(void *);
    extern void CobjAddBulletCollisionBoxGobj(void *, int32_t, int32_t, int32_t);
    extern void WeaponReplace(void *);
    extern void NPCPutFireOnNPCShow(int32_t);
    extern void SysPlayXA(int32_t, void *, int32_t);
    extern void NPCSetAwarenessLevel(void *, int32_t, int32_t, int32_t);
    extern void npcHostageSetActivation(void *, int32_t);
    extern void InterfaceAddNPC(int32_t);
    extern int32_t NPCGetNumActive(void);
    Object *obj = ((ObjectInfo *)(id * sizeof(ObjectInfo) + (uintptr_t)infos))->object;
    NPC *npc = obj->npc;

    if (!(npc->flags & 0x200) && npc) {
        if (npc->alert == 255)
            npc->alert = 0;
        EGSDisplayHMDCache((uint8_t *)obj->actor, 1);
        NPCListAdd((uint8_t *)obj);
        npc->flags |= 0x200;
        MovementAddGobj(obj);
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        WeaponReplace(obj);
        if (npc->flags & 2) {
            npc->burnMode = 2;
            NPCPutFireOnNPCShow(id);
            SysPlayXA(469, obj, 0);
            npc->behavior = 12;
        }
        if (!(npc->flags & 0x20008)) {
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 1);
            npc->flags |= 0x20000;
        }
        if (levelAlert[0] && !(((ObjectInfo *)(obj->id * sizeof(ObjectInfo) +
                                              (uintptr_t)infos))->flags & 0x300))
            NPCSetAwarenessLevel(obj, 1, 0, 0);
        obj->actor->runtimeFlags &= ~0x40;
        NPCSetLOSFirstSeen((uint8_t *)obj, 0, 0);
        npc->focus = playerPosition;
        npc->cooldown = 0;
        npc->offset = 0;
        npc->timer = 0;
        if (npc->flags & 0x400000) {
            if (obj->id == 666 || models[infos[obj->id].model].kind != 101) {
                CASRequestAction(id, 86);
            } else {
                CASRequestAction(id, 87);
                npc->flags &= ~0x400000;
            }
        } else if (obj->id != 666 && models[infos[obj->id].model].kind == 92 &&
                   (uint32_t)((uint16_t)level[0] - 11) < 2 && (obj->flags & 0x20)) {
            CASRequestAction(obj->id, 10);
        } else {
            int32_t hostage = infos[obj->id].hostage;
            Object *other = infos[hostage].object;
            if (hostage >= 0 && other && other->npc) {
                npcHostageSetActivation(obj, 1);
                if (!(*obj->casFlags & 0x100))
                    CASRequestAction(obj->id, 43);
            } else if (*obj->casFlags & 0x100) {
                CASRequestAction(id, 45);
            }
        }
        if (id == firstSpecial[0]) {
            npc->counter = 0;
            if (level[0] == 0) {
                npc->behavior = 3;
                specialTimer = 1228;
                npc->flags |= 0x08000000;
                npc->flags |= 0x20000000;
            } else if (level[0] == 3) {
                npc->behavior = 7;
                npc->flags |= 0x08000000;
                npc->flags |= 0x20000000;
            } else if (level[0] == 2) {
                npc->behavior = 8;
                npc->flags |= 0x08000000;
            } else {
                npc->behavior = 4;
                if (level[0] != 13)
                    goto registerActor;
                obj->fogRange = EGSDisplayGetFuzzyFoggedOutDistance() * 2;
            }
        } else if (id == secondSpecial[0]) {
            npc->counter = 0;
            if (level[0] == 5) {
                npc->behavior = 6;
                obj->status->state = 2400;
                npc->flags |= 0x08000000;
                npc->flags |= 0x20000000;
            } else if (level[0] == 6) {
                npc->behavior = 8;
            } else if (level[0] == 19) {
                npc->behavior = 9;
                npc->wakeDelay = 99;
            } else {
                npc->behavior = 5;
            }
        } else if (obj->id == playerId[0] || (infos[obj->id].flags & 0x4000)) {
            npc->flags |= 0x02000000;
        }
        if (level[0] == 13 && obj->npc->behavior >= 3)
            NPCSetLOSFirstSeen((uint8_t *)obj, 1, 1);
registerActor:
        obj->actor->refresh = 0;
        if (showRadar)
            InterfaceAddNPC(id);
    }
    return NPCGetNumActive();
}
#endif
