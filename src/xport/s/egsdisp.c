/* Confirmed original relative path: s/egsdisp.c.
 * Individual entries below have direct compiled assertion ownership.
 * Bodies are authored port drafts; original source text has not survived. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* sub_800CB118: direct original assertion filename/line ownership of
 * s/egsdisp.c; moved unchanged from game_batch45.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_800CB118(sint32 a1)
{
    FUNCTION_MARKER(0x800CB118u, "SCUS_942.40");
    _DWORD *v2 = SF_DRAFT_PTR(_DWORD, SF_DRAFT_GP);
    signed int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    _DWORD *i;

    sf_DrawSync(0);
    v3 = (a1 + 8) & 0xFFFFFFF8;
    v4 = v3 >> 1;
    if ((sint32)v2[527] < v3 >> 1)
        sf_EGSDebugAssert(1, 0, 0x800138A4u, 2107);
    if (v2[529])
        sf_EGSDebugAssert(1, 0, 0x800138A4u, 2108);
    v5 = v2[527];
    v6 = v2[788];
    v7 = v2[528];
    v8 = 0;
    v2[529] = v4;
    v9 = v5 - v4;
    v10 = v6 + v9;
    v2[528] = v7 - v4;
    v2[527] = v9;
    (*SF_DRAFT_PTR(uint32, 0x801168BCu)) = v10;
    for (i = SF_DRAFT_PTR(_DWORD, (v10 + v9)); v8 < v3 >> 2; ++i)
    {
        *i = 0;
        ++v8;
    }
    return v10 + v9;
}

/* sub_800CBA34: direct original assertion filename/line ownership of
 * s/egsdisp.c; moved unchanged from game_batch26.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_800CBA34(uint32 a1, sint32 a2)
{
    uint32 queue, index, offset, slot, occupant, binding, target;
    sint32 count;
    FUNCTION_MARKER(0x800CBA34u, "SCUS_942.40");
    queue = r_u32(r_u32(r_u32(a1 + 16u) + 32u) + 16u);
    if (queue == 0u)
        sf_EGSDebugAssert(1, 0, 0x800138A4u, 2485);
    count = r_s32(queue);
    if (count > 0)
    {
        index = 0u;
        offset = 0u;
        do
        {
            occupant = r_u32(r_u32(queue + 4u) + offset);
            if (occupant != 0u)
            {
                uint32 identity = r_u16(occupant + 20u) & 0x3ffu;
                if (((uint32)sub_80016A14(identity) & 0xffu) == 0u)
                    w_u32(r_u32(queue + 4u) + offset, 0u);
            }
            ++index;
            count = r_s32(queue);
            offset += 60u;
        } while ((sint32)index < count);
        count = r_s32(queue);
    }
    if (count > 0)
    {
        index = 0u;
        offset = 0u;
        do
        {
            slot = r_u32(queue + 4u) + offset;
            occupant = r_u32(slot);
            if (a2 != 0)
            {
                if (occupant == 0u)
                {
                    binding = r_u32(slot + 4u);
                    w_u32(slot, a1);
                    w_u32(a1 + 24u, binding);
                    target = r_u32(slot + 8u);
                    w_u32(a1 + 36u, target);
                    binding = r_u32(slot + 4u);
                    w_u32(slot + 12u, 0u);
                    target = r_u32(a1 + 12u);
                    return sf_EGSFrameAddNode((sint32)r_u32(binding + 56u), (sint32)target);
                }
            }
            else if (occupant == a1)
            {
                w_u32(slot, 0u);
                w_u32(a1 + 24u, 0u);
                w_u32(a1 + 36u, 0u);
                return (sint32)occupant;
            }
            count = r_s32(queue);
            ++index;
            offset += 60u;
        } while ((sint32)index < count);
    }
    return (sint32)sf_native_assertion_result(1, 0u, 0x800138A4u, 2518);
}
