#include "sf/recovered.h"
#include "sf/upstream_reuse_context.h"

sint32 EGSDisplayDeleteMovie(sint32 a1)
{
    FUNCTION_MARKER(0x800C7A8Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(_WORD, (a1 + 6)) &= ~2u;
    return 0;
}

sint32 EGSDisplayFogOn(sint32 a1)
{
    FUNCTION_MARKER(0x800CB570u, "SCUS_942.40");
    *SF_DRAFT_PTR(_BYTE, (a1 + 240)) = 1;
    return 0;
}

void EGSDisplayPointSourceInit(sint32 a1)
{
    FUNCTION_MARKER(0x800CD608u, "SCUS_942.40");
    *SF_DRAFT_PTR(_DWORD, a1) = 0;
    *SF_DRAFT_PTR(_DWORD, (a1 + 8)) = 0;
    *SF_DRAFT_PTR(_DWORD, (a1 + 12)) = 0;
    *SF_DRAFT_PTR(_WORD, (a1 + 22)) = 0;
}

void EGSDisplayPointSourceParams(sint32 a1, sint16 a2, sint32 a3)
{
    FUNCTION_MARKER(0x800CD624u, "SCUS_942.40");
    *SF_DRAFT_PTR(_WORD, (a1 + 22)) = a2;
    *SF_DRAFT_PTR(_DWORD, (a1 + 12)) = a3;
}

void EGSDisplayFlashlightParams(uint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    FUNCTION_MARKER(0x800CD724u, "SCUS_942.40");
    a1_view[3] = a2;
    a1_view[4] = a3;
    a1_view[5] = a4;
}

sint32 EndFlash(sint32 a1)
{
    FUNCTION_MARKER(0x800CCBE8u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int result;

    SF_UPSTREAM_W32(SF_UPSTREAM_R32((uint32)a1 + 28u), 0u);
    result = *SF_DRAFT_PTR(_BYTE, (a1 + 10)) & 0xEF;
    *SF_DRAFT_PTR(_BYTE, (a1 + 10)) = (uint8)result;
    return result;
}

sint32 EGSDisplayBuildLineF(uint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    _DWORD *native_a1 = SF_DRAFT_PTR(_DWORD, a1);
    FUNCTION_MARKER(0x800C8148u, "SCUS_942.40");
    int result;

    native_a1[2] = 50331648;
    result = 0x40000000;
    native_a1[1] = 0;
    native_a1[3] = a2 | 0x40000000;
    native_a1[4] = a3;
    native_a1[5] = a4;
    return result;
}

sint32 EGSDisplayBuildPoly3F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9)
{
    FUNCTION_MARKER(0x800C7C40u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 0x4000000;
    result = 0x20000000;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x20000000;
    a1_view[4] = a3;
    a1_view[5] = a4;
    a1_view[6] = a9;
    return result;
}

sint32 EGSDisplayBuildLineG(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9)
{
    FUNCTION_MARKER(0x800C811Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;
    a1_view[2] = 0x4000000;
    result = 1342177280;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x50000000;
    a1_view[4] = a3;
    a1_view[6] = a4;
    a1_view[5] = a9;
    return result;
}

BOOL JoystickGobjIsInFullRetreat(sint32 a1)
{
    FUNCTION_MARKER(0x80035638u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    sint32 result;
    result = 0;
    if ((uint32)*SF_DRAFT_PTR(__int16, (a1 + 2)) == (*SF_DRAFT_PTR(uint32, SF_REGIONAL_gCASJoystickGobjID_ADDR)))
        return (unsigned int)(*SF_DRAFT_PTR(uint32, SF_UPSTREAM_RETREAT_STATE_ADDR)) >= 2;
    return result;
}

sint32 EGSDisplaySetFogColor(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800CB580u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _BYTE *a1_view = SF_DRAFT_PTR(_BYTE, a1);
    char *a2_view = SF_DRAFT_PTR(char, a2);
    char v2;
    char v3;
    char v4;
    v2 = *a2_view;
    a1_view[16] = *a2_view;
    a1_view[236] = v2;
    v3 = a2_view[1];
    a1_view[17] = v3;
    a1_view[237] = v3;
    v4 = a2_view[2];
    a1_view[18] = v4;
    a1_view[238] = v4;
    return 0;
}

sint32 EGSDisplayFlashlightInit(uint32 a1)
{
    FUNCTION_MARKER(0x800CD6D8u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[3] = 80;
    a1_view[4] = 14;
    result = 6;
    *a1_view = 0;
    a1_view[2] = 0;
    a1_view[1] = 0;
    a1_view[5] = 6;
    a1_view[6] = 0;
    a1_view[7] = 0xFFFFFF;
    return result;
}

sint32 EGSDisplayBuildPoly3G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11)
{
    FUNCTION_MARKER(0x800C7CB0u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 100663296;
    result = 805306368;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x30000000;
    a1_view[4] = a3;
    a1_view[6] = a4;
    a1_view[8] = a9;
    a1_view[5] = a10;
    a1_view[7] = a11;
    return result;
}

sint32 EGSDisplayBuildPoly4F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10)
{
    FUNCTION_MARKER(0x800C7CECu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 83886080;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x28000000;
    a1_view[4] = a3;
    a1_view[5] = a4;
    result = 4;
    a1_view[8] = 4;
    a1_view[6] = a9;
    a1_view[7] = a10;
    return result;
}

sint32 AddFaceToFaceList(uint32 object, uint32 node)
{
    uint32 head;
    FUNCTION_MARKER(0x800791E8u, "SCUS_942.40");
    SF_UPSTREAM_W32(node, 0u);
    head = SF_UPSTREAM_R32(SF_UPSTREAM_R32(object + 8u) + 40u);
    SF_UPSTREAM_W32(node + 4u, head);
    SF_UPSTREAM_W32(SF_UPSTREAM_R32(object + 8u) + 40u, node);
    head = SF_UPSTREAM_R32(node + 4u);
    if (head)
        SF_UPSTREAM_W32(head, node);
    return 1;
}

sint32 EGSDisplayGetHAWithType(sint32 a1, sint32 a2)
{
    uint32 node, payload;
    FUNCTION_MARKER(0x800CB720u, "SCUS_942.40");
    node = SF_UPSTREAM_R32((uint32)a1 + 32u);
    while (node)
    {
        payload = SF_UPSTREAM_R32(node);
        if (a2 < 0 || SF_UPSTREAM_R32(payload + 40u) == (uint32)a2)
            return (sint32)payload;
        node = SF_UPSTREAM_R32(node + 8u);
    }
    return 0;
}

void SaveObjectivesNTimersClear(void)
{
    FUNCTION_MARKER(0x800922B8u, "SCUS_942.40");
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 0u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 4u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 8u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 12u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 16u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 20u), 0u);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 24u), 0x7FFFFFFFu);
    SF_UPSTREAM_W32((SF_UPSTREAM_SAVE_STATE_ADDR + 28u), 0u);
}

sint32 EGSDisplayBuildPoly4G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12, sint32 a13)
{
    FUNCTION_MARKER(0x800C7EE0u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int result;

    a1_view[2] = 0x8000000;
    a1_view[1] = 0;
    a1_view[3] = a2 | 0x38000000;
    a1_view[4] = a3;
    a1_view[6] = a4;
    result = 4;
    a1_view[11] = 4;
    a1_view[8] = a9;
    a1_view[10] = a10;
    a1_view[5] = a11;
    a1_view[7] = a12;
    a1_view[9] = a13;
    return result;
}


sint32 MovementBasicInfoReset(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800482B8u, "SCUS_942.40");
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    _DWORD *a2_view = SF_DRAFT_PTR(_DWORD, a2);
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int result;

    if (a2_view)
    {
        v4 = a2_view[1];
        v5 = a2_view[2];
        v6 = a2_view[3];
        *a1_view = *a2_view;
        a1_view[1] = v4;
        a1_view[2] = v5;
        a1_view[3] = v6;
        v7 = a2_view[1];
        v8 = a2_view[2];
        v9 = a2_view[3];
        a1_view[16] = *a2_view;
        a1_view[17] = v7;
        a1_view[18] = v8;
        a1_view[19] = v9;
    }
    result = 1;
    a1_view[4] = 0;
    a1_view[5] = 0;
    a1_view[6] = 0;
    a1_view[8] = 0;
    a1_view[9] = 0;
    a1_view[10] = 0;
    a1_view[12] = 0;
    a1_view[13] = 0;
    a1_view[14] = 0;
    a1_view[20] = 0;
    a1_view[21] = 0;
    a1_view[22] = 0;
    a1_view[24] = 0;
    a1_view[25] = 0;
    a1_view[26] = 0;
    a1_view[28] = 0;
    a1_view[29] = 0;
    a1_view[30] = 0;
    return result;
}

sint32 GameSysIsTime(sint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x80016AE0u, "SCUS_942.40");
    return (*SF_DRAFT_PTR(uint32, SF_UPSTREAM_EXE_TICK_ADDR)) - a1 >= a2;
}

sint32 getShift(sint32 a1)
{
    FUNCTION_MARKER(0x80055530u, "SCUS_942.40");

    int i;

    for (i = 0; a1 > 0; ++i)
        a1 >>= 1;
    return i - 1;
}

void JoystickDirInputDeactivate(uint32 value, sint8 flag)
{
    FUNCTION_MARKER(0x8003550Cu, "SCUS_942.40");
    SF_UPSTREAM_W32(SF_UPSTREAM_DIR_INPUT_STATE_ADDR, value);
    *SF_DRAFT_PTR(uint8, SF_UPSTREAM_DIR_INPUT_STATE_ADDR + 4u) = (uint8)flag;
}

uint32 _spu_getInTransfer(void)
{
    FUNCTION_MARKER(0x800FB08Cu, "SCUS_942.40");

    return (*SF_DRAFT_PTR(uint32, SF_UPSTREAM_SPU_IN_TRANSFER_ADDR)) != 1;
}

void EGSDisplayPointSourceFrame(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800CD61Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(_DWORD, (a1 + 4)) = a2;
}

void EGSDisplayFlashlightFrame(sint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800CD710u, "SCUS_942.40");
    *SF_DRAFT_PTR(_DWORD, (a1 + 4)) = (uint8)a3 != 0;
    *SF_DRAFT_PTR(_DWORD, (a1 + 8)) = a2;
}

sint32 EGSDisplayGetPointSector(uint32 a1)
{
    FUNCTION_MARKER(0x800CCCD4u, "SCUS_942.40");
    const sint32 *position = SF_DRAFT_PTR(sint32, a1);
    uint32 node = SF_UPSTREAM_R32(SF_UPSTREAM_SECTOR_LIST_HEAD_ADDR);
    while (node != 0u)
    {
        uint32 object = SF_UPSTREAM_R32(node);
        uint32 region = SF_UPSTREAM_R32(object + 16u);
        if ((SF_UPSTREAM_R32(region + 40u) & 0x1000000u) != 0u)
        {
            sint32 type = SF_UPSTREAM_RS16(SF_UPSTREAM_R32(region + 32u) + 2u);
            if (type != -1 && type != 240)
            {
                sint32 x = position[0];
                if (SF_UPSTREAM_RS32(region) < x && x < SF_UPSTREAM_RS32(region + 16u))
                {
                    sint32 z = position[2];
                    if (SF_UPSTREAM_RS32(region + 8u) < z && z < SF_UPSTREAM_RS32(region + 24u))
                        return (sint32)object;
                }
            }
        }
        node = SF_UPSTREAM_R32(node + 8u);
    }
    return 0;
}

sint32 GameCameraGetPrimaryGobj(void)
{
    FUNCTION_MARKER(0x80020714u, "SCUS_942.40");
    return (*SF_DRAFT_PTR(uint32, SF_UPSTREAM_PRIMARY_GOBJ_ADDR));
}

void JoystickActivate(void)
{
    FUNCTION_MARKER(0x800354FCu, "SCUS_942.40");
    SF_UPSTREAM_W8(SF_UPSTREAM_JOYSTICK_ACTIVATE_STATE_ADDR, 0u);
}

void JoystickDeactivateMenu(sint8 value)
{
    FUNCTION_MARKER(0x8003558Cu, "SCUS_942.40");
    SF_UPSTREAM_W8(SF_UPSTREAM_JOYSTICK_MENU_STATE_ADDR, (uint8)value);
}

uint32 EGSMemAvail(void)
{
    FUNCTION_MARKER(0x800DE3FCu, "SCUS_942.40");
    return SF_UPSTREAM_R32(SF_UPSTREAM_STATIC_CURRENT_ADDR) - SF_UPSTREAM_R32(SF_UPSTREAM_STATIC_BASE_ADDR);
}

void UnpauseTerrainStream(void)
{
    FUNCTION_MARKER(0x80082EC0u, "SCUS_942.40");
    SF_UPSTREAM_W8(SF_UPSTREAM_TERRAIN_PAUSE_ADDR, 0u);
    SF_UPSTREAM_W8(SF_UPSTREAM_CD_ERROR_ADDR, 0u);
}

sint32 GetVoiceFromField(sint32 mask, uint32 selector)
{
    sint32 found;
    sint32 voice;
    sint32 bits;
    FUNCTION_MARKER(0x800C3470u, "SCUS_942.40");
    found = -1;
    voice = 0;
    do
    {
        bits = mask >> voice;
        if ((bits & 1) != 0 && ++found == (sint16)selector)
            return (sint16)voice;
    } while (++voice < 24);
    return -1;
}

sint32 SysSoundIsXAPlaying(void)
{
    FUNCTION_MARKER(0x8006C180u, "SCUS_942.40");
    return (uint8)SF_UPSTREAM_PLAYING_XA();
}

uint32 ClearMIDIMuteStatus(void)
{
    FUNCTION_MARKER(0x800C5D34u, "SCUS_942.40");
    int v0;
    int *result;

    v0 = 15;
    result = SF_DRAFT_PTR(int, SF_UPSTREAM_MIDI_MUTE_LAST_ADDR);
    do
    {
        *result = 0;
        --v0;
        --result;
    } while (v0 >= 0);
    return SF_UPSTREAM_GUEST_ADDRESS(result);
}

sint32 SetGlobalExcite(uint8 a1)
{
    FUNCTION_MARKER(0x800C5D04u, "SCUS_942.40");
    if (a1 >= 0x80u)
        a1 = 127;
    SF_UPSTREAM_W32(SF_UPSTREAM_EXCITE_ADDR, a1);
    return a1;
}

sint32 GetGlobalExcite(void)
{
    FUNCTION_MARKER(0x800C5D28u, "SCUS_942.40");
    return *SF_DRAFT_PTR(uint8, SF_UPSTREAM_EXCITE_ADDR);
}

sint32 SysSetMusicExciteLevel(uint8 a1)
{
    FUNCTION_MARKER(0x8006CF48u, "SCUS_942.40");
    return SetGlobalExcite(a1);
}

sint32 SysUpdateMusicExciteLevel(sint32 a1)
{
    FUNCTION_MARKER(0x8006CF68u, "SCUS_942.40");
    int v2;
    v2 = (uint8)GetGlobalExcite();
    if (a1 < v2)
        v2 -= 5;
    if (v2 < a1)
        v2 = a1;
    return SetGlobalExcite((uint8)v2);
}

sint32 JoystickIsDirInputDeactivated(void)
{
    FUNCTION_MARKER(0x80035524u, "SCUS_942.40");
    int v0;
    v0 = 0;
    if (SF_UPSTREAM_R32(SF_UPSTREAM_DIR_INPUT_STATE_ADDR) ||
        *SF_DRAFT_PTR(uint8, SF_UPSTREAM_DIR_INPUT_STATE_ADDR + 4u) == 1 ||
        SF_UPSTREAM_R32(SF_UPSTREAM_DIR_INPUT_MODE_ADDR) == 5 ||
        SF_UPSTREAM_R32(SF_UPSTREAM_DIR_INPUT_MODE_ADDR) == 7 ||
        *SF_DRAFT_PTR(uint8, SF_UPSTREAM_JOYSTICK_ACTIVATE_STATE_ADDR) == 1)
        v0 = 1;
    return v0;
}

uint32 EGSMemInit(uint32 address)
{
    FUNCTION_MARKER(0x800DE388u, "SCUS_942.40");
    uint32 difference;
    uint32 end;
    SF_UPSTREAM_W32(SF_UPSTREAM_MEMORY_TOP_ADDR, address);
    difference = address - SF_UPSTREAM_HEAP_BOUNDARY_ADDR;
    SF_UPSTREAM_W32(SF_UPSTREAM_STATIC_BASE_ADDR, SF_UPSTREAM_HEAP_BOUNDARY_ADDR);
    end = difference + SF_UPSTREAM_HEAP_BOUNDARY_ADDR;
    SF_UPSTREAM_W32(SF_UPSTREAM_STATIC_CURRENT_ADDR, end);
    SF_UPSTREAM_W32(SF_UPSTREAM_STATIC_END_ADDR, end);
    return difference;
}

uint32 FindSoundBlockByID(sint32 a1)
{
    sint32 index;
    uint32 bank;
    FUNCTION_MARKER(0x800C2EE0u, "SCUS_942.40");
    for (index = 0; index < 16; ++index)
    {
        bank = SF_UPSTREAM_R32(SF_UPSTREAM_SOUND_BLOCKS_ADDR + 4u * index);
        if (bank != 0u && SF_UPSTREAM_R32(bank) == (uint32)a1)
            return bank;
    }
    return 0u;
}

sint32 FindSoundBlockByNum(sint32 a1)
{
    FUNCTION_MARKER(0x800C2F28u, "SCUS_942.40");
    sint32 index;
    uint32 bank;
    for (index = 0; index < 16; ++index)
    {
        bank = SF_UPSTREAM_R32(SF_UPSTREAM_SOUND_BLOCKS_ADDR + 4u * index);
        if (bank != 0u && SF_UPSTREAM_R32(bank + 8u) == (uint32)a1)
            return bank;
    }
    return 0;
}

sint32 FindMIDIByID(sint16 sequence_id)
{
    sint32 index;
    FUNCTION_MARKER(0x800C302Cu, "SCUS_942.40");
    for (index = 0; index < 6; ++index)
    {
        uint32 record = SF_UPSTREAM_R32(SF_UPSTREAM_MIDI_DESCRIPTORS_ADDR + 4u * (uint32)index);
        if (SF_UPSTREAM_RS16(record + 12u) == sequence_id)
            return index;
    }
    return -1;
}

uint32 FindMIDIDesc(sint32 a1)
{
    FUNCTION_MARKER(0x800C2FA8u, "SCUS_942.40");
    uint32 slot = SF_UPSTREAM_MIDI_DESCRIPTORS_ADDR;
    while (SF_UPSTREAM_R32(slot))
    {
        uint32 record = SF_UPSTREAM_R32(slot);
        if (SF_UPSTREAM_R32(record) == (uint32)a1)
            return record;
        slot += 4u;
    }
    return 0u;
}

sint32 EGSGeometry_GetFuzzyDistancePoint2Point(uint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800E0364u, "SCUS_942.40");
    sint32 v3;
    sint32 v4;
    sint32 v5;
    sint32 v6;
    sint32 v7;
    sint32 v8;
    sint32 v9;
    sint32 v10;
    sint32 v11;
    v3 = (sint32)(SF_UPSTREAM_R32(a1) - SF_UPSTREAM_R32(a2));
    if (v3 < 0)
        v3 = (sint32)(SF_UPSTREAM_R32(a2) - SF_UPSTREAM_R32(a1));
    v4 = (sint32)SF_UPSTREAM_R32(a1 + 4u);
    v5 = (sint32)SF_UPSTREAM_R32(a2 + 4u);
    v6 = (sint32)((uint32)v4 - (uint32)v5);
    if (v6 < 0)
        v6 = (sint32)((uint32)v5 - (uint32)v4);
    v7 = (sint32)SF_UPSTREAM_R32(a1 + 8u);
    v8 = (sint32)SF_UPSTREAM_R32(a2 + 8u);
    v9 = (sint32)((uint32)v7 - (uint32)v8);
    if (v9 < 0)
        v9 = (sint32)((uint32)v8 - (uint32)v7);
    if (v3 < v6)
    {
        v10 = v3;
        v3 = v6;
        v6 = v10;
    }
    if (v3 < v9)
    {
        v11 = v3;
        v3 = v9;
        v9 = v11;
    }
    SF_UPSTREAM_W32(a3, (uint32)v3 +
        (uint32)((sint32)((uint32)v6 + (uint32)v9) >> 2));
    return 0;
}

sint32 MovementGobjUpdateMovement(sint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x80049690u, "SCUS_942.40");
    uint32 *v3;
    uint32 v5;
    uint32 v6;
    uint32 v7;
    uint32 v8;
    uint32 v9;
    uint32 v10;
    uint32 v11;
    uint32 v12;
    uint32 v13;
    uint32 v14;
    uint32 v15;
    uint32 v16;
    uint32 v17;
    uint32 v18;
    uint32 v19;
    uint32 v20;
    uint32 v21;
    uint32 v22;
    v3 = SF_DRAFT_PTR(uint32, SF_UPSTREAM_R32((uint32)a1 + 12u));
    if ((uint8)a2)
    {
        v3[20] += v3[24];
        v5 = v3[21];
        v6 = v3[25];
        v7 = v3[22];
        v8 = v3[26];
        v3[21] = v5 + v6;
        v9 = v3[20];
        v10 = v3[28];
        v3[22] = v7 + v8;
        v11 = v3[21];
        v12 = v3[29];
        v3[20] = v9 + v10;
        v13 = v3[22] + v3[30];
        v3[21] = v11 + v12;
        v3[22] = v13;
    }
    if ((uint8)a3)
    {
        v3[52] += v3[56];
        v14 = v3[53];
        v15 = v3[57];
        v16 = v3[54];
        v17 = v3[58];
        v3[53] = v14 + v15;
        v18 = v3[52];
        v19 = v3[60];
        v3[54] = v16 + v17;
        v20 = v3[53];
        v21 = v3[61];
        v3[52] = v18 + v19;
        v22 = v3[54] + v3[62];
        v3[53] = v20 + v21;
        v3[54] = v22;
    }
    return 1;
}

sint32 MovementBasicInfoUpdateCurrent(uint32 a1)
{
    FUNCTION_MARKER(0x80048420u, "SCUS_942.40");
    typedef struct { uint32 words[4]; } FourWords;
    FourWords *record = SF_DRAFT_PTR(FourWords, a1);
    record[0] = record[4];
    record[1] = record[5];
    record[2] = record[6];
    record[3] = record[7];
    return 1;
}

uint32 EGSDisplayHAGetHipMotionArray(sint32 a1)
{
    uint32 block = SF_UPSTREAM_R32((uint32)a1 + 12u);
    sint32 tag = SF_UPSTREAM_RS32(block - 4u);
    if ((uint16)tag == 0xefefu)
    {
        uint32 header = block - (((tag >> 8) & 0xff00u) + ((uint32)tag >> 24));
        if (*SF_DRAFT_PTR(uint8, header) == 234u)
            return header + 4u;
    }
    return 0u;
}

sint32 EGSDisplayHAStop(sint32 a1, sint32 a2)
{
    uint32 callback, flags;
    sint32 payload = SF_UPSTREAM_HA_LOOKUP(a1, a2);
    if (!payload)
        return 45;
    if (SF_UPSTREAM_RS32((uint32)payload + 32u) < 0)
    {
        callback = SF_UPSTREAM_R32((uint32)payload + 28u);
        if (callback)
            SF_UPSTREAM_CALLBACK3(callback, (uint32)a1, 0x80000000u,
                SF_UPSTREAM_R32((uint32)payload + 36u));
    }
    SF_UPSTREAM_LIST_DETACH((uint32)a1 + 32u, SF_UPSTREAM_R32((uint32)payload));
    *SF_DRAFT_PTR(sint16, (uint32)payload + 4u) = -1;
    flags = SF_UPSTREAM_R32((uint32)payload + 8u);
    SF_UPSTREAM_W32((uint32)payload, 0u);
    SF_UPSTREAM_W32((uint32)payload + 44u, 0xffffffffu);
    SF_UPSTREAM_W32((uint32)payload + 8u, flags & 0xafffffffu);
    return 0;
}

sint32 EGSDisplayGetHA(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800CB6DCu, "SCUS_942.40");
    uint32 node = SF_UPSTREAM_R32((uint32)a1 + 32u);
    while (node)
    {
        uint32 payload = SF_UPSTREAM_R32(node);
        if (a2 < 0 || SF_UPSTREAM_RS16(payload + 4u) == a2)
            return (sint32)payload;
        node = SF_UPSTREAM_R32(node + 8u);
    }
    return 0;
}

void EGSDisplayRegisterInfraredModel(uint32 model)
{
    FUNCTION_MARKER(0x800D0D90u, "SCUS_942.40");
    SF_UPSTREAM_INFRARED_MODEL = model;
}

uint32 TextSetWindowColor(uint8 index, sint8 red, sint8 green, sint8 blue)
{
    SfTextWindowView20 *window = sf_upstream_window_for_index(index);
    if (window)
    {
        window->color[0] = (uint8)red;
        window->color[1] = (uint8)green;
        window->color[2] = (uint8)blue;
    }
    return SF_UPSTREAM_GUEST_ADDRESS(window);
}

sint32 InterfaceSetRadarWorldRadius(sint32 a1)
{
    FUNCTION_MARKER(0x8003B2A4u, "SCUS_942.40");
    sint32 divisor = (sint32)((uint32)a1 << 5);
    sint32 horizontal, vertical;
#ifndef SF_PS1_MATCHING
    if (!divisor)
        _break(7u, 0u);
#endif
    horizontal = 98304 / divisor;
    vertical = -81920 / divisor;
    *SF_DRAFT_PTR(sint16, SF_UPSTREAM_RADAR_HORIZONTAL_SCALE_ADDR) = (sint16)horizontal;
    *SF_DRAFT_PTR(sint16, SF_UPSTREAM_RADAR_VERTICAL_SCALE_ADDR) = (sint16)vertical;
    return vertical;
}
