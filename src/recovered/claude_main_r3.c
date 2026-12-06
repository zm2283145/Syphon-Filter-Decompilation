/* Claude match-main round 3 (2026-12-06): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8002CE64: ROTATINGObjDispatch (prototype MAP name; UnfilteredSyphon object.c). Message dispatcher of rotating objects: activation (6) adds the bullet collision box and movement with a constant rotation velocity 0x2AAAAA about z and registers the object in the timer record D_8010B714 through sub_80029F74; deactivation (5) removes them through sub_80029FD4; message 2 calls overlay code 0x801502F0. Retail adds the timer-record calls and the active flag 0x40 to the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ROTATINGObjDispatch(uint8_t *message)
{
    typedef struct SfRtVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfRtVec;
    typedef struct SfRtMove {
        uint8_t pad000[224];
        SfRtVec rotVel;
    } SfRtMove;
    typedef struct SfRtObj {
        uint8_t flags;
        uint8_t pad01[11];
        SfRtMove *move;
    } SfRtObj;
    typedef struct SfRtInfo {
        int32_t type;
        uint8_t pad04[48];
        SfRtObj *runtime;
        uint8_t pad38[20];
    } SfRtInfo;
    typedef struct SfRtMsg {
        uint16_t id;
        uint16_t priority;
        int16_t from;
        int16_t pad06;
        int32_t to;
    } SfRtMsg;
#ifdef SF_PS1_MATCHING
    extern SfRtInfo *sfRtInfos __asm__("gameObjectsInfo");
    extern int32_t sfRtTimer[] __asm__("D_8010B714");
#define SF_RT_INFOS sfRtInfos
#else
    static int32_t sfRtTimer[16];
#define SF_RT_INFOS ((SfRtInfo *)(void *)gameObjectsInfo)
#endif
    extern void sub_80029F74(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj);
    extern void sub_80029FD4(uint8_t *timer, int32_t a, int32_t b, uint8_t *obj);
    extern void SfOvlEntry_801502F0(uint8_t *obj);
#define SF_RT_MSG ((SfRtMsg *)(void *)message)
    SfRtObj *obj = SF_RT_INFOS[SF_RT_MSG->to].runtime;
    SfRtVec rotVel;

    switch (SF_RT_MSG->id) {
    case 6:
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
        obj->flags &= 0x7F;
        MovementAddGobj((uint8_t *)obj);
        rotVel.y = 0;
        rotVel.x = 0;
        rotVel.z = 0x2AAAAA;
        obj->move->rotVel = rotVel;
        sub_80029F74((uint8_t *)sfRtTimer, 0, 15, (uint8_t *)obj);
        obj->flags |= 0x40;
        break;
    case 5:
        CobjRemoveBulletCollisionBoxGobj(obj);
        MovementRemoveGobj((uint8_t *)obj);
        sub_80029FD4((uint8_t *)sfRtTimer, 0, 15, (uint8_t *)obj);
        obj->flags &= ~0x40;
        break;
    case 2:
        SfOvlEntry_801502F0((uint8_t *)obj);
        break;
    }
#undef SF_RT_MSG
#undef SF_RT_INFOS
}

/* 0x8005A67C: sub_8005A67C (inventory boundary unidentified_code_8005A67C). Sets SfNpcDebugNoDamageFlag. Match-main round 3, reconstructed from the US retail executable. */
void sub_8005A67C(int32_t value)
{
    extern int32_t SfNpcDebugNoDamageFlag;

    SfNpcDebugNoDamageFlag = value;
}

/* 0x800C2ED4: sub_800C2ED4 (inventory boundary unidentified_code_800C2ED4). Returns byte 12 of a record. Match-main round 3, reconstructed from the US retail executable. */
uint8_t sub_800C2ED4(uint8_t *record)
{
    return record[12];
}

/* 0x800CACE0: sub_800CACE0 (inventory boundary unidentified_code_800CACE0). Stores a halfword at gCameraArray+4 and returns 0. Match-main round 3, reconstructed from the US retail executable. */
int32_t sub_800CACE0(int16_t value)
{
    *(int16_t *)&gCameraArray.opaque_04[0] = value;
    return 0;
}

/* 0x800C60D8: sub_800C60D8 (inventory boundary unidentified_code_800C60D8). When the serial (CD audio) volume flag SfWord_8011643C is set, mutes it with SsSetSerialVol(0, 0, 0) and clears the flag. Match-main round 3, reconstructed from the US retail executable. */
void sub_800C60D8(void)
{
    extern int32_t SfWord_8011643C;

    if (SfWord_8011643C != 0) {
        SsSetSerialVol(0, 0, 0);
        SfWord_8011643C = 0;
    }
}

/* 0x8002DDBC: sub_8002DDBC (inventory boundary unidentified_code_8002DDBC). Plays song 24 on channel 1 for an object and queues iElectronicStopShockSnd ten ticks later with the song handle. Match-main round 3, reconstructed from the US retail executable. */
void sub_8002DDBC(uint8_t *gobj)
{
    extern int32_t SysPlaySong(int32_t channel, int32_t song, void *gobj, int32_t flags);

    SysExeTickQueueTimer((void *)iElectronicStopShockSnd, 10, (int16_t)SysPlaySong(1, 24, gobj, 0));
}

/* 0x800346D0: sub_800346D0 (retail inventory name). Requests the CAS action of a record (word 4) for the joystick-controlled object when the record count (halfword 20) is positive. Match-main round 3, reconstructed from the US retail executable. */
void sub_800346D0(uint8_t *action)
{
    typedef struct SfCjObj {
        uint8_t pad00[2];
        int16_t id;
    } SfCjObj;
    typedef struct SfCjInfo {
        int32_t type;
        uint8_t pad04[48];
        SfCjObj *runtime;
        uint8_t pad38[20];
    } SfCjInfo;
#ifdef SF_PS1_MATCHING
    extern SfCjInfo *sfCjInfos __asm__("gameObjectsInfo");
#define SF_CJ_INFOS sfCjInfos
#else
#define SF_CJ_INFOS ((SfCjInfo *)(void *)gameObjectsInfo)
#endif
    extern int32_t gCASJoystickGobjID;
    extern void CASRequestAction(int32_t id, int32_t action);
    SfCjObj *obj = SF_CJ_INFOS[gCASJoystickGobjID].runtime;

    if (*(int16_t *)(action + 20) > 0)
        CASRequestAction(obj->id, *(int32_t *)(action + 4));
#undef SF_CJ_INFOS
}

/* 0x800177CC: sub_800177CC (retail inventory name). When zoom entry index of the level data (16-byte entries from offset 12) is nonzero, queues LevelZoom2 with it, cuts the camera behind the player and returns 1; else returns 0. Match-main round 3, reconstructed from the US retail executable. */
int32_t sub_800177CC(int32_t index)
{
    typedef struct SfLvZoom {
        int32_t a;
        int32_t b;
        int32_t c;
        int32_t d;
    } SfLvZoom;
    typedef struct SfLvData {
        uint8_t pad00[12];
        SfLvZoom zoom[1];
    } SfLvData;
#ifdef SF_PS1_MATCHING
    extern SfLvData *sfLvData __asm__("gLevData");
#define SF_LV_DATA sfLvData
#else
#define SF_LV_DATA ((SfLvData *)(void *)gLevData)
#endif
    extern void LevelZoom2(uint8_t *level);
    SfLvZoom *entry = &SF_LV_DATA->zoom[index];

    if (entry->a != 0 || entry->b != 0 || entry->c != 0) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)LevelZoom2, 1, (uint32_t)(uintptr_t)entry);
        GameCameraRequestCutToBehind();
        return 1;
    }
    return 0;
#undef SF_LV_DATA
}

/* 0x80016994: sub_80016994 (retail inventory name). Ticks the exeTickTimerList timers: decrements each timer and, when it expires, clears its callback, unlinks the node and calls the callback with its argument. The list head is read gp-relative but its address is passed absolute (--absolute-la). Match-main round 3, reconstructed from the US retail executable. */
void sub_80016994(void)
{
    typedef struct SfTkTimer {
        void (*callback)(int32_t arg);
        int32_t ticks;
        int32_t arg;
    } SfTkTimer;
    typedef struct SfTkNode {
        SfTkTimer *timer;
        int32_t pad04;
        struct SfTkNode *next;
    } SfTkNode;
    extern uint32_t exeTickTimerList;
    SfTkNode *node;
    SfTkNode *next;
    SfTkTimer *timer;
    void (*callback)(int32_t arg);

    for (node = (SfTkNode *)(uintptr_t)exeTickTimerList; node != 0; node = next) {
        timer = node->timer;
        next = node->next;
        if (--timer->ticks == 0) {
            callback = timer->callback;
            timer->callback = 0;
            EGSListRemove(&exeTickTimerList, (uint32_t)(uintptr_t)node);
            callback(timer->arg);
        }
    }
}

/* 0x80082E40: sub_80082E40 (retail inventory name). Unless terrain streaming is paused, pushes system state 6 and, when the current stream request is a VramSwap request, services stream requests until it completes. Match-main round 3, reconstructed from the US retail executable. */
void sub_80082E40(void)
{
    typedef struct SfVsTask {
        uint8_t pad00[16];
        void (*fn)(void *request);
    } SfVsTask;
    extern uint8_t gTerrainStreamPause;
    extern uint32_t gCurrentStreamReq;
    extern void SysStatePush(int32_t state);
    extern void VramSwap(void *request);
    extern void CheckStreamRequests(int32_t wait);
    SfVsTask **cur = (SfVsTask **)(uintptr_t)gCurrentStreamReq;

    if (gTerrainStreamPause == 0) {
        SysStatePush(6);
        if (cur != 0 && (*cur)->fn == VramSwap && (SfVsTask **)(uintptr_t)gCurrentStreamReq == cur) {
            while ((SfVsTask **)(uintptr_t)gCurrentStreamReq == cur)
                CheckStreamRequests(1);
        }
    }
}

/* 0x80029E70: sub_80029E70 (retail inventory name). Clears the six object callbacks, sets SfByte_80116B70, clears SfWord_80116640 and initialises the three object sound blocks (0x8010B694, D_8010B6D4, D_8010B714). Match-main round 3, reconstructed from the US retail executable. */
void sub_80029E70(void)
{
    extern uint8_t SfByte_80116B70;
    extern int32_t SfWord_80116640;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfObSnd0[] __asm__("SfByte_8010B694");
    extern uint32_t sfObSnd1[] __asm__("D_8010B6D4");
    extern uint32_t sfObSnd2[] __asm__("D_8010B714");
#else
    static uint32_t sfObSnd0[16];
    static uint32_t sfObSnd1[16];
    static uint32_t sfObSnd2[16];
#endif

    ObjectSetMovieDoneCallback(0);
    ObjectSetQuipObjectCallback(0);
    ObjectSetSpecialObjectCallback(0);
    ObjectSetSpecialAmbientCallback(0);
    SfObjectSetCallback8002D56C(0);
    SfObjectSetCallback8002D57C(0);
    SfByte_80116B70 = 1;
    SfWord_80116640 = 0;
    ObjectSoundBlockInit(sfObSnd0);
    ObjectSoundBlockInit(sfObSnd1);
    ObjectSoundBlockInit(sfObSnd2);
}

/* 0x8008B8B0: sub_8008B8B0 (existing binding name; prototype MAP StringUndamagedFlakJacket, UnfilteredSyphon strings.c). Formats use message 24 into the buffer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void sub_8008B8B0(char *buffer)
{
    extern char *gUseMsgs[];
    extern const char *SfWord_80116158;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
    sprintf(buffer, SfWord_80116158, gUseMsgs[24]);
#else
    sf_host_sprintf6(buffer, SfWord_80116158, (uint32_t)(uintptr_t)gUseMsgs[24], 0, 0, 0);
#endif
}

/* 0x8008B82C: sub_8008B82C (existing binding name; prototype MAP StringTakeObjectMsg, UnfilteredSyphon strings.c). Formats the take-object message with the plural suffix for items 18 and 19 when count is not 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void sub_8008B82C(char *buffer, int32_t count, int16_t id)
{
    extern char *gUseMsgs[];
    extern const char *SfWord_8011614C;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
    sprintf(buffer, SfWord_8011614C, gUseMsgs[id],
            (id == 18 || id == 19) ? (count != 1 ? SfPluralSuffix : SfEmptyString) : SfEmptyString, SfTakenText);
#else
    sf_host_sprintf6(buffer, SfWord_8011614C, (uint32_t)(uintptr_t)gUseMsgs[id],
            (uint32_t)(uintptr_t)((id == 18 || id == 19) ? (count != 1 ? SfPluralSuffix : SfEmptyString) : SfEmptyString),
            (uint32_t)(uintptr_t)SfTakenText, 0);
#endif
}

/* 0x800198CC: sub_800198CC (retail inventory name). Mode 0 saves a 16-byte vector and its source pointer in a record; mode 1 restores it when the flag byte is 1; returns 0 for other modes or a cleared flag. Match-main round 3, reconstructed from the US retail executable. */
int32_t sub_800198CC(int32_t mode, uint8_t *vector, int32_t flag, uint8_t *record)
{
    typedef struct SfVrVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfVrVec;
    typedef struct SfVrRec {
        uint8_t pad00[8];
        SfVrVec saved;
        SfVrVec *source;
    } SfVrRec;
    SfVrVec *vec = (SfVrVec *)vector;
    uint8_t result = 1;

    switch (mode) {
    case 0:
        ((SfVrRec *)record)->saved = *vec;
        ((SfVrRec *)record)->source = vec;
        break;
    case 1:
        if ((uint8_t)flag == 1)
            *vec = ((SfVrRec *)record)->saved;
        else
            result = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/* 0x8004D044: sub_8004D044 (retail inventory name). Gives the four taser particle groups (gTaserGobjID | i<<12 | 0x4000) a random colour word 0x8000FF00 | (rand()&31)<<16. Match-main round 3, reconstructed from the US retail executable. */
void sub_8004D044(void)
{
    extern int16_t gTaserGobjID;
    extern void *ParticleFindGroup(int32_t id);
    extern int rand(void);
    uint32_t *found;
    int32_t i;

    for (i = 0; i < 4; i++) {
        found = (uint32_t *)ParticleFindGroup(gTaserGobjID | (i << 12) | 0x4000);
        if (found != 0)
            *found = ((rand() & 31) << 16) | 0x8000FF00;
    }
}

/* 0x80028720: sub_80028720 (retail inventory name). Clears the two mask words of the entry clear and sets those of entry set (32-byte table) in an object state. Match-main round 3, reconstructed from the US retail executable. */
void sub_80028720(uint8_t *obj, int32_t clear, int32_t set)
{
    typedef struct SfMkEntry {
        uint32_t pad00;
        uint32_t setA;
        uint32_t clearA;
        uint32_t setB;
        uint32_t clearB;
        uint8_t pad14[12];
    } SfMkEntry;
    typedef struct SfMkState {
        uint32_t maskA;
        uint32_t maskB;
        uint8_t pad08[12];
        SfMkEntry *table;
    } SfMkState;
    typedef struct SfMkObj {
        uint8_t pad00[16];
        SfMkState *state;
    } SfMkObj;
    SfMkEntry *table = ((SfMkObj *)obj)->state->table;

    if (clear != -1) {
        ((SfMkObj *)obj)->state->maskB &= ~table[clear].clearB;
        ((SfMkObj *)obj)->state->maskA &= ~table[clear].clearA;
    }
    if (set != -1) {
        ((SfMkObj *)obj)->state->maskB |= table[set].setB;
        ((SfMkObj *)obj)->state->maskA |= table[set].setA;
    }
}

/* 0x8002C2E8: sub_8002C2E8 (retail inventory name). Revives (health = max, alive) or kills (health -1) a light object and switches it with sub_8002C264 when the other object is active or its state word is set. Match-main round 3, reconstructed from the US retail executable. */
void sub_8002C2E8(uint8_t *obj, uint8_t *other, uint8_t on)
{
    typedef struct SfLsHealth {
        uint8_t pad00[6];
        int16_t max;
        int16_t health;
    } SfLsHealth;
    typedef struct SfLsObj {
        uint8_t flags;
        uint8_t pad01[7];
        int32_t *state;
        uint8_t pad0c[12];
        SfLsHealth *health;
    } SfLsObj;
    extern void sub_8002C264(uint8_t *obj);
    SfLsObj *o = (SfLsObj *)obj;
    SfLsObj *p = (SfLsObj *)other;

    if (on) {
        o->flags = (o->flags | 8) & 0x7F;
        o->health->health = o->health->max;
    } else {
        o->flags = (o->flags & ~8) | 0x80;
        o->health->health = -1;
    }
    if ((p->flags & 0x40) || *p->state != 0)
        sub_8002C264(obj);
}

/* 0x8003477C: sub_8003477C (retail inventory name). Loads joystick configuration 0 bindings 0..8 from the default table D_8010BCC0 through gJoyMap, then clears bindings 9..15 with sub_80034734. Match-main round 3, reconstructed from the US retail executable. */
void sub_8003477C(void)
{
    extern uint32_t gJoyMap[];
    extern void sub_80034734(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BCC0");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    uint32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[0][i] = sfJbDefaults[gJoyMap[i]];
    sub_80034734(0);
}

/* 0x800348D0: sub_800348D0 (retail inventory name). Loads joystick configuration 2 bindings 0..8 from the default table D_8010BD98 through gJoyMap, then clears bindings 9..15. Match-main round 3, reconstructed from the US retail executable. */
void sub_800348D0(void)
{
    extern uint32_t gJoyMap[];
    extern void sub_80034734(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BD98");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    uint32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[2][i] = sfJbDefaults[gJoyMap[i]];
    sub_80034734(2);
}

/* 0x80034964: sub_80034964 (retail inventory name). Loads joystick configuration 6 bindings 0..8 from the default table D_8010BE70 through gJoyMap, then clears bindings 9..15. Match-main round 3, reconstructed from the US retail executable. */
void sub_80034964(void)
{
    extern uint32_t gJoyMap[];
    extern void sub_80034734(int32_t pad);
#ifdef SF_PS1_MATCHING
    extern SfJoystickBinding sfJbDefaults[] __asm__("D_8010BE70");
#else
    static SfJoystickBinding sfJbDefaults[9];
#endif
    int32_t i;

    for (i = 0; i < 9; i++)
        mJoyBtnInfo[6][i] = sfJbDefaults[gJoyMap[i]];
    sub_80034734(6);
}

/* 0x800454C4: sub_800454C4 (retail inventory name). Returns whether a weapon is full: with a clip size, compares the loaded plus carried rounds against clip * (extra clips + 1), else the carried rounds against the clip. Match-main round 3, reconstructed from the US retail executable. */
int32_t sub_800454C4(int32_t weapon)
{
    typedef struct SfWpInfo {
        uint8_t pad00[9];
        uint8_t clip;
        uint8_t pad0a[2];
        uint32_t flags;
        uint8_t pad10[16];
    } SfWpInfo;
#ifdef SF_PS1_MATCHING
    extern SfWpInfo sfWpInfo[] __asm__("gWeaponInfo");
#define SF_WP_INFO sfWpInfo
#else
#define SF_WP_INFO ((SfWpInfo *)(void *)gWeaponInfo)
#endif
    extern uint16_t gWeaponState[][2];
    uint16_t *state = gWeaponState[weapon];
    uint8_t clip = SF_WP_INFO[weapon].clip;
    int32_t extra;

    if (clip != 0) {
        extra = SF_WP_INFO[weapon].flags & 7;
        if (extra != 0)
            return !(state[1] + state[0] < clip * (extra + 1));
        return !(state[1] < clip);
    }
    return 0;
#undef SF_WP_INFO
}

/* 0x80087660: iTextDeleteString (prototype MAP name). Recursively deletes a text string chain: clears and deletes each sprite from gTextCamera, then clears the string record. Match-main round 3, reconstructed from the US retail executable. */
void iTextDeleteString(void *string)
{
    typedef struct SfTdSprite {
        uint8_t pad00[20];
        uint8_t a;
        uint8_t b;
        uint8_t c;
        uint8_t pad17[21];
    } SfTdSprite;
    typedef struct SfTdString {
        SfTdSprite *sprites;
        uint8_t pad04[8];
        uint16_t count;
        uint8_t pad0e[6];
        uint8_t flags;
        uint8_t pad15[3];
        void *next;
    } SfTdString;
    extern void *gTextCamera;
    SfTdString *s = (SfTdString *)string;
    int32_t n;
    SfTdSprite *sprite;

    if (s != 0) {
        n = s->count;
        sprite = s->sprites;
        if (s->next != 0)
            iTextDeleteString(s->next);
        for (; n > 0; n--) {
            sprite->c = 0;
            sprite->b = 0;
            sprite->a = 0;
            EGSDisplayDeleteSprite((SfDisplayView *)gTextCamera, (SfDisplaySprite *)sprite++);
        }
        s->sprites = 0;
        s->flags = 0;
        s->next = 0;
        s->count = 0;
    }
}

/* 0x80040294: sub_80040294 (retail inventory name). Hides the shown weapon icon, makes the current weapon the shown one, shows its icon and updates the weapon display. Match-main round 3, reconstructed from the US retail executable. */
void sub_80040294(void)
{
    extern int32_t SfWeaponShownWeapon;
    extern void *gInterfaceWindow;
    extern int32_t gCurrentWeapon[];
    extern SfSpriteMulti SfWeaponIconMultis[];
    extern void InterfaceWeaponDisplayUpdate(void);

    SpriteHideMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponIconMultis[sf_ui_weapon_view[SfWeaponShownWeapon << 5]]);
    SfWeaponShownWeapon = gCurrentWeapon[0];
    SpriteShowMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponIconMultis[sf_ui_weapon_view[SfWeaponShownWeapon << 5]]);
    InterfaceWeaponDisplayUpdate();
}

/* 0x8006B868: SysStopSound (prototype MAP name). When sound is loaded, stops all songs, switches reverb off, releases the two MIDI blocks and the XA block and the four song sound blocks, then clears the loaded flag. Match-main round 3, reconstructed from the US retail executable. */
void SysStopSound(void)
{
    extern uint8_t SfByte_80116024;
    extern int32_t SfWord_801167F4;
    extern int32_t SfWord_801167F0;
    extern int32_t SfWord_801167F8;
    extern int32_t SfSongHandles[];
    extern void ReleaseMIDI(int32_t midi);
    int32_t i;

    if (SfByte_80116024 != 0) {
        SysStopAllSongs();
        ReverbOff();
        if (SfWord_801167F4 != 0)
            ReleaseMIDI(SfWord_801167F4);
        if (SfWord_801167F0 != 0)
            ReleaseMIDI(SfWord_801167F0);
        ReleaseXA((SfXABlock *)(uintptr_t)SfWord_801167F8);
        for (i = 0; i < 4; i++)
            ReleaseOneSoundBlock((SfSoundBlock *)(uintptr_t)SfSongHandles[i]);
        SfByte_80116024 = 0;
    }
}

/* 0x80088E58: sub_80088E58 (retail inventory name). Adds an item to a 16-entry depth list when its span relative to the list base is in view (near edge below 33, far edge at least -48 or forced) and stores its rounded midpoint depth. Match-main round 3, reconstructed from the US retail executable. */
void sub_80088E58(int32_t unused, uint8_t *list, uint8_t *item, uint8_t force)
{
    typedef struct SfSpItem {
        uint8_t pad00[4];
        int32_t a;
        uint8_t pad08[12];
        int32_t b;
        uint8_t pad18[40];
        int32_t depth;
    } SfSpItem;
    typedef struct SfSpList {
        uint8_t pad00[36];
        int32_t count;
        SfSpItem *items[139];
        int32_t base;
    } SfSpList;
    SfSpList *l = (SfSpList *)list;
    SfSpItem *it = (SfSpItem *)item;
    int32_t base = l->base;
    int32_t sum = it->a + it->b;
    int32_t depth = (sum >= 0 ? sum >> 1 : -(-sum >> 1)) - base;
    int32_t lo;
    int32_t hi;
    int32_t n;

    (void)unused;
    if (it->a < it->b) {
        lo = it->a - base;
        hi = it->b - base;
    } else {
        lo = it->b - base;
        hi = it->a - base;
    }
    if (lo < 33 && (hi >= -48 || force)) {
        n = l->count;
        if (n < 16) {
            l->count = n + 1;
            l->items[n] = it;
            it->depth = depth;
        }
    }
}

/* 0x80056698: sub_80056698 (retail inventory name). Plays the next of four XA quips (rotating byte counter) for an object whose mode is below 2 and marks its state. Match-main round 3, reconstructed from the US retail executable. */
void sub_80056698(int32_t id)
{
    typedef struct SfXqState {
        uint8_t pad00[32];
        uint32_t flags;
        uint8_t pad24[46];
        uint8_t mode;
    } SfXqState;
    typedef struct SfXqObj {
        uint8_t pad00[28];
        SfXqState *state;
    } SfXqObj;
    typedef struct SfXqInfo {
        int32_t type;
        uint8_t pad04[48];
        SfXqObj *runtime;
        uint8_t pad38[20];
    } SfXqInfo;
#ifdef SF_PS1_MATCHING
    extern SfXqInfo *sfXqInfos __asm__("gameObjectsInfo");
#define SF_XQ_INFOS sfXqInfos
#else
#define SF_XQ_INFOS ((SfXqInfo *)(void *)gameObjectsInfo)
#endif
    extern int16_t SfHalf_8010CB1C[];
    extern uint8_t SfByte_80116778;
    extern void SysPlayXA(int32_t track, void *entity, int32_t force);
    SfXqObj *obj = SF_XQ_INFOS[id].runtime;

    if (obj->state->mode < 2) {
        SysPlayXA(SfHalf_8010CB1C[SfByte_80116778 & 3], obj, 0);
        SfByte_80116778++;
        obj->state->flags |= 0x80000000;
    }
#undef SF_XQ_INFOS
}

/* 0x800834D8: sub_800834D8 (retail inventory name). When the persistent-string expiry tick is due (or the system is not playing), cancels the pending sub_80086830 interrupt, posts message 31 and re-arms the tick. Match-main round 3, reconstructed from the US retail executable. */
void sub_800834D8(void)
{
    extern uint32_t gSystemTick[];
    extern uint32_t SfWord_80116828;
    extern void sub_80086830(void);
    int32_t playing = (uint8_t)SfSysStateIsPlaying_80016160();
    uint32_t tick = gSystemTick[0];
    uint32_t next = SfWord_80116828;

    if ((tick + 1 < next && !playing) || next < tick) {
        if (SfWord_80116828 != (uint32_t)-1)
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)sub_80086830, 0, 0);
        SysPostMessage(31, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
        SfWord_80116828 = gSystemTick[0] + 1;
    }
}

/* 0x80031E7C: sub_80031E7C (retail inventory name). Points the game camera at the player target object (follow and watch) when SfByte_80116B7C is set and the player has a target, else resets it; restores joystick mode 6 when it was active. Match-main round 3, reconstructed from the US retail executable. */
void sub_80031E7C(void)
{
    typedef struct SfCwTarget {
        int16_t id;
    } SfCwTarget;
    typedef struct SfCwObj {
        uint8_t pad00[20];
        SfCwTarget *target;
    } SfCwObj;
    typedef struct SfCwInfo {
        int32_t type;
        uint8_t pad04[48];
        uint8_t *runtime;
        uint8_t pad38[20];
    } SfCwInfo;
#ifdef SF_PS1_MATCHING
    extern SfCwObj *sfCwPlayer __asm__("gObjPlayer");
    extern SfCwInfo *sfCwInfos __asm__("gameObjectsInfo");
#define SF_CW_PLAYER sfCwPlayer
#define SF_CW_INFOS sfCwInfos
#else
#define SF_CW_PLAYER ((SfCwObj *)(void *)gObjPlayer)
#define SF_CW_INFOS ((SfCwInfo *)(void *)gameObjectsInfo)
#endif
    extern uint8_t SfByte_80116B7C;
    int32_t mode = GameSysJoystickGetMode();
    int32_t id;

    if (SfByte_80116B7C != 0 && (id = SF_CW_PLAYER->target->id) >= 0)
        GameCameraSetModeFollowAndWatch(1, 0, (SfAddress)(uintptr_t)SF_CW_INFOS[id].runtime, 0);
    else
        GameCameraSetModeFollowAndWatch(0, 0, 0, 0);
    if (mode == 6)
        GameSysJoystickSetMode(6);
#undef SF_CW_PLAYER
#undef SF_CW_INFOS
}

/* 0x80083750: sub_80083750 (retail inventory name). Moves a text string chain: stores the new x through sub_800835C8, sets the first sprite y and shifts the other sprites of every string in the chain by the same delta. Match-main round 3, reconstructed from the US retail executable. */
void sub_80083750(uint8_t *text, int32_t x, int32_t y)
{
    typedef struct SfTmSprite {
        uint8_t pad00[6];
        int16_t y;
        uint8_t pad08[36];
    } SfTmSprite;
    typedef struct SfTmText {
        SfTmSprite *sprites;
        uint8_t pad04[8];
        uint16_t count;
        int16_t x;
        uint8_t pad10[8];
        struct SfTmText *next;
    } SfTmText;
    extern void sub_800835C8(uint8_t *text, int32_t x);
    SfTmText *t = (SfTmText *)text;
    int32_t delta;
    int32_t i;

    t->x = x;
    delta = y - t->sprites->y;
    sub_800835C8(text, x);
    t->sprites->y = y;
    for (; t != 0; t = t->next)
        for (i = 1; i < t->count; i++)
            t->sprites[i].y += delta;
}

/* 0x8006BF1C: SysStopAllSongs (prototype MAP name). When sound is loaded, stops the music underscore (slot 3) and all sounds of the other song blocks except slot 4, resets the ten song volume/pan slots and clears SfWord_80116804. Match-main round 3, reconstructed from the US retail executable. */
void SysStopAllSongs(void)
{
    typedef struct SfSgSlot {
        int32_t a;
        int32_t b;
        int32_t c;
    } SfSgSlot;
    extern uint8_t SfByte_80116024;
    extern int32_t SfWord_80116804;
    extern int32_t SfSongHandles[];
#ifdef SF_PS1_MATCHING
    extern SfSgSlot sfSgSlots[] __asm__("SfData_8011E8C8");
#define SF_SG_SLOTS sfSgSlots
#else
    extern int32_t SfData_8011E8C8[];
#define SF_SG_SLOTS ((SfSgSlot *)(void *)SfData_8011E8C8)
#endif
    int32_t i;

    if (SfByte_80116024 != 0) {
        for (i = 0; i < 6; i++) {
            if (i == 3)
                StopMusicUnderscore();
            else if (i != 4)
                StopAllSoundsInBlock((SfSoundBlock *)(uintptr_t)SfSongHandles[i]);
        }
        for (i = 0; i < 10; i++) {
            SF_SG_SLOTS[i].a = -1;
            SF_SG_SLOTS[i].b = -1;
            SF_SG_SLOTS[i].c = 0;
        }
        SfWord_80116804 = 0;
    }
#undef SF_SG_SLOTS
}

/* 0x80030EEC: sub_80030EEC (retail inventory name). Copies the animation frame into an actor state (or clears it for non-player actors) depending on the player mode flags and the target mode. Match-main round 3, reconstructed from the US retail executable. */
void sub_80030EEC(uint8_t *obj)
{
    typedef struct SfAwAnim {
        uint8_t pad00[44];
        uint16_t frame;
    } SfAwAnim;
    typedef struct SfAwState {
        int16_t target;
        uint8_t pad02[46];
        SfAwAnim *anim;
        uint8_t pad34[20];
        uint16_t frame;
    } SfAwState;
    typedef struct SfAwMode {
        uint8_t pad00[8];
        uint8_t kind;
    } SfAwMode;
    typedef struct SfAwObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        void *mode;
        SfAwState *state;
    } SfAwObj;
    typedef struct SfAwInfo {
        int32_t type;
        uint8_t pad04[48];
        SfAwObj *runtime;
        uint8_t pad38[20];
    } SfAwInfo;
#ifdef SF_PS1_MATCHING
    extern SfAwInfo *sfAwInfos __asm__("gameObjectsInfo");
#define SF_AW_INFOS sfAwInfos
#else
#define SF_AW_INFOS ((SfAwInfo *)(void *)gameObjectsInfo)
#endif
    SfAwObj *o = (SfAwObj *)obj;
    SfAwState *st = o->state;
    SfAwObj *target = SF_AW_INFOS[st->target].runtime;

    if (o->id == gPlayerOffset) {
        if ((*(uint32_t *)o->mode & 0x100002) == 0x100002)
            st->frame = st->anim->frame;
    } else {
        st->frame = 0;
    }
    if (target->mode != 0 && ((SfAwMode *)target->mode)->kind == 2)
        st->frame = st->anim->frame;
#undef SF_AW_INFOS
}

/* 0x80015DC8: sub_80015DC8 (retail inventory name). Movie-transition tick: counts frames, fades the display after 30, loads the overlay named in SfData_8013C720 after 75, and calls the pending callback once both stages are done. Match-main round 3, reconstructed from the US retail executable. */
void sub_80015DC8(void)
{
    extern int16_t SfHalf_80116978;
    extern uint8_t SfByte_80116940;
    extern uint8_t SfByte_801169F0;
    extern void (*SfWord_80116B04)(void);
    extern char SfData_8013C720[];
    extern uint8_t SfOverlayLoadBase[];
    extern void EGSDisplayFadeFull(void);
    extern int32_t SysLoadOverlay(char *name, uint8_t *base, int32_t flag);

    SfHalf_80116978++;
    if (SfByte_80116940 == 0 && SfHalf_80116978 >= 31) {
        SfByte_80116940 = 1;
        EGSDisplayFadeFull();
    } else if (SfHalf_80116978 >= 76) {
        SysLoadOverlay(SfData_8013C720, SfOverlayLoadBase, 0);
        SfByte_801169F0 = 1;
    }
    if (SfByte_801169F0 != 0 && SfByte_80116940 != 0)
        SfWord_80116B04();
}

/* 0x8008D56C: sub_8008D56C (retail inventory name). Shows the locked-object string from SfLockedStringCallback as a status message, or extends the one already showing when its checksum matches. Match-main round 3, reconstructed from the US retail executable. */
void sub_8008D56C(int16_t a, int16_t b)
{
    extern uint16_t SfHalf_80116834;
    extern uint8_t SfByte_80116838;
    extern int32_t TextIsStringShowing(uint16_t handle);
    extern uint16_t TextStatusMessage(char *text, int32_t mode);
    extern uint32_t sub_80086540(uint16_t marker, int32_t ticks);
    char *text = SfLockedStringCallback != 0 ? ((char *(*)(int16_t, int16_t))SfLockedStringCallback)(a, b) : 0;
    uint8_t show;

    if (text != 0) {
        show = 1;
        if (TextIsStringShowing(SfHalf_80116834) && SfByte_80116838 == (uint8_t)TextComputeChecksum((const uint8_t *)text)) {
            sub_80086540(SfHalf_80116834, 60);
            show = 0;
        }
        if (show) {
            SfHalf_80116834 = TextStatusMessage(text, 0);
            SfByte_80116838 = TextComputeChecksum((const uint8_t *)text);
        }
    }
}

/* 0x80097ED8: sub_80097ED8 (retail inventory name). Copies a polygon (count, up to four halfword points and a centre) into a 32-bit point record and marks it valid. Match-main round 3, reconstructed from the US retail executable. */
void sub_80097ED8(uint8_t *src, uint8_t *dst)
{
    typedef struct SfPcIn {
        int32_t count;
        uint8_t pad04[4];
        int16_t *center;
        uint8_t pad0c[8];
        int16_t *points[1];
    } SfPcIn;
    typedef struct SfPcVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPcVec;
    typedef struct SfPcOut {
        int32_t count;
        SfPcVec points[4];
        int32_t cx;
        int32_t cy;
        int32_t cz;
        uint8_t pad50[4];
        uint8_t valid;
    } SfPcOut;
    SfPcIn *in = (SfPcIn *)src;
    SfPcOut *out = (SfPcOut *)dst;
    int32_t i;

    out->count = in->count;
    for (i = 0; i < in->count; i++) {
        out->points[i].x = in->points[i][0];
        out->points[i].y = in->points[i][1];
        out->points[i].z = in->points[i][2];
    }
    out->cx = in->center[0];
    out->cy = in->center[1];
    out->cz = in->center[2];
    out->valid = 1;
}

/* 0x8008C5E0: sub_8008C5E0 (retail inventory name). Republishes the queued requests: posts message 19 for each of the SfWord_8011683C entries of the 6-byte table, remembering their ids in SfData_80116830, and fills the rest of the two slots with -1. Match-main round 3, reconstructed from the US retail executable. */
void sub_8008C5E0(void)
{
    typedef struct SfRqEntry {
        int16_t id;
        uint8_t pad02[4];
    } SfRqEntry;
    extern int32_t SfWord_8011683C;
    extern SfRqEntry SfHalf_8012175A[];
    extern int16_t SfData_80116830[];
    int32_t i;

    for (i = 0; i < SfWord_8011683C; i++) {
        SfData_80116830[i] = SfHalf_8012175A[i].id;
        SysPostMessage(19, 5, SfHalf_8012175A[i].id, SfHalf_8012175A[i].id, 0, 0, 0, 0);
    }
    for (; i < 2; i++)
        SfData_80116830[i] = -1;
}

/* 0x8006D610: sub_8006D610 (retail inventory name). Per-frame sound update: processes the threat music, reapplies the volume/pan of the active song slots and calls sub_8006D408 when its timer has elapsed. Match-main round 3, reconstructed from the US retail executable. */
void sub_8006D610(void)
{
    typedef struct SfSgSlot {
        int32_t bank;
        int32_t sound;
        int32_t arg;
    } SfSgSlot;
    extern int32_t SfWord_80116804;
    extern uint32_t SfWord_80116808;
    extern uint32_t SfWord_8011680C;
    extern uint32_t gSystemTick[];
#ifdef SF_PS1_MATCHING
    extern SfSgSlot sfSgSlots[] __asm__("SfData_8011E8C8");
#define SF_SG_SLOTS sfSgSlots
#else
    extern int32_t SfData_8011E8C8[];
#define SF_SG_SLOTS ((SfSgSlot *)(void *)SfData_8011E8C8)
#endif
    extern void SoundProcessThreat(void);
    extern void sub_8006D408(void);
    int32_t i;

    SoundProcessThreat();
    if (SfWord_80116804 != 0) {
        for (i = 0; i < 10; i++) {
            if (SF_SG_SLOTS[i].bank != -1)
                SysSetSongVolPan(SF_SG_SLOTS[i].bank, SF_SG_SLOTS[i].sound, SF_SG_SLOTS[i].arg, -1, -1);
        }
    }
    if (SfWord_8011680C != (uint32_t)-1 && SfWord_8011680C < gSystemTick[0] - SfWord_80116808)
        sub_8006D408();
#undef SF_SG_SLOTS
}

/* 0x800CA618: sub_800CA618 (retail inventory name). Resets the graphics system and both display buffers and clears the gamma and main ordering tables. Match-main round 3, reconstructed from the US retail executable. */
void sub_800CA618(void)
{
    extern SfOrderingTable SfDisplayGammaOts[];
    extern void GsSwapDispBuff(void);
    int32_t i;

    DrawSync(0);
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    for (i = 0; i < 2; i++) {
        GsClearOt(0, 0, &SfDisplayGammaOts[i]);
        if (gOtbl[i].first != 0)
            GsClearOt(0, 0, &gOtbl[i]);
    }
    DrawSync(0);
}

/* 0x8006FB70: sub_8006FB70 (retail inventory name). Updates movement flags 0x100 and 0x80000 from flag bits 4 and 0x100000 and the speed against 0x40000. Match-main round 3, reconstructed from the US retail executable. */
void sub_8006FB70(uint8_t *obj, int32_t speed)
{
    typedef struct SfStMove {
        uint8_t pad000[404];
        uint32_t flags;
    } SfStMove;
    typedef struct SfStObj {
        uint8_t pad00[12];
        SfStMove *move;
    } SfStObj;
    SfStObj *o = (SfStObj *)obj;
    SfStMove *m;
    uint32_t v;

    m = o->move;
    v = m->flags;
    if (v & 4)
        m->flags = v & ~0x100;
    m = o->move;
    v = m->flags;
    if (v & 0x100000)
        m->flags = v & ~0x80000;
    if (speed <= 0x40000 || (o->move->flags & 4)) {
        m = o->move;
        v = m->flags;
        if (!(v & 0x100000))
            m->flags = v | 0x80000;
    }
    if (speed > 0x40000) {
        SfStMove *last = o->move;

        v = last->flags;
        if (!(v & 4))
            last->flags = v | 0x100;
    }
}
