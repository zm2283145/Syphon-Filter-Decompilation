/* Confirmed original relative path: s/stream.c.
 * Individual entries below have direct compiled assertion ownership.
 * Bodies are authored port drafts; original source text has not survived. */
#include "symbol_addresses.h"
#include "game_draft.h"

/* sub_800823B0: direct original assertion filename/line ownership of
 * s/stream.c; moved unchanged from game_batch28.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
uint32 sub_800823B0(sint32 a1, sint32 a2, sint32 a3, uint32 a4, sint32 a9, sint32 a10)
{
    uint32 node;
    uint32 predecessor = 0u;
    uint32 request = 0u;
    uint32 index;
    FUNCTION_MARKER(0x800823B0u, "SCUS_942.40");
    node = r_u32(SF_DRAFT_GP + (r_u32(SF_ADDR_gSystemState) != 0u ? 3796u : 3488u));
    while (node != 0u)
    {
        uint32 payload = r_u32(node);
        predecessor = node;
        if (r_u32(payload) == (uint32)a1 && r_u32(payload + 24u) == (uint32)a10)
            return 0u;
        node = r_u32(predecessor + 8u);
    }
    for (index = 0u; index < 30u; ++index)
    {
        if (r_u32(0x8012BD44u + 36u * index) != 0u)
        {
            request = 0x8012BD28u + 36u * index;
            w_u32(request, (uint32)a1);
            w_u32(request + 4u, (uint32)a2);
            w_u32(request + 8u, (uint32)a3);
            w_u32(request + 24u, (uint32)a10);
            w_u32(request + 16u, (uint32)a9);
            w_u32(request + 20u, 0u);
            w_u32(request + 28u, 0u);
            w_u8(request + 12u, (uint8)a4);
            break;
        }
    }
    if (request == 0u)
        sf_EGSDebugAssert(1, 0, 0x8001236Cu, 108);
    {
        uint32 head = r_u32(SF_ADDR_gSystemState) != 0u ? SF_ADDR_gStreamReqListPause : SF_ADDR_gStreamReqListRun;
        sf_EGSListAddToEnd(head, predecessor, request);
    }
    if (r_u8(request + 12u) != 0u)
        sub_8008294C(0);
    return request;
}

/* sub_8008294C: direct original assertion filename/line ownership of
 * s/stream.c; moved unchanged from game_batch24.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
uint32 sub_8008294C(unsigned __int8 a1)
{
    FUNCTION_MARKER(0x8008294Cu, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    int v2;
    uint8 v4;
    int result;
    int *v6;
    int v7 = SF_DRAFT_GP;
    int v8 = SF_DRAFT_GP;
    int v9;
    int v10 = SF_DRAFT_GP;
    __int16 v11;
    char v12;
    int v13;
    int v14 = SF_DRAFT_GP;
    uint32 callback;
    int *v16;
    bool v17;
    int *v18;
    int v19;
    int v20;
    int v21 = SF_DRAFT_GP;
    unsigned int v22;
    __int16 v23;
    int v24;
    int v25;
    int *v26;
    int v27;
    char v28[8];

    v2 = (*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState));
    v4 = 1;
    result = (*SF_DRAFT_PTR(uint16, 0x8012D97Au)) & 1;
    if (((*SF_DRAFT_PTR(uint16, 0x8012D97Au)) & 1) != 0)
        return result;
    if ((*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState)) != *SF_DRAFT_PTR(_DWORD, (v1 + 1092)))
    {
        sf_CdControlF(9, 0);
        if (!v2)
            sf_FlushStreamReqList(SF_ADDR_gStreamReqListPause);
        *SF_DRAFT_PTR(_DWORD, (v1 + 1076)) = 0;
        *SF_DRAFT_PTR(_BYTE, (v1 + 1080)) = 0;
        *SF_DRAFT_PTR(_DWORD, (v1 + 1092)) = (*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState));
    }
    v6 = SF_DRAFT_PTR(int, r_u32((v1 + 1076)));
    if (v6)
    {
        result = *v6;
        if (!result)
        {
        LABEL_8:
            *SF_DRAFT_PTR(_DWORD, (v1 + 1076)) = 0;
            return result;
        }
    }
    if (!*SF_DRAFT_PTR(_BYTE, (v1 + 1080)) && (*SF_DRAFT_PTR(uint32, SF_ADDR_gSniperMode)) != 2)
    {
        *SF_DRAFT_PTR(_DWORD, (v1 + 1088)) = 0;
        while (1)
        {
            if (*SF_DRAFT_PTR(_DWORD, (v1 + 1076)))
            {
                result = sf_CdReadSync(1, 0x80116AB8u);
                v13 = *SF_DRAFT_PTR(_DWORD, r_u32((v1 + 1076)));
                if (!v13)
                    goto LABEL_8;
                if (result)
                {
                    if (result < 0)
                        goto LABEL_8;
                    result = v4;
                    if (!*SF_DRAFT_PTR(_BYTE, (v13 + 12)))
                        return result;
                    goto LABEL_55;
                }
                LOBYTE((*SF_DRAFT_PTR(uint32, 0x8010D024u))) = 0;
                sf_CdControlF(9, 0);
                if (*SF_DRAFT_PTR(_DWORD, (v13 + 4)) != *SF_DRAFT_PTR(_DWORD, (v14 + 1084)))
                {
                    v16 = SF_DRAFT_PTR(int, SF_ADDR_gStreamReqListPause);
                    *SF_DRAFT_PTR(_BYTE, (v13 + 12)) = 0;
                    v17 = (*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState)) != 0;
                    *SF_DRAFT_PTR(_DWORD, (v13 + 28)) = -1;
                    if (!v17)
                        v16 = SF_DRAFT_PTR(uint32, SF_ADDR_gStreamReqListRun);
                    result = sf_list_remove_check_stream_requests(sf_draft_guest_address(v16), r_u32(SF_DRAFT_GP + 1076u));
                    goto LABEL_8;
                }
                callback = r_u32((uint32)v13 + 16u);
                if (callback != 0u)
                {
                    uint32 argument = (uint32)v13;
                    sf_draft_call(callback, 1u, &argument);
                }
                v18 = SF_DRAFT_PTR(int, SF_ADDR_gStreamReqListPause);
                if (!(*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState)))
                    v18 = SF_DRAFT_PTR(uint32, SF_ADDR_gStreamReqListRun);
                sf_EGSListRemove(sf_draft_guest_address(v18), r_u32(SF_DRAFT_GP + 1076u));
                *SF_DRAFT_PTR(_DWORD, (v1 + 1076)) = 0;
                *SF_DRAFT_PTR(_DWORD, (v13 + 28)) = -1;
                *SF_DRAFT_PTR(_BYTE, (v13 + 12)) = 0;
                v19 = *SF_DRAFT_PTR(_DWORD, (v1 + 1076));
                if (v19)
                {
                    result = r_u8(r_u32((uint32)v19) + 12u);
                    if (!result)
                        return result;
                }
            }
            if ((*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState)))
            {
                result = a1;
                if (!*SF_DRAFT_PTR(_DWORD, (v1 + 3796)))
                    return result;
            }
            else
            {
                result = a1;
                if (!*SF_DRAFT_PTR(_DWORD, (v1 + 3488)))
                    return result;
            }
            if (result)
                return result;
            v20 = sf_CdSync(1, 0x80116AB8u);
            LOBYTE((*SF_DRAFT_PTR(uint32, 0x8010D024u))) = 0;
            if (!v20)
            {
                if (!*SF_DRAFT_PTR(_DWORD, (v21 + 1072)))
                {
                    v9 = sf_VSync(-1);
                    *SF_DRAFT_PTR(_DWORD, (v10 + 1072)) = (uint32)v9 + 120u;
                    result = *SF_DRAFT_PTR(_DWORD, (v10 + 1104));
                    v11 = *SF_DRAFT_PTR(_WORD, (v10 + 1108));
                    v12 = *SF_DRAFT_PTR(_BYTE, (v10 + 1110));
                    (*SF_DRAFT_PTR(uint32, 0x8010D024u)) = result;
                    (*SF_DRAFT_PTR(uint16, 0x8010D028u)) = v11;
                    (*SF_DRAFT_PTR(uint8, 0x8010D02Au)) = v12;
                    return result;
                }
                v22 = sf_VSync(-1);
                result = v22 < *SF_DRAFT_PTR(_DWORD, (v21 + 1072));
                v20 = 5;
                if (result)
                    return result;
            }
            if (v20 == 5)
            {
                uint32 message = r_u32(SF_DRAFT_GP + 1112u);
                v23 = *SF_DRAFT_PTR(_WORD, (v21 + 1116));
                (*SF_DRAFT_PTR(uint32, 0x8010D024u)) = message;
                (*SF_DRAFT_PTR(uint16, 0x8010D028u)) = v23;
                sf_CdControlF(9, 0);
            }
            v24 = *SF_DRAFT_PTR(_DWORD, (v21 + 1076));
            *SF_DRAFT_PTR(_DWORD, (v21 + 1072)) = 0;
            if (!v24)
            {
                v25 = (*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState)) ? *SF_DRAFT_PTR(_DWORD, (v21 + 3796)) : *SF_DRAFT_PTR(_DWORD, (v21 + 3488));
                *SF_DRAFT_PTR(_DWORD, (v21 + 1076)) = v25;
                if (!v25)
                    sf_EGSDebugAssert(1, 0, 0x8001236Cu, 489);
            }
            v26 = SF_DRAFT_PTR(int, r_u32((v21 + 1076)));
            v27 = *v26;
            sf_CdIntToPos(*SF_DRAFT_PTR(_DWORD, (*v26 + 4)), sf_draft_guest_address(v28));
            sf_CdControl(2, sf_draft_guest_address(v28), 0);
            sf_CdRead(*SF_DRAFT_PTR(_DWORD, (v27 + 8)), *SF_DRAFT_PTR(_DWORD, v27), 128);
            *SF_DRAFT_PTR(_DWORD, (v1 + 1084)) = *SF_DRAFT_PTR(_DWORD, (v27 + 4));
            result = v4;
            if (!*SF_DRAFT_PTR(_BYTE, (v27 + 12)))
            {
                v4 = 0;
                result = 0;
            }
        LABEL_55:
            if (!result)
                return result;
        }
    }
    if ((*SF_DRAFT_PTR(uint32, SF_ADDR_gSystemState)))
    {
        result = *SF_DRAFT_PTR(_DWORD, (v1 + 3796));
        if (!result)
            return result;
    }
    else
    {
        result = *SF_DRAFT_PTR(_DWORD, (v1 + 3488));
        if (!result)
            return result;
    }
    result = (uint8)(*SF_DRAFT_PTR(uint8, 0x80116944u));
    if (!(*SF_DRAFT_PTR(uint8, 0x80116944u)))
    {
        sub_800EC924(sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8010D024u)), sf_draft_guest_address("WAIT %d"), (*SF_DRAFT_PTR(int, (v1 + 1088)) >> 3) + 1);
        result = (sint32)(r_u32(SF_DRAFT_GP + 1088u) + 1u);
        *SF_DRAFT_PTR(_DWORD, (v7 + 1088)) = result;
        if (result == 61)
        {
            result = sub_8006C7CC();
            *SF_DRAFT_PTR(_DWORD, (v8 + 1088)) = 0;
        }
    }
    return result;
}
