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
    uint32 arguments[4];
    uint32 tex = (uint32)a1, spr = (uint32)a2, fmt, shift, tpage, column;

    FUNCTION_MARKER(0x800DE120u, "SCUS_942.40");
    if (tex == 0u)
        return 19;
    fmt = *SF_DRAFT_PTR(uint32, tex + 12u) & 3u;
    shift = 2u - fmt;
    arguments[0] = fmt;
    arguments[1] = 0u;
    arguments[2] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, tex + 16u);
    arguments[3] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, tex + 18u);
    tpage = sf_draft_call(0x800E7F14u, 4u, arguments) & 0x1Fu; /* GetTPage */
    *SF_DRAFT_PTR(uint32, spr) = fmt << 24;
    *SF_DRAFT_PTR(uint16, spr + 4u) = (uint16)(a3 - *SF_DRAFT_PTR(uint16, 0x8012C7B0u)); /* POSITION */
    *SF_DRAFT_PTR(uint16, spr + 6u) = (uint16)(a4 - *SF_DRAFT_PTR(uint16, 0x8012C7B2u));
    *SF_DRAFT_PTR(uint16, spr + 8u) = a9 == 0 ? (uint16)(*SF_DRAFT_PTR(uint16, tex + 20u) << shift) : (uint16)a9;
    *SF_DRAFT_PTR(uint16, spr + 10u) = a10 == 0 ? *SF_DRAFT_PTR(uint16, tex + 22u) : (uint16)a10;
    *SF_DRAFT_PTR(uint16, spr + 12u) = (uint16)tpage;
    *SF_DRAFT_PTR(uint16, spr + 24u) = (uint16)(*SF_DRAFT_PTR(uint16, spr + 8u) >> 1);
    *SF_DRAFT_PTR(uint16, spr + 26u) = (uint16)(*SF_DRAFT_PTR(uint16, spr + 10u) >> 1);
    column = tpage < 16u ? tpage : tpage - 16u;
    *SF_DRAFT_PTR(uint8, spr + 14u) = (uint8)(((uint32)(sint32)*SF_DRAFT_PTR(sint16, tex + 16u) - column * 64u) << shift);
    *SF_DRAFT_PTR(uint8, spr + 15u) = (uint8)*SF_DRAFT_PTR(uint16, tex + 18u);
    *SF_DRAFT_PTR(uint16, spr + 16u) = *SF_DRAFT_PTR(uint16, tex + 28u);
    *SF_DRAFT_PTR(uint16, spr + 18u) = *SF_DRAFT_PTR(uint16, tex + 30u);
    *SF_DRAFT_PTR(uint8, spr + 20u) = 128u;
    *SF_DRAFT_PTR(uint8, spr + 21u) = 128u;
    *SF_DRAFT_PTR(uint8, spr + 22u) = 128u;
    *SF_DRAFT_PTR(uint32, spr + 32u) = 0u;
    *SF_DRAFT_PTR(uint16, spr + 28u) = 4096u;
    *SF_DRAFT_PTR(uint16, spr + 30u) = 4096u;
    *SF_DRAFT_PTR(uint32, spr + 36u) = 0u;
    return 0;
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
