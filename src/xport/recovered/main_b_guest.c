#include "game_draft.h"

/* Guest-memory implementations of main-b reconstructions (retail MAIN at or
 * above 0x80088000). Callees keep their existing port entries; entries without
 * a port body go through the address-call boundary. Names follow SIPHON.MAP.
 * Globals: 0x8010E1EC gEGSIdentityMatrix, 0x801163F6 gRevDepth,
 * 0x801163F8 gReverbOn, 0x80116400 gReverbWaiting, GP+2152 gFaceCache,
 * 0x80131218 gFaceList. */

sint32 sf_DrawSync(sint32 mode);
sint32 sf_EGSMath_VectorApplyReverseMatrix(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right);
sint32 sf_EGSFrameSetRotationYXZ(sint32 a1, sint32 a2, sint32 a3);
sint32 sf_EGSFrameSetRotationMatrix(sint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameSetMatrix(uint32 a1, uint32 a2, sint32 a3);
void sf_EGSFaceListInit(sint32 a1, sint16 a2);
sint32 sub_800C4B1C(sint16 a1, sint32 a2, sint32 a3);
uint32 sub_800CB7B0(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint16 a9);

void sf_EGSDisplayBuildTile1(uint32 packet, uint32 color, uint32 xy)
{
    FUNCTION_MARKER(0x800C816Cu, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, packet)[1] = 0u;
    SF_DRAFT_PTR(uint32, packet)[2] = 0x02000000u;
    SF_DRAFT_PTR(uint32, packet)[3] = color | 0x68000000u;
    SF_DRAFT_PTR(uint32, packet)[4] = xy;
}

uint32 sf_EGSDisplayNoSort(void)
{
    FUNCTION_MARKER(0x800CDB60u, "SCUS_942.40");
    sf_DrawSync(0);
    return 0u;
}

uint32 sf_EGSDisplayHAStart2(uint32 a1, uint32 a2, uint32 a3, uint32 a4)
{
    FUNCTION_MARKER(0x800CB948u, "SCUS_942.40");
    return sub_800CB7B0((sint32)a1, (sint32)a2, (sint32)a3, (sint32)a4, 30);
}

uint32 sf_EGSDisplayHAStart(uint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800CB96Cu, "SCUS_942.40");
    return sub_800CB7B0((sint32)a1, (sint32)a2, (sint32)a3, 0, 30);
}

void sf_EGSFastInitFaceList(void)
{
    FUNCTION_MARKER(0x800CC700u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, SF_DRAFT_GP + 2152u) = 0x80131218u;
    sf_EGSFaceListInit((sint32)0x80131218u, 150);
}

uint32 sf_EGSFrameRotateLocalYXZ(uint32 frame, uint32 angles)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x800DBED8u, "SCUS_942.40");
    arguments[0] = frame;
    arguments[1] = frame;
    arguments[2] = angles;
    return sf_draft_call(0x800DBD18u, 3u, arguments);
}

uint32 sf_EGSFrameSetRotationLocalYXZ(uint32 frame, uint32 angles)
{
    FUNCTION_MARKER(0x800DBF74u, "SCUS_942.40");
    return (uint32)sf_EGSFrameSetRotationYXZ((sint32)frame, (sint32)frame, (sint32)angles);
}

uint32 sf_EGSFrameSetIdentityRotationMatrix(uint32 frame, uint32 reference)
{
    FUNCTION_MARKER(0x800DC6E0u, "SCUS_942.40");
    return (uint32)sf_EGSFrameSetRotationMatrix((sint32)frame, reference, 0x8010E1ECu);
}

uint32 sf_EGSFrameSetIdentityMatrix(uint32 frame, uint32 reference)
{
    FUNCTION_MARKER(0x800DC708u, "SCUS_942.40");
    return (uint32)sf_EGSFrameSetMatrix(frame, reference, (sint32)0x8010E1ECu);
}

sint32 sf_EGSGeometry_ReverseTransformPoint(sint32 a1, sint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800E22F0u, "SCUS_942.40");
    sf_EGSMath_VectorApplyReverseMatrix(a1, a2, a3);
    return 0;
}

uint32 sf_EGSGeometry_TransformVector(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2310u, "SCUS_942.40");
    sf_ApplyMatrixLV(matrix, input, output);
    return 0u;
}

uint32 sf_EGSDeviceControllerStop(void)
{
    FUNCTION_MARKER(0x800D86A4u, "SCUS_942.40");
    (void)sf_draft_call(0x800FF474u, 0u, NULL);
    return 0u;
}

sint32 sf_ResetMIDICallback(void)
{
    FUNCTION_MARKER(0x800C5D68u, "SCUS_942.40");
    sub_800C4B1C(-1, 0, 0);
    return 0;
}

sint32 sf_ReverbOff(void)
{
    FUNCTION_MARKER(0x800C2C68u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint16, 0x801163F8u) = 0u;
    *SF_DRAFT_PTR(uint16, 0x80116400u) = 0u;
    return sf_SsUtSetReverbDepth(0, 0);
}

sint32 sf_ReverbOn(void)
{
    sint16 depth;

    FUNCTION_MARKER(0x800C2C38u, "SCUS_942.40");
    depth = *SF_DRAFT_PTR(sint16, 0x801163F6u);
    *SF_DRAFT_PTR(uint16, 0x801163F8u) = 1u;
    *SF_DRAFT_PTR(uint16, 0x80116400u) = 0u;
    return sf_SsUtSetReverbDepth(depth, depth);
}
