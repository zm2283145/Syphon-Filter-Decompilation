/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"
#include "game_draft.h"

#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */


extern uint32 sub_800CCABC();
extern uint32 sub_800CDB80();

extern uint32 sub_800EA904(sint32 value);
extern uint32 sub_800EAC44();

extern uint32 sf_CdIntToPos();
extern uint32 sf_CdRead();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800D9580u 0x800d9580
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */


extern uint32 sub_8004AC64();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800164ACu 0x800164ac
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1910_1(sint32 input1, sint32 input2, sint32 input3);
/* TODO Resolve external dependency signatures */
uint32 sf_ResetCallback(void);
uint32 sf_CdControlF();
sint32 sf_SpuClearReverbWorkArea(sint32 mode);
uint32 sf__SsInit();
uint32 sub_800F6AC4(sint16 sequence, sint16 separation);
sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right);
sint32 sf_SpuSetReverb(sint32 enabled);
uint32 sf__padSioRW();

#include "game_draft.h"
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1898_1(sint32 *output1);
void sf_draft_missing_gte_800D1898_2(sint32 *output1);
void sf_draft_missing_gte_800D3CB4_1(sint32 input1, sint32 *output2);
/* TODO Resolve external dependency signatures */
void GameObjectApplyStartOffset(uint32 entity);

uint32 sf_InterfaceCountdownAbort();
uint32 sub_8004027C();
uint32 sf_ChangeClearRCnt();
sint32 sf_rsin(sint32 angle);
uint32 sub_800EA904(sint32 value);
uint32 sub_800EAC44();
uint32 sf_SysEnqIntRP();
uint32 sf_SysDeqIntRP();

/* NPCInitTerrainGenerator: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch132.c; upstream implementation remains unverified. */


/* NPCShoot: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch148.c; upstream implementation remains unverified. */
sint32 sf_NPCShoot(sint32 object)
{
    uint32 result;
    FUNCTION_MARKER(0x8005B1FCu, "SCUS_942.40");
    result = r_u32(r_u32((uint32)object + 28u) + 32u) & 0x100u;
    if (result)
        return sub_8005AE20(object);
    return (sint32)result;
}

/* NPCPathDeltaToAction: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch148.c; upstream implementation remains unverified. */
sint32 sf_NPCPathDeltaToAction(uint32 unused, uint32 context, uint32 point, uint32 output)
{
    uint32 reference, point_x, reference_x, point_z, reference_z;
    uint32 direction[3];
    reference = *SF_DRAFT_PTR(uint32, context + 12u);
    point_x = *SF_DRAFT_PTR(uint32, point);
    reference_x = *SF_DRAFT_PTR(uint32, reference);
    direction[1] = 0u;
    direction[0] = point_x - reference_x;
    point_z = *SF_DRAFT_PTR(uint32, point + 8u);
    reference_z = *SF_DRAFT_PTR(uint32, reference + 8u);
    direction[2] = point_z - reference_z;
    return GTEMath_VectorNormal(SF_UPSTREAM_GUEST_ADDRESS(direction), output);
}

/* NPCRegPCSound: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch31.c; upstream implementation remains unverified. */
sint32 sf_NPCRegPCSound(uint32 a1)
{
    FUNCTION_MARKER(0x80057FECu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int result;

    result = (*SF_DRAFT_PTR(uint32, SF_ADDR_gPlayerOffset));
    if (a1 == (*SF_DRAFT_PTR(uint32, SF_ADDR_gPlayerOffset)))
    {
        result = (*SF_DRAFT_PTR(uint32, SF_ADDR_gExeTick)) & 7;
        if (((*SF_DRAFT_PTR(uint32, SF_ADDR_gExeTick)) & 7) == 0)
        {
            result = 2;
            if (*SF_DRAFT_PTR(_BYTE, (*SF_DRAFT_PTR(_DWORD, ((*SF_DRAFT_PTR(uint32, SF_ADDR_gObjPlayer)) + 16)) + 8)) != 2)
                return sub_80057DD4(2, 480);
        }
    }
    return result;
}

/* NPCLosToPCProcess: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch32.c; upstream implementation remains unverified. */
sint32 sf_NPCLosToPCProcess(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80063A6Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int v2;
    int v3;
    int *i;
    int v5;
    int v6;
    bool v7; // dc
    int result;
    v2 = 0;
    v3 = 0;
    if (!(*SF_DRAFT_PTR(uint32, SF_ADDR_losSortedCount)))
        return v3;
    for (i = &(*SF_DRAFT_PTR(uint32, SF_ADDR_losHitsSorted));; ++i)
    {
        v5 = *i;
        v6 = -1;
        if (*i)
        {
            if (*SF_DRAFT_PTR(_DWORD, (v5 + 8)) == 1)
                v6 = *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (v5 + 72)) + 20)) & 0x3FF;
            else
                v6 = -1;
        }
        if (v6 != a1)
            break;
    LABEL_11:
        if ((uint32)++v2 >= (unsigned int)(*SF_DRAFT_PTR(uint32, SF_ADDR_losSortedCount)))
            return v3;
    }
    if (v6 != a2)
    {
        v7 = v6 < 0;
        result = 0;
        if (v7)
            return result;
        goto LABEL_11;
    }
    return 1;
}

/* NPCInitData: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch34.c; upstream implementation remains unverified. */


/* NPCDeadContactTheLiving: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch39.c; upstream implementation remains unverified. */
sint32 sf_NPCDeadContactTheLiving(sint32 a1)
{
    FUNCTION_MARKER(0x80058E58u, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    int v2;
    int v3;
    int *v4;
    int v5;
    int result;
    _DWORD *v7;
    int v8;
    int v9;
    int *v10;
    int v11;

    v2 = 0;
    v3 = *SF_DRAFT_PTR(_DWORD, (a1 + 12));
    v4 = SF_DRAFT_PTR(int, SF_ADDR_npcList);
    *SF_DRAFT_PTR(_WORD, (v1 + 3238)) = 0;
    while (1)
    {
        v5 = *v4;
        if (*v4 >= 0)
            break;
        ++v2;
        ++v4;
        if (v2 >= 6)
            goto LABEL_5;
    }
    *SF_DRAFT_PTR(_WORD, (v1 + 3238)) = v2 + 1;
LABEL_5:
    for (result = 4 * v5; v5 >= 0; result = 4 * v5)
    {
        v7 = SF_DRAFT_PTR(_DWORD, r_u32((4 * (4 * (result + v5) - v5) + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo)) + 52)));
        if (*SF_DRAFT_PTR(__int16, (v7[6] + 8)) > 0)
        {
            v8 = v7[7];
            if (v8)
            {
                sf_EGSGeometry_GetFuzzyDistancePoint2Point(v7[3], v3, sf_draft_guest_address(&v11));
                if (v11 < 480 && *SF_DRAFT_PTR(_BYTE, (v8 + 72)) != 2)
                    sub_80059FCC(sf_draft_guest_address(v7), 1, 0, 1);
            }
        }
        v9 = *SF_DRAFT_PTR(__int16, (v1 + 3238));
        v5 = -1;
        if (v9 < 6)
        {
            v10 = SF_DRAFT_PTR(int, SF_DRAFT_PTR(uint32, SF_ADDR_npcList)[v9]);
            while (1)
            {
                v5 = *v10;
                if (*v10 >= 0)
                    break;
                ++v9;
                ++v10;
                if (v9 >= 6)
                    goto LABEL_16;
            }
            *SF_DRAFT_PTR(_WORD, (v1 + 3238)) = v9 + 1;
        }
    LABEL_16:;
    }
    return result;
}

/* NPCRethinkNextPoint: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch51.c; upstream implementation remains unverified. */
sint32 sf_NPCRethinkNextPoint(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80059EC0u, "SCUS_942.40");
    int *v2;
    int result;
    int v4;
    int v5;
    bool v6;
    char v7;
    int v8;
    int v9;

    v2 = SF_DRAFT_PTR(int, r_u32((a1 + 28)));
    result = v2[8] & 0x800;
    if ((v2[8] & 0x408) == 0)
    {
        if (result)
        {
            *((_BYTE *)v2 + 69) = 0;
        }
        else
        {
            v4 = sub_80059574(a1, a2);
            v5 = *((uint8 *)v2 + 68);
            v6 = v4 != v5;
            result = 255;
            if (!v6)
            {
                v7 = *((_BYTE *)v2 + 67);
                *((_BYTE *)v2 + 73) = -1;
                v8 = *v2;
                *((_BYTE *)v2 + 67) = v5;
                *((_BYTE *)v2 + 68) = v7;
                v9 = v2[2];
                result = -v8;
                *v2 = result;
                v2[2] = -v9;
            }
        }
    }
    return result;
}

/* Verified MAP-assisted reconstructions; npc.c ownership remains prefix inference. */
uint32 sf_NPCInitTerrainGenerator(uint32 index)
{
    FUNCTION_MARKER(0x8005FC80u,"SCUS_942.40");
#define SF_NI_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_NI_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_NI_RAM(a)))
#define SF_NI_HALF(a) (*SF_DRAFT_PTR(volatile uint16,SF_NI_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 table=0x801103F4u,counter=0x801102F6u;
#else
    const uint32 table=0x80116ADCu,counter=0x801169BAu;
#endif
    uint32 record=SF_NI_WORD(table)+16u*index;
    uint32 flags=SF_NI_HALF(record),count;
    if ((flags&0x7ffu)==0)
        SF_NI_HALF(record)=(uint16)(flags|0x7ffu);
    count=SF_NI_HALF(counter);
    flags=SF_NI_HALF(record);
    ++count;
    flags&=0xbfffu;
    SF_NI_HALF(record)=(uint16)flags;
    SF_NI_HALF(counter)=(uint16)count;
#undef SF_NI_HALF
#undef SF_NI_WORD
#undef SF_NI_RAM
    return flags;
}

sint32 sf_NPCDisableGenerator(sint32 index_word)
{
    FUNCTION_MARKER(0x8005FCD0u,"SCUS_942.40");
#define SF_ND_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_ND_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_ND_RAM(a)))
#define SF_ND_HALF(a) (*SF_DRAFT_PTR(volatile uint16,SF_ND_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 table=0x801103F4u,counter=0x80110168u;
#else
    const uint32 table=0x80116ADCu,counter=0x801167CCu;
#endif
    uint32 record=16u*(uint32)index_word+SF_ND_WORD(table);
    uint32 flags=SF_ND_HALF(record),count=SF_ND_WORD(counter);
    uint32 result=flags&0xbfffu;
    SF_ND_HALF(record)=(uint16)result;
    if ((sint32)count>0) {
        result=count-1u;
        SF_ND_WORD(counter)=result;
    }
#undef SF_ND_HALF
#undef SF_ND_WORD
#undef SF_ND_RAM
    return (sint32)result;
}

sint32 sf_NPCEnableGenerator(sint32 index_word)
{
    FUNCTION_MARKER(0x8005FD04u,"SCUS_942.40");
#define SF_NE_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_NE_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_NE_RAM(a)))
#define SF_NE_HALF(a) (*SF_DRAFT_PTR(volatile uint16,SF_NE_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 table=0x801103F4u,counter=0x80110168u;
#else
    const uint32 table=0x80116ADCu,counter=0x801167CCu;
#endif
    uint32 record=SF_NE_WORD(table)+16u*(uint32)index_word;
    uint32 flags=SF_NE_HALF(record),result;
    if (flags&0x4000u)
        return (sint32)(flags&0x7ffu);
    result=flags&0xc7ffu;
    if (flags&0x7ffu) {
        uint32 count=SF_NE_WORD(counter);
        result|=0x4000u;
        SF_NE_HALF(record)=(uint16)result;
        SF_NE_WORD(counter)=count+1u;
    }
#undef SF_NE_HALF
#undef SF_NE_WORD
#undef SF_NE_RAM
    return (sint32)result;
}

/* Verified MAP-assisted reconstructions; npc.c ownership remains prefix inference. */
sint32 sf_NPCCombatModeCallback(sint32 callback_word)
{
    FUNCTION_MARKER(0x80066f40u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x8010f94cu;
#else
    const uint32 address=0x80115fe0u;
#endif
    uint32 previous=*SF_DRAFT_PTR(volatile uint32,address);
    *SF_DRAFT_PTR(volatile uint32,address)=(uint32)callback_word;
    return (sint32)previous;
}

sint32 sf_NPCSetCopDeactivateCallback(sint32 callback_word)
{
    FUNCTION_MARKER(0x80066f50u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x8010f950u;
#else
    const uint32 address=0x80115fe4u;
#endif
    uint32 previous=*SF_DRAFT_PTR(volatile uint32,address);
    *SF_DRAFT_PTR(volatile uint32,address)=(uint32)callback_word;
    return (sint32)previous;
}

sint32 sf_NPCSetInteractEnteredRangeCallback(sint32 callback_word)
{
    FUNCTION_MARKER(0x80066f60u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x8011011cu;
#else
    const uint32 address=0x80116780u;
#endif
    uint32 previous=*SF_DRAFT_PTR(volatile uint32,address);
    *SF_DRAFT_PTR(volatile uint32,address)=(uint32)callback_word;
    return (sint32)previous;
}

sint32 sf_NPCSetInteractExitedRangeCallback(sint32 callback_word)
{
    FUNCTION_MARKER(0x80066f70u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x80110120u;
#else
    const uint32 address=0x80116784u;
#endif
    uint32 previous=*SF_DRAFT_PTR(volatile uint32,address);
    *SF_DRAFT_PTR(volatile uint32,address)=(uint32)callback_word;
    return (sint32)previous;
}

sint32 sf_NPCSetInteractOtherCallback(sint32 callback_word)
{
    FUNCTION_MARKER(0x80066f80u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 address=0x80110124u;
#else
    const uint32 address=0x80116788u;
#endif
    uint32 previous=*SF_DRAFT_PTR(volatile uint32,address);
    *SF_DRAFT_PTR(volatile uint32,address)=(uint32)callback_word;
    return (sint32)previous;
}

sint32 sf_NPCInitData(void)
{
    FUNCTION_MARKER(0x80056548u,"SCUS_942.40");
    sf_NPCCombatModeCallback(0);
    sf_NPCSetCopDeactivateCallback(0);
    sf_NPCSetInteractEnteredRangeCallback(0);
    sf_NPCSetInteractExitedRangeCallback(0);
    return sf_NPCSetInteractOtherCallback(0);
}

/* sub_8005EC90: direct original assertion filename/line ownership of
 * s/npc.c; moved unchanged from game_batch26.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_8005EC90(sint32 a1)
{
    sint32 result;
    uint32 identity, spawn, offset, row, actor, state, first, second, third;
    uint8 flags;
    FUNCTION_MARKER(0x8005EC90u, "SCUS_942.40");
    result = r_s16(SF_DRAFT_GP + 3164u);
    identity = SF_DRAFT_PTR(uint32, (uint32)a1)[2];
    if (result < 0)
        w_u16(SF_DRAFT_GP + 3164u, (uint16)identity);
    spawn = r_u32(SF_ADDR_generatorInfo);
    if (spawn)
    {
        offset = 76u * identity;
        row = r_u32(SF_ADDR_gameObjectsInfo) + offset;
        w_u32(row + 44u, 0u);
        first = r_u8(r_u32(spawn + 12u));
        w_u32(row, first);
        first = r_u32(0x8001390Cu);
        second = r_u32(0x80013910u);
        third = r_u32(0x80013914u);
        w_u32(row + 4u, first);
        w_u32(row + 8u, second);
        w_u32(row + 12u, third);
        first = r_u32(0x80013918u);
        second = r_u32(0x8001391Cu);
        third = r_u32(0x80013920u);
        w_u32(row + 16u, first);
        w_u32(row + 20u, second);
        w_u32(row + 24u, third);
        first = r_u32(0x80013924u);
        second = r_u32(0x80013928u);
        w_u32(row + 28u, first);
        w_u32(row + 32u, second);
        sf_draft_call(0x8014C94Cu, 2u, (const uint32[]){(uint32)(sint32)(sint16)identity, 0x80127DC0u});
        actor = r_u32(r_u32(SF_ADDR_gameObjectsInfo) + offset + 52u);
        if (!r_u32(actor + 8u))
            sf_EGSDebugAssert(1, 0, 0x80116000u, 4443);
        state = sf_EGSMemMalloc(88);
        if (!state)
            sf_EGSDebugAssert(1, 0, 0x80116000u, 4445);
        flags = r_u8(actor + 32u);
        w_u8(actor + 33u, 0u);
        w_u32(actor + 28u, state);
        w_u8(actor + 32u, flags | 0x40u);
        sf_PlayerCASInit((sint32)actor, 0);
        result = 32;
        w_u32(state + 32u, 32u);
    }
    w_u32(SF_DRAFT_GP + 2916u, 0u);
    return result;
}
