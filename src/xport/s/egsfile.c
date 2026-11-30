/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

sint32 sf_EGSFileGetFileSize(uint32 file, uint32 size)
{
    FUNCTION_MARKER(0x800DF11Cu, "SCUS_942.40");
    if (file == 0u || size == 0u)
        return 1;
    *SF_DRAFT_PTR(uint32, size) = *SF_DRAFT_PTR(uint32, file + 4u);
    return 0;
}

/* One verified implementation replaces the two duplicate upstream drafts. */
sint32 sf_EGSFileGetBufferSize(sint32 file, uint32 size)
{
    uint32 file_size;
    FUNCTION_MARKER(0x800DF148u, "SCUS_942.40");
    if (file == 0 || size == 0u)
        return 1;
    file_size = *SF_DRAFT_PTR(uint32, (uint32)file + 4u);
    if ((*SF_DRAFT_PTR(uint32, (uint32)file + 8u) & 0x80000000u) == 0u)
        file_size = ((file_size + 0x7ffu) >> 11) << 11;
    *SF_DRAFT_PTR(uint32, size) = file_size;
    return 0;
}

#include "game_draft.h"
#include "psx_stream.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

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
__declspec(noreturn) void sf_draft_df6ec_unbound_stack_location(uint32 handle);
/* TODO Resolve exact missing SDK declarations and adapters */
extern uint32 sub_800459F8();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x80087FE4u 0x80087fe4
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
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* EGSFileOpen: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch25.c; upstream implementation remains unverified. */
sint32 sf_EGSFileOpen(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800DEEF4u, "SCUS_942.40");

    union
    {
        uint8 bytes[24];
        uint32 words[6];
    } file;

    uint32 handle;
    uint32 *output_slot;
    sint32 result, found = 0, attempts = 0;
    if (!a1 || !a2)
        return 1;
    output_slot = SF_DRAFT_PTR(uint32, a2);
    if (r_u8(SF_ADDR_gIsStreamingFlag) == 1)
    {
        result = sf_EGSFileStreamPause(0);
        if (result)
            return result;
    }
    handle = sub_800DED2C();
    *output_slot = handle;
    if (!handle)
        return 3;
    while (attempts < 5 && !found)
    {
        ++attempts;
        found = sf_EGSFileSearchCD((sint32)sf_draft_guest_address(&file), a1);
    }
    if (!found || !file.words[1])
    {
        sint32 error = found ? 4 : 5;
        w_u32(*output_slot + 4u, 0xCACACACAu);
        *output_slot = 0u;
        sub_800DF43C(error);
        return error;
    }
    result = sub_800EDB24(sf_draft_guest_address(&file));
    w_u32(*output_slot, file.words[0]);
    w_u32(*output_slot + 4u, file.words[1]);
    w_u32(*output_slot + 8u, (uint32)result + ((file.words[1] + 2047u) >> 11) - 1u);
    w_u32(*output_slot + 12u, file.words[0]);
    w_u32(*output_slot + 16u, file.words[1]);
    return sub_800DEDB4(*output_slot);
}

/* EGSFileSearchCD: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch28.c; upstream implementation remains unverified. */
sint32 sf_EGSFileSearchCD(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800DEB50u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v5;
    _BYTE *v6;

    int v8;
    int i;
    int v10;
    int v11;
    bool v12; // dc
    int v13;
    char v15[16];

    if (!*SF_DRAFT_PTR(_DWORD, (SF_ADDR_gFogHeader)))
        return sub_800EF304(a1, a2);
    v5 = sf_strrchr(a2, 92);
    if (v5)
        sf_strcpy(sf_draft_guest_address(v15), v5 + 1);
    v6 = SF_DRAFT_PTR(uint8, sf_strchr(sf_draft_guest_address(v15), 59));
    v8 = 0;
    if (v6)
        *v6 = 0;
    for (i = 16;; i += 24)
    {
        v10 = *SF_DRAFT_PTR(_DWORD, (SF_ADDR_gFogHeader)) + i;
        if (!sf_strcmp(v10, sf_draft_guest_address(v15)))
            break;
        if (++v8 >= 16)
            return sub_800EF304(a1, a2);
    }
    sf_CdIntToPos(*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (SF_ADDR_gFogHeader)) + 8)) + *SF_DRAFT_PTR(_DWORD, (v10 + 16)), a1);
    v11 = *SF_DRAFT_PTR(_DWORD, (v10 + 20));
    v12 = v11 != 0;
    v13 = v11 << 11;
    if (!v12)
        return 0;
    *SF_DRAFT_PTR(_DWORD, (a1 + 4)) = v13;
    return a1;
}

/* Duplicate draft from game_batch35.c consolidated into the verified body above. */


/* Duplicate draft from game_batch38.c consolidated into the verified body above. */


/* EGSFileRead: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch39.c; upstream implementation remains unverified. */
sint32 sf_EGSFileRead(sint32 a1, sint32 a2, uint32 a3, uint32 a4)
{
    unsigned int *native_a4 = SF_DRAFT_PTR(unsigned int, a4);
    FUNCTION_MARKER(0x800DF198u, "SCUS_942.40");
    int v4 = SF_DRAFT_GP;
    int result;
    unsigned int v10;
    unsigned int v11;
    unsigned int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    bool v17;
    int v18;

    if (a1 && a2 && (*SF_DRAFT_PTR(int, (a1 + 8)) < 0 || a3 >= 0x800) && native_a4)
    {
        if (*SF_DRAFT_PTR(_DWORD, (a1 + 16)))
        {
            v10 = a3 >> 11;
            if (*SF_DRAFT_PTR(_BYTE, (v4 + 2460)) == 1 && (result = sf_EGSFileStreamPause(0), v10 = a3 >> 11, result))
            {
                *native_a4 = 0;
            }
            else
            {
                v11 = *SF_DRAFT_PTR(_DWORD, (a1 + 16));
                if (v11 < v10 << 11)
                {
                    v12 = (v11 + 2047) >> 11;
                    *native_a4 = v11;
                }
                else
                {
                    v12 = v10;
                    *native_a4 = v10 << 11;
                }
                v13 = 0;
                v14 = 0;
            LABEL_16:
                v15 = v13;
                do
                {
                    ++v13;
                    if (v15 >= 10)
                        break;
                    v14 = sf_CdControl(2, a1 + 12, 0);
                    if (!v14)
                        goto LABEL_16;
                    sf_CdRead(v12, a2, 128);
                    v16 = sf_CdReadSync(0, 0);
                    v14 = v16 != -1;
                    v17 = v16 == -1;
                    v15 = v13;
                } while (v17);
                if (v14)
                {
                    v18 = sub_800EDB24(a1 + 12);
                    sf_CdIntToPos(v18 + v12, a1 + 12);
                    result = 0;
                    *SF_DRAFT_PTR(_DWORD, (a1 + 16)) -= *native_a4;
                }
                else
                {
                    *native_a4 = 0;
                    sub_800DF43C(36u);
                    return 36;
                }
            }
        }
        else
        {
            *native_a4 = 0;
            return 0;
        }
    }
    else
    {
        *native_a4 = 0;
        return 1;
    }
    return result;
}

/* EGSFileStreamPause: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch42.c; upstream implementation remains unverified. */
sint32 sf_EGSFileStreamPause(sint8 mode)
{
    FUNCTION_MARKER(0x800DF6ECu, "SCUS_942.40");
    return sf_file_cancel_core(mode, 0u, 0u);
}

/* EGSFileClose: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch51.c; upstream implementation remains unverified. */
sint32 sf_EGSFileClose(sint32 a1)
{
    FUNCTION_MARKER(0x800DF3B0u, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    int result;

    if (!a1 || !*SF_DRAFT_PTR(_DWORD, a1))
        return 1;
    if (*SF_DRAFT_PTR(_BYTE, (v1 + 2460)) == 1 && *SF_DRAFT_PTR(_DWORD, a1) == *SF_DRAFT_PTR(_DWORD, (v1 + 2456)))
        sf_EGSFileStreamPause(1);
    result = 0;
    *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, a1) + 4)) = -892679478;
    *SF_DRAFT_PTR(_DWORD, a1) = 0;
    return result;
}

/* EGSFileRewind: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch51.c; upstream implementation remains unverified. */
sint32 sf_EGSFileRewind(uint32 a1)
{
    uint32 location;
    FUNCTION_MARKER(0x800DF32Cu, "SCUS_942.40");
    if (a1 == 0u)
        return 1;
    if ((sint32)r_u32(a1 + 8u) < 0)
        return 4;
    if (r_u8(SF_ADDR_gIsStreamingFlag) == 1u)
        (void)sf_file_cancel_before_location_reset(0, a1);
    /* Snapshot the original unaligned word before overwriting the location */
    location = (uint32)r_u8(a1) | ((uint32)r_u8(a1 + 1u) << 8) | ((uint32)r_u8(a1 + 2u) << 16) | ((uint32)r_u8(a1 + 3u) << 24);
    w_u8(a1 + 12u, (uint8)location);
    w_u8(a1 + 13u, (uint8)(location >> 8));
    w_u8(a1 + 14u, (uint8)(location >> 16));
    w_u8(a1 + 15u, (uint8)(location >> 24));
    location = r_u32(a1 + 4u);
    w_u32(a1 + 16u, location);
    return sub_800DEDB4(a1);
}

/* sub_800DEC7C: direct original assertion filename/line ownership of
 * s/egsfile.c; moved unchanged from game_batch31.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_800DEC7C(sint32 a1)
{
    FUNCTION_MARKER(0x800DEC7Cu, "SCUS_942.40");
    uint32 header[512], transferred, handle, sector;
    sf_FileCloseFog();
    if (sf_EGSFileOpen(a1, 0x80116618u) != 0)
        return 0;
    handle = r_u32(SF_DRAFT_GP + 2480u);
    sf_EGSFileRead((sint32)handle, sf_draft_guest_address(header), 2048u, sf_draft_guest_address(&transferred));
    if (transferred != 2048u)
        sf_EGSDebugAssert(1, 0, 0x800139D4u, 132);
    sf_EGSMiscMemcpy(0x80135BE8u, sf_draft_guest_address(header), 100);
    handle = r_u32(SF_DRAFT_GP + 2480u);
    w_u32(SF_ADDR_gFogHeader, 0x80135BE8u);
    sector = (uint32)sub_800EDB24((sint32)handle);
    w_u32(r_u32(SF_ADDR_gFogHeader) + 8u, sector);
    return 1;
}

/* sub_800DF600: direct original assertion filename/line ownership of
 * s/egsfile.c; moved unchanged from game_batch45.c.
 * Original function/local/type names remain unknown; C behavior is unverified. */
sint32 sub_800DF600(sint32 a1, sint8 a2, sint32 a3)
{
    FUNCTION_MARKER(0x800DF600u, "SCUS_942.40");
    uint32 descriptor = (uint32)a1;
    sint32 result;
    uint32 pending;

    if (descriptor == 0u)
        return 1;
    if (*SF_DRAFT_PTR(sint32, descriptor + 8u) < 0)
        sf_EGSDebugAssert(1, 0u, 0x800139D4u, 540);
    if (r_u8(SF_ADDR_gIsStreamingFlag) == 1u)
    {
        result = sf_EGSFileStreamPause(0);
        if (result != 0)
            return result;
    }
    pending = r_u32(SF_DRAFT_GP + 0x9A8u);
    w_u32(SF_DRAFT_GP + 0x998u, descriptor);
    w_u32(SF_DRAFT_GP + 0x9A0u, (uint32)a3);
    w_u8(SF_DRAFT_GP + 0x99Du, (uint8)a2);
    w_u8(SF_ADDR_gIsStreamingFlag, 1u);
    if (pending != 0u)
        sf_EGSDebugAssert(1, 0u, 0x800139D4u, 555);
    return sf_EGSDeviceCounterSetPeriodicCallback((sint32)0x800DF464u, 1, 0x80116610u);
}
