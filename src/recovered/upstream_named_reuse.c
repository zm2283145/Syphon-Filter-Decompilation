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
