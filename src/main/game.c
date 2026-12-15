/* SF1 unit: upstream_named_reuse part 9 of 30 */
sint32 GameSysIsTime(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x80016AE0u, "SCUS_942.40");
    return (*SF_DRAFT_PTR(uint32, SF_UPSTREAM_EXE_TICK_ADDR)) - a1 >= a2;
}


/* SF1 unit: main_a_retail part 191 of 278 */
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


/* SF1 unit: game_shape_ports part 1 of 14 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte/halfword writes */
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

/* Game routines whose retail bodies share an exact relocation-masked instruction
   shape with already matched routines of the same engine (see tools/sweep_clone.py). */

/* 0x80016B14: same instruction shape as Syphon Filter 2 (SCUS-94451) FuzzyXZDistancePoint2Point at 0x800113B4. Retail name unknown. */
int GameFuzzyXZDistancePoint2Point(int *left, int *right)
{
    int x = left[0] - right[0];
    int z;
    int sum;
    int diff;
    int half;
    int quarter;
    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    return sum;
}


/* SF1 unit: demo_map_matches part 127 of 270 */
/* 0x80016B98: GameReactivateTerrain (authored name; counterpart is an unnamed static in the prototype (UnfilteredSyphon game.c func_80016690)). Re-activates the level terrain on the scratchpad stack (TerrainUpdateActivation), services stream requests and posts level message 17. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameReactivateTerrain(void)
{
    SF_SPAD_STACK_ENTER();
    TerrainUpdateActivation(0);
    SF_SPAD_STACK_LEAVE();
    CheckStreamRequests(0);
    SysPostMessage(17, 0, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#endif

/* 0x80016BFC: GameSysEOL (prototype SIPHON.MAP name at the aligned position (prototype 0x800166EC); retail extends the body). End of level: stops controller vibration and resets text. Below level 19 it refills a dead player's health and armor, advances to the next level, and saves the screen. Otherwise it letterboxes the display, forces the interface off, stops the display and halts with code 5. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameSysEOL(void)
{
    typedef struct SfEolHealth {
        uint8_t opaque00[6];
        int16_t armor;
        int16_t health;
    } SfEolHealth;
    typedef struct SfEolPlayer {
        uint8_t opaque00[24];
        SfEolHealth *health;
    } SfEolPlayer;
    extern int16_t sfEolLevel[] __asm__("gSysInfo");
    extern SfEolPlayer *sfEolPlayer __asm__("gObjPlayer");
    extern int32_t SfWord_801169CC;
    extern int32_t SfWord_80116A0C;
    extern void SysChangeLevel(int32_t level);
    extern void sub_80092590(void);
    extern void InterfaceForceOff(void);
    extern void EGSDisplayStopLevel(void);

    EGSDeviceControllerVibrate(2, 0, 0);
    TextInitialize(0);
    if (sfEolLevel[0] < 19) {
        if (sfEolPlayer->health->health <= 0) {
            sfEolPlayer->health->health = SfWord_801169CC;
            sfEolPlayer->health->armor = SfWord_80116A0C;
        }
        sfEolLevel[0]++;
        SysChangeLevel(sfEolLevel[0]);
        sub_80092590();
        SysSaveScreen();
        return;
    }
    GameSysSetLetterBoxMode(3);
    InterfaceForceOff();
    EGSDisplayStopLevel();
    SysHalt(5);
}
#endif

/* 0x80016CE4: sub_80016CE4 (authored name; counterpart is an unnamed empty static in the prototype (UnfilteredSyphon game.c func_80016840)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80016CE4(void)
{
}
#endif

/* 0x80016CEC: GameSysGetYRotationFromZ (prototype SIPHON.MAP name at the aligned position (prototype 0x80016848)). Stores the Y rotation of a direction vector (ratan2 of its x and z) and returns 0. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t GameSysGetYRotationFromZ(int32_t *dir, int32_t *rotY)
{
    *rotY = ratan2(dir[0], dir[2]);
    return 0;
}
#endif

/* 0x80016D2C: GameSysRestartLevel (prototype SIPHON.MAP name at the aligned position (prototype 0x80016888)). Empty routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GameSysRestartLevel(void)
{
}
#endif


/* SF1 unit: main_a_retail part 194 of 278 */
/* GameSysRequestMove: retail 0x80016D34, 108 bytes; prototype 0x80016890 (SIPHON.MAP). */
void GameSysRequestMove(uint32_t gobj)
{
    extern int16_t gMoveRequestCount;
    extern uint32_t SfMoveRequests[];
    extern const char SfGameSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    if (gMoveRequestCount >= 30)
        EGSDebugAssert(1, 0, SfGameSourceFile, 415);
    SfMoveRequests[gMoveRequestCount++] = gobj;
}


/* SF1 unit: demo_map_matches part 80 of 270 */
/* 0x80016DA0: GameObjectApplyStartOffset (authored name; counterpart unnamed in both MAPs). Moves a frame to an object's start position plus its extra offset: returns at once when the extra record is missing or its offset is zero, otherwise copies the position, negates y, adds the offset and applies it with EGSFrameSetPosition. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void GameObjectApplyStartOffset(void *arg)
{
    typedef struct Vec {
        int32_t x;
        int32_t y;
        int32_t z;
    } Vec;
    typedef struct Frame {
        uint8_t pad00[20];
        Vec position;
    } Frame;
    typedef struct Holder {
        uint8_t pad00[12];
        Frame *frame;
    } Holder;
    typedef struct Offset {
        uint8_t pad00[388];
        Vec offset;
    } Offset;
    typedef struct Owner {
        uint8_t pad00[8];
        Holder *holder;
        Offset *extra;
    } Owner;
    Owner *owner = (Owner *)arg;
    Offset *extra = owner->extra;
    Frame *frame;
    Vec *off;
    Vec pos;

    if (!extra) return;
    off = &extra->offset;
    if (!off->x && !off->y && !off->z) return;    frame = owner->holder->frame;
    pos.x = frame->position.x;
    pos.y = frame->position.y;
    pos.z = frame->position.z;
    pos.y = -pos.y;
    pos.x += off->x;
    pos.y += off->y;
    pos.z += off->z;
    EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)&pos);
}
#endif


/* SF1 unit: main_a_retail part 65 of 278 */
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


/* SF1 unit: main_a_retail part 176 of 278 */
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


/* SF1 unit: main_a_retail part 211 of 278 */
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


