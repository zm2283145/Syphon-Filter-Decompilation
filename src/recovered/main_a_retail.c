#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/psx_inline.h"
#if defined(_MSC_VER)
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

/* SYSGameInit: retail 0x80016A58, 12 bytes; prototype 0x80016550 (SIPHON.MAP). */
void SYSGameInit(void)
{
    extern int16_t gMoveRequestCount;
    gMoveRequestCount = 0;
}

/* SYSCameraInit: retail 0x80018008, 12 bytes; prototype 0x80017C48 (SIPHON.MAP). */
void SYSCameraInit(void)
{
    extern int16_t SfCameraInitHalfword;
    SfCameraInitHalfword = 0;
}

/* LevelSetEOLCallback: retail 0x8001745C, 16 bytes; prototype 0x800171B8 (SIPHON.MAP). */
void * LevelSetEOLCallback(void * callback)
{
    extern void * SfLevelEOLCallback;
    void *previous = SfLevelEOLCallback;
    SfLevelEOLCallback = callback;
    return previous;
}

/* LevelSetObjectiveInstructionsCallback: retail 0x8001746C, 16 bytes; prototype 0x800171C8 (SIPHON.MAP). */
void * LevelSetObjectiveInstructionsCallback(void * callback)
{
    extern void * SfLevelObjectiveInstructionsCallback;
    void *previous = SfLevelObjectiveInstructionsCallback;
    SfLevelObjectiveInstructionsCallback = callback;
    return previous;
}

/* ObjectSetMovieDoneCallback: retail 0x8002A3F4, 16 bytes; prototype 0x8002B428 (SIPHON.MAP). */
void * ObjectSetMovieDoneCallback(void * callback)
{
    extern void * gObjectMovieDoneCallback;
    void *previous = gObjectMovieDoneCallback;
    gObjectMovieDoneCallback = callback;
    return previous;
}

/* ObjectSetQuipObjectCallback: retail 0x8002D2C8, 16 bytes; prototype 0x8002C7FC (SIPHON.MAP). */
void * ObjectSetQuipObjectCallback(void * callback)
{
    extern void * SfObjectQuipObjectCallback;
    void *previous = SfObjectQuipObjectCallback;
    SfObjectQuipObjectCallback = callback;
    return previous;
}

/* ObjectSetSpecialObjectCallback: retail 0x8002D2D8, 16 bytes; prototype 0x8002C80C (SIPHON.MAP). */
void * ObjectSetSpecialObjectCallback(void * callback)
{
    extern void * SfObjectSpecialObjectCallback;
    void *previous = SfObjectSpecialObjectCallback;
    SfObjectSpecialObjectCallback = callback;
    return previous;
}

/* ObjectSetSpecialAmbientCallback: retail 0x8002D2E8, 16 bytes; prototype 0x8002C81C (SIPHON.MAP). */
void * ObjectSetSpecialAmbientCallback(void * callback)
{
    extern void * SfObjectSpecialAmbientCallback;
    void *previous = SfObjectSpecialAmbientCallback;
    SfObjectSpecialAmbientCallback = callback;
    return previous;
}

/* SYSMovementInit: retail 0x800489EC, 12 bytes; prototype 0x8004954C (SIPHON.MAP). */
void SYSMovementInit(void)
{
    extern uint8_t *SfMovementInitWord;
    SfMovementInitWord = 0;
}

/* NPCDebugGetNoDamageFlag: retail 0x8005A688, 12 bytes; prototype 0x8005B914 (SIPHON.MAP). */
int32_t NPCDebugGetNoDamageFlag(void)
{
    extern int32_t SfNpcDebugNoDamageFlag;
    return SfNpcDebugNoDamageFlag == 0;
}

/* iSndExciteShootCB: retail 0x8006D37C, 12 bytes; prototype 0x8006B630 (SIPHON.MAP). */
void iSndExciteShootCB(void)
{
    extern uint8_t SfSoundExciteShootByte;
    SfSoundExciteShootByte = 0;
}

/* SfListPrependUnique: retail 0x80073B28, 80 bytes; no prototype map counterpart (authored name). */
int32_t SfListPrependUnique(void * node_view, void * head_view)
{
    typedef struct Node {
        uint8_t opaque_00[16];
        struct Node *next;
    } Node;
    Node *node = (Node *)node_view;
    Node **head = (Node **)head_view;
    Node *cursor = *head;
    while (cursor != 0) {
        if (cursor == node)
            break;
        cursor = cursor->next;
    }
    if (cursor == node)
        return 0;
    node->next = *head;
    *head = node;
    return 1;
}

/* SfSelectLinkedEntry: retail 0x8006DA20, 192 bytes; no prototype map counterpart (authored name). */
void SfSelectLinkedEntry(const void * actor_view, int32_t mode)
{
    typedef struct Entry {
        uint8_t opaque_00[20];
        uint32_t previous_14;
        uint8_t opaque_18[40];
        uint32_t current_40;
        uint8_t opaque_44[304];
        struct Entry *next;
    } Entry;
    typedef struct State {
        uint8_t opaque_00[40];
        Entry *selected;
        uint8_t opaque_2c[12];
        Entry *head;
    } State;
    typedef struct Control {
        uint8_t opaque_00[416];
        State *selection;
    } Control;
    typedef struct Actor {
        uint8_t opaque_00[12];
        Control *control;
    } Actor;
    const Actor *actor = (const Actor *)actor_view;
    Control *control;
    State *state;
    Entry *cursor;
    if (actor == 0)
        return;
    control = actor->control;
    if (control == 0)
        return;
    state = control->selection;
    if (state == 0)
        return;
    if (mode < 0) {
        int32_t best = 0x7fffffff;
        cursor = state->head;
        while (cursor != 0) {
            int32_t score = (int32_t)(cursor->current_40 - cursor->previous_14);
            if (score < best) {
                best = score;
                state->selected = cursor;
            }
            cursor = cursor->next;
        }
    } else if (mode == 0) {
        state->selected = 0;
    } else {
        int32_t ordinal = 1;
        cursor = state->head;
        while (ordinal != mode && cursor != 0) {
            ++ordinal;
            cursor = cursor->next;
        }
        state->selected = cursor;
    }
}

/* MovementGobjUpdateVelocity: retail 0x800493F0, 672 bytes; prototype 0x80049F3C (SIPHON.MAP). */
int32_t MovementGobjUpdateVelocity(const void * gobj, uint32_t first, uint32_t second)
{
    return SfVelocityStateUpdate(((const SfVelocityGobj *)gobj)->state, first, second);
}

/* GameCameraSetAction: retail 0x8001C9C8, 16 bytes; prototype 0x8001C514 (SIPHON.MAP). */
void GameCameraSetAction(int32_t action)
{
    extern int32_t SfGameCameraAction;
    SfGameCameraAction = action;
}

/* InterfaceSetAddLevelSpecificNPCCallback: retail 0x8003B020, 16 bytes; prototype 0x8003B758 (SIPHON.MAP). */
void * InterfaceSetAddLevelSpecificNPCCallback(void * callback)
{
    extern void * SfInterfaceAddLevelSpecificNPCCallback;
    void *previous = SfInterfaceAddLevelSpecificNPCCallback;
    SfInterfaceAddLevelSpecificNPCCallback = callback;
    return previous;
}

/* WeaponSetWeaponFiredCallback: retail 0x80046A54, 16 bytes; prototype 0x80047968 (SIPHON.MAP). */
void * WeaponSetWeaponFiredCallback(void * callback)
{
    extern void * SfWeaponFiredCallback;
    void *previous = SfWeaponFiredCallback;
    SfWeaponFiredCallback = callback;
    return previous;
}

/* WeaponSetTaserHitNpcCallback: retail 0x80046A64, 16 bytes; prototype 0x80047978 (SIPHON.MAP). */
void * WeaponSetTaserHitNpcCallback(void * callback)
{
    extern void * SfWeaponTaserHitNpcCallback;
    void *previous = SfWeaponTaserHitNpcCallback;
    SfWeaponTaserHitNpcCallback = callback;
    return previous;
}

/* DamageSetDamagedCallback: retail 0x800686E4, 16 bytes; prototype 0x80067A94 (SIPHON.MAP). */
void * DamageSetDamagedCallback(void * callback)
{
    extern void * SfDamageDamagedCallback;
    void *previous = SfDamageDamagedCallback;
    SfDamageDamagedCallback = callback;
    return previous;
}

/* SfObjectSetCallback8002D56C: retail 0x8002D56C, 16 bytes; no prototype map counterpart (authored name). */
void * SfObjectSetCallback8002D56C(void * callback)
{
    extern void * SfObjectCallback_80115E60;
    void *previous = SfObjectCallback_80115E60;
    SfObjectCallback_80115E60 = callback;
    return previous;
}

/* SfObjectSetCallback8002D57C: retail 0x8002D57C, 16 bytes; no prototype map counterpart (authored name). */
void * SfObjectSetCallback8002D57C(void * callback)
{
    extern void * SfObjectCallback_80115E64;
    void *previous = SfObjectCallback_80115E64;
    SfObjectCallback_80115E64 = callback;
    return previous;
}

/* JoystickSetFlightControls: retail 0x80039708, 16 bytes; prototype 0x80039DDC (SIPHON.MAP). */
void JoystickSetFlightControls(int32_t value)
{
    extern uint8_t SfJoystickFlightControls;
    SfJoystickFlightControls = (uint8_t)value;
}

/* CollisionClearFakeFaces: retail 0x80087E64, 16 bytes; prototype 0x80086BE8 (SIPHON.MAP). */
void CollisionClearFakeFaces(void)
{
    extern int32_t mCollisionFakeFacePool;
    mCollisionFakeFacePool = 0;
}

/* JoystickDeactivate: retail 0x800354E8, 20 bytes; prototype 0x800360B4 (SIPHON.MAP). */
void JoystickDeactivate(void)
{
    extern uint8_t SfJoystickDeactivated;
    SfJoystickDeactivated = 1;
}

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

/* SysSoundGetMasterVolume: retail 0x8006B854, 20 bytes; prototype 0x8006A500 (SIPHON.MAP). */
int32_t SysSoundGetMasterVolume(int32_t index)
{
    extern int8_t SfSoundMasterVolume[];
    return SfSoundMasterVolume[index];
}

/* WeaponGetDeathAction: retail 0x80046A3C, 24 bytes; prototype 0x80047950 (SIPHON.MAP). */
int32_t WeaponGetDeathAction(int32_t weapon)
{
    extern uint8_t gWeaponInfo[32];
    return *(int16_t *)&gWeaponInfo[weapon * 32 + 18];
}

/* CollisionDetectorAddToList: retail 0x8006E54C, 92 bytes; prototype 0x8006E8B4 (SIPHON.MAP). */
int32_t CollisionDetectorAddToList(void * node_view, int32_t index, void * head_view)
{
    uint8_t *node = (uint8_t *)node_view;
    uint8_t **head = (uint8_t **)head_view;
    uint8_t *previous = 0;
    int32_t count = 0;
    uint8_t *current = *head;
    while (current != 0) {
        if (count >= index && index >= 0)
            break;
        previous = current;
        current = *(uint8_t **)(current + 0x174);
        count++;
    }
    if (previous != 0)
        *(uint8_t **)(previous + 0x174) = node;
    else
        *head = node;
    *(uint8_t **)(node + 0x174) = current;
    return 1;
}

/* TextSetWindowMini: retail 0x80084D70, 96 bytes; prototype 0x80083C88 (SIPHON.MAP). */
void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    extern uint8_t SfTextWindows[];
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[16];
    } Window;
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window != 0) {
        if ((uint8_t)mini)
            window->flags |= 0x10;
        else
            window->flags &= ~0x10u;
    }
}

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

/* LevelGetPathInfo: retail 0x80017140, 104 bytes; no prototype map counterpart (authored name). */
int32_t LevelGetPathInfo(int32_t index, int32_t * first, int32_t * second)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    *second = *(int32_t *)((uint8_t *)&gameObjectsInfo[index] + 44);
    *first = *(int32_t *)((uint8_t *)&gameObjectsInfo[index] + 40);
    return 1;
}

/* CollisionDetectorRemoveFromList: retail 0x8006E5A8, 100 bytes; prototype 0x8006E910 (SIPHON.MAP). */
int32_t CollisionDetectorRemoveFromList(void * node_view, void * head_view)
{
    uint8_t *node = (uint8_t *)node_view;
    uint8_t **head = (uint8_t **)head_view;
    uint8_t *previous;
    if (*head == node) {
        *head = *(uint8_t **)(node + 0x174);
    } else {
        previous = *head;
        while (previous != 0) {
            uint8_t *next = *(uint8_t **)(previous + 0x174);
            if (next == node)
                break;
            previous = next;
        }
        if (previous == 0)
            return 0;
        *(uint8_t **)(previous + 0x174) = *(uint8_t **)(node + 0x174);
    }
    *(uint8_t **)(node + 0x174) = 0;
    return 1;
}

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

/* CASReset: retail 0x80028A98, 136 bytes; prototype 0x80029EF0 (SIPHON.MAP). */
void CASReset(int32_t index)
{
    extern uint32_t gameObjectsInfoWords[];
    uint8_t *cas = *(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + index * 76 + 52);
    uint8_t *state = *(uint8_t **)(cas + 16);
    int32_t *anim = *(int32_t **)(state + 12);
    int32_t i;
    anim[2] = -1;
    *(int16_t *)((uint8_t *)anim + 108) = 0;
    for (i = 0; i < 3; i++) {
        anim[3 + i] = 255;
        anim[6 + i] = 0;
    }
    state[8] = 1;
    state[9] = 2;
    (*(int32_t **)(cas + 16))[0] = 0;
    (*(int32_t **)(cas + 16))[1] = 0;
}

/* MovementBasicInfoUpdate: retail 0x80048354, 204 bytes; prototype 0x80048E90 (SIPHON.MAP). */
uint32_t MovementBasicInfoUpdate(uint32_t * movement, const SfOffset4 * position)
{
    *(SfOffset4 *)(movement + 16) = *position;
    movement[20] = movement[16] - movement[0];
    movement[21] = movement[17] - movement[1];
    movement[22] = movement[18] - movement[2];
    movement[20] <<= 12;
    movement[21] <<= 12;
    movement[22] <<= 12;
    *(SfOffset4 *)(movement + 24) = *(const SfOffset4 *)(movement + 20);
    movement[28] = movement[24] - movement[8];
    movement[29] = movement[25] - movement[9];
    movement[30] = movement[26] - movement[10];
    return 1;
}

/* TextSetWindowJustification: retail 0x80084CC0, 176 bytes; prototype 0x80083BD8 (SIPHON.MAP). */
void TextSetWindowJustification(uint32_t index, int32_t justification)
{
    extern uint8_t SfTextWindows[];
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[16];
    } Window;
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window != 0) {
        switch (justification) {
        case 0:
            window->flags |= 4;
            window->flags &= ~8u;
            break;
        case -1:
            window->flags &= ~4u;
            window->flags &= ~8u;
            break;
        case 1:
            window->flags &= ~4u;
            window->flags |= 8;
            break;
        }
    }
}

/* MovementGobjGetPosition: retail 0x80048210, 168 bytes; prototype 0x80048D4C (SIPHON.MAP). */
int32_t MovementGobjGetPosition(const void * gobj_view, int32_t * out)
{
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    typedef struct Frame { uint8_t opaque_00[12]; Matrix *matrix; } Frame;
    typedef struct Gobj { uint8_t opaque_00[8]; Frame *frame; SfOffset4 *position; } Gobj;
    const Gobj *gobj = (const Gobj *)gobj_view;
    if (gobj == 0)
        return 0;
    if (gobj->position == 0) {
        out[0] = gobj->frame->matrix->x;
        out[1] = gobj->frame->matrix->y;
        out[2] = gobj->frame->matrix->z;
        out[1] = -out[1];
    } else {
        *(SfOffset4 *)out = *gobj->position;
    }
    return 1;
}

/* NPCLosToPCProcess: retail 0x80063A6C, 164 bytes; prototype 0x800639F8 (SIPHON.MAP). */
int32_t NPCLosToPCProcess(int32_t self, int32_t target)
{
    extern uint32_t losSortedCount[];
    extern uint8_t *losHitsSorted[];
    uint32_t i;
    int32_t found = 0;
    for (i = 0; i < losSortedCount[0]; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t id;
        if (hit == 0)
            id = -1;
        else if (*(int32_t *)(hit + 8) == 1)
            id = *(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3ff;
        else
            id = -1;
        if (id == self)
            continue;
        if (id == target) {
            found = 1;
            break;
        }
        if (id < 0)
            return found;
    }
    return found;
}

/* SniperGetTarget: retail 0x8002FC5C, 188 bytes; prototype 0x800309F0 (SIPHON.MAP). */
void * SniperGetTarget(int32_t * out)
{
    extern uint32_t gameObjectsInfoWords[];
    extern uint8_t SfSniperData[];
    extern int32_t gLevelGameObjCountWords[];
    extern int32_t gSniperBonesHit;
    uint8_t *gobj;
    int32_t result = -1;
    if (out != 0) {
        int32_t *type = (int32_t *)(SfSniperData + 0x28);
        if (*type == 1) {
            int32_t id;
            gobj = (uint8_t *)type - 8;
            if (gobj != 0)
                id = *(uint16_t *)(*(uint8_t **)(gobj + 72) + 20) & 0x3ff;
            else
                id = -1;
            if (id >= 0 && id < gLevelGameObjCountWords[0]
                    && *(*(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + id * 76 + 52) + 34) == 2
                    && gSniperBonesHit != 0)
                result = id;
        }
        *out = result;
    }
    return SfSniperData;
}

/* InterfaceAddBomb: retail 0x8003CDCC, 188 bytes; prototype 0x8003D438 (SIPHON.MAP). */
void InterfaceAddBomb(int32_t index)
{
    extern uint32_t gameObjectsInfoWords[];
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    typedef struct Frame { uint8_t opaque_00[12]; Matrix *matrix; } Frame;
    typedef struct Gobj { uint8_t opaque_00[8]; Frame *frame; } Gobj;
    extern SfBombPosition mBombPosition;
    Gobj *gobj = *(Gobj **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + index * 76 + 52);
    mBombPosition.x = gobj->frame->matrix->x;
    mBombPosition.y = gobj->frame->matrix->y;
    mBombPosition.z = gobj->frame->matrix->z;
    mBombPosition.y = -mBombPosition.y;
    if (mBombPosition.x == 0 && mBombPosition.y == 0 && mBombPosition.z == 0)
        mBombPosition.y = 1;
    mBombPosition.index = index;
}

/* GSActivateGameObject: retail 0x8008187C, 36 bytes; prototype 0x80081124 (SIPHON.MAP). */
void GSActivateGameObject(const uint8_t * object)
{
    extern void SHReq(int32_t object_id, uint32_t active);
    SHReq(*(const int16_t *)(object + 2), 1);
}

/* GSDeactivateGameObject: retail 0x800818A0, 56 bytes; prototype 0x80081148 (SIPHON.MAP). */
void GSDeactivateGameObject(const uint8_t * object)
{
    extern void SHReq(int32_t object_id, uint32_t active);
    if (!(object[35] & 1))
        SHReq(*(const int16_t *)(object + 2), 0);
}

/* LevelRemoveContactMeiXingMsgForRadio: retail 0x80017E60, 68 bytes; prototype 0x80017A68 (SIPHON.MAP). */
void LevelRemoveContactMeiXingMsgForRadio(void)
{
    extern uint8_t gAddingObjectiveViaQuip;
    extern void StringReplaceContactMeiXingMsg(int32_t message);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t argument);
    extern void SfLevelContactDelayedCallback(void);
    StringReplaceContactMeiXingMsg(0);
    if (gAddingObjectiveViaQuip) {
        gAddingObjectiveViaQuip = 0;
        SysExeTickQueueTimer((void *)(uintptr_t)SfLevelContactDelayedCallback, 40, 0);
    }
}

/* StreamLock: retail 0x800826C0, 100 bytes; prototype 0x80081F2C (SIPHON.MAP). */
int32_t StreamLock(void)
{
    extern uint8_t gTerrainStreamPause;
    extern int32_t gSystemStateWords[];
    extern void * gStreamReqListRun;
    extern void * gStreamReqListPause;
    extern void PauseTerrainStream(void);
    if (!gTerrainStreamPause) {
        if (!(gSystemStateWords[0] == 0 ? gStreamReqListRun : gStreamReqListPause)) {
            PauseTerrainStream();
            return 1;
        }
    }
    return 0;
}

/* TextRemoveWindow: retail 0x80084BD8, 88 bytes; prototype 0x80083AF4 (SIPHON.MAP). */
uint32_t TextRemoveWindow(uint32_t index)
{
    extern uint8_t SfTextWindows[];
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[16];
    } Window;
    extern uint32_t iTextRemoveWindow(void *window);
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window != 0)
        return (uint8_t)iTextRemoveWindow(window);
    return 0;
}

/* MovementGobjTranslationInfoReset: retail 0x800484A8, 64 bytes; prototype 0x80048FE4 (SIPHON.MAP). */
int32_t MovementGobjTranslationInfoReset(const void * gobj_view, uint32_t passthrough)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoReset(movement, passthrough);
    return 1;
}

/* MovementGobjRotationInfoReset: retail 0x800484E8, 64 bytes; prototype 0x80049024 (SIPHON.MAP). */
int32_t MovementGobjRotationInfoReset(const void * gobj_view, uint32_t passthrough)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoReset(movement + 128, passthrough);
    return 1;
}

/* MovementGobjTranslationInfoUpdateCurrent: retail 0x80048528, 64 bytes; prototype 0x80049064 (SIPHON.MAP). */
int32_t MovementGobjTranslationInfoUpdateCurrent(const void * gobj_view)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdateCurrent(movement);
    return 1;
}

/* WeaponDoFiredCallback: retail 0x80046550, 52 bytes; prototype 0x80047520 (SIPHON.MAP). */
void WeaponDoFiredCallback(int16_t first, int16_t second)
{
    extern void * SfWeaponFiredCallback;
    if (SfWeaponFiredCallback != 0)
        ((void (*)(int16_t, int16_t))(uintptr_t)SfWeaponFiredCallback)(first, second);
}

/* MovementGobjRotationInfoUpdateCurrent: retail 0x80048568, 64 bytes; prototype 0x800490A4 (SIPHON.MAP). */
int32_t MovementGobjRotationInfoUpdateCurrent(const void * gobj_view)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdateCurrent(movement + 128);
    return 1;
}

/* MovementGobjTranslationInfoUpdate: retail 0x800485A8, 64 bytes; prototype 0x800490E4 (SIPHON.MAP). */
int32_t MovementGobjTranslationInfoUpdate(const void * gobj_view, const SfOffset4 * position)
{
    extern uint32_t MovementBasicInfoUpdate(uint32_t *movement, const SfOffset4 *position);
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdate((uint32_t *)(uintptr_t)(movement + 0), position);
    return 1;
}

/* MovementGobjRotationInfoUpdate: retail 0x800485E8, 64 bytes; prototype 0x80049124 (SIPHON.MAP). */
int32_t MovementGobjRotationInfoUpdate(const void * gobj_view, const SfOffset4 * position)
{
    extern uint32_t MovementBasicInfoUpdate(uint32_t *movement, const SfOffset4 *position);
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdate((uint32_t *)(uintptr_t)(movement + 128), position);
    return 1;
}

/* NPCShoot: retail 0x8005B1FC, 60 bytes; prototype 0x8005C3C8 (SIPHON.MAP). */
void NPCShoot(uint8_t * npc)
{
    extern void doShootingLogic(void *npc, int32_t flag);
    if ((*(uint32_t **)(npc + 28))[8] & 0x100)
        doShootingLogic(npc, 0);
}

/* SysSoundSetMasterVolume: retail 0x8006B824, 48 bytes; prototype 0x8006A4D0 (SIPHON.MAP). */
void SysSoundSetMasterVolume(int32_t index, int32_t volume)
{
    extern int8_t SfSoundMasterVolume[];
    extern void SetMasterVolume(int32_t index, int32_t volume);
    SfSoundMasterVolume[index] = (int8_t)volume;
    SetMasterVolume(index, (int16_t)volume);
}

/* CollisionInit: retail 0x8006E064, 32 bytes; prototype 0x8006E37C (SIPHON.MAP). */
int32_t CollisionInit(void)
{
    extern void FriendlyInit(void);
    FriendlyInit();
    return 1;
}

/* ParticleHitWallChopper: retail 0x800510E4, 32 bytes; prototype 0x80051B48 (SIPHON.MAP). */
void ParticleHitWallChopper(void * first, void * second)
{
    extern void ParticleHitSnow(void *first, void *second, int32_t mode);
    ParticleHitSnow(first, second, 0);
}

/* InterfaceCountdownAbort: retail 0x8004024C, 48 bytes; prototype 0x80040658 (SIPHON.MAP). */
void InterfaceCountdownAbort(void)
{
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownTimer;
    extern void TextRemoveString(int32_t id);
    TextRemoveString(SfCountdownTextId);
    SfCountdownTextId = 0xffff;
    SfCountdownTimer = 0;
}

/* CobjHandleHotBoxXZ: retail 0x80074D08, 76 bytes; prototype 0x8007487C (SIPHON.MAP). */
int32_t CobjHandleHotBoxXZ(uint8_t ** cobj, void * unused, uint8_t * out)
{
    extern uint8_t mFaceCollisionSectors[];
    uint8_t *box = *(uint8_t **)(*(uint8_t **)(cobj[0] + 16) + 32);
    (void)unused;
    if (box == (uint8_t *)-1)
        *out = 0;
    else
        *out = mFaceCollisionSectors[*(int16_t *)(box + 2)] != 0;
    return 1;
}

/* WindowLOSLoop: retail 0x80077FA0, 56 bytes; prototype 0x8007792C (SIPHON.MAP). */
void WindowLOSLoop(void * gobj)
{
    extern void GobjLOSLoop(void *gobj, int32_t mode, int32_t flags);
    extern void LOSVerifyHits(void *gobj);
    GobjLOSLoop(gobj, 2, 0);
    LOSVerifyHits(gobj);
}

/* NPCGetCamera: retail 0x80066EFC, 68 bytes; prototype 0x80066464 (SIPHON.MAP). */
int32_t NPCGetCamera(int32_t id)
{
    int32_t match = ObjectInvisibleMatchToRefID((int16_t)id, 119);
    int32_t result = -1;
    if (id != match)
        result = match;
    return result;
}

/* InterfaceCountdownPause: retail 0x8003FE00, 88 bytes; prototype 0x8004020C (SIPHON.MAP). */
void InterfaceCountdownPause(int32_t paused)
{
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownPaused;
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    if ((SfCountdownPaused = paused == 0) != 0 && SfCountdownTextId != 0xffff)
        SysPostMessage(15, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
}

/* iCollisionPhysicsFaceGetFrictionForceValue: retail 0x80073190, 84 bytes; prototype 0x80072CEC (SIPHON.MAP). */
int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t * face, int32_t * out)
{
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *modulus);
    int32_t modulus;
    EGSMath_VectorModulus(face + 104, &modulus);
    *out = EGSMathFIXMul(*(int32_t *)(face + 132), modulus);
    return 1;
}

/* PathObjectIsAtPoint: retail 0x80022AE8, 132 bytes; prototype 0x800247E4 (SIPHON.MAP). */
int32_t PathObjectIsAtPoint(uint8_t * gobj, int32_t point)
{
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    typedef struct Frame { uint8_t opaque_00[12]; Matrix *matrix; } Frame;
    extern void PathGetPoint(void *gobj, int32_t point, int32_t *position);
    int32_t position[3];
    int32_t target[4];
    position[0] = (*(Frame **)(gobj + 8))->matrix->x;
    position[1] = (*(Frame **)(gobj + 8))->matrix->y;
    position[2] = (*(Frame **)(gobj + 8))->matrix->z;
    position[1] = -position[1];
    PathGetPoint(gobj, point, target);
    return position[1] == target[1];
}

/* iDamageShowParticleGlassSpark: retail 0x800677E4, 104 bytes; prototype 0x80066D4C (SIPHON.MAP). */
void iDamageShowParticleGlassSpark(void * gobj, void * point, void * normal)
{
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern void ParticleHitWall(void *gobj, void *point, void *normal, uint32_t color);
    NPCSoundGobj(1, (int32_t)(uintptr_t)gobj, point, 480);
    ParticleHitWall(gobj, point, normal, 0xc0ffff);
}

/* AnimateGobjRequestShotRecoil: retail 0x8007EAA8, 144 bytes; prototype 0x8007DAA8 (SIPHON.MAP). */
void AnimateGobjRequestShotRecoil(void * gobj, uint8_t heavy)
{
    extern int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *heavy);
    extern SfAnimateRecoilEntry SfAnimateRecoilTable[];
    int32_t slot = SfAnimateGobjRecoilSlot(gobj, &heavy);
    if (slot >= 0) {
        if (heavy)
            SfAnimateRecoilTable[slot].recoil_ticks_04 = 10;
        else
            SfAnimateRecoilTable[slot].recoil_ticks_04 = 0;
        SfAnimateRecoilTable[slot].recoil_active_00 = 1;
    }
}

/* LevelLoadHMD: retail 0x800171A8, 156 bytes; prototype 0x80016E78 (SIPHON.MAP). */
void LevelLoadHMD(const char ** names, uint32_t * out, int32_t base)
{
    extern SfHogHandleView4 * gHanHogFile;
    extern SfHogHandleView4 * gHanLvlHogFile;
    SfHogHandleView4 *hog;
    int32_t i;
    if (base == 0)
        hog = gHanHogFile;
    else
        hog = gHanLvlHogFile;
    for (i = 0; names[i] != 0; i++)
        EGSHogGetBlockByName(hog, names[i], &out[base + i]);
}

/* iDestroyDirectionSprites: retail 0x80040E7C, 136 bytes; prototype 0x80041218 (SIPHON.MAP). */
void iDestroyDirectionSprites(void)
{
    extern void * gInterfaceWindow;
    extern SfSpriteRecord44 * SfDirectionSprites;
    extern SfSpriteRecord44 * SfDirectionSpritesExtra;
    int32_t i;
    for (i = 0; i < 5; i++)
        EGSDisplayDeleteSprite((void *)(gInterfaceWindow), (void *)(&SfDirectionSprites[i]));
    for (i = 0; i < 8; i++)
        EGSDisplayDeleteSprite((void *)(gInterfaceWindow), (void *)(&SfDirectionSpritesExtra[i]));
    SpriteDisposeTemporary(SfDirectionSprites);
    SfDirectionSprites = 0;
}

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

/* NPCRethinkNextPoint: retail 0x80059EC0, 140 bytes; prototype 0x8005B1E8 (SIPHON.MAP). */
void NPCRethinkNextPoint(uint8_t * npc)
{
    extern int32_t NPCPointIQ(void *npc);
    uint8_t *state = *(uint8_t **)(npc + 28);
    uint32_t flags = *(uint32_t *)(state + 32);
    if (flags & 0x408)
        return;
    if (!(flags & 0x800)) {
        int32_t point = NPCPointIQ(npc);
        uint8_t current = state[68];
        if (point == current) {
            uint8_t previous = state[67];
            state[73] = 255;
            state[67] = current;
            state[68] = previous;
            ((int32_t *)state)[0] = -((int32_t *)state)[0];
            ((int32_t *)state)[2] = -((int32_t *)state)[2];
        }
    } else {
        state[69] = 0;
    }
}

/* InterfacePlaceQuad: retail 0x8003B138, 196 bytes; prototype 0x8003B848 (SIPHON.MAP). */
void InterfacePlaceQuad(uint8_t * poly, uint32_t position, int32_t width, int32_t height)
{
    extern void * gInterfaceWindow;
    int16_t *xy = (int16_t *)&position;
    if (*(int32_t *)poly == 0)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
    *(uint32_t *)(poly + 16) = ((xy[0] - width) & 0xffff) | ((xy[1] - height) << 16);
    *(uint32_t *)(poly + 20) = ((xy[0] + width) & 0xffff) | ((xy[1] - height) << 16);
    *(uint32_t *)(poly + 24) = ((xy[0] - width) & 0xffff) | ((xy[1] + height) << 16);
    *(uint32_t *)(poly + 28) = ((xy[0] + width) & 0xffff) | ((xy[1] + height) << 16);
}

/* StreamOverlay: retail 0x8008260C, 180 bytes; prototype 0x80081E78 (SIPHON.MAP). */
int32_t StreamOverlay(const char * name, uint32_t destination, uint32_t capacity, uint32_t context, uint32_t completion)
{
    typedef struct CdFile { uint32_t position; uint32_t size; char name[16]; } CdFile;
    extern int32_t EGSFileSearchCD(void *entry, const char *name);
    extern int32_t CdPosToInt(void *position);
    extern void DataStream(uint32_t destination, int32_t sector, uint32_t sectors, uint32_t context, uint32_t completion);
    CdFile entry;
    uint32_t rounded;
    if (EGSFileSearchCD(&entry, name) == 0)
        return 0;
    rounded = entry.size;
    rounded = ((rounded + 2047u) >> 11) << 11;
    if (capacity < rounded)
        return 0;
    DataStream(destination, CdPosToInt(&entry), rounded >> 11, context, completion);
    return 1;
}

/* StreamHogBlock: retail 0x800827FC, 168 bytes; prototype 0x80082050 (SIPHON.MAP). */
int32_t StreamHogBlock(const char * name, uint32_t destination, uint32_t capacity, uint32_t context, uint32_t completion)
{
    extern void * gHogHeader;
    extern int32_t gHogPos;
    extern int32_t EGSHogGetBlockInfoFromHeader(void *header, const char *name, uint32_t *offset, uint32_t *size);
    extern void DataStream(uint32_t destination, int32_t sector, uint32_t sectors, uint32_t context, uint32_t completion);
    uint32_t offset;
    uint32_t size;
    if ((uint8_t)EGSHogGetBlockInfoFromHeader(gHogHeader, name, &offset, &size) == 0)
        return 5;
    if (capacity < size)
        return 31;
    DataStream(destination, gHogPos + (offset >> 11), size >> 11, context, completion);
    return 0;
}

/* OpenHogForStreaming: retail 0x800827A4, 88 bytes; prototype 0x80081FF8 (SIPHON.MAP). */
int32_t OpenHogForStreaming(const char * name, void * header)
{
    extern void * gHogHeader;
    extern int32_t gHogPos;
    typedef struct CdFile { uint32_t position; uint32_t size; char name[16]; } CdFile;
    extern int32_t EGSFileSearchCD(void *entry, const char *name);
    extern int32_t CdPosToInt(void *position);
    CdFile entry;
#ifdef SF_PS1_MATCHING
    /* Empty register barrier (no instructions) reproduces the original v0 result placement. */
    register int32_t status __asm__("$2");
#else
    int32_t status;
#endif
    if (EGSFileSearchCD(&entry, name) != 0) {
        gHogHeader = header;
        gHogPos = CdPosToInt(&entry);
        status = 0;
    } else
        status = 5;
#ifdef SF_PS1_MATCHING
    __asm__("" : "=r"(status) : "0"(status));
#endif
    return status;
}

/* _LOSGobj2Point: retail 0x8003AA50, 96 bytes; prototype 0x8003B188 (SIPHON.MAP). */
int32_t _LOSGobj2Point(void ** los)
{
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t _LOSPoint2Point(void *los);
    SfOffset4 point;
    uint8_t *gobj = (uint8_t *)los[2];
    if (gobj == 0 || *(void **)(gobj + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(gobj, &point);
    los[0] = &point;
    return (uint8_t)_LOSPoint2Point(los);
}

/* _LOSGobj2Gobj: retail 0x8003A9B4, 156 bytes; prototype 0x8003B0EC (SIPHON.MAP). */
int32_t _LOSGobj2Gobj(void ** los)
{
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t _LOSPoint2Point(void *los);
    SfOffset4 from;
    SfOffset4 to;
    uint8_t *source = (uint8_t *)los[2];
    uint8_t *target;
    if (source == 0 || (target = (uint8_t *)los[3]) == 0 || *(void **)(source + 8) == 0 || *(void **)(target + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(source, &from);
    LOSGetGobjLOSTestPoint(los[3], &to);
    los[0] = &from;
    los[1] = &to;
    return (uint8_t)_LOSPoint2Point(los);
}

/* GameCameraSetModeGetBehind: retail 0x8001CBD0, 148 bytes; prototype 0x8001C700 (SIPHON.MAP). */
int32_t GameCameraSetModeGetBehind(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(3, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(3, enabled);
    return 1;
}

/* GameCameraSetModeWaist: retail 0x8001CE5C, 148 bytes; prototype 0x8001C8BC (SIPHON.MAP). */
int32_t GameCameraSetModeWaist(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(6, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(6, enabled);
    return 1;
}

/* GameCameraSetModeHead: retail 0x8001CEF0, 148 bytes; prototype 0x8001C950 (SIPHON.MAP). */
int32_t GameCameraSetModeHead(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(7, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(7, enabled);
    return 1;
}

/* MovementGobjLookAtGobj: retail 0x80047F74, 68 bytes; prototype 0x80048AB0 (SIPHON.MAP). */
int32_t MovementGobjLookAtGobj(void * gobj, uint8_t * target, int32_t speed)
{
    extern int32_t MovementGobjLookAtFrame(uint8_t *gobj, int32_t *frame, int32_t speed);
    if (gobj == 0 || target == 0)
        return 0;
    MovementGobjLookAtFrame((uint8_t *)gobj, *(int32_t **)(*(uint8_t **)(target + 8) + 12), speed);
    return 1;
}

/* MovementGobjLookAtAnim: retail 0x80047FB8, 60 bytes; prototype 0x80048AF4 (SIPHON.MAP). */
int32_t MovementGobjLookAtAnim(void * gobj, uint8_t * anim, int32_t speed)
{
    extern int32_t MovementGobjLookAtFrame(uint8_t *gobj, int32_t *frame, int32_t speed);
    if (gobj == 0 || anim == 0)
        return 0;
    MovementGobjLookAtFrame((uint8_t *)gobj, *(int32_t **)(anim + 12), speed);
    return 1;
}

/* InterfaceStartCountdownAfterGameCam: retail 0x80040154, 76 bytes; prototype 0x80040560 (SIPHON.MAP). */
void InterfaceStartCountdownAfterGameCam(int16_t a, int16_t b, int32_t c)
{
    extern int32_t SfCountdownStartA;
    extern int32_t SfCountdownStartB;
    extern int32_t SfCountdownStartC;
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t argument);
    extern void GameCamCheckScriptCamDoneCallback(void *callback);
    extern void SfInterfaceCountdownStartCallback(void);
    SfCountdownStartA = a;
    SfCountdownStartB = b;
    SfCountdownStartC = c;
    SysExeTickQueueTimer((void *)(uintptr_t)GameCamCheckScriptCamDoneCallback, 20, (int32_t)(uintptr_t)SfInterfaceCountdownStartCallback);
}

/* CopyMsgToSysQueue: retail 0x80014F9C, 92 bytes; prototype 0x80014B48 (SIPHON.MAP). */
void CopyMsgToSysQueue(void * message)
{
    typedef struct Queue { int32_t count; uint8_t messages[32][28]; } Queue;
    extern Queue SfSysMessageQueue;
    extern void EGSMiscMemcpy(void *destination, void *source, int32_t words);
    EGSMiscMemcpy(SfSysMessageQueue.messages[SfSysMessageQueue.count], message, 7);
    SfSysMessageQueue.count++;
}

/* GameCamCheckScriptCamDoneCallback: retail 0x800212E4, 104 bytes; prototype 0x80022C6C (SIPHON.MAP). */
void GameCamCheckScriptCamDoneCallback(void * callback)
{
    extern int32_t gInterfaceCurrentMode[];
    extern int32_t SfScriptCamBusy;
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t argument);
    if (SfScriptCamBusy != 0 || gInterfaceCurrentMode[0] == 0 || gInterfaceCurrentMode[0] == 9)
        SysExeTickQueueTimer((void *)(uintptr_t)GameCamCheckScriptCamDoneCallback, 1, (int32_t)(uintptr_t)callback);
    else if (callback != 0)
        ((void (*)(void))(uintptr_t)callback)();
}

/* GameSysProcessMoveRequests: retail 0x80016E68, 116 bytes; prototype 0x800169C4 (SIPHON.MAP). */
void GameSysProcessMoveRequests(void)
{
    extern int16_t gMoveRequestCount;
    extern uint32_t SfMoveRequests[];
    extern void SfGameSysProcessMoveRequest(uint32_t request);
    int16_t i;
    for (i = 0; i < gMoveRequestCount; i++)
        SfGameSysProcessMoveRequest(SfMoveRequests[i]);
}

/* NPCRegPCSound: retail 0x80057FEC, 112 bytes; prototype 0x800595B0 (SIPHON.MAP). */
void NPCRegPCSound(int16_t id)
{
    extern int32_t gPlayerOffset;
    extern uint32_t gExeTick;
    extern uint8_t * gObjPlayer;
    extern void NPCSoundFromPC(int32_t sound, int32_t volume);
    if (id == gPlayerOffset && !(gExeTick & 7) && (*(uint8_t **)(gObjPlayer + 16))[8] != 2)
        NPCSoundFromPC(2, 480);
}

/* PlayerChangeSniperWpnCAS: retail 0x80027A4C, 108 bytes; prototype 0x80028F80 (SIPHON.MAP). */
void PlayerChangeSniperWpnCAS(int16_t index)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void SniperSetMode(int32_t mode);
    if (**(uint32_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52) + 16) & 0x200)
        SniperSetMode(1);
}

/* iScrimRemoveVRAMScroll: retail 0x80021FC4, 96 bytes; prototype 0x80023C14 (SIPHON.MAP). */
void iScrimRemoveVRAMScroll(void)
{
    extern SfCamera * gCamera;
    typedef struct Poly { uint8_t opaque[32]; } Poly;
    extern Poly mPMI[13];
    SfAddress display;
    int32_t i;
    CameraGetDisplay(gCamera, &display);
    for (i = 0; i < 13; i++)
        EGSDisplayDeletePoly((void *)((void *)(uintptr_t)display), (void *)(&mPMI[i]));
}

/* JoystickGobjTeleport_ByXZLookAtPoint: retail 0x8003966C, 108 bytes; prototype 0x80039D40 (SIPHON.MAP). */
void JoystickGobjTeleport_ByXZLookAtPoint(void * gobj, void * position, void * look, int32_t roll)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gCASJoystickGobjID;
    if (gobj == *(void **)((uint8_t *)&gameObjectsInfo[gCASJoystickGobjID] + 52)) {
        MovementGobjTeleport_ByXZLookAtPoint(gobj, position, look, roll);
        GameCameraRequestGetBehind();
        JoystickDirInputDeactivate(5, 0);
    }
}

/* SfSysStateIsPlaying_80016160: retail 0x80016160, 36 bytes; no prototype map counterpart (authored name). */
int32_t SfSysStateIsPlaying_80016160(void)
{
    extern int32_t gSystemState;
    int32_t state = gSystemState;
    int32_t result = 0;
    if (state != 0)
        result = !((uint32_t)(state - 5) < 2);
    return result;
}

/* SfWeaponPlayerValue_800456AC: retail 0x800456AC, 36 bytes; no prototype map counterpart (authored name). */
int32_t SfWeaponPlayerValue_800456AC(void * gobj)
{
    extern uint8_t * gObjPlayer;
    extern int32_t SfPlayerWeaponValue;
    if (gobj != gObjPlayer)
        return 0;
    return SfPlayerWeaponValue;
}

/* InterfaceViralRadarInit: retail 0x8003CD50, 124 bytes; prototype 0x8003D3BC (SIPHON.MAP). */
void InterfaceViralRadarInit(void)
{
    extern void * gInterfaceWindow;
    extern int32_t SfViralRadarOn;
    extern SfBombPoly mBombPoly;
    SfBombPoly *poly = &mBombPoly;
    EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)poly, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    poly->tag = 0;
    mBombPoly.code = 2;
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
    SfViralRadarOn = 1;
}

/* GameCameraSetScrimOnFlag: retail 0x80022024, 176 bytes; prototype 0x80023C74 (SIPHON.MAP). */
void GameCameraSetScrimOnFlag(uint8_t on)
{
    extern uint8_t * gLevData;
    typedef struct Scrim { uint32_t anim; int32_t state; int8_t flag; } Scrim;
    extern Scrim SfScrimState;
    extern int32_t GSDeleteAnim(uint32_t animation);
    if (SfScrimState.flag == -1)
        return;
    SfScrimState.flag = on;
    if (on) {
        GSAddAnim(SfScrimState.anim);
        if (*(int16_t *)(gLevData + 84))
            SfScrimState.state = -1;
    } else {
        GSDeleteAnim(SfScrimState.anim);
        if (SfScrimState.state > 0)
            iScrimRemoveVRAMScroll();
        SfScrimState.state = 0;
    }
}

/* InterfaceStartCountdown: retail 0x800401A0, 172 bytes; prototype 0x800405AC (SIPHON.MAP). */
void InterfaceStartCountdown(int16_t seconds, int16_t step, int32_t callback)
{
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownTimer;
    extern int32_t SfCountdownStep;
    extern int32_t SfCountdownCallback;
    extern int32_t SfCountdownState;
    extern char SfCountdownText[];
    extern char *gCountdownFmt[];
    extern int32_t TextAddPersistentString(void *font, void *text, int32_t y, int32_t x);
    extern void TextSetStringJustification(int32_t id, int32_t justification);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void InterfaceCountdownDisplay(void);
    SfCountdownCallback = callback;
    SfCountdownTimer = seconds * 20;
    SfCountdownStep = step * 20;
    SfCountdownTextId = (uint16_t)TextAddPersistentString(gCountdownFmt[0], SfCountdownText, -153, 50);
    TextSetStringJustification(SfCountdownTextId, 0);
    SysPostMessage(15, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
    InterfaceCountdownDisplay();
    SfCountdownState = 5;
}

/* MovementGobjSetOrientation: retail 0x80047EC8, 172 bytes; prototype 0x80048A04 (SIPHON.MAP). */
int32_t MovementGobjSetOrientation(uint8_t * gobj, SfOffset4 * direction, int32_t roll)
{
    extern void EGSFrameSetOrientation(void *frame, int32_t mode, void *direction, int32_t roll);
    uint8_t *movement;
    if (gobj == 0)
        return 0;
    movement = *(uint8_t **)(gobj + 12);
    if (movement == 0) {
        EGSFrameSetOrientation(*(void **)(*(uint8_t **)(gobj + 8) + 12), 0, direction, roll);
    } else {
        EGSGeometryFIX_VectorGetAngleFromXZPlane(direction, (uint32_t *)(movement + 192));
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2((int32_t)direction->word[0], (int32_t)direction->word[2]);
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = roll;
    }
    return 1;
}

/* DamageShowObjectBulletHole: retail 0x80069BF8, 184 bytes; prototype 0x80068DFC (SIPHON.MAP). */
void DamageShowObjectBulletHole(int16_t index, void * point, void * normal)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void EGSDisplayRegisterDamage(void *point, void *normal, void *damage, void *texture, void *object);
    extern uint8_t SfBulletHoleDamage[16];
    uint8_t *object = *(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52);
    if (object[32] & 0x80) {
        void *texture = BulletTextureGet((uint32_t)*(int16_t *)(*(uint8_t **)(object + 24) + 2));
        if (texture != 0 && object[34] != 2)
            EGSDisplayRegisterDamage(point, normal, SfBulletHoleDamage, texture, object);
    }
}

/* NPCPutFireOnNPCHide: retail 0x80058B28, 152 bytes; prototype 0x80059F70 (SIPHON.MAP). */
void NPCPutFireOnNPCHide(int32_t index)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void ParticleNPCFireHide(int32_t id);
    uint8_t *npc = *(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52);
    int32_t i;
    uint8_t *state;
    for (i = 0; i < 4; i++)
        ParticleNPCFireHide((int16_t)(*(uint16_t *)(npc + 2) | (i << 12)));
    state = *(uint8_t **)(npc + 28);
    if (state != 0)
        *(uint32_t *)(state + 32) &= ~4u;
}

/* LOSGetGobjLOSTestPoint: retail 0x8003A2A8, 288 bytes; prototype 0x8003A980 (SIPHON.MAP). */
void LOSGetGobjLOSTestPoint(void * gobj_view, void * point)
{
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    uint8_t *gobj = (uint8_t *)gobj_view;
    int32_t *out = (int32_t *)point;
    uint8_t *frame;
    if ((uint8_t)(gobj[34] - 1) < 2 && (*(uint32_t *)(*(uint8_t **)((frame = *(uint8_t **)(gobj + 8)) + 16) + 40) & 0x400000)
            && !(frame[8] & 0x10) && *(void **)(gobj + 12) != 0) {
        out[0] = (**(Matrix ***)(frame + 24))->x;
        out[1] = (**(Matrix ***)(*(uint8_t **)(gobj + 8) + 24))->y;
        out[2] = (**(Matrix ***)(*(uint8_t **)(gobj + 8) + 24))->z;
        out[1] = -out[1] - 8;
    } else {
        out[0] = (*(Matrix **)(*(uint8_t **)(gobj + 8) + 12))->x;
        out[1] = (*(Matrix **)(*(uint8_t **)(gobj + 8) + 12))->y;
        out[2] = (*(Matrix **)(*(uint8_t **)(gobj + 8) + 12))->z;
        out[1] = -out[1];
    }
}

/* PlayerCASInit: retail 0x80023214, 204 bytes; prototype 0x80024F10 (SIPHON.MAP). */
void PlayerCASInit(uint8_t * gobj, int32_t mode)
{
    extern void CASInit(int32_t id, void *table, void *state, int32_t count);
    extern uint8_t gActionInfo[16];
    extern uint8_t gCASAnimInfo[16];
    if (*(void **)(gobj + 16) == 0)
        CASInit(*(int16_t *)(gobj + 2), gActionInfo, gCASAnimInfo, 20);
    else
        CASReset(*(int16_t *)(gobj + 2));
    (*(uint8_t **)(gobj + 16))[8] = 1;
    if (mode == 2)
        (*(uint8_t **)(gobj + 16))[9] = 3;
    else if (mode == 1)
        (*(uint8_t **)(gobj + 16))[9] = 2;
    else if (mode == 0)
        (*(uint8_t **)(gobj + 16))[9] = 1;
    else if (mode == 4)
        (*(uint8_t **)(gobj + 16))[9] = 4;
}

/* LevelGetGameObjectStartPosition: retail 0x800170D8, 104 bytes; prototype 0x80016DA8 (SIPHON.MAP). */
int32_t LevelGetGameObjectStartPosition(int32_t index, int32_t * out)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    int32_t *start;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    start = (int32_t *)((uintptr_t)(index * 76) + (uintptr_t)gameObjectsInfo + 0x18);
    out[0] = start[0];
    out[1] = start[1];
    out[2] = start[2];
    return 1;
}

/* getPointActionLink: retail 0x8005B3A4, 148 bytes; prototype 0x8005C570 (SIPHON.MAP). */
int32_t getPointActionLink(uint8_t * points, uint8_t * npc)
{
    uint8_t *point = (uint8_t *)((uintptr_t)((*(uint8_t **)(npc + 28))[67] * 12) + (uintptr_t)points);
    int32_t i, link, found = -1, last = -1;
    for (i = 0; i < 3; i++) {
        link = (int8_t)point[8 + i];
        if (link >= 0) {
            last = link;
            if (((*(uint16_t *)(points + link * 12 + 6) & 0xf00) >> 8) == 1) {
                found = link;
                break;
            }
        }
    }
    if (found < 0)
        found = last;
    return found;
}

/* ObjectSetLights: retail 0x8002BCBC, 260 bytes; prototype 0x8002BEFC (SIPHON.MAP). */
void ObjectSetLights(int32_t state)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    extern SfLevelModelRecord20 * gameObjectsModelInfo;
    extern void ObjectSetLightState(void *object, int32_t state);
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        SfLevelObjectRecord76 *record = (SfLevelObjectRecord76 *)((uintptr_t)(i * 76) + (uintptr_t)gameObjectsInfo);
        uint8_t *object = *(uint8_t **)((uint8_t *)record + 52);
        uint16_t model;
        if (i == 666)
            model = 666;
        else
            model = gameObjectsModelInfo[record->definition_00].class_00;
        if (object != 0 && *(int16_t *)(*(uint8_t **)(object + 24) + 8) > 0 && object[34] == 4
                && (int16_t)model != 20 && (int16_t)model != 40 && (int16_t)model != 109 && (int16_t)model != 52)
            ObjectSetLightState(object, state);
    }
}

/* LOSOverride: retail 0x800628C8, 80 bytes; prototype 0x80062B90 (SIPHON.MAP). */
void LOSOverride(int32_t * vector)
{
    extern int32_t mLosOverride[];
    if (vector != 0) {
        int32_t z;
        mLosOverride[0] = vector[0];
        mLosOverride[1] = vector[1];
        z = vector[2];
        mLosOverride[3] = 1;
        mLosOverride[2] = z;
    } else {
        mLosOverride[3] = 0;
    }
}

/* _LOSPointAlongDirection: retail 0x8003A7FC, 192 bytes; prototype 0x8003AF34 (SIPHON.MAP). */
int32_t _LOSPointAlongDirection(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; void *target; int32_t *direction; void *opaque_14; int32_t distance; } Los;
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    int32_t end[3];
    int32_t delta[3];
    int32_t *p = delta;
    p[0] = EGSMathFIXMul(los->direction[0], los->distance);
    p[1] = EGSMathFIXMul(los->direction[1], los->distance);
    p[2] = EGSMathFIXMul(los->direction[2], los->distance);
    end[0] = los->from[0] + delta[0];
    end[1] = los->from[1] + delta[1];
    end[2] = los->from[2] + delta[2];
    los->to = end;
    return (uint8_t)_LOSPoint2Point(los);
}

/* _LOSGobjAlongDirection: retail 0x8003AAB0, 216 bytes; prototype 0x8003B1E8 (SIPHON.MAP). */
int32_t _LOSGobjAlongDirection(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; void *target; int32_t *direction; void *opaque_14; int32_t distance; } Los;
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    SfOffset4 start;
    SfOffset4 end;
    int32_t delta[3];
    int32_t *p;
    uint8_t *gobj = (uint8_t *)los->source;
    if (gobj == 0 || *(void **)(gobj + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(gobj, &start);
    p = delta;
    p[0] = EGSMathFIXMul(los->direction[0], los->distance);
    p[1] = EGSMathFIXMul(los->direction[1], los->distance);
    p[2] = EGSMathFIXMul(los->direction[2], los->distance);
    end.word[0] = start.word[0] + delta[0];
    end.word[1] = start.word[1] + delta[1];
    end.word[2] = start.word[2] + delta[2];
    los->from = (int32_t *)&start;
    los->to = (int32_t *)&end;
    return (uint8_t)_LOSPoint2Point(los);
}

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

/* doPointAction: retail 0x8005C96C, 120 bytes; prototype 0x8005D960 (SIPHON.MAP). */
void doPointAction(int16_t * npc, int32_t index)
{
    typedef struct NPCAction { int16_t action; int16_t pad; void (*callback)(int16_t *npc); int32_t unused; } NPCAction;
    extern NPCAction NPCActionData[];
    extern void CASRequestAction(int32_t id, int32_t action);
    if (NPCActionData[index].action)
        CASRequestAction(npc[1], NPCActionData[index].action);
    if (NPCActionData[index].callback)
        NPCActionData[index].callback(npc);
}

/* DeactivateSector: retail 0x80081CB4, 264 bytes; prototype 0x8008155C (SIPHON.MAP). */
void DeactivateSector(int32_t index)
{
    extern uint8_t *gTerrSector;
    extern uint8_t *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    extern int32_t gTUTime;
    extern int32_t gTerrainCacheInactiveBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    typedef struct TerrainBlock { int32_t opaque_00; uint8_t *sector; int32_t opaque_08; int32_t owner; int32_t time; } TerrainBlock;
    extern int32_t GSDeleteAnim(uint32_t animation);
    uint8_t *sector = *(uint8_t **)(gTerrSector + index * 60);
    int32_t i;
    uint8_t *frame;
    int32_t flags;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        TerrainBlock *block = &((TerrainBlock *)gTerrainCache)[i];
        if (block->sector == sector) {
            if (block->time == 0) {
                block->time = gTUTime;
                gTerrainCacheInactiveBlocks++;
            } else if (block->time < 0) {
                block->sector = 0;
                block->owner = -1;
                block->time = 1;
                gTerrainCacheInactiveBlocks++;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    FlushStreamRequests(index);
    frame = *(uint8_t **)(sector + 16);
    flags = *(int32_t *)(frame + 32);
    if ((flags >> 24) == -128)
        *(int32_t *)(frame + 32) = flags & 0x7fffffff;
    GSDeleteAnim((uint32_t)(uintptr_t)sector);
}

/* MovementGobjLookAtPoint: retail 0x80048108, 264 bytes; prototype 0x80048C44 (SIPHON.MAP). */
int32_t MovementGobjLookAtPoint(uint8_t * gobj, int32_t * point, int32_t speed)
{
    SfOffset4 position;
    SfOffset4 delta;
    uint8_t *movement;
    if (gobj == 0)
        return 0;
    movement = *(uint8_t **)(gobj + 12);
    if (movement == 0) {
        EGSFrameLookAtPoint(*(void **)(*(uint8_t **)(gobj + 8) + 12), (void *)0, point, (void *)(uintptr_t)speed);
    } else {
    position = *(SfOffset4 *)movement;
    delta.word[0] = point[0] - position.word[0];
    delta.word[1] = point[1] - position.word[1];
    delta.word[2] = point[2] - position.word[2];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&delta, (uint32_t *)(*(uint8_t **)(gobj + 12) + 192));
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2(delta.word[0], delta.word[2]);
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = speed;
    }
    return 1;
}

/* SetupMultiTextures: retail 0x80039E38, 296 bytes; prototype 0x8003A510 (SIPHON.MAP). */
uint8_t SetupMultiTextures(void * archive, int16_t count, void * list)
{
    typedef struct TextureSet { int16_t count; int16_t pad; uint8_t **names; SfSpriteRecord44 *sprites; } TextureSet;
    TextureSet *set = (TextureSet *)list;
    uint8_t ok = 1;
    int32_t i, j, n;
    for (j = 0; j < count; j++) {
        n = set[j].count;
        for (i = 0; i < n; i++) {
            TextureSet *entry = &set[j];
            if (*entry->names[i] != 0) {
                ok = (uint8_t)SpriteInitTextureRam((uint32_t)(uintptr_t)archive, (uint32_t)(uintptr_t)entry->names[i], &entry->sprites[i]);
                if (ok) {
                    if (EGSTextureLoad((uint8_t *)&entry->sprites[i]))
                        ok = 0;
                }
            }
        }
    }
    return ok;
}

/* MovementGobjLookAtFrame: retail 0x80047FF4, 276 bytes; prototype 0x80048B30 (SIPHON.MAP). */
int32_t MovementGobjLookAtFrame(uint8_t * gobj, int32_t * frame, int32_t speed)
{
    SfOffset4 position;
    SfOffset4 target;
    SfOffset4 delta;
    uint8_t *movement;
    if (gobj == 0 || frame == 0)
        return 0;
    movement = *(uint8_t **)(gobj + 12);
    if (movement == 0) {
        EGSFrameLookAt(*(void **)(*(uint8_t **)(gobj + 8) + 12), frame, (void *)(uintptr_t)speed);
    } else {
    position = *(SfOffset4 *)movement;
    target.word[0] = frame[5];
    target.word[1] = frame[6];
    target.word[2] = frame[7];
    target.word[1] = (uint32_t)-(int32_t)target.word[1];
    delta.word[0] = target.word[0] - position.word[0];
    delta.word[1] = target.word[1] - position.word[1];
    delta.word[2] = target.word[2] - position.word[2];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&delta, (uint32_t *)(*(uint8_t **)(gobj + 12) + 192));
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2(delta.word[0], delta.word[2]);
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = speed;
    }
    return 1;
}

/* InterfaceSetChasePointerTarget: retail 0x8003FC44, 144 bytes; prototype 0x80040048 (SIPHON.MAP). */
void InterfaceSetChasePointerTarget(int32_t * target)
{
    extern void * gInterfaceWindow;
    typedef SfMainAChase Chase;
    extern Chase SfInterfaceChasePointer;
    {
        Chase *chase = &SfInterfaceChasePointer;
        chase->x = target[0];
        chase->y = target[1];
        chase->z = target[2];
    }
    if (SfInterfaceChasePointer.x == 0 && SfInterfaceChasePointer.y == 0 && SfInterfaceChasePointer.z == 0)
        SfInterfaceChasePointer.y = 1;
    if (SfInterfaceChasePointer.poly_tag == 0 && SF_RADAR_ENABLED)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(&SfInterfaceChasePointer.poly_tag));
}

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

/* ObjectMatchToRefIDByCatID: retail 0x8002A784, 268 bytes; prototype 0x8002B7A4 (SIPHON.MAP). */
uint8_t * ObjectMatchToRefIDByCatID(int16_t ref, int16_t category)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
    int32_t i;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[_i] + 52); \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
#else
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) \
    (*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) == 0 || \
     *(int32_t *)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) + 8) == 0)
#endif
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!SF_LEVEL_OBJECT_GOBJ_INACTIVE(i)) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[i] + 52);
            if (gobj != 0 && category == gobj[34] && *(int32_t *)((uint8_t *)&gameObjectsInfo[i] + 48) == ref)
                return gobj;
        }
    }
#undef SF_LEVEL_OBJECT_GOBJ_INACTIVE
    return *(uint8_t **)((uint8_t *)&gameObjectsInfo[ref] + 52);
}

/* CASRequestAction: retail 0x80028F3C, 240 bytes; prototype 0x8002A394 (SIPHON.MAP). */
void CASRequestAction(int32_t id, int32_t action)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern uint32_t mCASGobjList[];
    extern int16_t mCASDelayGobjID;
    extern uint32_t mCASDelayTime;
    extern uint32_t mCASDelayStartTime;
    extern uint32_t gSystemTick[];
    extern uint32_t iCASRequest(uint8_t *request, int32_t action);
    SF_FAR_ALIAS(SfLevelObjectRecord76 *, records, gameObjectsInfo);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&(*records)[id] + 52);
    uint8_t *request = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 12);
    if (!action)
        return;
    if (mCASDelayTime && mCASDelayGobjID == *(int16_t *)(gobj + 2)) {
        if (mCASDelayTime < gSystemTick[0] - mCASDelayStartTime) {
            mCASDelayTime = 0;
            mCASDelayStartTime = 0;
        }
        return;
    }
    if ((uint8_t)iCASRequest(request, action)) {
        if (!(uint8_t)EGSListFind(mCASGobjList, 0, (uint32_t)(uintptr_t)gobj))
        {
            SF_FAR_ALIAS(uint32_t, list, mCASGobjList);
            EGSListAdd(list, (uint32_t)(uintptr_t)gobj);
        }
    }
}

/* CASRequestDelay: retail 0x8002902C, 28 bytes; prototype 0x8002A484 (SIPHON.MAP). */
void CASRequestDelay(int16_t id, uint32_t time)
{
    extern int16_t mCASDelayGobjID;
    extern uint32_t mCASDelayTime;
    extern uint32_t mCASDelayStartTime;
    extern uint32_t gSystemTick[];
    mCASDelayGobjID = id;
    mCASDelayTime = time;
    mCASDelayStartTime = gSystemTick[0];
}

/* PlayerConfirmOrders: retail 0x80027D3C, 104 bytes; prototype 0x800291E4 (SIPHON.MAP). */
void PlayerConfirmOrders(void)
{
    extern int32_t gPlayerOffset;
    extern uint8_t gPlayerRadioFlag;
    extern uint8_t SfConfirmOrdersXAList[];
    extern void SysStopXA(void);
    extern void SysSoundPlayRandXA(void *list);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    SysStopXA();
    SysSoundPlayRandXA(SfConfirmOrdersXAList);
    if (gPlayerRadioFlag)
        SysPostMessage(44, 4, gPlayerOffset, gPlayerOffset, 0, 0, 0, 0);
}

/* PlayerFailMission: retail 0x80027DA4, 40 bytes; prototype 0x8002924C (SIPHON.MAP). */
void PlayerFailMission(void)
{
    extern uint8_t SfFailMissionXAList[];
    extern void SysSoundPlayRandXA(void *list);
    SysSoundPlayRandXA(SfFailMissionXAList);
}

/* WeaponPlayReloadSndCASAnimCB: retail 0x80046468, 232 bytes; prototype 0x80047438 (SIPHON.MAP). */
void WeaponPlayReloadSndCASAnimCB(int16_t id, int32_t unused, int32_t empty)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    SF_FAR_ALIAS(SfLevelObjectRecord76 *, records, gameObjectsInfo);
    SF_FAR_ALIAS(int32_t, player, gPlayerOffset);
    SF_NEAR_ALIAS(int32_t, weapon, gCurrentWeapon);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&(*records)[id] + 52);
    int32_t type;
    (void)unused;
    if (*(int16_t *)(gobj + 2) != *player) {
        uint8_t *record = (uint8_t *)((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)*records);
        type = record[36];
        if (type == 0) {
            uint32_t bits = *(uint32_t *)(record + 36) & 0x3000;
            if (bits != 0x1000)
                type = bits == 0x2000 ? 20 : 0;
            else
                type = 19;
        }
    } else {
        type = SF_NEAR(weapon);
    }
    if (type == 6 || type == 7) {
        if (empty)
            return;
        SysPlaySong(1, 14, gobj, 0);
    } else {
        SysPlaySong(1, 19, gobj, 0);
    }
}

/* NPCGetGrenadeLink: retail 0x8005BA6C, 264 bytes; prototype 0x8005CA3C (SIPHON.MAP). */
int32_t NPCGetGrenadeLink(uint8_t * npc)
{
    extern uint8_t * pathInfo;
    extern int32_t pcPos[4];
    extern int32_t grenadePos[4];
    typedef struct PathPoint { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad; } PathPoint;
    uint8_t *ai = *(uint8_t **)(npc + 28);
    int32_t result = -1;
    int32_t i;
    for (i = 0; i < 3; i++) {
        int32_t link = i[((PathPoint *)pathInfo)[ai[67]].links];
        if (link >= 0 && ((((PathPoint *)pathInfo)[link].flags & 0xf00) >> 8) == 1) {
            int32_t dist;
            grenadePos[0] = ((PathPoint *)pathInfo)[link].x;
            grenadePos[1] = ((PathPoint *)pathInfo)[link].y;
            grenadePos[2] = ((PathPoint *)pathInfo)[link].z;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)pcPos, (uint32_t)(uintptr_t)grenadePos, (uint32_t)(uintptr_t)&dist);
            if (dist < 768) {
                result = link;
                break;
            }
        }
    }
    return result;
}

/* SysUnhalt: retail 0x80016220, 44 bytes; prototype 0x80015DA0 (SIPHON.MAP). */
void SysUnhalt(void)
{
    extern uint8_t gSysHaltState;
    extern void UnpauseTerrainStream(void);
    extern void SysStatePop(void);
    UnpauseTerrainStream();
    SysStatePop();
    gSysHaltState = 0;
}

/* SysGetMovieStatus: retail 0x8001624C, 16 bytes; prototype 0x80015DCC (SIPHON.MAP). */
uint8_t SysGetMovieStatus(void)
{
    extern uint8_t SfMovieStatus;
    return SfMovieStatus;
}

/* DataStreamCallback: retail 0x8008250C, 92 bytes; prototype 0x80081D78 (SIPHON.MAP). */
void DataStreamCallback(uint32_t * request)
{
    extern char tcOverlay[];
    void (*callback)(uint32_t) = (void (*)(uint32_t))(uintptr_t)request[5];
    if (callback != 0)
        callback(request[6]);
    if ((request[6] >> 24) == 0xFF)
        tcOverlay[0] = (char)request[6];
}

/* DataStream: retail 0x80082568, 164 bytes; prototype 0x80081DD4 (SIPHON.MAP). */
void DataStream(uint32_t destination, int32_t sector, uint32_t sectors, uint32_t context, uint32_t completion)
{
    extern uint32_t gCurrentStreamReq;
    extern const char SfStreamSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    extern uint32_t *StreamRequest(uint32_t destination, int32_t sector, uint32_t sectors, int32_t flags, void *callback, uint32_t context);
    extern void DataStreamCallback(uint32_t *request);
    if (gCurrentStreamReq == 0xCACACACA)
        EGSDebugAssert(1, 0, SfStreamSourceFile, 138);
    StreamRequest(destination, sector, sectors, 0, (void *)DataStreamCallback, context)[5] = completion;
}

/* ObjectRemoveAndIgnoreBulletHoles: retail 0x8002A404, 52 bytes; prototype 0x8002B438 (SIPHON.MAP). */
void ObjectRemoveAndIgnoreBulletHoles(uint8_t * object)
{
    extern void EGSDisplayRemoveDamage(void *object);
    if (object[32] & 0x80) {
        object[32] &= 0x7f;
        EGSDisplayRemoveDamage(object);
    }
}

/* ObjectReplaceSector: retail 0x8002A438, 240 bytes; prototype 0x8002B46C (SIPHON.MAP). */
void ObjectReplaceSector(uint8_t * object)
{
    extern uint8_t * gLevData;
    extern int16_t gGabeSector;
    extern uint8_t * objActivationList;
    typedef struct ActivationList { int32_t count; uint8_t **objects; } ActivationList;
    extern int32_t TerrainGetOriginalId(int32_t sector);
    extern void TerrainReplaceSector(int32_t sector, int32_t id);
    uint8_t *sectors = gLevData + 108;
    int32_t j = 0;
    int32_t sector;
    do {
        sector = *(gGabeSector * 15 + sectors + j + 36);
        if (sector != 254) {
            ActivationList *list;
            int32_t i;
            if (sector == 255)
                sector = gGabeSector;
            list = &((ActivationList *)objActivationList)[sector];
            for (i = 0; i < list->count; i++) {
                if (object == *(uint8_t **)(list->objects[i] + 52)) {
                    TerrainReplaceSector(sector, TerrainGetOriginalId(sector) + 1);
                    return;
                }
            }
        }
        j++;
    } while (sector != gGabeSector);
}

/* SysSoundSetShootingExciteLevel: retail 0x8006D388, 52 bytes; prototype 0x8006B63C (SIPHON.MAP). */
void SysSoundSetShootingExciteLevel(void)
{
    extern uint8_t SfSoundExciteShootByte;
    extern void iSndExciteShootCB(void);
    SfSoundExciteShootByte = 1;
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndExciteShootCB, 10, 0);
}

/* SysSoundSetChaseExciteLevel: retail 0x8006D3BC, 12 bytes; prototype 0x8006B670 (SIPHON.MAP). */
void SysSoundSetChaseExciteLevel(int32_t level)
{
    extern int32_t SfSoundExciteChaseLevel;
    SfSoundExciteChaseLevel = level;
}

/* SfSoundPlayExciteSong: retail 0x8006D3C8, 44 bytes; no prototype map counterpart (authored name). */
void SfSoundPlayExciteSong(void)
{
    extern int32_t SfSoundExciteSongChannel;
    extern int32_t SfSoundExciteSongId;
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    SysPlaySong(SfSoundExciteSongChannel, SfSoundExciteSongId, 0, 0);
}

/* SfSoundRequestExcite: retail 0x8006D3F4, 20 bytes; no prototype map counterpart (authored name). */
void SfSoundRequestExcite(void)
{
    extern uint8_t SfSoundExciteRequest;
    SfSoundExciteRequest = 1;
}

/* TerrainReplaceSector: retail 0x80081F6C, 216 bytes; prototype 0x80081824 (SIPHON.MAP). */
void TerrainReplaceSector(int32_t sector, int32_t id)
{
    extern uint8_t * objActivationList;
    extern uint8_t * gSectorMap;
    extern uint8_t * generatorActivationList;
    typedef struct SectorMap { int32_t opaque_00; uint8_t opaque_04[5]; uint8_t id; uint8_t opaque_0a[2]; int32_t opaque_0c; } SectorMap;
    typedef struct ActivationList { int32_t count; uint8_t **objects; } ActivationList;
    extern void DeactivateSector(int32_t index);
    extern void FlushSectorFromCache(int32_t index);
    extern void ActivateSector(int32_t index, uint8_t kind);
    DeactivateSector(sector);
    FlushSectorFromCache(sector);
    ((SectorMap *)gSectorMap)[sector] = ((SectorMap *)gSectorMap)[id];
    ((SectorMap *)gSectorMap)[sector].id = (uint8_t)sector;
    ((ActivationList *)objActivationList)[sector] = ((ActivationList *)objActivationList)[id];
    ((ActivationList *)generatorActivationList)[sector] = ((ActivationList *)generatorActivationList)[id];
    ActivateSector(sector, 1);
}

/* GENObjDispatch: retail 0x8002B2C0, 204 bytes; prototype 0x8002E03C (SIPHON.MAP). */
void GENObjDispatch(uint8_t * message)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void GENObjInit(void *gobj);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[*(int32_t *)(message + 8)] + 52);
    switch (*(uint16_t *)message) {
    case 6:
        CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, 0);
        break;
    case 5:
        CobjRemoveBulletCollisionBoxGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        break;
    case 2:
        GENObjInit(gobj);
        break;
    }
}

/* WeaponAdd: retail 0x8004532C, 120 bytes; prototype 0x800462C4 (SIPHON.MAP). */
void WeaponAdd(int32_t weapon, int32_t ammo)
{
    extern uint32_t gWeaponsAvailable[];
    extern void WeaponAddAmmo(int32_t weapon, int32_t ammo);
    SF_BIT_ARRAY_SET(gWeaponsAvailable, weapon);
    if (ammo)
        WeaponAddAmmo(weapon, ammo);
}

/* WeaponRemove: retail 0x800453A4, 180 bytes; prototype 0x8004633C (SIPHON.MAP). */
void WeaponRemove(int32_t weapon)
{
    extern uint8_t * gObjPlayer;
    extern int32_t gCurrentWeapon[];
    extern uint32_t gWeaponsAvailable[];
    extern uint16_t gWeaponState[][2];
    extern int32_t WeaponGetNextID(int32_t weapon);
    extern void WeaponSelect(void *gobj, int32_t weapon, int32_t flags);
    SF_NEAR_ALIAS(int32_t, current, gCurrentWeapon);
    uint16_t *state = gWeaponState[weapon];
    if (SF_NEAR(current) == weapon) {
        SF_FAR_ALIAS(uint8_t *, player, gObjPlayer);
        WeaponSelect(*player, WeaponGetNextID(weapon), 0);
    }
    state[0] = 0;
    state[1] = 0;
    SF_BIT_ARRAY_CLEAR(gWeaponsAvailable, weapon);
}

/* WeaponSpecialUse: retail 0x80045458, 108 bytes; prototype 0x800463F0 (SIPHON.MAP). */
void WeaponSpecialUse(int32_t weapon)
{
    extern uint8_t gWeaponInfo[32];
    extern int32_t gCurrentWeapon[];
    extern uint16_t gWeaponState[][2];
    extern void InterfaceWeaponDisplayUpdate(void);
    SF_NEAR_ALIAS(int32_t, current, gCurrentWeapon);
    uint16_t *state = gWeaponState[weapon];
    if (gWeaponInfo[weapon * 32 + 9] == 0 && state[1] != 0) {
        state[1]--;
        if (weapon == SF_NEAR(current))
            InterfaceWeaponDisplayUpdate();
    }
}

/* CASSetAnimFrame: retail 0x80028B98, 228 bytes; prototype 0x80029FF0 (SIPHON.MAP). */
void CASSetAnimFrame(int32_t id, int32_t anim, int32_t frame)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void EGSFrameUpdateHierarchy(void *frame);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    EGSDisplayHAStartUnique((void *)(*(uint8_t **)(gobj + 8)), (void *)(uintptr_t)(anim), 0);
    EGSDisplayHASetCurrentFrame(*(uint8_t **)(gobj + 8), anim, frame);
    if ((*(uint8_t **)(gobj + 8))[8] & 0x10) {
        EGSDisplayAnimateHMD(*(uint8_t **)(gobj + 8));
        EGSFrameUpdateHierarchy(*(void **)(*(uint8_t **)(gobj + 8) + 12));
        (*(uint8_t **)(gobj + 8))[8] |= 4;
        (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
    }
}

/* NPCOpenDoor: retail 0x8005B640, 216 bytes; prototype 0x8005C80C (SIPHON.MAP). */
void NPCOpenDoor(uint8_t * npc)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *record = (uint8_t *)((uintptr_t)(*(int16_t *)(npc + 2) * 76) + (uintptr_t)gameObjectsInfo);
    uint8_t *door = *(uint8_t **)((uint8_t *)&gameObjectsInfo[*(int32_t *)(record + 48)] + 52);
    if (door != 0 && !(door[0] & 0x20)) {
        int32_t *vector = *(int32_t **)(npc + 28);
        EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)vector, (uint32_t *)(*(uint8_t **)(npc + 12) + 192));
        *(int32_t *)(*(uint8_t **)(npc + 12) + 196) = ratan2((*(int32_t **)(npc + 28))[0], (*(int32_t **)(npc + 28))[2]);
        *(int32_t *)(*(uint8_t **)(npc + 12) + 200) = 0;
        CASRequestAction(*(int16_t *)(npc + 2), 48);
    }
}

/* SysSoundSetStereoFlag: retail 0x8006B7EC, 44 bytes; prototype 0x8006A498 (SIPHON.MAP). */
void SysSoundSetStereoFlag(int32_t flag)
{
    extern uint8_t SfSoundStereoFlag;
    extern void SetStereoMode(int32_t mode);
    SetStereoMode(flag);
    SfSoundStereoFlag = (uint8_t)flag;
}

/* SysSoundGetStereoFlag: retail 0x8006B818, 12 bytes; prototype 0x8006A4C4 (SIPHON.MAP). */
uint8_t SysSoundGetStereoFlag(void)
{
    extern uint8_t SfSoundStereoFlag;
    return SfSoundStereoFlag;
}

/* SysSaveScreen: retail 0x80016128, 56 bytes; prototype 0x80015CD0 (SIPHON.MAP). */
void SysSaveScreen(void)
{
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern void PauseTerrainStream(void);
    extern void SysStatePush(int32_t state);
    extern void TitleSaveScreen(void);
    GameSysSetLetterBoxMode(3);
    PauseTerrainStream();
    SysStatePush(4);
    TitleSaveScreen();
}

/* LevelObjectivesIncomplete: retail 0x80017B38, 120 bytes; prototype 0x80017874 (SIPHON.MAP). */
void LevelObjectivesIncomplete(const char * message)
{
    extern uint32_t gExeTick;
    extern uint32_t mNextTickAllowMsgIncompleteObjectives;
    extern size_t strlen(const char *text);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
    SF_FAR_ALIAS(uint32_t, tick, gExeTick);
    if (*tick > mNextTickAllowMsgIncompleteObjectives) {
        SF_FAR_ALIAS(uint32_t, now, gExeTick);
        int32_t duration = (int32_t)strlen(message) * 2 + 24;
        mNextTickAllowMsgIncompleteObjectives = *now + duration + 16;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgIncompleteObjectives);
        TextStatusMessage(message, duration);
    }
}

/* CollisionDetectorCreate: retail 0x8006E438, 108 bytes; prototype 0x8006E7A0 (SIPHON.MAP). */
int32_t CollisionDetectorCreate(void ** detector, int32_t a, int32_t b)
{
    extern int32_t CollisionDetectorInitParams(void * detector_view, const void * params_view, const void * gobj);
    if (detector != 0) {
        *detector = EGSMemMalloc(376);
        if (*detector != 0) {
            CollisionDetectorInitParams(*detector, (const void *)(uintptr_t)a, (const void *)(uintptr_t)b);
            return 1;
        }
    }
    return 0;
}

/* CollisionGobjGetPushDetectorList: retail 0x8006E4A4, 88 bytes; prototype 0x8006E80C (SIPHON.MAP). */
int32_t CollisionGobjGetPushDetectorList(void * gobj, void ** list)
{
    extern uint8_t CollisionGobjGetInfo(void *gobj, uint8_t **info);
    uint8_t *info;
    uint8_t found = CollisionGobjGetInfo(gobj, &info);
    if (info == 0 || !found)
        return 0;
    *list = *(void **)(info + 56);
    return 1;
}

/* NPCOpenDoorMessage: retail 0x8005B718, 152 bytes; prototype 0x8005C8E4 (SIPHON.MAP). */
void NPCOpenDoorMessage(int16_t * npc)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    int32_t door = *(int32_t *)((uint8_t *)&gameObjectsInfo[npc[1]] + 48);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[door] + 52);
    if (gobj != 0 && !(gobj[0] & 0x20))
        SysPostMessage(24, 3, npc[1], door, 0, 0, 0, 0);
}

/* ObjectDoQuip: retail 0x8002D224, 164 bytes; prototype 0x8002C758 (SIPHON.MAP). */
uint16_t ObjectDoQuip(int32_t id)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int16_t gSysInfo;
    extern int32_t gPlayerOffset;
    extern void SysSoundQueueXA(int32_t level, int32_t quip);
    extern void SysSoundPlayQueuedXA(int32_t channel, int32_t gobj);
    extern uint16_t StringContactMeiXingMsg(void);
    uint16_t result = 0xffff;
    int32_t quip = *(int32_t *)((uint8_t *)&gameObjectsInfo[id] + 40);
    if (quip > 100) {
        SysSoundQueueXA(gSysInfo, quip - 100);
        SysSoundPlayQueuedXA(-1, gPlayerOffset);
    } else if (quip > 0) {
        SysSoundQueueXA(gSysInfo, quip);
        result = StringContactMeiXingMsg();
    }
    return result;
}

/* InterfaceHealthMeterTexture: retail 0x8003FD24, 172 bytes; prototype 0x80040128 (SIPHON.MAP). */
void InterfaceHealthMeterTexture(uint8_t * texture)
{
    extern int16_t SfHealthMeterRect[4];
    extern int16_t SfHealthMeterClut[256];
#ifdef SF_PS1_MATCHING
    extern void *memcpy(void *dest, const void *source, size_t size);
#define SF_METER_COPY memcpy
#else
#define SF_METER_COPY(dest, source, size) do { \
        volatile uint8_t *d_ = (volatile uint8_t *)(dest); \
        const uint8_t *s_ = (const uint8_t *)(source); \
        size_t n_ = (size); \
        while (n_--) \
            *d_++ = *s_++; \
    } while (0)
#endif
    int16_t *clut;
    int32_t i;
    SfHealthMeterRect[0] = *(int16_t *)(texture + 28);
    SfHealthMeterRect[1] = *(int16_t *)(texture + 30);
    SfHealthMeterRect[2] = *(int16_t *)(texture + 32);
    SfHealthMeterRect[3] = *(int16_t *)(texture + 34);
    SF_METER_COPY(SfHealthMeterClut, *(void **)(texture + 36), (size_t)(SfHealthMeterRect[2] * 2));
    clut = SfHealthMeterClut;
    for (i = 0; i < 256; i++, clut++) {
        if (*clut & 0x7FFF)
            *clut = (int16_t)(*clut | 0x8000);
    }
    SfHealthMeterClut[205] = (int16_t)(SfHealthMeterClut[205] & 0x7FFF);
#undef SF_METER_COPY
}

/* StreamVramPage: retail 0x8008040C, 136 bytes; prototype 0x8007FB8C (SIPHON.MAP). */
void StreamVramPage(int32_t page, int32_t row)
{
    extern uint32_t gTextureCache;
    extern uint8_t gVRAMMap[];
    extern int32_t CdPosToInt(void *position);
    extern uint32_t *StreamRequest(uint32_t destination, int32_t sector, uint32_t sectors, int32_t flags, void *callback, uint32_t context);
    extern void VramSwap(void *request);
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    uint8_t *entry = gVRAMMap + row * 0x210 + page * 0x10;
    StreamRequest(gTextureCache, CdPosToInt(entry + 4), 16, 0, (void *)VramSwap, page + (row << 5));
    SysLoadTextureCacheOverlay(0, 0);
}

/* SysLoadTextureCacheOverlay: retail 0x80015B68, 132 bytes; prototype 0x80015808 (SIPHON.MAP). */
void SysLoadTextureCacheOverlay(const char * name, uint32_t flags)
{
    extern char tcOverlay[];
    extern uint8_t SfOverlayLoadBase[];
    extern void SysLoadOverlay(const char *name, void *base, int32_t flags);
#ifdef SF_PS1_MATCHING
    extern int strcmp(const char *a, const char *b);
    extern char *strcpy(char *dest, const char *source);
#else
#undef strcmp
#define strcmp sf_main_a_host_strcmp
#define strcpy sf_main_a_host_strcpy
#endif
    if (name == 0) {
        tcOverlay[0] = 0;
    } else if (strcmp(name, tcOverlay)) {
        SysLoadOverlay(name, SfOverlayLoadBase, (uint8_t)flags);
        strcpy(tcOverlay, name);
    }
#ifndef SF_PS1_MATCHING
#undef strcmp
#undef strcpy
#endif
}

/* NPCSwitch: retail 0x8005B4F4, 332 bytes; prototype 0x8005C6C0 (SIPHON.MAP). */
void NPCSwitch(uint8_t * npc)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int16_t gSysInfo;
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    uint8_t *record = (uint8_t *)((uintptr_t)(*(int16_t *)(npc + 2) * 76) + (uintptr_t)gameObjectsInfo);
    int32_t target = *(int32_t *)(record + 48);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[target] + 52);
    if (gobj != 0 && !(gobj[1] & 0x80)) {
        int32_t *vector = *(int32_t **)(npc + 28);
        EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)vector, (uint32_t *)(*(uint8_t **)(npc + 12) + 192));
        *(int32_t *)(*(uint8_t **)(npc + 12) + 196) = ratan2((*(int32_t **)(npc + 28))[0], (*(int32_t **)(npc + 28))[2]);
        *(int32_t *)(*(uint8_t **)(npc + 12) + 200) = 0;
        CASRequestAction(*(int16_t *)(npc + 2), 47);
        SysPostMessage(20, 3, *(int16_t *)(npc + 2), target, 0, 0, 0, 0);
        if (gSysInfo == 13 && (*(uint32_t *)(*(uint8_t **)(npc + 28) + 32) & 1)) {
            *(uint32_t *)(*(uint8_t **)(npc + 28) + 32) &= ~1u;
            (*(uint8_t **)(npc + 28))[71] = 9;
        }
    }
}

/* DamageShowFlakJacketMsg: retail 0x80068720, 80 bytes; prototype 0x80067AD0 (SIPHON.MAP). */
void DamageShowFlakJacketMsg(uint16_t id)
{
    extern int16_t gSysInfo;
    extern char *gUseMsgs[];
    extern char * gBodyArmorHitMsg;
    extern void TextAddMarker(int32_t id, void *text, int32_t time, int32_t flags);
    char *message;
    uint32_t key = id;
    if (gSysInfo != 4)
        message = gUseMsgs[24];
    else
        message = gBodyArmorHitMsg;
    TextAddMarker(key, message, 40, 0);
}

/* SysSetSongVolPan: retail 0x8006BFF0, 204 bytes; prototype 0x8006A9C0 (SIPHON.MAP). */
void SysSetSongVolPan(int32_t bank, int32_t sound, int32_t a2, int32_t vol_override, int32_t pan_override)
{
    extern int32_t SfSongHandles[];
    extern void iSndCalcVolPan(int32_t bank, int32_t sound, int32_t a2, int32_t a3, int16_t *vol, int16_t *pan);
    extern void SetSoundPan(int32_t handle, int32_t sound, int32_t pan, int32_t a3, int32_t a4);
    extern void SetSoundVol(int32_t handle, int32_t sound, int32_t vol, int32_t a3, int32_t a4);
    int16_t vol, pan;
    iSndCalcVolPan(bank, sound, a2, 0, &vol, &pan);
    if (vol_override != -1)
        vol = (int16_t)vol_override;
    if (pan != -1)
        pan = (int16_t)pan_override;
    SetSoundPan(SfSongHandles[bank], (int16_t)sound, pan, 0, 0);
    SetSoundVol(SfSongHandles[bank], (int16_t)sound, vol, 0, 0);
}

/* PlayerOpenDoorCASAnimCB: retail 0x80024F94, 104 bytes; prototype 0x80026B1C (SIPHON.MAP). */
void PlayerOpenDoorCASAnimCB(int16_t gobj, int32_t event)
{
    extern uint16_t mUseInfo;
    extern int16_t SfUseInfoTarget[];
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    if (event == 48 && mUseInfo != 0 && SfUseInfoTarget[0] != -1)
        SysPostMessage((uint8_t)mUseInfo, 4, gobj, SfUseInfoTarget[0], 0, 0, 0, 0);
}

/* FixupTerrain: retail 0x80080580, 244 bytes; prototype 0x8007FD00 (SIPHON.MAP). */
void FixupTerrain(void)
{
    extern uint8_t *gTerrSector;
    extern uint8_t *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    extern void SectorActivated(int32_t index);
    extern void DeactivateCurrentTerrain(void);
    int32_t i;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        uint8_t *block = gTerrainCache + i * 20;
        uint8_t *sector = *(uint8_t **)(block + 4);
        int32_t mode = *(int32_t *)(block + 16);
        int32_t index = *(int32_t *)(block + 12);
        if (mode == 0 && *(uint32_t *)(*(uint8_t **)(sector + 16) + 32) == 0)
            SectorActivated(index);
        if (mode >= 2) {
            uint8_t *data = *(uint8_t **)(sector + 16);
            if (*(uint32_t *)(data + 32) == 0)
                *(uint32_t *)(data + 32) = *(uint32_t *)(gTerrSector + index * 60 + 4) & 0x7FFFFFFF;
        }
    }
    DeactivateCurrentTerrain();
}

/* LevelSetupLights: retail 0x80017390, 92 bytes; prototype 0x800170AC (SIPHON.MAP). */
void LevelSetupLights(void)
{
    extern SfCamera * gCamera;
    extern uint8_t * gLevData;
    int32_t display = *(int32_t *)gCamera;
    if (*gLevData) {
        EGSDisplayFogOn(display);
        EGSDisplaySetFogColor(display, (uint32_t)(uintptr_t)(gLevData + 4));
    }
}

/* DamageTerrain: retail 0x80069A40, 440 bytes; prototype 0x80068C44 (SIPHON.MAP). */
void DamageTerrain(int32_t index, int32_t * pos, int32_t * target, int32_t * dir, int32_t effect)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
    extern void ParticleGrenadeLauncher(int32_t id, int32_t *pos);
    extern void ParticleTracer(uint8_t *gobj, int32_t *pos, int32_t a2);
    extern uint8_t *iDamagePacketAlloc(void);
    extern int32_t ParticleDamageDelay(int32_t index, int32_t *pos);
    extern void iDamageShowParticle(int32_t index, int32_t a1, int32_t effect, int32_t *pos, int32_t *dir);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)gameObjectsInfo + index * 76 + 52);
    uint8_t *packet;
    (void)target;
    if (*(int16_t *)(gobj + 2) != gPlayerOffset) {
        switch (*((uint8_t *)gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36)) {
        case 0:
            goto normal;
        case 16:
            goto grenade;
        }
        goto normal;
    }
    if (gCurrentWeapon[0] != 16)
        goto normal;
grenade:
    ParticleGrenadeLauncher(*(int16_t *)(gobj + 2), pos);
    return;
normal:
    if (effect == 25) {
        ParticleTracer(gobj, pos, 0);
        return;
    }
    packet = iDamagePacketAlloc();
    if (packet != 0 && index >= 0) {
        packet[28] = (uint8_t)(ParticleDamageDelay(index, pos) + 1);
        *(int32_t *)(packet + 24) = effect;
        packet[30] = 0;
        *(int16_t *)(packet + 16) = -1;
        *(int16_t *)(packet + 20) = (int16_t)index;
        *(int32_t *)(packet + 0) = pos[0];
        *(int16_t *)(packet + 8) = (int16_t)pos[1];
        *(int32_t *)(packet + 4) = pos[2];
        *(int16_t *)(packet + 10) = (int16_t)dir[0];
        *(int16_t *)(packet + 12) = (int16_t)dir[1];
        *(int16_t *)(packet + 14) = (int16_t)dir[2];
        ParticleTracer(gobj, pos, 0);
    } else {
        iDamageShowParticle(index, 0, effect, pos, dir);
    }
}

/* TextAddWindow: retail 0x80084998, 448 bytes; prototype 0x800838AC (SIPHON.MAP). */
uint8_t TextAddWindow(int16_t x, int16_t y, int16_t width, int16_t height)
{
    extern uint32_t gSystemTick[];
    extern uint8_t SfTextWindows[];
    extern void iTextDeleteString(void *string);
    typedef struct Window {
        uint32_t flags;
        uint8_t color[3], unknown_07;
        int16_t x, y, width, height;
        uint32_t strings;
    } Window;
    typedef struct Node {
        uint8_t *value;
        uint32_t opaque_04;
        struct Node *next;
    } Node;
    Window *window = (Window *)SfTextWindows;
    int32_t index;
    for (index = 0; index < 6; ++index, ++window) {
        if (window->x == x && window->y == y && window->width == width && window->height == height) {
            Node *node;
            window->flags |= 3;
            if (window->strings) {
                node = (Node *)(uintptr_t)window->strings;
                do {
                    uint8_t *string = node->value;
                    if (gSystemTick[0] >= *(uint32_t *)(string + 8)) {
                        Node *next = node->next;
                        iTextDeleteString(string);
                        EGSListRemove(&window->strings, (uint32_t)(uintptr_t)node);
                        node = next;
                    } else
                        node = node->next;
                } while (node);
            }
            window->unknown_07 = 0;
            return (uint8_t)index;
        }
    }
    window = (Window *)SfTextWindows;
    index = 0;
    while ((window->flags & 1) && index < 6) {
        ++window;
        ++index;
    }
    if (index >= 6)
        return 255;
    window->color[0] = window->color[1] = window->color[2] = 0x80;
    window->x = x;
    window->y = y;
    window->width = width;
    window->height = height;
    window->unknown_07 = 0;
    window->flags = 3;
    return (uint8_t)index;
}

/* iCollisionPhysicsGetKineticFrictionForce: retail 0x800731E4, 244 bytes; prototype 0x80072D40 (SIPHON.MAP). */
int32_t iCollisionPhysicsGetKineticFrictionForce(int32_t * velocity, int32_t friction, int32_t * force)
{
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *modulus);
    extern int32_t EGSMathFIXDiv(int32_t dividend, int32_t divisor);
    int32_t modulus;
    EGSMath_VectorModulus(velocity, &modulus);
    if (friction < modulus) {
        force[0] = EGSMathFIXMul(velocity[0], -friction);
        force[1] = EGSMathFIXMul(velocity[1], -friction);
        force[2] = EGSMathFIXMul(velocity[2], -friction);
        force[0] = EGSMathFIXDiv(force[0], modulus);
        force[1] = EGSMathFIXDiv(force[1], modulus);
        force[2] = EGSMathFIXDiv(force[2], modulus);
    } else {
        force[0] = -velocity[0];
        force[1] = -velocity[1];
        force[2] = -velocity[2];
    }
    return 1;
}

/* CASGetAnimSequence: retail 0x800282C4, 120 bytes; prototype 0x8002971C (SIPHON.MAP). */
int16_t * CASGetAnimSequence(uint8_t * obj, int32_t action, int32_t variant)
{
    extern int16_t gNullSequence[];
    int16_t *sequences = *(int16_t **)(obj + 24);
    int32_t i = 0;
    if (sequences == 0)
        return gNullSequence;
    for (;; i++) {
        int16_t *sequence = sequences + i * 12;
        if (sequence[0] < 0 || sequence[0] == 0)
            return sequence;
        if (sequence[0] == action && (sequence[1] == 0 || sequence[1] == variant))
            return sequence;
    }
}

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

/* FindSectorInNewMap: retail 0x800808C4, 108 bytes; prototype 0x800800C4 (SIPHON.MAP). */
int32_t FindSectorInNewMap(int16_t sector, uint8_t * map, uint8_t flag)
{
    int32_t i = 0;
    for (;;) {
        int16_t v = *map;
        if (v == 0xFF || i == 14 || (flag == 0 && v == 0xFE))
            return 0;
        if (v == sector)
            return 1;
        map++;
        i++;
    }
}

/* GameCameraSetModeFixedDirection: retail 0x8001CA84, 156 bytes; prototype 0x8001C5D0 (SIPHON.MAP). */
int32_t GameCameraSetModeFixedDirection(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    int32_t mode = 1;
    if ((uint8_t)sub_8001C780(1, enabled, &checked_option, &context) == mode) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(mode, enabled);
    return 1;
}

/* InterfaceChasePointerOff: retail 0x8003FCD4, 80 bytes; prototype 0x800400D8 (SIPHON.MAP). */
void InterfaceChasePointerOff(void)
{
    extern void * gInterfaceWindow;
    typedef SfMainAChase Chase;
    extern Chase SfInterfaceChasePointer;
    uint32_t *tag = &SfInterfaceChasePointer.poly_tag;
    SfInterfaceChasePointer.x = 0;
    SfInterfaceChasePointer.y = 0;
    SfInterfaceChasePointer.z = 0;
    if (*tag != 0)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)tag);
}

/* InterfaceAnimate: retail 0x8003B1FC, 168 bytes; prototype 0x8003B90C (SIPHON.MAP). */
uint8_t InterfaceAnimate(void)
{
    extern uint8_t SfInterfaceAnimating;
    extern int32_t SfInterfaceMode;
    extern int32_t gInterfaceCurrentMode[1];
    typedef int32_t (*Animator)(int32_t active);
    extern Animator SfInterfaceAnimators[7];
    extern void SfInterfaceUpdate(void);
    uint8_t busy = 0;
    int32_t i;
    if (SfInterfaceAnimating) {
        for (i = 1; i < 8; i++) {
            if (i == SfInterfaceMode)
                busy |= SfInterfaceAnimators[i - 1](1);
            else
                busy |= SfInterfaceAnimators[i - 1](0);
        }
        if (!busy) {
            SfInterfaceAnimating = 0;
            gInterfaceCurrentMode[0] = SfInterfaceMode;
        }
    }
    SfInterfaceUpdate();
    return busy;
}

/* CASProcess: retail 0x80029D88, 184 bytes; prototype 0x8002B1FC (SIPHON.MAP). */
void CASProcess(void)
{
    extern uint32_t SfCASPendingList;
    extern int32_t gPlayerOffsetWords[];
    extern void SfCASApply_800297A8(void *object, void *matrix);
    extern void SfCASFinish_80029CC4(void *matrix);
    extern void SfCASNotify_80029924(void *object, void *data);
    extern uint8_t SfCASNotifyData[16];
    /* retail takes the list address with lui/addiu while the head load is gp-relative */
#ifdef SF_PS1_MATCHING
    extern uint32_t SfCASListHead[] __asm__("mCASGobjList");
#else
    uint32_t *const SfCASListHead = &SfCASPendingList;
#endif
    uint32_t *node = (uint32_t *)(uintptr_t)SfCASPendingList;
    while (node != 0) {
        uint8_t *object = (uint8_t *)(uintptr_t)node[0];
        void *matrix = *(void **)(*(uint8_t **)(object + 16) + 12);
        uint32_t *next = (uint32_t *)(uintptr_t)node[2];
        EGSListRemove(SfCASListHead, (uint32_t)(uintptr_t)node);
        node = next;
        if (*(int16_t *)(object + 2) == gPlayerOffsetWords[0] || (*(uint32_t *)(*(uint8_t **)(object + 28) + 32) & 0x200)) {
            SfCASApply_800297A8(object, matrix);
            SfCASFinish_80029CC4(matrix);
            SfCASNotify_80029924(object, SfCASNotifyData);
        }
    }
}

/* MovementUpdateBeforeDisplay: retail 0x8004A0B4, 60 bytes; prototype 0x8004ABD4 (SIPHON.MAP). */
int32_t MovementUpdateBeforeDisplay(void)
{
    extern void sub_80049E1C(void);
    SF_SPAD_STACK_ENTER();
    sub_80049E1C();
    SF_SPAD_STACK_LEAVE_WAIT();
    return 1;
}

/* MovementUpdateAfterDisplay: retail 0x80049FDC, 216 bytes; prototype 0x8004AAFC (SIPHON.MAP). */
int32_t MovementUpdateAfterDisplay(void)
{
    extern int32_t sub_800498B4(void);
    extern void sub_80049B24(void);
    extern int32_t sub_80049DCC(void);
    extern int32_t sub_8007E314(uint8_t mode);
    SF_SPAD_CALL0(iMovementUpdate1);
    sub_8007E314(1);
    SF_SPAD_CALL0(iMovementUpdate1_1);
    SF_SPAD_CALL0(sub_800498B4);
    iMovementUpdate2();
    SF_SPAD_CALL0(sub_80049B24);
    iMovementUpdate4();
    SF_SPAD_CALL0(sub_80049DCC);
    sub_8007E314(0);
    return 1;
}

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

/* ObjectInvisibleMatchToRefID: retail 0x8002A528, 268 bytes; prototype 0x8002B55C (SIPHON.MAP). */
int32_t ObjectInvisibleMatchToRefID(int16_t refID, int16_t type)
{
    int32_t i;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[_i] + 52); \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
#else
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) \
    (*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) == 0 || \
     *(int32_t *)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) + 8) == 0)
#endif
    /* slot 666 is compared against its own index instead of its model class */
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (SF_LEVEL_OBJECT_GOBJ_INACTIVE(i)
            && ((i != 666) ? (type == gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00) : (type == i))
            && *(int32_t *)((uint8_t *)&gameObjectsInfo[i] + 48) == refID)
            return i;
    }
#undef SF_LEVEL_OBJECT_GOBJ_INACTIVE
    return refID;
}

/* PathObjectIsAtClosestPoint: retail 0x80022B6C, 420 bytes; prototype 0x80024868 (SIPHON.MAP). */
int32_t PathObjectIsAtClosestPoint(uint8_t *path, uint8_t *object, int16_t first, int16_t second, uint8_t fallback)
{
#ifdef SF_PS1_MATCHING
#define SF_PATH_DISTANCE(from, to) ({ int32_t to_ = (to), from_ = (from), d_; if (from_ < to_) d_ = to_ - from_; else d_ = from_ - to_; d_; })
#else
#define SF_PATH_DISTANCE(from, to) ((from) < (to) ? (to) - (from) : (from) - (to))
#endif
    extern void PathGetPoint(void *gobj, int32_t point, int32_t *position);
    int32_t here[4], point_a[4], point_b[4], there[4];
    int32_t d1, d2, d3, d4;
#define SF_GOBJ_FRAME(gobj) (*(SfFrame **)(*(uint8_t **)((gobj) + 8) + 12))

    here[0] = (int32_t)SF_GOBJ_FRAME(path)->x_14;
    here[1] = (int32_t)SF_GOBJ_FRAME(path)->y_18;
    here[2] = (int32_t)SF_GOBJ_FRAME(path)->z_1c;
    here[1] = -here[1];
    PathGetPoint(path, first, point_a);
    PathGetPoint(path, second, point_b);
    if (here[1] != point_a[1] && here[1] != point_b[1])
        return fallback;
    there[0] = (int32_t)SF_GOBJ_FRAME(object)->x_14;
    there[1] = (int32_t)SF_GOBJ_FRAME(object)->y_18;
    there[2] = (int32_t)SF_GOBJ_FRAME(object)->z_1c;
    there[1] = -there[1];
    d1 = SF_PATH_DISTANCE(here[1], point_a[1]);
    d2 = SF_PATH_DISTANCE(here[1], point_b[1]);
    d3 = SF_PATH_DISTANCE(there[1], point_a[1]);
    d4 = SF_PATH_DISTANCE(there[1], point_b[1]);
    return (d1 >= d2) != (d3 < d4);
#undef SF_PATH_DISTANCE
#undef SF_GOBJ_FRAME
}

/* ObjectUpdateAmbientObjectSetting: retail 0x8002D2F8, 256 bytes; prototype 0x8002C82C (SIPHON.MAP). */
void ObjectUpdateAmbientObjectSetting(int32_t index, int32_t type)
{
    typedef struct {
        uint32_t definition_00;
        uint8_t pad04[32];
        uint16_t flags_24;
        uint8_t pad26[2];
        int32_t setting_28;
        uint8_t pad2c[32];
    } SfAmbientObjectView;
#define SF_AMBIENT_OBJECTS ((SfAmbientObjectView *)gameObjectsInfo)
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_INFO(index) ({ int16_t _i = (index); &SF_AMBIENT_OBJECTS[_i]; })
#else
#define SF_LEVEL_OBJECT_INFO(index) (&SF_AMBIENT_OBJECTS[(int16_t)(index)])
#endif
    int32_t i;
    int32_t setting = SF_AMBIENT_OBJECTS[index].setting_28;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if ((i != 666) ? (type == gameObjectsModelInfo[SF_AMBIENT_OBJECTS[i].definition_00].class_00) : (type == i)) {
            SfAmbientObjectView *obj = SF_LEVEL_OBJECT_INFO(i);
            if (setting == SF_AMBIENT_OBJECTS[i].setting_28)
                obj->flags_24 = (uint16_t)(obj->flags_24 | 0x20);
            else
                obj->flags_24 = (uint16_t)(obj->flags_24 & ~0x20);
        }
    }
#undef SF_LEVEL_OBJECT_INFO
#undef SF_AMBIENT_OBJECTS
}

#ifdef SF_PS1_MATCHING
/* PS1-only: a host definition of main would clash with the host test executables. gcc inserts the __main call itself. */
/* main: retail 0x8001457C, 56 bytes; prototype 0x80014408 (SIPHON.MAP). */
int main(void)
{
    extern int32_t ResetCallback(void);
    extern void MainLoop(void);
    ResetCallback();
    EGSDeviceSetVideoType(0);
    MainLoop();
    return 0;
}
#endif

/* MovementGobjGetCASInfo: retail 0x8004A0F0, 36 bytes; prototype 0x8004AC10 (SIPHON.MAP). */
int32_t MovementGobjGetCASInfo(uint8_t *gobj, int32_t *info)
{
    if (gobj == 0)
        return 0;
    *info = *(int32_t *)(*(uint8_t **)(gobj + 12) + 408);
    return 1;
}

/* MovementGobjGetCharacterMovement: retail 0x8004A114, 120 bytes; prototype 0x8004AC34 (SIPHON.MAP). */
int32_t MovementGobjGetCharacterMovement(uint8_t *gobj, void *movement, int32_t *speed)
{
    typedef struct { int32_t w[4]; } SfMovementVector16;
    uint8_t *cm;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0 || (cm = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 408)) == 0)
        return 0;
    *(SfMovementVector16 *)movement = *(SfMovementVector16 *)(cm + 24);
    *speed = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) + 60);
    return 1;
}

/* GameCameraCheckMode: retail 0x8001C960, 24 bytes; prototype 0x8001C4D4 (SIPHON.MAP). */
int32_t GameCameraCheckMode(int32_t mode)
{
    return sf_game_camera_control.mode_58 == mode;
}

/* SfGameCameraGetModeWord5C: retail 0x8001C978, 16 bytes; AUTHORED name. */
int32_t SfGameCameraGetModeWord5C(void)
{
    return *(int32_t *)sf_game_camera_control.unknown_5c;
}

/* SfGameCameraCheckModeWord5C: retail 0x8001C988, 24 bytes; AUTHORED name. */
int32_t SfGameCameraCheckModeWord5C(int32_t mode)
{
    return *(int32_t *)sf_game_camera_control.unknown_5c == mode;
}

/* GameCameraCheckAction: retail 0x8001C9B0, 24 bytes; prototype 0x8001C4FC (SIPHON.MAP). */
int32_t GameCameraCheckAction(int32_t action)
{
    return sf_game_camera_control.action_60 == action;
}

/* GameCameraCheckJoystickMode: retail 0x8001C9D8, 24 bytes; prototype 0x8001C524 (SIPHON.MAP). */
int32_t GameCameraCheckJoystickMode(int32_t mode)
{
    return sf_game_camera_control.joystick_mode_68 == mode;
}

/* ObjectTextureAnimationsHack: retail 0x80029E40, 8 bytes; prototype 0x8002B2B4 (SIPHON.MAP). */
void ObjectTextureAnimationsHack(void)
{
}

/* TerrainPartCallback: retail 0x80080748, 8 bytes; prototype 0x8007FEC8 (SIPHON.MAP). */
void TerrainPartCallback(uint8_t *request)
{
    *(int32_t *)(request + 24) = 0;
}

/* FlushedStreamCallback: retail 0x80080750, 8 bytes; prototype 0x8007FED0 (SIPHON.MAP). */
void FlushedStreamCallback(uint8_t *request)
{
    *(int32_t *)(request + 24) = 0;
}

/* InterfaceCountdownReset: retail 0x8004027C, 12 bytes; prototype 0x80040688 (SIPHON.MAP). */
void InterfaceCountdownReset(int32_t time)
{
    extern int32_t SfCountdownTimer;
    SfCountdownTimer = time;
}

/* InterfaceCountdownGet: retail 0x80040288, 12 bytes; prototype 0x80040694 (SIPHON.MAP). */
int16_t InterfaceCountdownGet(void)
{
    extern int32_t SfCountdownTimer;
#ifdef SF_PS1_MATCHING
    return *(int16_t *)&SfCountdownTimer; /* the original reads the low halfword */
#else
    return (int16_t)SfCountdownTimer;
#endif
}

/* LevelSetLevelSpecificNpcID: retail 0x80017FE4, 12 bytes; prototype 0x80017BD4 (SIPHON.MAP). */
void LevelSetLevelSpecificNpcID(int16_t id)
{
    extern int16_t gLevelSpecificNpcID;
    gLevelSpecificNpcID = id;
}

/* LevelSetLevelSpecificNpcID2: retail 0x80017FF0, 12 bytes; prototype 0x80017BE0 (SIPHON.MAP). */
void LevelSetLevelSpecificNpcID2(int16_t id)
{
    extern int16_t gLevelSpecificNpcID2;
    gLevelSpecificNpcID2 = id;
}

/* NPCDoNoDamage: retail 0x8005ABC0, 8 bytes; prototype 0x8005BDF0 (SIPHON.MAP). */
int32_t NPCDoNoDamage(void)
{
    return 0;
}

/* CanIHaveTheCDPlease: retail 0x8006AFD0, 8 bytes; prototype 0x80069F08 (SIPHON.MAP). */
int32_t CanIHaveTheCDPlease(void)
{
    return 1;
}

/* NPCUninitSlot: retail 0x800658F4, 24 bytes; prototype 0x80065224 (SIPHON.MAP). */
void NPCUninitSlot(uint8_t *slot)
{
    (*(int8_t **)(slot + 28))[77] = -1;
    *(int32_t *)(slot + 20) = 0;
    *(int32_t *)(slot + 12) = 0;
}

/* JoystickGetFlightControls: retail 0x800396F8, 16 bytes; prototype 0x80039DCC (SIPHON.MAP). */
uint8_t JoystickGetFlightControls(void)
{
    extern uint8_t SfJoystickFlightControls;
    return SfJoystickFlightControls;
}

/* NPCInitHotBoxGenerator: retail 0x8005FCC8, 8 bytes; prototype 0x80060A3C (SIPHON.MAP). */
void NPCInitHotBoxGenerator(int32_t generator)
{
    (void)generator;
}

/* NPCKneel: retail 0x8005B484, 56 bytes; prototype 0x8005C650 (SIPHON.MAP). */
void NPCKneel(uint8_t *gobj)
{
    extern int32_t npcRequestKneel(uint8_t *gobj);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    if (!npcRequestKneel(gobj))
        *(int16_t *)(npc + 48) = 0;
}

/* NPCStand: retail 0x8005B4BC, 56 bytes; prototype 0x8005C688 (SIPHON.MAP). */
void NPCStand(uint8_t *gobj)
{
    extern int32_t npcRequestKneelRelease(uint8_t *gobj);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    if (!npcRequestKneelRelease(gobj))
        *(int16_t *)(npc + 48) = 0;
}

/* NPCListDelete: retail 0x80065978, 64 bytes; prototype 0x800652A8 (SIPHON.MAP). */
void NPCListDelete(uint8_t *gobj)
{
    extern int32_t npcList[];
    npcList[(*(int8_t **)(gobj + 28))[77]] = -1;
    NPCUninitSlot(gobj);
}

/* DamageSetDestroyedCallback: retail 0x800686F4, 16 bytes; prototype 0x80067AA4 (SIPHON.MAP). */
uint32_t DamageSetDestroyedCallback(uint32_t callback)
{
    extern uint32_t sf_lower_damage_destroy_hook_word;
    uint32_t previous = sf_lower_damage_destroy_hook_word;
    sf_lower_damage_destroy_hook_word = callback;
    return previous;
}

/* CollisionGobjGetInfo: retail 0x8006E084, 52 bytes; prototype 0x8006E39C (SIPHON.MAP). */
uint8_t CollisionGobjGetInfo(void *gobj, uint8_t **info)
{
    uint8_t *collision;
    if (gobj == 0)
        return 0;
    collision = *(uint8_t **)((uint8_t *)gobj + 12);
    if (collision != 0) {
        *info = *(uint8_t **)(collision + 416);
        return 1;
    }
    return 0;
}

/* CobjRemoveBulletCollisionBoxGobj: retail 0x80073DF8, 40 bytes; prototype 0x8007396C (SIPHON.MAP). */
int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj)
{
    extern void SfCobjRemoveGobjFromList(void *gobj, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjRemoveGobjFromList(gobj, gCobjDummySector_Gobj + 44);
    return 1;
}

/* CobjRemoveWindowGobj: retail 0x80073E20, 40 bytes; prototype 0x80073994 (SIPHON.MAP). */
int32_t CobjRemoveWindowGobj(void *gobj)
{
    extern void SfCobjRemoveGobjFromList(void *gobj, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjRemoveGobjFromList(gobj, gCobjDummySector_Gobj + 48);
    return 1;
}

/* DamageInit: retail 0x80068704, 28 bytes; prototype 0x80067AB4 (SIPHON.MAP). */
void DamageInit(void)
{
    extern void *SfDamageDamagedCallback;
    extern uint32_t sf_lower_damage_destroy_hook_word;
    extern uint8_t SfDamageInitByte_801167E4;
    extern uint8_t SfDamageInitByte_801167E0;
    SfDamageDamagedCallback = 0;
    sf_lower_damage_destroy_hook_word = 0;
    SfDamageInitByte_801167E4 = 0;
    SfDamageInitByte_801167E0 = 16;
}

/* GameSysInitMoveInfo: retail 0x80016A64, 124 bytes; prototype 0x8001655C (SIPHON.MAP). */
int32_t GameSysInitMoveInfo(uint8_t **info)
{
    extern void *EGSMemMalloc(int32_t size);
    *info = (uint8_t *)EGSMemMalloc(424);
    if (*info == 0)
        return 0;
    *(int32_t *)(*info + 356) = 0;
    *(int32_t *)(*info + 364) = 0;
    *(int32_t *)(*info + 384) = 0;
    *(int32_t *)(*info + 388) = 0;
    *(int32_t *)(*info + 392) = 0;
    *(int32_t *)(*info + 396) = 0;
    return 1;
}

/* NPCListAdd: retail 0x8006590C, 108 bytes; prototype 0x8006523C (SIPHON.MAP). */
void NPCListAdd(uint8_t *gobj)
{
    extern int32_t npcList[];
    extern void NPCInitSlot(uint8_t *gobj, int32_t slot);
    int32_t slot = -1;
    int32_t i;
    for (i = 0; i < 6; i++) {
        if (npcList[i] < 0) {
            slot = i;
            break;
        }
    }
    npcList[slot] = *(int16_t *)(gobj + 2);
    NPCInitSlot(gobj, slot);
}

/* CollisionGobjSetPushDetectorList: retail 0x8006E4FC, 80 bytes; prototype 0x8006E864 (SIPHON.MAP). */
int32_t CollisionGobjSetPushDetectorList(void *gobj, void *list)
{
    uint8_t *info;
    uint8_t found = CollisionGobjGetInfo(gobj, &info);
    if (info == 0 || found == 0)
        return 0;
    *(void **)(info + 56) = list;
    return 1;
}

/* iMovementUpdate1_1: retail 0x80049854, 96 bytes; prototype 0x8004A3A0 (SIPHON.MAP). */
void iMovementUpdate1_1(void)
{
    extern void EGSFrameUpdateHierarchy(void *frame);
    extern uint8_t *SfMovementInitWord;
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        void *frame = *(void **)(*(uint8_t **)(gobj + 8) + 12);
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)((uint8_t *)frame + 32) != 0)
            EGSFrameUpdateHierarchy(frame);
    }
}

/* iMovementUpdate2: retail 0x80049ACC, 88 bytes; prototype 0x8004A618 (SIPHON.MAP). */
void iMovementUpdate2(void)
{
    extern uint8_t *SfMovementInitWord;
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)(cm + 416) != 0)
            ((void (*)())sub_8008B410)(gobj);
    }
}

/* MovementGobjRegisterCharacterMovement: retail 0x8004A18C, 180 bytes; prototype 0x8004ACAC (SIPHON.MAP). */
int32_t MovementGobjRegisterCharacterMovement(uint8_t *gobj, int32_t *movement, int32_t speed)
{
    typedef struct { int32_t w[4]; } SfMovementVector16;
    uint8_t *cm;
    if (gobj == 0 || (gobj = *(uint8_t **)(gobj + 12)) == 0 || (gobj = *(uint8_t **)(gobj + 408)) == 0)
        return 0;
    cm = gobj;
    if (movement == 0) {
        *(int32_t *)(cm + 24) = 0;
        *(int32_t *)(cm + 28) = 0;
        *(int32_t *)(cm + 32) = 0;
    } else {
        *(SfMovementVector16 *)(cm + 24) = *(SfMovementVector16 *)movement;
    }
    if (*(int32_t *)(cm + 24) == 0 && *(int32_t *)(cm + 28) == 0 && *(int32_t *)(cm + 32) == 0)
        speed = 5;
    *(int32_t *)(cm + 64) = *(int32_t *)(cm + 60);
    *(int32_t *)(cm + 60) = speed;
    return 1;
}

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

/* NPCRecordPlayerSighting: retail 0x80059F4C, 128 bytes; prototype 0x8005B274 (SIPHON.MAP). */
void NPCRecordPlayerSighting(uint8_t *gobj)
{
    typedef struct { int32_t w[4]; } SfPosition16;
    extern int32_t pcPos[4];
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0)
        return;
    if (npc[72] == 1 && (*(uint32_t *)(*(uint8_t **)(gobj + 20) + 4) & 2) == 0)
        return;
    *(SfPosition16 *)(npc + 16) = *(SfPosition16 *)pcPos;
    *(int16_t *)(npc + 52) = 100;
}

/* InterfaceRemoveNPC: retail 0x8003CCD8, 120 bytes; prototype 0x8003D344 (SIPHON.MAP). */
void InterfaceRemoveNPC(int32_t index)
{
    extern int16_t SfRadarNpcIds[];
    extern int32_t SfRadarNpcWords[];
    int8_t *npc = *(int8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52) + 28);
    if (npc != 0) {
        int32_t slot = npc[77];
        if (SfRadarNpcIds[slot] != -1)
            SfRadarNpcIds[slot] = -1;
        SfRadarNpcWords[slot] = 0;
    }
}

/* CollisionGobjBasicInit: retail 0x8006E0D8, 120 bytes; prototype 0x8006E470 (SIPHON.MAP). */
int32_t CollisionGobjBasicInit(uint8_t *gobj, int32_t mode, int32_t min_x, int32_t max_x, int32_t min_y, int32_t max_y)
{
    if (gobj == 0 || (gobj = *(uint8_t **)(gobj + 12)) == 0)
        return 0;
    gobj[265] = 2;
    *(int32_t *)(gobj + 300) = mode;
    if (min_x < 0)
        min_x = 0;
    if (max_x < 0)
        max_x = 4096;
    if (min_y < 0)
        min_y = 0;
    if (max_y < 0)
        max_y = 4096;
    *(int32_t *)(gobj + 304) = min_x;
    *(int32_t *)(gobj + 308) = max_x;
    *(int32_t *)(gobj + 312) = min_y;
    *(int32_t *)(gobj + 316) = max_y;
    *(int32_t *)(gobj + 404) = 0;
    return 1;
}

/* PhysicsGobjInit: retail 0x80022418, 148 bytes; prototype 0x80024010 (SIPHON.MAP). */
int32_t PhysicsGobjInit(uint8_t *gobj, int32_t mass, uint8_t flags)
{
    extern void *EGSMemMalloc(int32_t size);
    uint8_t *physics;
    if (gobj == 0)
        return 0;
    physics = *(uint8_t **)(gobj + 12);
    if (physics == 0)
        return 0;
    if (*(void **)(physics + 412) == 0 && (*(void **)(physics + 412) = EGSMemMalloc(8)) == 0)
        return 0;
    PhysicsGobjBasicInit((const SfPhysicsGobj *)gobj, (uint32_t)mass, flags);
    return 1;
}

/* PhysicsGobjUpdate: retail 0x800224AC, 160 bytes; prototype 0x800240A4 (SIPHON.MAP). */
int32_t PhysicsGobjUpdate(uint8_t *gobj)
{
    extern int32_t gPhysicsGravityAcceleration[3];
    uint8_t *physics;
    if (gobj == 0 || (physics = *(uint8_t **)(gobj + 12)) == 0)
        return 0;
    if (*(void **)(physics + 412) == 0)
        return 0;
    if (physics[257] == 1) {
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 112) += gPhysicsGravityAcceleration[0];
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 116) += gPhysicsGravityAcceleration[1];
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 120) += gPhysicsGravityAcceleration[2];
    }
    return 1;
}

/* iMovementUpdate4: retail 0x80049D20, 172 bytes; prototype 0x8004A840 (SIPHON.MAP). */
void iMovementUpdate4(void)
{
    extern uint8_t *SfMovementInitWord;
    extern void EGSFrameUpdateHierarchy(void *frame);
    extern void sub_80048B0C(uint8_t *gobj);
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)(cm + 416) != 0) {
            SF_SPAD_STACK_ENTER();
            EGSFrameUpdateHierarchy(*(void **)(*(uint8_t **)(gobj + 8) + 12));
            SF_SPAD_STACK_LEAVE();
            SF_SPAD_STACK_ENTER();
            sub_80048B0C(gobj);
            SF_SPAD_STACK_LEAVE();
            sub_8008B44C(gobj);
        }
    }
}

/* iMovementUpdate1: retail 0x80049774, 224 bytes; prototype 0x8004A2C0 (SIPHON.MAP). */
void iMovementUpdate1(void)
{
    extern uint8_t *SfMovementInitWord;
    extern int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second);
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        uint8_t *hierarchy = *(uint8_t **)(gobj + 8);
        cm = *(uint8_t **)(gobj + 12);
        if (!SfMovementGobjFrozen(hierarchy, cm)) {
            MovementGobjUpdatePosition(gobj, 0, 1);
            MovementGobjUpdateVelocity(gobj, 0, 1);
            MovementGobjUpdateMovement((int32_t)(uintptr_t)gobj, 0, 1);
        } else {
            MovementBasicInfoReset((uint32_t)(uintptr_t)(cm + 128), 0);
        }
    }
}

/* SfTargetCameraReturnTrueA: retail 0x80030CB8, 8 bytes; AUTHORED name. */
int32_t SfTargetCameraReturnTrueA(void)
{
    return 1;
}

/* SfTargetCameraReturnTrueB: retail 0x80030CC0, 8 bytes; AUTHORED name. */
int32_t SfTargetCameraReturnTrueB(void)
{
    return 1;
}

/* SfGameCameraModeReturnTrue: retail 0x8001D5A4, 8 bytes; AUTHORED name. */
int32_t SfGameCameraModeReturnTrue(void)
{
    return 1;
}

/* CobjAddBulletCollisionBoxGobj: retail 0x80073CD8, 88 bytes; prototype 0x8007384C (SIPHON.MAP). */
int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled)
{
    typedef struct {
        void *gobj;
        uint8_t type, kind, flags, pad17;
        uint8_t b18;
        uint8_t pad19[3];
        int32_t box;
        int32_t zero;
    } SfCobjEntry;
    extern void SfCobjAddGobjToList(void *entry, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjEntry entry;
    uint8_t f;
    f = (enabled != 0) << 1;
    entry.gobj = gobj;
    entry.kind = kind;
    entry.type = 2;
    entry.flags = f;
    entry.pad17 = 0;
    entry.box = box;
    entry.b18 = 0;
    entry.zero = 0;
    SfCobjAddGobjToList(&entry, gCobjDummySector_Gobj + 44);
    return 1;
}

/* CobjAddWindowGobj: retail 0x80073D30, 88 bytes; prototype 0x800738A4 (SIPHON.MAP). */
int32_t CobjAddWindowGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled)
{
    typedef struct {
        void *gobj;
        uint8_t type, kind, flags, pad17;
        uint8_t b18;
        uint8_t pad19[3];
        int32_t box;
        int32_t zero;
    } SfCobjEntry;
    extern void SfCobjAddGobjToList(void *entry, void *list);
    extern uint8_t gCobjDummySector_Gobj[];
    SfCobjEntry entry;
    uint8_t f;
    f = (enabled != 0) << 1;
    entry.gobj = gobj;
    entry.kind = kind;
    entry.type = 2;
    entry.flags = f;
    entry.pad17 = 0;
    entry.box = box;
    entry.b18 = 0;
    entry.zero = 0;
    SfCobjAddGobjToList(&entry, gCobjDummySector_Gobj + 48);
    return 1;
}

/* WeaponGetPreviousID: retail 0x800459F8, 140 bytes; prototype 0x800469F8 (SIPHON.MAP). */
int32_t WeaponGetPreviousID(int32_t weapon)
{
    extern uint8_t SfWeaponPreviousIDTable[];
    extern uint32_t gWeaponsAvailable[];
#ifdef SF_PS1_MATCHING
    extern int32_t sfCurrentWeaponWord __asm__("gCurrentWeapon");
#define SF_CURRENT_WEAPON sfCurrentWeaponWord
#else
#define SF_CURRENT_WEAPON gCurrentWeapon[0]
#endif
    int32_t id = SfWeaponPreviousIDTable[weapon];
    while (id != SF_CURRENT_WEAPON) {
        if (SF_BIT_ARRAY_TEST(gWeaponsAvailable, id)) {
            break;
        }
        id = SfWeaponPreviousIDTable[id];
    }
    return id;
#undef SF_CURRENT_WEAPON
}

/* WeaponGetNextID: retail 0x80045A84, 140 bytes; prototype 0x80046A84 (SIPHON.MAP). */
int32_t WeaponGetNextID(int32_t weapon)
{
    extern uint8_t SfWeaponNextIDTable[];
    extern uint32_t gWeaponsAvailable[];
#ifdef SF_PS1_MATCHING
    extern int32_t sfCurrentWeaponWord __asm__("gCurrentWeapon");
#define SF_CURRENT_WEAPON sfCurrentWeaponWord
#else
#define SF_CURRENT_WEAPON gCurrentWeapon[0]
#endif
    int32_t id = SfWeaponNextIDTable[weapon];
    while (id != SF_CURRENT_WEAPON) {
        if (SF_BIT_ARRAY_TEST(gWeaponsAvailable, id)) {
            break;
        }
        id = SfWeaponNextIDTable[id];
    }
    return id;
#undef SF_CURRENT_WEAPON
}

/* NPCDamaged: retail 0x80057B14, 160 bytes; prototype 0x800590D8 (SIPHON.MAP). */
void NPCDamaged(int32_t npc, int32_t attacker)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    uint8_t *gobj;
    uint8_t *other;
    if (npc >= 0 && attacker >= 0) {
        gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[npc] + 52);
        other = *(uint8_t **)((uint8_t *)&gameObjectsInfo[attacker] + 52);
        if (gobj[34] == 2 && (uint8_t)(other[34] - 1) < 2) {
            **(int16_t **)(gobj + 20) = (int16_t)attacker;
            *(int32_t *)(*(uint8_t **)(gobj + 28) + 32) |= 0x100000;
        }
    }
}

/* DamageGOBJHierarchy: retail 0x8006A080, 240 bytes; prototype 0x80069238 (SIPHON.MAP). */
void DamageGOBJHierarchy(int16_t id, int16_t damage)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    SfLevelObjectRecord76 *info;
    uint8_t *gobj;
    int16_t child;
    info = gameObjectsInfo;
    gobj = *(uint8_t **)((uint8_t *)&info[id] + 52);
    child = (int16_t)*(int32_t *)((uint8_t *)&info[id] + 48);
    while (child != -1) {
        if (*(uint8_t **)((uint8_t *)&info[child] + 52) != 0) {
            DamageGOBJ(-1, damage, child, *(int16_t *)(*(uint8_t **)(gobj + 24) + 12), 15);
        }
        info = gameObjectsInfo;
        child = (int16_t)*(int32_t *)((uint8_t *)&info[child] + 48);
    }
}

/* AnimateGobjRequestHit: retail 0x8007EB38, 208 bytes; prototype 0x8007DB38 (SIPHON.MAP). */
void AnimateGobjRequestHit(void * gobj, SfAnimateHitDirection *direction, uint8_t hit)
{
    extern int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *heavy);
    extern SfAnimateRecoilEntry SfAnimateRecoilTable[];
    int32_t slot = SfAnimateGobjRecoilSlot(gobj, &hit);
    if (slot >= 0) {
        if (hit)
            SfAnimateRecoilTable[slot].hit_ticks_0c = 10;
        else
            SfAnimateRecoilTable[slot].hit_ticks_0c = 0;
        SfAnimateRecoilTable[slot].hit_active_08 = 1;
        SfAnimateRecoilTable[slot].hit_direction_10 = *direction;
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&SfAnimateRecoilTable[slot].hit_direction_10,
                             (uint32_t)(uintptr_t)&SfAnimateRecoilTable[slot].hit_direction_10);
    }
}

/* SectorActivated: retail 0x80080494, 236 bytes; prototype 0x8007FC14 (SIPHON.MAP). */
void SectorActivated(int32_t index)
{
    typedef struct { uint8_t flags; uint8_t pad; int16_t index; } SfTerrSectorData;
    extern uint8_t *gTerrSector;
    extern int16_t gVramHogCount;
    extern uint8_t gTexturePageMap[][32];
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    extern void StreamVramPage(int32_t page, int32_t clut);
    uint8_t *sector = gTerrSector + index * 60;
    uint8_t *terr = *(uint8_t **)(sector + 0);
    uint8_t *data = *(uint8_t **)(sector + 4);
    uint32_t pages = *(uint32_t *)(data + 136);
    int32_t clut;
    int32_t i;
    *(uint8_t **)(*(uint8_t **)(terr + 16) + 32) = data;
    ((SfTerrSectorData *)data)->index = (int16_t)index;
    clut = data[0] >> 4;
    if (clut >= gVramHogCount)
        EGSDebugAssert(1, 0, SfTerrainSourceFile, 345);
    for (i = 0; i < 32; i++, pages >>= 1) {
        if ((pages & 1) && gTexturePageMap[clut][i] == 0)
            StreamVramPage(i, clut);
    }
    GSAddAnim((uint32_t)(uintptr_t)terr);
}

/* ClearTerrainCachePending: retail 0x80080674, 212 bytes; prototype 0x8007FDF4 (SIPHON.MAP). */
void ClearTerrainCachePending(int32_t sector)
{
    typedef struct { uint8_t opaque_00[12]; int32_t sector; int32_t pending; } SfTerrainCacheBlock;
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern int32_t gTerrainCacheFreeBlocks;
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    int32_t i;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (((SfTerrainCacheBlock *)gTerrainCache)[i].sector == sector) {
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].pending >= 0)
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 387);
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].pending == 1)
                gTerrainCacheFreeBlocks--;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].pending = 0;
        }
    }
}

/* SfTargetAcquireNoneInterrupt: retail 0x800329E8, 52 bytes; AUTHORED name. */
void SfTargetAcquireNoneInterrupt(void)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern void TargetAcquire(void *gobj, int32_t mode);
#ifdef SF_PS1_MATCHING
    extern void *sfObjPlayerWord[] __asm__("gObjPlayer");
#define SF_OBJ_PLAYER sfObjPlayerWord[0]
#else
#define SF_OBJ_PLAYER ((void *)gObjPlayer)
#endif
    if (SfTargetAcquireNonePending)
        TargetAcquire(SF_OBJ_PLAYER, 2);
    SfTargetAcquireNonePending = 0;
#undef SF_OBJ_PLAYER
}

/* CollisionGobjSetMode: retail 0x8006E0B8, 32 bytes; prototype 0x8006E450 (SIPHON.MAP). */
int32_t CollisionGobjSetMode(uint8_t *gobj, int32_t *mode)
{
    **(int32_t **)(*(uint8_t **)(gobj + 12) + 416) = *mode;
    return 1;
}

/* SfLevelGetLoadHeader: retail 0x80017FFC, 12 bytes; AUTHORED name (sits where prototype LevelGetMenuHogHeader 0x80017BEC sits, but the body differs). */
uint8_t *SfLevelGetLoadHeader(void)
{
    extern uint8_t *levelLoadHeader;
    return levelLoadHeader;
}

/* WeaponReload: retail 0x800463D0, 152 bytes; prototype 0x800473A0 (SIPHON.MAP). */
int32_t WeaponReload(int32_t weapon)
{
    typedef struct { uint16_t reserve; uint16_t clip; } SfWeaponAmmo;
    extern uint16_t gWeaponState[][2];
    extern uint8_t gWeaponInfo[32];
    extern void InterfaceWeaponDisplayUpdate(void);
    SfWeaponAmmo *ammo = (SfWeaponAmmo *)gWeaponState[weapon];
    int32_t need;
    int32_t reserve = ammo->reserve;
    if (reserve != 0) {
        need = gWeaponInfo[weapon * 32 + 9] - ammo->clip;
        if (need > 0) {
            if (need < reserve) {
                ammo->reserve = (uint16_t)(ammo->reserve - need);
                ammo->clip = (uint16_t)(ammo->clip + need);
            } else {
                ammo->clip = (uint16_t)(ammo->clip + reserve);
                ammo->reserve = 0;
            }
            InterfaceWeaponDisplayUpdate();
            return 1;
        }
    }
    return 0;
}

/* HotboxInit: retail 0x80082FD8, 212 bytes; prototype 0x8008275C (SIPHON.MAP). */
void HotboxInit(void *root)
{
    extern void EGSDisplayGetSectorRotBoxList(void *root, uint32_t *count, uint8_t **list);
    extern void NPCInitHotBoxGenerator(int32_t id);
    uint32_t count;
    uint8_t *list;
    uint32_t i;
    EGSDisplayGetSectorRotBoxList(root, &count, &list);
    for (i = 0; i < count; i++) {
        uint8_t *box = list + i * 72;
        int32_t type = box[0];
        if (type == 16) {
            int32_t id = *(int32_t *)(box + 68);
            if (id & 0x80000000)
                NPCInitHotBoxGenerator(id & 0x7fffffff);
        }
        if (type == 18)
            *(int32_t *)(box + 68) = (int32_t)(uintptr_t)(box + (*(int32_t *)(box + 68) + 68));
    }
}

/* LevelPlaySOLMovie: retail 0x800173EC, 112 bytes; prototype 0x80017108 (SIPHON.MAP). */
void LevelPlaySOLMovie(void)
{
    typedef struct {
        char name[128];
        int16_t width;
        int16_t height;
        int16_t x;
        int16_t y;
        uint8_t flag_88;
        uint8_t flag_89;
        uint8_t opaque_8a[22];
    } SfMoviePlayRequest;
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern char SfSOLMovieFormat[];
    extern void SysPlayMovie(SfMoviePlayRequest *request);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *out, const char *format, ...);
#define SF_SOL_SPRINTF sprintf
#else
#define SF_SOL_SPRINTF sf_host_sprintf_s
#endif
    SfMoviePlayRequest movie;
    SF_SOL_SPRINTF(movie.name, SfSOLMovieFormat, gLevelNames[gSysInfo]);
#undef SF_SOL_SPRINTF
    movie.width = 320;
    movie.height = 240;
    movie.y = 40;
    movie.x = 0;
    movie.flag_88 = 1;
    movie.flag_89 = 0;
    SysPlayMovie(&movie);
}

/* GameSysClearMoveRequests: retail 0x80016EDC, 172 bytes; prototype 0x80016A38 (SIPHON.MAP). */
void GameSysClearMoveRequests(void)
{
    typedef struct { int32_t word[4]; } SfMoveRequestVector;
    extern int16_t gMoveRequestCount;
    extern uint32_t SfMoveRequests[];
    SfMoveRequestVector zero = {{0, 0, 0, 0}};
    int16_t i;
    for (i = 0; i < gMoveRequestCount; i++)
        *(SfMoveRequestVector *)(*(uint8_t **)((uint8_t *)(uintptr_t)SfMoveRequests[i] + 12) + 388) = zero;
    gMoveRequestCount = 0;
}

/* PathGetVelocity: retail 0x80022940, 84 bytes; prototype 0x8002463C (SIPHON.MAP). */
int32_t PathGetVelocity(int16_t *path)
{
    extern const char SfPathSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    int32_t velocity;
    int32_t info = 0;
    if ((uint8_t)LevelGetPathInfo(path[1], &velocity, &info) != 1)
        EGSDebugAssert(1, 0, SfPathSourceFile, 284);
    return velocity;
}

/* PathGetNumPoints: retail 0x80022994, 92 bytes; prototype 0x80024690 (SIPHON.MAP). */
int32_t PathGetNumPoints(int16_t *path)
{
    extern const char SfPathSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    int32_t velocity;
    int32_t info = 0;
    if ((uint8_t)LevelGetPathInfo(path[1], &velocity, &info) != 1)
        EGSDebugAssert(1, 0, SfPathSourceFile, 307);
    return *(int32_t *)(uintptr_t)info;
}

/* PathGetPoint: retail 0x800229F0, 184 bytes; prototype 0x800246EC (SIPHON.MAP). */
void PathGetPoint(void *path, int32_t index, int32_t *point)
{
    typedef struct { int16_t x, y, z, pad; } SfPathPoint;
    typedef struct { int32_t count; SfPathPoint *points; } SfPathInfo;
    extern const char SfPathSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    int32_t velocity;
    int32_t info = 0;
    SfPathInfo *p;
    if ((uint8_t)LevelGetPathInfo(((int16_t *)path)[1], &velocity, &info) != 1)
        EGSDebugAssert(1, 0, SfPathSourceFile, 329);
    p = (SfPathInfo *)(uintptr_t)info;
    point[0] = p->points[index].x;
    point[1] = p->points[index].y;
    point[2] = p->points[index].z;
}

/* PathHandleOneWay: retail 0x80023130, 228 bytes; prototype 0x80024E2C (SIPHON.MAP). */
uint8_t PathHandleOneWay(void *gobj, int32_t speed, int32_t mode, uint8_t *done, uint8_t *reached)
{
    extern int32_t PathHandleEx(void *gobj, int32_t speed, int32_t mode, int32_t direction, int32_t first, int32_t last, uint8_t *reached);
    uint8_t *path;
    int32_t result;
    if (gobj != 0 && (path = *(uint8_t **)((uint8_t *)gobj + 12)) != 0) {
        if (*(int32_t *)(path + 356) == PathGetNumPoints(gobj) - 1 && *(int32_t *)(path + 364) == 1) {
            result = 1;
            *reached = 0;
            *done = 1;
        } else {
            result = PathHandleEx(gobj, speed, mode, 1, -1, -1, reached);
            *done = *reached;
        }
    } else {
        result = 0;
        *reached = 0;
        *done = 1;
    }
    return (uint8_t)result;
}

/* MovementGobjMoveCAS: retail 0x8004B7C4, 184 bytes; prototype 0x8004C19C (SIPHON.MAP). */
void MovementGobjMoveCAS(int16_t id, void *arg)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void MovementCharacterRelative(int16_t id, void *arg);
    extern void MovementWorldRelative(int16_t id, void *arg);
    uint8_t *bits = *(uint8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52) + 16);
    if (bits[8] == 8) {
        SF_SPAD_STACK_ENTER();
        MovementCharacterRelative(id, arg);
        SF_SPAD_STACK_LEAVE();
    } else if (!(*(uint32_t *)bits & 0x80000)) {
        SF_SPAD_STACK_ENTER();
        MovementWorldRelative(id, arg);
        SF_SPAD_STACK_LEAVE();
    }
    SF_LOAD_DELAY();
}

/* GameCameraShakeStart: retail 0x80020724, 384 bytes; prototype 0x800220AC (SIPHON.MAP). */
void GameCameraShakeStart(uint8_t *shake, int32_t magnitude, int32_t duration, int32_t *amplitude, uint8_t *frame, int32_t *position)
{
    typedef struct { int32_t v[4]; } SfShakeVec4;
    typedef struct { uint8_t opaque_00[20]; int32_t x, y, z; } SfShakeFrameView;
    typedef struct {
        uint8_t active;
        uint8_t pad_01[3];
        int32_t magnitude;
        int32_t duration;
        SfShakeVec4 amplitude;
        uint8_t *frame;
        uint8_t own_frame[32];
        int32_t has_parent;
    } SfCameraShakeSlot;
    extern SfAddress SfCameraShakeList[];
    extern uint8_t SfCameraShakeTable[];
    SfCameraShakeSlot *s;
    int32_t i;
    if (magnitude == 0 || duration == 0 || amplitude == 0)
        return;
    if (magnitude < 0 && shake == 0)
        return;
    s = 0;
    if (shake != 0) {
        s = (SfCameraShakeSlot *)shake;
    } else {
        for (i = 0; i < 5; i++) {
            SfCameraShakeSlot *e = (SfCameraShakeSlot *)(SfCameraShakeTable + i * 68);
            if (!e->active) {
                s = e;
                break;
            }
            if (s == 0 || e->magnitude < s->magnitude)
                s = e;
        }
    }
    s->active = 1;
    s->magnitude = magnitude;
    s->duration = duration;
    s->amplitude = *(SfShakeVec4 *)amplitude;
    if (frame != 0) {
        s->frame = frame;
    } else if (position != 0) {
        s->frame = s->own_frame;
        if (s->has_parent == 0) {
            ((SfShakeFrameView *)s->frame)->x = position[0];
            ((SfShakeFrameView *)s->frame)->y = -position[1];
            ((SfShakeFrameView *)s->frame)->z = position[2];
        } else {
            EGSFrameSetPosition((SfFrame *)s->own_frame, 0, (const SfVector3 *)position);
        }
    } else {
        s->frame = 0;
    }
    if (!(uint8_t)EGSListFind(SfCameraShakeList, 0, (uint32_t)(uintptr_t)s))
        SfCameraShakeList[0] = EGSListAdd(SfCameraShakeList, (uint32_t)(uintptr_t)s);
}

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

/* FindBadCacheEntries: retail 0x8008005C, 208 bytes; prototype 0x8007F7DC (SIPHON.MAP). */
void FindBadCacheEntries(void)
{
    typedef struct { uint8_t opaque_00[12]; int32_t sector; int32_t pending; } SfTerrainCacheBlock;
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
#ifdef SF_PS1_MATCHING
    extern int16_t sfGabeSectorFar[] __asm__("gGabeSector");
    extern uint8_t *sfLevDataFar[] __asm__("gLevData");
#define SF_GABE_SECTOR sfGabeSectorFar[0]
#define SF_LEV_DATA sfLevDataFar[0]
#else
#define SF_GABE_SECTOR gGabeSector
#define SF_LEV_DATA gLevData
#endif
    int32_t i;
    int32_t sector;
    uint8_t *map = SF_LEV_DATA + (SF_GABE_SECTOR * 15 + 144);
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        SfTerrainCacheBlock *block = &((SfTerrainCacheBlock *)gTerrainCache)[i];
        sector = block->sector;
        if (block->pending <= 0 && sector != SF_GABE_SECTOR && !(uint8_t)FindSectorInNewMap((int16_t)sector, map, 1))
            DeactivateSector(sector);
    }
#undef SF_GABE_SECTOR
#undef SF_LEV_DATA
}

/* GetFuzzyDistancePoint2Point: retail 0x80079A70, 140 bytes; prototype 0x80079220 (SIPHON.MAP). */
int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

/* GameSysFuzzyDistPt2Pt: retail 0x8007FFD0, 140 bytes; prototype 0x8007F750 (SIPHON.MAP). */
int32_t GameSysFuzzyDistPt2Pt(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

/* WhereIsThisFilePlease: retail 0x8006AF74, 92 bytes; prototype 0x80069EAC (SIPHON.MAP). */
int32_t WhereIsThisFilePlease(char *name)
{
    typedef struct { uint8_t pos[4]; uint32_t size; char name[16]; } SfCdFile;
    extern int32_t EGSFileSearchCD(void *entry, const char *name);
    extern int32_t CDPosToLong(const uint8_t *position);
#ifdef SF_PS1_MATCHING
    extern int printf(const char *format, ...);
#define SF_WHERE_PRINTF printf
#else
#define SF_WHERE_PRINTF sf_host_printf_s
#endif
    SfCdFile file;
    int32_t position;
    if (EGSFileSearchCD(&file, name) != 0) {
        position = CDPosToLong(file.pos);
    } else {
        SF_WHERE_PRINTF("WhereIsThisFilePlease: Error finding file ->%s\n", name);
        position = 0;
    }
    return position;
#undef SF_WHERE_PRINTF
}

/* SHReq: retail 0x80081790, 236 bytes; prototype 0x80081038 (SIPHON.MAP). */
void SHReq(int32_t id, uint32_t active)
{
    typedef struct { int16_t id; uint8_t active; uint8_t pad; } SfSHRequest;
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfObjectsInfoWord[] __asm__("gameObjectsInfo");
#define SF_OBJECTS_INFO sfObjectsInfoWord[0]
#else
#define SF_OBJECTS_INFO gameObjectsInfo
#endif
    extern int32_t gSHCount;
    extern uint8_t gSHArray[];
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
    SfSHRequest *request;
    int32_t i;
    if ((uint8_t)active == 0 && (gobj[35] & 1))
        return;
    for (i = 0; i < gSHCount; i++) {
        if (((SfSHRequest *)gSHArray)[i].id == id) {
            ((SfSHRequest *)gSHArray)[i].active = (uint8_t)active;
            return;
        }
    }
    request = &((SfSHRequest *)gSHArray)[gSHCount++];
    request->active = (uint8_t)active;
    request->id = (int16_t)id;
    if (gSHCount == 125)
        EGSDebugAssert(1, 0, SfTerrainSourceFile, 919);
#undef SF_OBJECTS_INFO
}

/* SysStatePush: retail 0x80016020, 116 bytes; prototype 0x80015BC8 (SIPHON.MAP). */
void SysStatePush(int32_t state)
{
    extern int32_t mSystemStateDepth;
    extern int32_t mSystemStateStack[10];
    extern const char SfSystemSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    extern void SfSysStateApply(int32_t state, int32_t push);
    if (mSystemStateDepth >= 10)
        EGSDebugAssert(1, 0, SfSystemSourceFile, 1530);
    mSystemStateStack[++mSystemStateDepth] = state;
    SfSysStateApply(state, 1);
}

/* SysStatePop: retail 0x80016094, 96 bytes; prototype 0x80015C3C (SIPHON.MAP). */
void SysStatePop(void)
{
    extern int32_t mSystemStateDepth;
    extern int32_t mSystemStateStack[10];
    extern const char SfSystemSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    extern void SfSysStateApply(int32_t state, int32_t push);
    if (mSystemStateDepth <= 0)
        EGSDebugAssert(1, 0, SfSystemSourceFile, 1547);
    mSystemStateDepth--;
    SfSysStateApply(mSystemStateStack[mSystemStateDepth], 0);
}

/* SysSetState: retail 0x800160F4, 52 bytes; prototype 0x80015C9C (SIPHON.MAP). */
void SysSetState(int32_t state)
{
    extern int32_t mSystemStateDepth;
    extern int32_t mSystemStateStack[10];
    extern void SfSysStateApply(int32_t state, int32_t push);
    mSystemStateStack[mSystemStateDepth] = state;
    SfSysStateApply(state, 1);
}

/* GameCameraSetModeFollowAndWatch: retail 0x8001CB20, 176 bytes; prototype 0x8001C66C (SIPHON.MAP). */
int32_t GameCameraSetModeFollowAndWatch(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(2, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (watch != 0)
            *(SfAddress *)sf_game_camera_control.unknown_04 = watch;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(2, enabled);
    return 1;
}

/* GameCameraSetModeHang: retail 0x8001CDAC, 176 bytes; prototype 0x8001C828 (SIPHON.MAP). */
int32_t GameCameraSetModeHang(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(5, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (watch != 0)
            *(SfAddress *)sf_game_camera_control.unknown_04 = watch;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(5, enabled);
    return 1;
}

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

/* CollisionDetectorReorderInList: retail 0x8006E60C, 88 bytes; prototype 0x8006E974 (SIPHON.MAP). */
int32_t CollisionDetectorReorderInList(void *node_view, int32_t index, void *head_view)
{
    CollisionDetectorRemoveFromList(node_view, head_view);
    CollisionDetectorAddToList(node_view, index, head_view);
    return 1;
}

/* CollisionGobjGetMode: retail 0x8006E664, 68 bytes; prototype 0x8006E9CC (SIPHON.MAP). */
int32_t CollisionGobjGetMode(uint8_t *gobj, int32_t *mode)
{
    uint8_t *info;
    int32_t *current;
    if (gobj == 0)
        return 0;
    info = *(uint8_t **)(gobj + 12);
    if (info == 0)
        return 0;
    current = *(int32_t **)(info + 416);
    if (current != 0) {
        *mode = *current;
        return 1;
    }
    return 0;
}

/* PlayerCameraModeCAS: retail 0x80025B90, 116 bytes; prototype 0x800275C4 (SIPHON.MAP). */
void PlayerCameraModeCAS(int16_t id, int32_t event)
{
    extern int32_t gCASJoystickGobjID;
    if (id < 0 || id != gCASJoystickGobjID)
        return;
    switch (event) {
    case 27:
    case 28:
    case 31:
    case 94:
        GameCameraSetModeFixedDirection(1, 0, 0);
        break;
    case 32:
    case 33:
    case 63:
    case 69:
        GameCameraSetModeFixedDirection(0, 0, 0);
        break;
    }
}

/* GameCameraSetModeSnapToWall: retail 0x8001CC64, 328 bytes; prototype 0x8001C794 (SIPHON.MAP). */
int32_t GameCameraSetModeSnapToWall(uint8_t enabled, SfAddress object, SfVector3 *position, int32_t extra, uint8_t option)
{
    extern int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra);
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    int32_t mode = 4;
    if ((uint8_t)SfGameCameraModeRequest(&enabled, 4, position, extra) != 0) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (position != 0) {
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, position);
        } else {
            SfVector3 wall;
            wall.word[0] = *(uint32_t *)(**(uint8_t ***)gCamera + 20);
            wall.word[1] = *(uint32_t *)(**(uint8_t ***)gCamera + 24);
            wall.word[2] = *(uint32_t *)(**(uint8_t ***)gCamera + 28);
            wall.word[1] = 0u - wall.word[1];
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, &wall);
        }
        *(SfFrame **)(sf_game_camera_control.unknown_04 + 8) = (SfFrame *)(sf_game_camera_control.unknown_04 + 48);
        if ((uint8_t)sub_8001C780(mode, enabled, &checked_option, &context) == 1)
            sub_8001B584(context, enabled, checked_option);
        sub_8001C838(mode, enabled);
    }
    return 1;
}

/* GameSysTableHook: retail 0x80016AFC, 24 bytes; prototype 0x800165F4 (SIPHON.MAP). */
void GameSysTableHook(void)
{
    extern char tcOverlay[];
#ifdef SF_PS1_MATCHING
    extern char *sfSysInfoTable[] __asm__("gSysInfo");
#define SF_SYS_INFO_TABLE sfSysInfoTable
#else
#define SF_SYS_INFO_TABLE ((char **)(void *)SF_MAIN_A_LAUNDER(&gSysInfo))
#endif
    SF_SYS_INFO_TABLE[1] = tcOverlay + 40;
#undef SF_SYS_INFO_TABLE
}

/* GameCameraSetCollision: retail 0x80020224, 16 bytes; prototype 0x8001FED4 (SIPHON.MAP). */
int32_t GameCameraSetCollision(uint8_t collision)
{
    ((uint8_t *)&sf_game_camera_control)[0x84] = collision;
    return 1;
}

/* GameCameraToggleCollision: retail 0x80020234, 36 bytes; prototype 0x8001FEE4 (SIPHON.MAP). */
int32_t GameCameraToggleCollision(void)
{
    uint8_t *collision = (uint8_t *)&sf_game_camera_control + 0x84;
    *collision = *collision != 1;
    return 1;
}

/* GameCameraShakeStop: retail 0x800208CC, 8 bytes; prototype 0x80022254 (SIPHON.MAP). */
void GameCameraShakeStop(int32_t *shake)
{
    shake[1] = 0;
}

/* GameCameraGetTransitionTime: retail 0x800208D4, 16 bytes; prototype 0x8002225C (SIPHON.MAP). */
int32_t GameCameraGetTransitionTime(void)
{
    return *(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x200);
}

/* GameCameraSetTransitionTime: retail 0x800208E4, 16 bytes; prototype 0x8002226C (SIPHON.MAP). */
void GameCameraSetTransitionTime(int32_t time)
{
    *(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x200) = time;
}

/* SysExeTickGetTimerTicks: retail 0x80016950, 68 bytes; prototype 0x8001648C (SIPHON.MAP). */
int32_t SysExeTickGetTimerTicks(int32_t id)
{
    typedef struct { int32_t id; int32_t ticks; int32_t pad; } SfExeTick;
    extern int32_t SfSysExeTickQueue[];
    int32_t i;
    SfExeTick *tick;
    for (i = 0, tick = (SfExeTick *)SfSysExeTickQueue; i < 16; i++, tick++) {
        if (tick->id == id)
            return tick->ticks;
    }
    return 0;
}

/* GameSysRequestMove: retail 0x80016D34, 108 bytes; prototype 0x80016890 (SIPHON.MAP). */
void GameSysRequestMove(uint32_t gobj)
{
    extern int16_t gMoveRequestCount;
    extern uint32_t SfMoveRequests[];
    extern const char SfGameSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    if (gMoveRequestCount >= 30)
        EGSDebugAssert(1, 0, SfGameSourceFile, 415);
    SfMoveRequests[gMoveRequestCount++] = gobj;
}

/* LevelZoom2: retail 0x800177A8, 36 bytes; prototype 0x800174A8 (SIPHON.MAP). */
void LevelZoom2(uint8_t *level)
{
    extern void TerrainZoom(int32_t *position, int32_t sector);
    TerrainZoom((int32_t *)level, *(int32_t *)(level + 12));
}

/* CameraAccessFrameInfo: retail 0x800189FC, 116 bytes; prototype 0x8001863C (SIPHON.MAP). */
uint8_t CameraAccessFrameInfo(uint8_t *camera, int32_t frame, int32_t which, int32_t access)
{
    extern int32_t SfCameraAccessInfo(int32_t frame, uint8_t *info, int32_t access, uint8_t *current);
    uint8_t *info;
    int32_t result;
    *(uint32_t *)(camera + 3348) = *(uint32_t *)(camera + 12);
    switch (which) {
    case 0:
        info = camera + 12;
        break;
    case 1:
        info = camera + 152;
        break;
    case 2:
        info = camera + 292;
        break;
    default:
        result = 0;
        goto done;
    }
    result = SfCameraAccessInfo(frame, info, access, camera + 3348);
done:
    return (uint8_t)result;
}

/* GameCameraSetScrimScrollRate: retail 0x800220D4, 76 bytes; prototype 0x80023D24 (SIPHON.MAP). */
void GameCameraSetScrimScrollRate(int32_t rate)
{
    extern void iScrimRemoveVRAMScroll(void);
    if (*(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x9C) > 0 || rate == 0)
        iScrimRemoveVRAMScroll();
    *(int32_t *)(SF_MAIN_A_LAUNDER(&sf_game_camera_control) + 0x9C) = -rate;
}

/* TargetAcquireNoneCAS: retail 0x80032BA8, 124 bytes; prototype 0x80033994 (SIPHON.MAP). */
void TargetAcquireNoneCAS(int16_t id, int32_t message)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern void TargetAcquire(void *gobj, int32_t mode);
    extern void SfTargetAcquireNoneInterrupt(void);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfObjectsInfoWord[] __asm__("gameObjectsInfo");
    extern uint8_t SfTargetAcquireNonePendingView[];
#define SF_OBJECTS_INFO sfObjectsInfoWord[0]
#define SF_PENDING_ADDRESS SfTargetAcquireNonePendingView
#else
#define SF_OBJECTS_INFO gameObjectsInfo
#define SF_PENDING_ADDRESS (&SfTargetAcquireNonePending)
#endif
    void *gobj = *(void **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
    if (message == 66) {
        SfTargetAcquireNonePending = 1;
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)SfTargetAcquireNoneInterrupt, 5, (uint32_t)(uintptr_t)SF_PENDING_ADDRESS);
    } else {
        TargetAcquire(gobj, 2);
    }
#undef SF_OBJECTS_INFO
#undef SF_PENDING_ADDRESS
}

/* NPCDeadContactTheLiving: retail 0x80058E58, 360 bytes; prototype 0x8005A288 (SIPHON.MAP). */
void NPCDeadContactTheLiving(uint8_t *dead)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfObjectsInfoWord[] __asm__("gameObjectsInfo");
#define SF_OBJECTS_INFO sfObjectsInfoWord[0]
#else
#define SF_OBJECTS_INFO gameObjectsInfo
#endif
    int32_t *pos = *(int32_t **)(dead + 12);
    int32_t id;
    int32_t i;
    uint8_t *npc;
    uint8_t *ai;
    int32_t dist;
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        npc = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
        if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) > 0 && (ai = *(uint8_t **)(npc + 28)) != 0) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)*(int32_t **)(npc + 12), (uint32_t)(uintptr_t)pos, (uint32_t)(uintptr_t)&dist);
            if (dist < 480 && ai[72] != 2)
                NPCSetAwarenessLevel(npc, 1, 0, 1);
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
#undef SF_OBJECTS_INFO
}

/* LosTransformFaceToWorld: retail 0x80078BD0, 548 bytes; prototype 0x80078454 (SIPHON.MAP). */
void LosTransformFaceToWorld(uint8_t *face, SfMatrix32 *matrix)
{
    typedef struct { int32_t x, y, z; } SfLosVector;
#define LOS_VERTEX(k) (*(int16_t **)(face + 20 + (k) * 4))
#define LOS_TRANSLATION(i) (((int32_t *)matrix)[5 + (i)])
#define LOS_TRANSFORM_VERTEX(k) \
    v.x = LOS_VERTEX(k)[0]; \
    v.y = LOS_VERTEX(k)[1]; \
    v.z = LOS_VERTEX(k)[2]; \
    ApplyMatrixLV(matrix, (const SfVector3 *)&v, (SfVector3 *)&v); \
    v.x += LOS_TRANSLATION(0); \
    v.y += LOS_TRANSLATION(1); \
    v.z += LOS_TRANSLATION(2); \
    LOS_VERTEX(k)[0] = (int16_t)v.x; \
    LOS_VERTEX(k)[1] = (int16_t)v.y; \
    LOS_VERTEX(k)[2] = (int16_t)v.z
    SfLosVector v;
    LOS_TRANSFORM_VERTEX(0);
    LOS_TRANSFORM_VERTEX(1);
    LOS_TRANSFORM_VERTEX(2);
#undef LOS_TRANSFORM_VERTEX
#undef LOS_TRANSLATION
#undef LOS_VERTEX
}

/* CameraSetMode: retail 0x800184BC, 840 bytes; prototype 0x800180FC (SIPHON.MAP). */
uint8_t CameraSetMode(uint8_t *cam, uint8_t *mode, uint8_t *info)
{
    typedef struct {
        uint8_t kind;
        uint8_t pad[3];
        int32_t type;
        int32_t data;
        int32_t moveIndex;
        uint32_t moveType;
        int32_t target;
        int32_t targetType;
    } CamModeEntry;
    extern void EGSMiscMemcpy(void *destination, void *source, int32_t words);
    uint8_t *oldMode = 0;
    uint8_t ok = 1;
    int32_t i;
    uint8_t *dst;
    uint8_t *src;
    CamModeEntry *ent;

    if (info == 0)
        ok = (uint8_t)(*(uint8_t **)(cam + 3396) != 0);
    else
        *(uint8_t **)(cam + 3396) = info;

    if (ok == 1) {
        oldMode = *(uint8_t **)(cam + 8);
        *(uint8_t **)(cam + 8) = mode;
        for (i = 0; i < 9; i++) {
            dst = cam + 432 + i * 324;
            src = *(uint8_t **)(cam + 3396) + 8 + i * 48;
            ent = (CamModeEntry *)(*(uint8_t **)(cam + 8) + 12) + i;
            if (dst != 0 && src != 0 && ent != 0) {
                dst[0] = ent->kind;
                *(int32_t *)(dst + 4) = ent->type;
                *(int32_t *)(dst + 8) = ent->data;
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                } else {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 160) = *(int32_t *)(dst + 192) = 0x80000001;
                    *(int32_t *)(dst + 164) = *(int32_t *)(dst + 196) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 176) = *(int32_t *)(dst + 208) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 180) = *(int32_t *)(dst + 212) = 0x7FFFFFFF;
                }
                EGSMiscMemcpy(dst + 220, src, 12);
                EGSMiscMemcpy(dst + 268, src, 12);
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 140) = 0;
                } else {
                    *(int32_t *)(dst + 140) = 0;
                    *(int32_t *)(dst + 144) = 0;
                    *(int32_t *)(dst + 148) = 0;
                }
            } else {
                ok = 0;
            }
        }
    }
    if (ok == 1) {
        if (cam[2052] == 1) {
            *(int32_t *)(cam + 3356) = **(int32_t **)(cam + 3396);
            cam[3392] = 1;
            CameraAccessMoveInfo((SfCamera *)cam, 1, 5, 1);
        }
        for (i = 0; i < 9; i++) {
            uint8_t moveOk;
            uint8_t targetOk;
            int32_t moveSrc;
            int32_t targetVec;
            int32_t targetVal;
            dst = cam + 432 + i * 324;
            ent = (CamModeEntry *)(*(uint8_t **)(cam + 8) + 12) + i;
            if (ent->moveType < 2)
                moveOk = (uint8_t)CameraAccessMoveInfo((SfCamera *)cam, 0, ent->moveIndex, ent->moveType);
            else
                moveOk = 0;
            moveSrc = *(int32_t *)(cam + 3372);
            targetOk = 0;
            if (ent->target != -1 && ent->targetType != -1)
                targetOk = CameraAccessFrameInfo(cam, 0, ent->target, ent->targetType);
            targetVec = *(int32_t *)(cam + 3372);
            targetVal = *(int32_t *)(cam + 3352);
            if (moveOk == 1)
                *(int32_t *)(dst + 316) = moveSrc;
            else if (targetOk == 1 && ent->targetType != 0)
                *(int32_t *)(dst + 316) = targetVec;
            else
                *(int32_t *)(dst + 316) = 0;
            if (targetOk == 1 && ent->targetType == 0)
                *(int32_t *)(dst + 320) = targetVal;
            else
                *(int32_t *)(dst + 320) = 0;
        }
    }
    if (ok == 1 && *(uint8_t **)(cam + 8) != oldMode)
        ok = (**(uint8_t (**)(uint8_t *))*(uint8_t **)(cam + 8))(cam);
    return ok;
}

/* ActivateSector: retail 0x80081A30, 644 bytes; prototype 0x800812D8 (SIPHON.MAP). */
void ActivateSector(int32_t index, uint8_t kind)
{
    typedef struct SfAsTerr {
        uint8_t *sector;
        SfAddress parts[14];
    } SfAsTerr;
    typedef struct SfAsCounts { int16_t c[4]; } SfAsCounts;
    typedef struct SfAsMap { int32_t w0; uint8_t loc[4]; uint8_t pad_08[8]; } SfAsMap;
    extern uint8_t *gTerrSector;
    extern uint8_t *gSectorMap;
    extern int32_t gSectorsPerBlock;
    extern uint8_t gUsePCFiles;
    extern int32_t AllocateFromTerrainCache(uint8_t *sector, uint8_t *map, SfAddress **blocks);
    extern int32_t CdPosToInt(void *position);
    extern void SectorActivated(int32_t index);
    extern void TerrainPartCallback(uint8_t *request);
    extern void TerrainStreamCallback(uint8_t *request);
    extern uint32_t *StreamRequest(uint32_t destination, int32_t sector, uint32_t sectors, int32_t flags, void *callback, uint32_t context);
    SfAsTerr *terr = &((SfAsTerr *)gTerrSector)[index];
    uint8_t *sector = terr->sector;
    SfAddress *blocks[4];
    SfAsCounts counts;
    SfAsMap *map;
    int32_t n;
    int32_t last;
    int32_t pos;
    int32_t i;

    if (*(int8_t *)(*(uint8_t **)(sector + 16) + 35) == -128)
        goto activated;
    map = &((SfAsMap *)gSectorMap)[index];
    n = AllocateFromTerrainCache(sector, (uint8_t *)map, blocks);
    if (n == 0)
        return;
    if (n < 0) {
        *(uint32_t *)(*(uint8_t **)(sector + 16) + 32) |= 0x80000000;
        SectorActivated(index);
        return;
    }
    last = n - 1;
    {
        SfAsCounts init;
        init.c[0] = (int16_t)gSectorsPerBlock;
        init.c[1] = (int16_t)gSectorsPerBlock;
        init.c[2] = (int16_t)gSectorsPerBlock;
        init.c[3] = (int16_t)gSectorsPerBlock;
        counts = init;
    }
    pos = CdPosToInt(map->loc);
    for (i = 0; i < n; i++)
        terr->parts[i] = *blocks[i];
    for (i = last; i > 0; i--) {
        if (*blocks[i - 1] + (gSectorsPerBlock << 11) == *blocks[i]) {
            counts.c[i - 1] = (int16_t)(counts.c[i - 1] + counts.c[i]);
            counts.c[i] = 0;
            if (i == last) {
                last = i - 1;
                n--;
            }
        }
    }
    for (i = 0; i < n;) {
        if (counts.c[i] != 0)
            StreamRequest(*blocks[i], pos, (uint32_t)counts.c[i], kind, i < last ? (void *)TerrainPartCallback : (void *)TerrainStreamCallback, (uint32_t)index);
        i++;
        if (gUsePCFiles)
            pos += gSectorsPerBlock << 11;
        else
            pos += gSectorsPerBlock;
    }
    return;
activated:
    SectorActivated(index);
}

/* GameCameraSetModeRail: retail 0x8001D1F0, 172 bytes; prototype 0x8001CBBC (SIPHON.MAP). */
void GameCameraSetModeRail(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(11, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (watch != 0)
            *(SfAddress *)sf_game_camera_control.unknown_04 = watch;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(11, enabled);
}

/* GameCameraSetModeFirstPerson: retail 0x8001D0AC, 324 bytes; prototype 0x8001CB28 (SIPHON.MAP). */
void GameCameraSetModeFirstPerson(uint8_t enabled, SfAddress object, SfVector3 *position, int32_t extra, uint8_t option)
{
    extern int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra);
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    int32_t mode = 10;
    if ((uint8_t)SfGameCameraModeRequest(&enabled, 10, position, extra) != 0) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        if (position != 0) {
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, position);
        } else {
            SfVector3 wall;
            wall.word[0] = *(uint32_t *)(**(uint8_t ***)gCamera + 20);
            wall.word[1] = *(uint32_t *)(**(uint8_t ***)gCamera + 24);
            wall.word[2] = *(uint32_t *)(**(uint8_t ***)gCamera + 28);
            wall.word[1] = 0u - wall.word[1];
            EGSFrameSetPosition((SfFrame *)(sf_game_camera_control.unknown_04 + 48), 0, &wall);
        }
        *(SfFrame **)(sf_game_camera_control.unknown_04 + 8) = (SfFrame *)(sf_game_camera_control.unknown_04 + 48);
        if ((uint8_t)sub_8001C780(mode, enabled, &checked_option, &context) == 1)
            sub_8001B584(context, enabled, checked_option);
        sub_8001C838(mode, enabled);
    }
}

/* MovementRemoveGobj: retail 0x80048A70, 156 bytes; prototype 0x800495D0 (SIPHON.MAP). */
int32_t MovementRemoveGobj(uint8_t *gobj)
{
    extern uint8_t *SfMovementInitWord;
    uint8_t *walk;
    uint8_t *prev;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0)
        return 0;
    walk = SfMovementInitWord;
    prev = 0;
    while (walk != gobj) {
        if (walk == 0)
            break;
        prev = walk;
        walk = *(uint8_t **)(*(uint8_t **)(walk + 12) + 420);
    }
    if (walk == 0)
        return 0;
    if (prev == 0)
        SfMovementInitWord = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 420);
    else
        *(uint8_t **)(*(uint8_t **)(prev + 12) + 420) = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 420);
    return 1;
}

/* InterfaceDeleteBomb: retail 0x8003CE88, 72 bytes; prototype 0x8003D4F4 (SIPHON.MAP). */
void InterfaceDeleteBomb(void)
{
    extern SfBombPoly mBombPoly;
    extern SfBombPosition mBombPosition;
    mBombPoly.xy[0] = mBombPoly.xy[1] = mBombPoly.xy[2] = mBombPoly.xy[3] = 0x04000400;
    mBombPosition.x = 0;
    mBombPosition.y = 0;
    mBombPosition.z = 0;
}

/* InterfaceRadarIsOn: retail 0x8003CA68, 12 bytes; prototype 0x8003D0DC (SIPHON.MAP). */
uint8_t InterfaceRadarIsOn(void)
{
    extern uint8_t sf_lower_radar_enabled_byte;
    return sf_lower_radar_enabled_byte;
}

/* SYSCasInit: retail 0x80027E2C, 36 bytes; prototype 0x80029274 (SIPHON.MAP). */
void SYSCasInit(void)
{
    extern uint8_t SfCASNotifyData[16];
    extern int16_t mCASDelayGobjID;
    extern uint32_t mCASDelayTime;
    extern uint32_t mCASDelayStartTime;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfCASGobjListWord __asm__("mCASGobjList");
#define SF_CAS_GOBJ_LIST sfCASGobjListWord
#else
#define SF_CAS_GOBJ_LIST mCASGobjList[0]
#endif
    *(uint32_t *)(SfCASNotifyData + 4) = 0;
    SF_CAS_GOBJ_LIST = 0;
    mCASDelayGobjID = -1;
    mCASDelayTime = 0;
    mCASDelayStartTime = 0;
#undef SF_CAS_GOBJ_LIST
}

/* AnimateGobj: retail 0x8007EC08, 80 bytes; prototype 0x8007DC08 (SIPHON.MAP). */
void AnimateGobj(void *gobj, uint8_t animation, uint8_t heavy)
{
    extern int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *heavy);
    extern SfAnimateRecoilEntry SfAnimateRecoilTable[];
    int32_t slot = SfAnimateGobjRecoilSlot(gobj, &heavy);
    /* Byte 33 of the preceding 96-byte table entry (exact field of the original layout unknown). */
    if (slot >= 0)
        ((uint8_t *)SfAnimateRecoilTable)[slot * 96 - 63] = animation;
}

/* iDeleteTargetCursor: retail 0x8003E87C, 140 bytes; prototype 0x8003EE40 (SIPHON.MAP). */
void iDeleteTargetCursor(void)
{
    extern int16_t mTargetCursorPosition[4];
    extern uint32_t SfTargetCursorPolys[];
    extern int32_t SfTargetCursorActive;
    SfDisplayView *view = *(SfDisplayView **)gCamera;
    int32_t i;
    uint32_t *poly;
    if (mTargetCursorPosition[3] != 0) {
        for (i = 0, poly = SfTargetCursorPolys; i < 36; i++, poly += 6) {
            if (*poly != 0)
                EGSDisplayDeletePoly(view, poly);
        }
        mTargetCursorPosition[3] = 0;
    }
    SfTargetCursorActive = 0;
}

/* iAnimateDirectionSprites: retail 0x80040F04, 216 bytes; prototype 0x800412A0 (SIPHON.MAP). */
void iAnimateDirectionSprites(int32_t frame)
{
    int32_t step = 180 - frame * 15;
    int32_t i;
    SfUiDirectionSprite *sprite;
    for (i = 0; i < 5; i++) {
        sprite = &sf_ui_direction_first[i];
        EGSTextureSetSpriteTransparency((SfSprite *)sprite, 1);
        if (sprite->field.y > -256)
            sprite->field.y = (int16_t)(sprite->field.y + step);
    }
    for (i = 0; i < 8; i++) {
        sprite = &sf_ui_direction_second[i];
        EGSTextureSetSpriteTransparency((SfSprite *)sprite, 1);
        if (sprite->field.x > -256)
            sprite->field.x = (int16_t)(sprite->field.x - step);
    }
}

/* GameCameraSetModeStrafe: retail 0x8001CF84, 148 bytes; prototype 0x8001C9E4 (SIPHON.MAP). */
int32_t GameCameraSetModeStrafe(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(8, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(8, enabled);
    return 1;
}

/* GameCameraSetModeTarget: retail 0x8001D018, 148 bytes; prototype 0x8001CA78 (SIPHON.MAP). */
int32_t GameCameraSetModeTarget(uint8_t enabled, SfAddress object, int8_t option)
{
    uint8_t checked_option = (uint8_t)option;
    uint32_t context;
    if ((uint8_t)sub_8001C780(9, enabled, &checked_option, &context) == 1) {
        if (object != 0)
            sf_game_camera_control.activation_object = object;
        sub_8001B584(context, enabled, checked_option);
    }
    sub_8001C838(9, enabled);
    return 1;
}

/* TerrainGetSectorIdByName: retail 0x80082044, 116 bytes; prototype 0x800818FC (SIPHON.MAP). */
int32_t TerrainGetSectorIdByName(char *name)
{
    typedef struct { char *name; uint8_t loc[4]; uint8_t pad_08[8]; } SfSectorMapEntry;
    extern uint8_t *gSectorMap;
    extern int32_t gTerrSectorCount;
#ifdef SF_PS1_MATCHING
    extern int strcmp(const char *a, const char *b);
#define SF_STRCMP strcmp
#else
#define SF_STRCMP sf_main_a_host_strcmp
#endif
    int32_t i;
    for (i = 0; i < gTerrSectorCount; i++) {
        SfSectorMapEntry *entry = &((SfSectorMapEntry *)gSectorMap)[i];
        if (SF_STRCMP(entry->name, name) == 0)
            return i;
    }
    return -1;
#undef SF_STRCMP
}

/* TerrainGetOriginalId: retail 0x800820B8, 28 bytes; prototype 0x80081970 (SIPHON.MAP). */
int32_t TerrainGetOriginalId(int32_t sector)
{
    typedef struct { char *name; uint8_t loc[4]; uint8_t pad_08[2]; uint8_t original_id; uint8_t pad_0b[5]; } SfSectorMapEntry;
    extern uint8_t *gSectorMap;
    return ((SfSectorMapEntry *)gSectorMap)[sector].original_id;
}

/* SfGameSysLetterBoxCallback: retail 0x80016F88, 8 bytes; AUTHORED name. */
void SfGameSysLetterBoxCallback(void)
{
}

/* GameSysSetLetterBoxMode: retail 0x80016F90, 188 bytes; prototype 0x80016C60 (SIPHON.MAP). */
void GameSysSetLetterBoxMode(int32_t mode)
{
    extern int32_t InterfaceSetMode(int32_t mode);
    extern void EGSDisplayFromLetterbox(void (*callback)(void));
    extern void EGSDisplayToLetterbox(void (*callback)(void));
    extern int32_t gInterfaceCurrentMode[];
    extern void SfGameSysLetterBoxCallback(void);
    switch ((uint32_t)mode) {
    case 0:
        InterfaceSetMode(1);
        EGSDisplayFromLetterbox(SfGameSysLetterBoxCallback);
        break;
    case 1:
        InterfaceSetMode(0);
        EGSDisplayToLetterbox(SfGameSysLetterBoxCallback);
        break;
    case 2:
        InterfaceSetMode(0);
        EGSDisplayToLetterbox(0);
        break;
    case 3:
        EGSDisplayFromLetterbox(0);
        if (gInterfaceCurrentMode[0] == 0)
            InterfaceSetMode(1);
        break;
    }
}

/* GameCameraSetMode: retail 0x8001D384, 272 bytes; prototype 0x8001D354 (SIPHON.MAP). */
void GameCameraSetMode(int32_t mode, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t extra, uint8_t enabled, int8_t option)
{
    extern int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra);
    extern void SfGameCameraModeConfigure(SfAddress context, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t option);
    uint32_t context;
    if (kind == 2 && (uint8_t)SfGameCameraModeRequest(&enabled, mode, position, extra) == 0)
        return;
    SfGameCameraModeConfigure(((SfAddress *)(uintptr_t)sf_game_camera_control.mode_contexts_78)[mode], kind, a2, a3, position, a5, (uint8_t)option);
    if ((uint8_t)sub_8001C780(mode, enabled, (uint8_t *)&option, &context) == 1)
        sub_8001B584(context, enabled, (uint8_t)option);
    sub_8001C838(mode, enabled);
}

/* InterfaceCountdownUpdate: retail 0x80040088, 160 bytes; prototype 0x80040494 (SIPHON.MAP). */
void InterfaceCountdownUpdate(void)
{
    extern int32_t SfCountdownPaused;
    extern int32_t SfCountdownStep;
    extern int32_t SfCountdownTimer;
    extern int32_t SfCountdownCallback;
    extern uint16_t SfCountdownTextId;
    extern void InterfaceCountdownDisplay(void);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    if (SfCountdownPaused == 0)
        return;
    if (SfCountdownStep > SfCountdownTimer) {
        ((void (*)(void))(uintptr_t)SfCountdownCallback)();
        SfCountdownStep = SfCountdownTimer = 0x7FFFFFFF;
    } else {
        SfCountdownTimer = SfCountdownTimer - 1;
        if (SfCountdownTextId != 0xFFFF) {
            InterfaceCountdownDisplay();
            SysPostMessage(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
        }
    }
}

/* SfInterfaceCountdownStartCallback: retail 0x80040128, 44 bytes; AUTHORED name. */
void SfInterfaceCountdownStartCallback(void)
{
    extern int32_t SfCountdownStartA;
    extern int32_t SfCountdownStartB;
    extern int32_t SfCountdownStartC;
    extern void InterfaceStartCountdown(int16_t a, int16_t b, int32_t c);
    InterfaceStartCountdown((int16_t)SfCountdownStartA, (int16_t)SfCountdownStartB, SfCountdownStartC);
}

/* PlayerShootCASAnimCB: retail 0x80025D04, 248 bytes; prototype 0x80027738 (SIPHON.MAP). */
void PlayerShootCASAnimCB(int16_t id)
{
    extern int32_t gPlayerOffset;
    extern uint8_t mShootReqFlag;
    extern void iWeaponShootCB(void);
    uint8_t *gobj;
    uint32_t flags;
    int32_t delay;
    if (id != gPlayerOffset)
        return;
    gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    flags = **(uint32_t **)(gobj + 16);
    delay = 20;
    if (flags & 2)
        delay = 5;
    else if (flags & 4)
        delay = 20;
    else if (flags & 8)
        delay = 10;
    if (**(uint32_t **)(gobj + 16) & 0x100000)
        delay += 3;
    if (mShootReqFlag == 1) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iWeaponShootCB, delay, 0);
        mShootReqFlag = 2;
    } else if (mShootReqFlag == 0) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iWeaponShootCB, delay, 0);
        mShootReqFlag = 3;
    }
}

/* ObjectBigExplosionFX: retail 0x8002A9A8, 268 bytes; prototype 0x8002BC38 (SIPHON.MAP). */
void ObjectBigExplosionFX(int16_t id, int32_t *position, int32_t radius, int32_t shake, int32_t flash)
{
    extern int32_t gExploShakeVector[4];
    extern int32_t gExploDir[4];
    extern void ParticleExplosion(int32_t particle_group, int32_t *position, int32_t *direction, int32_t radius, int32_t count);
    extern void EGSDisplaySetFlashTime(int32_t frames);
#define SF_EXPLO_MATRIX (*(uint8_t **)(*(uint8_t **)(*(uint8_t **)((uint8_t *)record + 52) + 8) + 12))
    if (position != 0) {
        uint8_t *record = (uint8_t *)((uintptr_t)(id * 76) + (uintptr_t)gameObjectsInfo);
        position[0] = *(int32_t *)(SF_EXPLO_MATRIX + 20);
        position[1] = *(int32_t *)(SF_EXPLO_MATRIX + 24);
        position[2] = *(int32_t *)(SF_EXPLO_MATRIX + 28);
        position[1] = -position[1];
        ParticleExplosion(-1, position, gExploDir, radius, 1);
    }
#undef SF_EXPLO_MATRIX
    GameCameraShakeStart(0, shake, 1, gExploShakeVector, 0, position);
    EGSDisplaySetFlashTime(flash);
}

/* ObjectRefMultiSYSPOSTMSG0: retail 0x8002A890, 280 bytes; prototype 0x8002BB20 (SIPHON.MAP). */
void ObjectRefMultiSYSPOSTMSG0(int16_t id, uint8_t type, uint8_t message)
{
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    int16_t ref = id;
    uint8_t more = 1;
    do {
        ref = (int16_t)*(int32_t *)((uint8_t *)&gameObjectsInfo[ref] + 48);
        if (ref != -1) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[ref] + 52);
            if (gobj != 0 && gobj[34] == 4)
                more = 0;
            SysPostMessage(type, message, id, ref, 0, 0, 0, 0);
        } else {
            more = 0;
        }
    } while (more);
}

/* PlayerClimbDownCAS: retail 0x80024E84, 272 bytes; prototype 0x80026A0C (SIPHON.MAP). */
void PlayerClimbDownCAS(int16_t id, int32_t message)
{
    extern void CollisionGobjReleaseModeGrabCAS(int16_t id, int32_t message);
    typedef struct { int32_t x, y, z; } SfClimbVector;
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    SfClimbVector v;
#define SF_CLIMB_MATRIX (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))
    v.x = SF_CLIMB_MATRIX[2];
    v.y = SF_CLIMB_MATRIX[5];
    v.z = SF_CLIMB_MATRIX[8];
    v.y = -v.y;
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
#undef SF_CLIMB_MATRIX
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)&v, (uint32_t *)(*(uint8_t **)(gobj + 12) + 192));
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2(v.x, v.z);
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = 0;
    CollisionGobjReleaseModeGrabCAS(id, message);
    CASRequestAction(id, 32);
}

/* SniperUpdate: retail 0x80030574, 272 bytes; prototype 0x800311F4 (SIPHON.MAP). */
void SniperUpdate(void)
{
    extern uint8_t mSniperCameraIsActive;
    extern int16_t SfSniperViewFlagA;
    extern int16_t SfSniperViewFlagB;
    extern int32_t gPlayerOffset;
    extern void SniperCheckLOS(void *gobj);
#ifdef SF_PS1_MATCHING
    extern uint8_t sfSniperCamFar[] __asm__("gSniperCam");
#define gSniperCam (*(SfGsCameraDisplayHead *)sfSniperCamFar)
#endif
    if (gSniperMode != 0)
        SniperCheckLOS(*(void **)((uint8_t *)&gameObjectsInfo[gPlayerOffset] + 52));
    if (mSniperCameraIsActive == 0 && SfSniperViewFlagB != 0 && SfSniperViewFlagA != 0) {
        mSniperCameraIsActive = 1;
        CameraActivateAndDisplay((SfCamera *)&gSniperCam, 1);
    } else if (mSniperCameraIsActive != 0 && (SfSniperViewFlagB == 0 || SfSniperViewFlagA == 0)) {
        *(int32_t *)(SF_MAIN_A_LAUNDER(&gSniperCam) + 3356) = 827;
        CameraAccessMoveInfo((SfCamera *)&gSniperCam, 1, 8, 0);
        mSniperCameraIsActive = 0;
        CameraActivateAndDisplay((SfCamera *)&gSniperCam, 0);
    }
#ifdef SF_PS1_MATCHING
#undef gSniperCam
#endif
}

/* NPCPutAllOnRadar: retail 0x8005ABC8, 316 bytes; prototype 0x8005BDF8 (SIPHON.MAP). */
void NPCPutAllOnRadar(int32_t on)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern int32_t gNpcAllOnRadarFlag;
    extern void InterfaceAddNPC(int32_t index);
    int32_t id;
    int32_t i;
    uint8_t *gobj;
    if (on == gNpcAllOnRadarFlag)
        return;
    gNpcAllOnRadarFlag = on;
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
        if (!(*(uint32_t *)(*(uint8_t **)(gobj + 20) + 4) & 8)) {
            if (on)
                InterfaceAddNPC(*(int16_t *)(gobj + 2));
            else
                InterfaceRemoveNPC(*(int16_t *)(gobj + 2));
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
}

/* WeaponGetSaveInfo: retail 0x800478D0, 316 bytes; prototype 0x800484A4 (SIPHON.MAP). */
int32_t WeaponGetSaveInfo(int16_t *data)
{
    typedef struct { uint8_t opaque_00[20]; int32_t x, y, z; uint8_t opaque_20[4]; } SfPickupFrame;
    typedef struct { int16_t x, y, z; uint16_t id; } SfWeaponSaveEntry;
    SfWeaponSaveEntry *out = (SfWeaponSaveEntry *)data;
    extern uint32_t SfWeaponPickupList[30];
    extern uint8_t SfWeaponPickupFrames[30 * 36];
    extern uint8_t *SfWeaponPickupInfo[30];
    extern void WeaponDrop(void *weapon, int32_t mode);
    int32_t i;
    for (i = 0; i < 30; i++) {
        uint32_t weapon = SfWeaponPickupList[i];
        if ((weapon & 0x80000000) && weapon != 0xFFFFFFFF && *(int16_t *)(*(uint8_t **)((uintptr_t)weapon + 24) + 8) <= 0)
            WeaponDrop((void *)(uintptr_t)weapon, 1);
    }
    for (i = 0; i < 30; i++) {
        uint8_t *info = SfWeaponPickupInfo[i];
        uint32_t weapon = SfWeaponPickupList[i];
        SfPickupFrame *frame = &((SfPickupFrame *)SfWeaponPickupFrames)[i];
        if (!(weapon & 0x80000000)) {
            out[i].x = (int16_t)frame->x;
            out[i].y = (int16_t)frame->y;
            out[i].z = (int16_t)frame->z;
            out[i].id = (uint16_t)(((weapon & 0xff) << 8) | info[22]);
        } else {
            out[i].id = 0;
        }
    }
    return 1;
}

/* WeaponRestoreSaveInfo: retail 0x80047A0C, 512 bytes; prototype 0x800485E0 (SIPHON.MAP). */
int32_t WeaponRestoreSaveInfo(int16_t *data_words)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; uint8_t opaque_20[4]; } SfPickupFrame;
    typedef struct { int16_t x, y, z; int16_t id; } SfWeaponSaveEntry;
    SfWeaponSaveEntry *data = (SfWeaponSaveEntry *)data_words;
    extern uint32_t SfWeaponPickupList[30];
    extern uint8_t SfWeaponPickupFrames[30 * 36];
    extern uint8_t *SfWeaponPickupInfo[30];
    extern uint8_t gWeaponInfo[32];
    extern int32_t SfWeaponPickupDefaultData;
    extern int rand(void);
    extern void OuterProduct12(void *a, void *b, void *out);
    int32_t i;
    for (i = 0; i < 30; i++) {
        uint8_t *info = SfWeaponPickupInfo[i];
        if (data[i].id != 0) {
            SfPickupFrame *frame = &((SfPickupFrame *)SfWeaponPickupFrames)[i];
            uint32_t kind;
            SfPickupFrame *matrix;
            frame->t[0] = data[i].x;
            frame->t[1] = data[i].y;
            frame->t[2] = data[i].z;
            *(int16_t *)(info + 22) = *(uint8_t *)&data[i].id;
            SfWeaponPickupList[i] = (uint32_t)(data[i].id >> 8);
            matrix = frame;
            if (matrix->m[1][0] != 1 && matrix->m[1][0] != -1) {
                int32_t a[3];
                int32_t b[3];
                a[0] = 0;
                b[0] = (rand() & 1) ? 4096 : -4096;
                b[2] = 0;
                b[1] = 0;
                matrix->m[1][0] = (int16_t)b[0];
                matrix->m[1][1] = (int16_t)b[1];
                matrix->m[1][2] = (int16_t)b[2];
                for (;;) {
                    a[1] = rand() << 1;
                    if (a[1] != 0)
                        break;
                    a[2] = rand() << 1;
                    if (a[2] != 0)
                        break;
                }
                GTEMath_VectorNormal((uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)a);
                OuterProduct12(a, b, b);
                matrix->m[0][0] = (int16_t)a[0];
                matrix->m[0][1] = (int16_t)a[1];
                matrix->m[0][2] = (int16_t)a[2];
                matrix->m[2][0] = (int16_t)b[0];
                matrix->m[2][1] = (int16_t)b[1];
                matrix->m[2][2] = (int16_t)b[2];
            }
            kind = (uint16_t)data[i].id & 0x3f;
            if (kind != 0)
                *(int32_t *)(info + 16) = *(int32_t *)(SF_MAIN_A_LAUNDER(gWeaponInfo) + kind * 32 + 4);
            else
                *(int32_t *)(info + 16) = SfWeaponPickupDefaultData;
        } else {
            *(int32_t *)(info + 12) = 0;
            SfWeaponPickupList[i] = 0xFFFFFFFF;
        }
    }
    return 1;
}

/* _LOSPointAlongAngleDirectionYXZ: retail 0x8003A8BC, 248 bytes; prototype 0x8003AFF4 (SIPHON.MAP). */
int32_t _LOSPointAlongAngleDirectionYXZ(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; int32_t target; int32_t *direction; void *angle; int32_t distance; } Los;
    extern int32_t EGSGeometry_VectorRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output);
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    int32_t end[3];
    SfOffset4 dir = { { 0, 0, 4096, 0 } };
    int32_t *p = (int32_t *)dir.word;
    EGSGeometry_VectorRotateYXZ((int32_t *)&dir, (int32_t *)los->angle, (int32_t *)&dir);
    p[0] = EGSMathFIXMul(dir.word[0], los->distance);
    p[1] = EGSMathFIXMul(dir.word[1], los->distance);
    p[2] = EGSMathFIXMul(dir.word[2], los->distance);
    end[0] = los->from[0] + dir.word[0];
    end[1] = los->from[1] + dir.word[1];
    end[2] = los->from[2] + dir.word[2];
    los->to = end;
    los->target = -1;
    return (uint8_t)_LOSPoint2Point(los);
}

/* _LOSGobjAlongAngleDirectionYXZ: retail 0x8003AB88, 280 bytes; prototype 0x8003B2C0 (SIPHON.MAP). */
int32_t _LOSGobjAlongAngleDirectionYXZ(void * los_view)
{
    typedef struct Los { int32_t *from; int32_t *to; void *source; int32_t target; int32_t *direction; void *angle; int32_t distance; } Los;
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    extern int32_t EGSGeometry_VectorRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output);
    extern int32_t _LOSPoint2Point(void *los);
    Los *los = (Los *)los_view;
    SfOffset4 start;
    SfOffset4 end;
    SfOffset4 dir = { { 0, 0, 4096, 0 } };
    int32_t *p = (int32_t *)dir.word;
    uint8_t *gobj = (uint8_t *)los->source;
    if (gobj == 0 || *(void **)(gobj + 8) == 0)
        return 0;
    LOSGetGobjLOSTestPoint(gobj, &start);
    EGSGeometry_VectorRotateYXZ((int32_t *)&dir, (int32_t *)los->angle, (int32_t *)&dir);
    p[0] = EGSMathFIXMul(p[0], los->distance);
    p[1] = EGSMathFIXMul(p[1], los->distance);
    p[2] = EGSMathFIXMul(p[2], los->distance);
    end.word[0] = start.word[0] + dir.word[0];
    end.word[1] = start.word[1] + dir.word[1];
    end.word[2] = start.word[2] + dir.word[2];
    los->from = (int32_t *)&start;
    los->to = (int32_t *)&end;
    return (uint8_t)_LOSPoint2Point(los);
}

/* DamageDestroyAssociatedObjects: retail 0x8006A170, 328 bytes; prototype 0x80069328 (SIPHON.MAP). */
void DamageDestroyAssociatedObjects(int16_t refID, int16_t damage, int16_t type)
{
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if ((i != 666) ? (gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00 == type) : (type == i)) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[i] + 52);
            if (gobj != 0) {
                int16_t id = *(int16_t *)(gobj + 2);
                if (*(int32_t *)((uint8_t *)&gameObjectsInfo[id] + 48) == refID)
                    DamageGOBJ(-1, damage, id, *(int16_t *)(*(uint8_t **)(gobj + 24) + 8), 15);
            }
        }
    }
}

/* iInterfaceRadarAdd: retail 0x8003C8F0, 328 bytes; prototype 0x8003CF64 (SIPHON.MAP). */
void iInterfaceRadarAdd(void)
{
    extern void * gInterfaceWindow;
    extern SfMainAChase SfInterfaceChasePointer;
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint32_t SfRadarBlipPolys[2][9];
    extern uint32_t SfRadarCenterPoly[9];
    extern uint32_t SfRadarLinePolys[5][6];
    int32_t i;
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[0]));
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[1]));
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarCenterPoly));
    for (i = 0; i < 5; i++)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarLinePolys[i]));
    {
        uint32_t *poly = (uint32_t *)((uint8_t *)&SfInterfaceChasePointer + 16);
        if (*poly == 0)
            EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
    }
    i = 0;
    {
        uint32_t *poly = SfRadarBlipPolys[0];
        for (; i < 2; i++, poly += 9) {
            if (*poly == 0)
                EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
        }
    }
    if ((SfInterfaceChasePointer.x != 0 || SfInterfaceChasePointer.y != 0 || SfInterfaceChasePointer.z != 0)
            && SfInterfaceChasePointer.poly_tag == 0)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(&SfInterfaceChasePointer.poly_tag));
}

/* ObjectUpdateAmbientSndObjectSetting: retail 0x8002D3F8, 372 bytes; prototype 0x8002C92C (SIPHON.MAP). */
void ObjectUpdateAmbientSndObjectSetting(int32_t index, int32_t type)
{
    typedef struct {
        uint32_t definition_00;
        uint8_t pad04[32];
        uint16_t flags_24;
        uint8_t pad26[2];
        int32_t setting_28;
        uint8_t pad2c[32];
    } SfAmbientObjectView;
#define SF_AMBIENT_OBJECTS ((SfAmbientObjectView *)gameObjectsInfo)
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_INFO(index) ({ int16_t _i = (index); &SF_AMBIENT_OBJECTS[_i]; })
#else
#define SF_LEVEL_OBJECT_INFO(index) (&SF_AMBIENT_OBJECTS[(int16_t)(index)])
#endif
    int32_t i;
    int32_t setting = SF_AMBIENT_OBJECTS[index].setting_28;
    int32_t other = 104;

    if (type == 104)
        other = 105;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if ((i != 666) ? (type == gameObjectsModelInfo[SF_AMBIENT_OBJECTS[i].definition_00].class_00) : (type == i)) {
            SfAmbientObjectView *obj = SF_LEVEL_OBJECT_INFO(i);
            if (setting == SF_AMBIENT_OBJECTS[i].setting_28)
                obj->flags_24 = (uint16_t)(obj->flags_24 | 0x20);
        } else if ((i != 666) ? (other == gameObjectsModelInfo[SF_AMBIENT_OBJECTS[i].definition_00].class_00) : (other == i)) {
            SfAmbientObjectView *obj = SF_LEVEL_OBJECT_INFO(i);
            if (setting == SF_AMBIENT_OBJECTS[i].setting_28)
                obj->flags_24 = (uint16_t)(obj->flags_24 & ~0x20);
        }
    }
#undef SF_LEVEL_OBJECT_INFO
#undef SF_AMBIENT_OBJECTS
}

/* SfObjectRestoreAnimRateCB: retail 0x8002AAB4, 56 bytes; AUTHORED name. */
void SfObjectRestoreAnimRateCB(int32_t data)
{
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[data >> 16] + 52);
    *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = (int16_t)data;
}

/* SfNullObjDispatch: retail 0x8002AB2C, 8 bytes; AUTHORED name. */
void SfNullObjDispatch(void)
{
}

/* WeaponUnlimitedAmmo: retail 0x80047C0C, 288 bytes; prototype 0x800487E0 (SIPHON.MAP). */
void WeaponUnlimitedAmmo(void)
{
#ifdef SF_PS1_MATCHING
    /* 8-byte view: cc1 treats it as a small object, so each access keeps lui + byte-offset register (no hoisted base). */
    extern uint8_t sfWeaponInfoBytes[8] __asm__("gWeaponInfo");
#define SF_WEAPON_INFO_WORD(i, w) (*(int32_t *)&sfWeaponInfoBytes[(i) + (w) * 4])
#define SF_WEAPON_INFO_BYTE(i, b) sfWeaponInfoBytes[(i) + (b)]
#else
    extern uint8_t gWeaponInfo[32];
#define SF_WEAPON_INFO_WORD(i, w) (*(int32_t *)&gWeaponInfo[(i) + (w) * 4])
#define SF_WEAPON_INFO_BYTE(i, b) gWeaponInfo[(i) + (b)]
#endif
    extern uint16_t gWeaponState[][2];
    extern int16_t gSysInfo;
    extern void InterfaceWeaponDisplayUpdate(void);
    uint32_t i;
    uint32_t off;
    int32_t level19; /* one register for both 19s (weapon 19, level 19) */
    for (i = 0, level19 = 19, off = 0; i < 26; i++, off += 32) {
        if (i == 18 && gSysInfo != 14)
            continue;
        if (i == (uint32_t)level19 && (uint16_t)(gSysInfo - 5) < 9)
            continue;
        if (i == 20 && (gSysInfo < 7 || (gSysInfo >= 14 && gSysInfo != level19)))
            continue;
        if (SF_WEAPON_INFO_WORD(off, 1) != 0 && SF_WEAPON_INFO_BYTE(off, 8) != 0) {
            uint16_t *state = gWeaponState[i];
            WeaponAdd(i, 0);
            state[1] = 0xffff;
        }
    }
#undef SF_WEAPON_INFO_WORD
#undef SF_WEAPON_INFO_BYTE
    InterfaceWeaponDisplayUpdate();
}

/* WeaponTorchCASAnimCB: retail 0x80047D2C, 8 bytes; prototype 0x80048884 (SIPHON.MAP). */
void WeaponTorchCASAnimCB(void)
{
}

/* SfTerrainZoomToSector: retail 0x800820D4, 164 bytes; AUTHORED name. */
void SfTerrainZoomToSector(int32_t sector)
{
    extern uint8_t * gLevData;
    extern int16_t gGabeSector;
    extern uint16_t SfStreamFlags;
    extern const char SfTerrainSourceFile[];
    extern void SniperSetMode(int32_t mode);
    extern void sub_80075E80(void);
    extern void DeactivateCurrentTerrain(void);
    extern void TerrainUpdateActivation(int32_t flag);
    extern void sub_80082724(void);
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    if (sector >= *(int32_t *)(gLevData + 136))
        EGSDebugAssert(1, 0, SfTerrainSourceFile, 1213);
    SniperSetMode(0);
    SfStreamFlags &= ~1;
    if (gGabeSector != sector) {
        sub_80075E80();
        DeactivateCurrentTerrain();
        gGabeSector = (int16_t)sector;
        TerrainUpdateActivation(1);
    }
    sub_80082724();
}

/* TerrainZoom: retail 0x80082178, 92 bytes; prototype 0x80081A18 (SIPHON.MAP). */
void TerrainZoom(int32_t * position, int32_t sector)
{
    extern uint8_t * gObjPlayer;
    extern int16_t gGabeSector;
    extern void JoystickGobjTeleport(void *gobj, int32_t *position, void *orientation, int32_t flags);
    extern void SfTerrainZoomToSector(int32_t sector);
    JoystickGobjTeleport(gObjPlayer, position, 0, 0);
    if (gGabeSector != sector)
        SfTerrainZoomToSector(sector);
}

/* TerrainZoomAndOrient: retail 0x800821D4, 96 bytes; prototype 0x80081A60 (SIPHON.MAP). */
void TerrainZoomAndOrient(int32_t * position, void * orientation, int32_t sector)
{
    extern uint8_t * gObjPlayer;
    extern int16_t gGabeSector;
    extern void JoystickGobjTeleport(void *gobj, int32_t *position, void *orientation, int32_t flags);
    extern void SfTerrainZoomToSector(int32_t sector);
    JoystickGobjTeleport(gObjPlayer, position, orientation, 0);
    if (gGabeSector != sector)
        SfTerrainZoomToSector(sector);
}

/* LOSVerifyHits: retail 0x8007903C, 428 bytes; prototype 0x80078894 (SIPHON.MAP). */
void LOSVerifyHits(void * los_view)
{
    typedef struct { int32_t w[4]; } SfLosVec4;
    typedef struct { int32_t w[5]; } SfLosVec5;
    typedef struct {
        uint32_t flags;
        uint32_t distance;
        int32_t type;
        uint8_t pad_0c[4];
        SfLosVec4 normal;
        SfLosVec4 point;
        uint8_t pad_30[0x1C];
        SfLosVec5 *gobj;
    } SfLosHit;
    extern int32_t losWindowCount;
#ifdef SF_PS1_MATCHING
    /* scalar view of the 4-byte count (the shared header declares it as an array) */
    extern uint32_t sfLosSortedCount __asm__("losSortedCount");
#define SF_LOS_SORTED_COUNT sfLosSortedCount
#else
    extern uint32_t losSortedCount[];
#define SF_LOS_SORTED_COUNT losSortedCount[0]
#endif
    extern uint8_t *losHitsSorted[];
    extern int16_t losEndPointZ;
    extern void *losBlocker;
    extern int32_t losWindowArray[];
    extern void LOSSortHits(void);
    uint8_t *los = (uint8_t *)los_view;
    uint32_t i;

    losWindowCount = 0;
    LOSSortHits();
    if (SF_LOS_SORTED_COUNT != 0 && ((SfLosHit *)losHitsSorted[0])->distance < (uint32_t)losEndPointZ) {
        SfLosHit *hit = (SfLosHit *)losHitsSorted[0];
        los[236] = 1;
        *(uint32_t *)(los + 232) = hit->distance;
        *(SfLosVec5 *)(los + 272) = *hit->gobj;
        *(SfLosVec4 *)(los + 240) = hit->point;
        *(SfLosVec4 *)(los + 256) = hit->normal;
    }
    for (i = 0; i < SF_LOS_SORTED_COUNT; i++) {
        SfLosHit *hit = (SfLosHit *)losHitsSorted[i];
        if (hit->distance > (uint32_t)losEndPointZ || hit->type != 2) {
            losBlocker = hit;
            return;
        }
        if (hit->distance < (uint32_t)(losEndPointZ + 20))
            losWindowArray[losWindowCount++] = hit->gobj->w[0];
    }
#undef SF_LOS_SORTED_COUNT
}

/* MovementGobjInit: retail 0x80048884, 360 bytes; prototype 0x800493C0 (SIPHON.MAP). */
int32_t MovementGobjInit(uint8_t * gobj, void * matrix, void * rotation, void * position, uint8_t add)
{
    typedef struct { int32_t type; void *a; void *b; } SfMovementReset;
    extern void MovementAddGobj(uint8_t *gobj);
    extern void MovementGobjReset(uint8_t *gobj, void *reset);
    uint8_t **slot;
    SfMovementReset reset;
    if (gobj == 0)
        return 0;
    slot = (uint8_t **)(gobj + 12);
    if (*slot == 0) {
        uint8_t *info = (uint8_t *)EGSMemMalloc(424);
        *slot = info;
        if (info == 0)
            return 0;
    }
    PhysicsGobjBasicInit((const SfPhysicsGobj *)gobj, 0xffffffffu, 0);
    (*slot)[265] = 0;
    (*slot)[352] = 0;
    (*slot)[353] = 0;
    {
        int32_t *path = (int32_t *)(*slot + 356);
        path[0] = 0;
        path[1] = 0;
        path[2] = 0;
        path[3] = 0;
        path[4] = 0;
        path[5] = 0;
        path[7] = 0;
        path[8] = 0;
        path[9] = 0;
        path[10] = 0;
    }
    *(int32_t *)(*slot + 408) = 0;
    *(int32_t *)(*slot + 412) = 0;
    *(int32_t *)(*slot + 416) = 0;
    *(int32_t *)(*slot + 420) = 0;
    if (add == 1)
        MovementAddGobj(gobj);
    if (matrix != 0) {
        reset.type = 0;
        reset.a = matrix;
        MovementGobjReset(gobj, &reset);
    } else {
        reset.type = 2;
        reset.a = rotation;
        reset.b = position;
        MovementGobjReset(gobj, &reset);
    }
    return 1;
}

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

/* iMovementUpdate5: retail 0x80049DCC, 80 bytes; prototype 0x8004A8EC (SIPHON.MAP). */
void iMovementUpdate5(void)
{
    extern uint8_t *SfMovementInitWord;
    extern void sub_8004A55C(uint8_t *gobj, uint8_t *cm);
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)(gobj + 16) != 0)
            sub_8004A55C(gobj, cm);
    }
}

/* PauseTerrainStream: retail 0x80082DE0, 96 bytes; prototype 0x800825E4 (SIPHON.MAP). */
void PauseTerrainStream(void)
{
    extern uint8_t gTerrainStreamPause;
    extern uint32_t gCurrentStreamReq;
    extern void CheckStreamRequests(int32_t wait);
    uint32_t req = gCurrentStreamReq;
    if (gTerrainStreamPause)
        return;
    if (req == 0xCACACACA)
        return;
    if (req != 0) {
        do {
            CheckStreamRequests(1);
        } while (gCurrentStreamReq == req);
    }
    gTerrainStreamPause = 1;
}

/* WeaponGetRounds: retail 0x800469B8, 132 bytes; prototype 0x800478CC (SIPHON.MAP). */
void WeaponGetRounds(int32_t weapon, int32_t * clip, int32_t * reserve)
{
    extern int16_t particleTaserState;
    extern uint16_t gWeaponState[][2];
    if (weapon == 14) {
        if (clip) {
            if (particleTaserState == 0)
                *clip = 1;
            else
                *clip = 0;
        }
        if (reserve)
            *reserve = 0;
    } else {
        if (clip)
            *clip = gWeaponState[weapon][1];
        if (reserve)
            *reserve = gWeaponState[weapon][0];
    }
}

/* DeactivateCurrentTerrain: retail 0x800818D8, 344 bytes; prototype 0x80081180 (SIPHON.MAP). */
void DeactivateCurrentTerrain(void)
{
    typedef struct { int32_t count; uint8_t **objects; } SfActivation;
    extern uint8_t * gLevData;
    extern int16_t gGabeSector;
    extern uint8_t * objActivationList;
    extern int32_t gPlayerOffset;
    extern uint8_t mFaceCollisionSectors[];
    extern void DeactivateSector(int32_t index);
    int32_t k = 0;
    int32_t n = 0;
    int32_t sector;
    int32_t i;
    SfActivation *list;
    uint8_t *gobj;
    uint8_t *adjacent = gLevData + 108;

    do {
        sector = (adjacent + gGabeSector * 15 + k)[36];
        if (sector == 255 || n == 14)
            sector = gGabeSector;
        if (sector != 254) {
            list = &((SfActivation *)objActivationList)[sector];
            DeactivateSector(sector);
            for (i = 0; i < list->count; i++) {
                gobj = *(uint8_t **)(list->objects[i] + 52);
                if (gobj && *(int16_t *)(gobj + 2) != gPlayerOffset && **(int32_t **)(gobj + 8))
                    SHReq(*(int16_t *)(gobj + 2), 0);
            }
            mFaceCollisionSectors[sector] = 0;
        }
        k++;
        n++;
    } while (sector != gGabeSector);
}

/* VramSwap: retail 0x8007FEC8, 264 bytes; prototype 0x8007EEC0 (SIPHON.MAP). */
void VramSwap(void * request)
{
    extern SfClearRect mVramSwapRect;
    extern uint8_t gTexturePageMap[16][32];
    extern uint32_t gTextureCache;
    uint8_t *texture = (uint8_t *)request;
    SfClearRect rect = mVramSwapRect;
    int32_t page = *(int32_t *)(texture + 24);
    int32_t x = page & 0x1F;
    int32_t y = page >> 5;
    int32_t other;

    if ((x & 0xF) < 6)
        other = x + 6;
    else
        other = x - 6;
    gTexturePageMap[y][x] = 1;
    gTexturePageMap[y == 0][x] = 0;
    gTexturePageMap[0][other] = 0;
    gTexturePageMap[1][other] = 0;
    if ((x & 0xF) < 6)
        x += 6;
    if (x >= 28)
        rect.h -= 32;
    rect.x = (x & 0xF) << 6;
    if (x >= 16)
        rect.y = 256;
    else
        rect.y = 0;
    LoadImage(&rect, (uint32_t *)(uintptr_t)gTextureCache);
}

/* iInterfaceRadarRemove: retail 0x8003C718, 428 bytes; prototype 0x8003CD8C (SIPHON.MAP). */
void iInterfaceRadarRemove(void)
{
    extern void * gInterfaceWindow;
    extern SfMainAChase SfInterfaceChasePointer;
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint32_t SfRadarBlipPolys[2][9];
    extern uint32_t SfRadarCenterPoly[9];
    extern uint32_t SfRadarLinePolys[5][6];
    extern uint32_t SfRadarNpcBlipPolys[6][9];
    extern uint32_t SfRadarNpcArrowPolys[6][12];
    extern uint32_t SfRadarPlayerPoly[9];
    extern SfBombPoly mBombPoly;
    extern uint32_t SfInterfaceChasePoly[9];
    int32_t i;
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[0]));
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[1]));
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarCenterPoly));
    for (i = 0; i < 5; i++)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarLinePolys[i]));
    i = 0;
    {
        uint32_t *arrow = SfRadarNpcArrowPolys[0];
        uint32_t *blip = SfRadarNpcBlipPolys[0];
        for (; i < 6; i++, blip += 9) {
            if (*blip != 0)
                EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(blip));
            if (*arrow != 0)
                EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(arrow));
            arrow += 12;
        }
    }
    i = 0;
    {
        uint32_t *poly = SfRadarBlipPolys[0];
        for (; i < 2; i++, poly += 9) {
            if (*poly != 0)
                EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(poly));
        }
    }
    if (SfRadarPlayerPoly[0] != 0)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarPlayerPoly));
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfInterfaceChasePoly));
    if (SfInterfaceChasePointer.poly_tag != 0)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(&SfInterfaceChasePointer.poly_tag));
    mBombPoly.xy[0] = 0x04000400;
    mBombPoly.xy[1] = 0x04000400;
    mBombPoly.xy[2] = 0x04000400;
    mBombPoly.xy[3] = 0x04000400;
}

/* SysExeTickQueueTimer: retail 0x80016834, 284 bytes; prototype 0x80016370 (SIPHON.MAP). */
void SysExeTickQueueTimer(void * callback, int32_t ticks, int32_t data)
{
    typedef struct { uint32_t callback; int32_t ticks; int32_t data; } SfExeTick;
    extern uint32_t exeTickTimerList;
    extern int32_t SfSysExeTickQueue[];
    extern const char SfSystemSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    /* retail takes the list address with lui/addiu while the head load is gp-relative */
#ifdef SF_PS1_MATCHING
    extern uint32_t sfExeTickListHead[] __asm__("SfExeTickTimerListAddr");
#else
    uint32_t *const sfExeTickListHead = &exeTickTimerList;
#endif
    uint32_t *node;
    SfExeTick *tick;
    int32_t i;
    for (node = (uint32_t *)(uintptr_t)exeTickTimerList; node != 0; node = (uint32_t *)(uintptr_t)node[2]) {
        tick = (SfExeTick *)(uintptr_t)node[0];
        if (tick->callback == (uint32_t)(uintptr_t)callback && tick->data == data) {
            if (ticks == 0) {
                EGSListRemove(sfExeTickListHead, (uint32_t)(uintptr_t)node);
                tick->callback = 0;
            } else {
                tick->ticks = ticks;
            }
            return;
        }
    }
    if (ticks == 0)
        return;
    {
        SfExeTick *next = (SfExeTick *)SfSysExeTickQueue;
        for (i = 0; i < 16; i++) {
            tick = next;
            if (tick->callback == 0)
                break;
            next = tick + 1;
        }
    }
    if (i >= 16)
        EGSDebugAssert(1, 0, SfSystemSourceFile, 1967);
    tick->callback = (uint32_t)(uintptr_t)callback;
    tick->ticks = ticks;
    tick->data = data;
    EGSListAdd(sfExeTickListHead, (uint32_t)(uintptr_t)tick);
}

/* NPCSoundGobj: retail 0x80057EF0, 252 bytes; prototype 0x800594B4 (SIPHON.MAP). */
void NPCSoundGobj(int32_t type, int32_t id, void * position, int32_t value)
{
    extern int32_t gPlayerOffset;
    extern void NPCSound(int32_t type, void *position, int32_t value, int32_t id);
    extern void NPCSoundFromPC(int32_t type, int32_t value);
    uint8_t *gobj;
    uint8_t *npc;
    if (id < 0)
        return;
    gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    if (id == gPlayerOffset) {
        if (type != 1) {
            NPCSoundFromPC(3, value);
            return;
        }
        type = 3;
    } else if (type == 4) {
        *(int16_t *)(*(uint8_t **)(gobj + 28) + 54) = (int16_t)value;
        *(*(uint8_t **)(gobj + 28) + 64) = (uint8_t)type;
    }
    if (id != gPlayerOffset) {
        npc = *(uint8_t **)(gobj + 28);
        if (npc == 0)
            return;
        if ((*(uint32_t *)(npc + 32) & 1) && **(int16_t **)(gobj + 20) != gPlayerOffset)
            return;
    }
    if (position == 0)
        position = *(void **)(gobj + 12);
    NPCSound(type, position, value, id);
}

/* NPCSoundFromPC: retail 0x80057DD4, 284 bytes; prototype 0x80059398 (SIPHON.MAP). */
void NPCSoundFromPC(int32_t type, int32_t value)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    int32_t id;
    int32_t i;
    uint8_t *npc;
    if (value > 35000)
        value = 35000;
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        npc = *(uint8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52) + 28);
        if (npc != 0 && *(int16_t *)(npc + 54) < value && *(int16_t *)(npc + 44) < value) {
            *(int16_t *)(npc + 54) = (int16_t)value;
            npc[64] = (uint8_t)type;
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
}

/* NPCSound: retail 0x80057BB4, 544 bytes; prototype 0x80059178 (SIPHON.MAP). */
void NPCSound(int32_t type, void * position, int32_t value, int32_t id)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    int32_t npcId;
    int32_t i;
    uint8_t *gobj;
    uint8_t *npc;
    int32_t distance;
#define SF_NPC_LIST_NEXT(start) \
    npcId = -1; \
    for (i = (start); i < 6; i++) { \
        npcId = npcList[i]; \
        if (npcId >= 0) { \
            getNPCIndex = (int16_t)(i + 1); \
            break; \
        } \
    }
    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            npcId = npcList[k];
            if (npcId >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    if (value >= 3200 || type == 0) {
        while (npcId >= 0) {
            if (npcId != id) {
                npc = *(uint8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[npcId] + 52) + 28);
                *(int16_t *)(npc + 54) = (int16_t)value;
                npc[64] = (uint8_t)type;
            }
            SF_NPC_LIST_NEXT(getNPCIndex)
        }
    } else {
        while (npcId >= 0) {
            if (npcId != id) {
                gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[npcId] + 52);
                npc = *(uint8_t **)(gobj + 28);
                if (*(int16_t *)(npc + 54) == 0 && npc != 0) {
                    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)position, *(uint32_t *)(gobj + 12), (uint32_t)(uintptr_t)&distance);
                    if (distance < value) {
                        *(int16_t *)(npc + 54) = (int16_t)value;
                        npc[64] = (uint8_t)type;
                    }
                }
            }
            SF_NPC_LIST_NEXT(getNPCIndex)
        }
    }
#undef SF_NPC_LIST_NEXT
}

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

/* NPCActionDoneCAS: retail 0x800232E0, 156 bytes; prototype 0x80024FDC (SIPHON.MAP). */
void NPCActionDoneCAS(int16_t id, int32_t action)
{
    extern int32_t gPlayerOffsetWords[];
    extern uint32_t gameObjectsInfoWords[];
    uint8_t *gobj;
    uint8_t *npc;
    if (id == gPlayerOffsetWords[0])
        return;
    gobj = *(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + id * 76 + 52);
    switch (action) {
    case 10: case 11: case 46: case 47: case 48: case 62: case 72: case 76: case 85:
        npc = *(uint8_t **)(gobj + 28);
        if (npc != 0 && *(int32_t *)(npc + 60) == action)
            *(int32_t *)(npc + 60) = 0;
        break;
    case 51:
        *(int32_t *)(*(uint8_t **)(gobj + 28) + 60) = 0;
        break;
    }
}

/* CollisionDetectorInitParams: retail 0x8006E28C, 428 bytes; prototype 0x8006E5F4 (SIPHON.MAP). */
int32_t CollisionDetectorInitParams(void * detector_view, const void * params_view, const void * gobj)
{
    typedef struct { int32_t word[4]; } SfCdiQuad;
    typedef struct {
        SfAddress frame_00; SfCdiQuad offset_04; int32_t w_14; int32_t pad_18; int32_t w_1c[8];
        uint8_t move_3c[128]; uint8_t rot_bc[128];
        int32_t z_13c[3]; int32_t pad_148; int32_t z_14c[3]; int32_t pad_158; int32_t z_15c[3]; int32_t pad_168;
        int32_t w_16c; int32_t w_170; int32_t z_174;
    } SfCdiDetector;
    typedef struct { SfAddress frame_00; SfCdiQuad offset_04; int32_t w_14; int32_t w_18[8]; int32_t w_38; } SfCdiParams;
    SfVector3 offset;
    SfOffset4 position;
    SfOffset4 zero = { { 0, 0, 0, 0 } };
    SfCdiDetector *det = (SfCdiDetector *)detector_view;
    SfCdiParams *params = (SfCdiParams *)params_view;
    if (det == 0)
        return 0;
    det->frame_00 = params->frame_00;
    det->offset_04 = params->offset_04;
    det->w_14 = params->w_14;
    det->w_1c[0] = params->w_18[0];
    det->w_1c[1] = params->w_18[1];
    det->w_1c[2] = params->w_18[2];
    det->w_1c[3] = params->w_18[3];
    det->w_1c[4] = params->w_18[4];
    det->w_1c[5] = params->w_18[5];
    det->w_1c[6] = params->w_18[6];
    det->w_1c[7] = params->w_18[7];
    EGSFrameTransformPoint((const SfVector3 *)&det->offset_04, det->frame_00, 0, &offset);
    if (gobj != 0) {
        MovementGobjGetPosition(gobj, (int32_t *)position.word);
        offset.word[0] -= position.word[0];
        offset.word[1] -= position.word[1];
        offset.word[2] -= position.word[2];
    }
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->move_3c, (uint32_t)(uintptr_t)&offset);
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->rot_bc, (uint32_t)(uintptr_t)&zero);
    det->z_13c[0] = 0; det->z_13c[1] = 0; det->z_13c[2] = 0;
    det->z_14c[0] = 0; det->z_14c[1] = 0; det->z_14c[2] = 0;
    det->z_15c[0] = 0; det->z_15c[1] = 0; det->z_15c[2] = 0;
    det->w_16c = 0;
    det->w_170 = params->w_38;
    det->z_174 = 0;
    return 1;
}

/* CobjInit: retail 0x80073E48, 384 bytes; prototype 0x800739BC (SIPHON.MAP). */
int32_t CobjInit(void)
{
    typedef struct SfCiInfo { uint8_t data_00[20]; } SfCiInfo;
    typedef struct SfCiSector {
        SfAddress w_00;
        uint8_t pad_04[0x10];
        SfAddress w_14;
        uint8_t b_18;
        uint8_t b_19;
        uint8_t b_1a;
        uint8_t b_1b;
        uint8_t b_1c;
        uint8_t pad_1d[3];
        int32_t w_20;
        int32_t w_24;
        int32_t list_28[5];
    } SfCiSector;
    extern uint8_t *mCobjInfoUnusedList;
#ifdef SF_PS1_MATCHING
    /* retail passes the unused-list address with lui/addiu while the store is gp-relative */
    extern SfCiInfo cobjInfoAllocation[] __asm__("mCobjInfoAllocation");
    extern SfCiSector cobjDummyRotBox __asm__("gCobjDummySector_RotBox");
    extern SfCiSector cobjDummyGobj __asm__("gCobjDummySector_Gobj");
    extern SfCiSector *terrSector __asm__("gTerrSector");
    extern uint8_t *cobjUnusedListAddr[] __asm__("SfCobjInfoUnusedListAddr");
#else
#define cobjInfoAllocation ((SfCiInfo *)mCobjInfoAllocation)
#define cobjDummyRotBox (*(SfCiSector *)gCobjDummySector_RotBox)
#define cobjDummyGobj (*(SfCiSector *)gCobjDummySector_Gobj)
#define terrSector ((SfCiSector *)gTerrSector)
#define cobjUnusedListAddr (&mCobjInfoUnusedList)
#endif
    extern int32_t gTerrSectorCount;
    int32_t i;
    int32_t j;

    mCobjInfoUnusedList = 0;
    for (i = 1; i < 115; i++) {
        SfListPrependUnique(cobjInfoAllocation[i].data_00, cobjUnusedListAddr);
    }
    cobjDummyRotBox.w_00 = 0;
    cobjDummyRotBox.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        cobjDummyRotBox.list_28[i] = 0;
    }
    cobjDummyGobj.w_00 = 0;
    cobjDummyGobj.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        cobjDummyGobj.list_28[i] = 0;
    }
    for (i = 0; i < gTerrSectorCount; i++) {
        terrSector[i].w_14 = terrSector[i].w_00;
        terrSector[i].b_18 = 3;
        terrSector[i].b_19 = 1;
        terrSector[i].b_1a = 0;
        terrSector[i].b_1b = 0;
        terrSector[i].w_20 = 0;
        terrSector[i].b_1c = 0;
        terrSector[i].w_24 = 0;
        for (j = 4; j >= 0; j--) {
            terrSector[i].list_28[j] = 0;
        }
    }
    return 1;
#ifndef SF_PS1_MATCHING
#undef cobjInfoAllocation
#undef cobjDummyRotBox
#undef cobjDummyGobj
#undef terrSector
#undef cobjUnusedListAddr
#endif
}

/* NPCStrafeTowardPath: retail 0x8005C55C, 460 bytes; prototype 0x8005D538 (SIPHON.MAP). */
void NPCStrafeTowardPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern int16_t SfNpcStrafeGobjId;
    extern void NPCNavigateActionPath(uint8_t *obj);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    SfOffset4 delta;
    SfOffset4 end;
    int32_t link;

    if (*(int16_t *)(npc + 48) == 32766) {
        link = getPointActionLink(pathInfo, obj);
        delta.word[0] = ((PathPt *)pathInfo)[link].x;
        delta.word[1] = ((PathPt *)pathInfo)[link].y;
        delta.word[2] = ((PathPt *)pathInfo)[link].z;
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&delta, (uint32_t)(uintptr_t)npc);
        end.word[0] = ((PathPt *)pathInfo)[npc[67]].x;
        end.word[1] = ((PathPt *)pathInfo)[npc[67]].y;
        end.word[2] = ((PathPt *)pathInfo)[npc[67]].z;
        (*(uint8_t **)(*(uint8_t **)(obj + 12) + 408))[68] = 1;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 72) = end;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 88) = delta;
        *(int16_t *)(npc + 48) = 32767;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            npc[73] = (uint8_t)link;
            pointActionMoveMode = 5;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        pointActionMoveMode = 7;
        NPCNavigateActionPath(obj);
    }
    SfNpcStrafeGobjId = *(int16_t *)(obj + 2);
    npc[65] = 127;
    npc[76] = 0;
}

/* LOSGetCameraBlocker: retail 0x8007619C, 484 bytes; prototype 0x80075BF4 (SIPHON.MAP). */
int32_t LOSGetCameraBlocker(SfOffset4 *point, SfOffset4 *normal)
{
    extern uint32_t losSortedCount[1];
    extern uint8_t *losHitsSorted[];
    extern int16_t losEndPointZ;
    extern uint32_t gameObjectsInfoWords[];
    extern uint32_t gameObjectsModelInfoWords[];
    uint32_t i;
    uint8_t *blocker = 0;
    for (i = 0; i < losSortedCount[0]; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t type;
        if (!(*(uint32_t *)(hit + 4) < (uint32_t)losEndPointZ))
            break;
        type = *(int32_t *)(hit + 8);
        if (type == 0) {
            blocker = hit;
            break;
        }
        if (type == 1) {
            int16_t id = *(int16_t *)(*(uint8_t **)(hit + 72) + 20);
            if (id != 0) {
                uint8_t *gobj = *(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + (id & 0x3ff) * 76 + 52);
                int32_t index = *(int16_t *)(gobj + 2);
                int32_t model;
                int32_t kind;
                int32_t found;
                if (index != 666)
                    model = *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + *(int32_t *)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + index * 76) * 20);
                else
                    model = 666;
                kind = (*(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + (*(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3ff) * 76 + 52))[34];
                found = 0;
                if (model == 44 || model == 98 || model == 56 || model == 30 || kind == 9)
                    found = 1;
                if (found) {
                    blocker = hit;
                    break;
                }
            }
        }
    }
    if (blocker != 0) {
        *point = *(SfOffset4 *)(blocker + 32);
        *normal = *(SfOffset4 *)(blocker + 16);
        return 1;
    }
    return 0;
}

/* MovementGobjReset: retail 0x80048628, 604 bytes; prototype 0x80049164 (SIPHON.MAP). */
void MovementGobjReset(uint8_t *gobj, void *reset_view)
{
    typedef struct { uint32_t type; void *a; void *b; void *c; } SfMoveReset;
    extern void EGSFrameSetOrientation(void *frame, int32_t mode, void *direction, int32_t roll);

    extern void iMovementGobjUpdateExtendedBodyInfo(uint8_t *gobj);
    SfMoveReset *reset = (SfMoveReset *)reset_view;
    uint8_t *move;
    uint8_t *frame;
    int32_t pos[4];
    int32_t ang[4];
    int16_t mat[16];

    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0)
        return;
    move = *(uint8_t **)(gobj + 12);
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    switch (reset->type) {
    case 0:
        if (reset->a != 0)
            EGSFrameSetMatrix(frame, 0, reset->a);
        break;
    case 1:
        if (reset->a != 0)
            EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)reset->a);
        if (reset->b != 0)
            EGSFrameSetRotationMatrix(frame, 0, reset->b);
        break;
    case 2:
        if (reset->a != 0)
            EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)reset->a);
        if (reset->b != 0)
            EGSFrameSetRotationYXZ(frame, 0, reset->b);
        break;
    case 3:
        if (reset->a != 0)
            EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)reset->a);
        if (reset->b != 0)
            EGSFrameSetOrientation(frame, 0, reset->b, (int32_t)(uintptr_t)reset->c);
        break;
    }
    if (*(uint8_t **)(frame + 32) != 0)
        EGSFrameUpdateHierarchy(frame);
    pos[0] = *(int32_t *)(frame + 20);
    pos[1] = *(int32_t *)(frame + 24);
    pos[2] = *(int32_t *)(frame + 28);
    pos[1] = -pos[1];
    MovementBasicInfoReset((uint32_t)(uintptr_t)move, (uint32_t)(uintptr_t)pos);
    mat[0] = ((int16_t *)frame)[0];
    mat[1] = (int16_t)-((int16_t *)frame)[1];
    mat[2] = ((int16_t *)frame)[2];
    mat[3] = (int16_t)-((int16_t *)frame)[3];
    mat[4] = ((int16_t *)frame)[4];
    mat[5] = (int16_t)-((int16_t *)frame)[5];
    mat[6] = ((int16_t *)frame)[6];
    mat[7] = (int16_t)-((int16_t *)frame)[7];
    mat[8] = ((int16_t *)frame)[8];
    EGSGeometry_RotationMatrixToAngleYXZ(mat, ang);
    MovementBasicInfoReset((uint32_t)(uintptr_t)(move + 128), (uint32_t)(uintptr_t)ang);
    move[256] = 0;
    iMovementGobjUpdateExtendedBodyInfo(gobj);
    move[264] = 0;
    *(int32_t *)(move + 404) = 0;
    *(int32_t *)(move + 320) = 0;
    *(int32_t *)(move + 324) = 0;
    *(int32_t *)(move + 328) = 0;
    *(int32_t *)(move + 336) = 0;
    *(int32_t *)(move + 340) = 4096;
    *(int32_t *)(move + 344) = 0;
    *(uint32_t *)(move + 300) = 0x80000001;
}

/* InterfaceCountdownDisplay: retail 0x8003FE58, 560 bytes; prototype 0x80040264 (SIPHON.MAP). */
void InterfaceCountdownDisplay(void)
{
    extern int32_t SfCountdownTimer;
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownState;
    extern int32_t SfInterfaceMode;
    extern int32_t SfCountdownBlink;
    extern uint8_t SfCountdownColorA[3];
    extern uint8_t SfCountdownColorB[3];
    extern int32_t TextReplaceString(uint16_t id, char *text);
    extern void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b);
    char text[9];
    int32_t minutes;
    int32_t seconds;
    int32_t ticks;

    if (SfCountdownTimer > 0) {
        minutes = SfCountdownTimer / 1200;
        seconds = SfCountdownTimer % 1200;
        ticks = seconds % 20 / 3;
        seconds = seconds / 20;
        if (ticks == 0 && seconds == 0) {
            SfCountdownBlink = 0;
        } else {
            int32_t blink = SfCountdownBlink;
            SfCountdownBlink = blink - 7;
            if (SfCountdownBlink < 0)
                SfCountdownBlink = blink + 3;
        }
    } else {
        SfCountdownBlink = 0;
        minutes = 0;
        seconds = 0;
        ticks = 0;
    }
    text[0] = (char)(minutes / 10 + '0');
    text[1] = (char)(minutes % 10 + '0');
    text[2] = ':';
    text[3] = (char)(seconds / 10 + '0');
    text[4] = (char)(seconds % 10 + '0');
    text[5] = ':';
    text[6] = (char)(ticks + '0');
    text[7] = (char)(SfCountdownBlink + '0');
    text[8] = 0;
    SfCountdownTextId = (uint16_t)TextReplaceString(SfCountdownTextId, text);
    if (minutes > 0) {
        if (SfCountdownState != 2) {
            SfCountdownState = 2;
            if (SfInterfaceMode == 1)
                TextSetStringIntensity(SfCountdownTextId, (uint8_t)(SfCountdownColorA[0] + 20), (uint8_t)(SfCountdownColorA[1] + 30), (uint8_t)(SfCountdownColorA[2] + 40));
            else
                TextSetStringIntensity(SfCountdownTextId, SfCountdownColorB[0], SfCountdownColorB[1], SfCountdownColorB[2]);
        }
    } else if (SfCountdownState != 1) {
        SfCountdownState = 1;
        TextSetStringIntensity(SfCountdownTextId, 192, 80, 96);
    }
}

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

/* SniperSetupCamera: retail 0x8002FB1C, 252 bytes; prototype 0x800308B0 (SIPHON.MAP). */
int32_t SniperSetupCamera(void)
{
    typedef struct { uint8_t pad[3356]; int32_t fov; uint8_t pad2[32]; uint8_t flag; } SfSniperCamView;
#ifdef SF_PS1_MATCHING
    extern SfSniperCamView sniperCam __asm__("gSniperCam");
#else
    /* host builds: launder the pointer; the host gSniperCam view is smaller than the camera */
    SfSniperCamView *volatile sniperCamHost = (SfSniperCamView *)(void *)&gSniperCam;
#define sniperCam (*sniperCamHost)
#endif
    extern uint8_t gSniperView[];
    extern uint8_t SfSniperCamMode[];
    extern uint8_t SfSniperCamParams[];
    extern int32_t SfSniperViewFov;
    extern int32_t SfSniperViewFovTarget;
    extern SfCamera *gCamera;
    extern uint8_t CameraInit(uint8_t *cam, uint8_t *camera, SfOffset4 *position, SfOffset4 *angle, int32_t fov,
                              void *view, uint8_t priority, int32_t a7, uint8_t *mode, uint8_t *params, uint8_t activate, uint8_t display);
    CameraInit((uint8_t *)&sniperCam, 0, 0, 0, 827, gSniperView, 2, 1000, SfSniperCamMode, SfSniperCamParams, 0, 0);
    CameraSetParent((SfCamera *)&sniperCam, (const SfParentLink *)gCamera);
    sniperCam.fov = 137;
    sniperCam.flag = 1;
    CameraAccessMoveInfo((SfCamera *)&sniperCam, 1, 8, 2);
    sniperCam.fov = 827;
    sniperCam.flag = 1;
    CameraAccessMoveInfo((SfCamera *)&sniperCam, 1, 8, 3);
    SfSniperViewFov = 827;
    SfSniperViewFovTarget = 827;
    return 1;
#ifndef SF_PS1_MATCHING
#undef sniperCam
#endif
}

/* AllocateFromTerrainCache: retail 0x8008012C, 736 bytes; prototype 0x8007F8AC (SIPHON.MAP). */
int32_t AllocateFromTerrainCache(uint8_t *owner_view, uint8_t *sector, SfAddress **blocks)
{
#ifdef SF_PS1_MATCHING
#define TERRAIN_CACHE_ASSERT_BREAK() __asm__ volatile("break 255")
#else
#define TERRAIN_CACHE_ASSERT_BREAK() ((void)0)
#endif
    typedef struct SfTerrainCacheBlock {
        int32_t opaque_00;
        int32_t owner_04;
        uint8_t *sector_08;
        int32_t vram_0c;
        int32_t time_10;
    } SfTerrainCacheBlock;
    extern int32_t gSectorsPerBlock;
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern int32_t gTerrainCacheInactiveBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(int32_t kind, int32_t zero, const char *file, int32_t line);
    extern void FindBadCacheEntries(void);
    SfTerrainCacheBlock **out = (SfTerrainCacheBlock **)blocks;
    SfTerrainCacheBlock *b;
    int32_t i;
    int32_t count;
    int32_t needed;
    int32_t left;
    int32_t oldest;
    uint8_t found;

    found = 0;
    needed = sector[8] / gSectorsPerBlock;
    count = 0;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (((SfTerrainCacheBlock *)gTerrainCache)[i].owner_04 == (int32_t)(uintptr_t)owner_view) {
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 <= 0) return 0;
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 >= 2) {
                found = 1;
                ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 = 0;
                gTerrainCacheInactiveBlocks--;
            }
        }
    }
    if (found) return -1;
    if (gTerrainCacheInactiveBlocks < needed) {
        FindBadCacheEntries();
        if (gTerrainCacheInactiveBlocks < needed) TERRAIN_CACHE_ASSERT_BREAK();
    }
    while (gTerrainCacheFreeBlocks < needed) {
        oldest = 0x7FFFFFFF;
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 >= 2 && ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 < oldest) oldest = ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10;
        }
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            b = &((SfTerrainCacheBlock *)gTerrainCache)[i];
            if (b->time_10 == oldest) {
                if (b->time_10 == -1)
                    EGSDebugAssert(1, 0, SfTerrainSourceFile, 274);
                b->time_10 = 1;
                b->owner_04 = 0;
                b->vram_0c = -1;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    left = needed;
    for (i = 0; left > 0; i++) {
        if (i >= gNumTerrainDataBlocks) return count;
        if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 == 1) {
            left--;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].owner_04 = (int32_t)(uintptr_t)owner_view;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].sector_08 = sector;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].vram_0c = sector[9];
            ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 = -1;
            out[count++] = &((SfTerrainCacheBlock *)gTerrainCache)[i];
            gTerrainCacheFreeBlocks--;
            gTerrainCacheInactiveBlocks--;
        }
    }
    return count;
#undef TERRAIN_CACHE_ASSERT_BREAK
}

/* WhichBoneIsHit: retail 0x800674E4, 768 bytes; prototype 0x80066A4C (SIPHON.MAP). */
int32_t WhichBoneIsHit(uint8_t *gobj, SfOffset4 *hitDir, int32_t **bones, int32_t *part)
{
#define SF_BONE_DOT(a, b, d) (*(d) = (int32_t)(a).word[0] * (int32_t)(b).word[0] + (int32_t)(a).word[1] * (int32_t)(b).word[1] + (int32_t)(a).word[2] * (int32_t)(b).word[2], *(d) = *(d) >= 0 ? *(d) >> 12 : -(-*(d) >> 12))
    extern int32_t rightHitMinCos;
    extern int32_t leftHitMinCos;
    extern int32_t frontHitMinCos;
    extern int32_t backHitMinCos;
    extern uint8_t mWhichBoneIsHitInit;
    extern int32_t mBoneHitTorso[];
    extern int32_t mBoneHitRight[];
    extern int32_t mBoneHitLeft[];
    extern int32_t mBoneHitFrontBack[];
    extern int rand(void);
    extern int32_t rcos(int32_t angle);
    SfOffset4 dir;
    SfOffset4 side;
    SfOffset4 facing;
    int32_t dot;
    int32_t pick;
    uint32_t flags;

    pick = rand();
    flags = 0;
    facing.word[0] = (*(int16_t **)(gobj + 12))[2];
    facing.word[1] = (*(int16_t **)(gobj + 12))[5];
    facing.word[2] = (*(int16_t **)(gobj + 12))[8];
    facing.word[1] = (uint32_t)-(int32_t)facing.word[1];
    pick &= 3;
    if (mWhichBoneIsHitInit) {
        rightHitMinCos = rcos(455);
        leftHitMinCos = rcos(455);
        frontHitMinCos = rcos(739);
        backHitMinCos = rcos(739);
        mWhichBoneIsHitInit = 0;
    }
    dir = *hitDir;
    dir.word[1] = 0;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    facing.word[1] = 0;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&facing, (uint32_t)(uintptr_t)&facing);
    side.word[0] = facing.word[2];
    side.word[1] = 0;
    side.word[2] = (uint32_t)-(int32_t)facing.word[0];
    *part = 4;
    SF_BONE_DOT(dir, side, &dot);
    if (dot >= leftHitMinCos) {
        flags |= 2;
    } else if (dot <= -rightHitMinCos) {
        flags |= 1;
    }
    SF_BONE_DOT(dir, facing, &dot);
    if (dot >= backHitMinCos) {
        flags |= 8;
    } else if (dot <= -frontHitMinCos) {
        flags |= 4;
    }
    if (flags & 2) {
        *bones = mBoneHitRight;
        return (pick & 1) ? 5 : 6;
    }
    if (flags & 1) {
        *bones = mBoneHitLeft;
        return (pick & 1) ? 11 : 12;
    }
    if (flags & 0xC) {
        *bones = mBoneHitFrontBack;
        *part = 2;
        return (pick & 1) ? 14 : 13;
    }
    *bones = mBoneHitTorso;
    return mBoneHitTorso[pick];
#undef SF_BONE_DOT
}

/* NPCRollTowardPath: retail 0x8005BEB4, 488 bytes; prototype 0x8005CE84 (SIPHON.MAP). */
void NPCRollTowardPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    SfOffset4 delta;
    SfOffset4 end;
    int32_t link;

    if (*(int16_t *)(npc + 48) == 32766) {
        link = getPointActionLink(pathInfo, obj);
        delta.word[0] = ((PathPt *)pathInfo)[link].x;
        delta.word[1] = ((PathPt *)pathInfo)[link].y;
        delta.word[2] = ((PathPt *)pathInfo)[link].z;
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&delta, (uint32_t)(uintptr_t)npc);
        end.word[0] = ((PathPt *)pathInfo)[npc[67]].x;
        end.word[1] = ((PathPt *)pathInfo)[npc[67]].y;
        end.word[2] = ((PathPt *)pathInfo)[npc[67]].z;
        (*(uint8_t **)(*(uint8_t **)(obj + 12) + 408))[68] = 1;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 72) = end;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 88) = delta;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            *(int16_t *)(npc + 48) = 32767;
            npc[73] = (uint8_t)(link | 0x80);
            pointActionMoveMode = 5;
            npc[65] = 0;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        if (npc[73] & 0x80) {
            CASRequestAction(*(int16_t *)(obj + 2), 46);
            npc[73] &= 0x7f;
        } else {
            *(int16_t *)(npc + 48) = 0;
        }
    }
}

/* NPCRollAwayFromPath: retail 0x8005C09C, 528 bytes; prototype 0x8005D070 (SIPHON.MAP). */
void NPCRollAwayFromPath(uint8_t *obj)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPt;
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *npc = *(uint8_t **)(obj + 28);
    SfOffset4 delta;
    SfOffset4 end;

    if (*(int16_t *)(npc + 48) == 32766) {
        delta.word[0] = ((PathPt *)pathInfo)[npc[67]].x;
        delta.word[1] = ((PathPt *)pathInfo)[npc[67]].y;
        delta.word[2] = ((PathPt *)pathInfo)[npc[67]].z;
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&delta, (uint32_t)(uintptr_t)npc);
        end.word[0] = ((PathPt *)pathInfo)[npc[73]].x;
        end.word[1] = ((PathPt *)pathInfo)[npc[73]].y;
        end.word[2] = ((PathPt *)pathInfo)[npc[73]].z;
        (*(uint8_t **)(*(uint8_t **)(obj + 12) + 408))[68] = 1;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 72) = end;
        *(SfOffset4 *)(*(uint8_t **)(*(uint8_t **)(obj + 12) + 408) + 88) = delta;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            *(int16_t *)(npc + 48) = 32767;
            pointActionMoveMode = 5;
            npc[65] = 0;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        uint32_t bits = (*(uint32_t **)(obj + 16))[0];
        pointActionMoveMode = 5;
        if (!(bits & 0x400)) {
            if (npc[73] != npc[67]) {
                npc[73] = npc[67];
                CASRequestAction(*(int16_t *)(obj + 2), 46);
            } else {
                *(int16_t *)(npc + 48) = 0;
            }
        }
    }
}

/* PhysicsApplyFrictionToVelocity: retail 0x80022674, 716 bytes; prototype 0x8002426C (SIPHON.MAP). */
int32_t PhysicsApplyFrictionToVelocity(int32_t friction, int32_t *vel, int32_t mode, int32_t *plane, int32_t *out)
{
    extern int32_t EGSMathFIXDiv(int32_t dividend, int32_t divisor);
    int32_t mag;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a zero-vector test here (no SIPHON.MAP name). */
#define SF_PHYSICS_VECTOR_IS_ZERO(v) ({ int32_t *_v = (v); _v[0] == 0 && _v[1] == 0 && _v[2] == 0; })
#else
#define SF_PHYSICS_VECTOR_IS_ZERO(v) ((v)[0] == 0 && (v)[1] == 0 && (v)[2] == 0)
#endif
    if (friction <= 0 || (plane != 0 && SF_PHYSICS_VECTOR_IS_ZERO(plane) == 1) || (vel != 0 && SF_PHYSICS_VECTOR_IS_ZERO(vel) == 1)) {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    } else {
        switch (mode) {
        case 0:
            EGSMath_VectorModulus(vel, &mag);
            if (friction < mag) {
                friction = -friction;
                out[0] = EGSMathFIXMul(vel[0], friction);
                out[1] = EGSMathFIXMul(vel[1], friction);
                out[2] = EGSMathFIXMul(vel[2], friction);
                out[0] = EGSMathFIXDiv(out[0], mag);
                out[1] = EGSMathFIXDiv(out[1], mag);
                out[2] = EGSMathFIXDiv(out[2], mag);
            } else {
                EGSMath_VectorNegate((const SfVector3 *)vel, (SfVector3 *)out);
            }
            break;
        case 1:
            if (friction < 4096) {
                friction = -friction;
                out[0] = EGSMathFIXMul(vel[0], friction);
                out[1] = EGSMathFIXMul(vel[1], friction);
                out[2] = EGSMathFIXMul(vel[2], friction);
            } else {
                EGSMath_VectorNegate((const SfVector3 *)vel, (SfVector3 *)out);
            }
            break;
        case 2: {
            int32_t scale;
            EGSMath_VectorModulus(vel, &mag);
            /* the scale lives in its own stack slot (taken by address) and is negated per call */
            *&scale = EGSMathFIXMul(friction, mag);
            if (scale < 4096) {
                out[0] = EGSMathFIXMul(vel[0], -*&scale);
                out[1] = EGSMathFIXMul(vel[1], -*&scale);
                out[2] = EGSMathFIXMul(vel[2], -*&scale);
            } else {
                EGSMath_VectorNegate((const SfVector3 *)vel, (SfVector3 *)out);
            }
            break;
        }
        }
        if (out[0] == 0)
            out[0] = vel[0] > 0 ? -1 : (int32_t)((uint32_t)vel[0] >> 31);
        if (out[1] == 0)
            out[1] = vel[1] > 0 ? -1 : (int32_t)((uint32_t)vel[1] >> 31);
        if (out[2] == 0)
            out[2] = vel[2] > 0 ? -1 : (int32_t)((uint32_t)vel[2] >> 31);
        if (plane != 0)
            EGSGeometry_VectorProjectOnPlane((const uint32_t *)out, (const uint32_t *)plane, (uint32_t *)out);
    }
#undef SF_PHYSICS_VECTOR_IS_ZERO
    return 1;
}

/* WeaponGetTip: retail 0x800456D0, 808 bytes; prototype 0x800466D0 (SIPHON.MAP). */
int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTipMatrix;
    extern uint8_t gWeaponInfo[32];
#ifdef SF_PS1_MATCHING
    /* the function's static matrix: stores go through lui per field, the call takes its address */
    extern SfTipMatrix tipm __asm__("SfWeaponGetTipM");
    extern SfTipMatrix tipmcall[] __asm__("SfWeaponGetTipM");
#else
    SfTipMatrix *const tipmcall = (SfTipMatrix *)(void *)SfWeaponGetTipM;
#define tipm (*tipmcall)
#endif
    uint8_t *w;
    int32_t type = *((uint8_t *)&gameObjectsInfo[*(int16_t *)(gobj + 2)] + 36);

    if (type != 0 && type >= 26)
        return 0;
    if (type != 0) {
        w = gWeaponInfo + type * 32;
    } else {
        uint32_t f = *(uint32_t *)((uint8_t *)&gameObjectsInfo[*(int16_t *)(gobj + 2)] + 36) & 0x3000;
        if (f != 0x1000) {
            w = gWeaponInfo;
            if (f == 0x2000)
                w = gWeaponInfo + 640;
        } else {
            w = gWeaponInfo + 608;
        }
    }
    tip[0] = 0;
    tip[1] = (int8_t)w[26];
    tip[2] = (int8_t)w[27];
#define SF_TIP_FRAME (*(SfTipMatrix **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32))
    tipmcall->m[0][0] = SF_TIP_FRAME->m[0][0];
    tipm.m[0][1] = -SF_TIP_FRAME->m[0][1];
    tipm.m[0][2] = SF_TIP_FRAME->m[0][2];
    tipm.m[1][0] = -SF_TIP_FRAME->m[1][0];
    tipm.m[1][1] = SF_TIP_FRAME->m[1][1];
    tipm.m[1][2] = -SF_TIP_FRAME->m[1][2];
    tipm.m[2][0] = SF_TIP_FRAME->m[2][0];
    tipm.m[2][1] = -SF_TIP_FRAME->m[2][1];
    tipm.m[2][2] = SF_TIP_FRAME->m[2][2];
    tipm.t[0] = SF_TIP_FRAME->t[0];
    tipm.t[1] = -SF_TIP_FRAME->t[1];
    tipm.t[2] = SF_TIP_FRAME->t[2];
#undef SF_TIP_FRAME
    ApplyMatrixLV((SfMatrix32 *)tipmcall, (const SfVector3 *)tip, (SfVector3 *)tip);
    tip[0] += tipm.t[0];
    tip[1] += tipm.t[1];
    tip[2] += tipm.t[2];
#ifndef SF_PS1_MATCHING
#undef tipm
#endif
    return 1;
}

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

/* iDamagePacketFree: retail 0x8006725C, 56 bytes; AUTHORED name. */
void iDamagePacketFree(uint8_t *packet, int32_t prev)
{
    extern uint8_t SfDamageInitByte_801167E0;
    extern uint8_t SfDamagePacketList[];
    if (prev != 16)
        SfDamagePacketList[prev * 32 + 29] = packet[29];
    else
        SfDamageInitByte_801167E0 = packet[29];
}

/* DamagePacketUpdate: retail 0x80067294, 436 bytes; prototype 0x800667FC (SIPHON.MAP). */
void DamagePacketUpdate(void)
{
    typedef struct SfDamagePacket {
        int32_t x_00;
        int32_t z_04;
        int16_t y_08;
        int16_t dir_0a[3];
        int16_t target_10;
        int16_t part_12;
        int16_t owner_14;
        int16_t type_16;
        int32_t damage_18;
        uint8_t timer_1c;
        uint8_t next_1d;
        uint8_t flag_1e;
        uint8_t pad_1f;
    } SfDamagePacket;
    typedef struct SfDamageVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDamageVec;
#ifdef SF_PS1_MATCHING
    extern SfDamagePacket sfDamagePacketView[] __asm__("SfDamagePacketList");
#else
    SfDamagePacket *const sfDamagePacketView = (SfDamagePacket *)(void *)SfDamagePacketList;
#endif
    extern uint8_t SfDamageInitByte_801167E0;
    extern int32_t gPlayerOffset;
    extern void iDamageShowParticle(int32_t index, int32_t a1, int32_t effect, int32_t *pos, int32_t *dir);
    extern void DamageGobjCAS2(int32_t target, int32_t owner, int32_t type, int32_t part, int32_t damage, int32_t flag,
                               SfDamageVec *pos, SfDamageVec *dir);
    extern void iDamagePacketFree(uint8_t *packet, int32_t prev);
    SfDamageVec pos;
    SfDamageVec dir;
    int32_t prev = 16;
    int32_t index = SfDamageInitByte_801167E0;

    while (index != 16) {
        SfDamagePacket *packet = &sfDamagePacketView[index];

        if (--packet->timer_1c == 0) {
            int32_t target;

            pos.x = packet->x_00;
            pos.y = packet->y_08;
            pos.z = packet->z_04;
            dir.x = packet->dir_0a[0];
            dir.y = packet->dir_0a[1];
            dir.z = packet->dir_0a[2];
            target = packet->target_10;
            if (target < 0) {
                iDamageShowParticle(packet->owner_14, 0, packet->damage_18, (int32_t *)&pos, (int32_t *)&dir);
            } else {
                uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[target] + 52);

                if (**(int32_t **)(gobj + 8) != 0 || target == gPlayerOffset) {
                    if (gobj[34] != 2 || (*(uint32_t *)(*(uint8_t **)(gobj + 28) + 32) & 0x200)) {
                        DamageGobjCAS2(packet->target_10, packet->owner_14, packet->type_16, packet->part_12,
                                       packet->damage_18, packet->flag_1e, &pos, &dir);
                    }
                }
            }
            iDamagePacketFree((uint8_t *)packet, prev);
        } else {
            prev = index;
        }
        index = packet->next_1d;
    }
}

/* SfDamageGobjRelativePoint: retail 0x80067448, 156 bytes; AUTHORED name. */
void SfDamageGobjRelativePoint(int32_t *point, uint8_t *gobj, int32_t *out)
{
    int32_t t[3];
    t[0] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 20);
    t[1] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 24);
    t[2] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 28);
    t[1] = -t[1];
    out[0] = point[0] - t[0];
    out[1] = point[1] - t[1];
    out[2] = point[2] - t[2];
}

/* NPCFaceDirection: retail 0x8005DC08, 528 bytes; prototype 0x8005EB20 (SIPHON.MAP). */
int32_t NPCFaceDirection(uint8_t *gobj, int32_t *target)
{
    extern int32_t SfNpcFaceDelta[4];
    extern int32_t rsin(int32_t angle);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t fwd[4];
    int32_t result = 1;
    int32_t cur;
    int32_t diff;
#define SF_FACE_M (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))
#define SF_SET_ORIENTATION_XZ(dir) \
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)(dir), (uint32_t *)(*(uint8_t **)(gobj + 12) + 192)); \
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2((dir)[0], (dir)[2]); \
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = 0

    fwd[0] = SF_FACE_M[2];
    fwd[1] = SF_FACE_M[5];
    fwd[2] = SF_FACE_M[8];
    fwd[1] = -fwd[1];
    cur = ratan2(fwd[2], fwd[0]);
    diff = ratan2(target[2], target[0]) - cur;
    if (diff > 2048)
        diff -= 4096;
    if (diff < -2048)
        diff += 4096;
    if ((diff >= 0 ? diff : -diff) < 819) {
        *(uint32_t *)(npc + 32) &= ~0x1000;
        SF_SET_ORIENTATION_XZ(target);
        MovementGobjRegisterCharacterMovement(gobj, 0, 5);
    } else {
        if (diff > 0)
            cur += 819;
        else
            cur -= 819;
        SfNpcFaceDelta[0] = rcos(cur);
        SfNpcFaceDelta[1] = 0;
        SfNpcFaceDelta[2] = rsin(cur);
        SF_SET_ORIENTATION_XZ(SfNpcFaceDelta);
        MovementGobjRegisterCharacterMovement(gobj, 0, 5);
        if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
            *(SfOffset4 *)npc = *(SfOffset4 *)target;
            *(uint32_t *)(npc + 32) |= 0x1000;
        }
        result = 0;
    }
#undef SF_SET_ORIENTATION_XZ
#undef SF_FACE_M
    return result;
}

/* HMDLOSLoop: retail 0x80075F98, 516 bytes; prototype 0x800759F4 (SIPHON.MAP). */
uint32_t HMDLOSLoop(uint8_t *gobj)
{
    typedef struct SfLosVec4 { int32_t x, y, z, w; } SfLosVec4;
    typedef struct SfLosBox {
        uint8_t pad_00[0x48];
        uint8_t out_48[0x10];
        SfLosVec4 normal_58;
        SfLosVec4 point_68;
        uint8_t pad_78[0x18];
        uint8_t *sub_90;
        uint8_t pad_94[4];
        uint8_t sub_98[0x0C];
        uint8_t *frame_a4;
        uint8_t pad_a8[0x10];
    } SfLosBox;
    typedef struct SfLosHitRec {
        uint8_t pad_00[0x10];
        SfLosVec4 normal_10;
        SfLosVec4 point_20;
    } SfLosHitRec;
    extern int16_t losEndPointZ;
    extern void *losBlocker;
    extern int32_t losAnimFace[];
    extern uint8_t losRay[];
    extern uint8_t gWeaponInfo[32];
    extern void InitBxv2(SfLosBox *box, uint8_t *faces, int32_t damage, uint32_t flags);
    extern void LOSSetupGTE(uint8_t *frame);
    extern int32_t LOSRotBoxV(SfLosBox *box, int32_t dist, void *out, void *result);
    SfLosBox box;
    int32_t last;
    int32_t i;
    uint32_t mask;

    last = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 32) + 4);
    box.sub_90 = box.sub_98;
    losAnimFace[0] = 3;
    losAnimFace[2] = (int32_t)(uintptr_t)&losAnimFace[3];
    mask = 0;
    for (i = last; i >= 0; i--) {
        uint8_t *frame = ((uint8_t **)*(uint8_t **)(gobj + 24))[i];
        uint8_t *hmd = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 32);
        uint8_t *faces = hmd + *(int32_t *)(hmd + 20) + i * 32;
        if (i == last) {
            uint8_t *g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[*(uint16_t *)(gobj + 20) & 0x3FF] + 52);
#define SF_HMD_OWNER_INFO ((uint8_t *)&gameObjectsInfo[*(int16_t *)(g + 2)])
            int32_t off;
            if (SF_HMD_OWNER_INFO[36] != 0) {
                off = SF_HMD_OWNER_INFO[36] * 32;
            } else {
                uint32_t f = *(uint32_t *)(SF_HMD_OWNER_INFO + 36) & 0x3000;
                if (f != 0x1000)
                    off = f == 0x2000 ? 640 : 0;
                else
                    off = 608;
            }
#undef SF_HMD_OWNER_INFO
            faces = *(uint8_t **)(gWeaponInfo + off + 4);
            if (faces == 0) {
                mask <<= 1;
                continue;
            }
            frame = ((uint8_t **)*(uint8_t **)(gobj + 24))[8];
        }
        box.frame_a4 = frame;
        InitBxv2(&box, faces, 0, 0);
        LOSSetupGTE(frame);
        mask <<= 1;
        if (LOSRotBoxV(&box, losEndPointZ, box.out_48, losRay)) {
            ((SfLosHitRec *)losBlocker)->point_20 = box.point_68;
            mask |= 1;
            ((SfLosHitRec *)losBlocker)->normal_10 = box.normal_58;
        }
    }
    return mask;
}

/* NPCSetLOSFirstSeen: retail 0x8005AD04, 284 bytes; prototype 0x8005BF34 (SIPHON.MAP). */
void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen, int32_t arg)
{
    typedef struct { uint32_t word_00; uint32_t pad : 3; uint32_t first_seen : 1; } SfNpcSeenFlags;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gNpcAllOnRadarFlag;
    extern void InterfaceAddNPC(int32_t index);
    int32_t id;

    (void)arg;
    if ((int32_t)(*(SfNpcSeenFlags **)(gobj + 20))->first_seen == seen)
        return;
    id = *(int16_t *)(gobj + 2);
    if (id != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 3)
        return;
    if (!gNpcAllOnRadarFlag) {
        if (seen) {
            if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
                InterfaceAddNPC(*(int16_t *)(gobj + 2));
                NPCRecordPlayerSighting(gobj);
            }
        } else {
            InterfaceRemoveNPC(*(int16_t *)(gobj + 2));
        }
    }
    (*(SfNpcSeenFlags **)(gobj + 20))->first_seen = seen;
}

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

/* MovementGobjCrouchCAS: retail 0x8004BAA8, 256 bytes; prototype 0x8004C3A8 (SIPHON.MAP). */
void MovementGobjCrouchCAS(int16_t id, int32_t action)
{
    extern uint8_t sub_8008B164(uint8_t *gobj, int32_t a, int32_t b);
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    int32_t state;

    if (action == 78) {
        if ((*(uint32_t **)(gobj + 16))[0] & 0x2) {
            if (GameSysJoystickGetMode() != 6 && sub_8008B164(gobj, 3, 1))
                CASRequestAction(id, 27);
        } else if (!((*(uint32_t **)(gobj + 16))[0] & 0x100000)) {
            CASRequestAction(id, 11);
        }
    } else {
        state = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) + 60);
        if (state == 5 || (uint32_t)(state - 8) < 2)
            CASRequestAction(id, 78);
    }
}

/* debug: retail 0x8004BBA8, 8 bytes; prototype 0x8004C4A4 (SIPHON.MAP). */
void debug(void)
{
}

/* ObjectMatchToRefID: retail 0x8002A634, 336 bytes; prototype 0x8002B668 (SIPHON.MAP). */
uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type)
{
    int32_t i;
#ifdef SF_PS1_MATCHING
    /* GNU statement expression: the original inlined a helper here (no SIPHON.MAP name). */
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = *(uint8_t **)((uint8_t *)&gameObjectsInfo[_i] + 52); \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
#else
#define SF_LEVEL_OBJECT_GOBJ_INACTIVE(index) \
    (*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) == 0 || \
     *(int32_t *)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[(int16_t)(index)] + 52) + 8) == 0)
#endif
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!SF_LEVEL_OBJECT_GOBJ_INACTIVE(i)
            && ((i != 666) ? (type == gameObjectsModelInfo[gameObjectsInfo[i].definition_00].class_00) : (type == i))
            && *(int32_t *)((uint8_t *)&gameObjectsInfo[i] + 48) == refID) {
            uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[i] + 52);
            if (gobj != 0 && gobj[34] != 4)
                return gobj;
        }
    }
#undef SF_LEVEL_OBJECT_GOBJ_INACTIVE
    return *(uint8_t **)((uint8_t *)&gameObjectsInfo[refID] + 52);
}

/* SniperGetCam: retail 0x8002FC18, 68 bytes; prototype 0x800309AC (SIPHON.MAP). */
SfCamera *SniperGetCam(void)
{
    switch (gSniperMode) {
    case 2:
        return (SfCamera *)&gSniperCam;
    case 3:
    case 4:
        return gCamera;
    default:
        return 0;
    }
}

/* LevelRemoveContactMeiXingMsgForAddingObjectiveMsg: retail 0x80017EA4, 52 bytes; prototype 0x80017AAC (SIPHON.MAP). */
void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void)
{
    extern uint8_t gAddingObjectiveViaQuip;
    extern int32_t gObjectiveAddedMsg;
    extern void StringReplaceContactMeiXingMsg(int32_t message);
    if (gAddingObjectiveViaQuip) {
        int32_t message = gObjectiveAddedMsg;
        gAddingObjectiveViaQuip = 0;
        StringReplaceContactMeiXingMsg(message);
    }
}

/* MovementGobjTeleport: retail 0x8004AB0C, 168 bytes; prototype 0x8004B578 (SIPHON.MAP). */
void MovementGobjTeleport(uint8_t *gobj, void *position, void *direction, int32_t roll)
{
    struct { uint32_t type; void *position; void *direction; void *roll; } reset;
    extern void MovementGobjInitCAS(uint8_t *gobj, int32_t a, int32_t b, int32_t c,
                                    int32_t d, int32_t e, int32_t f);
    if (gobj && *(uint8_t **)(gobj + 12) && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 408)) {
        reset.type = 3;
        reset.position = position;
        reset.direction = direction;
        reset.roll = (void *)(uintptr_t)(uint32_t)roll;
        MovementGobjReset(gobj, &reset);
        MovementGobjInitCAS(gobj, 0, 0, 0, 0, 0, 0);
        CollisionGobjBasicInit(gobj, 0x80000001, -1, -1, -1, -1);
    }
}

/* MovementGobjTeleport_ByXZLookAtPoint: retail 0x8004ABB4, 176 bytes; prototype 0x8004B620 (SIPHON.MAP). */
void MovementGobjTeleport_ByXZLookAtPoint(uint8_t *gobj, SfTransformVector4 *position, SfTransformVector4 *lookAt, int32_t roll)
{
    extern void MovementGobjTeleport(uint8_t *gobj, void *position, void *direction, int32_t roll);
    SfTransformVector4 current;
    SfTransformVector4 direction;
    if (lookAt != 0) {
        if (position == 0) {
            current = **(SfTransformVector4 **)(gobj + 12);
            position = &current;
        }
        direction.x = lookAt->x - position->x;
        direction.y = lookAt->y - position->y;
        direction.z = lookAt->z - position->z;
        direction.y = 0;
        MovementGobjTeleport(gobj, position, &direction, roll);
        return;
    }
    MovementGobjTeleport(gobj, position, 0, roll);
}

/* SfObjectStartSong: authored name, retail 0x80029EF4. Stores the voice ID returned by SysPlaySong. */
int32_t SfObjectStartSong(int32_t channel, int32_t song, uint8_t *gobj)
{
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);
    int32_t voice = SysPlaySong(channel, song, gobj, 0) & 0x7f;
    gobj[1] = (uint8_t)((gobj[1] & 0x80) | voice);
    return voice;
}

/* SfObjectStopSong: retail 0x80029F34, 64 bytes; AUTHORED name. */
uint32_t SfObjectStopSong(uint32_t kind, uint8_t *gobj)
{
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    uint32_t remaining;
    sf_lower_stop_song_request(kind, gobj[1] & 0x7f);
    remaining = gobj[1] & 0x80;
    gobj[1] = (uint8_t)remaining;
    return remaining;
}

/* InterfaceSetMode: retail 0x80044848, 40 bytes; prototype 0x8004545C (SIPHON.MAP). */
int32_t InterfaceSetMode(int32_t mode)
{
    extern int32_t SfInterfaceMode;
    extern uint8_t SfInterfaceAnimating;
    extern int32_t gInterfaceCurrentMode[1];
    int32_t previous = SfInterfaceMode;
    if (mode != previous) {
        SfInterfaceAnimating = 1;
        SfInterfaceMode = mode;
        gInterfaceCurrentMode[0] = 9;
        return previous;
    }
    return mode;
}

/* InterfaceWeaponDisplayUpdate: retail 0x8003FDD0, 48 bytes; prototype 0x800401D4 (SIPHON.MAP). */
void InterfaceWeaponDisplayUpdate(void)
{
    extern uint16_t SfWeaponRoundsStringId;
    extern int32_t gCurrentWeapon[];
    extern uint16_t WeaponMakeRoundsString(uint16_t previous, int32_t weapon);
    SfWeaponRoundsStringId = WeaponMakeRoundsString(SfWeaponRoundsStringId, gCurrentWeapon[0]);
}

/* iCASRequest: retail 0x80028F04, 56 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x800427A8. The same 56 bytes occur once in the SF1 prototype, at 0x8002A35C, immediately before CASRequestAction. */
uint32_t iCASRequest(uint8_t *queue, int32_t action)
{
    uint32_t current = queue[0];
    uint32_t slot = (uint8_t)current;
    if (slot < queue[1]) {
        uint32_t next = current + 1;
        uint32_t base = *(uint32_t *)(queue + 4);
        queue[0] = (uint8_t)next;
#ifdef SF_HOST_TEST
        extern void *sf_draft_guest_ptr(uint32_t address);
        *(uint32_t *)sf_draft_guest_ptr(base + slot * 4) = (uint32_t)action;
#else
        *(uint32_t *)(uintptr_t)(base + slot * 4) = (uint32_t)action;
#endif
    }
    return 1;
}

/* ObjectSoundBlockInit: retail 0x80029E48, 40 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x80044A70. The retail SF1, SF2 and SF3 routines have identical instruction bytes. */
int32_t ObjectSoundBlockInit(uint32_t *block)
{
    int32_t slot;
    uint32_t empty;
    block[1] = 0;
    empty = (uint32_t)-1;
    for (slot = 11; slot >= 0; --slot)
        block[2 + slot] = empty;
    return slot;
}

/* iAnimateFrameSaveOffLocalMatrix: retail 0x8007EC58, 192 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x8009EE08. The same 192 bytes occur once in the SF1 prototype, at 0x8007DC58. */
uint32_t iAnimateFrameSaveOffLocalMatrix(const uint8_t *frame, uint8_t *output)
{
    typedef struct MatrixChunk { uint32_t words[4]; } MatrixChunk;
#ifdef SF_HOST_TEST
    extern void *sf_draft_guest_ptr(uint32_t address);
    const uint8_t *source = (const uint8_t *)sf_draft_guest_ptr(*(const uint32_t *)(frame + 0x20));
#else
    const uint8_t *source = (const uint8_t *)(uintptr_t)*(const uint32_t *)(frame + 0x20);
#endif
    uint16_t *rotation = (uint16_t *)output;
#ifdef SF_PS1_MATCHING
    register uint32_t current __asm__("$2");
    register uint32_t even __asm__("$3");
    register uint32_t translation_x __asm__("$4");
#else
    uint32_t current, even, translation_x;
#endif
    *(MatrixChunk *)output = *(const MatrixChunk *)source;
    *(MatrixChunk *)(output + 0x10) = *(const MatrixChunk *)(source + 0x10);
#ifdef SF_PS1_MATCHING
    __asm__ volatile ("" : : : "memory");
#endif
    current = rotation[0];
    even = rotation[2];
    translation_x = *(const uint32_t *)(output + 0x14);
    *(volatile uint16_t *)(output + 0) = (uint16_t)current;
    current = rotation[1];
    *(volatile uint16_t *)(output + 4) = (uint16_t)even;
    even = rotation[4];
    current = 0u - current;
    *(volatile uint16_t *)(output + 2) = (uint16_t)current;
    current = rotation[3];
    *(volatile uint16_t *)(output + 8) = (uint16_t)even;
    even = rotation[6];
    current = 0u - current;
    *(volatile uint16_t *)(output + 6) = (uint16_t)current;
    current = rotation[5];
    *(volatile uint16_t *)(output + 0x0c) = (uint16_t)even;
    even = rotation[8];
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0a) = (uint16_t)current;
    current = rotation[7];
    *(volatile uint16_t *)(output + 0x10) = (uint16_t)even;
    even = *(const uint32_t *)(output + 0x1c);
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0e) = (uint16_t)current;
    current = *(const uint32_t *)(output + 0x18);
    *(volatile uint32_t *)(output + 0x14) = translation_x;
    *(volatile uint32_t *)(output + 0x1c) = even;
    current = 0u - current;
    *(uint32_t *)(output + 0x18) = current;
    return current;
}

/* SfLevelContactDelayedCallback: retail 0x80017E18, 72 bytes. Authored SF1 name.
 * SF2 SYPHON.MAP names the counterpart iLevelAddingObjectiveMsgDelayedByXA. */
void SfLevelContactDelayedCallback(void)
{
    extern uint8_t gPlayerRadioFlag;
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    extern void iLevelAddingObjectiveMsgDelayed(int32_t argument);
    if (gPlayerRadioFlag) {
        SysExeTickQueueTimer((void *)SfLevelContactDelayedCallback, 1, 0);
    } else {
        iLevelAddingObjectiveMsgDelayed(0);
    }
}

/* SysSoundClearQueuedInterrupt: retail 0x8006CA48, 44 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x8008C730. The SF1 routine schedules the matching queued XA callback with delay and argument zero. */
void SysSoundClearQueuedInterrupt(void)
{
    extern void iSndQueueXACB(void);
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iSndQueueXACB, 0, 0);
}

/* SysHalt: retail 0x80016184, 156 bytes; prototype 0x80015D38 (SIPHON.MAP). */
int32_t SysHalt(uint8_t mode)
{
    extern void EGSDeviceControllerVibrate(int32_t port, int32_t small, int32_t large);
    extern void SysStopAllSongs(void);
    extern void SysStopSound(void);
    extern uint16_t SfStreamFlags;
    extern void iSysCloseWindows(void);
    extern int32_t TextInitialize(int32_t mode);
    extern uint8_t gSysHaltState;
    int32_t result;
    EGSDeviceControllerVibrate(2, 0, 0);
    SfStreamFlags &= 0xfffeu;
    if (mode == 3) {
        SysStopAllSongs();
    } else {
        SysStopSound();
    }
    if (mode == 5) {
        iSysCloseWindows();
    }
    SysStatePush(2);
    result = TextInitialize(0);
    gSysHaltState = mode;
    return result;
}

/* iJoystickFadeCB: retail 0x80034C00, 40 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x8004F098. The callback pops the previous system state and returns the result of SysHalt(5). */
int32_t iJoystickFadeCB(void)
{
    extern int32_t SysHalt(uint8_t mode);
    SysStatePop();
    return SysHalt(5);
}

/* iSysCloseWindows: retail 0x80014CF0, 52 bytes. SF2 disc 8.1 SYPHON.MAP name at 0x8002A564. */
void iSysCloseWindows(void)
{
    extern uint8_t SfDemoWindowId;
    if (SfDemoWindowId != 255) {
        TextRemoveWindow(SfDemoWindowId);
        SfDemoWindowId = 255;
    }
}

/* iSndQueueXACB: retail 0x8006C5F0, 48 bytes. SF2 disc 8.1 SYPHON.MAP name at 0x8008C150. */
void iSndQueueXACB(void)
{
    extern int16_t SfQueuedXaFieldB4;
    extern int16_t SfQueuedXaFieldB0;
    extern int16_t SfQueuedXaFieldB2;
    SF_ENGINE_XA_QUEUE_WORD = 0xffffffffu;
    SfQueuedXaFieldB4 = -1;
    SfQueuedXaFieldB0 = -1;
    SfQueuedXaFieldB2 = -1;
}

/* iLevelAddingObjectiveMsgDelayed: retail 0x80017DD4, 68 bytes. SF2 disc 8.1 SYPHON.MAP name at 0x8002E870. */
void iLevelAddingObjectiveMsgDelayed(int32_t argument)
{
    extern int32_t gObjectiveAddedMsg;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint32_t TextStatusMessage(const char *message, int32_t duration);
#ifdef SF_HOST_TEST
    extern uint32_t SfLevelSetStringNoiseHost(uint16_t handle, uint8_t enabled);
#define SF_LEVEL_SET_STRING_NOISE SfLevelSetStringNoiseHost
#else
    extern uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled);
#define SF_LEVEL_SET_STRING_NOISE TextStringMakeNoise
#endif
    uint16_t item = (uint16_t)TextStatusMessage((const char *)(uintptr_t)(uint32_t)gObjectiveAddedMsg, 0);
    (void)argument;
    if (item != 65535) {
        SF_LEVEL_SET_STRING_NOISE(item, 1);
    }
#undef SF_LEVEL_SET_STRING_NOISE
    gAddingObjectiveViaQuip = 0;
}

/* iAnimateFrameRestoreLocalMatrix: retail 0x8007ED18, 696 bytes. The SF1 prototype body
 * at 0x8007DD18 differs only in two calls and two jumps. The name comes from the
 * SF2 disc 8.1 SYPHON.MAP at 0x8009EEC8. */
uint32_t iAnimateFrameRestoreLocalMatrix(uint8_t *frame, SfTransformMatrix *saved, SfTransformMatrix *current)
{
    SfTransformMatrix m;
    SfTransformVector4 pos;
    SfTransformVector4 savedPos;
    SfTransformVector4 currentPos;

#ifdef SF_HOST_TEST
    extern void *sf_draft_guest_ptr(uint32_t address);
    m = *(SfTransformMatrix *)sf_draft_guest_ptr(*(uint32_t *)(frame + 0x20));
#else
    m = **(SfTransformMatrix **)(frame + 0x20);
#endif
    /* Mirror Y, retaining the original stores to unchanged components. */
    m.m[0][0] = m.m[0][0];
    m.m[0][1] = (int16_t)-m.m[0][1];
    m.m[0][2] = m.m[0][2];
    m.m[1][0] = (int16_t)-m.m[1][0];
    m.m[1][1] = m.m[1][1];
    m.m[1][2] = (int16_t)-m.m[1][2];
    m.m[2][0] = m.m[2][0];
    m.m[2][1] = (int16_t)-m.m[2][1];
    m.m[2][2] = m.m[2][2];
    m.t[0] = m.t[0];
    m.t[1] = 0u - m.t[1];
    m.t[2] = m.t[2];
#ifdef SF_PS1_MATCHING
    /* The PS1 code compares the first eight rotation components in pairs. */
    if (*(int32_t *)&m.m[0][0] == *(int32_t *)&saved->m[0][0] &&
        *(int32_t *)&m.m[0][2] == *(int32_t *)&saved->m[0][2] &&
        *(int32_t *)&m.m[1][1] == *(int32_t *)&saved->m[1][1] &&
        *(int32_t *)&m.m[2][0] == *(int32_t *)&saved->m[2][0] &&
        m.m[2][2] == saved->m[2][2])
#else
    if (m.m[0][0] == saved->m[0][0] && m.m[0][1] == saved->m[0][1] &&
        m.m[0][2] == saved->m[0][2] && m.m[1][0] == saved->m[1][0] &&
        m.m[1][1] == saved->m[1][1] && m.m[1][2] == saved->m[1][2] &&
        m.m[2][0] == saved->m[2][0] && m.m[2][1] == saved->m[2][1] &&
        m.m[2][2] == saved->m[2][2])
#endif
    {
        EGSFrameSetRotationMatrixParent((SfFrame *)frame, current);
    } else {
        current->m[0][0] = m.m[0][0];
        current->m[0][1] = m.m[0][1];
        current->m[0][2] = m.m[0][2];
        current->m[1][0] = m.m[1][0];
        current->m[1][1] = m.m[1][1];
        current->m[1][2] = m.m[1][2];
        current->m[2][0] = m.m[2][0];
        current->m[2][1] = m.m[2][1];
        current->m[2][2] = m.m[2][2];
    }
    pos.x = m.t[0];
    pos.y = m.t[1];
    pos.z = m.t[2];
    savedPos.x = saved->t[0];
    savedPos.y = saved->t[1];
    savedPos.z = saved->t[2];
    currentPos.x = current->t[0];
    currentPos.y = current->t[1];
    currentPos.z = current->t[2];
    if (pos.x == savedPos.x || pos.y == savedPos.y || pos.z == savedPos.z) {
        if (pos.x == savedPos.x) pos.x = currentPos.x;
        if (pos.y == savedPos.y) pos.y = currentPos.y;
        if (pos.z == savedPos.z) pos.z = currentPos.z;
        EGSFrameSetPositionParent((SfFrame *)frame, (const SfVector3 *)&pos);
    }
    current->t[0] = pos.x;
    current->t[1] = pos.y;
    current->t[2] = pos.z;
    return current->t[2];
}

/* iCameraScale: retail 0x8001B120, 260 bytes. Name from SF2 SYPHON.MAP at 0x800313F4.
 * SF1 prototype 0x8001AB9C has the same body after relocating calls and jumps. */
int32_t iCameraScale(uint32_t *camera)
{
    extern int32_t EGSFrameGetLocalAxes(SfAddress frame, SfAddress relative, SfVector3 *x, SfVector3 *y, SfVector3 *z);
    int x[4];
    int y[4];
    int z[4];
#ifdef SF_HOST_TEST
    extern void *sf_draft_guest_ptr(uint32_t address);
#define SF_CAMERA_ADDRESS(a) ((uint8_t *)sf_draft_guest_ptr(a))
#else
#define SF_CAMERA_ADDRESS(a) ((uint8_t *)(uintptr_t)(a))
#endif
    uint32_t frame = *(uint32_t *)SF_CAMERA_ADDRESS(*camera);
    EGSFrameGetLocalAxes(frame, 0, (SfVector3 *)x, (SfVector3 *)y, (SfVector3 *)z);
    x[0] = EGSMathFIXMul(x[0], 27648);
    x[1] = EGSMathFIXMul(x[1], 27648);
    x[2] = EGSMathFIXMul(x[2], 27648);
    y[0] = EGSMathFIXMul(y[0], 27648);
    y[1] = EGSMathFIXMul(y[1], 27648);
    y[2] = EGSMathFIXMul(y[2], 27648);
    EGSFrameSetLocalAxes(SF_CAMERA_ADDRESS(frame), 0, x, y, z);
    *(uint16_t *)(SF_CAMERA_ADDRESS(*camera) + 4) = (uint16_t)((*(uint16_t *)(SF_CAMERA_ADDRESS(*camera) + 4) << 12) / 27648);
#undef SF_CAMERA_ADDRESS
    return 1;
}

/* NPCPickRandomPoint: retail 0x80059488, 236 bytes. Name from SF2 SYPHON.MAP at 0x800791A0. */
int32_t NPCPickRandomPoint(uint8_t *points, int32_t current, int32_t previous)
{
    struct point {
        int16_t position[3];
        uint16_t flags;
        int8_t links[3];
        uint8_t pad;
    };
    extern int rand(void);
    int result = current;
    int start = rand() & 3;
    int i;
    for (i = 0; i < 3; i++) {
        int k = start + i;
        int next;
        int type;
        if (k >= 3)
            k -= 3;
        next = *(k + ((struct point *)points)[current].links);
#ifdef SF_HOST_TEST
        /* The PS1 reads the candidate flags before checking a negative link. */
        if (next < 0)
            continue;
#endif
        type = (((struct point *)points)[next].flags & 0xf00) >> 8;
        if (next >= 0 && next != current && next != previous && type != 1 && type != 7) {
            result = next;
            break;
        }
    }
    return result;
}

/* iCollisionPhysicsVectorProjectOnFaces: retail 0x80072F84, 524 bytes. Name from SF2 SYPHON.MAP at 0x800949BC.
 * SF1 prototype 0x80072AE0 has the same body after relocating calls and jumps. */
void iCollisionPhysicsVectorProjectOnFaces(int32_t *vector, uint8_t **faces, int32_t count,
                                          SfTransformVector4 *direction, int32_t *result, int32_t *modulus)
{
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *modulus);
#define SF_PROJECT_DOT(a, b, output) { \
    int32_t *destination = (output); \
    *destination = (int32_t)((uint32_t)EGSMathFIXMul((a)[0], (b)[0]) + \
                             (uint32_t)EGSMathFIXMul((a)[1], (b)[1]) + \
                             (uint32_t)EGSMathFIXMul((a)[2], (b)[2])); \
    }
    int32_t proj[3];
    int32_t dot;
    int32_t dot2;

    if (count == 1) {
        SF_PROJECT_DOT(vector, (int32_t *)(*faces + 0x44), &dot);
        proj[0] = EGSMathFIXMul(*(int32_t *)(*faces + 0x44), dot);
        proj[1] = EGSMathFIXMul(*(int32_t *)(*faces + 0x48), dot);
        proj[2] = EGSMathFIXMul(*(int32_t *)(*faces + 0x4C), dot);
        result[0] = (int32_t)((uint32_t)vector[0] - (uint32_t)proj[0]);
        result[1] = (int32_t)((uint32_t)vector[1] - (uint32_t)proj[1]);
        result[2] = (int32_t)((uint32_t)vector[2] - (uint32_t)proj[2]);
        if (modulus) {
            EGSMath_VectorModulus(result, modulus);
        }
    } else if (count == 2) {
        SF_PROJECT_DOT(vector, &direction->x, &dot2);
        result[0] = EGSMathFIXMul(direction->x, dot2);
        result[1] = EGSMathFIXMul(direction->y, dot2);
        result[2] = EGSMathFIXMul(direction->z, dot2);
        if (modulus) {
            *modulus = dot2 < 0 ? (int32_t)(0u - (uint32_t)dot2) : dot2;
        }
    } else if (count == 3) {
        result[0] = 0;
        result[1] = 0;
        result[2] = 0;
        if (modulus) {
            *modulus = 0;
        }
    }
#undef SF_PROJECT_DOT
}
