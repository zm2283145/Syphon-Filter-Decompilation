/* Recovered source layout; see config/source_migration.json for evidence. */
#include "symbol_addresses.h"
#include "game_draft.h"

#include "game_draft.h"
#include "psx_stream.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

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

/* PlayerChangeSniperWpnCAS: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch148.c; upstream implementation remains unverified. */
sint32 sf_PlayerChangeSniperWpnCAS(sint16 identity)
{
    uint32 table, object, flags;
    FUNCTION_MARKER(0x80027A4Cu, "SCUS_942.40");
    table = r_u32(SF_ADDR_gameObjectsInfo);
    object = r_u32(table + 76u * (uint32)(sint32)identity + 52u);
    flags = r_u32(r_u32(object + 16u)) & 0x200u;
    if (flags)
        return sub_8002FA48(1);
    return (sint32)flags;
}

/* PlayerShootCASAnimCB: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch28.c; upstream implementation remains unverified. */
sint32 sf_PlayerShootCASAnimCB(uint32 a1)
{
    FUNCTION_MARKER(0x80025D04u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int result;
    int v3;
    int v4;
    int v5;

    result = (*SF_DRAFT_PTR(uint32, SF_ADDR_gPlayerOffset));
    if (a1 == (*SF_DRAFT_PTR(uint32, SF_ADDR_gPlayerOffset)))
    {
        v3 = *SF_DRAFT_PTR(_DWORD, (76 * a1 + (*SF_DRAFT_PTR(uint32, SF_ADDR_gameObjectsInfo)) + 52));
        v4 = (sint32)r_u32(r_u32((uint32)v3 + 16u));
        v5 = 20;
        if ((v4 & 2) != 0)
        {
            v5 = 5;
        }
        else if ((v4 & 4) == 0 && (v4 & 8) != 0)
        {
            v5 = 10;
        }
        if ((r_u32(r_u32((uint32)v3 + 16u)) & 0x100000u) != 0)
            v5 += 3;
        result = 1;
        if (*SF_DRAFT_PTR(_BYTE, (SF_DRAFT_GP + 3628)) == 1)
        {
            sub_800C8A9C(0x80025C04u, v5, 0);
            result = 2;
        }
        else
        {
            if (*SF_DRAFT_PTR(_BYTE, (SF_DRAFT_GP + 3628)))
                return result;
            sub_800C8A9C(0x80025C04u, v5, 0);
            result = 3;
        }
        *SF_DRAFT_PTR(_BYTE, (SF_DRAFT_GP + 3628)) = result;
    }
    return result;
}

/* PlayerRightFootCASAnimCB: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch35.c; upstream implementation remains unverified. */
sint32 sf_PlayerRightFootCASAnimCB(sint16 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x80024604u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    return sub_800243FC(a1, a2, a3, 1u);
}

/* PlayerRightFootCASAnimCB: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch38.c; upstream implementation remains unverified. */
sint32 sf_PlayerRightFootCASAnimCB(sint16 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x80024604u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    return sub_800243FC(a1, a2, a3, 1u);
}

/* PlayerCASInit: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch48.c; upstream implementation remains unverified. */
sint32 sf_PlayerCASInit(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x80023214u, "SCUS_942.40");
    int v4;
    int result;

    if (*SF_DRAFT_PTR(_DWORD, (a1 + 16)))
        sf_CASReset(*SF_DRAFT_PTR(__int16, (a1 + 2)));
    else
        sub_800288BC(r_s16((uint32)a1 + 2u), 0x801097D4u, 0x80129A90u, 20);
    *SF_DRAFT_PTR(_BYTE, (*SF_DRAFT_PTR(_DWORD, (a1 + 16)) + 8)) = 1;
    if (a2 == 2)
    {
        v4 = *SF_DRAFT_PTR(_DWORD, (a1 + 16));
        result = 3;
    LABEL_12:
        *SF_DRAFT_PTR(_BYTE, (v4 + 9)) = result;
        return result;
    }
    result = 2;
    if (a2 == 1)
    {
        *SF_DRAFT_PTR(_BYTE, (*SF_DRAFT_PTR(_DWORD, (a1 + 16)) + 9)) = 2;
        return result;
    }
    if (!a2)
    {
        result = *SF_DRAFT_PTR(_DWORD, (a1 + 16));
        *SF_DRAFT_PTR(_BYTE, (result + 9)) = 1;
        return result;
    }
    result = 4;
    if (a2 == 4)
    {
        v4 = *SF_DRAFT_PTR(_DWORD, (a1 + 16));
        goto LABEL_12;
    }
    return result;
}

/* PlayerLeftFootCASAnimCB: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch60.c; upstream implementation remains unverified. */
sint32 sf_PlayerLeftFootCASAnimCB(sint16 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8002462Cu, "SCUS_942.40");
    return sub_800243FC(a1, a2, a3, 0);
}

/* PlayerConfirmOrders: relocation_unique_candidate; file: name_prefix_inference.
 * Moved from game_batch66.c; upstream implementation remains unverified. */
sint32 sf_PlayerConfirmOrders(void)
{
    uint32 payload;
    FUNCTION_MARKER(0x80027D3Cu, "SCUS_942.40");
    sub_8006C7CC();
    sub_8006CB54(0x8010B548u);
    if (!r_u8(0x80116944u))
        return 0;
    payload = r_u32(SF_ADDR_gPlayerOffset);
    return (sint32)sub_80015364(44u, 4u, (sint32)payload, (sint32)payload, 0, 0, 0, 0);
}
