/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

uint32 sf_native_clear_sequence(uint32 initial_result);
void sub_8005FCC8(void);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
#include <stdio.h>
#include <stdlib.h>

#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80019550(uint32 object, uint32 output);
extern uint32 sub_80019580();
extern uint32 sub_8004AC64();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800164ACu 0x800164ac
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
__declspec(noreturn) void sf_draft_unbound_stack_field(uint32 function, uint32 offset);
uint32 sf_gte_read_data(uint32 index);
uint32 sub_80017DD4();
uint32 sub_80017E18();
uint32 sub_80080750();
void sub_800C78C8(void);
void sub_800D85A8(uint32 index);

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
sint32 sf_native_cd_get_sector(uint32 destination, uint32 words);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sf_DrawOTag();
extern uint32 sf_CD_getsector();
extern sint32 sf_SpuSetReverb(sint32 enabled);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800CA718u 0x800ca718
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_80086540(uint16 item, uint32 delay);

extern uint32 sf_memcpy();
extern uint32 sf_CdControlF();
extern sint32 sf_SpuClearReverbWorkArea(sint32 mode);
extern sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right);
extern sint32 sf_SsUtSetReverbType(sint16 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x800C5F18u 0x800c5f18
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

#include "game_draft.h"
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

void sf_draft_missing_gte_800D1898_1(sint32 *output1);
void sf_draft_missing_gte_800D1898_2(sint32 *output1);
void sf_draft_missing_gte_800D3CB4_1(sint32 input1, sint32 *output2);
/* TODO Resolve external dependency signatures */
void sub_80016DA0(uint32 entity);
uint32 sub_80018EF4();
uint32 sf_InterfaceCountdownAbort();
uint32 sub_8004027C();
uint32 sf_ChangeClearRCnt();
sint32 sf_rsin(sint32 angle);
uint32 sub_800EA904(sint32 value);
uint32 sub_800EAC44();
uint32 sf_SysEnqIntRP();
uint32 sf_SysDeqIntRP();

/* EGSHogOpenDirectoryOnly: relocation_edge_corroborated_candidate; file: direct_compiled_path_reference.
 * Moved from game_batch28.c; upstream implementation remains unverified. */
sint32 sf_EGSHogOpenDirectoryOnly(sint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800DF99Cu, "SCUS_942.40");
    /* Guest handle stays numeric across file services */
    int *a3_view = SF_DRAFT_PTR(int, a3);
    int v5;
    int result;
    bool v7; // dc
    int v8;
    sint32 v9;
    uint32 v10;
    unsigned int v11;

    v5 = sf_EGSMemMalloc(2048);
    if (!v5)
        sf_EGSDebugAssert(1, 0, 0x800139E0u, 254);
    if (!a1)
        return 1;
    v7 = sf_EGSFileOpen(a1, sf_draft_guest_address(&v10)) != 0;
    result = 4;
    if (!v7)
    {
        if (sf_EGSFileRead((sint32)v10, v5, 0x800u, sf_draft_guest_address(&v11)))
            goto LABEL_14;
        v8 = *SF_DRAFT_PTR(_DWORD, (v5 + 16));
        v9 = v8 < 2049;
        if ((unsigned int)v8 < 0x800)
        {
            v8 = 2048;
            v9 = 1;
        }
        if (v9)
            goto LABEL_15;
        sf_EGSMemFree(v5);
        v5 = sf_EGSMemMalloc(v8);
        if (!v5)
            sf_EGSDebugAssert(1, 0, 0x800139E0u, 280);
        if (sf_EGSFileRewind((sint32)v10) || sf_EGSFileRead((sint32)v10, v5, v8, sf_draft_guest_address(&v11)))
        {
        LABEL_14:
            sf_EGSFileClose(sf_draft_guest_address(&v10));
            return 4;
        }
        else
        {
        LABEL_15:
            *a3_view = v5;
            sf_EGSFileClose(sf_draft_guest_address(&v10));
            return 0;
        }
    }
    return result;
}

/* EGSHogOpen_Common: relocation_edge_corroborated_candidate; file: direct_compiled_path_reference.
 * Moved from game_batch29.c; upstream implementation remains unverified. */
sint32 sf_EGSHogOpen_Common(sint32 a1, sint32 a2, uint32 a3, sint32 a4, sint32 a5)
{
    FUNCTION_MARKER(0x800DF83Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    uint32 *a3_view = SF_DRAFT_PTR(uint32, a3);
    unsigned int v9;
    unsigned int v12;
    int v13;
    int result;
    unsigned int v15;
    unsigned int v16;
    sint32 native_handle = a1;
    v9 = (uint32)a5;
    v12 = sf_EGSMemMalloc(8);
    *a3_view = sf_draft_guest_address(SF_DRAFT_PTR(int, v12));
    if (!v12)
        return 3;
    v13 = sf_EGSFileGetBufferSize(native_handle, sf_draft_guest_address(&v15));
    if (v13)
    {
        sf_EGSFileClose(sf_draft_guest_address(&native_handle));
        goto LABEL_14;
    }
    if (a4)
    {
        if (v9 < v15)
            sf_EGSDebugAssert(1, 0, sf_draft_guest_address(SF_DRAFT_PTR(char, 0x800139E0u)), 216);
        *SF_DRAFT_PTR(int, *a3_view) = a4;
        goto LABEL_10;
    }
    *SF_DRAFT_PTR(int, *a3_view) = sf_EGSMemMalloc(v15);
    if (!*SF_DRAFT_PTR(int, *a3_view))
        return 3;
LABEL_10:
    v13 = sf_EGSFileRead(native_handle, *SF_DRAFT_PTR(int, *a3_view), v15, sf_draft_guest_address(&v16));
    if (v13)
    {
        sf_EGSFileClose(sf_draft_guest_address(&native_handle));
    }
    else
    {
        v13 = sf_EGSFileClose(sf_draft_guest_address(&native_handle));
        result = 0;
        if (!v13)
            return result;
    }
    sf_EGSMemFree(*SF_DRAFT_PTR(int, *a3_view));
LABEL_14:
    sf_EGSMemFree((int)*a3_view);
    return v13;
}

/* EGSHogGetBlockByName: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch29.c; upstream implementation remains unverified. */
sint32 sf_EGSHogGetBlockByName(sint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800DFD64u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a3_view = SF_DRAFT_PTR(_DWORD, a3);
    int v6;
    int result;
    int v8;
    int v9;
    uint8 *v11;
    int v12;
    if (!a1)
        return 1;
    if (!*SF_DRAFT_PTR(_DWORD, a1))
        return 1;
    if (!a2)
        return 1;
    v6 = 0;
    if (!a3_view)
        return 1;
    v8 = 0;
    if (*SF_DRAFT_PTR(int, (*SF_DRAFT_PTR(_DWORD, a1) + 4)) <= 0)
        return 5;
    do
    {
        if (!sf_strcmp(a2, *SF_DRAFT_PTR(_DWORD, a1) + *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, a1) + 12)) + v6))
            break;
        v9 = *SF_DRAFT_PTR(_DWORD, a1) + *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, a1) + 12));
        if (*SF_DRAFT_PTR(uint8, (v9 + v6++)))
        {
            v11 = SF_DRAFT_PTR(uint8, (v6 + v9));
            do
            {
                v12 = *v11++;
                ++v6;
            } while (v12);
        }
        ++v8;
    } while (v8 < *SF_DRAFT_PTR(sint32, (*SF_DRAFT_PTR(_DWORD, a1) + 4)));
    result = 0;
    if (v8 >= *SF_DRAFT_PTR(sint32, (*SF_DRAFT_PTR(_DWORD, a1) + 4)))
        return 5;
    *a3_view = *SF_DRAFT_PTR(_DWORD, a1) + *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, a1) + 16)) + *SF_DRAFT_PTR(_DWORD, (4 * v8 + *SF_DRAFT_PTR(_DWORD, a1) + *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, a1) + 8))));
    return result;
}

/* EGSHogGetBlock: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch31.c; upstream implementation remains unverified. */
sint32 sf_EGSHogGetBlock(uint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800DFCF4u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    _DWORD *a3_view = SF_DRAFT_PTR(_DWORD, a3);
    int result;
    _DWORD *v4;

    result = 1;
    if (a1_view)
    {
        v4 = SF_DRAFT_PTR(_DWORD, *a1_view);
        if (*a1_view)
        {
            if (a3_view)
            {
                result = 14;
                if (a2 >= 0)
                {
                    result = 0;
                    if (a2 < (sint32)v4[1])
                        *a3_view = sf_draft_guest_address((char *)v4 + v4[4] + *(_DWORD *)((char *)&v4[a2] + v4[2]));
                    else
                        return 14;
                }
            }
        }
    }
    return result;
}

/* EGSHogClose: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch32.c; upstream implementation remains unverified. */
sint32 sf_EGSHogClose(uint32 a1)
{
    FUNCTION_MARKER(0x800DFC64u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    uint32 *a1_view = SF_DRAFT_PTR(uint32, a1);
    int result;
    int v3;
    if (!a1_view)
        return 1;
    result = 1;
    if (!*a1_view)
        return result;
    v3 = *SF_DRAFT_PTR(int, *a1_view);
    if (!v3)
        return 1;
    sf_EGSMemFree(v3);
    sf_EGSMemFree((int)*a1_view);
    result = 0;
    *a1_view = 0;
    return result;
}

/* EGSHogGetBlockName: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch48.c; upstream implementation remains unverified. */
sint32 sf_EGSHogGetBlockName(uint32 a1, sint32 a2, uint32 a3)
{
    int *native_a1 = SF_DRAFT_PTR(int, a1);
    _DWORD *native_a3 = SF_DRAFT_PTR(_DWORD, a3);
    FUNCTION_MARKER(0x800DFF9Cu, "SCUS_942.40");
    int v3;
    int result;
    int v5;
    int v6;
    uint8 *v7;
    int v8;
    uint8 *v9;
    int v10;

    if (!native_a1)
        return 1;
    v3 = *native_a1;
    result = 1;
    if (!*native_a1)
        return result;
    if (!native_a3)
        return 1;
    result = 14;
    if (a2 >= 0)
    {
        v5 = 0;
        if (a2 < *SF_DRAFT_PTR(sint32, (v3 + 4)))
        {
            v6 = 0;
            if (a2 > 0)
            {
                v7 = SF_DRAFT_PTR(uint8, (v3 + *SF_DRAFT_PTR(_DWORD, (v3 + 12))));
                do
                {
                    v8 = *v7++;
                    ++v6;
                    if (v8)
                    {
                        v9 = SF_DRAFT_PTR(uint8, (v6 + *native_a1 + *SF_DRAFT_PTR(_DWORD, (*native_a1 + 12))));
                        do
                        {
                            v10 = *v9++;
                            ++v7;
                            ++v6;
                        } while (v10);
                    }
                    ++v5;
                } while (v5 < a2);
            }
            result = 0;
            *native_a3 = *native_a1 + *SF_DRAFT_PTR(_DWORD, (*native_a1 + 12)) + v6;
        }
        else
        {
            return 14;
        }
    }
    return result;
}

/* EGSHogOpen: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch51.c; upstream implementation remains unverified. */
sint32 sf_EGSHogOpen(uint32 a1, sint32 a2, uint32 a3)
{
    int *native_a1 = SF_DRAFT_PTR(int, a1);
    uint32 *native_a3 = SF_DRAFT_PTR(uint32, a3);
    FUNCTION_MARKER(0x800DFB74u, "SCUS_942.40");
    int result;
    int var8[3];

    if (!native_a1 || native_a1 == SF_DRAFT_PTR(uint32, 0x80116624u) || !native_a3)
        return 1;
    result = sf_EGSFileOpen(sf_draft_guest_address(native_a1), sf_draft_guest_address(var8));
    if (!result)
        return sf_EGSHogOpen_Common(var8[0], a2, sf_draft_guest_address(native_a3), 0, 0);
    return result;
}

/* EGSHogGetBlockCount: exact_unique; file: name_prefix_inference.
 * Moved from game_batch60.c; upstream implementation remains unverified. */
sint32 sf_EGSHogGetBlockCount(uint32 a1)
{
    int *native_a1 = SF_DRAFT_PTR(int, a1);
    FUNCTION_MARKER(0x800DFCD0u, "SCUS_942.40");
    int result;
    int v2;

    result = 1;
    if (native_a1)
    {
        v2 = *native_a1;
        if (v2)
            return *SF_DRAFT_PTR(_DWORD, (v2 + 4));
    }
    return result;
}
