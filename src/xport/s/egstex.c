/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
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
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
/* TODO Resolve exact missing SDK declarations and adapters */
extern sint32 sf_ClearImage(uint32 rectangle, uint8 red, uint8 green, uint8 blue);
extern uint32 sf_GsGetTimInfo(uint32 data, uint32 descriptor);

extern uint32 sf_CdControlB(uint8 command, uint32 parameter, uint32 result);
extern sint32 sf_SsVabTransCompleted(sint16 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8004532Cu 0x8004532c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

/* EGSTextureLoad: relocation_edge_corroborated_candidate; file: name_prefix_inference.
 * Moved from game_batch28.c; upstream implementation remains unverified. */
sint32 sf_EGSTextureLoad(sint32 a1)
{
    FUNCTION_MARKER(0x800DDF84u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int result;
    __int16 v3[4];
    __int16 v4[4];

    sf_DrawSync(0);
    result = 19;
    if (a1 != -12)
    {
        v3[0] = *SF_DRAFT_PTR(_WORD, (a1 + 16));
        v3[1] = *SF_DRAFT_PTR(_WORD, (a1 + 18));
        v3[2] = *SF_DRAFT_PTR(_WORD, (a1 + 20));
        v3[3] = *SF_DRAFT_PTR(_WORD, (a1 + 22));
        sf_LoadImage(sf_draft_guest_address(v3), *SF_DRAFT_PTR(_DWORD, (a1 + 24)));
        if (((*SF_DRAFT_PTR(_DWORD, (a1 + 12)) >> 3) & 1) != 0)
        {
            v4[0] = *SF_DRAFT_PTR(_WORD, (a1 + 28));
            v4[1] = *SF_DRAFT_PTR(_WORD, (a1 + 30));
            v4[2] = *SF_DRAFT_PTR(_WORD, (a1 + 32));
            v4[3] = *SF_DRAFT_PTR(_WORD, (a1 + 34));
            sf_LoadImage(sf_draft_guest_address(v4), *SF_DRAFT_PTR(_DWORD, (a1 + 36)));
        }
        *SF_DRAFT_PTR(_BYTE, (a1 + 9)) = 1;
        return 0;
    }
    return result;
}

/* EGSTextureSetSpriteTransparency: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch32.c; upstream implementation remains unverified. */
sint32 sf_EGSTextureSetSpriteTransparency(uint32 sprite, sint32 mode)
{
    uint32 flags;
    FUNCTION_MARKER(0x800DE31Cu, "SCUS_942.40");
    if (sprite == 0u)
        return 0x16;
    flags = *SF_DRAFT_PTR(uint32, sprite) & 0x8fffffffu;
    *SF_DRAFT_PTR(uint32, sprite) = flags;
    if (mode != 4)
        *SF_DRAFT_PTR(uint32, sprite) = flags | 0x40000000u | (((uint32)mode & 3u) << 28);
    return 0;
}

/* Historical EGSTextureGetSpriteXY placement moved from game_batch34.c by
 * prefix inference. Its verified reconstruction appears below; the original
 * filename remains unresolved. */


/* EGSTextureCreateSprite: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch39.c; upstream implementation remains unverified. */
sint32 sf_EGSTextureCreateSprite(sint32 a1, sint32 a2, sint16 a3, sint16 a4, sint32 a9, sint16 a10)
{
    FUNCTION_MARKER(0x800DE120u, "SCUS_942.40");
    int result;
    int v15;
    char v16;
    char v17;
    unsigned int v18;
    unsigned int v19;
    unsigned int v20;
    int v21;
    __int16 v22;

    if (!a1)
        return 19;
    v15 = *SF_DRAFT_PTR(_DWORD, (a1 + 12)) & 3;
    v16 = 2 - v15;
    v17 = sf_GetTPage(v15, 0, *SF_DRAFT_PTR(__int16, (a1 + 16)), *SF_DRAFT_PTR(__int16, (a1 + 18)));
    *SF_DRAFT_PTR(_DWORD, a2) = v15 << 24;
    v18 = v17 & 0x1F;
    *SF_DRAFT_PTR(_WORD, (a2 + 4)) = a3 - (*SF_DRAFT_PTR(uint16, SF_ADDR_POSITION));
    *SF_DRAFT_PTR(_WORD, (a2 + 6)) = a4 - (*SF_DRAFT_PTR(uint16, 0x8012C7B2u));
    if (a9 << 16)
        *SF_DRAFT_PTR(_WORD, (a2 + 8)) = a9;
    else
        *SF_DRAFT_PTR(_WORD, (a2 + 8)) = *SF_DRAFT_PTR(uint16, (a1 + 20)) << v16;
    if (a10)
        *SF_DRAFT_PTR(_WORD, (a2 + 10)) = a10;
    else
        *SF_DRAFT_PTR(_WORD, (a2 + 10)) = *SF_DRAFT_PTR(_WORD, (a1 + 22));
    v19 = *SF_DRAFT_PTR(uint16, (a2 + 8));
    v20 = *SF_DRAFT_PTR(uint16, (a2 + 10));
    *SF_DRAFT_PTR(_WORD, (a2 + 12)) = v18;
    *SF_DRAFT_PTR(_WORD, (a2 + 24)) = v19 >> 1;
    *SF_DRAFT_PTR(_WORD, (a2 + 26)) = v20 >> 1;
    if (v18 >= 0x10)
        v21 = (v18 - 16) << 6;
    else
        v21 = v18 << 6;
    *SF_DRAFT_PTR(_BYTE, (a2 + 14)) = (*SF_DRAFT_PTR(__int16, (a1 + 16)) - v21) << v16;
    *SF_DRAFT_PTR(_BYTE, (a2 + 15)) = (uint8)*SF_DRAFT_PTR(_WORD, (a1 + 18));
    result = 0;
    *SF_DRAFT_PTR(_WORD, (a2 + 16)) = *SF_DRAFT_PTR(_WORD, (a1 + 28));
    v22 = *SF_DRAFT_PTR(_WORD, (a1 + 30));
    *SF_DRAFT_PTR(_BYTE, (a2 + 20)) = 0x80;
    *SF_DRAFT_PTR(_BYTE, (a2 + 21)) = 0x80;
    *SF_DRAFT_PTR(_BYTE, (a2 + 22)) = 0x80;
    *SF_DRAFT_PTR(_DWORD, (a2 + 32)) = 0;
    *SF_DRAFT_PTR(_WORD, (a2 + 28)) = 4096;
    *SF_DRAFT_PTR(_WORD, (a2 + 30)) = 4096;
    *SF_DRAFT_PTR(_DWORD, (a2 + 36)) = 0;
    *SF_DRAFT_PTR(_WORD, (a2 + 18)) = v22;
    return result;
}

/* EGSTextureCreate reconstruction appears below; existing placement remains
 * prefix inference, with no direct original filename ownership proof. */


/* Existing egstex.c placement is prefix inference, not a direct filename proof. */
uint32 sf_EGSTextureGetSpriteXY(uint32 sprite,uint32 output)
{
    FUNCTION_MARKER(0x800DE2DCu,"SCUS_942.40");
#define SF_XY_RAM(a) ((uint32)(a)<0x00200000u ? ((uint32)(a)|0x80000000u) : (uint32)(a))
#define SF_XY_HALF(a) (*SF_DRAFT_PTR(uint16,SF_XY_RAM(a)))
#ifdef SF_PROTOTYPE_19981111
    const uint32 origin=0x8012C7F8u;
#else
    const uint32 origin=0x8012C7B0u;
#endif
    if (sprite==0)
        return 22;
    SF_XY_HALF(output)=(uint16)(SF_XY_HALF(sprite+4u)+SF_XY_HALF(origin));
    SF_XY_HALF(output+2u)=(uint16)(SF_XY_HALF(sprite+6u)+SF_XY_HALF(origin+2u));
#undef SF_XY_HALF
#undef SF_XY_RAM
    return 0;
}

uint32 sf_EGSTextureCreate(uint32 texture)
{
    FUNCTION_MARKER(0x800DDD24u,"SCUS_942.40");
#define SF_CT_RAM(a) ((uint32)(a)<0x00200000u?((uint32)(a)|0x80000000u):(uint32)(a))
#define SF_CT_WORD(a) (*SF_DRAFT_PTR(volatile uint32,SF_CT_RAM(a)))
#define SF_CT_BYTE(a) (*SF_DRAFT_PTR(volatile uint8,SF_CT_RAM(a)))
    uint32 data=SF_CT_WORD(texture);
    if (data==0 || SF_CT_WORD(data)!=16u)
        return 19;
    sf_GsGetTimInfo(data+4u,texture+12u);
    SF_CT_WORD(texture+40u)=0;
    SF_CT_BYTE(texture+9u)=0;
    SF_CT_BYTE(texture+8u)=0;
#undef SF_CT_BYTE
#undef SF_CT_WORD
#undef SF_CT_RAM
    return 0;
}
