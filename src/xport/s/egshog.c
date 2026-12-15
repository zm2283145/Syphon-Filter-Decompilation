/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"
uint32 sf_hog_open_malloc_guest(uint32 bytes);
void sf_hog_open_free_guest(uint32 address_word);
uint32 sf_hog_open_file_size_guest(uint32 file,uint32 size_output);
uint32 sf_hog_open_file_read_guest(uint32 file,uint32 buffer_word,uint32 bytes,uint32 read_output);
uint32 sf_hog_open_file_close_guest(uint32 file_pointer);
uint32 sf_hog_open_file_open_guest(uint32 name,uint32 file_output);
void sf_hog_open_assert_guest(uint32 first,uint32 zero,uint32 filename,uint32 line);
void sf_hog_close_free_guest(uint32 word);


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
extern uint32 TextExtendStringExpiry(uint16 item, uint32 delay);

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
void GameObjectApplyStartOffset(uint32 entity);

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

/* Reconstructed EGSHogOpen_Common. Direct compiled s/egshog.c filename/line216 evidence. */
sint32 sf_EGSHogOpen_Common(sint32 file_word,sint32 unused_word,uint32 output,sint32 buffer_input,sint32 capacity_input)
{
    FUNCTION_MARKER(0x800DF83Cu,"SCUS_942.40");
#define SF_HOC_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_HOC_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_HOC_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 filename=0x8001386cu;
#else
    const uint32 filename=0x800139e0u;
#endif
    uint32 file=(uint32)file_word,buffer_word=(uint32)buffer_input,capacity=(uint32)capacity_input;
    uint32 size,read_count,status,handle;
    (void)unused_word;
    handle=sf_hog_open_malloc_guest(8);
    SF_HOC_WORD(output)=handle;
    if (handle==0)
        return 3;
    status=sf_hog_open_file_size_guest(file,sf_draft_guest_address(&size));
    if (status!=0) {
        sf_hog_open_file_close_guest(sf_draft_guest_address(&file));
        goto free_handle;
    }
    if (buffer_word!=0) {
        if (capacity<size)
            sf_hog_open_assert_guest(1,0,filename,216);
        SF_HOC_WORD(SF_HOC_WORD(output))=buffer_word;
    } else {
        uint32 image_word=sf_hog_open_malloc_guest(size);
        SF_HOC_WORD(SF_HOC_WORD(output))=image_word;
        if (SF_HOC_WORD(SF_HOC_WORD(output))==0)
            return 3;
    }
    status=sf_hog_open_file_read_guest(file,SF_HOC_WORD(SF_HOC_WORD(output)),size,sf_draft_guest_address(&read_count));
    if (status!=0) {
        sf_hog_open_file_close_guest(sf_draft_guest_address(&file));
        sf_hog_open_free_guest(SF_HOC_WORD(SF_HOC_WORD(output)));
        sf_hog_open_free_guest(SF_HOC_WORD(output));
        return (sint32)status;
    }
    status=sf_hog_open_file_close_guest(sf_draft_guest_address(&file));
    if (status==0)
        return 0;
    sf_hog_open_free_guest(SF_HOC_WORD(SF_HOC_WORD(output)));
free_handle:
    sf_hog_open_free_guest(SF_HOC_WORD(output));
#undef SF_HOC_WORD
#undef SF_HOC_RAM
    return (sint32)status;
}

/* EGSHogGetBlockByName: MAP identity and complete counterpart verified.
 * Existing egshog.c placement remains prefix inference; original ownership unknown. */
sint32 sf_EGSHogGetBlockByName(sint32 handle_word,sint32 name_word,uint32 output)
{
    FUNCTION_MARKER(0x800DFD64u,"SCUS_942.40");
#define SF_HN_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_HN_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_HN_RAM(a)))
#define SF_HN_BYTE(a) (*SF_DRAFT_PTR(volatile uint8,SF_HN_RAM(a)))
    uint32 handle=(uint32)handle_word,name=(uint32)name_word,image,names,offset=0,index=0;
    if (handle==0 || (image=SF_HN_WORD(handle))==0 || name==0 || output==0)
        return 1;
    if ((sint32)SF_HN_WORD(image+4u)<=0)
        return 5;
    do {
        image=SF_HN_WORD(handle);
        if (sf_strcmp(name,image+SF_HN_WORD(image+12u)+offset)==0)
            break;
        image=SF_HN_WORD(handle);
        names=image+SF_HN_WORD(image+12u);
        {
            uint8 first=SF_HN_BYTE(names+offset);
            ++offset;
        if (first!=0) {
            uint32 cursor=names+offset;
            uint8 byte;
            do {
                byte=SF_HN_BYTE(cursor);
                ++cursor;
                ++offset;
            } while (byte!=0);
        }
        }
        ++index;
        image=SF_HN_WORD(handle);
    } while ((sint32)index<(sint32)SF_HN_WORD(image+4u));
    image=SF_HN_WORD(handle);
    if ((sint32)index>=(sint32)SF_HN_WORD(image+4u))
        return 5;
    {
        uint32 entry_address=image+SF_HN_WORD(image+8u)+4u*index;
        uint32 payload=image+SF_HN_WORD(image+16u);
        uint32 entry=SF_HN_WORD(entry_address);
        SF_HN_WORD(output)=payload+entry;
    }
#undef SF_HN_BYTE
#undef SF_HN_WORD
#undef SF_HN_RAM
    return 0;
}

/* EGSHogGetBlock: MAP identity and complete counterpart verified.
 * Existing egshog.c placement remains prefix inference; original ownership unknown. */
sint32 sf_EGSHogGetBlock(uint32 handle,sint32 index,uint32 output)
{
    FUNCTION_MARKER(0x800DFCF4u,"SCUS_942.40");
#define SF_HI_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_HI_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_HI_RAM(a)))
    uint32 image;
    if (handle==0 || (image=SF_HI_WORD(handle))==0 || output==0)
        return 1;
    if (index<0 || index>=(sint32)SF_HI_WORD(image+4u))
        return 14;
    {
        uint32 entry_address=image+SF_HI_WORD(image+8u)+4u*(uint32)index;
        uint32 payload=image+SF_HI_WORD(image+16u);
        uint32 entry=SF_HI_WORD(entry_address);
        SF_HI_WORD(output)=payload+entry;
    }
#undef SF_HI_WORD
#undef SF_HI_RAM
    return 0;
}

/* Reconstructed EGSHogClose. Original source ownership unresolved; existing descriptive placement. */
sint32 sf_EGSHogClose(uint32 output)
{
#define SF_HC_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_HC_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_HC_RAM(a)))
    uint32 image,result;
    FUNCTION_MARKER(0x800DFC64u,"SCUS_942.40");
    if (output==0)
        goto invalid;
    result=1;
    if (SF_HC_WORD(output)==0)
        return (sint32)result;
    image=SF_HC_WORD(SF_HC_WORD(output));
    if (image==0) {
invalid:
        return 1;
    }
    sf_hog_close_free_guest(image);
    sf_hog_close_free_guest(SF_HC_WORD(output));
    result=0;
    SF_HC_WORD(output)=0;
#undef SF_HC_WORD
#undef SF_HC_RAM
    return (sint32)result;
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

/* Reconstructed EGSHogOpen. Original source ownership unresolved; existing prefix placement. */
sint32 sf_EGSHogOpen(uint32 name,sint32 passthrough_word,uint32 output)
{
    FUNCTION_MARKER(0x800DFB74u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 invalid_name=0x8010ff64u;
#else
    const uint32 invalid_name=0x80116624u;
#endif
    uint32 file,status;
    if (name==0 || name==invalid_name || output==0)
        return 1;
    status=sf_hog_open_file_open_guest(name,sf_draft_guest_address(&file));
    if (status!=0)
        return (sint32)status;
    return sf_EGSHogOpen_Common((sint32)file,passthrough_word,output,0,0);
}

/* Original block-count draft from game_batch60.c replaced by the verified body below. */


sint32 sf_EGSHogGetBlockCount(uint32 hog)
{
    uint32 header;
    FUNCTION_MARKER(0x800DFCD0u, "SCUS_942.40");
    if (hog == 0u) return 1;
    header = *SF_DRAFT_PTR(uint32, hog);
    if (header == 0u) return 1;
    return (sint32)*SF_DRAFT_PTR(uint32, header + 4u);
}

/* Wrapper ownership unresolved; descriptive HOG placement. */
sint32 sf_EGSHogOpenWithBuffer(sint32 name_word,sint32 passthrough_word,uint32 output,sint32 buffer_word,sint32 capacity)
{
    FUNCTION_MARKER(0x800DFAE4u,"SCUS_942.40");
#ifdef SF_PROTOTYPE_19981111
    const uint32 invalid_name=0x8010ff64u;
#else
    const uint32 invalid_name=0x80116624u;
#endif
    uint32 name=(uint32)name_word,file,status;
    if (name==0 || name==invalid_name || output==0)
        return 1;
    status=sf_hog_open_file_open_guest(name,sf_draft_guest_address(&file));
    if (status!=0)
        return (sint32)status;
    return sf_EGSHogOpen_Common((sint32)file,passthrough_word,output,buffer_word,capacity);
}
