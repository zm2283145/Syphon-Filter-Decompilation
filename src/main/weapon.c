/* SF1 unit: main_a_retail part 104 of 278 */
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


/* SF1 unit: claude_main_r3 part 18 of 35 */
/* 0x800454C4: WeaponIsFull (retail inventory name). Returns whether a weapon is full: with a clip size, compares the loaded plus carried rounds against clip * (extra clips + 1), else the carried rounds against the clip. Match-main round 3, reconstructed from the US retail executable. */
int32_t WeaponIsFull(int32_t weapon)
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


/* SF1 unit: claude_main_r4 part 17 of 19 */
/* 0x80045554: WeaponAddAmmo (prototype MAP name; UnfilteredSyphon weapon.c). Adds rounds to a weapon: clip weapons fill the reserve up to clip * extra-clip count (overflow tops up the loaded clip, reloading an empty one), clipless-reserve weapons fill the loaded count up to the clip, others just add; refreshes the weapon display for the current weapon and returns the rounds taken. Retail tests the clip size where the prototype tested the taser/no-ammo flag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t WeaponAddAmmo(int32_t weapon, int32_t rounds)
{
    typedef struct SfWaState {
        uint16_t reserve;
        uint16_t loaded;
    } SfWaState;
    typedef struct SfWaInfo {
        uint8_t pad00[9];
        uint8_t clipSize;
        uint8_t pad0A[2];
        uint32_t flags;
        uint8_t pad10[16];
    } SfWaInfo;
    extern SfWaInfo sfWaInfo[] __asm__("gWeaponInfo");
    extern SfWaState sfWaState[] __asm__("gWeaponState");
    extern int32_t gCurrentWeapon;
    extern int32_t WeaponReload(int32_t weapon);
    extern void InterfaceWeaponDisplayUpdate(void);
    SfWaState *state = &sfWaState[weapon];
    int32_t shift;
    int32_t clipSize;
    int32_t reserve;
    int32_t loaded;
    int32_t max;
    int32_t extra;

    if (sfWaInfo[weapon].clipSize != 0) {
        shift = sfWaInfo[weapon].flags & 7;
        if (shift != 0) {
            clipSize = sfWaInfo[weapon].clipSize;
            reserve = state->reserve;
            loaded = state->loaded;
            if (reserve >= clipSize * (shift + 1)) {
                return 0;
            }
            reserve += rounds;
            max = clipSize * shift;
            if (max < reserve) {
                extra = reserve - max;
                reserve = max;
                if (extra != 0) {
                    loaded += extra;
                    if (clipSize < loaded) {
                        rounds -= loaded - clipSize;
                        loaded = clipSize;
                    }
                    state->loaded = loaded;
                }
            }
            state->reserve = reserve;
            if (state->loaded == 0) {
                WeaponReload(weapon);
            }
        } else {
            state->loaded += rounds;
            if (sfWaInfo[weapon].clipSize < state->loaded) {
                rounds -= state->loaded - sfWaInfo[weapon].clipSize;
                state->loaded = sfWaInfo[weapon].clipSize;
            }
        }
    } else {
        state->loaded += rounds;
    }
    if (weapon == gCurrentWeapon) {
        InterfaceWeaponDisplayUpdate();
    }
    return rounds;
}
#endif


/* SF1 unit: main_a_retail part 71 of 278 */
/* SfWeaponPlayerValue_800456AC: retail 0x800456AC, 36 bytes; no prototype map counterpart (authored name). */
int32_t SfWeaponPlayerValue_800456AC(void * gobj)
{
    extern uint8_t * gObjPlayer;
    extern int32_t SfPlayerWeaponValue;
    if (gobj != gObjPlayer)
        return 0;
    return SfPlayerWeaponValue;
}


/* SF1 unit: main_a_retail part 251 of 278 */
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


/* SF1 unit: main_a_retail part 165 of 278 */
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


/* SF1 unit: game_shape_ports part 8 of 14 */
/* 0x80045B10: same instruction shape as Syphon Filter 3 (SCUS-94640) iWeaponAllocateAnim at 0x80065D1C. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (order). */
uint8_t *iWeaponAllocateAnim(int32_t owner, int32_t *index)
{
    extern int32_t mCurWeaponAnimIdx;
    extern int32_t SfWeaponPickupList[];
    extern uint8_t *SfWeaponPickupInfo[];
    int32_t i = mCurWeaponAnimIdx + 1;
    int32_t spare = -1;

    if (i >= 30)
        i = 0;
    while (i != mCurWeaponAnimIdx) {
        int32_t used = SfWeaponPickupList[i];

        if (used == -1)
            break;
        if (!(used & 0x80000000) && spare < 0)
            spare = i;
        i++;
        if (i >= 30)
            i = 0;
    }
    if (i == mCurWeaponAnimIdx) {
        if (*(int32_t *)(SfWeaponPickupInfo[i] + 12) != 0) {
            if (spare >= 0)
                i = spare;
            else
                i++;
        }
    }
    SfWeaponPickupList[i] = owner;
    mCurWeaponAnimIdx = i;
    if (index != 0)
        *index = i;
    return SfWeaponPickupInfo[i];
}


/* SF1 unit: counterpart_matches part 26 of 127 */
/* 0x80045C04: WeaponReplace (prototype MAP name). Re-attaches an NPC's weapon
   animation for its current weapon, or releases the pickup slot when the
   weapon has no master animation. The incomplete-struct asm aliases give
   lui-addressed scalar loads that may still be scheduled across stores. */
void WeaponReplace(uint8_t *gobj)
{
    typedef struct SfWeaponReplaceAnim {
        uint8_t opaque00[9];
        uint8_t kind_09;
        uint8_t opaque0a[2];
        uint32_t frame_0c;
        uint32_t master_10;
        uint8_t opaque14[2];
        uint16_t weapon_16;
        uint32_t source_18;
    } SfWeaponReplaceAnim;
#ifdef SF_PS1_MATCHING
    extern struct SfWeaponReplaceObjectsWord sfWeaponReplaceObjects __asm__("gameObjectsInfo");
    extern struct SfWeaponReplaceCameraWord sfWeaponReplaceCamera __asm__("gCamera");
#define SF_WPN_REPL_OBJECTS (*(uint8_t **)&sfWeaponReplaceObjects)
#define SF_WPN_REPL_CAMERA (*(uint32_t **)&sfWeaponReplaceCamera)
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_WPN_REPL_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_WPN_REPL_CAMERA ((uint32_t *)gCamera)
#endif
#define SF_WPN_REPL_RECORD(g) (SF_WPN_REPL_OBJECTS + *(int16_t *)((g) + 2) * 76)
#define SF_WPN_REPL_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    extern uint32_t SfWeaponPickupList[];
    extern uint8_t *SfWeaponPickupInfo[];
    extern uint8_t gWeaponInfo[];
    extern int32_t mCurWeaponAnimIdx;
    extern uint8_t *iWeaponAllocateAnim(uint8_t *gobj, uint8_t *source);
    extern int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);
    uint8_t *info;
    SfWeaponReplaceAnim *anim;
    int32_t i;

    info = gWeaponInfo + SF_WPN_REPL_INDEX(SF_WPN_REPL_RECORD(gobj)) * 32;
    for (i = 30; i >= 0; i--) {
        if (SfWeaponPickupList[i] == (uint32_t)(uintptr_t)gobj) {
            break;
        }
    }
    if (i >= 0) {
        anim = (SfWeaponReplaceAnim *)SfWeaponPickupInfo[i];
    } else {
        anim = (SfWeaponReplaceAnim *)iWeaponAllocateAnim(gobj, 0);
    }
    if (*(uint32_t *)(info + 4) != 0) {
        uint8_t *frames;
        anim->source_18 = 0;
        anim->kind_09 = 17;
        anim->source_18 = *(uint32_t *)(gobj + 8);
        frames = (uint8_t *)(uintptr_t)*(uint32_t *)((uintptr_t)*(uint32_t *)(gobj + 8) + 24);
        anim->frame_0c = *(uint32_t *)(gobj[34] != 8 ? frames + 32 : frames + 16);
        anim->master_10 = *(uint32_t *)(info + 4);
        anim->weapon_16 = (uint8_t)SF_WPN_REPL_INDEX(SF_WPN_REPL_RECORD(gobj));
        EGSDisplayAddAnim(*SF_WPN_REPL_CAMERA, (uint32_t)(uintptr_t)anim);
    } else {
        uint32_t display;
        anim->frame_0c = 0;
        SfWeaponPickupList[mCurWeaponAnimIdx] = (uint32_t)-1;
        display = *SF_WPN_REPL_CAMERA;
        mCurWeaponAnimIdx--;
        EGSDisplayDeleteAnim((uint8_t *)(uintptr_t)display, (uint8_t *)anim);
    }
#undef SF_WPN_REPL_OBJECTS
#undef SF_WPN_REPL_CAMERA
#undef SF_WPN_REPL_RECORD
#undef SF_WPN_REPL_INDEX
}


/* SF1 unit: counterpart_matches part 74 of 127 */
/* 0x80045E24: WeaponSelect (prototype and demo MAP name). For the player, weapons 28 and 27 step to the previous or next weapon (skipping empty ones unless quiet), the choice becomes gCurrentWeapon and, unless quiet, the weapon is reloaded and CAS action 37 requested; the first selecting object is latched. The weapon is then stored in the object record. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t quiet)
{
    struct SfSelWeaponInfo {
        uint8_t pad0[9];
        uint8_t perClip;
        uint8_t pad1[22];
    };
#ifdef SF_PS1_MATCHING
    extern struct SfSelWeaponInfo sfSelWeapon[] __asm__("gWeaponInfo");
    extern uint16_t sfSelWeaponState[][2] __asm__("gWeaponState");
    extern int32_t sfSelCurWeapon __asm__("gCurrentWeapon");
    extern uint8_t *sfSelPlayer[] __asm__("gObjPlayer");
    extern uint8_t *sfSelObjs[] __asm__("gameObjectsInfo");
#define SF_SEL_OBJS (sfSelObjs[0])
#else
    extern uint8_t gWeaponInfo[];
    extern uint16_t gWeaponState[][2];
    extern int32_t gCurrentWeapon[];
    extern uint8_t *gObjPlayer;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define sfSelWeapon ((struct SfSelWeaponInfo *)(void *)gWeaponInfo)
#define sfSelWeaponState gWeaponState
#define sfSelCurWeapon (gCurrentWeapon[0])
#define sfSelPlayer (&gObjPlayer)
#define SF_SEL_OBJS ((uint8_t *)gameObjectsInfo)
#endif
    extern uint8_t *SfWord_8012B8A0[];
    extern void InterfaceRefreshWeaponIcon(void);
    extern int32_t WeaponGetPreviousID(int32_t weapon);
    extern int32_t WeaponGetNextID(int32_t weapon);
    extern int32_t WeaponReload(int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);

    if (gobj == sfSelPlayer[0]) {
        if (weapon == 28) {
            weapon = WeaponGetPreviousID(sfSelCurWeapon);
            sfSelCurWeapon = weapon;
        } else if (weapon == 27) {
            int32_t next = WeaponGetNextID(sfSelCurWeapon);

            if (!quiet) {
                while (sfSelWeapon[next].perClip == 0 ||
                       (sfSelWeaponState[next][1] == 0 && sfSelWeaponState[next][0] == 0)) {
                    next = WeaponGetNextID(next);
                }
            }
            sfSelCurWeapon = next;
            weapon = next;
        } else {
            sfSelCurWeapon = weapon;
        }
        if (!quiet) {
            InterfaceRefreshWeaponIcon();
            WeaponReload(weapon);
            CASRequestAction(*(int16_t *)(gobj + 2), 37);
        }
        if (SfWord_8012B8A0[0] == (uint8_t *)-1) {
            SfWord_8012B8A0[0] = gobj;
        }
    }
    *(SF_SEL_OBJS + *(int16_t *)(gobj + 2) * 76 + 36) = weapon;
}


/* SF1 unit: demo_map_matches part 61 of 270 */
/* 0x80045F84: WeaponDrop (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Drops the weapon an object is carrying: detaches it from the carrier, places it at the carrier's position with a mode-dependent offset (including the vest height adjustment), registers it in the pickup list and refreshes the pickup display state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void WeaponDrop(void *weapon, int32_t mode)
{
    typedef struct SfWdFrame { int16_t m[3][3]; int16_t pad18; int32_t t[3]; int32_t w32; } SfWdFrame;
    typedef struct SfWdAnim { uint8_t pad0[9]; uint8_t kind; uint8_t flags; uint8_t pad11; SfWdFrame *frame; void *master; int16_t pad20; int16_t type; void *w24; } SfWdAnim;
    typedef struct SfWdSector { uint8_t pad0[16]; struct { uint8_t pad0[32]; int16_t *display; } *model; } SfWdSector;
    typedef struct SfWdHealth { uint8_t pad0[6]; int16_t armor; int16_t health; } SfWdHealth;
    typedef struct SfWdMove { uint8_t pad0[300]; int32_t height; } SfWdMove;
    typedef struct SfWdAnimRoot { uint8_t pad0[12]; uint8_t *pos; uint8_t pad16[8]; SfWdFrame **frames; } SfWdAnimRoot;
    typedef struct SfWdGobj { int16_t h0; int16_t id; int32_t w4; SfWdAnimRoot *anim; SfWdMove *move; int32_t w16; int32_t w20; SfWdHealth *health; } SfWdGobj;
    extern int32_t SfWeaponPickupList[30];
    extern SfWdAnim *SfWeaponPickupInfo[30];
    extern SfWdFrame SfWeaponPickupFrames[30];
    extern uint8_t **sfWdCamera __asm__("gCamera");
    extern uint8_t *sfWdInfos __asm__("gameObjectsInfo");
    extern int32_t gPlayerOffset;
    extern void *SfWeaponPickupDefaultData;
    extern int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);
    extern SfWdSector *sfWdSector(void *pos) __asm__("EGSDisplayGetPointSector");
    extern void *MatrixNormal_0(void *a, void *b);
    extern SfWdAnim *sfWdAlloc(int32_t owner, int32_t *index) __asm__("iWeaponAllocateAnim");
    extern void sfWdAdd(uint8_t *display, SfWdAnim *anim) __asm__("EGSDisplayAddAnim");
#define gobj ((SfWdGobj *)weapon)
#define SF_WD_INFO(i) (sfWdInfos + (i) * 76)
    int32_t i;
    SfWdAnim *anim;
    SfWdAnim *vest;
    SfWdSector *sector;
    SfWdFrame *frame;
    int32_t slot;
    int32_t owner = -1;

    for (i = 0; i < 30; i++) {
        if (SfWeaponPickupList[i] == (int32_t)gobj) {
            anim = SfWeaponPickupInfo[i];
            anim->flags &= ~0x10;
            anim->w24 = 0;
            anim->kind = 17;
            anim->w24 = 0;
            if (!(uint8_t)mode) {
                SfWeaponPickupList[i] = -1;
                anim->frame = 0;
                EGSDisplayDeleteAnim(*sfWdCamera, (uint8_t *)anim);
            } else {
                sector = sfWdSector(anim->frame->t);
                if (sector != 0) {
                    owner = sector->model->display[1];
                    SfWeaponPickupList[i] = owner;
                    SfWeaponPickupFrames[i] = *anim->frame;
                    frame = &SfWeaponPickupFrames[i];
                    SfWeaponPickupFrames[i].w32 = 0;
                    anim->frame = frame;
                    frame->m[0][0] = 0;
                    frame->m[2][0] = 0;
                    frame->m[1][1] = 0;
                    frame->m[1][2] = 0;
                    MatrixNormal_0(frame, frame);
                    frame->t[1] = -(gobj->move->height + 40);
                    anim->type = SF_WD_INFO(gobj->id)[36] ? SF_WD_INFO(gobj->id)[36]
                        : (*(uint32_t *)(SF_WD_INFO(gobj->id) + 36) & 0x3000) == 0x1000 ? 19
                        : (*(uint32_t *)(SF_WD_INFO(gobj->id) + 36) & 0x3000) == 0x2000 ? 20 : 0;
                } else {
                    SfWeaponPickupList[i] = -1;
                    anim->frame = 0;
                    EGSDisplayDeleteAnim(*sfWdCamera, (uint8_t *)anim);
                }
                SF_WD_INFO(gobj->id)[36] = 0;
            }
        }
    }
    if ((uint8_t)mode) {
        if ((gobj->id == gPlayerOffset || (*(uint32_t *)(SF_WD_INFO(gobj->id) + 36) & 0x4000))
            && gobj->health->armor != 0 && gobj->health->health <= 0) {
            if (owner < 0) {
                sector = sfWdSector(gobj->anim->pos + 20);
                if (sector != 0) {
                    owner = sector->model->display[1];
                }
            }
            if (owner >= 0) {
                vest = sfWdAlloc(owner, &slot);
                SfWeaponPickupFrames[slot] = *gobj->anim->frames[13];
                SfWeaponPickupFrames[slot].t[1] = -(gobj->move->height + 40);
                SfWeaponPickupFrames[slot].w32 = 0;
                vest->type = 128;
                if (gobj->id != gPlayerOffset) {
                    *(uint32_t *)(SF_WD_INFO(gobj->id) + 36) &= ~0x4000;
                }
                vest->master = SfWeaponPickupDefaultData;
                sfWdAdd(*sfWdCamera, vest);
            }
        }
    }
#undef SF_WD_INFO
#undef gobj
}
#endif


/* SF1 unit: main_a_retail part 173 of 278 */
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


/* SF1 unit: main_a_retail part 96 of 278 */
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


/* SF1 unit: main_a_retail part 39 of 278 */
/* WeaponDoFiredCallback: retail 0x80046550, 52 bytes; prototype 0x80047520 (SIPHON.MAP). */
void WeaponDoFiredCallback(int16_t first, int16_t second)
{
    extern void * SfWeaponFiredCallback;
    if (SfWeaponFiredCallback != 0)
        ((void (*)(int16_t, int16_t))(uintptr_t)SfWeaponFiredCallback)(first, second);
}


/* SF1 unit: demo_map_matches part 59 of 270 */
/* 0x80046584: WeaponSubRound (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Consumes one round from the firing object's current weapon: decrements the loaded count (or reserve for clipless weapons), runs the inlined fired callback, starts the reload when the clip empties and refreshes the weapon display for the player. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void WeaponSubRound(void *gobj_view)
{
    typedef struct SfWsInfo { uint8_t pad0[9]; uint8_t clipSize; uint8_t pad10[2]; uint32_t clipShift : 3; uint32_t bits3 : 13; int8_t fireSong; int8_t npcFireSnd; int16_t npcAlertSnd; uint8_t pad18[14]; } SfWsInfo;
    typedef struct SfWsState { uint16_t reserve; uint16_t loaded; } SfWsState;
    typedef struct SfWsNpc { uint8_t pad0[56]; int16_t burst; int16_t pad58; int32_t reloadAction; uint8_t pad64[13]; int8_t sndVariant; uint8_t pad78[7]; uint8_t reloadTimer; } SfWsNpc;
    typedef struct SfWsAnim { uint8_t pad0[60]; int32_t state; } SfWsAnim;
    typedef struct SfWsModel { uint8_t pad0[408]; SfWsAnim *anim; } SfWsModel;
    typedef struct SfWsCas { uint32_t flags; uint32_t w4; uint8_t active; } SfWsCas;
    typedef struct SfWsGobj { int16_t h0; int16_t id; int32_t w4; int32_t w8; SfWsModel *model; SfWsCas *cas; int32_t w20; int32_t w24; SfWsNpc *npc; } SfWsGobj;
    extern SfWsInfo gWeaponInfo[];
    extern SfWsState gWeaponState[];
    extern int32_t gCurrentWeapon;
    extern int32_t gPlayerOffset;
    extern uint8_t *sfWsInfos __asm__("gameObjectsInfo");
    extern void *SfWeaponFiredCallback;
    extern void SysPlaySong(int32_t type, int32_t song, void *source, int32_t variant);
    extern void SysPlayWpnSnd(int32_t type, int32_t song, void *source, int32_t variant);
    extern void NPCSoundGobj(int32_t type, int32_t id, void *position, int32_t value);
    extern int32_t WeaponReload(int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void WeaponPlayReloadSndCASAnimCB(int32_t id, int32_t action, int32_t arg);
    extern void InterfaceWeaponDisplayUpdate(void);
    SfWsGobj *gobj = (SfWsGobj *)gobj_view;
    int32_t weapon;
    uint8_t reload;
    int32_t snd;
    SfWsState *state;
    auto inline void sfWsFired(int32_t first, int32_t second);
    inline void sfWsFired(int32_t first, int32_t second)
    {
        if (SfWeaponFiredCallback != 0)
            ((void (*)(int16_t, int16_t))SfWeaponFiredCallback)(first, second);
    }


    if (gobj->id != gPlayerOffset) {
#define SF_WS_REC (sfWsInfos + gobj->id * 76)
        weapon = SF_WS_REC[36] != 0 ? SF_WS_REC[36]
            : ((*(uint32_t *)(SF_WS_REC + 36) & 0x3000) == 0x1000 ? 19
            : ((*(uint32_t *)(SF_WS_REC + 36) & 0x3000) == 0x2000 ? 20 : 0));
#undef SF_WS_REC
        snd = gWeaponInfo[weapon].npcFireSnd;
        if (snd == -2) {
            SysPlaySong(1, gWeaponInfo[weapon].fireSong, gobj, 0);
        } else if (snd >= 0) {
            SysPlayWpnSnd(1, snd, gobj, gobj->npc->sndVariant);
        }
        sfWsFired(gobj->id, weapon);
        if (gWeaponInfo[weapon].clipShift) {
            gobj->npc->burst--;
            if ((gWeaponInfo[weapon].clipShift) && gobj->npc->burst == 0) {
                gobj->npc->burst = gWeaponInfo[weapon].clipSize;
                reload = 1;
            } else {
                reload = 0;
            }
        } else {
            reload = 1;
        }
        if (gobj->cas != 0 && reload) {
            if ((uint32_t)(weapon - 6) >= 2 && weapon != 16) {
                gobj->npc->reloadAction = 62;
            } else {
                gobj->npc->reloadAction = 85;
            }
            gobj->npc->reloadTimer = 20;
            if (gobj->model->anim->state == 5) {
                CASRequestAction(gobj->id, 5);
            }
            CASRequestAction(gobj->id, gobj->npc->reloadAction);
        }
    } else {
        state = &gWeaponState[gCurrentWeapon];
        if (state->loaded != 0) {
            if (gCurrentWeapon != 14) {
                state->loaded--;
            }
            if (gWeaponInfo[gCurrentWeapon].fireSong >= 0) {
                SysPlaySong(1, gWeaponInfo[gCurrentWeapon].fireSong, gobj, 0);
                if ((uint32_t)(gCurrentWeapon - 19) >= 2) {
                    NPCSoundGobj(0, gPlayerOffset, 0, gWeaponInfo[gCurrentWeapon].npcAlertSnd);
                    sfWsFired(gPlayerOffset, gCurrentWeapon);
                }
            }
        }
        if (gobj->cas->active != 8) {
            if (!(gWeaponInfo[gCurrentWeapon].clipShift) || (state->loaded == 0 && state->reserve != 0)) {
                if ((uint32_t)(gCurrentWeapon - 6) >= 2 && gCurrentWeapon != 16) {
                    if ((uint8_t)WeaponReload(gCurrentWeapon)) {
                        if (gobj->model->anim->state == 5) {
                            CASRequestAction(gobj->id, 5);
                        }
                        CASRequestAction(gobj->id, 62);
                    }
                } else if (!(gobj->cas->flags & 0xC)) {
                    if (gobj->model->anim->state == 5) {
                        CASRequestAction(gobj->id, 5);
                    }
                    CASRequestAction(gobj->id, 85);
                } else if (gCurrentWeapon != 16) {
                    WeaponPlayReloadSndCASAnimCB(gobj->id, 85, 0);
                }
            }
        }
        InterfaceWeaponDisplayUpdate();
    }
}
#endif


/* SF1 unit: main_a_retail part 231 of 278 */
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


/* SF1 unit: main_a_retail part 20 of 278 */
/* WeaponGetDeathAction: retail 0x80046A3C, 24 bytes; prototype 0x80047950 (SIPHON.MAP). */
int32_t WeaponGetDeathAction(int32_t weapon)
{
    extern uint8_t gWeaponInfo[32];
    return *(int16_t *)&gWeaponInfo[weapon * 32 + 18];
}


/* SF1 unit: main_a_retail part 12 of 278 */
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


/* SF1 unit: claude_main_r14 part 2 of 3 */
/* 0x80046A74: WeaponTaser (prototype weapon.c WeaponTaser (SIPHON.MAP); placeholder name kept because the existing callers bind it by this name). The taser: on fire picks the target (sniper hit with its bone bits, retail only while no victim is held and with the 0x7FFF/health tests, or the aim target with the retail range field), starts ParticleTaser, damages struck windows (weapon 14 near damage); while the arc holds (state 2, victim NPC flag 0x200) it shocks the victim (action 0x51, fire/sound/burn when the tick counter passes 30.0, ParticleTaserRandomizeColor at 45.0: retail compares the counter as a double), drives the first-person/hang camera modes with a distance-scaled offset (MAX2(MIN(dist * 3 / 4, 128), 16)) and electrocutes; on release or loss (retail stop flag) it restores the camera, retracts, finishes the victim (0x7FFF damage once the counter reaches 30.0) and stops the song. Prototype constructs taken as-is: GOBJ_TYPE (gameobj.h), MIN and MAX2 (gamecam.c), the bone loop. The camera flags are read as gCameraArray[0].flags through a struct view (as the SF2 twin). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/weapon.c, used with the author's permission) as orientation; SF2/SF3 WeaponTaser twins consulted. PS1-only: host builds keep their existing definition. */
#ifdef SF_PS1_MATCHING
void WeaponTaser(void *gobjArg, uint8_t fire)
{
    typedef struct SfWtVec { int32_t vx, vy, vz, pad; } SfWtVec;
    typedef struct SfWtCas { uint32_t flags; uint32_t flags2; uint8_t state; } SfWtCas;
    typedef struct SfWtTarget { int16_t targetId; int16_t pad02; uint32_t flags; uint8_t pad08[80]; int16_t unk58; int16_t unk5A; uint8_t pad5C[2]; int16_t windowId; uint8_t pad60[4]; SfWtVec bonePoint; SfWtVec bodyPoint; } SfWtTarget;
    typedef struct SfWtHealth { uint8_t pad00[8]; int16_t health; } SfWtHealth;
    typedef struct SfWtNpc { uint8_t pad00[32]; uint32_t flags; } SfWtNpc;
    typedef struct SfWtGobj { uint8_t flags0; uint8_t pad01; int16_t id; uint8_t pad04[8]; SfWtVec *move; SfWtCas *cas; SfWtTarget *target; SfWtHealth *healthInfo; SfWtNpc *npc; uint8_t pad20[2]; uint8_t npcState; } SfWtGobj;
    typedef struct SfWtInfo { int32_t modelIndex; uint8_t pad04[32]; uint32_t word24; uint8_t pad28[12]; SfWtGobj *runtime; uint8_t pad38[20]; } SfWtInfo;
    typedef struct SfWtModelInfo { int16_t type; uint8_t pad02[18]; } SfWtModelInfo;
    typedef struct SfWtWeapon { uint8_t pad00[20]; uint32_t lo : 6; uint32_t damageNear : 10; uint32_t hi : 16; uint8_t pad18[8]; } SfWtWeapon;
    typedef struct SfWtCamera { uint8_t pad00[0xD1C]; SfWtVec offset; uint8_t pad0D2C[4]; SfWtVec up; uint8_t flag; } SfWtCamera;
    extern SfWtInfo *sfWtInfo_ __asm__("gameObjectsInfo");
    extern SfWtModelInfo *sfWtModelInfo_ __asm__("gameObjectsModelInfo");
    extern SfWtWeapon sfWtWeapons_[] __asm__("gWeaponInfo");
    extern int32_t sfWtPlayerOffset_ __asm__("gPlayerOffset");
    extern int16_t sfWtTaserState_ __asm__("particleTaserState");
    extern int32_t sfWtSniperMode_ __asm__("gSniperMode");
    extern uint32_t sfWtBonesHit_ __asm__("gSniperBonesHit");
    extern uint32_t sfWtWindowCount_ __asm__("SfWord_80115EA4");
    extern SfWtGobj *sfWtWindows_[] __asm__("sWindowArray");
    extern SfWtCamera *sfWtCamera_ __asm__("gCamera");
    extern SfWtGobj *sfWtPlayer_ __asm__("gObjPlayer");
    extern struct SfWtCamSlotRow { uint8_t pad00[6]; uint16_t flags; uint8_t pad08[152]; } sfWtCams_[] __asm__("gCameraArray");
    extern uint8_t sfWtCamSlot_[] __asm__("SfTaserCameraSlot");
    extern void (*sfWtHitCallback_)(int32_t id) __asm__("SfWeaponTaserHitNpcCallback");
    extern int16_t sfWtSong_ __asm__("SfHalf_80115FC4");
    extern int32_t sfWtTicks_ __asm__("SfWord_80115FC8");
    extern int16_t sfWtGobjID_ __asm__("gTaserGobjID");
    extern uint8_t sfWtReady_ __asm__("SfByte_80116A74");
    extern SfWtVec *sfWtSniperGetTarget_(int32_t *outId) __asm__("SniperGetTarget");
    extern void sfWtDirOff_(int32_t a, int32_t b) __asm__("JoystickDirInputDeactivate");
    extern void sfWtSetTarget_(SfWtGobj *target, int32_t bone) __asm__("ParticleTaserSetTarget");
    extern void sfWtParticle_(SfWtVec *aim) __asm__("ParticleTaser");
    extern void sfWtRetract_(void) __asm__("ParticleTaserRetract");
    extern void sfWtDamagedByPC_(int32_t id) __asm__("NPCDamagedByPC");
    extern void sfWtFlak_(int32_t id) __asm__("DamageShowFlakJacketMsg");
    extern void sfWtDamage_(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type) __asm__("DamageGOBJ");
    extern int32_t sfWtPlaySong_(int32_t a, int32_t song, void *gobj, int32_t d) __asm__("SysPlaySong");
    extern void sfWtStopSong_(int32_t a, int32_t song) __asm__("SysStopSong");
    extern void sfWtCAS_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfWtSound_(int32_t a, int32_t id, void *c, int32_t d) __asm__("NPCSoundGobj");
    extern void sfWtDistXZ_(SfWtVec *a, SfWtVec *b, int32_t *out) __asm__("EGSGeometryINT_GetXZDistancePoint2Point");
    extern void sfWtDist_(SfWtVec *a, SfWtVec *b, int32_t *out) __asm__("EGSGeometryINT_GetDistancePointToPoint");
    extern void sfWtNormal_(SfWtVec *in, SfWtVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfWtRotate_(SfWtVec *in, SfWtVec *angle, SfWtVec *out) __asm__("EGSGeometry_VectorRotateYXZ");
    extern int32_t sfWtFIXMul_(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    extern uint8_t sfWtCheckMode_(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfWtCamFirstPerson_(int32_t on, SfWtGobj *primary, SfWtVec *pos, void *slot, int32_t arg4) __asm__("GameCameraSetModeFirstPerson");
    extern void sfWtCamHang_(int32_t on, SfWtGobj *a, SfWtGobj *b, int32_t c) __asm__("GameCameraSetModeHang");
    extern void sfWtCamMoveInfo_(SfWtCamera *cam, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessMoveInfo");
    extern void sfWtGetBehind_(void) __asm__("GameCameraRequestGetBehind");
    extern int sfWtRand_(void) __asm__("rand");
    extern void sfWtFireShow_(int32_t id) __asm__("NPCPutFireOnNPCShow");
    extern void sfWtBurn_(int32_t id) __asm__("NPCPlayNextQuipXA");
    extern void sfWtTaserEnd_(void) __asm__("ParticleTaserRandomizeColor");
    extern void sfWtElectrocute_(SfWtGobj *gobj) __asm__("AnimateGobjElectrocute");
/* prototype gameobj.h GOBJ_TYPE and gamecam.c MIN / MAX2, as-is */
#define SF_WT_TYPE(id) ((id) != 0x29A ? sfWtModelInfo_[sfWtInfo_[id].modelIndex].type : 0x29A)
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define gobj ((SfWtGobj *)gobjArg)
    SfWtGobj *target;
    SfWtGobj *hit;
    SfWtVec *aim;
    int32_t hitId;
    int32_t bone;
    uint32_t bits;
    int32_t b;
    uint32_t i;
    int32_t id;
    int32_t stop = 0;
    if (fire) {
        if (sfWtTaserState_ == 0 && sfWtReady_ != 0) {
            sfWtTicks_ = -1;
            sfWtReady_ = 0;
            target = NULL;
            if (sfWtSniperMode_ != 0 && sfWtGobjID_ == -1) {
                aim = sfWtSniperGetTarget_(&hitId);
                sfWtDirOff_(-1, 0);
                if (hitId >= 0) {
                    target = sfWtInfo_[hitId].runtime;
                }
                if (target != NULL &&
                    ((target->id != sfWtPlayerOffset_ && !(sfWtInfo_[target->id].word24 & 0x4000)) ||
                     (sfWtBonesHit_ & 1) || !(sfWtBonesHit_ & 0x6000)) &&
                    !(target->cas->flags & 0x400) &&
                    (target->npc == NULL || !(target->npc->flags & 2)) && SF_WT_TYPE(hitId) != 2 &&
                    target->healthInfo->health != 0x7FFF && target->healthInfo->health > 0) {
                    bone = -1;
                    sfWtGobjID_ = hitId;
                    bits = sfWtBonesHit_;
                    for (b = 0; b < 15; b++) {
                        if (bits & 1) {
                            bone = b;
                            break;
                        }
                        bits >>= 1;
                    }
                    sfWtSetTarget_(target, bone);
                    sfWtParticle_(aim);
                    sfWtDamagedByPC_(sfWtGobjID_);
                    sfWtPlayer_->target->targetId = hitId;
                    if (sfWtHitCallback_ != NULL) {
                        sfWtHitCallback_(target->id);
                    }
                } else {
                    sfWtGobjID_ = -1;
                    sfWtParticle_(aim);
                    if (hitId >= 0 &&
                        (sfWtInfo_[hitId].runtime->id == sfWtPlayerOffset_ ||
                         (sfWtInfo_[sfWtInfo_[hitId].runtime->id].word24 & 0x4000))) {
                        sfWtFlak_(hitId);
                    }
                }
                if (sfWtWindowCount_ != 0) {
                    for (i = 0; i < sfWtWindowCount_; i++) {
                        id = sfWtWindows_[i]->id;
                        if (SF_WT_TYPE(id) != 0x6D) {
                            sfWtDamage_(sfWtPlayerOffset_, sfWtPlayerOffset_, id, sfWtWeapons_[14].damageNear, 0xF);
                        }
                    }
                }
            } else {
                if (gobj->target->targetId >= 0 && gobj->target->unk58 > 0 && sfWtGobjID_ == -1) {
                    hit = sfWtInfo_[gobj->target->targetId].runtime;
                    if ((uint32_t)(hit->npcState - 1) < 2 && hit->healthInfo->health > 0 && !(hit->cas->flags & 0x400) &&
                        (hit->npc == NULL || !(hit->npc->flags & 2)) && hit->target->targetId >= 0 &&
                        SF_WT_TYPE(hit->target->targetId) != 2) {
                        if (hit->id != sfWtPlayerOffset_ && !(sfWtInfo_[hit->id].word24 & 0x4000)) {
                            target = hit;
                            if (sfWtHitCallback_ != NULL) {
                                sfWtHitCallback_(hit->id);
                            }
                        } else {
                            sfWtFlak_(hit->id);
                        }
                    }
                }
                if (target != NULL) {
                    sfWtSetTarget_(target, -1);
                    sfWtGobjID_ = target->id;
                    sfWtParticle_(&gobj->target->bonePoint);
                } else if (gobj->target->flags & 2) {
                    sfWtParticle_(&gobj->target->bonePoint);
                } else {
                    sfWtParticle_(&gobj->target->bodyPoint);
                }
                id = gobj->target->windowId;
                if (id >= 0 && SF_WT_TYPE(id) != 0x6D) {
                    sfWtDamage_(sfWtPlayerOffset_, sfWtPlayerOffset_, id, sfWtWeapons_[14].damageNear, 0xF);
                }
            }
            sfWtPlaySong_(1, 0x11, gobj, 0);
        } else if (sfWtTaserState_ == 2) {
            if (sfWtGobjID_ != -1 && sfWtInfo_[sfWtGobjID_].runtime->npc != NULL &&
                (sfWtInfo_[sfWtGobjID_].runtime->npc->flags & 0x200)) {
                if (sfWtTicks_ == -1) {
                    if (sfWtInfo_[sfWtGobjID_].runtime->healthInfo->health > 0) {
                        sfWtCAS_(sfWtGobjID_, 0x51);
                        sfWtSound_(1, sfWtGobjID_, NULL, 0xC80);
                        sfWtTicks_ = 0;
                    }
                } else {
                    if (sfWtSniperMode_ == 0) {
                        SfWtVec from;
                        SfWtVec to;
                        SfWtVec dir;
                        SfWtVec out;
                        SfWtVec cam;
                        SfWtVec rot = { 0, 0x11C, 0, 0 };
                        int32_t dist;
                        SfWtGobj *vic;
                        uint8_t close;

                        vic = sfWtInfo_[sfWtGobjID_].runtime;
                        close = 0;
                        if (vic->cas->state == 2 || (vic->cas->flags & 0x100000)) {
                            close = 1;
                        }
                        from = *gobj->move;
                        to = *vic->move;
                        sfWtDistXZ_(&from, &to, &dist);
                        dir.vx = from.vx - to.vx;
                        dir.vy = from.vy - to.vy;
                        dir.vz = from.vz - to.vz;
                        sfWtNormal_(&dir, &dir);
                        sfWtRotate_(&dir, &rot, &out);
                        cam.vx = sfWtFIXMul_(out.vx, MAX2(MIN(dist * 3 / 4, 128), 16));
                        cam.vy = sfWtFIXMul_(out.vy, MAX2(MIN(dist * 3 / 4, 128), 16));
                        cam.vz = sfWtFIXMul_(out.vz, MAX2(MIN(dist * 3 / 4, 128), 16));
                        sfWtDist_(&from, &to, &dist);
                        cam.vx += from.vx;
                        cam.vy += from.vy;
                        cam.vz += from.vz;
                        cam.vy += 0xA0;
                        if (!sfWtCheckMode_(10) && !sfWtCheckMode_(5)) {
                            if ((dist < 0x141 && (sfWtRand_() & 1)) || (dist < 0x1E1 && close)) {
                                sfWtCamFirstPerson_(1, gobj, &cam, sfWtCamSlot_, 1);
                            } else {
                                sfWtCamHang_(1, vic, gobj, 1);
                                if (dist < 0x141 || close) {
                                    sfWtCamera_->offset.vx = 0x9C;
                                    sfWtCamera_->flag = 1;
                                    sfWtCamMoveInfo_(sfWtCamera_, 1, 5, 1);
                                }
                            }
                            sfWtCams_[0].flags |= 0x40;
                        }
                    } else {
                        sfWtDirOff_(-1, 0);
                    }
                    if (sfWtTicks_++ == 30.0) {
                        sfWtFireShow_(sfWtGobjID_);
                        sfWtSound_(1, sfWtGobjID_, NULL, 0x3E80);
                        sfWtBurn_(sfWtGobjID_);
                    } else if (sfWtTicks_ == 45.0) {
                        sfWtTaserEnd_();
                    }
                    if (sfWtSong_ == -1) {
                        sfWtSong_ = sfWtPlaySong_(1, 0x19, sfWtInfo_[sfWtGobjID_].runtime, 0);
                    }
                    sfWtElectrocute_(sfWtInfo_[sfWtGobjID_].runtime);
                    if (gobj->target->unk5A == sfWtGobjID_ && !(gobj->target->flags & 2)) {
                        stop = 1;
                    }
                }
            } else {
                stop = 1;
            }
        }
        if (sfWtReady_ != 0) {
            sfWtDirOff_(-1, 0);
        }
    } else {
        sfWtReady_ = 1;
        stop = 1;
    }
    if (stop) {
        if (sfWtTaserState_ != 0) {
            if (sfWtSniperMode_ == 0) {
                uint8_t behind = 0;

                if (sfWtCheckMode_(10) || sfWtCheckMode_(5)) {
                    behind = 1;
                }
                sfWtCamFirstPerson_(0, gobj, NULL, sfWtCamSlot_, 1);
                sfWtCamHang_(0, gobj, NULL, 1);
                if (behind) {
                    sfWtGetBehind_();
                }
                sfWtCams_[0].flags &= ~0x40;
            }
            sfWtRetract_();
            if (sfWtGobjID_ != -1) {
                if (sfWtInfo_[sfWtGobjID_].runtime->healthInfo->health > 0) {
                    if (sfWtTicks_ >= 30.0) {
                        sfWtDamage_(gobj->id, gobj->id, sfWtGobjID_, 0x7FFF, 0x52);
                    } else {
                        sfWtCAS_(sfWtGobjID_, 0x53);
                    }
                }
                sfWtGobjID_ = -1;
            }
            sfWtDirOff_(0, 0);
            sfWtTicks_ = -1;
        }
        if (sfWtSong_ != -1) {
            sfWtStopSong_(1, sfWtSong_);
            sfWtSong_ = -1;
        }
    }
#undef gobj
#undef MAX2
#undef MIN
#undef SF_WT_TYPE
}
#endif


/* SF1 unit: main_a_retail part 219 of 278 */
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


/* SF1 unit: main_a_retail part 224 of 278 */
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


/* SF1 unit: counterpart_matches part 83 of 127 */
#undef SF_IFO_FADE
#undef SF_IFO_POLYS

/* 0x80047D34: WeaponMakeRoundsString (prototype and demo MAP name). Builds the reserve/loaded rounds text for a weapon (blank for infinite reserve, single count for weapons without a clip) and replaces the previous text id; 0xFFFF passes through. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint16_t WeaponMakeRoundsString(uint16_t textId, int32_t weapon)
{
    typedef struct SfRoundsWeapon {
        uint8_t pad_0[9];
        uint8_t clip;
        uint8_t pad_a[2];
        uint32_t flags;
        uint8_t pad_10[16];
    } SfRoundsWeapon;
#ifdef SF_PS1_MATCHING
    extern SfRoundsWeapon sfRoundsWeapons[] __asm__("gWeaponInfo");
#define SF_ROUNDS_WEAPONS sfRoundsWeapons
#else
    extern uint8_t gWeaponInfo[];
#define SF_ROUNDS_WEAPONS ((SfRoundsWeapon *)gWeaponInfo)
#endif
    extern uint16_t gWeaponState[][2];
    extern char SfRoundsInfiniteText[];
    extern int32_t TextReplaceString(uint16_t id, char *text);
    int32_t reserve = gWeaponState[weapon][0];
    int32_t loaded = gWeaponState[weapon][1];
    char buf[7];
    char *p;

    if (textId == 0xFFFF) {
        return 0xFFFF;
    }
    if ((weapon != 24 && SF_ROUNDS_WEAPONS[weapon].clip * ((SF_ROUNDS_WEAPONS[weapon].flags & 7) + 1) == 0) || weapon == 14) {
        return TextReplaceString(textId, SfRoundsInfiniteText);
    }
    if (loaded >= 100) {
        loaded = 99;
    }
    buf[0] = loaded / 10 + '0';
    buf[1] = loaded % 10 + '0';
    if (reserve > 0) {
        buf[2] = '/';
        if (reserve >= 100) {
            p = &buf[4];
            buf[3] = reserve / 100 + '0';
            reserve %= 100;
        } else {
            p = &buf[3];
        }
        p[2] = '\0';
        p[0] = reserve / 10 + '0';
        p[1] = reserve % 10 + '0';
    } else {
        buf[2] = '\0';
    }
    return TextReplaceString(textId, buf);
}

/* SF1 unit: main_a_retail part 75 of 278 */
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


/* SF1 unit: main_a_retail part 61 of 278 */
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


/* SF1 unit: main_a_retail part 90 of 278 */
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


/* SF1 unit: main_a_retail part 88 of 278 */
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


