#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte/halfword writes */
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

/* Game routines whose retail bodies share an exact relocation-masked instruction
   shape with already matched routines of the same engine (see tools/sweep_clone.py). */

/* 0x80016B14: same instruction shape as Syphon Filter 2 (SCUS-94451) FuzzyXZDistancePoint2Point at 0x800113B4. Retail name unknown. */
int sub_80016B14(int *left, int *right)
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

/* 0x80017E18: same instruction shape as Syphon Filter 2 (SCUS-94451) iLevelAddingObjectiveMsgDelayedByXA at 0x8002e628. Existing authored name. */
void SfLevelContactDelayedCallback(void)
{
    extern uint8_t gPlayerRadioFlag;
    extern void SysExeTickQueueTimer(SfAddress entry, uint32_t second, uint32_t third);
    extern void iLevelAddingObjectiveMsgDelayed(uint32_t value);
    if (gPlayerRadioFlag) {
        SysExeTickQueueTimer(
            (SfAddress)(uintptr_t)SfLevelContactDelayedCallback, 1, 0);
    } else {
        iLevelAddingObjectiveMsgDelayed(0);
    }
}

/* 0x8001E314: same instruction shape as Syphon Filter 2 (SCUS-94451) iGameCameraUpdateTargetOffset at 0x80033F60. Retail name unknown. */
void sub_8001E314(void)
{
    typedef struct SfCameraOffset16 { int word[4]; } SfCameraOffset16;
    extern SfCameraOffset16 SfByte_800101D0;
    SfCameraOffset16 offsets[7];
    offsets[1] = SfByte_800101D0;
#ifndef SF_PS1_MATCHING
    (void)offsets;
#endif
}

/* 0x80024278: same instruction shape as this executable EGSMemSetHeap at 0x800DE4EC. Name aligned by demo SIPHON.MAP sha256 a53e94af (order). */
void PlayerSetFlashlightChangeStateCallback(uint32_t address)
{
    extern uint32_t SfWord_8011694C;
    SfWord_8011694C = address;
}

/* 0x80029CC4: same instruction shape as Syphon Filter 2 (SCUS-94451) iCASCopyRequestList at 0x80043AC0. Retail name unknown. */
void SfCASFinish_80029CC4(uint8_t *req)
{
    extern struct { uint8_t count; int *list; } SfCASNotifyData;
    extern uint8_t SfByte_80119440[];
    int i;
    SfCASNotifyData.count = req[0];
    for (i = 0; i < req[0]; i++) {
        if (!SfByte_80119440[(*(int **)(req + 4))[i]]) {
            SfByte_80119440[(*(int **)(req + 4))[i]] = 1;
            SfCASNotifyData.list[i] = (*(int **)(req + 4))[i];
        } else {
            SfCASNotifyData.list[i] = 0;
        }
        (*(int **)(req + 4))[i] = 0;
    }
    req[0] = 0;
}

/* 0x8002AF78: same instruction shape as Syphon Filter 2 (SCUS-94451) ObjectSmallFireSndStart at 0x80047460. Retail name unknown. */
void sub_8002AF78(int object)
{
    extern unsigned char SfByte_8011692C;
    extern char SfByte_8010B694[];
    extern void sub_80029F74(char *, int, int, int);
    if (!SfByte_8011692C)
        sub_80029F74(SfByte_8010B694, 2, 29, object);
}

/* 0x8002AFB4: same instruction shape as Syphon Filter 2 (SCUS-94451) ObjectSmallFireSndStart at 0x80047460. Retail name unknown. */
void sub_8002AFB4(int object)
{
    extern unsigned char SfByte_8011692C;
    extern char SfByte_8010B694[];
    extern void sub_80029FD4(char *, int, int, int);
    if (!SfByte_8011692C)
        sub_80029FD4(SfByte_8010B694, 2, 29, object);
}

/* 0x800329A4: same instruction shape as Syphon Filter 2 (SCUS-94451) TargetAcquireNext at 0x8004CEE4. Retail name unknown. */
int sub_800329A4(char *target)
{
    extern int sub_80032340(char *);
    int found = sub_80032340(target);
    if (found == -1)
        return **(short **)(target + 0x14);
    return found;
}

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

/* 0x8004D0CC: same instruction shape as Syphon Filter 2 (SCUS-94451) ParticleTaserRetract at 0x8006E064. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (bracket). */
void ParticleTaserRetract(void)
{
    extern short particleTaserState;
    extern uint32_t mPointSrcLights[];
    if (particleTaserState != 3) {
        particleTaserState = 3;
        if (mPointSrcLights[1])
            EGSDisplayPointSourceOff((uint32_t)(uintptr_t)&mPointSrcLights[1]);
    }
}

/* 0x8004D114: same instruction shape as Syphon Filter 2 (SCUS-94451) ParticleTaserSetTarget at 0x8006E0AC. Name aligned by demo SIPHON.MAP sha256 a53e94af (order), prototype SIPHON.MAP (bracket). */
void ParticleTaserSetTarget(int unused, int bone)
{
    extern char taserTargetBone;
    (void)unused;
    if (bone < 0)
        taserTargetBone = 0;
    else
        taserTargetBone = bone;
}

/* 0x800671AC: same instruction shape as Syphon Filter 2 (SCUS-94451) iDamagePacketAlloc at 0x80087A58. Retail name unknown. */
uint8_t *iDamagePacketAlloc(void)
{
    extern struct SfDamagePacketView {
        uint8_t pad_00[0x1c];
        uint8_t used_1c;
        uint8_t next_1d;
        uint8_t pad_1e[2];
    } SfDamagePacketList[];
    extern uint8_t SfDamageInitByte_801167E0;
    extern uint8_t SfDamageInitByte_801167E4;
    int32_t index = SfDamageInitByte_801167E4;
    struct SfDamagePacketView *packet = 0;
    int32_t i;
    if (SfDamageInitByte_801167E0 == 16) {
        packet = &SfDamagePacketList[0];
        SfDamagePacketList[0].next_1d = 16;
        SfDamageInitByte_801167E0 = 0;
        SfDamageInitByte_801167E4 = 1;
    } else {
        for (i = 0; i < 16; i++) {
            index++;
            if (index >= 16) {
                index = 0;
            }
            if (SfDamagePacketList[index].used_1c == 0) {
                packet = &SfDamagePacketList[index];
                SfDamageInitByte_801167E4 = index;
                packet->next_1d = SfDamageInitByte_801167E0;
                SfDamageInitByte_801167E0 = index;
                break;
            }
        }
    }
    return (uint8_t *)packet;
}

/* 0x8006C0BC: same instruction shape as Syphon Filter 2 (SCUS-94451) SysSoundGetSongVolPan at 0x8008D738. Name aligned by demo SIPHON.MAP sha256 a53e94af (order). */
void SysSoundGetSongVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    extern void iSndCalcVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t kind, uint32_t d, uint32_t e);
    iSndCalcVolPan(a, b, c, 0, d, e);
}

/* 0x8006CB54: same instruction shape as Syphon Filter 2 (SCUS-94451) CobjForceExitFromHotboxesInActiveSectors at 0x800983E8. Name aligned by prototype SIPHON.MAP (order) only; the demo MAP count disagrees, so it stays uncertain. */
void SysSoundPlayRandXA(uint8_t *table)
{
    extern void sub_8006CB74(void *table, uint8_t *source);
    sub_8006CB74(table, 0);
}

int32_t sub_8006D708(void);

/* 0x8006F8A0: same instruction shape as Syphon Filter 2 (SCUS-94451) CollisionInit at 0x8008F824. Retail name unknown. */
int32_t sub_8006F8A0(void)
{
    sub_8006D708();
    return 1;
}

/* 0x80073B78: same instruction shape as Syphon Filter 2 (SCUS-94451) iCobjAdd at 0x8009739C. Retail name unknown. */
uint32_t SfCobjAddGobjToList(uint8_t *info_, uint8_t *list_)
{
    typedef struct SfCobjNode {
        uint32_t owner_00;
        uint8_t pad_04[3];
        uint8_t pooled_07;
        uint8_t pad_08[8];
        struct SfCobjNode *next_10;
    } SfCobjNode;
    extern void *SfCobjInfoUnusedListAddr;
    extern uint32_t SfListPrependUnique(SfCobjNode *info, SfCobjNode **list);
    SfCobjNode *info = (SfCobjNode *)info_;
    SfCobjNode **list = (SfCobjNode **)list_;
    SfCobjNode *node;
    SfCobjNode *fresh;

    if (SfCobjInfoUnusedListAddr == 0)
        return 0;
    node = *list;
    while (node != 0 && node->owner_00 != info->owner_00)
        node = node->next_10;
    if (node->owner_00 == info->owner_00)
        return 0;
    fresh = SfCobjInfoUnusedListAddr;
    SfCobjInfoUnusedListAddr = fresh->next_10;
    *fresh = *info;
    fresh->pooled_07 = 1;
    SfListPrependUnique(fresh, list);
    return 1;
}

/* 0x80073C44: same instruction shape as Syphon Filter 2 (SCUS-94451) iCobjRemove at 0x80097468. Retail name unknown. */
int32_t SfCobjRemoveGobjFromList(SfAddress gobj, uint8_t **list)
{
    extern void *SfCobjInfoUnusedListAddr;
    uint8_t *entry = *list;
    uint8_t *previous = 0;
    uint8_t *unused;
    while (entry) {
        if (*(SfAddress *)entry == gobj) {
            break;
        }
        previous = entry;
        entry = *(uint8_t **)(entry + 0x10);
    }
    if (entry == 0) {
        return 0;
    }
    if (previous == 0) {
        *list = *(uint8_t **)(entry + 0x10);
    } else {
        *(uint8_t **)(previous + 0x10) = *(uint8_t **)(entry + 0x10);
    }
    if (entry[7] == 1) {
        unused = SfCobjInfoUnusedListAddr;
        SfCobjInfoUnusedListAddr = entry;
        *(uint8_t **)(entry + 0x10) = unused;
    } else {
        *(uint8_t **)(entry + 0x10) = 0;
    }
    return 1;
}

/* 0x80076990: same instruction shape as Syphon Filter 2 (SCUS-94451) InitBxv at 0x80098C44. Name aligned by demo SIPHON.MAP sha256 a53e94af (bracket), prototype SIPHON.MAP (bracket). */
void InitBxv(SfAddress gobj)
{
    extern void InitBxv2(SfAddress faces, SfAddress gobj, int32_t damage, uint32_t flags);
    InitBxv2(gobj + 48, gobj, (*(uint32_t *)(uintptr_t)(gobj + 0x28u) & 0x8000) ? 666 : 0, 0);
}

/* 0x80085024: same instruction shape as Syphon Filter 2 (SCUS-94451) Textstrlen at 0x800A6238. Name aligned by demo SIPHON.MAP sha256 a53e94af (order). */
uint32_t Textstrlen(const uint8_t *text)
{
    uint32_t c = *text;
    uint32_t count = 0;
    if (c == 0)
        return 0;
    do {
        if ((uint8_t)c != ' ' && (c - 9u) >= 2u && (uint8_t)c != '\r')
            ++count;
        ++text;
        c = *text;
    } while (c != 0);
    return count;
}
