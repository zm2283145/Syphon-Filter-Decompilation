/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

#include "game_draft.h"
__declspec(noreturn) void sf_draft_unbound_stack_field(uint32 function, uint32 offset);
uint32 sf_gte_read_data(uint32 index);
uint32 sub_80017DD4();
uint32 sub_80017E18();
uint32 sub_80080750();
void sub_800C78C8(void);
void EGSDeviceVibrateStopInterrupt(uint32 index);

void sf_draft_missing_gte_800D5680_1(sint32 *output1, sint32 *output2, sint32 *output3);
/* TODO Resolve external dependency signatures */
uint32 sub_80017EA4(void);
uint32 sf_ObjectDoQuip(sint32 entity);
sint32 sub_800E4C84(sint32 mode);
uint32 sf_CdIntToPos();
uint32 sub_800EF304();
uint32 sf_SsSeqOpen();
sint32 sub_800F9F40(uint32 voice, sint32 left, sint32 right);

#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern sint32 sf_ClearImage(uint32 rectangle, uint8 red, uint8 green, uint8 blue);
extern uint32 sf_GsGetTimInfo(uint32 data, uint32 descriptor);

extern uint32 sf_CdControlB(uint8 command, uint32 parameter, uint32 result);
extern sint32 sf_SsVabTransCompleted(sint16 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8004532Cu 0x8004532c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

/* CASRequestAction: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch28.c; upstream implementation remains unverified. */
sint32 sf_CASRequestAction(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80028F3Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v3;
    int result;
    unsigned int v5;
    int v6;

    v3 = *SF_DRAFT_PTR(_DWORD, (76 * a1 + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo)) + 52));
    result = *SF_DRAFT_PTR(_DWORD, (v3 + 16));
    if (a2)
    {
        v5 = *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2508));
        if (v5 && *SF_DRAFT_PTR(__int16, (SF_DRAFT_GP + 2504)) == *SF_DRAFT_PTR(__int16, (v3 + 2)))
        {
            v6 = *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2512));
            result = v5 < (*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemTick)) - v6;
            if (v5 < (*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemTick)) - v6)
            {
                *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2508)) = 0;
                *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2512)) = 0;
            }
        }
        else
        {
            result = (uint8)sub_80028F04(r_u32(result + 12), a2);
            if (result)
            {
                result = (uint8)sf_EGSListFind(sf_draft_guest_address(&(*SF_DRAFT_PTR(uint32, 0x80115E40u))), 0, v3);
                if (!result)
                    return sf_EGSListAdd(0x80115E40u, v3);
            }
        }
    }
    return result;
}

/* CASProcess: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch32.c; upstream implementation remains unverified. */
void sf_CASProcess(void)
{
    FUNCTION_MARKER(0x80029D88u, "SCUS_942.40");
    uint32 node = r_u32(0x80115E40u);
    while (node)
    {
        uint32 original_node = node;
        uint32 entity = r_u32(node);
        uint32 state = r_u32(entity + 16u);
        uint32 payload;
        node = r_u32(original_node + 8u);
        payload = r_u32(state + 12u);
        sf_EGSListRemove(0x80115E40u, original_node);
        if (r_s16(entity + 2u) != r_s32(SF_ADDR_gPlayerOffset))
        {
            uint32 flags = r_u32(r_u32(entity + 28u) + 32u);
            if (!(flags & 0x200u))
                continue;
        }
        sub_800297A8((sint32)entity);
        sub_80029CC4(payload);
        sub_80029924((sint32)entity, 0x8010B5D0u);
    }
}

/* CASReset: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch32.c; upstream implementation remains unverified. */
sint32 sf_CASReset(sint32 a1)
{
    FUNCTION_MARKER(0x80028A98u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int v1;
    int v2;
    int v3;
    int v4;
    int result;
    v1 = *SF_DRAFT_PTR(_DWORD, (76 * a1 + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo)) + 52));
    v2 = *SF_DRAFT_PTR(_DWORD, (v1 + 16));
    v3 = 0;
    v4 = *SF_DRAFT_PTR(_DWORD, (v2 + 12));
    *SF_DRAFT_PTR(_DWORD, (v4 + 8)) = -1;
    *SF_DRAFT_PTR(_WORD, (v4 + 108)) = 0;
    do
    {
        *SF_DRAFT_PTR(_DWORD, (v4 + 12)) = 255;
        *SF_DRAFT_PTR(_DWORD, (v4 + 24)) = 0;
        ++v3;
        v4 += 4;
    } while (v3 < 3);
    *SF_DRAFT_PTR(_BYTE, (v2 + 8)) = 1;
    *SF_DRAFT_PTR(_BYTE, (v2 + 9)) = 2;
    *SF_DRAFT_PTR(_DWORD, *SF_DRAFT_PTR(uint32, (v1 + 16))) = 0;
    result = *SF_DRAFT_PTR(_DWORD, (v1 + 16));
    *SF_DRAFT_PTR(_DWORD, (result + 4)) = 0;
    return result;
}

/* CASGetAnimSequence: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch54.c; upstream implementation remains unverified. */
uint32 sf_CASGetAnimSequence(sint32 a1, sint32 a2, sint32 a3)
{
    uint32 table, index = 0u, descriptor;
    sint32 type, variant;
    FUNCTION_MARKER(0x800282C4u, "SCUS_942.40");
    table = r_u32((uint32)a1 + 24u);
    if (!table)
        return 0x8010B67Cu;
    for (;;)
    {
        descriptor = table + 24u * index;
        type = r_s16(descriptor);
        if (type <= 0)
            return descriptor;
        if (type == a2)
        {
            variant = r_s16(descriptor + 2u);
            if (!variant || variant == a3)
                return descriptor;
        }
        ++index;
    }
}

/* sub_800288BC: direct original assertion filename/line ownership of
 * s/cas.c; moved unchanged from game_batch25.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_800288BC(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    FUNCTION_MARKER(0x800288BCu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v4;
    int v7;
    int v8;
    uint32 v9;
    uint32 v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int result;

    v4 = a2;
    v7 = 0;
    v8 = *SF_DRAFT_PTR(_DWORD, (76u * (uint32)a1 + r_u32(SF_ADDR_gameObjectsInfo) + 52u));
    do
    {
        v9 = 0;
        v10 = r_u32((uint32)a2 + 24u);
        while (1)
        {
            v11 = r_s16(v10);
            v10 += 24u;
            if (v11 < 0)
                break;
            ++v9;
        }
        *SF_DRAFT_PTR(_WORD, (a2 + 42)) = v9;
        ++v7;
        a2 = (sint32)((uint32)a2 + 44u);
    } while (v7 < 108);
    v12 = sf_EGSMemMalloc(24);
    if (!v12)
        sf_EGSDebugAssert(1, 0, 0x80115E44u, 615);
    v13 = sf_EGSMemMalloc(172);
    if (!v13)
        sf_EGSDebugAssert(1, 0, 0x80115E44u, 619);
    v14 = sf_EGSMemMalloc((uint32)a4 * 4u);
    *SF_DRAFT_PTR(_DWORD, (v13 + 4)) = v14;
    if (!v14)
        sf_EGSDebugAssert(1, 0, 0x80115E44u, 622);
    v15 = 0;
    v16 = v13;
    *SF_DRAFT_PTR(_BYTE, v13) = 0;
    *SF_DRAFT_PTR(_BYTE, (v13 + 1)) = a4;
    *SF_DRAFT_PTR(_DWORD, (v13 + 8)) = -1;
    *SF_DRAFT_PTR(_WORD, (v13 + 108)) = 0;
    do
    {
        *SF_DRAFT_PTR(_DWORD, (v16 + 12)) = 255;
        *SF_DRAFT_PTR(_DWORD, (v16 + 24)) = 0;
        ++v15;
        v16 += 4;
    } while (v15 < 3);
    *SF_DRAFT_PTR(_BYTE, (v12 + 8)) = 1;
    *SF_DRAFT_PTR(_BYTE, (v12 + 9)) = 1;
    *SF_DRAFT_PTR(_DWORD, (v12 + 12)) = v13;
    *SF_DRAFT_PTR(_DWORD, (v12 + 16)) = v4;
    *SF_DRAFT_PTR(_DWORD, (v12 + 20)) = a3;
    *SF_DRAFT_PTR(_DWORD, (v8 + 16)) = v12;
    *SF_DRAFT_PTR(_DWORD, v12) = 0;
    *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v8 + 16)) + 4)) = 0;
    result = 20;
    if (!(*SF_DRAFT_PTR(uint32, 0x8010B5D4u)))
    {
        (*SF_DRAFT_PTR(uint8, 0x8010B5D0u)) = 0;
        (*SF_DRAFT_PTR(uint8, 0x8010B5D1u)) = 20;
        result = sf_EGSMemMalloc(172);
        (*SF_DRAFT_PTR(uint32, 0x8010B5D4u)) = result;
        if (!result)
        {
            sf_EGSDebugAssert(1, 0, 0x80115E44u, 663);
            /* TODO Resolve incidental return if the fatal handler returns */
            abort();
        }
    }
    return result;
}
