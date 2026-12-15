/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>

sint32 sub_8013D830(void);
sint32 sub_8013D8A0(void);
sint32 sub_8013E01C(void);
sint32 sub_8013E154(void);
sint32 sub_8013E4E0(void);
sint32 sub_8013E7BC(void);
sint32 sub_8013E83C(void);

void sf_draft_missing_gte_800C733C_1(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800C733C_2(sint32 input1, sint32 input2);
void sf_draft_missing_gte_800C733C_3(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800C733C_4(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800C733C_5(sint32 *output1, sint32 *output2, sint32 *output3);
void sf_draft_missing_gte_800C733C_6(sint32 input1, sint32 input2, sint32 input3, sint32 *output4, sint32 *output5, sint32 *output6, sint32 input7, sint32 input8, sint32 input9, sint32 *output10, sint32 *output11, sint32 *output12);
void sf_draft_missing_gte_800D2168_1(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_10(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_11(sint32 *output1, sint32 *output2);
void sf_draft_missing_gte_800D2168_12(sint32 *output1);
void sf_draft_missing_gte_800D2168_13(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, sint32 input6, sint32 input7, sint32 input8);
void sf_draft_missing_gte_800D2168_2(sint32 input1, sint32 input2);
void sf_draft_missing_gte_800D2168_3(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_4(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_5(sint32 *output1, sint32 *output2);
void sf_draft_missing_gte_800D2168_6(sint32 *output1, sint32 input2, sint32 input3, sint32 input4, sint32 input5);
void sf_draft_missing_gte_800D2168_7(sint32 input1, sint32 input2, sint32 input3, sint32 input4, sint32 input5, uint32 memory6, uint32 memory7, uint32 memory8, sint32 *output9, sint32 *output10, sint32 *output11);
void sf_draft_missing_gte_800D2168_8(sint32 input1, sint32 input2);
void sf_draft_missing_gte_800D2168_9(sint32 *output1, sint32 *output2, sint32 *output3, sint32 input4, sint32 input5);
/* TODO Resolve external dependency signatures */
uint32 CollisionGobjAddFakeFace();
sint32 sub_800FDF94(uint32 header, sint16 bank, uint32 spu_base);
sint32 sub_800FE3E4(uint32 source, uint16 bank);
sint32 sub_800FE594(uint32 source, uint32 bytes, sint16 bank);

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
extern sint32 sf_ClearImage(uint32 rectangle, uint8 red, uint8 green, uint8 blue);
extern uint32 sf_GsGetTimInfo(uint32 data, uint32 descriptor);

extern uint32 sf_CdControlB(uint8 command, uint32 parameter, uint32 result);
extern sint32 sf_SsVabTransCompleted(sint16 mode);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8004532Cu 0x8004532c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */

/* WeaponGetTip: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch19.c; upstream implementation remains unverified. */
sint32 sf_WeaponGetTip(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800456D0u, "SCUS_942.40");
    uint32 table, row, flags, source, value, i, z;
    row = 76u * (uint32)r_s16((uint32)a1 + 2u) + r_u32(SF_ADDR_gameObjectsInfo);
    value = r_u8(row + 36u);
    if (value >= 26u)
        return 0;
    if (value)
        table = 0x8010C384u + 32u * value;
    else
    {
        flags = r_u32(76u * (uint32)r_s16((uint32)a1 + 2u) + r_u32(SF_ADDR_gameObjectsInfo) + 36u) & 0x3000u;
        table = flags == 0x1000u ? 0x8010C5E4u : flags == 0x2000u ? 0x8010C604u : 0x8010C384u;
    }
    w_u32(a2, 0);
    w_u32(a2 + 4u, (uint32)(sint32)(sint8)r_u8(table + 26u));
    w_u32(a2 + 8u, (uint32)(sint32)(sint8)r_u8(table + 27u));
    for (i = 0; i < 9u; ++i)
    {
        source = r_u32(r_u32(r_u32((uint32)a1 + 8u) + 24u) + 32u);
        value = r_u16(source + i * 2u);
        if (i & 1u)
            value = 0u - value;
        w_u16(0x8011C948u + i * 2u, (uint16)value);
    }
    for (i = 20u; i <= 28u; i += 4u)
    {
        source = r_u32(r_u32(r_u32((uint32)a1 + 8u) + 24u) + 32u);
        value = r_u32(source + i);
        if (i == 24u)
            value = 0u - value;
        w_u32(0x8011C948u + i, value);
    }
    sf_ApplyMatrixLV(0x8011C948u, a2, a2);
    w_u32(a2, r_u32(a2) + r_u32(0x8011C95Cu));
    value = r_u32(a2 + 4u) + r_u32(0x8011C960u);
    z = r_u32(a2 + 8u);
    w_u32(a2 + 4u, value);
    w_u32(a2 + 8u, z + r_u32(0x8011C964u));
    return 1;
}

/* WeaponPlayReloadSndCASAnimCB: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch28.c; upstream implementation remains unverified. */
sint32 sf_WeaponPlayReloadSndCASAnimCB(uint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x80046468u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v5;
    int v6;
    int v7;
    int v8;
    bool v9; // dc
    unsigned int v10;
    int v11;
    int v12;
    int result;
    int v14;

    v5 = *SF_DRAFT_PTR(_DWORD, (76 * a1 + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo)) + 52));
    v6 = *SF_DRAFT_PTR(__int16, (v5 + 2));
    if (v6 == (*SF_DRAFT_PTR(uint32, SF_ADDR_gPlayerOffset)))
    {
        v12 = *SF_DRAFT_PTR(_DWORD, (SF_ADDR_gCurrentWeapon));
    }
    else
    {
        v7 = 76 * v6 + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo));
        v8 = *(uint8 *)(v7 + 36);
        v9 = v8 != 0;
        v10 = v8 - 6;
        if (v9)
            goto LABEL_8;
        v11 = *SF_DRAFT_PTR(_DWORD, (v7 + 36)) & 0x3000;
        if (v11 == 4096)
            v12 = 19;
        else
            v12 = v11 == 0x2000 ? 0x14 : 0;
    }
    v10 = v12 - 6;
LABEL_8:
    result = v10 < 2;
    if (result)
    {
        v9 = a3 != 0;
        v14 = 14;
        if (v9)
            return result;
    }
    else
    {
        v14 = 19;
    }
    return sub_8006BC98(1, v14, v5, 0);
}

/* WeaponAdd: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch54.c; upstream implementation remains unverified. */
sint32 sf_WeaponAdd(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x8004532Cu, "SCUS_942.40");
    int *v3;
    int v4;
    int *v5;
    int result;

    v3 = SF_DRAFT_PTR(uint32, SF_ADDR_gWeaponsAvailable);
    v4 = a1;
    if (((unsigned int)SF_DRAFT_PTR(uint32, SF_ADDR_gWeaponsAvailable) & 3) != 0)
    {
        v4 = a1 + 8 * ((unsigned int)SF_DRAFT_PTR(uint32, SF_ADDR_gWeaponsAvailable) & 3);
        v3 = SF_DRAFT_PTR(int, ((unsigned int)SF_DRAFT_PTR(uint32, SF_ADDR_gWeaponsAvailable) & 0xFFFFFFFC));
    }
    v5 = &v3[v4 >> 5];
    result = *v5 | (1 << (v4 & 0x1F));
    *v5 = result;
    if (a2)
        return sub_80045554(a1, a2);
    return result;
}

/* WeaponDoFiredCallback: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch60.c; upstream implementation remains unverified. */
uint32 sf_WeaponDoFiredCallback(sint16 a1, sint16 a2)
{
    FUNCTION_MARKER(0x80046550u, "SCUS_942.40");
    int v2 = SF_DRAFT_GP;
    uint32 result;

    result = r_u32(v2 + 808u);
    if (result)
        return sf_draft_call(result, 2u, (const uint32[]){(uint32)(sint32)a1, (uint32)(sint32)a2});
    return result;
}
