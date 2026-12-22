/* SF1 unit: upstream_named_reuse part 6 of 30 */
void SaveObjectivesNTimersClear(void)
{
    FUNCTION_MARKER(0x800922B8u, "SCUS_942.40");
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 0u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 4u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 8u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 12u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 16u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 20u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 24u), 0x7FFFFFFFu);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 28u), 0u);
}


/* SF1 unit: demo_map_matches part 215 of 270 */
/* Retail 0x80092590, 252 bytes. SavePlayerPreserve (prototype SIPHON.MAP
 * at 0x80090418, save.c). Retail clamps health to ten, saves health, armor,
 * weapon availability and all 26 four-byte inventory slots, and records the
 * current tick. On a level change it updates the saved level and invokes the
 * no-argument SOL snapshot helper. That helper reads the saved level itself;
 * the live argument-register value in its caller is incidental to the store.
 * Access views and local names are authored; no Data matching credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SavePlayerPreserve(void)
{
    typedef struct SfPreserveSlot { uint8_t bytes[4]; } SfPreserveSlot;
    typedef struct SfPreserveHealth { uint8_t pad00[6]; uint16_t armor; int16_t health; } SfPreserveHealth;
    typedef struct SfPreserveObject { uint8_t pad00[24]; SfPreserveHealth *health; } SfPreserveObject;
    typedef struct SfPreserveState { int32_t weapon; uint32_t available; SfPreserveSlot slots[26]; uint8_t pad70[32]; uint32_t tick; uint8_t pad94[32]; uint16_t health, armor; } SfPreserveState;
    extern SfPreserveObject *sfPreservePlayer __asm__("gObjPlayer");
    extern SfPreserveState sfPreserveState __asm__("SfSaveGameState");
    extern SfPreserveSlot sfPreserveSlots[] __asm__("gWeaponState");
    extern uint8_t sfPreserveLevel[] __asm__("mLevelData");
    extern int16_t sfPreserveCurrentLevel __asm__("gSysInfo");
    extern uint32_t sfPreserveTick __asm__("gExeTick");
    extern void sfPreserveInitLevel(void) __asm__("SaveCopyGameStateToSOL");
    extern int32_t sfPreserveWeapon __asm__("gCurrentWeapon");
    extern uint32_t sfPreserveAvailable __asm__("gWeaponsAvailable");
    int32_t i;

    if (sfPreservePlayer->health->health < 10)
        sfPreservePlayer->health->health = 10;
    sfPreserveState.health = sfPreservePlayer->health->health;
    sfPreserveState.armor = sfPreservePlayer->health->armor;
    sfPreserveState.weapon = sfPreserveWeapon;
    sfPreserveState.available = sfPreserveAvailable;
    for (i = 0; i < 26; i++)
        sfPreserveState.slots[i] = sfPreserveSlots[i];
    sfPreserveState.tick = sfPreserveTick;
    if (sfPreserveLevel[0] != sfPreserveCurrentLevel) {
        sfPreserveLevel[0] = sfPreserveCurrentLevel;
        sfPreserveInitLevel();
    }
    return 1;
}
#endif

/* Retail 0x8009268C, 380 bytes. SavePlayerRestore (prototype SIPHON.MAP
 * at 0x8009058C, save.c). Restores saved health, armor, availability and all
 * 26 inventory slots, then reselects the weapon and rebuilds player CAS state.
 * Retail additionally restores the saved-weapon view through sub_800923F8.
 * The linked object's weapon byte and kind bitfield retain the original
 * fallback selection. Record fields are authored minimum access views.
 * This true function start follows SavePlayerPreserve's return and delay
 * slot, splitting the former combined 632-byte inventory span.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SavePlayerRestore(void)
{
    typedef struct SfRestoreSlot { uint8_t bytes[4]; } SfRestoreSlot;
    typedef struct SfRestoreHealth { uint8_t pad00[6]; uint16_t armor, health; } SfRestoreHealth;
    typedef struct SfRestoreObject { int16_t flags, id; uint8_t pad04[20]; SfRestoreHealth *health; } SfRestoreObject;
    typedef struct SfRestoreState { int32_t weapon; uint32_t available; SfRestoreSlot slots[26]; uint8_t pad70[68]; uint16_t health, armor; } SfRestoreState;
    typedef union SfRestoreWeaponBits { uint8_t weapon; struct { uint32_t weapon : 8, unknown : 4, kind : 2, rest : 18; } bits; } SfRestoreWeaponBits;
    typedef struct SfRestoreInfo { uint8_t pad00[36]; SfRestoreWeaponBits weapon; uint8_t pad28[36]; } SfRestoreInfo;
    typedef struct SfRestoreWeapon { uint8_t pad00[12]; uint32_t type : 3, cas : 3, rest : 26; uint8_t pad10[16]; } SfRestoreWeapon;
    extern SfRestoreObject *sfRestorePlayer __asm__("gObjPlayer");
    extern SfRestoreState sfRestoreState __asm__("SfSaveGameState");
    extern SfRestoreSlot sfRestoreSlots[] __asm__("gWeaponState");
    extern SfRestoreInfo *sfRestoreInfo __asm__("gameObjectsInfo");
    extern SfRestoreWeapon sfRestoreWeapons[] __asm__("gWeaponInfo");
    extern uint32_t sfRestoreAvailable __asm__("gWeaponsAvailable");
    extern int32_t sfRestoreWeapon __asm__("gCurrentWeapon");
    extern int32_t sfRestorePlayerOffset __asm__("gPlayerOffset");
    extern void sfRestoreSelect(SfRestoreObject *, int32_t, int32_t) __asm__("WeaponSelect");
    extern void sfRestoreReplace(SfRestoreObject *) __asm__("WeaponReplace");
    extern void sfRestoreCas(SfRestoreObject *, int32_t) __asm__("PlayerCASInit");
    extern void sub_800923F8(int32_t weapon);
    extern void InterfaceRefreshWeaponIcon(void);
    int32_t i;

    sfRestorePlayer->health->health = sfRestoreState.health;
    sfRestorePlayer->health->armor = sfRestoreState.armor;
    sfRestoreAvailable = sfRestoreState.available;
    for (i = 0; i < 26; i++)
        sfRestoreSlots[i] = sfRestoreState.slots[i];
    sfRestoreSelect(sfRestorePlayer, sfRestoreState.weapon, 1);
    sfRestoreReplace(sfRestorePlayer);
    sfRestoreCas(sfRestorePlayer,
        sfRestoreWeapons[sfRestorePlayer->id != sfRestorePlayerOffset
            ? (sfRestoreInfo[sfRestorePlayer->id].weapon.weapon
                ?: (sfRestoreInfo[sfRestorePlayer->id].weapon.bits.kind == 1 ? 19
                    : sfRestoreInfo[sfRestorePlayer->id].weapon.bits.kind == 2 ? 20 : 0))
            : sfRestoreWeapon].cas);
    sub_800923F8(sfRestoreState.weapon);
    InterfaceRefreshWeaponIcon();
    return 1;
}
#endif

/* Retail 0x80092308, 224 bytes. SaveObjectivesNTimersReinit restores six objective words, restores or aborts the saved countdown, and writes the optional internal timer.
 * Prototype SIPHON.MAP identifies SaveObjectivesNTimersReinit at 0x800902A4.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SaveObjectivesNTimersReinit(void *argument, int32_t *timer)
{
    typedef struct SfReinitObjectives { uint8_t pad00[16]; uint32_t bits[6]; } SfReinitObjectives;
    typedef struct SfReinitSaved { uint8_t pad00[112]; uint32_t bits[6]; int32_t countdown, timer; } SfReinitSaved;
    extern SfReinitObjectives *sfReinitObjectives __asm__("SfNpcObjectiveState");
    extern SfReinitSaved sfReinitSaved __asm__("SfSaveGameState");
    extern void InterfaceCountdownAbort(void);
    extern void InterfaceCountdownReset(int32_t ticks);

    sfReinitObjectives = argument;
    if (argument != 0) {
        ((SfReinitObjectives *)argument)->bits[0] = sfReinitSaved.bits[0];
        ((SfReinitObjectives *)argument)->bits[1] = sfReinitSaved.bits[1];
        ((SfReinitObjectives *)argument)->bits[2] = sfReinitSaved.bits[2];
        ((SfReinitObjectives *)argument)->bits[3] = sfReinitSaved.bits[3];
        ((SfReinitObjectives *)argument)->bits[4] = sfReinitSaved.bits[4];
        ((SfReinitObjectives *)argument)->bits[5] = sfReinitSaved.bits[5];
    }
    if (sfReinitSaved.countdown == 0)
        InterfaceCountdownAbort();
    else if (sfReinitSaved.countdown != 0x7fffffff)
        InterfaceCountdownReset(sfReinitSaved.countdown);
    if (timer != 0)
        *timer = sfReinitSaved.timer;
}
#endif

/* Retail 0x800923E8, 16 bytes. SaveInternalTimer writes the saved internal timer word.
 * Prototype SIPHON.MAP identifies SaveInternalTimer at 0x80090384.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SaveInternalTimer(uint32_t timer)
{
    typedef struct SfSavedTimer { uint8_t pad00[140]; uint32_t timer; } SfSavedTimer;
    extern SfSavedTimer sfSavedTimer __asm__("SfSaveGameState");
    sfSavedTimer.timer = timer;
}
#endif

/* Retail 0x800923F8, 48 bytes. An unnamed retail helper applies PlayerChangeWpnCAS action 37 for weapon 21. Original helper name is unknown.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_800923F8(int32_t weapon)
{
    extern int16_t sfSolOffset __asm__("gPlayerOffset");
    extern void sfSolChange(int16_t id, int32_t action) __asm__("PlayerChangeWpnCAS");
    if (weapon == 21)
        sfSolChange(sfSolOffset, 37);
}
#endif

/* Retail 0x80092428, 168 bytes. SaveReturnToSOL restores saved health, armor, weapon, availability and all 26 inventory slots from mSOLState, preserving the retail weapon-21 adjustment.
 * Prototype SIPHON.MAP identifies SaveReturnToSOL at 0x80090394.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SaveReturnToSOL(void)
{
    typedef struct SfReturnSlot { uint8_t bytes[4]; } SfReturnSlot;
    typedef struct SfReturnSaved { int32_t weapon; uint32_t available; SfReturnSlot slots[26]; uint8_t pad70[68]; uint16_t health, armor; } SfReturnSaved;
    typedef struct SfReturnState { int32_t weapon; uint32_t available; SfReturnSlot slots[26]; uint16_t health, armor; } SfReturnState;
    extern SfReturnSaved sfReturnSaved __asm__("SfSaveGameState");
    extern SfReturnState mSOLState;
    extern void sub_800923F8(int32_t weapon);
    int32_t i;

    sfReturnSaved.health = mSOLState.health;
    sfReturnSaved.armor = mSOLState.armor;
    sfReturnSaved.weapon = mSOLState.weapon;
    sub_800923F8(mSOLState.weapon);
    sfReturnSaved.available = mSOLState.available;
    for (i = 0; i < 26; i++)
        sfReturnSaved.slots[i] = mSOLState.slots[i];
}
#endif

/* Retail 0x800924D0, 192 bytes. An unnamed retail helper updates the highest unlocked level and copies saved health, armor, weapon, availability and all 26 slots into mSOLState. The narrow level values use the signed comparison observed in retail. Original helper name is unknown.
 * Counterpart source is save.c. Local record fields are authored access
 * views with unknown complete allocation extents and no independent Data credit.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SaveCopyGameStateToSOL(void)
{
    typedef struct SfSolSlot { uint8_t bytes[4]; } SfSolSlot;
    typedef struct SfSolBits { uint32_t level : 8, weapon : 8, radar : 1, flight : 1, highest : 5, rest : 9; } SfSolBits;
    typedef struct SfSolSaved { int32_t weapon; uint32_t available; SfSolSlot slots[26]; uint8_t pad70[68]; uint16_t health, armor; } SfSolSaved;
    typedef struct SfSolState { int32_t weapon; uint32_t available; SfSolSlot slots[26]; uint16_t health, armor; } SfSolState;
    extern SfSolBits sfSolBits[] __asm__("mLevelData");
    extern SfSolSaved sfSolSaved __asm__("SfSaveGameState");
    extern SfSolState mSOLState;
    int32_t i;

    if ((int32_t)sfSolBits[0].highest < (int32_t)sfSolBits[0].level)
        sfSolBits[0].highest = sfSolBits[0].level;
    mSOLState.health = sfSolSaved.health;
    mSOLState.armor = sfSolSaved.armor;
    mSOLState.weapon = sfSolSaved.weapon;
    mSOLState.available = sfSolSaved.available;
    for (i = 0; i < 26; i++)
        mSOLState.slots[i] = sfSolSaved.slots[i];
}
#endif


/* SF1 unit: egs_math_b part 3 of 4 */
int32_t SaveCreateContinue(void)
{
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)iSaveCreateContinue, 2, 0xe0c00000);
    return 1;
}


/* SF1 unit: claude_main_r12 part 1 of 7 */
/* Claude match-main round 12 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs), each started from its MrSapps/UnfilteredSyphon prototype counterpart. Kept in its own translation unit so
   block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80092834: iSaveCreateContinue (SF2/SF3 SYPHON.MAP name of the interrupt routine SaveCreateContinue queues; prototype save.c func_80090724, a static with no MAP entry). Stores the continue point: unless the mission failed or the player is dead it preserves the player, asserts the object/generator counts, records sector, orientation (column 2 of the player frame, y negated), position (reference Y + 0x69), the six objective words and the countdown (retail: a running countdown below 600 is raised to 600), then for every level object the alive bit and the object's message-41 save words (entries with data are kept), terminates the list, copies the generator flags, the weapon save info, the counts and the level data and sets the continue flag. Retail differs from the prototype in the assert line numbers and the countdown floor. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/save.c, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stub. */
#ifdef SF_PS1_MATCHING
void iSaveCreateContinue(void)
{
    typedef struct SfSrcObject { int16_t id; int16_t data0; int32_t data1; } SfSrcObject;
    typedef struct SfSrcData {
        uint8_t sector;
        int16_t objCount;
        int16_t savedObjCount;
        int16_t generatorCount;
        int32_t weapon;
        uint32_t weaponsAvailable;
        uint8_t weapons[26][4];
        uint32_t objectives[6];
        int32_t countdown;
        int32_t internalTimer;
        int32_t exeTick;
        int32_t orient[3];
        int32_t unkA8;
        int32_t position[4];
        uint16_t health;
        uint16_t armor;
        uint16_t generators[100];
        uint32_t objAlive[20];
        SfSrcObject objects[0x82];
        uint8_t weaponInfo[0xF0];
        int32_t levelData[1];
    } SfSrcData;
    typedef struct SfSrcHealth { uint8_t pad00[8]; int16_t health; } SfSrcHealth;
    typedef struct SfSrcFrame { int16_t m[3][3]; } SfSrcFrame;
    typedef struct SfSrcAnim { uint8_t pad00[12]; SfSrcFrame *frame; } SfSrcAnim;
    typedef struct SfSrcGobj { uint8_t pad00[8]; SfSrcAnim *anim; SfGteVector *move; uint8_t pad10[8]; SfSrcHealth *healthInfo; } SfSrcGobj;
    typedef struct SfSrcObjectives { uint8_t pad00[0x10]; uint32_t bits[6]; } SfSrcObjectives;
    extern uint8_t gMissionFailed_ __asm__("SfByte_80116B24");
    extern SfSrcGobj *sfPlayer_ __asm__("gObjPlayer");
    extern SfSrcObjectives *sfObjectives_ __asm__("SfNpcObjectiveState");
    extern int32_t sfPlayerPreserve_(void) __asm__("SavePlayerPreserve");
    extern int32_t sfRefY_(SfSrcGobj *, int32_t) __asm__("FriendlyGobjGetReferenceY");
    extern int32_t sfCountdown_(void) __asm__("InterfaceCountdownGet");
    extern void sfWeaponSave_(uint8_t *) __asm__("WeaponGetSaveInfo");
    typedef struct SfSrcInfo { uint8_t pad00[0x34]; SfSrcGobj *runtime; uint8_t pad38[20]; } SfSrcInfo;
    extern uint8_t gContinueLevel_ __asm__("SfByte_801163B1");
    extern SfSrcData sfContinue_ __asm__("SfContinueData");
    extern const char sfSaveFile_[] __asm__("SfSaveSourceFile");
    extern SfSrcInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfObjCount_ __asm__("gLevelGameObjCount");
    extern int32_t gNPCGeneratorCount;
    typedef struct SfSrcLevData { uint8_t pad00[0x8C]; int32_t sector; } SfSrcLevData;
    extern SfSrcLevData *sfLevData_ __asm__("gLevData");
    extern int16_t sfSector_ __asm__("gGabeSector");
    extern uint32_t sfTick_ __asm__("gExeTick");
    extern uint16_t *sfGens_ __asm__("generatorInfo");
    extern int32_t gSaveLevelData[];
    extern int32_t sfPlayerRestore_(void) __asm__("SavePlayerRestore");
    extern void sfAssert_(int32_t, int32_t, const char *, int32_t) __asm__("EGSDebugAssert");
    extern void sfZoom_(int32_t *, int32_t *, int32_t) __asm__("TerrainZoomAndOrient");
    extern void sfCut_(void) __asm__("GameCameraRequestCutToBehind");
    extern void sfWeaponRestore_(uint8_t *) __asm__("WeaponRestoreSaveInfo");
    extern void sfPost_(uint8_t, uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("SysPostMessage");
    int16_t saved = 0;
    int32_t i;
    SfSrcGobj *obj;
    SfSrcObject *entry;

    if (gMissionFailed_ || sfPlayer_->healthInfo->health <= 0) {
        return;
    }
    sfPlayerPreserve_();
    if (sfObjCount_ >= 640) {
        sfAssert_(1, 0, sfSaveFile_, SF_SAVE_CREATE_CONTINUE_LINE_A);
    }
    if (gNPCGeneratorCount >= 100) {
        sfAssert_(1, 0, sfSaveFile_, SF_SAVE_CREATE_CONTINUE_LINE_B);
    }
    sfLevData_->sector = sfContinue_.sector = sfSector_;
    sfContinue_.orient[0] = sfPlayer_->anim->frame->m[0][2];
    sfContinue_.orient[1] = sfPlayer_->anim->frame->m[1][2];
    sfContinue_.orient[2] = sfPlayer_->anim->frame->m[2][2];
    sfContinue_.orient[1] = -sfContinue_.orient[1];
    *(SfGteVector *)sfContinue_.position = *sfPlayer_->move;
    sfContinue_.position[1] = sfRefY_(sfPlayer_, 1) + 0x69;
    if (sfObjectives_ == NULL) {
        sfAssert_(1, 0, sfSaveFile_, SF_SAVE_CREATE_CONTINUE_LINE_C);
    }
    sfContinue_.objectives[0] = sfObjectives_->bits[0];
    sfContinue_.objectives[1] = sfObjectives_->bits[1];
    sfContinue_.objectives[2] = sfObjectives_->bits[2];
    sfContinue_.objectives[3] = sfObjectives_->bits[3];
    sfContinue_.objectives[4] = sfObjectives_->bits[4];
    sfContinue_.objectives[5] = sfObjectives_->bits[5];
    sfContinue_.countdown = (int16_t)sfCountdown_();
    if (sfContinue_.countdown != 0 && sfContinue_.countdown < 600) {
        sfContinue_.countdown = 600;
    }
    sfContinue_.objects[saved].id = -1;
    sfContinue_.objects[saved].data0 = 0;
    sfContinue_.objects[saved].data1 = 0;
    for (i = 0; i < sfObjCount_; i++) {
        obj = sfInfo_[i].runtime;
        entry = &sfContinue_.objects[saved];
        if (saved >= 0x82) {
            sfAssert_(1, 0, sfSaveFile_, SF_SAVE_CREATE_CONTINUE_LINE_D);
        }
        if (obj != NULL) {
            if (obj->healthInfo->health > 0) {
                SF_BIT_ARRAY_SET(sfContinue_.objAlive, i);
            } else {
                SF_BIT_ARRAY_CLEAR(sfContinue_.objAlive, i);
            }
        }
        sfPost_(0x29, 5, 0xFFFE, i, (int32_t)&entry->data1, (int32_t)&entry->data0, 0, 0);
        if (entry->data0 != 0 || entry->data1 != 0) {
            saved++;
            entry->id = i;
            entry = &sfContinue_.objects[saved];
            entry->data0 = 0;
            entry->data1 = 0;
        }
    }
    for (i = saved; i < 0x82 && sfContinue_.objects[i].id != -1; i++) {
        sfContinue_.objects[i].id = -1;
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        sfContinue_.generators[i] = sfGens_[i * 8];
    }
    sfWeaponSave_(sfContinue_.weaponInfo);
    sfContinue_.savedObjCount = saved;
    sfContinue_.objCount = sfObjCount_;
    sfContinue_.generatorCount = gNPCGeneratorCount;
    for (i = 0; i <= 0; i++) {
        sfContinue_.levelData[i] = gSaveLevelData[i];
    }
    gContinueLevel_ = 1;
}
#endif

/* 0x80092D3C: SaveRestoreContinue (prototype SIPHON.MAP name, save.c). Restores the continue point: restores the player, asserts the stored counts, sets the sector, zooms the terrain to the stored position/orientation, cuts the camera behind, restores the weapon info and tick, then per level object kills objects whose alive bit is clear and posts message 42 with the stored save words (or zero words), and copies back the generator flags and level data. Retail differs from the prototype only in the assert line numbers. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/save.c, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching. */
#ifdef SF_PS1_MATCHING
int32_t SaveRestoreContinue(void)
{
    typedef struct SfSrcObject { int16_t id; int16_t data0; int32_t data1; } SfSrcObject;
    typedef struct SfSrcData {
        uint8_t sector;
        int16_t objCount;
        int16_t savedObjCount;
        int16_t generatorCount;
        int32_t weapon;
        uint32_t weaponsAvailable;
        uint8_t weapons[26][4];
        uint32_t objectives[6];
        int32_t countdown;
        int32_t internalTimer;
        int32_t exeTick;
        int32_t orient[3];
        int32_t unkA8;
        int32_t position[4];
        uint16_t health;
        uint16_t armor;
        uint16_t generators[100];
        uint32_t objAlive[20];
        SfSrcObject objects[0x82];
        uint8_t weaponInfo[0xF0];
        int32_t levelData[1];
    } SfSrcData;
    typedef struct SfSrcHealth { uint8_t pad00[8]; int16_t health; } SfSrcHealth;
    typedef struct SfSrcGobj { uint8_t pad00[0x18]; SfSrcHealth *healthInfo; } SfSrcGobj;
    typedef struct SfSrcInfo { uint8_t pad00[0x34]; SfSrcGobj *runtime; uint8_t pad38[20]; } SfSrcInfo;
    extern uint8_t gContinueLevel_ __asm__("SfByte_801163B1");
    extern SfSrcData sfContinue_ __asm__("SfContinueData");
    extern const char sfSaveFile_[] __asm__("SfSaveSourceFile");
    extern SfSrcInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfObjCount_ __asm__("gLevelGameObjCount");
    extern int32_t gNPCGeneratorCount;
    typedef struct SfSrcLevData { uint8_t pad00[0x8C]; int32_t sector; } SfSrcLevData;
    extern SfSrcLevData *sfLevData_ __asm__("gLevData");
    extern int16_t sfSector_ __asm__("gGabeSector");
    extern uint32_t sfTick_ __asm__("gExeTick");
    extern uint16_t *sfGens_ __asm__("generatorInfo");
    extern int32_t gSaveLevelData[];
    extern int32_t sfPlayerRestore_(void) __asm__("SavePlayerRestore");
    extern void sfAssert_(int32_t, int32_t, const char *, int32_t) __asm__("EGSDebugAssert");
    extern void sfZoom_(int32_t *, int32_t *, int32_t) __asm__("TerrainZoomAndOrient");
    extern void sfCut_(void) __asm__("GameCameraRequestCutToBehind");
    extern void sfWeaponRestore_(uint8_t *) __asm__("WeaponRestoreSaveInfo");
    extern void sfPost_(uint8_t, uint8_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t) __asm__("SysPostMessage");
    int32_t saved = 0;
    int32_t dummy = 0;
    int32_t i;
    SfSrcGobj *obj;
    SfSrcObject *entry;

    if (!gContinueLevel_) {
        return 0;
    }
    sfPlayerRestore_();
    if (sfContinue_.objCount != sfObjCount_) {
        sfAssert_(1, 0, sfSaveFile_, SF_SAVE_RESTORE_CONTINUE_LINE_A);
    }
    if (sfContinue_.generatorCount != gNPCGeneratorCount) {
        sfAssert_(1, 0, sfSaveFile_, SF_SAVE_RESTORE_CONTINUE_LINE_B);
    }
    sfSector_ = sfLevData_->sector = sfContinue_.sector;
    sfZoom_(sfContinue_.position, sfContinue_.orient, sfContinue_.sector);
    sfCut_();
    sfWeaponRestore_(sfContinue_.weaponInfo);
    sfTick_ = sfContinue_.exeTick;
    for (i = 0; i < sfObjCount_; i++) {
        obj = sfInfo_[i].runtime;
        if (obj != NULL) {
            if (!SF_BIT_ARRAY_TEST(sfContinue_.objAlive, i)) {
                obj->healthInfo->health = -1;
            }
        }
        entry = &sfContinue_.objects[saved];
        if (entry->id == i) {
            if (saved >= sfContinue_.savedObjCount) {
                sfAssert_(1, 0, sfSaveFile_, SF_SAVE_RESTORE_CONTINUE_LINE_C);
            }
            sfPost_(0x2A, 5, 0xFFFE, entry->id, (int32_t)&entry->data1, (int32_t)&entry->data0, 0, 0);
            saved++;
        } else {
            sfPost_(0x2A, 5, 0xFFFE, i, (int32_t)&dummy, (int32_t)&dummy, 0, 0);
        }
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        sfGens_[i * 8] = sfContinue_.generators[i];
    }
    for (i = 0; i <= 0; i++) {
        gSaveLevelData[i] = sfContinue_.levelData[i];
    }
    return 1;
}
#endif


/* SF1 unit: demo_map_matches part 252 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail save-block accessor at 0x800932AC. */
void SaveGetMemoryCardBlock(uint32_t **block, uint32_t *size, uint32_t *word)
{
    extern uint32_t SfSaveBlockView[64];
    *block = SfSaveBlockView;
    *size = sizeof(SfSaveBlockView);
    if (word)
        *word = SfSaveBlockView[32];
}
#endif

#ifdef SF_PS1_MATCHING
/* US retail save-block writer at 0x80092FF8. */
void SaveBuildMemoryCardBlock(void)
{
    typedef struct { uint8_t b[4]; } SaveSlot;
    typedef struct {
        uint32_t level : 8, weapon : 8, radar : 1, flight : 1, highest : 5;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
        /* PAL: a vibration bit follows the stereo bit. */
        uint32_t stereo : 1, vibrate : 1, ambient : 6, systemFlag : 1;
#else
        uint32_t stereo : 1, ambient : 6, systemFlag : 1, unused : 1;
#endif
    } SaveBits;
    typedef struct {
        uint16_t health, armor;
        SaveBits bits;
        uint8_t volume[3], joyMap[8], unused;
        uint32_t weaponsAvailable;
        SaveSlot weapons[25];
        uint16_t screen[2];
        uint32_t savedWord;
        uint8_t tail[0x74];
        uint32_t xorSum, sum;
    } SaveBlock;
    typedef union {
        SaveBlock fields;
        uint32_t words[64];
    } SaveView;
    typedef struct {
        int32_t weapon;
        uint32_t weaponsAvailable;
        SaveSlot weapons[26];
        uint8_t tail[0x44];
        uint16_t health, armor;
    } ContinueState;
    extern SaveView sfSaveView __asm__("SfSaveBlockView");
    extern SaveBits sfSaveBits __asm__("mLevelData");
    extern ContinueState sfContinueState __asm__("SfSaveGameState");
    extern int32_t gJoyMap[];
    extern uint16_t sfCurrentLevel __asm__("gSysInfo");
    extern uint8_t SfByte_801168D0;
    extern int32_t SfWord_801163B4;
    extern uint8_t JoystickGetFlightControls(void);
    extern uint8_t InterfaceRadarIsOn(void);
    extern int32_t SysSoundGetMasterVolume(int32_t);
    extern uint8_t SysSoundGetStereoFlag(void);
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern int32_t EGSDeviceControllerVibrate(int32_t mode, int32_t a1, int32_t a2);
#endif
    uint32_t xorSum = 0, sum = 0;
    uint32_t *word;
    int32_t i;

    for (i = 0; i < 8; ++i)
        sfSaveView.fields.joyMap[i] = gJoyMap[i];
    sfSaveView.fields.weaponsAvailable = sfContinueState.weaponsAvailable;
    for (i = 0; i < 25; ++i)
        sfSaveView.fields.weapons[i] = sfContinueState.weapons[i + 1];
    sfSaveView.fields.health = sfContinueState.health;
    sfSaveView.fields.armor = sfContinueState.armor;
    sfSaveBits.weapon = sfContinueState.weapon;
    sfSaveBits.flight = JoystickGetFlightControls() != 0;
    sfSaveBits.radar = InterfaceRadarIsOn() != 0;
    sfSaveBits.ambient = gAmbientLight;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    sfSaveBits.vibrate = EGSDeviceControllerVibrate(5, 0, 0);
#endif
    sfSaveView.fields.volume[0] = SysSoundGetMasterVolume(0);
    sfSaveView.fields.volume[1] = SysSoundGetMasterVolume(1);
    sfSaveView.fields.volume[2] = SysSoundGetMasterVolume(2);
    sfSaveBits.stereo = SysSoundGetStereoFlag();
    sfSaveBits.systemFlag = SfByte_801168D0;
    sfSaveBits.level = sfCurrentLevel;
    if ((int32_t)sfSaveBits.highest < (int32_t)sfSaveBits.level)
        sfSaveBits.highest = sfSaveBits.level;
    sfSaveView.fields.screen[0] = SfScreenOffset.x;
    sfSaveView.fields.screen[1] = SfScreenOffset.y;
    sfSaveView.fields.savedWord = SfWord_801163B4;
    for (word = sfSaveView.words; word < sfSaveView.words + 62; ++word) {
        uint32_t value = *word;
        sum += value;
        xorSum ^= value;
    }
    sfSaveView.fields.xorSum = xorSum;
    sfSaveView.fields.sum = sum;
}
#endif


/* SF1 unit: counterpart_matches part 89 of 128 */
/* 0x800932DC: SaveMemoryCardLoaded (prototype and demo MAP name). Verifies the additive and XOR checksums of the 0x100-byte memory-card save block, then restores the continue weapon state, health and armour, the joystick map, flight controls, ambient light, master volumes, stereo flag, screen offset and the retail-only flag and word, and changes to the saved level. Returns 0 on a checksum mismatch, otherwise 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SaveMemoryCardLoaded(void)
{
    typedef struct SfSaveSlot { uint8_t b[4]; } SfSaveSlot;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* PAL: a vibration bit follows the stereo bit; ambient and the flag move up one. */
    typedef struct SfSaveBits { uint32_t level : 8; uint32_t weapon : 8; uint32_t radar : 1; uint32_t flight : 1; uint32_t highest : 5; uint32_t stereo : 1; uint32_t vibrate : 1; uint32_t ambient : 6; uint32_t flag30 : 1; } SfSaveBits;
    extern int32_t EGSDeviceControllerVibrate(int32_t mode, int32_t a1, int32_t a2);
#else
    typedef struct SfSaveBits { uint32_t level : 8; uint32_t weapon : 8; uint32_t radar : 1; uint32_t flight : 1; uint32_t highest : 5; uint32_t stereo : 1; uint32_t ambient : 6; uint32_t flag30 : 1; uint32_t unk31 : 1; } SfSaveBits;
#endif
    typedef struct SfSaveBlock {
        uint16_t health;
        uint16_t armor;
        uint32_t bits;
        uint8_t volume[3];
        uint8_t joyMap[8];
        uint8_t unk13;
        uint32_t weaponsAvailable;
        SfSaveSlot weapons[25];
        uint16_t screen[2];
        uint32_t unk80;
        uint8_t pad_84[0x74];
        uint32_t xorSum;
        uint32_t sum;
    } SfSaveBlock;
    typedef struct SfContinueBlock {
        int32_t weapon;
        uint32_t weaponsAvailable;
        SfSaveSlot weapons[26];
        uint8_t pad_70[0x44];
        uint16_t health;
        uint16_t armor;
    } SfContinueBlock;
    extern int32_t gJoyMap[];
    extern uint8_t SfByte_801168D0;
    extern int32_t SfWord_801163B4;
    extern void SaveCopyGameStateToSOL(void);
    extern void SysChangeLevel(int32_t level);
    extern void JoystickSetFlightControls(int32_t on);
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysSoundSetStereoFlag(int32_t on);
    extern SfSaveBlock SfSaveBlockView;
#define SF_SAVE (&SfSaveBlockView)
#ifdef SF_PS1_MATCHING
    extern SfSaveBits sfSaveBits[] __asm__("mLevelData");
    extern SfContinueBlock sfContinue __asm__("SfSaveGameState");
#define SF_CONT (&sfContinue)
#else
#define sfSaveBits ((SfSaveBits *)sf_draft_guest_ptr(0x801217BCu))
#define SF_CONT ((SfContinueBlock *)sf_draft_guest_ptr(0x801218C0u))
#endif
    uint32_t sum = 0;
    uint32_t xorSum = 0;
    int32_t i;
    uint32_t *p;

    for (p = (uint32_t *)SF_SAVE; p < &SF_SAVE->xorSum; p++) {
        sum += *p;
        xorSum ^= *p;
    }
    if (SF_SAVE->xorSum != xorSum) {
        return 0;
    }
    if (SF_SAVE->sum != sum) {
        return 0;
    }
    SF_CONT->weapon = sfSaveBits[0].weapon;
    SF_CONT->weaponsAvailable = SF_SAVE->weaponsAvailable;
    for (i = 0; i < 25; i++) {
        SF_CONT->weapons[i + 1] = SF_SAVE->weapons[i];
    }
    SF_CONT->health = SF_SAVE->health;
    SF_CONT->armor = SF_SAVE->armor;
    for (i = 0; i < 8; i++) {
        gJoyMap[i] = SF_SAVE->joyMap[i];
    }
    JoystickSetFlightControls(sfSaveBits[0].flight);
    gAmbientLight = (sfSaveBits[0].ambient << 16) + (sfSaveBits[0].ambient << 8) + sfSaveBits[0].ambient;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    if (sfSaveBits[0].vibrate)
        EGSDeviceControllerVibrate(3, 0, 0);
    else
        EGSDeviceControllerVibrate(4, 0, 0);
#endif
    SysSoundSetMasterVolume(0, SF_SAVE->volume[0]);
    SysSoundSetMasterVolume(1, SF_SAVE->volume[1]);
    SysSoundSetMasterVolume(2, SF_SAVE->volume[2]);
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* PAL reads these through the block's own copy of the bits. */
    SysSoundSetStereoFlag(((SfSaveBits *)&SF_SAVE->bits)->stereo);
    SfByte_801168D0 = ((SfSaveBits *)&SF_SAVE->bits)->flag30;
#else
    SysSoundSetStereoFlag(sfSaveBits[0].stereo);
    SfByte_801168D0 = sfSaveBits[0].flag30;
#endif
    SfScreenOffset.x = SF_SAVE->screen[0];
    SfScreenOffset.y = SF_SAVE->screen[1];
    SaveCopyGameStateToSOL();
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    SysChangeLevel(((SfSaveBits *)&SF_SAVE->bits)->level);
#else
    SysChangeLevel(sfSaveBits[0].level);
#endif
    SfWord_801163B4 = SF_SAVE->unk80;
    return 1;
#undef SF_SAVE
#undef SF_CONT
#ifndef SF_PS1_MATCHING
#undef sfSaveBits
#endif
}


/* SF1 unit: egs_ports_b2 part 7 of 10 */
/* SaveGetHighestLevel (SIPHON.MAP): SF1 keeps the highest level in a 5-bit field of mLevelData (SF2/SF3 SYPHON.MAP name). */
uint32_t SaveGetHighestLevel(void)
{
    extern int16_t gSysInfo;

    if ((int32_t)mLevelData->highest_level < gSysInfo)
        mLevelData->highest_level = gSysInfo;
    return mLevelData->highest_level;
}


/* SF1 unit: egs_misc_b part 15 of 28 */
int32_t SaveIsPlayerVirginal(void)
{
    return SfSaveGameState == 0;
}


