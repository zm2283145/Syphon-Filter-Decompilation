/* Confirmed original relative path: s/terrain.c.
 * Individual entries below have direct compiled assertion ownership.
 * Bodies are authored port drafts; original source text has not survived. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* sub_80080494: direct original assertion filename/line ownership of
 * s/terrain.c; moved unchanged from game_batch45.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_80080494(sint32 a1)
{
    FUNCTION_MARKER(0x80080494u, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    _DWORD *v2;
    int v3;
    uint8 *v4;
    unsigned int v5;
    int v6;
    bool v7;
    int v8;
    char *v9;

    v2 = SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v1 + 3372)) + 60 * a1));
    v3 = *v2;
    v4 = SF_DRAFT_PTR(uint8, v2[1]);
    v5 = *((_DWORD *)v4 + 34);
    *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (*v2 + 16)) + 32)) = sf_draft_guest_address(v4);
    v6 = *v4 >> 4;
    v7 = v6 < *SF_DRAFT_PTR(__int16, (v1 + 1026));
    *((_WORD *)v4 + 1) = a1;
    if (!v7)
        sf_EGSDebugAssert(1, 0, 0x80012350u, 345);
    v8 = 0;
    v9 = SF_DRAFT_PTR(char, 0x80127CA8u + 32u * (uint32)v6);
    do
    {
        if ((v5 & 1) != 0 && !*v9)
            sf_StreamVramPage(v8, v6);
        ++v9;
        ++v8;
        v5 >>= 1;
    } while (v8 < 32);
    return sf_GSAddAnim((uint32)v3);
}

/* sub_80080674: direct original assertion filename/line ownership of
 * s/terrain.c; moved unchanged from game_batch48.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_80080674(sint32 a1)
{
    FUNCTION_MARKER(0x80080674u, "SCUS_942.40");
    _DWORD *v1 = SF_DRAFT_PTR(_DWORD, SF_DRAFT_GP);
    int result;
    int v4;
    int v5;
    int v6;
    int v7;

    result = v1[826];
    v4 = 0;
    if (result > 0)
    {
        v5 = 0;
        do
        {
            v6 = v5 + v1[905];
            if (*SF_DRAFT_PTR(_DWORD, (v6 + 12)) == a1)
            {
                if (*SF_DRAFT_PTR(int, (v6 + 16)) >= 0)
                    sf_EGSDebugAssert(1, 0, 0x80012350u, 387);
                v7 = v5 + v1[905];
                if (*SF_DRAFT_PTR(_DWORD, (v7 + 16)) == 1)
                    --v1[890];
                *SF_DRAFT_PTR(_DWORD, (v7 + 16)) = 0;
            }
            result = ++v4 < (sint32)v1[826];
            v5 += 20;
        } while (v4 < (sint32)v1[826]);
    }
    return result;
}

/* sub_80081790: direct original assertion filename/line ownership of
 * s/terrain.c; moved unchanged from game_batch29.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_80081790(sint32 a1, sint8 a2)
{
    uint32 object, slot, count, index, fresh_count;
    sint32 stored_index;
    FUNCTION_MARKER(0x80081790u, "SCUS_942.40");
    object = r_u32(r_u32(SF_ADDR_gameObjectsInfo) + 76u * (uint32)a1 + 52u);
    if ((uint8)a2 == 0u && (r_u8(object + 35u) & 1u) != 0u)
        return 1;
    count = r_u32(0x8011606Cu);
    if ((sint32)count > 0)
    {
        index = 0u;
        do
        {
            slot = 0x8012FD70u + 4u * index;
            stored_index = r_s16(slot);
            ++index;
            if (stored_index == a1)
            {
                w_u8(slot + 2u, (uint8)a2);
                return stored_index;
            }
        } while ((sint32)index < r_s32(0x8011606Cu));
        count = r_u32(0x8011606Cu);
    }
    slot = 0x8012FD70u + 4u * count;
    w_u32(0x8011606Cu, count + 1u);
    w_u8(slot + 2u, (uint8)a2);
    fresh_count = r_u32(0x8011606Cu);
    w_u16(slot, (uint16)a1);
    if (fresh_count == 125u)
    {
        return (sint32)sf_native_assertion_result(1, 0u, 0x80012350u, 919);
    }
    return 125;
}
