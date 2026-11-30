/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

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
void sub_80016DA0(uint32 entity);

uint32 sf_InterfaceCountdownAbort();
uint32 sub_8004027C();
uint32 sf_ChangeClearRCnt();
sint32 sf_rsin(sint32 angle);
uint32 sub_800EA904(sint32 value);
uint32 sub_800EAC44();
uint32 sf_SysEnqIntRP();
uint32 sf_SysDeqIntRP();

/* EGSDeviceCounterUnsetPeriodicCallback: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch31.c; upstream implementation remains unverified. */
sint32 sf_EGSDeviceCounterUnsetPeriodicCallback(sint32 a1)
{
    FUNCTION_MARKER(0x800D89D8u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int result;
    int v3;
    char v4;
    int v5;

    if (!a1)
        return 1;
    v3 = *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3128));
    v4 = *SF_DRAFT_PTR(_BYTE, (SF_DRAFT_GP + 3132));
    *SF_DRAFT_PTR(_BYTE, (SF_DRAFT_GP + 3132)) = 1;
    v5 = 0;
    if (!v3)
        goto LABEL_7;
    do
    {
        if (v3 == a1)
            break;
        v5 = v3;
        v3 = *SF_DRAFT_PTR(_DWORD, (v3 + 12));
    } while (v3);
    if (v3)
    {
        if (v5)
            *SF_DRAFT_PTR(_DWORD, (v5 + 12)) = *SF_DRAFT_PTR(_DWORD, (v3 + 12));
        else
            *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3128)) = *SF_DRAFT_PTR(_DWORD, (v3 + 12));
        result = 0;
        *SF_DRAFT_PTR(_DWORD, (v3 + 4)) = -892679478;
        *SF_DRAFT_PTR(_BYTE, (SF_DRAFT_GP + 3132)) = v4;
    }
    else
    {
    LABEL_7:
        *SF_DRAFT_PTR(_BYTE, (SF_DRAFT_GP + 3132)) = v4;
        return 1;
    }
    return result;
}

/* EGSDeviceCounterSetPeriodicCallback: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch32.c; upstream implementation remains unverified. */
sint32 sf_EGSDeviceCounterSetPeriodicCallback(sint32 a1, sint32 a2, uint32 a3)
{
    uint8 previous;
    uint32 node;
    uint32 head;
    FUNCTION_MARKER(0x800D8930u, "SCUS_942.40");
    previous = r_u8(SF_DRAFT_GP + 0xC3Cu);
    if (a1 == 0 || a2 == 0)
        return 1;
    w_u8(SF_DRAFT_GP + 0xC3Cu, 1u);
    node = sub_800D7614();
    if (node == 0u || node == 0xFFFFFFFFu)
    {
        w_u8(SF_DRAFT_GP + 0xC3Cu, previous);
        return 3;
    }
    head = r_u32(SF_DRAFT_GP + 0xC38u);
    w_u32(node, (uint32)a1);
    w_u32(node + 4u, (uint32)a2);
    w_u32(node + 8u, (uint32)a2);
    w_u32(SF_DRAFT_GP + 0xC38u, node);
    w_u32(node + 12u, head);
    *SF_DRAFT_PTR(uint32, a3) = node;
    w_u8(SF_DRAFT_GP + 0xC3Cu, previous);
    return 0;
}

/* EGSDeviceGraphicsSetColorMode: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch34.c; upstream implementation remains unverified. */
sint32 sf_EGSDeviceGraphicsSetColorMode(uint32 a1)
{
    FUNCTION_MARKER(0x800D79E8u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    return sub_800D7854((*SF_DRAFT_PTR(__int16, (SF_DRAFT_GP + 3112))), (*SF_DRAFT_PTR(__int16, (SF_DRAFT_GP + 3116))), a1);
}

/* Reconstructed ordered halfword getter; see reconstruction_batch22.json.
 * Existing egsdev.c ownership remains name-prefix inference. */
uint32 sf_EGSDeviceGraphicsGetResolution(uint16 *width_output,uint16 *height_output)
{
    FUNCTION_MARKER(0x800D7A4Cu,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 width=0x80110208u,height=0x8011020cu;
#else
    const uint32 width=0x80116890u,height=0x80116894u;
#endif
    *(volatile uint16 *)width_output=*SF_DRAFT_PTR(volatile uint16,width);
    *(volatile uint16 *)height_output=*SF_DRAFT_PTR(volatile uint16,height);
    return 0;
}
