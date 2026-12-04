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
uint32 sf_EGSDisplayHAStart3(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint16 a9);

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
    return sf_EGSDisplayHAStart3((sint32)a1, (sint32)a2, (sint32)a3, (sint32)a4, 30);
}

uint32 sf_EGSDisplayHAStart(uint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x800CB96Cu, "SCUS_942.40");
    return sf_EGSDisplayHAStart3((sint32)a1, (sint32)a2, (sint32)a3, 0, 30);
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

sint32 sf_EGSAnimInitBox(uint32 a1, uint32 a2);
sint32 sf_EGSFileClose(sint32 a1);

void sf_EGSDisplayGetLoad(uint32 c, uint32 g, uint32 p, uint32 error)
{
    FUNCTION_MARKER(0x800CD5D4u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint16, c) = *SF_DRAFT_PTR(uint16, 0x80116494u);
    *SF_DRAFT_PTR(uint16, g) = *SF_DRAFT_PTR(uint16, 0x80116496u);
    *SF_DRAFT_PTR(uint16, p) = *SF_DRAFT_PTR(uint16, 0x80116498u);
    *SF_DRAFT_PTR(uint32, error) = 0x80116A28u;
}

sint32 sf_FileCloseFog(void)
{
    FUNCTION_MARKER(0x800DEC48u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, 0x8011661Cu) != 0u) {
        sf_EGSFileClose((sint32)0x80116618u);
        *SF_DRAFT_PTR(uint32, 0x8011661Cu) = 0u;
    }
    return 0;
}

sint32 sf_NextFreeVAB(void)
{
    sint32 i;

    FUNCTION_MARKER(0x800C2F70u, "SCUS_942.40");
    for (i = 0; i < 16; i++)
        if (SF_DRAFT_PTR(uint32, 0x801311B0u)[i] == 0u)
            return i;
    return -1;
}

sint32 sf_NextFreeMIDI(void)
{
    sint32 i;

    FUNCTION_MARKER(0x800C2FF4u, "SCUS_942.40");
    for (i = 0; i < 6; i++)
        if (SF_DRAFT_PTR(uint32, 0x8012FF98u)[i] == 0u)
            return i;
    return -1;
}

sint32 sf_NextFreeXA(void)
{
    sint32 i;

    FUNCTION_MARKER(0x800C3074u, "SCUS_942.40");
    for (i = 0; i < 6; i++)
        if (SF_DRAFT_PTR(uint32, 0x8012FBF0u)[i] == 0u)
            return i;
    return -1;
}

uint32 sf_EGSDisplayAddGLine(uint32 owner, uint32 line)
{
    FUNCTION_MARKER(0x800C7AA4u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, line + 20u) = sf_EGSListAdd(owner + 148u, line);
    return 0u;
}

sint32 sf_EGSAnimHideDetailDef(sint32 a1)
{
    uint32 owner;

    FUNCTION_MARKER(0x800D8FD4u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8, (uint32)a1 + 10u) &= 0xFBu;
    owner = *SF_DRAFT_PTR(uint32, (uint32)a1 + 16u);
    return sf_EGSAnimInitBox(owner, *SF_DRAFT_PTR(uint32, owner + 32u));
}

uint32 sf_EGSMath_VectorScaleByPowerOf2(uint32 input, uint32 shift, uint32 output)
{
    FUNCTION_MARKER(0x800D9BD8u, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, output)[0] = SF_DRAFT_PTR(uint32, input)[0] << (shift & 31u);
    SF_DRAFT_PTR(uint32, output)[1] = SF_DRAFT_PTR(uint32, input)[1] << (shift & 31u);
    SF_DRAFT_PTR(uint32, output)[2] = SF_DRAFT_PTR(uint32, input)[2] << (shift & 31u);
    return 0u;
}

void sf_EGSHAnimationInit(void)
{
    sint32 i;

    FUNCTION_MARKER(0x800CB5F8u, "SCUS_942.40");
    for (i = 0; i < 14; i++)
        *SF_DRAFT_PTR(uint32, 0x8012AE50u + (uint32)i * 172u) = 0u;
}

void sf_InitDamagePolys(void)
{
    sint32 i;

    FUNCTION_MARKER(0x800CCDA8u, "SCUS_942.40");
    for (i = 0; i < 60; i++)
        *SF_DRAFT_PTR(uint32, 0x8012E130u + 32u + (uint32)i * 56u) = 0u;
    *SF_DRAFT_PTR(uint32, 0x801164D4u) = 0u;
}

void sf_InitImages(void)
{
    sint32 i;

    FUNCTION_MARKER(0x800D0000u, "SCUS_942.40");
    for (i = 0; i < 5; i++)
        *SF_DRAFT_PTR(uint32, 0x8012DFD8u + 4u + (uint32)i * 68u) = 0u;
    *SF_DRAFT_PTR(uint32, 0x80116538u) = 0u;
}
uint32 sf_EGSFrameRotateParentYXZ(uint32 frame, uint32 value)
{
    uint32 node, relative;

    FUNCTION_MARKER(0x800DBEFCu, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    relative = node != 0u ? *SF_DRAFT_PTR(uint32, node + 32u) : 0u;
    { uint32 arguments[3]; arguments[0] = frame; arguments[1] = relative; arguments[2] = value; return sf_draft_call(0x800DBD18u, 3u, arguments); }
}
uint32 sf_EGSFrameRevolveParentYXZ(uint32 frame, uint32 value)
{
    uint32 node, relative;

    FUNCTION_MARKER(0x800DBF38u, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    relative = node != 0u ? *SF_DRAFT_PTR(uint32, node + 32u) : 0u;
    { uint32 arguments[3]; arguments[0] = frame; arguments[1] = relative; arguments[2] = value; return sf_draft_call(0x800DBDF8u, 3u, arguments); }
}
sint32 sf_EGSFrameSetRotationParentYXZ(sint32 a1, sint32 a2)
{
    uint32 frame = (uint32)a1, value = (uint32)a2, node, relative;

    FUNCTION_MARKER(0x800DBF98u, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    relative = node != 0u ? *SF_DRAFT_PTR(uint32, node + 32u) : 0u;
    return sf_EGSFrameSetRotationYXZ((sint32)frame, (sint32)relative, (sint32)value);
}
sint32 sf_EGSFrameSetRotationMatrixParent(sint32 object, uint32 vector)
{
    uint32 frame = (uint32)object, value = vector, node, relative;

    FUNCTION_MARKER(0x800DC07Cu, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    relative = node != 0u ? *SF_DRAFT_PTR(uint32, node + 32u) : 0u;
    return sf_EGSFrameSetRotationMatrix((sint32)frame, relative, value);
}
sint32 sf_EGSFrameSetMatrixParent(sint32 a1, sint32 a2)
{
    uint32 frame = (uint32)a1, value = (uint32)a2, node, relative;

    FUNCTION_MARKER(0x800DC3D0u, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    relative = node != 0u ? *SF_DRAFT_PTR(uint32, node + 32u) : 0u;
    return sf_EGSFrameSetMatrix(frame, relative, (sint32)value);
}
sint32 sf_EGSFrameSetPositionParent(uint32 object, uint32 vector)
{
    uint32 frame = object, value = vector, node, relative;

    FUNCTION_MARKER(0x800DC99Cu, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    relative = node != 0u ? *SF_DRAFT_PTR(uint32, node + 32u) : 0u;
    return sf_EGSFrameSetPosition(frame, relative, value);
}
uint32 sf_EGSFrameMoveParent(uint32 frame, uint32 value)
{
    uint32 node, relative;

    FUNCTION_MARKER(0x800DCA90u, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    relative = node != 0u ? *SF_DRAFT_PTR(uint32, node + 32u) : 0u;
    return (uint32)sf_EGSFrameMove(frame, relative, value);
}
uint32 sf_EGSGeometry_VectorGetXZAngleFromXAxis(uint32 vector, uint32 angle)
{
    FUNCTION_MARKER(0x800E0D54u, "SCUS_942.40");
    *SF_DRAFT_PTR(sint32, angle) = sf_ratan2((sint32)(0u - SF_DRAFT_PTR(uint32, vector)[2]), SF_DRAFT_PTR(sint32, vector)[0]);
    return 0u;
}
uint32 sf_EGSGeometry_VectorGetXYAngleFromYAxis(uint32 vector, uint32 angle)
{
    FUNCTION_MARKER(0x800E0DD0u, "SCUS_942.40");
    *SF_DRAFT_PTR(sint32, angle) = sf_ratan2((sint32)(0u - SF_DRAFT_PTR(uint32, vector)[0]), SF_DRAFT_PTR(sint32, vector)[1]);
    return 0u;
}
uint32 sf_EGSGeometry_VectorGetYZAngleFromZAxis(uint32 vector, uint32 angle)
{
    FUNCTION_MARKER(0x800E0E4Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(sint32, angle) = sf_ratan2((sint32)(0u - SF_DRAFT_PTR(uint32, vector)[1]), SF_DRAFT_PTR(sint32, vector)[2]);
    return 0u;
}
uint32 sf_EGSGeometry_VectorGetXYAngleFromXAxis(uint32 vector, uint32 angle)
{
    FUNCTION_MARKER(0x800E0D90u, "SCUS_942.40");
    *SF_DRAFT_PTR(sint32, angle) = sf_ratan2(SF_DRAFT_PTR(sint32, vector)[1], SF_DRAFT_PTR(sint32, vector)[0]);
    return 0u;
}
uint32 sf_EGSGeometry_VectorGetYZAngleFromYAxis(uint32 vector, uint32 angle)
{
    FUNCTION_MARKER(0x800E0E0Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(sint32, angle) = sf_ratan2(SF_DRAFT_PTR(sint32, vector)[2], SF_DRAFT_PTR(sint32, vector)[1]);
    return 0u;
}
sint32 sf_EGSDisplayDeleteGLine(uint32 view, uint32 line)
{
    FUNCTION_MARKER(0x800C7AD8u, "SCUS_942.40");
    if (line != 0u && *SF_DRAFT_PTR(uint32, line + 20u) != 0u) {
        sf_EGSListRemove(view + 148u, *SF_DRAFT_PTR(uint32, line + 20u));
        *SF_DRAFT_PTR(uint32, line + 20u) = 0u;
    }
    return 0;
}

sint32 sf_EGSDisplayAddSprite(sint32 a1, sint32 a2)
{
    uint32 view = (uint32)a1, sprite = (uint32)a2;

    FUNCTION_MARKER(0x800C7B20u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(sint32, view + 20u) <= 0)
        *SF_DRAFT_PTR(uint32, sprite + 40u) = sf_EGSListAdd(view + 144u, sprite);
    else
        *SF_DRAFT_PTR(uint32, sprite + 40u) = 0u;
    return 0;
}

sint32 sf_EGSDisplayDeleteSprite(sint32 a1, sint32 a2)
{
    uint32 view = (uint32)a1, sprite = (uint32)a2;

    FUNCTION_MARKER(0x800C7B68u, "SCUS_942.40");
    if (sprite != 0u && *SF_DRAFT_PTR(uint32, sprite + 40u) != 0u) {
        sf_EGSListRemove(view + 144u, *SF_DRAFT_PTR(uint32, sprite + 40u));
        *SF_DRAFT_PTR(uint32, sprite + 40u) = 0u;
    }
    return 0;
}

sint32 sf_EGSDisplayAddPoly(sint32 a1, uint32 a2)
{
    uint32 view = (uint32)a1;

    FUNCTION_MARKER(0x800C7BB0u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(sint32, view + 20u) <= 0)
        *SF_DRAFT_PTR(uint32, a2) = sf_EGSListAdd(view + 152u, a2);
    else
        *SF_DRAFT_PTR(uint32, a2) = 0u;
    return 0;
}

sint32 sf_EGSDisplayDeletePoly(sint32 a1, uint32 a2)
{
    uint32 view = (uint32)a1;

    FUNCTION_MARKER(0x800C7BF8u, "SCUS_942.40");
    if (a2 != 0u && *SF_DRAFT_PTR(uint32, a2) != 0u) {
        sf_EGSListRemove(view + 152u, *SF_DRAFT_PTR(uint32, a2));
        *SF_DRAFT_PTR(uint32, a2) = 0u;
    }
    return 0;
}

sint32 sf_EGSDisplayStopTextureAnimation(uint32 animation)
{
    FUNCTION_MARKER(0x800CC8C0u, "SCUS_942.40");
    if (animation == 0u)
        return 0;
    if (*SF_DRAFT_PTR(uint32, animation) == 0u)
        return 0;
    sf_EGSListRemove(0x8011647Cu, *SF_DRAFT_PTR(uint32, animation));
    return 1;
}

void sf_EGSDisplayFlushCamera(uint32 view)
{
    FUNCTION_MARKER(0x800CDAF0u, "SCUS_942.40");
    sf_EGSListFlush(view + 140u);
    sf_EGSListFlush(view + 144u);
    sf_EGSListFlush(view + 148u);
    sf_EGSListFlush(view + 152u);
}

sint32 sf_EGSAnimGetTransformedZ(uint32 animation)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x800D90CCu, "SCUS_942.40");
    if (animation == 0u)
        return -1;
    arguments[0] = *SF_DRAFT_PTR(uint32, animation + 12u);
    (void)sf_draft_call(0x800C6F44u, 1u, arguments);
    arguments[0] = 0u;
    arguments[1] = 0u;
    arguments[2] = 0u;
    return (sint32)sf_draft_call(0x800C6F08u, 3u, arguments);
}

uint32 sf_EGSDisplayBuildPoly3FT(uint32 packet, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2)
{
    FUNCTION_MARKER(0x800C7C6Cu, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, packet)[1] = 0u;
    SF_DRAFT_PTR(uint32, packet)[2] = 0x07000000u;
    SF_DRAFT_PTR(uint32, packet)[3] = colour | 0x24000000u;
    SF_DRAFT_PTR(uint32, packet)[4] = xy0;
    SF_DRAFT_PTR(uint32, packet)[5] = uv0;
    SF_DRAFT_PTR(uint32, packet)[6] = xy1;
    SF_DRAFT_PTR(uint32, packet)[7] = uv1;
    SF_DRAFT_PTR(uint32, packet)[8] = xy2;
    SF_DRAFT_PTR(uint32, packet)[9] = uv2;
    return 0u;
}

sint32 sf_EGSAnimGunFlash2(sint32 a1, sint32 a2, sint32 a3)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x800CCC8Cu, "SCUS_942.40");
    arguments[0] = (uint32)a1;
    arguments[1] = (uint32)a2;
    arguments[2] = (uint32)a3;
    (void)sf_draft_call(0x800CCC08u, 3u, arguments);
    *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, (uint32)a1 + 16u) + 28u) = (uint32)a3 & 0xFFFFFFu;
    return 0;
}

uint32 sf_FindXAByID(sint32 id)
{
    sint32 i;
    uint32 block;

    FUNCTION_MARKER(0x800C30ACu, "SCUS_942.40");
    for (i = 0; i < 6; i++) {
        block = SF_DRAFT_PTR(uint32, 0x8012FBF0u)[i];
        if (*SF_DRAFT_PTR(sint32, block) == id)
            return block;
    }
    return 0u;
}

uint32 sf_FindFreeHAnimation(void)
{
    sint32 i;

    FUNCTION_MARKER(0x800CB61Cu, "SCUS_942.40");
    for (i = 0; i < 14; i++)
        if (*SF_DRAFT_PTR(uint32, 0x8012AE50u + (uint32)i * 172u) == 0u)
            return 0x8012AE50u + (uint32)i * 172u;
    return 0u;
}

void sf_EGSDisplayResetOTs(void)
{
    sint32 i, count;

    FUNCTION_MARKER(0x800CDB80u, "SCUS_942.40");
    count = (sint32)*SF_DRAFT_PTR(uint16, 0x8011644Cu) * 2;
    for (i = 0; i < count; i++)
        *SF_DRAFT_PTR(uint32, 0x8013D560u + (uint32)i * 20u) = 0u;
}
void sf_ReleaseOneSoundBlock(uint32 block)
{
    uint32 arguments[1];
    sint32 vab;

    FUNCTION_MARKER(0x800BF9E4u, "SCUS_942.40");
    arguments[0] = block;
    (void)sf_draft_call(0x800C2AA8u, 1u, arguments);
    arguments[0] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, block + 8u);
    (void)sf_draft_call(0x800FDB94u, 1u, arguments);
    vab = *SF_DRAFT_PTR(sint32, block + 8u);
    SF_DRAFT_PTR(uint32, 0x801311B0u)[vab] = 0u;
}

sint32 sf_EGSAnimOnScreen(uint32 anim)
{
    uint32 arguments[2];

    FUNCTION_MARKER(0x800CD588u, "SCUS_942.40");
    arguments[0] = *SF_DRAFT_PTR(uint16, 0x8012D69Cu);
    (void)sf_draft_call(0x800E95B4u, 1u, arguments);
    arguments[0] = *SF_DRAFT_PTR(uint32, anim + 12u);
    (void)sf_draft_call(0x800C6F44u, 1u, arguments);
    arguments[0] = 8192u;
    arguments[1] = 240u;
    return (sint32)sf_draft_call(0x800D1898u, 2u, arguments);
}

sint32 sf_EGSGeometry_VectorToRotationMatrix(uint32 a1, sint32 a2, uint32 a3)
{
    uint32 arguments[3];
    uint32 unit[4];
    uint32 unit_address = sf_draft_guest_address(unit);

    FUNCTION_MARKER(0x800E1244u, "SCUS_942.40");
    arguments[0] = a1;
    arguments[1] = unit_address;
    (void)sf_draft_call(0x800C720Cu, 2u, arguments);
    arguments[0] = unit_address;
    arguments[1] = (uint32)a2;
    arguments[2] = a3;
    (void)sf_draft_call(0x800E1088u, 3u, arguments);
    return 1;
}

sint32 sf_EGSDisplayGetAnimSector(sint32 a1)
{
    uint32 arguments[1];
    uint32 sector;

    FUNCTION_MARKER(0x800CFA20u, "SCUS_942.40");
    arguments[0] = (uint32)a1;
    sector = sf_draft_call(0x800CF98Cu, 1u, arguments);
    if (sector == 0u)
        return -1;
    if (*SF_DRAFT_PTR(uint32, sector) == 0u)
        return -1;
    return *SF_DRAFT_PTR(sint16, *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, sector + 16u) + 32u) + 2u);
}

sint32 sf_EGSGeometryFIX_VectorGetAngleFromYZPlane(uint32 vector, uint32 angle)
{
    uint32 arguments[2];
    sint32 yz = 0;

    FUNCTION_MARKER(0x800E0CC4u, "SCUS_942.40");
    arguments[0] = vector;
    arguments[1] = sf_draft_guest_address(&yz);
    (void)sf_draft_call(0x800DA2CCu, 2u, arguments);
    *SF_DRAFT_PTR(sint32, angle) = sf_ratan2(*SF_DRAFT_PTR(sint32, vector), yz);
    return 0;
}

sint32 sf_EGSGeometry_FaceGetUnitNormal(uint32 face)
{
    uint32 arguments[2];
    sint32 result;

    FUNCTION_MARKER(0x800E1D18u, "SCUS_942.40");
    arguments[0] = face;
    result = (sint32)sf_draft_call(0x800E1D6Cu, 1u, arguments);
    if (result == 0) {
        arguments[0] = face + 68u;
        arguments[1] = face + 68u;
        (void)sf_draft_call(0x800C720Cu, 2u, arguments);
        *SF_DRAFT_PTR(uint8, face + 84u) = 1u;
    }
    return result;
}

sint32 sf_EGSGeometryINT_VectorToAngleYX(uint32 vector, uint32 angles)
{
    uint32 arguments[2];

    FUNCTION_MARKER(0x800E0F90u, "SCUS_942.40");
    SF_DRAFT_PTR(sint32, angles)[1] = sf_ratan2(SF_DRAFT_PTR(sint32, vector)[0], SF_DRAFT_PTR(sint32, vector)[2]);
    arguments[0] = vector;
    arguments[1] = angles;
    (void)sf_draft_call(0x800E0B8Cu, 2u, arguments);
    SF_DRAFT_PTR(sint32, angles)[2] = 0;
    return 0;
}

sint32 sf_EGSFrameCreateWithNode(uint32 a1, sint32 a2)
{
    uint32 arguments[2];
    sint32 result;

    FUNCTION_MARKER(0x800DB5ECu, "SCUS_942.40");
    arguments[0] = a1;
    arguments[1] = (uint32)a2;
    result = (sint32)sf_draft_call(0x800DB558u, 2u, arguments);
    if (result != 0)
        return result;
    arguments[0] = *SF_DRAFT_PTR(uint32, a1);
    arguments[1] = (uint32)a2;
    result = (sint32)sf_draft_call(0x800DB648u, 2u, arguments);
    if (result != 0)
        return result;
    return 0;
}

sint32 sf_EGSGeometryINT_GetDistancePointToPoint(uint32 a1, uint32 a2, uint32 a3)
{
    uint32 arguments[2];
    sint32 delta[3];

    FUNCTION_MARKER(0x800E0220u, "SCUS_942.40");
    delta[0] = (sint32)(SF_DRAFT_PTR(uint32, a1)[0] - SF_DRAFT_PTR(uint32, a2)[0]);
    delta[1] = (sint32)(SF_DRAFT_PTR(uint32, a1)[1] - SF_DRAFT_PTR(uint32, a2)[1]);
    delta[2] = (sint32)(SF_DRAFT_PTR(uint32, a1)[2] - SF_DRAFT_PTR(uint32, a2)[2]);
    arguments[0] = sf_draft_guest_address(delta);
    arguments[1] = a3;
    (void)sf_draft_call(0x800D9580u, 2u, arguments);
    return 0;
}

sint32 sf_EGSGeometryINT_GetXZDistancePoint2Point(uint32 first, uint32 second, uint32 output)
{
    uint32 arguments[2];
    sint32 delta[3];

    FUNCTION_MARKER(0x800E027Cu, "SCUS_942.40");
    delta[0] = (sint32)(SF_DRAFT_PTR(uint32, first)[0] - SF_DRAFT_PTR(uint32, second)[0]);
    delta[1] = 0;
    delta[2] = (sint32)(SF_DRAFT_PTR(uint32, first)[2] - SF_DRAFT_PTR(uint32, second)[2]);
    arguments[0] = sf_draft_guest_address(delta);
    arguments[1] = output;
    (void)sf_draft_call(0x800D9580u, 2u, arguments);
    return 0;
}

void sf_PlayMusicUnderscoreVolPanByID(sint32 id, sint32 a, sint32 b, sint32 c)
{
    uint32 arguments[4];
    uint32 block;

    FUNCTION_MARKER(0x800C0A14u, "SCUS_942.40");
    arguments[0] = (uint32)id;
    block = sf_draft_call(0x800C2EE0u, 1u, arguments);
    if (block != 0u) {
        arguments[0] = block;
        arguments[1] = (uint32)(sint32)(sint16)a;
        arguments[2] = (uint32)(sint32)(sint16)b;
        arguments[3] = (uint32)(sint32)(sint16)c;
        (void)sf_draft_call(0x800C087Cu, 4u, arguments);
    }
}

void sf_EGSDisplayBuildPoly4FTrans(uint32 packet, uint32 color, uint32 a2, uint32 a3, uint32 a4, uint32 a5, uint32 mode)
{
    FUNCTION_MARKER(0x800C7D28u, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, packet)[2] = 0x05000000u;
    SF_DRAFT_PTR(uint32, packet)[1] = 0u;
    SF_DRAFT_PTR(uint32, packet)[3] = color | 0x28000000u;
    SF_DRAFT_PTR(uint32, packet)[4] = a2;
    SF_DRAFT_PTR(uint32, packet)[5] = a3;
    SF_DRAFT_PTR(uint32, packet)[6] = a4;
    SF_DRAFT_PTR(uint32, packet)[7] = a5;
    if (mode < 4u) {
        SF_DRAFT_PTR(uint32, packet)[8] = mode;
        *SF_DRAFT_PTR(uint8, packet + 15u) |= 2u;
    } else {
        SF_DRAFT_PTR(uint32, packet)[8] = 4u;
    }
}

sint32 sf_EGSGeometry_IsIntersectPoint2BoundingBox(uint32 point, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 arguments[4];
    uint32 box[8];

    FUNCTION_MARKER(0x800E2DD0u, "SCUS_942.40");
    arguments[0] = a;
    arguments[1] = b;
    arguments[2] = sf_draft_guest_address(box);
    (void)sf_draft_call(0x800E2814u, 3u, arguments);
    arguments[0] = point;
    arguments[1] = sf_draft_guest_address(box);
    arguments[2] = c;
    arguments[3] = d;
    (void)sf_draft_call(0x800E26F4u, 4u, arguments);
    return 0;
}

sint32 sf_EGSGeometry_IsIntersectXZPoint2BoundingBox(uint32 point, uint32 a, uint32 b, uint32 c, uint32 d)
{
    uint32 arguments[4];
    uint32 box[8];

    FUNCTION_MARKER(0x800E2E34u, "SCUS_942.40");
    arguments[0] = a;
    arguments[1] = b;
    arguments[2] = sf_draft_guest_address(box);
    (void)sf_draft_call(0x800E2814u, 3u, arguments);
    arguments[0] = point;
    arguments[1] = sf_draft_guest_address(box);
    arguments[2] = c;
    arguments[3] = d;
    (void)sf_draft_call(0x800E279Cu, 4u, arguments);
    return 0;
}

void sf_PrepareMovieSound(void)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x800C2D4Cu, "SCUS_942.40");
    arguments[0] = 11u;
    arguments[1] = 0u;
    arguments[2] = 100u;
    arguments[0] = sf_draft_call(0x800C484Cu, 3u, arguments);
    (void)sf_draft_call(0x800C4978u, 1u, arguments);
    arguments[0] = 0u; arguments[1] = 0u; arguments[2] = 1u;
    (void)sf_draft_call(0x800F5C64u, 3u, arguments);
    arguments[0] = 0u; arguments[1] = 127u; arguments[2] = 127u;
    (void)sf_draft_call(0x800F74F4u, 3u, arguments);
    arguments[0] = 0u; arguments[1] = 1u; arguments[2] = 0u;
    (void)sf_draft_call(0x800F5C64u, 3u, arguments);
    *SF_DRAFT_PTR(uint16, 0x801163C2u) = 127u;
}

sint32 sf_EGSFrameRotationMatrixOrthonormalizeYXZ(uint32 frame)
{
    uint32 arguments[2];
    uint32 node;

    FUNCTION_MARKER(0x800DC610u, "SCUS_942.40");
    if (frame == 0u)
        return 24;
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    arguments[0] = node != 0u ? node : frame;
    arguments[1] = arguments[0];
    (void)sf_draft_call(0x800DA330u, 2u, arguments);
    if (node != 0u)
        *SF_DRAFT_PTR(uint8, *SF_DRAFT_PTR(uint32, frame + 32u) + 44u) = 1u;
    return 0;
}

sint32 sf_EGSFrameRotationMatrixOrthonormalize(uint32 frame)
{
    uint32 arguments[2];
    uint32 node;

    FUNCTION_MARKER(0x800DC678u, "SCUS_942.40");
    if (frame == 0u)
        return 24;
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    arguments[0] = node != 0u ? node : frame;
    arguments[1] = arguments[0];
    (void)sf_draft_call(0x800EA514u, 2u, arguments);
    if (node != 0u)
        *SF_DRAFT_PTR(uint8, *SF_DRAFT_PTR(uint32, frame + 32u) + 44u) = 1u;
    return 0;
}

void sf_ShutdownSound(void)
{
    uint32 arguments[2];

    FUNCTION_MARKER(0x800BFBFCu, "SCUS_942.40");
    *SF_DRAFT_PTR(uint16, 0x801163F8u) = 0u;
    *SF_DRAFT_PTR(uint16, 0x801163F4u) = 0u;
    *SF_DRAFT_PTR(uint16, 0x801163F6u) = 0u;
    (void)sf_draft_call(0x800F9CF4u, 0u, NULL);
    arguments[0] = 0u;
    (void)sf_draft_call(0x800F9B34u, 1u, arguments);
    sf_SsUtSetReverbDepth(0, 0);
    arguments[0] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, 0x801163F4u);
    (void)sf_draft_call(0x800F1624u, 1u, arguments);
    (void)sf_draft_call(0x800BF814u, 0u, NULL);
    (void)sf_draft_call(0x800C5ED4u, 0u, NULL);
    (void)sf_draft_call(0x800F29E4u, 0u, NULL);
    (void)sf_draft_call(0x800F5994u, 0u, NULL);
}

uint32 sf_SoundRegisterXA(uint32 xa)
{
    uint32 arguments[1];
    sint16 slot;

    FUNCTION_MARKER(0x800BF09Cu, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, 0x80116404u) != 0u) {
        slot = (sint16)sf_NextFreeXA();
        if (slot != -1) {
            SF_DRAFT_PTR(uint32, 0x8012FBF0u)[slot] = xa;
            arguments[0] = xa + 4u;
            *SF_DRAFT_PTR(uint32, xa + 132u) = sf_draft_call(0x8006AF74u, 1u, arguments);
            return xa;
        }
    }
    return 0u;
}

void sf_StopAllSoundsInBlock(uint32 resource)
{
    uint32 arguments[2];
    sint16 index;
    sint32 count;

    FUNCTION_MARKER(0x800C2AA8u, "SCUS_942.40");
    count = *SF_DRAFT_PTR(uint8, resource + 12u);
    for (index = 0; index < count; index++) {
        arguments[0] = resource;
        arguments[1] = (uint32)(sint32)index;
        (void)sf_draft_call(0x800C2900u, 2u, arguments);
    }
}

void sf_SetSoundNoteByNum(uint32 num, sint32 a, sint32 b, sint32 c, sint32 d)
{
    uint32 arguments[5];

    FUNCTION_MARKER(0x800C2710u, "SCUS_942.40");
    if (num < 16u && SF_DRAFT_PTR(uint32, 0x801311B0u)[num] != 0u) {
        arguments[0] = SF_DRAFT_PTR(uint32, 0x801311B0u)[num];
        arguments[1] = (uint32)(sint32)(sint16)a;
        arguments[2] = (uint32)(sint32)(sint16)b;
        arguments[3] = (uint32)(sint32)(sint16)c;
        arguments[4] = (uint32)(sint32)(sint16)d;
        (void)sf_draft_call(0x800C2234u, 5u, arguments);
    }
}

uint32 sf_EGSCollideGetUntransformedBox(uint32 object, uint32 output)
{
    uint32 result, y;

    FUNCTION_MARKER(0x800DE824u, "SCUS_942.40");
    result = sf_EGSAnimGetBox(object, 0u, output);
    if (result != 0u)
        return result;
    y = SF_DRAFT_PTR(uint32, output)[1];
    SF_DRAFT_PTR(uint32, output)[1] = 0u - SF_DRAFT_PTR(uint32, output)[5];
    SF_DRAFT_PTR(uint32, output)[5] = 0u - y;
    return 0u;
}

sint32 sf_EGSDisplayStartTextureAnimation(uint32 animation)
{
    FUNCTION_MARKER(0x800CC878u, "SCUS_942.40");
    if (animation != 0u) {
        *SF_DRAFT_PTR(uint32, animation) = sf_EGSListAdd(0x8011647Cu, animation);
        return 1;
    }
    return 0;
}

void sf_iSwitchReactivate(uint32 sw)
{
    uint32 arguments[8];
    uint8 flags;

    FUNCTION_MARKER(0x80091230u, "SCUS_942.40");
    if (sw == 0u)
        return;
    flags = *SF_DRAFT_PTR(uint8, sw);
    if ((flags & 0x40u) == 0u)
        return;
    *SF_DRAFT_PTR(uint8, sw) = (uint8)(flags & 0xDFu);
    arguments[0] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, sw + 2u);
    arguments[1] = 4u;
    (void)sf_draft_call(0x8008C358u, 2u, arguments);
    arguments[0] = 20u;
    arguments[1] = 3u;
    arguments[2] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, sw + 2u);
    arguments[3] = *SF_DRAFT_PTR(uint32, 0x80116AB0u);
    arguments[4] = 0u; arguments[5] = 0u; arguments[6] = 0u; arguments[7] = 0u;
    (void)sf_draft_call(0x80015364u, 8u, arguments);
}

uint32 sf_EGSDisplayHAStartUnique(uint32 frame, uint32 anim, uint32 loop)
{
    uint32 arguments[2];
    uint32 ha;

    FUNCTION_MARKER(0x800CB664u, "SCUS_942.40");
    ha = *SF_DRAFT_PTR(uint32, frame + 32u);
    if (ha != 0u) {
        arguments[0] = frame;
        arguments[1] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, *SF_DRAFT_PTR(uint32, ha) + 4u);
        (void)sf_draft_call(0x800CB994u, 2u, arguments);
    }
    return sf_EGSDisplayHAStart3((sint32)frame, (sint32)anim, (sint32)(loop & 0xFFu), 0, 30);
}

uint32 sf_EGSAnimCreateMasterAnim(uint32 a1, sint32 a2)
{
    uint32 arguments[3];
    uint32 master;

    FUNCTION_MARKER(0x800D8DE8u, "SCUS_942.40");
    if (a1 == 0u)
        return 0u;
    arguments[0] = a1;
    arguments[1] = 0u;
    arguments[2] = (uint32)a2;
    master = sf_draft_call(0x800D8B9Cu, 3u, arguments);
    if (((uint32)a2 & 0x1000000u) == 0u)
        (void)sf_EGSAnimInitBox(master, a1);
    *SF_DRAFT_PTR(uint32, master + 32u) = a1;
    return master;
}

void sf_EGSDisplayBuildPoly4GTrans(uint32 packet, uint32 c0, uint32 xy0, uint32 c1, uint32 xy1, uint32 c2, uint32 xy2, uint32 c3, uint32 xy3, uint32 mode)
{
    FUNCTION_MARKER(0x800C7F34u, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, packet)[1] = 0u;
    SF_DRAFT_PTR(uint32, packet)[2] = 0x08000000u;
    SF_DRAFT_PTR(uint32, packet)[3] = c0 | 0x38000000u;
    SF_DRAFT_PTR(uint32, packet)[4] = xy0;
    SF_DRAFT_PTR(uint32, packet)[6] = c1;
    SF_DRAFT_PTR(uint32, packet)[8] = xy1;
    SF_DRAFT_PTR(uint32, packet)[10] = c2;
    SF_DRAFT_PTR(uint32, packet)[5] = xy2;
    SF_DRAFT_PTR(uint32, packet)[7] = c3;
    SF_DRAFT_PTR(uint32, packet)[9] = xy3;
    if (mode < 4u) {
        SF_DRAFT_PTR(uint32, packet)[11] = mode;
        *SF_DRAFT_PTR(uint8, packet + 15u) |= 2u;
    } else {
        SF_DRAFT_PTR(uint32, packet)[11] = 4u;
    }
}

sint32 sf_EGSGeometry_RayToMatrix(uint32 ray, uint32 a1, uint32 matrix)
{
    uint32 arguments[3];
    uint32 unit[4];

    FUNCTION_MARKER(0x800E1290u, "SCUS_942.40");
    arguments[0] = ray + 16u;
    arguments[1] = sf_draft_guest_address(unit);
    (void)sf_draft_call(0x800C720Cu, 2u, arguments);
    arguments[0] = sf_draft_guest_address(unit);
    arguments[1] = a1;
    arguments[2] = matrix;
    (void)sf_draft_call(0x800E1088u, 3u, arguments);
    SF_DRAFT_PTR(uint32, matrix)[5] = SF_DRAFT_PTR(uint32, ray)[0];
    SF_DRAFT_PTR(uint32, matrix)[6] = SF_DRAFT_PTR(uint32, ray)[1];
    SF_DRAFT_PTR(uint32, matrix)[7] = SF_DRAFT_PTR(uint32, ray)[2];
    return 1;
}

sint32 sf_EGSGeometry_TransformPoint(uint32 point, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2274u, "SCUS_942.40");
    sf_ApplyMatrixLV(matrix, point, output);
    SF_DRAFT_PTR(uint32, output)[0] += SF_DRAFT_PTR(uint32, matrix)[5];
    SF_DRAFT_PTR(uint32, output)[1] += SF_DRAFT_PTR(uint32, matrix)[6];
    SF_DRAFT_PTR(uint32, output)[2] += SF_DRAFT_PTR(uint32, matrix)[7];
    return 0;
}

sint32 sf_EGSGeometry_IsIntersectBoundingBox2BoundingBox(uint32 a, uint32 b, uint32 c, uint32 d, uint32 margin, uint32 hit)
{
    uint32 arguments[4];
    uint32 first[8], second[8];

    FUNCTION_MARKER(0x800E2CD8u, "SCUS_942.40");
    arguments[0] = a; arguments[1] = b; arguments[2] = sf_draft_guest_address(first);
    (void)sf_draft_call(0x800E2814u, 3u, arguments);
    arguments[0] = c; arguments[1] = d; arguments[2] = sf_draft_guest_address(second);
    (void)sf_draft_call(0x800E2814u, 3u, arguments);
    arguments[0] = sf_draft_guest_address(first); arguments[1] = sf_draft_guest_address(second);
    arguments[2] = margin; arguments[3] = hit;
    (void)sf_draft_call(0x800E25D4u, 4u, arguments);
    return 0;
}

sint32 sf_EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(uint32 a, uint32 b, sint32 margin, uint32 hit)
{
    sint32 *first = SF_DRAFT_PTR(sint32, a), *second = SF_DRAFT_PTR(sint32, b);

    FUNCTION_MARKER(0x800E267Cu, "SCUS_942.40");
    if (second[4] + margin < first[0] || first[4] < second[0] - margin || second[6] + margin < first[2] || first[6] < second[2] - margin)
        *SF_DRAFT_PTR(uint8, hit) = 0u;
    else
        *SF_DRAFT_PTR(uint8, hit) = 1u;
    return 0;
}

sint32 sf_EGSGeometry_IsIntersectXZPoint2UnrotBox(uint32 point, uint32 box, sint32 margin, uint32 hit)
{
    sint32 *p = SF_DRAFT_PTR(sint32, point), *b = SF_DRAFT_PTR(sint32, box);

    FUNCTION_MARKER(0x800E279Cu, "SCUS_942.40");
    if (p[0] < b[0] - margin || b[4] + margin < p[0] || p[2] < b[2] - margin || b[6] + margin < p[2])
        *SF_DRAFT_PTR(uint8, hit) = 0u;
    else
        *SF_DRAFT_PTR(uint8, hit) = 1u;
    return 0;
}

sint32 sf_EGSGeometry_IsIntersectXZBoundingBox2BoundingBox(uint32 a, uint32 b, uint32 c, uint32 d, uint32 margin, uint32 hit)
{
    uint32 arguments[3];
    uint32 first[8], second[8];

    FUNCTION_MARKER(0x800E2D54u, "SCUS_942.40");
    arguments[0] = a; arguments[1] = b; arguments[2] = sf_draft_guest_address(first);
    (void)sf_draft_call(0x800E2814u, 3u, arguments);
    arguments[0] = c; arguments[1] = d; arguments[2] = sf_draft_guest_address(second);
    (void)sf_draft_call(0x800E2814u, 3u, arguments);
    return sf_EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(sf_draft_guest_address(first), sf_draft_guest_address(second), (sint32)margin, hit);
}

uint32 sf_EGSMath_VectorScaleDownByPowerOf2(uint32 input, uint32 shift, uint32 output)
{
    sint32 i, value;

    FUNCTION_MARKER(0x800D9C10u, "SCUS_942.40");
    for (i = 0; i < 3; i++) {
        value = SF_DRAFT_PTR(sint32, input)[i];
        if (value >= 0)
            SF_DRAFT_PTR(sint32, output)[i] = value >> (shift & 31u);
        else
            SF_DRAFT_PTR(sint32, output)[i] = (sint32)(0u - (uint32)((sint32)(0u - (uint32)value) >> (shift & 31u)));
    }
    return 0u;
}

sint32 sf_EGSGeometry_TransformSegment(uint32 segment, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2360u, "SCUS_942.40");
    sf_ApplyMatrixLV(matrix, segment, output);
    SF_DRAFT_PTR(uint32, output)[0] += SF_DRAFT_PTR(uint32, matrix)[5];
    SF_DRAFT_PTR(uint32, output)[1] += SF_DRAFT_PTR(uint32, matrix)[6];
    SF_DRAFT_PTR(uint32, output)[2] += SF_DRAFT_PTR(uint32, matrix)[7];
    sf_ApplyMatrixLV(matrix, segment + 16u, output + 16u);
    return 0;
}

sint32 sf_HMDInitOT(void)
{
    uint32 arguments[3];
    sint32 i;
    uint32 ot;

    FUNCTION_MARKER(0x800CFC08u, "SCUS_942.40");
    for (i = 0; i < 24; i++) {
        ot = 0x8012EE58u + (uint32)i * 20u;
        *SF_DRAFT_PTR(uint32, ot) = 8u;
        arguments[0] = 1024u;
        *SF_DRAFT_PTR(uint32, ot + 4u) = sf_draft_call(0x800DE414u, 1u, arguments);
        arguments[0] = 0u;
        arguments[1] = 0u;
        arguments[2] = ot;
        (void)sf_draft_call(0x800E9C44u, 3u, arguments);
    }
    return 24 * 1024;
}

void sf_EGSDisplaySetupTransformWorldToScreen(sint32 a1)
{
    uint32 camera = (uint32)a1, frame, arguments[1];
    sint32 i;

    FUNCTION_MARKER(0x800C8D98u, "SCUS_942.40");
    frame = *SF_DRAFT_PTR(uint32, camera);
    *SF_DRAFT_PTR(uint32, camera + 24u) = 0u;
    for (i = 0; i < 8; i++)
        SF_DRAFT_PTR(uint32, camera + 28u)[i] = SF_DRAFT_PTR(uint32, frame)[i];
    arguments[0] = *SF_DRAFT_PTR(uint16, camera + 4u);
    (void)sf_draft_call(0x800E95B4u, 1u, arguments);
    arguments[0] = camera + 104u;
    (void)sf_draft_call(0x800E9F84u, 1u, arguments);
    arguments[0] = 0x8010E1ECu;
    (void)sf_draft_call(0x800C6F44u, 1u, arguments);
}

sint32 sf_EGSFileRewind(uint32 a1)
{
    uint32 arguments[1];

    FUNCTION_MARKER(0x800DF32Cu, "SCUS_942.40");
    if (a1 == 0u)
        return 1;
    if (*SF_DRAFT_PTR(sint32, a1 + 8u) < 0)
        return 4;
    if (*SF_DRAFT_PTR(uint8, 0x80116604u) == 1u) {
        arguments[0] = 0u;
        (void)sf_draft_call(0x800DF6ECu, 1u, arguments);
    }
    *SF_DRAFT_PTR(uint8, a1 + 12u) = *SF_DRAFT_PTR(uint8, a1);
    *SF_DRAFT_PTR(uint8, a1 + 13u) = *SF_DRAFT_PTR(uint8, a1 + 1u);
    *SF_DRAFT_PTR(uint8, a1 + 14u) = *SF_DRAFT_PTR(uint8, a1 + 2u);
    *SF_DRAFT_PTR(uint8, a1 + 15u) = *SF_DRAFT_PTR(uint8, a1 + 3u);
    *SF_DRAFT_PTR(uint32, a1 + 16u) = *SF_DRAFT_PTR(uint32, a1 + 4u);
    arguments[0] = a1;
    return (sint32)sf_draft_call(0x800DEDB4u, 1u, arguments);
}

sint32 sf_EGSDisplayFindSectorWithLight(uint32 object, sint32 identity)
{
    uint32 arguments[1];
    sint32 sector, i;
    uint32 lights;
    uint16 entry;

    FUNCTION_MARKER(0x800C8328u, "SCUS_942.40");
    sector = *SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, object + 16u) + 32u);
    if ((sector >> 24) != -128)
        return 25;
    arguments[0] = (uint32)sector;
    lights = sf_draft_call(0x800C6A94u, 1u, arguments);
    if (lights != 0u) {
        for (i = 0; i < 32; i += 2) {
            entry = SF_DRAFT_PTR(uint16, lights)[i];
            if ((sint32)(entry & 0x7FFFu) == identity)
                return 0;
            if ((sint16)entry == -1)
                return 9;
        }
    }
    return 9;
}

sint32 sf_EGSGeometry_IsIntersectUnrotBox2UnrotBox(uint32 a, uint32 b, sint32 margin, uint32 hit)
{
    sint32 *first = SF_DRAFT_PTR(sint32, a), *second = SF_DRAFT_PTR(sint32, b);

    FUNCTION_MARKER(0x800E25D4u, "SCUS_942.40");
    if (second[4] + margin < first[0] || first[4] < second[0] - margin || second[5] + margin < first[1] || first[5] < second[1] - margin || second[6] + margin < first[2] || first[6] < second[2] - margin)
        *SF_DRAFT_PTR(uint8, hit) = 0u;
    else
        *SF_DRAFT_PTR(uint8, hit) = 1u;
    return 0;
}

sint32 sf_EGSGeometry_IsIntersectPoint2UnrotBox(uint32 point, uint32 box, sint32 margin, uint32 hit)
{
    sint32 *p = SF_DRAFT_PTR(sint32, point), *b = SF_DRAFT_PTR(sint32, box);

    FUNCTION_MARKER(0x800E26F4u, "SCUS_942.40");
    if (p[0] < b[0] - margin || b[4] + margin < p[0] || p[1] < b[1] - margin || b[5] + margin < p[1] || p[2] < b[2] - margin || b[6] + margin < p[2])
        *SF_DRAFT_PTR(uint8, hit) = 0u;
    else
        *SF_DRAFT_PTR(uint8, hit) = 1u;
    return 0;
}

sint32 sf_EGSFrameLookAtPoint(uint32 frame, uint32 relative, uint32 point, uint32 a3)
{
    uint32 arguments[4];
    sint32 position[4], direction[4];
    sint32 result;

    FUNCTION_MARKER(0x800DD464u, "SCUS_942.40");
    arguments[0] = frame;
    arguments[1] = relative;
    arguments[2] = sf_draft_guest_address(position);
    result = (sint32)sf_draft_call(0x800DC780u, 3u, arguments);
    direction[0] = (sint32)(SF_DRAFT_PTR(uint32, point)[0] - (uint32)position[0]);
    direction[1] = (sint32)(SF_DRAFT_PTR(uint32, point)[1] - (uint32)position[1]);
    direction[2] = (sint32)(SF_DRAFT_PTR(uint32, point)[2] - (uint32)position[2]);
    if (result == 0) {
        arguments[0] = frame;
        arguments[1] = relative;
        arguments[2] = sf_draft_guest_address(direction);
        arguments[3] = a3;
        result = (sint32)sf_draft_call(0x800DD0DCu, 4u, arguments);
    }
    return result;
}

sint32 sf_EGSDeviceCounterSetPeriodicCallback(sint32 a1, sint32 a2, uint32 a3)
{
    uint8 previous;
    uint32 node;

    FUNCTION_MARKER(0x800D8930u, "SCUS_942.40");
    previous = *SF_DRAFT_PTR(uint8, 0x801168A4u);
    if (a1 == 0 || a2 == 0)
        return 1;
    *SF_DRAFT_PTR(uint8, 0x801168A4u) = 1u;
    node = sf_draft_call(0x800D7614u, 0u, NULL);
    if (node == 0u || node == 0xFFFFFFFFu) {
        *SF_DRAFT_PTR(uint8, 0x801168A4u) = previous;
        return 3;
    }
    SF_DRAFT_PTR(uint32, node)[0] = (uint32)a1;
    SF_DRAFT_PTR(uint32, node)[1] = (uint32)a2;
    SF_DRAFT_PTR(uint32, node)[2] = (uint32)a2;
    SF_DRAFT_PTR(uint32, node)[3] = *SF_DRAFT_PTR(uint32, 0x801168A0u);
    *SF_DRAFT_PTR(uint32, 0x801168A0u) = node;
    *SF_DRAFT_PTR(uint32, a3) = node;
    *SF_DRAFT_PTR(uint8, 0x801168A4u) = previous;
    return 0;
}

sint32 sf_EGSGeometry_GetDistancePoint2Plane(uint32 point, uint32 plane, uint32 distance)
{
    uint32 arguments[2];
    sint32 i, sum = 0;
    static const uint32 normal_index[3] = {4u, 5u, 6u};

    FUNCTION_MARKER(0x800E055Cu, "SCUS_942.40");
    for (i = 0; i < 3; i++) {
        arguments[0] = SF_DRAFT_PTR(uint32, point)[i] - SF_DRAFT_PTR(uint32, plane)[i];
        arguments[1] = SF_DRAFT_PTR(uint32, plane)[normal_index[i]];
        sum += (sint32)sf_draft_call(0x800C6D4Cu, 2u, arguments);
    }
    *SF_DRAFT_PTR(sint32, distance) = sum;
    return 0;
}

sint32 sf_EGSGeometry_GetDistancePointToPlane(uint32 point, uint32 origin, uint32 normal, uint32 distance)
{
    uint32 arguments[2];
    sint32 i, sum = 0;

    FUNCTION_MARKER(0x800E060Cu, "SCUS_942.40");
    for (i = 0; i < 3; i++) {
        arguments[0] = SF_DRAFT_PTR(uint32, point)[i] - SF_DRAFT_PTR(uint32, origin)[i];
        arguments[1] = SF_DRAFT_PTR(uint32, normal)[i];
        sum += (sint32)sf_draft_call(0x800C6D4Cu, 2u, arguments);
    }
    *SF_DRAFT_PTR(sint32, distance) = sum;
    return 0;
}

sint32 sf_EGSGeometry_ScalarInterpolate(sint32 from, sint32 to, sint32 step, uint32 linear, uint32 out, uint32 remain)
{
    uint32 arguments[2];
    sint32 delta = (sint32)((uint32)to - (uint32)from), value;

    FUNCTION_MARKER(0x800E130Cu, "SCUS_942.40");
    if ((linear & 0xFFu) == 1u) {
        arguments[0] = (uint32)delta;
        arguments[1] = (uint32)step;
        value = (sint32)sf_draft_call(0x800C6D4Cu, 2u, arguments);
    } else {
        if (step < 0)
            step = -step;
        if (delta >= 0)
            value = delta < step ? delta : step;
        else
            value = -delta < step ? delta : -step;
    }
    *SF_DRAFT_PTR(sint32, out) = value;
    *SF_DRAFT_PTR(sint32, remain) = (sint32)((uint32)delta - (uint32)value);
    return 0;
}

sint32 sf_EGSGeometry_VectorInterpolate(uint32 from, uint32 to, uint32 step, uint32 linear, uint32 out, uint32 remain)
{
    sint32 i;

    FUNCTION_MARKER(0x800E13B8u, "SCUS_942.40");
    for (i = 0; i < 3; i++)
        (void)sf_EGSGeometry_ScalarInterpolate(SF_DRAFT_PTR(sint32, from)[i], SF_DRAFT_PTR(sint32, to)[i], SF_DRAFT_PTR(sint32, step)[i], linear & 0xFFu, out + (uint32)i * 4u, remain + (uint32)i * 4u);
    return 0;
}

sint32 sf_EGSFrameLookAt(uint32 frame, uint32 target, uint32 a2)
{
    uint32 arguments[4];
    sint32 from[4], to[4], direction[4];
    sint32 result;

    FUNCTION_MARKER(0x800DCF64u, "SCUS_942.40");
    arguments[0] = frame;
    arguments[1] = 0u;
    arguments[2] = sf_draft_guest_address(from);
    result = (sint32)sf_draft_call(0x800DC780u, 3u, arguments);
    if (result == 0) {
        arguments[0] = target;
        arguments[1] = 0u;
        arguments[2] = sf_draft_guest_address(to);
        result = (sint32)sf_draft_call(0x800DC780u, 3u, arguments);
    }
    if (result == 0) {
        direction[0] = (sint32)((uint32)to[0] - (uint32)from[0]);
        direction[1] = (sint32)((uint32)to[1] - (uint32)from[1]);
        direction[2] = (sint32)((uint32)to[2] - (uint32)from[2]);
        arguments[0] = frame;
        arguments[1] = 0u;
        arguments[2] = sf_draft_guest_address(direction);
        arguments[3] = a2;
        result = (sint32)sf_draft_call(0x800DD0DCu, 4u, arguments);
    }
    return result;
}

void sf_nullsub_9(void)
{
    FUNCTION_MARKER(0x8008A3B4u, "SCUS_942.40");
}

void sf_nullsub_10(void)
{
    FUNCTION_MARKER(0x8008AD28u, "SCUS_942.40");
}

sint32 sf_sub_8008A3BC(sint32 a0, sint32 a1)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x8008A3BCu, "SCUS_942.40");
    arguments[0] = (uint32)a0;
    arguments[1] = (uint32)a1;
    arguments[2] = (uint32)a1 + 216u;
    return (sint32)sf_draft_call(0x80089684u, 3u, arguments);
}

sint32 sf_sub_8008A3DC(sint32 a0, sint32 a1)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x8008A3DCu, "SCUS_942.40");
    arguments[0] = (uint32)a0;
    arguments[1] = (uint32)a1;
    arguments[2] = (uint32)a1 + 324u;
    return (sint32)sf_draft_call(0x80089684u, 3u, arguments);
}

sint32 sf_sub_8008A3FC(sint32 a0, sint32 a1)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x8008A3FCu, "SCUS_942.40");
    arguments[0] = (uint32)a0;
    arguments[1] = (uint32)a1;
    arguments[2] = (uint32)a1 + 432u;
    return (sint32)sf_draft_call(0x80089684u, 3u, arguments);
}

void sf_FriendlyGobjCollectGameObjectBoxFaces(void)
{
    FUNCTION_MARKER(0x8008B3F0u, "SCUS_942.40");
    (void)sf_draft_call(0x80088244u, 0u, NULL);
}

sint32 sf_FriendlyGobjNegateFaceListYs(sint32 a1)
{
    uint32 arguments[2];

    FUNCTION_MARKER(0x8008B378u, "SCUS_942.40");
    arguments[0] = (uint32)a1;
    arguments[1] = 0u;
    (void)sf_draft_call(0x80087FE4u, 2u, arguments);
    return 0;
}

sint32 sf_FriendlyGobjUnNegateFaceListYs(sint32 a1)
{
    uint32 arguments[2];

    FUNCTION_MARKER(0x8008B3B4u, "SCUS_942.40");
    arguments[0] = (uint32)a1;
    arguments[1] = 1u;
    (void)sf_draft_call(0x80087FE4u, 2u, arguments);
    return 0;
}

void sf_sub_8008B410(void)
{
    FUNCTION_MARKER(0x8008B410u, "SCUS_942.40");
    (void)sf_draft_call(0x8008A41Cu, 0u, NULL);
}

uint32 sf_SetLockedStringCallback(uint32 callback)
{
    uint32 old = *SF_DRAFT_PTR(uint32, 0x8011638Cu);

    FUNCTION_MARKER(0x8008BE80u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x8011638Cu) = callback;
    return old;
}

uint32 sf_SetUseStringCallback(uint32 callback)
{
    uint32 old = *SF_DRAFT_PTR(uint32, 0x80116390u);

    FUNCTION_MARKER(0x8008BE90u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x80116390u) = callback;
    return old;
}

uint32 sf_PickupSetKeyCallback(uint32 callback)
{
    uint32 old = *SF_DRAFT_PTR(uint32, 0x80116394u);

    FUNCTION_MARKER(0x8008D624u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x80116394u) = callback;
    return old;
}

uint32 sf_UseSetBombCallback(uint32 callback)
{
    uint32 old = *SF_DRAFT_PTR(uint32, 0x80116398u);

    FUNCTION_MARKER(0x8008DE18u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x80116398u) = callback;
    return old;
}

uint32 sf_UseSetLevSpecObjCallback(uint32 callback)
{
    uint32 old = *SF_DRAFT_PTR(uint32, 0x801163ACu);

    FUNCTION_MARKER(0x80090614u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x801163ACu) = callback;
    return old;
}

uint32 sf_UseSetComputerCallback(uint32 callback)
{
    uint32 old = *SF_DRAFT_PTR(uint32, 0x8011639Cu);

    FUNCTION_MARKER(0x80091220u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x8011639Cu) = callback;
    return old;
}

uint32 sf_UseSetSwitchCallback(uint32 callback)
{
    uint32 old = *SF_DRAFT_PTR(uint32, 0x801163A0u);

    FUNCTION_MARKER(0x80091CF8u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x801163A0u) = callback;
    return old;
}

sint32 sf_SaveIsPlayerVirginal(void)
{
    FUNCTION_MARKER(0x80093530u, "SCUS_942.40");
    return *SF_DRAFT_PTR(uint32, 0x801218C0u) == 0u;
}

sint32 sf_ShadowRequestDraw(sint32 a1)
{
    uint32 arguments[2];

    FUNCTION_MARKER(0x80094DC0u, "SCUS_942.40");
    arguments[0] = 0x80116AE8u;
    arguments[1] = (uint32)a1;
    return (sint32)sf_draft_call(0x800DE5E0u, 2u, arguments);
}

sint32 sf_sub_800BED04(sint32 a0, sint32 a1)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x800BED04u, "SCUS_942.40");
    arguments[0] = (uint32)a0;
    arguments[1] = (uint32)a1;
    arguments[2] = 0u;
    return (sint32)sf_draft_call(0x800BED9Cu, 3u, arguments);
}

void sf_sub_800CA6EC(void)
{
    uint32 callback = *SF_DRAFT_PTR(uint32, 0x801164E0u);

    FUNCTION_MARKER(0x800CA6ECu, "SCUS_942.40");
    if (callback != 0u) {
        *SF_DRAFT_PTR(uint32, 0x801164E0u) = 0u;
        (void)sf_draft_call(callback, 0u, NULL);
    }
}

sint32 sf_EGSDeviceGraphicsSetResolution(sint32 width, sint32 height)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x800D7A28u, "SCUS_942.40");
    arguments[0] = (uint32)width;
    arguments[1] = (uint32)height;
    arguments[2] = *SF_DRAFT_PTR(uint32, 0x8011656Cu);
    return (sint32)sf_draft_call(0x800D7854u, 3u, arguments);
}

void sf_sub_800D85A8(sint32 index)
{
    FUNCTION_MARKER(0x800D85A8u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8, 0x80116888u + (uint32)index) = 0u;
}

sint32 sf_EGSFrameUpdateNode(void)
{
    FUNCTION_MARKER(0x800DB9C0u, "SCUS_942.40");
    return (sint32)sf_draft_call(0x800DB41Cu, 0u, NULL);
}

void sf_sub_800DF43C(void)
{
    uint32 callback = *SF_DRAFT_PTR(uint32, 0x80116614u);

    FUNCTION_MARKER(0x800DF43Cu, "SCUS_942.40");
    if (callback != 0u)
        (void)sf_draft_call(callback, 0u, NULL);
}

sint32 sf_sub_80088244(sint32 a1)
{
    uint32 arguments[1];

    FUNCTION_MARKER(0x80088244u, "SCUS_942.40");
    arguments[0] = (uint32)a1;
    (void)sf_draft_call(0x80079AFCu, 1u, arguments);
    return 0;
}

void sf_sub_8008B44C(sint32 a1)
{
    uint32 arguments[1];

    FUNCTION_MARKER(0x8008B44Cu, "SCUS_942.40");
    arguments[0] = (uint32)a1;
    (void)sf_draft_call(0x80088154u, 1u, arguments);
    (void)sf_draft_call(0x80088770u, 1u, arguments);
    (void)sf_draft_call(0x8008AD28u, 1u, arguments);
    (void)sf_draft_call(0x80087E64u, 0u, NULL);
}

void sf_sub_800CA750(void)
{
    FUNCTION_MARKER(0x800CA750u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint16, 0x801164D8u) = 0u;
    *SF_DRAFT_PTR(uint16, 0x801164DAu) = *SF_DRAFT_PTR(uint8, 0x800D37F4u);
    (void)sf_draft_call(0x800CA6ECu, 0u, NULL);
}

sint32 sf_sub_800D0028(sint32 a1)
{
    sint32 value = (sint32)(sint16)*SF_DRAFT_PTR(uint16, (uint32)a1 + 22u);

    FUNCTION_MARKER(0x800D0028u, "SCUS_942.40");
    if ((*SF_DRAFT_PTR(uint16, 0x8012D69Eu) & 0x40u) == 0u)
        return value;
    return (sint32)(sint16)(value - 20);
}

void sf_sub_800C6264(void)
{
    sint32 offset;

    FUNCTION_MARKER(0x800C6264u, "SCUS_942.40");
    for (offset = 84; offset >= 0; offset -= 12)
        *SF_DRAFT_PTR(uint32, 0x80122328u + (uint32)offset) = 0u;
    *SF_DRAFT_PTR(uint32, 0x80116870u) = 0x80122328u;
    *SF_DRAFT_PTR(uint32, 0x80116874u) = 0x80122328u;
}

/* main-b batch 8: guest bodies for the SF2/SF3 ports that had no sf_ entry. */
sint32 sf_iFriendlySolveForYOn2dLine(sint32 x1, sint32 y1, sint32 dx, sint32 dy, sint32 x)
{
    sint32 product;

    FUNCTION_MARKER(0x80089624u, "SCUS_942.40");
    if (dx == 0)
        return 0;
    product = (sint32)((uint32)dy * ((uint32)x - (uint32)x1));
    if (dx == -1)
        return (sint32)((uint32)y1 - (uint32)product);
    return (sint32)((uint32)y1 + (uint32)(product / dx));
}

void sf_EGSAnimGunFlash(uint32 anim, sint32 type, uint32 unused)
{
    uint32 flash = *SF_DRAFT_PTR(uint32, anim + 28u);
    uint32 arguments[3];

    FUNCTION_MARKER(0x800CCC08u, "SCUS_942.40");
    (void)unused;
    if (*SF_DRAFT_PTR(uint32, flash) != 0u)
        return;
    *SF_DRAFT_PTR(uint32, flash) = 0x8010E0E0u;
    *SF_DRAFT_PTR(uint8, anim + 10u) |= 0x10u;
    if (type != 666) {
        arguments[0] = 0x800CCBE8u;
        arguments[1] = (uint32)type;
        arguments[2] = anim;
        (void)sf_draft_call(0x800C8A9Cu, 3u, arguments);
    }
    *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, anim + 16u) + 28u) = 0x304050u;
}

void sf_EGSDisplayRemoveDamage(uint32 object)
{
    uint32 offset;

    FUNCTION_MARKER(0x800CD1ECu, "SCUS_942.40");
    for (offset = 0u; offset < 60u * 56u; offset += 56u) {
        if (*SF_DRAFT_PTR(uint32, 0x8012E154u + offset) == object)
            *SF_DRAFT_PTR(uint32, 0x8012E150u + offset) = 0u;
    }
}

sint32 sf_FuzzyXZDistancePoint2Point(uint32 left, uint32 right)
{
    uint32 x = *SF_DRAFT_PTR(uint32, left) - *SF_DRAFT_PTR(uint32, right);
    uint32 z = *SF_DRAFT_PTR(uint32, left + 8u) - *SF_DRAFT_PTR(uint32, right + 8u);
    uint32 sum, diff, half, quarter;

    FUNCTION_MARKER(0x800CDE04u, "SCUS_942.40");
    if ((sint32)x < 0)
        x = 0u - x;
    if ((sint32)z < 0)
        z = 0u - z;
    sum = x + z;
    diff = x - z;
    half = (uint32)((sint32)sum >> 1);
    quarter = (uint32)((sint32)sum >> 2);
    if ((sint32)diff < 0)
        diff = z - x;
    if ((sint32)diff < (sint32)half)
        sum -= quarter;
    else if ((sint32)(half + quarter) >= (sint32)diff)
        sum -= (uint32)((sint32)sum >> 3);
    return (sint32)sum;
}

void sf_EGSDisplaySetGTEAmbient(sint32 red, sint32 green, sint32 blue)
{
    FUNCTION_MARKER(0x800D1910u, "SCUS_942.40");
    /* GTE background colour registers only; no guest-memory effect. */
    (void)red;
    (void)green;
    (void)blue;
}

sint32 sf_EGSDeviceGraphicsReInit(sint32 width, sint32 height, sint32 mode)
{
    uint32 arguments[5];

    FUNCTION_MARKER(0x800D7854u, "SCUS_942.40");
    if (width <= 0)
        width = (sint16)*SF_DRAFT_PTR(uint16, 0x80116890u);
    if (height <= 0)
        height = (sint16)*SF_DRAFT_PTR(uint16, 0x80116894u);
    if ((uint32)mode >= 2u)
        mode = (sint32)*SF_DRAFT_PTR(uint32, 0x8011656Cu);
    arguments[0] = (uint32)width & 0xFFFFu;
    arguments[1] = (uint32)height & 0xFFFFu;
    arguments[2] = 4u;
    arguments[3] = 1u;
    arguments[4] = mode == 1 ? 1u : 0u;
    (void)sf_draft_call(0x800E8AC4u, 5u, arguments);
    arguments[0] = 0u;
    arguments[1] = 0u;
    arguments[2] = 0u;
    arguments[3] = (uint32)height & 0xFFFFu;
    (void)sf_draft_call(0x800E9494u, 4u, arguments);
    *SF_DRAFT_PTR(uint16, 0x80116890u) = (uint16)width;
    *SF_DRAFT_PTR(uint16, 0x80116894u) = (uint16)height;
    *SF_DRAFT_PTR(uint32, 0x8011656Cu) = (uint32)mode;
    *SF_DRAFT_PTR(uint16, 0x8012C7B0u) = (uint16)(*SF_DRAFT_PTR(uint16, 0x8011658Cu) + (uint32)(width >> 1));
    *SF_DRAFT_PTR(uint16, 0x8012C7B2u) = (uint16)(*SF_DRAFT_PTR(uint16, 0x8011658Eu) + (uint32)(height >> 1));
    arguments[0] = 0u;
    (void)sf_draft_call(0x800D7930u, 1u, arguments);
    return 0;
}

sint32 sf_iEGSFrameUpdateHierarchyAbove(uint32 frame)
{
    uint32 node, parent, child, arguments[3];
    sint32 result;

    FUNCTION_MARKER(0x800DB41Cu, "SCUS_942.40");
    if (frame == 0u)
        return 24;
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    if (node == 0u)
        return 43;
    parent = *SF_DRAFT_PTR(uint32, node + 32u);
    if (parent != 0u) {
        result = sf_iEGSFrameUpdateHierarchyAbove(parent);
        if (result != 0)
            return result;
        node = *SF_DRAFT_PTR(uint32, frame + 32u);
        if (*SF_DRAFT_PTR(uint8, node + 44u) == 1u) {
            arguments[0] = parent;
            arguments[1] = node;
            arguments[2] = frame;
            (void)sf_draft_call(0x800EB0D4u, 3u, arguments);
        }
    } else if (*SF_DRAFT_PTR(uint8, node + 44u) == 1u) {
        uint32 i;
        for (i = 0u; i < 32u; i += 4u)
            *SF_DRAFT_PTR(uint32, frame + i) = *SF_DRAFT_PTR(uint32, node + i);
    }
    *SF_DRAFT_PTR(uint8, *SF_DRAFT_PTR(uint32, frame + 32u) + 44u) = 0u;
    child = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, frame + 32u) + 40u);
    while (child != 0u) {
        node = *SF_DRAFT_PTR(uint32, child + 32u);
        if (node == 0u)
            return 43;
        *SF_DRAFT_PTR(uint8, node + 44u) = 1u;
        child = *SF_DRAFT_PTR(uint32, node + 36u);
    }
    return 0;
}

sint32 sf_EGSGeometry_PointProjectOnPlane(uint32 point, uint32 plane, uint32 out)
{
    sint32 distance = 0;
    uint32 v[3], arguments[3], i;

    FUNCTION_MARKER(0x800E1650u, "SCUS_942.40");
    arguments[0] = point;
    arguments[1] = plane;
    arguments[2] = sf_draft_guest_address(&distance);
    (void)sf_draft_call(0x800E055Cu, 3u, arguments);
    for (i = 0u; i < 3u; ++i) {
        arguments[0] = *SF_DRAFT_PTR(uint32, plane + 16u + 4u * i);
        arguments[1] = (uint32)distance;
        v[i] = sf_draft_call(0x800C6D4Cu, 2u, arguments);
    }
    for (i = 0u; i < 3u; ++i)
        *SF_DRAFT_PTR(uint32, out + 4u * i) = *SF_DRAFT_PTR(uint32, point + 4u * i) - v[i];
    return 0;
}

sint32 sf_EGSDisplaySetupTransformLocalToScreen(sint32 a1, sint32 a2)
{
    uint32 camera = (uint32)a1, matrix = (uint32)a2, arguments[1];

    FUNCTION_MARKER(0x800C8C8Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, camera + 24u) = 0u;
    { uint32 copy_index; for (copy_index = 0u; copy_index < 32u; copy_index += 4u) *SF_DRAFT_PTR(uint32, camera + 28u + copy_index) = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, camera) + copy_index); }
    arguments[0] = *SF_DRAFT_PTR(uint16, camera + 4u);
    (void)sf_draft_call(0x800E95B4u, 1u, arguments);
    arguments[0] = camera + 104u;
    (void)sf_draft_call(0x800E9F84u, 1u, arguments);
    { *SF_DRAFT_PTR(uint16, matrix + 2u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 2u)); *SF_DRAFT_PTR(uint16, matrix + 6u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 6u)); *SF_DRAFT_PTR(uint16, matrix + 10u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 10u)); *SF_DRAFT_PTR(uint16, matrix + 14u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 14u)); *SF_DRAFT_PTR(uint32, matrix + 24u) = 0u - *SF_DRAFT_PTR(uint32, matrix + 24u); }
    arguments[0] = matrix;
    (void)sf_draft_call(0x800C6F44u, 1u, arguments);
    { *SF_DRAFT_PTR(uint16, matrix + 2u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 2u)); *SF_DRAFT_PTR(uint16, matrix + 6u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 6u)); *SF_DRAFT_PTR(uint16, matrix + 10u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 10u)); *SF_DRAFT_PTR(uint16, matrix + 14u) = (uint16)(0u - *SF_DRAFT_PTR(uint16, matrix + 14u)); *SF_DRAFT_PTR(uint32, matrix + 24u) = 0u - *SF_DRAFT_PTR(uint32, matrix + 24u); }
    return 0;
}

void sf_EGSFaceListInit(sint32 a1, sint16 a2)
{
    uint32 list = (uint32)a1;
    sint32 i;

    FUNCTION_MARKER(0x800CC678u, "SCUS_942.40");
    for (i = 0; i < a2; i++)
        *SF_DRAFT_PTR(uint32, list + (uint32)i * 44u + 4u) = i < a2 - 1 ? list + (uint32)(i + 1) * 44u : 0u;
}

uint32 sf_EGSDisplayAnimateHMD(uint32 arg0)
{
    uint32 node, object, callback, arguments[3];

    FUNCTION_MARKER(0x800D0DA8u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, arg0 + 24u) == 0u || *SF_DRAFT_PTR(uint32, arg0 + 36u) == 0u)
        return 0u;
    arguments[0] = arg0;
    arguments[2] = 1u;
    for (node = *SF_DRAFT_PTR(uint32, arg0 + 32u); node != 0u;) {
        object = *SF_DRAFT_PTR(uint32, node);
        node = *SF_DRAFT_PTR(uint32, node + 8u);
        if (*SF_DRAFT_PTR(uint32, object + 40u) == 0u || *SF_DRAFT_PTR(uint32, object + 40u) == 0x4000u) {
            arguments[1] = object;
            (void)sf_draft_call(0x800D0F08u, 3u, arguments);
        }
    }
    for (node = *SF_DRAFT_PTR(uint32, arg0 + 32u); node != 0u;) {
        object = *SF_DRAFT_PTR(uint32, node);
        node = *SF_DRAFT_PTR(uint32, node + 8u);
        if (*SF_DRAFT_PTR(uint32, object + 40u) == 0x8000u) {
            arguments[1] = object;
            (void)sf_draft_call(0x800D0F08u, 3u, arguments);
        }
    }
    callback = *SF_DRAFT_PTR(uint32, 0x80116534u);
    if (callback != 0u)
        (void)sf_draft_call(callback, 1u, arguments);
    return 0u;
}

uint32 sf_EGSDeviceGraphicsInit(uint32 width, uint32 height, uint32 mode)
{
    uint32 arguments[5];

    FUNCTION_MARKER(0x800D77A0u, "SCUS_942.40");
    if ((sint32)width <= 0 || (sint32)height <= 0 || mode >= 2u)
        return 1u;
    arguments[0] = width & 0xFFFFu;
    arguments[1] = height & 0xFFFFu;
    arguments[2] = 4u;
    arguments[3] = 1u;
    arguments[4] = mode == 1u ? 1u : 0u;
    (void)sf_draft_call(0x800E8934u, 5u, arguments);
    arguments[0] = 0u;
    arguments[1] = 0u;
    arguments[2] = 0u;
    arguments[3] = height & 0xFFFFu;
    (void)sf_draft_call(0x800E9494u, 4u, arguments);
    (void)sf_draft_call(0x800E9534u, 0u, NULL);
    *SF_DRAFT_PTR(uint16, 0x80116890u) = (uint16)width;
    *SF_DRAFT_PTR(uint16, 0x80116894u) = (uint16)height;
    *SF_DRAFT_PTR(uint32, 0x8011656Cu) = mode;
    arguments[0] = 0u;
    (void)sf_draft_call(0x800D7930u, 1u, arguments);
    return 0u;
}

uint32 sf_EGSDeviceGraphicsClearScreen(uint32 color)
{
    sint16 rect[4];
    uint32 mode = *SF_DRAFT_PTR(uint32, 0x8011656Cu), arguments[4];
    sint32 width = (sint16)*SF_DRAFT_PTR(uint16, 0x80116890u);

    FUNCTION_MARKER(0x800D7930u, "SCUS_942.40");
    rect[0] = 0;
    rect[1] = 0;
    if (mode == 0u)
        rect[2] = (sint16)width;
    else if (mode == 1u)
        rect[2] = (sint16)(width * 3 / 2);
    else
        return 1u;
    rect[3] = (sint16)((sint16)*SF_DRAFT_PTR(uint16, 0x80116894u) * 2);
    arguments[0] = 0u;
    (void)sf_draft_call(0x800E3F54u, 1u, arguments);
    arguments[0] = 1u;
    (void)sf_draft_call(0x800E4C84u, 1u, arguments);
    arguments[0] = sf_draft_guest_address(rect);
    arguments[1] = color ? *SF_DRAFT_PTR(uint8, color) : 0u;
    arguments[2] = color ? *SF_DRAFT_PTR(uint8, color + 1u) : 0u;
    arguments[3] = color ? *SF_DRAFT_PTR(uint8, color + 2u) : 0u;
    (void)sf_draft_call(0x800E5184u, 4u, arguments);
    return 0u;
}

sint32 sf_EGSAnimInitBox(uint32 a1, uint32 a2)
{
    uint32 flags = *SF_DRAFT_PTR(uint32, a1 + 40u), arguments[2];

    FUNCTION_MARKER(0x800D8ED0u, "SCUS_942.40");
    if (flags & 0x4000000u) {
        *SF_DRAFT_PTR(uint32, a1) = (uint32)(sint32)(sint16)*SF_DRAFT_PTR(uint16, a2 + 10u);
        *SF_DRAFT_PTR(uint32, a1 + 4u) = (uint32)(sint32)(sint16)*SF_DRAFT_PTR(uint16, a2 + 12u);
        *SF_DRAFT_PTR(uint32, a1 + 8u) = (uint32)(sint32)(sint16)*SF_DRAFT_PTR(uint16, a2 + 14u);
        *SF_DRAFT_PTR(uint32, a1 + 16u) = (uint32)(sint32)(sint16)*SF_DRAFT_PTR(uint16, a2 + 16u);
        *SF_DRAFT_PTR(uint32, a1 + 20u) = (uint32)(sint32)(sint16)*SF_DRAFT_PTR(uint16, a2 + 18u);
        *SF_DRAFT_PTR(uint32, a1 + 24u) = (uint32)(sint32)(sint16)*SF_DRAFT_PTR(uint16, a2 + 20u);
    } else if (flags & 0x1000000u) {
        arguments[0] = a2;
        arguments[1] = a1;
        (void)sf_draft_call(0x800D2850u, 2u, arguments);
    }
    return 0;
}

sint32 sf_EGSMathINT_VectorScaleToLength(uint32 a1, sint32 a2, uint32 a3)
{
    sint32 modulus = 0, i;
    uint32 arguments[2];

    FUNCTION_MARKER(0x800D97D4u, "SCUS_942.40");
    arguments[0] = a1;
    arguments[1] = sf_draft_guest_address(&modulus);
    (void)sf_draft_call(0x800D9580u, 2u, arguments);
    if (modulus == 0)
        return 7;
    for (i = 0; i < 3; i++) {
        sint32 product = (sint32)(*SF_DRAFT_PTR(uint32, a1 + 4u * (uint32)i) * (uint32)a2);
        *SF_DRAFT_PTR(uint32, a3 + 4u * (uint32)i) = modulus == -1 ? 0u - (uint32)product : (uint32)(product / modulus);
    }
    return 0;
}

sint32 sf_EGSFrameCreate(sint32 a1)
{
    uint32 created, arguments[1];

    FUNCTION_MARKER(0x800DB558u, "SCUS_942.40");
    arguments[0] = 36u;
    created = sf_draft_call(0x800DE414u, 1u, arguments);
    *SF_DRAFT_PTR(uint32, (uint32)a1) = created;
    if (created == 0u)
        return 3;
    { uint32 copy_index; for (copy_index = 0u; copy_index < 32u; copy_index += 4u) *SF_DRAFT_PTR(uint32, created + copy_index) = *SF_DRAFT_PTR(uint32, 0x8010E1ECu + copy_index); }
    *SF_DRAFT_PTR(uint32, created + 32u) = 0u;
    return 0;
}

sint32 sf_EGSFrameCreateNode(sint32 a1, sint32 a2)
{
    uint32 frame = (uint32)a1, node, arguments[2];

    FUNCTION_MARKER(0x800DB648u, "SCUS_942.40");
    if (frame == 0u)
        return 24;
    if (*SF_DRAFT_PTR(uint32, frame + 32u) != 0u)
        return 1;
    arguments[0] = 48u;
    node = sf_draft_call(0x800DE414u, 1u, arguments);
    *SF_DRAFT_PTR(uint32, frame + 32u) = node;
    if (node == 0u)
        return 3;
    { uint32 copy_index; for (copy_index = 0u; copy_index < 32u; copy_index += 4u) *SF_DRAFT_PTR(uint32, node + copy_index) = *SF_DRAFT_PTR(uint32, 0x8010E1ECu + copy_index); }
    *SF_DRAFT_PTR(uint32, node + 32u) = 0u;
    *SF_DRAFT_PTR(uint32, node + 36u) = 0u;
    *SF_DRAFT_PTR(uint32, node + 40u) = 0u;
    *SF_DRAFT_PTR(uint8, node + 44u) = 0u;
    arguments[0] = frame;
    arguments[1] = (uint32)a2;
    (void)sf_draft_call(0x800DB730u, 2u, arguments);
    return 0;
}

sint32 sf_EGSFrameSetLocalAxes(sint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9)
{
    sint16 m[16] = {0};
    uint32 arguments[3], i;

    FUNCTION_MARKER(0x800DCEDCu, "SCUS_942.40");
    for (i = 0u; i < 3u; i++) {
        m[3u * i] = (sint16)*SF_DRAFT_PTR(uint32, a3 + 4u * i);
        m[3u * i + 1u] = (sint16)*SF_DRAFT_PTR(uint32, a4 + 4u * i);
        m[3u * i + 2u] = (sint16)*SF_DRAFT_PTR(uint32, a9 + 4u * i);
    }
    arguments[0] = (uint32)a1;
    arguments[1] = a2;
    arguments[2] = sf_draft_guest_address(m);
    (void)sf_draft_call(0x800DC0B8u, 3u, arguments);
    return 0;
}

sint32 sf_EGSTextureLoad(sint32 a1)
{
    uint32 texture = (uint32)a1, info = texture + 12u, arguments[2], i;
    sint16 image[4], clut[4];

    FUNCTION_MARKER(0x800DDF84u, "SCUS_942.40");
    arguments[0] = 0u;
    (void)sf_draft_call(0x800E5000u, 1u, arguments);
    for (i = 0u; i < 4u; i++)
        image[i] = (sint16)*SF_DRAFT_PTR(uint16, info + 4u + 2u * i);
    arguments[0] = sf_draft_guest_address(image);
    arguments[1] = *SF_DRAFT_PTR(uint32, info + 12u);
    (void)sf_draft_call(0x800E52ACu, 2u, arguments);
    if ((*SF_DRAFT_PTR(uint32, info) >> 3) & 1u) {
        for (i = 0u; i < 4u; i++)
            clut[i] = (sint16)*SF_DRAFT_PTR(uint16, info + 16u + 2u * i);
        arguments[0] = sf_draft_guest_address(clut);
        arguments[1] = *SF_DRAFT_PTR(uint32, info + 24u);
        (void)sf_draft_call(0x800E52ACu, 2u, arguments);
    }
    *SF_DRAFT_PTR(uint8, texture + 9u) = 1u;
    return 0;
}

uint32 sf_EGSGeometry_GetFuzzyXZDistancePoint2Point(uint32 first, uint32 second, uint32 output)
{
    FUNCTION_MARKER(0x800E02DCu, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, output) = (uint32)sf_FuzzyXZDistancePoint2Point(first, second);
    return 0u;
}

sint32 sf_EGSGeometry_RotationMatrixToAngleYXZ(uint32 a1, uint32 a2)
{
    sint32 x[4] = {0}, z[4] = {0}, r[4] = {0};
    uint32 arguments[3];

    FUNCTION_MARKER(0x800E0E88u, "SCUS_942.40");
    x[0] = (sint16)*SF_DRAFT_PTR(uint16, a1);
    x[1] = (sint16)*SF_DRAFT_PTR(uint16, a1 + 6u);
    x[2] = (sint16)*SF_DRAFT_PTR(uint16, a1 + 12u);
    z[0] = (sint16)*SF_DRAFT_PTR(uint16, a1 + 4u);
    z[1] = (sint16)*SF_DRAFT_PTR(uint16, a1 + 10u);
    z[2] = (sint16)*SF_DRAFT_PTR(uint16, a1 + 16u);
    arguments[0] = sf_draft_guest_address(z);
    arguments[1] = a2;
    (void)sf_draft_call(0x800E0C00u, 2u, arguments);
    if (z[0] == 0 && z[2] == 0) {
        *SF_DRAFT_PTR(uint32, a2 + 4u) = 0u;
    } else {
        arguments[0] = (uint32)z[0];
        arguments[1] = (uint32)z[2];
        *SF_DRAFT_PTR(uint32, a2 + 4u) = sf_draft_call(0x800EC124u, 2u, arguments);
    }
    r[0] = (sint32)*SF_DRAFT_PTR(uint32, a2);
    r[1] = (sint32)*SF_DRAFT_PTR(uint32, a2 + 4u);
    arguments[0] = sf_draft_guest_address(x);
    arguments[1] = sf_draft_guest_address(r);
    arguments[2] = arguments[0];
    (void)sf_draft_call(0x800E0A8Cu, 3u, arguments);
    arguments[0] = (uint32)x[1];
    arguments[1] = (uint32)x[0];
    *SF_DRAFT_PTR(uint32, a2 + 8u) = sf_draft_call(0x800EC124u, 2u, arguments);
    return 0;
}

uint32 sf_EGSDeviceRender(void)
{
    uint32 index;
    uint32 elapsed;

    FUNCTION_MARKER(0x800D769Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x8011657Cu) += 1u; /* gFrameCounter */
    index = *SF_DRAFT_PTR(uint32, 0x80116584u) + 1u; /* gFrameTickCount */
    *SF_DRAFT_PTR(uint32, 0x80116584u) = index;
    *SF_DRAFT_PTR(uint32, 0x80116580u) += 1u; /* gGlobalFrameCounter */
    if (index == 100u)
        *SF_DRAFT_PTR(uint32, 0x80116584u) = 0u;
    index = *SF_DRAFT_PTR(uint32, 0x80116584u);
    SF_DRAFT_PTR(uint32, 0x8012269Cu)[index] = *SF_DRAFT_PTR(uint32, 0x8011689Cu); /* gFrameTicks[] = clock */
    elapsed = *SF_DRAFT_PTR(uint32, 0x8011689Cu) - *SF_DRAFT_PTR(uint32, 0x80116574u);
    if (sf_GetVideoMode() ? elapsed >= 50u : elapsed >= 60u)
    {
        uint32 now = *SF_DRAFT_PTR(uint32, 0x8011689Cu);
        uint32 count = *SF_DRAFT_PTR(uint32, 0x8011657Cu);
        *SF_DRAFT_PTR(uint32, 0x8011657Cu) = 0u;
        *SF_DRAFT_PTR(uint32, 0x80116574u) = now; /* gSystemCounter */
        *SF_DRAFT_PTR(uint32, 0x80116578u) = count; /* gLastFrameCount */
    }
    (void)sf_draft_call(0x800CA7FCu, 0u, NULL); /* EGSDisplayDraw */
    return 0u;
}

sint32 sf_EGSFrameLookAtPoint_WithReferenceUpDirection(uint32 frame, uint32 relative, uint32 point, uint32 a3, uint32 a4)
{
    uint32 arguments[5];
    sint32 position[4], direction[4];
    sint32 result;

    FUNCTION_MARKER(0x800DD508u, "SCUS_942.40");
    arguments[0] = frame;
    arguments[1] = relative;
    arguments[2] = sf_draft_guest_address(position);
    result = (sint32)sf_draft_call(0x800DC780u, 3u, arguments);
    direction[0] = (sint32)(SF_DRAFT_PTR(uint32, point)[0] - (uint32)position[0]);
    direction[1] = (sint32)(SF_DRAFT_PTR(uint32, point)[1] - (uint32)position[1]);
    direction[2] = (sint32)(SF_DRAFT_PTR(uint32, point)[2] - (uint32)position[2]);
    if (result == 0) {
        arguments[0] = frame;
        arguments[1] = relative;
        arguments[2] = sf_draft_guest_address(direction);
        arguments[3] = a3;
        arguments[4] = a4;
        result = (sint32)sf_draft_call(0x800DD290u, 5u, arguments);
    }
    return result;
}

sint32 sf_EGSMath_VectorApplyRotationMatrix(uint32 vector, uint32 matrix, uint32 output)
{
    uint32 identity;

    FUNCTION_MARKER(0x800D9E9Cu, "SCUS_942.40");
    identity = *SF_DRAFT_PTR(uint32, 0x801165CCu); /* pEGSMathIdentityMatrix */
    if (SF_DRAFT_PTR(uint32, matrix)[0] == SF_DRAFT_PTR(uint32, identity)[0]
        && SF_DRAFT_PTR(uint32, matrix)[1] == SF_DRAFT_PTR(uint32, identity)[1]
        && SF_DRAFT_PTR(uint32, matrix)[2] == SF_DRAFT_PTR(uint32, identity)[2]
        && SF_DRAFT_PTR(uint32, matrix)[3] == SF_DRAFT_PTR(uint32, identity)[3]
        && SF_DRAFT_PTR(sint16, matrix)[8] == SF_DRAFT_PTR(sint16, identity)[8]) {
        uint32 i;
        for (i = 0u; i < 4u; i++)
            SF_DRAFT_PTR(uint32, output)[i] = SF_DRAFT_PTR(uint32, vector)[i];
    } else {
        uint32 arguments[3];
        arguments[0] = matrix;
        arguments[1] = vector;
        arguments[2] = output;
        (void)sf_draft_call(0x800EADF4u, 3u, arguments); /* ApplyMatrixLV */
    }
    return 0;
}

sint32 sf_EGSGeometry_VectorProjectOnPlane(uint32 vector, uint32 normal, uint32 output)
{
    uint32 arguments[2];
    sint32 dot, scaled[3];
    uint32 i;

    FUNCTION_MARKER(0x800E17C0u, "SCUS_942.40");
    dot = 0;
    for (i = 0u; i < 3u; i++) {
        arguments[0] = SF_DRAFT_PTR(uint32, vector)[i];
        arguments[1] = SF_DRAFT_PTR(uint32, normal)[i];
        dot += (sint32)sf_draft_call(0x800C6D4Cu, 2u, arguments); /* EGSMathFIXMul */
    }
    for (i = 0u; i < 3u; i++) {
        arguments[0] = SF_DRAFT_PTR(uint32, normal)[i];
        arguments[1] = (uint32)dot;
        scaled[i] = (sint32)sf_draft_call(0x800C6D4Cu, 2u, arguments);
    }
    for (i = 0u; i < 3u; i++)
        SF_DRAFT_PTR(uint32, output)[i] = SF_DRAFT_PTR(uint32, vector)[i] - (uint32)scaled[i];
    return 0;
}

sint32 sf_EGSGeometry_VectorReflectAboutUnitNormal(uint32 vector, uint32 normal, uint32 output)
{
    uint32 arguments[2];
    sint32 dot, scaled[3];
    uint32 i;

    FUNCTION_MARKER(0x800E0798u, "SCUS_942.40");
    dot = 0;
    for (i = 0u; i < 3u; i++) {
        arguments[0] = SF_DRAFT_PTR(uint32, vector)[i];
        arguments[1] = SF_DRAFT_PTR(uint32, normal)[i];
        dot += (sint32)sf_draft_call(0x800C6D4Cu, 2u, arguments); /* EGSMathFIXMul */
    }
    for (i = 0u; i < 3u; i++) {
        arguments[0] = SF_DRAFT_PTR(uint32, normal)[i];
        arguments[1] = (uint32)dot << 1;
        scaled[i] = (sint32)sf_draft_call(0x800C6D4Cu, 2u, arguments);
    }
    for (i = 0u; i < 3u; i++)
        SF_DRAFT_PTR(uint32, output)[i] = SF_DRAFT_PTR(uint32, vector)[i] - (uint32)scaled[i];
    return 0;
}

sint32 sf_EGSDisplayRegisterFootprint(sint32 footprint, uint32 texture, sint32 sector)
{
    sint32 position[3], normal[3];
    uint32 arguments[5];

    FUNCTION_MARKER(0x800CD15Cu, "SCUS_942.40");
    position[0] = *SF_DRAFT_PTR(sint32, (uint32)footprint + 20u);
    position[1] = -*SF_DRAFT_PTR(sint32, (uint32)footprint + 24u);
    position[2] = *SF_DRAFT_PTR(sint32, (uint32)footprint + 28u);
    normal[0] = -*SF_DRAFT_PTR(sint16, (uint32)footprint + 4u);
    normal[1] = *SF_DRAFT_PTR(sint16, (uint32)footprint + 10u);
    normal[2] = -*SF_DRAFT_PTR(sint16, (uint32)footprint + 16u);
    arguments[0] = sf_draft_guest_address(position);
    arguments[1] = (uint32)sector;
    arguments[2] = sf_draft_guest_address(normal);
    arguments[3] = texture;
    arguments[4] = 666u;
    (void)sf_draft_call(0x800CCDD0u, 5u, arguments); /* EGSDisplayRegisterDamage */
    return 0;
}

void sf_EGSDisplaySetFrameRate(uint32 rate)
{
    FUNCTION_MARKER(0x800CDB48u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8, 0x8011646Eu) = (uint8)rate; /* gFrameRate */
}

void sf_EGSDisplaySetTerrainFog(uint32 first, uint32 second)
{
    FUNCTION_MARKER(0x800CB5B8u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x80116458u) = (second << 16) + (uint32)(sint32)(sint16)first; /* gTerrainFog */
}

sint32 sf_EGSDisplaySetFogDepth(uint32 display, uint32 start, uint32 depth)
{
    FUNCTION_MARKER(0x800CB5D4u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint16, display + 228u) = (uint16)start;
    *SF_DRAFT_PTR(uint32, display + 232u) = depth;
    return 0;
}

sint32 sf_EGSDisplaySetAmbient(uint32 display, uint32 red, uint32 green, uint32 blue)
{
    FUNCTION_MARKER(0x800CB5E4u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8, display + 224u) = (uint8)red;
    *SF_DRAFT_PTR(uint8, display + 225u) = (uint8)green;
    *SF_DRAFT_PTR(uint8, display + 226u) = (uint8)blue;
    return 0;
}

void sf_EGSDisplaySetFlashTime(uint32 time)
{
    FUNCTION_MARKER(0x800CC790u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x80116470u) = time; /* gFlashEffect */
    *SF_DRAFT_PTR(uint32, 0x800D37F0u) = 120u; /* gFlashIntensity */
}

void sf_EGSDisplayFlashEffect(uint32 time, uint32 intensity)
{
    FUNCTION_MARKER(0x800CC7A8u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x80116470u) = time; /* gFlashEffect */
    *SF_DRAFT_PTR(uint32, 0x800D37F0u) = intensity; /* gFlashIntensity */
}

void sf_EGSDisplayRedFlashEffect(void)
{
    FUNCTION_MARKER(0x800CC7BCu, "SCUS_942.40");
}

sint32 sf_EGSHogGetIdByName(uint32 hog, uint32 name)
{
    uint32 header, names, offset;
    sint32 index, count;

    FUNCTION_MARKER(0x800DFEB0u, "SCUS_942.40");
    header = *SF_DRAFT_PTR(uint32, hog);
    count = *SF_DRAFT_PTR(sint32, header + 4u);
    names = header + *SF_DRAFT_PTR(uint32, header + 12u);
    for (index = 0, offset = 0u; index < count; ++index) {
        const uint8 *a = SF_DRAFT_PTR(uint8, name), *b = SF_DRAFT_PTR(uint8, names + offset);
        while (*a != 0u && *a == *b) { a++; b++; }
        if (*a == *b)
            break;
        while (*SF_DRAFT_PTR(uint8, names + offset++) != 0u) {
        }
    }
    return index < count ? index : -1;
}

sint32 sf_EGSHogGetBlockInfoFromHeader(uint32 header, uint32 name, uint32 offset, uint32 size)
{
    uint32 count = *SF_DRAFT_PTR(uint32, header + 4u);
    uint32 entries = header + *SF_DRAFT_PTR(uint32, header + 8u);
    uint32 current = header + *SF_DRAFT_PTR(uint32, header + 12u);
    uint32 index;

    FUNCTION_MARKER(0x800E0070u, "SCUS_942.40");
    for (index = 0u; index < count; ++index) {
        const uint8 *a = SF_DRAFT_PTR(uint8, name), *b = SF_DRAFT_PTR(uint8, current);
        while (*a != 0u && *a == *b) { a++; b++; }
        if (*a == *b)
            break;
        while (*SF_DRAFT_PTR(uint8, current++) != 0u) {
        }
    }
    if (index >= count)
        return 0;
    *SF_DRAFT_PTR(uint32, offset) = *SF_DRAFT_PTR(uint32, header + 16u) + SF_DRAFT_PTR(uint32, entries)[index];
    if (index == count - 1u)
        *SF_DRAFT_PTR(uint32, size) = *SF_DRAFT_PTR(uint32, header + 2048u) - SF_DRAFT_PTR(uint32, entries)[index] - 2048u;
    else
        *SF_DRAFT_PTR(uint32, size) = SF_DRAFT_PTR(uint32, entries)[index + 1u] - SF_DRAFT_PTR(uint32, entries)[index];
    return 1;
}

sint32 sf_EGSMathFIX_VectorScaleToLength(uint32 vec, uint32 length, uint32 out)
{
    uint32 arguments[2];
    sint32 modulus, unit[3];
    uint32 i;

    FUNCTION_MARKER(0x800D990Cu, "SCUS_942.40");
    arguments[0] = vec;
    arguments[1] = sf_draft_guest_address(&modulus);
    (void)sf_draft_call(0x800D9580u, 2u, arguments); /* EGSMath_VectorModulus */
    if (modulus == 0)
        return 7;
    for (i = 0u; i < 3u; i++) {
        arguments[0] = SF_DRAFT_PTR(uint32, vec)[i];
        arguments[1] = (uint32)modulus;
        unit[i] = (sint32)sf_draft_call(0x800C6D90u, 2u, arguments); /* EGSMathFIXDiv */
    }
    for (i = 0u; i < 3u; i++) {
        arguments[0] = (uint32)unit[i];
        arguments[1] = length;
        SF_DRAFT_PTR(uint32, out)[i] = sf_draft_call(0x800C6D4Cu, 2u, arguments); /* EGSMathFIXMul */
    }
    return 0;
}

sint32 sf_EGSMathFIX_VectorClipToLength(uint32 v, sint32 max, uint32 out)
{
    uint32 arguments[2];
    sint32 len;
    uint32 i;

    FUNCTION_MARKER(0x800D99C8u, "SCUS_942.40");
    if (max == 0) {
        for (i = 0u; i < 3u; i++)
            SF_DRAFT_PTR(uint32, out)[i] = 0u;
        return 0;
    }
    arguments[0] = v;
    arguments[1] = sf_draft_guest_address(&len);
    (void)sf_draft_call(0x800D9580u, 2u, arguments); /* EGSMath_VectorModulus */
    if (max < 0)
        max = -max;
    if (max < len) {
        for (i = 0u; i < 3u; i++) {
            arguments[0] = SF_DRAFT_PTR(uint32, v)[i];
            arguments[1] = (uint32)len;
            arguments[0] = sf_draft_call(0x800C6D90u, 2u, arguments); /* EGSMathFIXDiv */
            arguments[1] = (uint32)max;
            SF_DRAFT_PTR(uint32, out)[i] = sf_draft_call(0x800C6D4Cu, 2u, arguments); /* EGSMathFIXMul */
        }
    } else {
        for (i = 0u; i < 4u; i++)
            SF_DRAFT_PTR(uint32, out)[i] = SF_DRAFT_PTR(uint32, v)[i];
    }
    return 0;
}

sint32 sf_EGSMathINT_VectorClipToLength(uint32 v, sint32 max, uint32 out)
{
    uint32 arguments[2];
    sint32 len;
    uint32 i;

    FUNCTION_MARKER(0x800D9AD0u, "SCUS_942.40");
    if (max == 0) {
        for (i = 0u; i < 3u; i++)
            SF_DRAFT_PTR(uint32, out)[i] = 0u;
        return 0;
    }
    arguments[0] = v;
    arguments[1] = sf_draft_guest_address(&len);
    (void)sf_draft_call(0x800D9580u, 2u, arguments); /* EGSMath_VectorModulus */
    if (max < 0)
        max = -max;
    if (max < len) {
        for (i = 0u; i < 3u; i++) {
            arguments[0] = SF_DRAFT_PTR(uint32, v)[i];
            arguments[1] = (uint32)len;
            arguments[0] = sf_draft_call(0x800C6D90u, 2u, arguments); /* EGSMathFIXDiv */
            arguments[1] = (uint32)max;
            SF_DRAFT_PTR(uint32, out)[i] = sf_draft_call(0x800C6D4Cu, 2u, arguments); /* EGSMathFIXMul */
        }
    } else {
        for (i = 0u; i < 4u; i++)
            SF_DRAFT_PTR(uint32, out)[i] = SF_DRAFT_PTR(uint32, v)[i];
    }
    return 0;
}

sint32 sf_EGSCameraView(void)
{
    FUNCTION_MARKER(0x800CADDCu, "SCUS_942.40");
    return 0;
}

sint32 sf_SaveCreateContinue(void)
{
    uint32 arguments[3];

    FUNCTION_MARKER(0x80092808u, "SCUS_942.40");
    arguments[0] = 0x80092834u; /* iSaveCreateContinue */
    arguments[1] = 2u;
    arguments[2] = 0xE0C00000u;
    (void)sf_draft_call(0x800C8A9Cu, 3u, arguments); /* EGSDisplayQueueInterrupt */
    return 1;
}

sint32 sf_EGSDisplayFlushClearRegions(void)
{
    FUNCTION_MARKER(0x800C830Cu, "SCUS_942.40");
    return 1;
}

sint32 sf_EGSDisplayClearRegion(void)
{
    FUNCTION_MARKER(0x800C8314u, "SCUS_942.40");
    return 0;
}

uint32 sf_FindFreeFile(void)
{
    uint32 i;

    FUNCTION_MARKER(0x800DED2Cu, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint8, SF_DRAFT_GP + 2488u) == 0u) {
        *SF_DRAFT_PTR(uint8, SF_DRAFT_GP + 2488u) = 1u;
        for (i = 0u; i < 5u; ++i)
            *SF_DRAFT_PTR(uint32, 0x80125264u + i * 20u) = 0xCACACACAu;
    }
    for (i = 0u; i < 5u; ++i) {
        if (*SF_DRAFT_PTR(uint32, 0x80125264u + i * 20u) == 0xCACACACAu) {
            *SF_DRAFT_PTR(uint32, 0x80125264u + i * 20u) = 0u;
            return 0x80125260u + i * 20u;
        }
    }
    return 0u;
}

sint32 sf_PlayingXA(void)
{
    FUNCTION_MARKER(0x800C60B4u, "SCUS_942.40");
    return *SF_DRAFT_PTR(sint32, SF_DRAFT_GP + 1988u);
}

sint32 sf_GetXAStatus(void)
{
    FUNCTION_MARKER(0x800C60C0u, "SCUS_942.40");
    return *SF_DRAFT_PTR(sint32, SF_DRAFT_GP + 1984u);
}

sint32 sf_GetXAPos(void)
{
    FUNCTION_MARKER(0x800C60CCu, "SCUS_942.40");
    return *SF_DRAFT_PTR(sint32, SF_DRAFT_GP + 1980u);
}

uint32 sf_EGSFaceListHead(uint32 list)
{
    FUNCTION_MARKER(0x800CC6D0u, "SCUS_942.40");
    while (*SF_DRAFT_PTR(uint32, list) != 0u)
        list = *SF_DRAFT_PTR(uint32, list);
    return list;
}

sint32 sf_EGSMath_MatrixInvert(uint32 input, uint32 output)
{
    FUNCTION_MARKER(0x800DA474u, "SCUS_942.40");
    /* Host: forwards to the registered native GetMatrix dependency boundary. */
    return EGSMath_MatrixInvert(SF_DRAFT_PTR(SfFrame, input), SF_DRAFT_PTR(SfMatrix32, output));
}

sint32 sf_EGSMath_VectorApplyReverseMatrix(sint32 a1, sint32 a2, uint32 a3)
{
    uint32 inverse[8];

    FUNCTION_MARKER(0x800DA080u, "SCUS_942.40");
    sf_EGSMath_MatrixInvert((uint32)a2, (uint32)sf_draft_guest_address(inverse));
    sf_ApplyMatrixLV((uint32)sf_draft_guest_address(inverse), (uint32)a1, a3);
    *SF_DRAFT_PTR(uint32, a3) += inverse[5];
    *SF_DRAFT_PTR(uint32, a3 + 4u) += inverse[6];
    *SF_DRAFT_PTR(uint32, a3 + 8u) += inverse[7];
    return 0;
}

void sf_EGSDisplayRunTextureAnimations(void)
{
    uint32 node;
    uint32 anim;
    uint32 delay;
    uint32 pos;
    uint32 dest;
    uint32 args[3];
    sint32 ticks;
    uint16 frame;
    sint16 rect[4];

    FUNCTION_MARKER(0x800C83C4u, "SCUS_942.40");
    for (node = *SF_DRAFT_PTR(uint32, SF_DRAFT_GP + 2068u); node != 0u; node = *SF_DRAFT_PTR(uint32, node + 8u)) {
        anim = *SF_DRAFT_PTR(uint32, node);
        rect[2] = (sint16)*SF_DRAFT_PTR(uint8, anim + 8u);
        rect[3] = (sint16)*SF_DRAFT_PTR(uint8, anim + 9u);
        delay = *SF_DRAFT_PTR(uint8, anim + 5u);
        if (delay == 0u)
            return;
        ticks = *SF_DRAFT_PTR(sint32, SF_DRAFT_GP + 2080u);
        if (ticks < *SF_DRAFT_PTR(sint32, anim + 12u) + (sint32)delay)
            return;
        frame = *SF_DRAFT_PTR(uint16, anim + 6u);
        *SF_DRAFT_PTR(sint32, anim + 12u) = ticks;
        pos = *SF_DRAFT_PTR(uint32, anim + 20u) + (uint32)((sint32)(sint16)frame * 4);
        *SF_DRAFT_PTR(uint16, anim + 6u) = (uint16)(frame + 1u);
        rect[0] = *SF_DRAFT_PTR(sint16, pos);
        rect[1] = *SF_DRAFT_PTR(sint16, pos + 2u);
        dest = *SF_DRAFT_PTR(uint32, anim + 16u);
        args[0] = (uint32)sf_draft_guest_address(rect);
        args[1] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, dest);
        args[2] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, dest + 2u);
        sf_draft_call(0x800E536Cu, 3u, args); /* MoveImage */
        if (*SF_DRAFT_PTR(sint16, anim + 6u) == (sint16)*SF_DRAFT_PTR(uint8, anim + 4u))
            *SF_DRAFT_PTR(sint16, anim + 6u) = 0;
    }
}

sint32 sf_collideTransformBox(uint32 bounds, uint32 matrix, uint32 output)
{
    uint32 args[3];
    sint32 extent[3];
    uint32 i;
    uint32 j;

    FUNCTION_MARKER(0x800DE958u, "SCUS_942.40");
    for (i = 0u; i < 3u; ++i)
        extent[i] = *SF_DRAFT_PTR(sint32, bounds + 16u + 4u * i) - *SF_DRAFT_PTR(sint32, bounds + 4u * i);
    for (i = 0u; i < 3u; ++i) {
        for (j = 0u; j < 3u; ++j) {
            args[0] = (uint32)(sint32)*SF_DRAFT_PTR(sint16, matrix + 6u * j + 2u * i);
            args[1] = (uint32)extent[i];
            *SF_DRAFT_PTR(uint32, output + 16u + 16u * i + 4u * j) = sf_draft_call(0x800C6D4Cu, 2u, args); /* EGSMathFIXMul */
        }
    }
    args[0] = bounds;
    args[1] = matrix;
    args[2] = output;
    sf_draft_call(0x800E2274u, 3u, args); /* EGSGeometry_TransformPoint */
    return 0;
}

uint32 sf_SaveGetHighestLevel(void)
{
    uint32 word = *SF_DRAFT_PTR(uint32, 0x801217BCu);
    sint32 level = *SF_DRAFT_PTR(sint16, 0x80130C88u); /* gSysInfo */

    FUNCTION_MARKER(0x800934DCu, "SCUS_942.40");
    if ((sint32)((word >> 18) & 31u) < level)
        *SF_DRAFT_PTR(uint32, 0x801217BCu) = (word & 0xFF83FFFFu) | (((uint32)level & 31u) << 18);
    return (*SF_DRAFT_PTR(uint32, 0x801217BCu) >> 18) & 31u;
}

sint32 sf_EGSGeometry_VectorRotateYXZ(uint32 vector, sint32 angles, uint32 output)
{
    uint32 m[8];
    sint16 rot[4];
    uint32 args[3];
    uint16 *h = (uint16 *)m;
    uint32 i;

    FUNCTION_MARKER(0x800E098Cu, "SCUS_942.40");
    if (*SF_DRAFT_PTR(sint32, vector) != 0 || *SF_DRAFT_PTR(sint32, vector + 4u) != 0 || *SF_DRAFT_PTR(sint32, vector + 8u) != 0) {
        rot[0] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)angles);
        rot[1] = (sint16)*SF_DRAFT_PTR(sint32, (uint32)angles + 4u);
        rot[2] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)angles + 8u);
        rot[3] = 0;
        args[0] = (uint32)sf_draft_guest_address(rot);
        args[1] = (uint32)sf_draft_guest_address(m);
        sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
        h[1] = (uint16)-(sint32)h[1];
        h[3] = (uint16)-(sint32)h[3];
        h[5] = (uint16)-(sint32)h[5];
        h[7] = (uint16)-(sint32)h[7];
        args[0] = (uint32)sf_draft_guest_address(m);
        args[1] = vector;
        args[2] = output;
        sf_draft_call(0x800EADF4u, 3u, args); /* ApplyMatrixLV */
        return 0;
    }
    for (i = 0u; i < 4u; ++i)
        *SF_DRAFT_PTR(uint32, output + 4u * i) = *SF_DRAFT_PTR(uint32, vector + 4u * i);
    return 0;
}

sint32 sf_EGSGeometry_VectorReverseRotateYXZ(uint32 vector, sint32 angles, uint32 output)
{
    uint32 m[8];
    sint16 rot[4];
    uint32 args[3];
    uint16 *h = (uint16 *)m;
    uint32 i;

    FUNCTION_MARKER(0x800E0A8Cu, "SCUS_942.40");
    if (*SF_DRAFT_PTR(sint32, vector) != 0 || *SF_DRAFT_PTR(sint32, vector + 4u) != 0 || *SF_DRAFT_PTR(sint32, vector + 8u) != 0) {
        rot[0] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)angles);
        rot[1] = (sint16)*SF_DRAFT_PTR(sint32, (uint32)angles + 4u);
        rot[2] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)angles + 8u);
        rot[3] = 0;
        args[0] = (uint32)sf_draft_guest_address(rot);
        args[1] = (uint32)sf_draft_guest_address(m);
        sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
        h[1] = (uint16)-(sint32)h[1];
        h[3] = (uint16)-(sint32)h[3];
        h[5] = (uint16)-(sint32)h[5];
        h[7] = (uint16)-(sint32)h[7];
        args[0] = (uint32)sf_draft_guest_address(m);
        args[1] = vector;
        args[2] = output;
        sf_draft_call(0x800EC68Cu, 3u, args); /* ApplyTransposeMatrixLV */
        return 0;
    }
    for (i = 0u; i < 4u; ++i)
        *SF_DRAFT_PTR(uint32, output + 4u * i) = *SF_DRAFT_PTR(uint32, vector + 4u * i);
    return 0;
}

sint32 sf_EGSGeometry_AngleToVectorYX(sint32 a1, uint32 a2)
{
    uint32 m[8];
    sint16 rot[4];
    uint32 args[2];
    uint16 *h = (uint16 *)m;

    FUNCTION_MARKER(0x800E0FE8u, "SCUS_942.40");
    rot[0] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)a1);
    rot[1] = (sint16)*SF_DRAFT_PTR(sint32, (uint32)a1 + 4u);
    rot[2] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)a1 + 8u);
    rot[3] = 0;
    args[0] = (uint32)sf_draft_guest_address(rot);
    args[1] = (uint32)sf_draft_guest_address(m);
    sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
    h[5] = (uint16)-(sint32)h[5];
    *SF_DRAFT_PTR(sint32, a2) = (sint16)h[2];
    *SF_DRAFT_PTR(sint32, a2 + 4u) = (sint16)h[5];
    *SF_DRAFT_PTR(sint32, a2 + 8u) = (sint16)h[8];
    return 0;
}

sint32 sf_EGSFrameSetRotationYXZ(sint32 a1, sint32 a2, sint32 a3)
{
    uint32 m[8];
    sint16 rot[4];
    uint32 args[2];
    uint16 *h = (uint16 *)m;

    FUNCTION_MARKER(0x800DBFD4u, "SCUS_942.40");
    rot[0] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)a3);
    rot[1] = (sint16)*SF_DRAFT_PTR(sint32, (uint32)a3 + 4u);
    rot[2] = (sint16)-*SF_DRAFT_PTR(sint32, (uint32)a3 + 8u);
    rot[3] = 0;
    args[0] = (uint32)sf_draft_guest_address(rot);
    args[1] = (uint32)sf_draft_guest_address(m);
    sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
    h[1] = (uint16)-(sint32)h[1];
    h[3] = (uint16)-(sint32)h[3];
    h[5] = (uint16)-(sint32)h[5];
    h[7] = (uint16)-(sint32)h[7];
    return sf_EGSFrameSetRotationMatrix(a1, (uint32)a2, (uint32)sf_draft_guest_address(m));
}

uint32 sf_EGSDisplayInitTextureAnimation(uint32 first_field, uint32 second_field, uint8 mode, uint8 kind, sint32 priority)
{
    uint32 args[2];
    uint32 anim;

    FUNCTION_MARKER(0x800CC7C4u, "SCUS_942.40");
    args[0] = 24u;
    anim = sf_draft_call(0x800DE414u, 1u, args); /* EGSMemMalloc */
    *SF_DRAFT_PTR(uint8, anim + 8u) = 16u;
    *SF_DRAFT_PTR(uint32, anim + 16u) = first_field;
    *SF_DRAFT_PTR(uint32, anim + 20u) = second_field;
    *SF_DRAFT_PTR(uint8, anim + 4u) = mode;
    *SF_DRAFT_PTR(uint8, anim + 9u) = 64u;
    *SF_DRAFT_PTR(sint16, anim + 6u) = (sint16)(priority >= 0 ? priority : 0);
    *SF_DRAFT_PTR(uint8, anim + 5u) = kind;
    *SF_DRAFT_PTR(uint32, anim + 12u) = 0u;
    args[0] = 0x8011647Cu; /* gTextureAnimationList */
    args[1] = anim;
    *SF_DRAFT_PTR(uint32, anim) = sf_draft_call(0x800DE5E0u, 2u, args); /* EGSListAdd */
    return anim;
}

sint32 sf_EGSDisplayGetSectorRotBoxList(uint32 a1, uint32 a2, uint32 a3)
{
    uint32 sector;
    uint32 list = 0u;

    FUNCTION_MARKER(0x800CCA38u, "SCUS_942.40");
    sector = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, a1 + 16u) + 0x20u);
    if (sector != 0xFFFFFFFFu)
        list = *SF_DRAFT_PTR(uint32, sector + 0x84u);
    if (list == 0u || *SF_DRAFT_PTR(uint32, a1) == 0u) {
        *SF_DRAFT_PTR(uint32, a2) = 0u;
        *SF_DRAFT_PTR(uint32, a3) = 0u;
    } else {
        *SF_DRAFT_PTR(uint32, a2) = *SF_DRAFT_PTR(uint32, list);
        *SF_DRAFT_PTR(uint32, a3) = list + 4u;
    }
    return 0;
}

uint32 sf_EGSDisplayGetMovieHeap(void)
{
    FUNCTION_MARKER(0x800CCA98u, "SCUS_942.40");
    return *SF_DRAFT_PTR(uint32, 0x80116AA4u); /* gTextureCache */
}

void sf_EGSDisplayForceUpdate(uint32 anim)
{
    FUNCTION_MARKER(0x800CCAA8u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8, anim + 8u) |= 0x80u;
}

sint32 sf_EGSFrameRotateYXZ(uint32 frame, uint32 reference, uint32 angles)
{
    uint32 current[8];
    uint32 rotation[8];
    sint16 rot[4];
    uint32 args[3];
    uint16 *h = (uint16 *)rotation;
    sint32 result;

    FUNCTION_MARKER(0x800DBD18u, "SCUS_942.40");
    args[0] = frame;
    args[1] = reference;
    args[2] = (uint32)sf_draft_guest_address(current);
    result = (sint32)sf_draft_call(0x800DB9E0u, 3u, args); /* EGSFrameGetRotationMatrix */
    rot[0] = (sint16)-*SF_DRAFT_PTR(sint32, angles);
    rot[1] = (sint16)*SF_DRAFT_PTR(sint32, angles + 4u);
    rot[2] = (sint16)-*SF_DRAFT_PTR(sint32, angles + 8u);
    rot[3] = 0;
    args[0] = (uint32)sf_draft_guest_address(rot);
    args[1] = (uint32)sf_draft_guest_address(rotation);
    sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
    h[1] = (uint16)-(sint32)h[1];
    h[3] = (uint16)-(sint32)h[3];
    h[5] = (uint16)-(sint32)h[5];
    h[7] = (uint16)-(sint32)h[7];
    args[0] = (uint32)sf_draft_guest_address(rotation);
    args[1] = (uint32)sf_draft_guest_address(current);
    args[2] = args[1];
    sf_draft_call(0x800EACE4u, 3u, args); /* MulMatrix0 */
    if (result == 0) {
        args[0] = frame;
        args[1] = reference;
        args[2] = (uint32)sf_draft_guest_address(current);
        result = (sint32)sf_draft_call(0x800DC0B8u, 3u, args); /* EGSFrameSetRotationMatrix */
    }
    args[0] = frame;
    sf_draft_call(0x800DC678u, 1u, args); /* EGSFrameRotationMatrixOrthonormalize */
    return result;
}

sint32 sf_EGSFrameRevolveYXZ(uint32 frame, uint32 reference, uint32 angles)
{
    uint32 current[8];
    uint32 rotation[8];
    sint16 rot[4];
    uint32 args[3];
    uint16 *h = (uint16 *)rotation;
    sint32 result;

    FUNCTION_MARKER(0x800DBDF8u, "SCUS_942.40");
    args[0] = frame;
    args[1] = reference;
    args[2] = (uint32)sf_draft_guest_address(current);
    result = (sint32)sf_draft_call(0x800DBBD4u, 3u, args); /* EGSFrameGetMatrix */
    rot[0] = (sint16)-*SF_DRAFT_PTR(sint32, angles);
    rot[1] = (sint16)*SF_DRAFT_PTR(sint32, angles + 4u);
    rot[2] = (sint16)-*SF_DRAFT_PTR(sint32, angles + 8u);
    rot[3] = 0;
    args[0] = (uint32)sf_draft_guest_address(rot);
    args[1] = (uint32)sf_draft_guest_address(rotation);
    sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
    h[1] = (uint16)-(sint32)h[1];
    h[3] = (uint16)-(sint32)h[3];
    h[5] = (uint16)-(sint32)h[5];
    h[7] = (uint16)-(sint32)h[7];
    args[0] = (uint32)sf_draft_guest_address(rotation);
    args[1] = (uint32)sf_draft_guest_address(current);
    args[2] = args[1];
    sf_draft_call(0x800EB0D4u, 3u, args); /* CompMatrixLV */
    if (result == 0) {
        args[0] = frame;
        args[1] = reference;
        args[2] = (uint32)sf_draft_guest_address(current);
        result = (sint32)sf_draft_call(0x800DC40Cu, 3u, args); /* EGSFrameSetMatrix */
    }
    args[0] = frame;
    sf_draft_call(0x800DC678u, 1u, args); /* EGSFrameRotationMatrixOrthonormalize */
    return result;
}

sint32 sf_EGSFrameSetOrientation(sint32 a1, uint32 a2, uint32 a3, sint32 a4)
{
    sint32 up[4];
    sint32 side[4];
    sint32 dir[4];
    uint32 rotation[8];
    sint16 rot[4];
    uint32 args[3];
    uint16 *r = (uint16 *)rotation;
    uint32 m[8];
    uint16 *h = (uint16 *)m;
    sint32 roll = a4;

    FUNCTION_MARKER(0x800DD0DCu, "SCUS_942.40");
    if (a1 == 0 || a3 == 0u || (SF_DRAFT_PTR(sint32, a3)[0] == 0 && SF_DRAFT_PTR(sint32, a3)[1] == 0 && SF_DRAFT_PTR(sint32, a3)[2] == 0))
        return 1;
    args[0] = a3;
    args[1] = (uint32)sf_draft_guest_address(dir);
    sf_draft_call(0x800C720Cu, 2u, args); /* GTEMath_VectorNormal */
    up[0] = dir[2];
    up[1] = 0;
    up[2] = -dir[0];
    up[3] = 0;
    if (up[0] == 0 && up[1] == 0 && up[2] == 0)
        up[2] = 4096;
    args[0] = (uint32)sf_draft_guest_address(up);
    args[1] = args[0];
    sf_draft_call(0x800C720Cu, 2u, args); /* GTEMath_VectorNormal */
    args[0] = (uint32)sf_draft_guest_address(dir);
    args[1] = (uint32)sf_draft_guest_address(up);
    args[2] = (uint32)sf_draft_guest_address(side);
    sf_draft_call(0x800EBA78u, 3u, args); /* OuterProduct12 */
    h[0] = (uint16)up[0];
    h[3] = (uint16)up[1];
    h[6] = (uint16)up[2];
    h[1] = (uint16)side[0];
    h[4] = (uint16)side[1];
    h[7] = (uint16)side[2];
    h[2] = (uint16)dir[0];
    h[5] = (uint16)dir[1];
    h[8] = (uint16)dir[2];
    if (roll != 0) {
        rot[0] = 0;
        rot[1] = 0;
        rot[2] = (sint16)-roll;
        rot[3] = 0;
        args[0] = (uint32)sf_draft_guest_address(rot);
        args[1] = (uint32)sf_draft_guest_address(rotation);
        sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
        r[1] = (uint16)-(sint32)r[1];
        r[3] = (uint16)-(sint32)r[3];
        r[5] = (uint16)-(sint32)r[5];
        r[7] = (uint16)-(sint32)r[7];
        args[0] = (uint32)sf_draft_guest_address(m);
        args[1] = (uint32)sf_draft_guest_address(rotation);
        args[2] = (uint32)sf_draft_guest_address(m);
        sf_draft_call(0x800EACE4u, 3u, args); /* MulMatrix0 */
    }
    args[0] = (uint32)a1;
    args[1] = a2;
    args[2] = (uint32)sf_draft_guest_address(m);
    return (sint32)sf_draft_call(0x800DC0B8u, 3u, args); /* EGSFrameSetRotationMatrix */
}

sint32 sf_EGSFrameSetOrientation_WithReferenceUpDirection(uint32 frame, uint32 relative, uint32 direction, uint32 reference, sint32 roll)
{
    sint32 up[4];
    sint32 side[4];
    sint32 dir[4];
    uint32 rotation[8];
    sint16 rot[4];
    uint32 args[3];
    uint16 *r = (uint16 *)rotation;
    uint32 m[8];
    uint16 *h = (uint16 *)m;

    FUNCTION_MARKER(0x800DD290u, "SCUS_942.40");
    if (frame == 0u || direction == 0u || (SF_DRAFT_PTR(sint32, direction)[0] == 0 && SF_DRAFT_PTR(sint32, direction)[1] == 0 && SF_DRAFT_PTR(sint32, direction)[2] == 0))
        return 1;
    args[0] = direction;
    args[1] = (uint32)sf_draft_guest_address(dir);
    sf_draft_call(0x800C720Cu, 2u, args); /* GTEMath_VectorNormal */
    args[0] = reference;
    args[1] = (uint32)sf_draft_guest_address(dir);
    args[2] = (uint32)sf_draft_guest_address(up);
    sf_draft_call(0x800EBA78u, 3u, args); /* OuterProduct12 */
    if (up[0] == 0 && up[1] == 0 && up[2] == 0)
        up[2] = 4096;
    args[0] = (uint32)sf_draft_guest_address(up);
    args[1] = args[0];
    sf_draft_call(0x800C720Cu, 2u, args); /* GTEMath_VectorNormal */
    args[0] = (uint32)sf_draft_guest_address(dir);
    args[1] = (uint32)sf_draft_guest_address(up);
    args[2] = (uint32)sf_draft_guest_address(side);
    sf_draft_call(0x800EBA78u, 3u, args); /* OuterProduct12 */
    h[0] = (uint16)up[0];
    h[3] = (uint16)up[1];
    h[6] = (uint16)up[2];
    h[1] = (uint16)side[0];
    h[4] = (uint16)side[1];
    h[7] = (uint16)side[2];
    h[2] = (uint16)dir[0];
    h[5] = (uint16)dir[1];
    h[8] = (uint16)dir[2];
    if (roll != 0) {
        rot[0] = 0;
        rot[1] = 0;
        rot[2] = (sint16)-roll;
        rot[3] = 0;
        args[0] = (uint32)sf_draft_guest_address(rot);
        args[1] = (uint32)sf_draft_guest_address(rotation);
        sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
        r[1] = (uint16)-(sint32)r[1];
        r[3] = (uint16)-(sint32)r[3];
        r[5] = (uint16)-(sint32)r[5];
        r[7] = (uint16)-(sint32)r[7];
        args[0] = (uint32)sf_draft_guest_address(m);
        args[1] = (uint32)sf_draft_guest_address(rotation);
        args[2] = (uint32)sf_draft_guest_address(m);
        sf_draft_call(0x800EACE4u, 3u, args); /* MulMatrix0 */
    }
    args[0] = frame;
    args[1] = relative;
    args[2] = (uint32)sf_draft_guest_address(m);
    return (sint32)sf_draft_call(0x800DC0B8u, 3u, args); /* EGSFrameSetRotationMatrix */
}

sint32 sf_EGSGeometry_UnitVectorToRotationMatrix(uint32 a1, sint32 a2, uint32 a3)
{
    sint32 up[4];
    sint32 side[4];
    sint32 dir[4];
    uint32 rotation[8];
    sint16 rot[4];
    uint32 args[3];
    uint16 *r = (uint16 *)rotation;
    uint16 *h = SF_DRAFT_PTR(uint16, a3);
    sint32 roll = a2;
    uint32 i;

    FUNCTION_MARKER(0x800E1088u, "SCUS_942.40");
    if (a1 == 0u || (SF_DRAFT_PTR(sint32, a1)[0] == 0 && SF_DRAFT_PTR(sint32, a1)[1] == 0 && SF_DRAFT_PTR(sint32, a1)[2] == 0))
        return 1;
    for (i = 0u; i < 4u; ++i)
        dir[i] = SF_DRAFT_PTR(sint32, a1)[i];
    up[0] = dir[2];
    up[1] = 0;
    up[2] = -dir[0];
    up[3] = 0;
    if (up[0] == 0 && up[1] == 0 && up[2] == 0)
        up[2] = 4096;
    args[0] = (uint32)sf_draft_guest_address(up);
    args[1] = args[0];
    sf_draft_call(0x800C720Cu, 2u, args); /* GTEMath_VectorNormal */
    args[0] = (uint32)sf_draft_guest_address(dir);
    args[1] = (uint32)sf_draft_guest_address(up);
    args[2] = (uint32)sf_draft_guest_address(side);
    sf_draft_call(0x800EBA78u, 3u, args); /* OuterProduct12 */
    h[0] = (uint16)up[0];
    h[3] = (uint16)up[1];
    h[6] = (uint16)up[2];
    h[1] = (uint16)side[0];
    h[4] = (uint16)side[1];
    h[7] = (uint16)side[2];
    h[2] = (uint16)dir[0];
    h[5] = (uint16)dir[1];
    h[8] = (uint16)dir[2];
    if (roll != 0) {
        rot[0] = 0;
        rot[1] = 0;
        rot[2] = (sint16)-roll;
        rot[3] = 0;
        args[0] = (uint32)sf_draft_guest_address(rot);
        args[1] = (uint32)sf_draft_guest_address(rotation);
        sf_draft_call(0x800EBE94u, 2u, args); /* RotMatrixYXZ */
        r[1] = (uint16)-(sint32)r[1];
        r[3] = (uint16)-(sint32)r[3];
        r[5] = (uint16)-(sint32)r[5];
        r[7] = (uint16)-(sint32)r[7];
        args[0] = a3;
        args[1] = (uint32)sf_draft_guest_address(rotation);
        args[2] = a3;
        sf_draft_call(0x800EACE4u, 3u, args); /* MulMatrix0 */
    }
    return 1;
}

sint32 sf_EGSAnimHMDLinkModel(uint32 a1, uint32 a2)
{
    sint32 count;
    sint32 i;
    uint32 tmds;
    uint32 models;

    FUNCTION_MARKER(0x800D9284u, "SCUS_942.40");
    count = *SF_DRAFT_PTR(sint16, 0x801165C8u); /* maxMasterAnims */
    tmds = *SF_DRAFT_PTR(uint32, 0x801168A8u); /* masterAnimTMDs */
    models = *SF_DRAFT_PTR(uint32, 0x801168ACu); /* masterAnims */
    for (i = 0; i < count; ++i) {
        uint32 tmd = *SF_DRAFT_PTR(uint32, tmds + 4u * (uint32)i);
        if (tmd == 0u)
            break;
        if (tmd == a2) {
            *SF_DRAFT_PTR(uint32, a1 + 16u) = *SF_DRAFT_PTR(uint32, models + 4u * (uint32)i);
            return 0;
        }
    }
    return 15;
}

sint32 sf_EGSFrameRemoveNode(sint32 a1)
{
    uint32 frame = (uint32)a1;
    uint32 node;
    uint32 parent;
    uint32 pnode;
    uint32 child;
    uint32 prev;
    uint32 n;

    FUNCTION_MARKER(0x800DB8D4u, "SCUS_942.40");
    if (frame == 0u)
        return 0;
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    if (node == 0u)
        return 43;
    parent = *SF_DRAFT_PTR(uint32, node + 32u);
    if (parent == 0u)
        return 0;
    pnode = *SF_DRAFT_PTR(uint32, parent + 32u);
    if (pnode == 0u)
        return 43;
    child = *SF_DRAFT_PTR(uint32, pnode + 40u);
    if (child == 0u)
        return 43;
    if (frame == child) {
        *SF_DRAFT_PTR(uint32, pnode + 40u) = *SF_DRAFT_PTR(uint32, node + 36u);
    } else {
        for (;;) {
            prev = child;
            n = *SF_DRAFT_PTR(uint32, prev + 32u);
            if (n == 0u)
                return 43;
            child = *SF_DRAFT_PTR(uint32, n + 36u);
            if (child == 0u || child == frame)
                break;
        }
        n = *SF_DRAFT_PTR(uint32, prev + 32u);
        if (n == 0u || *SF_DRAFT_PTR(uint32, n + 36u) == 0u)
            return 43;
        *SF_DRAFT_PTR(uint32, n + 36u) = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, frame + 32u) + 36u);
    }
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    *SF_DRAFT_PTR(uint32, node + 32u) = 0u;
    *SF_DRAFT_PTR(uint8, node + 44u) = 1u;
    return 0;
}

sint32 sf_EGSFrameAddNode(sint32 a1, sint32 a2)
{
    uint32 frame = (uint32)a1;
    uint32 parent = (uint32)a2;
    uint32 node;
    uint32 args[3];
    sint32 err;
    uint32 mat[8];
    sint16 *m = (sint16 *)mat;
    sint32 *t = (sint32 *)mat;
    uint32 i;

    FUNCTION_MARKER(0x800DB730u, "SCUS_942.40");
    if (frame == 0u && parent == 0u)
        return 24;
    if (parent != 0u && *SF_DRAFT_PTR(uint32, parent + 32u) == 0u) {
        args[0] = parent;
        args[1] = 0u;
        err = (sint32)sf_draft_call(0x800DB648u, 2u, args); /* EGSFrameCreateNode */
        if (err != 0)
            return err;
    }
    if (frame == 0u)
        return 0;
    node = *SF_DRAFT_PTR(uint32, frame + 32u);
    if (node == 0u) {
        args[0] = frame;
        args[1] = parent;
        return (sint32)sf_draft_call(0x800DB648u, 2u, args); /* EGSFrameCreateNode */
    }
    if (*SF_DRAFT_PTR(uint32, node + 32u) != 0u) {
        args[0] = frame;
        sf_draft_call(0x800DB8D4u, 1u, args); /* EGSFrameRemoveNode */
    }
    *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, frame + 32u) + 32u) = parent;
    if (parent != 0u) {
        *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, frame + 32u) + 36u) = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, parent + 32u) + 40u);
        *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, parent + 32u) + 40u) = frame;
    }
    if (*SF_DRAFT_PTR(uint8, *SF_DRAFT_PTR(uint32, frame + 32u) + 44u) != 0u)
        return 0;
    for (i = 0u; i < 9u; ++i)
        m[i] = *SF_DRAFT_PTR(sint16, frame + 2u * i);
    m[1] = (sint16)-m[1];
    m[3] = (sint16)-m[3];
    m[5] = (sint16)-m[5];
    m[7] = (sint16)-m[7];
    t[5] = *SF_DRAFT_PTR(sint32, frame + 20u);
    t[6] = -*SF_DRAFT_PTR(sint32, frame + 24u);
    t[7] = *SF_DRAFT_PTR(sint32, frame + 28u);
    args[0] = frame;
    args[1] = 0u;
    args[2] = (uint32)sf_draft_guest_address(mat);
    sf_draft_call(0x800DC40Cu, 3u, args); /* EGSFrameSetMatrix */
    return 0;
}

sint32 sf_EGSDeviceCounterUnsetPeriodicCallback(sint32 a1)
{
    uint32 node;
    uint32 previous = 0u;
    uint8 saved;

    FUNCTION_MARKER(0x800D89D8u, "SCUS_942.40");
    if (a1 == 0)
        return 1;
    node = *SF_DRAFT_PTR(uint32, 0x801168A0u); /* sf_counter_list */
    saved = *SF_DRAFT_PTR(uint8, 0x801168A4u); /* sf_counter_lock */
    *SF_DRAFT_PTR(uint8, 0x801168A4u) = 1u;
    while (node != 0u && node != (uint32)a1) {
        previous = node;
        node = *SF_DRAFT_PTR(uint32, node + 12u);
    }
    if (node == 0u) {
        *SF_DRAFT_PTR(uint8, 0x801168A4u) = saved;
        return 1;
    }
    if (previous == 0u)
        *SF_DRAFT_PTR(uint32, 0x801168A0u) = *SF_DRAFT_PTR(uint32, node + 12u);
    else
        *SF_DRAFT_PTR(uint32, previous + 12u) = *SF_DRAFT_PTR(uint32, node + 12u);
    *SF_DRAFT_PTR(uint32, node + 4u) = 0xCACACACAu;
    *SF_DRAFT_PTR(uint8, 0x801168A4u) = saved;
    return 0;
}

uint32 sf_EGSDeviceFrameRateLastNFrames(sint16 n)
{
    sint32 count;
    sint32 index;
    uint32 now;
    sint32 rate;
    uint32 fps;
    uint32 elapsed;

    FUNCTION_MARKER(0x800D8A70u, "SCUS_942.40");
    count = *SF_DRAFT_PTR(sint32, 0x80116584u); /* gFrameTickCount */
    index = count - n;
    now = *SF_DRAFT_PTR(uint32, 0x8012269Cu + 4u * (uint32)count); /* gFrameTicks */
    rate = sf_draft_call(0x800E4C68u, 0u, 0) != 0u ? 50 : 60; /* GetVideoMode */
    if (index < 0)
        index += 100;
    elapsed = now - *SF_DRAFT_PTR(uint32, 0x8012269Cu + 4u * (uint32)index);
    if (elapsed == 0u)
        return 0u;
    fps = (uint32)(n * rate) / elapsed;
    return fps > (uint32)(rate >> 1) ? (uint32)(rate >> 1) : fps;
}

uint32 sf_EGSDisplayFlashlightOn(uint32 light)
{
    uint32 args[2];

    FUNCTION_MARKER(0x800CD734u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, light) != 0u || *SF_DRAFT_PTR(uint32, light + 8u) == 0u)
        return 0u;
    args[0] = 0x80116464u; /* gFlashlightList */
    args[1] = light;
    *SF_DRAFT_PTR(uint32, light) = sf_draft_call(0x800DE5E0u, 2u, args); /* EGSListAdd */
    return 1u;
}

uint32 sf_EGSDisplayIsFlashlightOn(uint32 light)
{
    FUNCTION_MARKER(0x800CD7DCu, "SCUS_942.40");
    return *SF_DRAFT_PTR(uint32, light) != 0u;
}

sint32 sf_EGSDisplayQueueInterrupt(sint32 a1, sint32 a2, sint32 a3)
{
    uint32 callback = (uint32)a1;
    sint32 delay = a2;
    uint32 argument = (uint32)a3;
    uint32 node;
    uint32 item;
    uint32 slot = 0u;
    uint32 args[2];
    sint32 i;

    FUNCTION_MARKER(0x800C8A9Cu, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, 0x801164CCu); /* gDisplayInterruptList */
    if (*SF_DRAFT_PTR(uint8, 0x801164ECu) != 0u) { /* sfDisplayInterruptReset */
        for (i = 0; i < 12; ++i)
            *SF_DRAFT_PTR(uint32, 0x80130078u + 12u * (uint32)i) = 0u; /* gDisplayInterruptArray */
        *SF_DRAFT_PTR(uint8, 0x801164ECu) = 0u;
    }
    for (; node != 0u; node = *SF_DRAFT_PTR(uint32, node + 8u)) {
        item = *SF_DRAFT_PTR(uint32, node);
        if (*SF_DRAFT_PTR(uint32, item) == callback && *SF_DRAFT_PTR(uint32, item + 8u) == argument) {
            if (delay == 0) {
                args[0] = 0x801164CCu;
                args[1] = node;
                sf_draft_call(0x800DE6E0u, 2u, args); /* EGSListRemove */
                *SF_DRAFT_PTR(uint32, item) = 0u;
            } else {
                *SF_DRAFT_PTR(sint32, item + 4u) = delay;
            }
            return 0;
        }
    }
    if (delay == 0)
        return 0;
    for (i = 0; i < 12; ++i) {
        slot = 0x80130078u + 12u * (uint32)i;
        if (*SF_DRAFT_PTR(uint32, slot) == 0u)
            break;
    }
    if (i < 12) {
        *SF_DRAFT_PTR(uint32, slot) = callback;
        *SF_DRAFT_PTR(sint32, slot + 4u) = delay;
        *SF_DRAFT_PTR(uint32, slot + 8u) = argument;
        args[0] = 0x801164CCu;
        args[1] = slot;
        sf_draft_call(0x800DE5E0u, 2u, args); /* EGSListAdd */
    }
    return 0;
}

void sf_EGSDisplayCheckInterruptQueue(uint8 force)
{
    uint32 node;
    uint32 next;
    uint32 item;
    uint32 callback;
    uint32 args[2];
    sint32 serial;
    sint32 count;

    FUNCTION_MARKER(0x800C8BB0u, "SCUS_942.40");
    node = *SF_DRAFT_PTR(uint32, 0x801164CCu); /* gDisplayInterruptList */
    serial = *SF_DRAFT_PTR(sint32, 0x8012D734u); /* gCameraArray + 156 */
    while (node != 0u) {
        item = *SF_DRAFT_PTR(uint32, node);
        next = *SF_DRAFT_PTR(uint32, node + 8u);
        count = 666;
        if (force != 0u || *SF_DRAFT_PTR(uint32, item + 8u) == 0xE0C00000u) {
            count = *SF_DRAFT_PTR(sint32, item + 4u) - 1;
            *SF_DRAFT_PTR(sint32, item + 4u) = count;
        }
        if (count == 0) {
            callback = *SF_DRAFT_PTR(uint32, item);
            *SF_DRAFT_PTR(uint32, item) = 0u;
            args[0] = 0x801164CCu;
            args[1] = node;
            sf_draft_call(0x800DE6E0u, 2u, args); /* EGSListRemove */
            if (*SF_DRAFT_PTR(sint32, 0x8012D734u) == serial) {
                args[0] = *SF_DRAFT_PTR(uint32, item + 8u);
                sf_draft_call(callback, 1u, args);
            }
        }
        node = next;
    }
}

uint32 sf_EGSDeviceControllerRead(uint32 *output, uint32 port)
{
    uint32 args[4];

    FUNCTION_MARKER(0x800D84E8u, "SCUS_942.40");
    if (port < 8u) {
        *output = 0x80122478u + 60u * port; /* gControllerInfo */
        return 0u;
    }
    args[0] = 1u;
    args[1] = 0u;
    args[2] = 0x800138DCu; /* "s/egsdev.c" */
    args[3] = 692u;
    sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    return 1u;
}

uint32 sf_EGSDeviceControllerGetStatus(uint32 port, uint32 status)
{
    uint32 args[4];

    FUNCTION_MARKER(0x800D8548u, "SCUS_942.40");
    if (port < 8u) {
        *SF_DRAFT_PTR(uint8, status) = *SF_DRAFT_PTR(uint8, 0x80122478u + 60u * port); /* gControllerInfo */
        return 0u;
    }
    args[0] = 1u;
    args[1] = 0u;
    args[2] = 0x800138DCu; /* "s/egsdev.c" */
    args[3] = 718u;
    sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    return 1u;
}

sint32 sf_EGSDisplayPacketAreaMalloc(sint32 a1)
{
    sint32 size;
    sint32 half;
    sint32 area;
    sint32 i;
    uint32 end;
    uint32 block;
    uint32 args[4];

    FUNCTION_MARKER(0x800CB118u, "SCUS_942.40");
    args[0] = 0u;
    sf_draft_call(0x800E5000u, 1u, args); /* DrawSync */
    size = (a1 + 8) & ~7;
    half = size >> 1;
    args[0] = 1u;
    args[1] = 0u;
    args[2] = 0x800138A4u; /* "s/egsdisp.c" */
    if (*SF_DRAFT_PTR(sint32, 0x801164A4u) < half) { /* gPacketAreaSize */
        args[3] = 2107u;
        sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    }
    if (*SF_DRAFT_PTR(sint32, 0x801164ACu) != 0) { /* gPacketAreaMallocSize */
        args[0] = 1u;
        args[1] = 0u;
        args[2] = 0x800138A4u;
        args[3] = 2108u;
        sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    }
    *SF_DRAFT_PTR(sint32, 0x801164ACu) = half;
    area = *SF_DRAFT_PTR(sint32, 0x801164A4u) - half;
    *SF_DRAFT_PTR(sint32, 0x801164A4u) = area;
    *SF_DRAFT_PTR(sint32, 0x801164A8u) -= half; /* gPacketAreaSafeSize */
    end = *SF_DRAFT_PTR(uint32, 0x801168B8u) + (uint32)area; /* gOutPacket */
    *SF_DRAFT_PTR(uint32, 0x801168BCu) = end; /* sf_packet_area_end */
    block = end + (uint32)area;
    for (i = 0; i < size >> 2; i++)
        *SF_DRAFT_PTR(uint32, block + 4u * (uint32)i) = 0u;
    return (sint32)block;
}

sint32 sf_EGSDisplayHMDCache(uint32 a1, sint32 a2)
{
    uint32 hmd = a1;
    uint32 cache;
    uint32 entries;
    uint32 e;
    uint32 owner;
    uint32 args[4];
    sint32 i;

    FUNCTION_MARKER(0x800CBA34u, "SCUS_942.40");
    cache = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, hmd + 16u) + 32u) + 16u);
    if (cache == 0u) {
        args[0] = 1u;
        args[1] = 0u;
        args[2] = 0x800138A4u; /* "s/egsdisp.c" */
        args[3] = 2485u;
        sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    }
    for (i = 0; i < *SF_DRAFT_PTR(sint32, cache); i++) {
        entries = *SF_DRAFT_PTR(uint32, cache + 4u);
        owner = *SF_DRAFT_PTR(uint32, entries + 60u * (uint32)i);
        if (owner != 0u) {
            args[0] = (uint32)(*SF_DRAFT_PTR(uint16, owner + 20u) & 0x3FFu);
            if ((sf_draft_call(0x80016A14u, 1u, args) & 0xFFu) == 0u) /* ValidateHMD */
                *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, cache + 4u) + 60u * (uint32)i) = 0u;
        }
    }
    for (i = 0; i < *SF_DRAFT_PTR(sint32, cache); i++) {
        e = *SF_DRAFT_PTR(uint32, cache + 4u) + 60u * (uint32)i;
        if (a2 != 0) {
            if (*SF_DRAFT_PTR(uint32, e) == 0u) {
                *SF_DRAFT_PTR(uint32, e) = hmd;
                *SF_DRAFT_PTR(uint32, hmd + 24u) = *SF_DRAFT_PTR(uint32, e + 4u);
                *SF_DRAFT_PTR(uint32, hmd + 36u) = *SF_DRAFT_PTR(uint32, e + 8u);
                *SF_DRAFT_PTR(uint32, e + 12u) = 0u;
                args[0] = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, e + 4u) + 56u);
                args[1] = *SF_DRAFT_PTR(uint32, hmd + 12u);
                sf_draft_call(0x800DB730u, 2u, args); /* EGSFrameAddNode */
                return 0;
            }
        } else if (*SF_DRAFT_PTR(uint32, e) == hmd) {
            *SF_DRAFT_PTR(uint32, e) = 0u;
            *SF_DRAFT_PTR(uint32, hmd + 24u) = 0u;
            *SF_DRAFT_PTR(uint32, hmd + 36u) = 0u;
            return 0;
        }
    }
    args[0] = 1u;
    args[1] = 0u;
    args[2] = 0x800138A4u;
    args[3] = 2518u;
    sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    return 0;
}

uint32 sf_EGSDisplayMalloc(sint32 a1)
{
    sint32 used;
    sint32 half;
    sint32 count;
    sint32 i;
    sint32 cameras;
    uint32 args[2];

    FUNCTION_MARKER(0x800CB000u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint32, 0x801164B0u) = 0u; /* gInitHeap */
    used = (*SF_DRAFT_PTR(sint16, 0x80116942u) + 4) * 36; /* gHMDVertTriplets */
    args[0] = (uint32)used;
    *SF_DRAFT_PTR(uint32, 0x800D304Cu) = sf_draft_call(0x800DE414u, 1u, args); /* gSortInfo = EGSMemMalloc */
    for (i = 0; i < (sint32)*SF_DRAFT_PTR(uint16, 0x8011644Cu); i++) { /* gCameraID */
        cameras = (sint32)*SF_DRAFT_PTR(uint16, 0x8011644Cu);
        if (i == cameras - 1)
            used += (sint32)sf_draft_call(0x800CFC08u, 0u, args); /* HMDInitOT */
        args[0] = 0x8012D698u + 244u * (uint32)i; /* gCameraArray */
        args[1] = 0u;
        used += (sint32)sf_draft_call(0x800CAED0u, 2u, args); /* EGSDisplayCameraMalloc */
    }
    half = (a1 - used - 2048) >> 1;
    *SF_DRAFT_PTR(sint32, 0x801164A4u) = half & ~7; /* gPacketAreaSize */
    *SF_DRAFT_PTR(uint8, 0x80116924u) = 1u; /* sfPacketAreaReady */
    *SF_DRAFT_PTR(sint32, 0x801164A8u) = half & ~7; /* gPacketAreaSafeSize */
    count = half / 40;
    args[0] = (uint32)(half & ~7);
    *SF_DRAFT_PTR(uint32, 0x801168BCu) = sf_draft_call(0x800DE414u, 1u, args); /* sf_packet_area_end */
    args[0] = (uint32)*SF_DRAFT_PTR(sint32, 0x801164A4u);
    *SF_DRAFT_PTR(uint32, 0x801168B8u) = sf_draft_call(0x800DE414u, 1u, args); /* gOutPacket */
    *SF_DRAFT_PTR(sint16, 0x80116968u) = (sint16)count; /* gMaxPackets */
    return (uint32)count;
}

void sf_EGSDisplayPacketAreaFree(void)
{
    sint32 malloc_size;
    sint32 size;
    uint32 args[1];

    FUNCTION_MARKER(0x800CB1FCu, "SCUS_942.40");
    malloc_size = *SF_DRAFT_PTR(sint32, 0x801164ACu); /* gPacketAreaMallocSize */
    if (malloc_size != 0) {
        size = *SF_DRAFT_PTR(sint32, 0x801164A4u) + malloc_size; /* gPacketAreaSize */
        *SF_DRAFT_PTR(sint32, 0x801164A8u) += malloc_size; /* gPacketAreaSafeSize */
        *SF_DRAFT_PTR(sint32, 0x801164ACu) = 0;
        *SF_DRAFT_PTR(uint32, 0x801168BCu) = *SF_DRAFT_PTR(uint32, 0x801168B8u) + (uint32)size; /* sf_packet_area_end */
        *SF_DRAFT_PTR(sint32, 0x801164A4u) = size;
        args[0] = 0u;
        sf_draft_call(0x800E5000u, 1u, args); /* DrawSync */
    }
}

uint32 sf_EGSDisplayInfraredOff(uint32 packet)
{
    FUNCTION_MARKER(0x800CFD84u, "SCUS_942.40");
    *SF_DRAFT_PTR(uint16, packet + 6u) &= 0xFFEFu;
    sf_EGSDisplayPacketAreaFree();
    return 0u;
}

uint32 sf_EGSDisplayInfraredOn(uint32 packet, sint32 mode)
{
    uint32 mem;
    uint32 args[4];
    sint32 i;

    FUNCTION_MARKER(0x800CFC9Cu, "SCUS_942.40");
    mem = (uint32)sf_EGSDisplayPacketAreaMalloc(40000);
    args[0] = 1u;
    args[1] = 0u;
    args[2] = 0x800138D0u; /* "s/egshmd.c" */
    if (mem == 0u) {
        args[3] = 262u;
        sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    }
    if (mode >= 2) {
        args[0] = 1u;
        args[1] = 0u;
        args[2] = 0x800138D0u;
        args[3] = 263u;
        sf_draft_call(0x800DDC34u, 4u, args);
    }
    *SF_DRAFT_PTR(uint16, packet + 6u) |= 0x10u;
    *SF_DRAFT_PTR(sint32, 0x80116B28u) = *SF_DRAFT_PTR(sint32, 0x80116544u + 4u * (uint32)mode); /* gInfraredColor = gInfraredModes[mode] */
    for (i = 0; i < 5; i++) {
        uint32 image = 0x8012DFD8u + 68u * (uint32)i; /* gImages */
        *SF_DRAFT_PTR(uint32, image + 12u) = mem;
        mem += 8000u;
        *SF_DRAFT_PTR(uint32, image + 4u) = 0u;
        *SF_DRAFT_PTR(uint32, image + 64u) = 0u;
    }
    *SF_DRAFT_PTR(uint32, 0x80116538u) = 0u; /* gImagePtr */
    return 0u;
}

sint32 sf_egsDisplaySetupDamage(sint32 a1, sint32 a2)
{
    uint32 out = 0x1F8000C0u;
    uint32 cache;
    uint32 e;
    sint32 i;
    sint32 j;
    sint32 n;

    FUNCTION_MARKER(0x800CFDB0u, "SCUS_942.40");
    cache = *SF_DRAFT_PTR(uint32, (uint32)a1 + 16u);
    if ((uint32)a2 == *SF_DRAFT_PTR(uint32, 0x8012D734u)) /* gCameraArray + 156 */
        cache = 0x8011650Cu; /* gGabeCache */
    if (cache != 0u) {
        for (i = 0; i < *SF_DRAFT_PTR(sint32, cache); i++) {
            e = *SF_DRAFT_PTR(uint32, cache + 4u) + 60u * (uint32)i;
            if (*SF_DRAFT_PTR(uint32, e) == (uint32)a2) {
                n = *SF_DRAFT_PTR(sint32, e + 12u);
                for (j = 0; j < n; j++) {
                    *SF_DRAFT_PTR(uint32, out) = *SF_DRAFT_PTR(uint32, e + 16u + 4u * (uint32)j);
                    out += 4u;
                }
                break;
            }
        }
    }
    *SF_DRAFT_PTR(uint32, out) = 0u;
    return 0;
}

sint32 sf_EGSDisplayRegisterHMD(uint32 a1)
{
    uint32 p;
    sint32 count;
    sint32 total = 0;
    sint32 i;
    uint32 q;

    FUNCTION_MARKER(0x800CBBD8u, "SCUS_942.40");
    p = a1 + 4u * *SF_DRAFT_PTR(uint32, a1 + 8u) + 36u;
    count = *SF_DRAFT_PTR(sint32, a1 + 4u);
    for (i = 0; i < count; i++) {
        total += *SF_DRAFT_PTR(sint32, p + 8u);
        p += *SF_DRAFT_PTR(uint32, p);
    }
    if (*SF_DRAFT_PTR(sint16, 0x80116942u) < total) /* gHMDVertTriplets */
        *SF_DRAFT_PTR(sint16, 0x80116942u) = (sint16)total;
    if (*SF_DRAFT_PTR(sint32, a1 + 4u) == 15) {
        q = a1 + *SF_DRAFT_PTR(uint32, a1 + 20u) + 416u;
        *SF_DRAFT_PTR(sint32, q + 4u) = -51;
        *SF_DRAFT_PTR(sint32, q + 20u) = -10;
        *SF_DRAFT_PTR(sint32, q + 36u) = -20;
        *SF_DRAFT_PTR(sint32, q + 52u) = 20;
    }
    return 0;
}

sint32 sf_EGSGeometryINT_VectorGetAngleFromYZPlane(uint32 vector, uint32 angle)
{
    uint32 y;
    uint32 z;
    sint32 yz;

    FUNCTION_MARKER(0x800E0C54u, "SCUS_942.40");
    y = SF_DRAFT_PTR(uint32, vector)[1];
    z = SF_DRAFT_PTR(uint32, vector)[2];
    yz = sf_SquareRoot0((sint32)(y * y + z * z));
    *SF_DRAFT_PTR(sint32, angle) = sf_ratan2(SF_DRAFT_PTR(sint32, vector)[0], yz);
    return 0;
}

sint32 sf_EGSGeometry_VectorProjectOnUnitVector(uint32 vector, uint32 unit, uint32 output)
{
    sint32 dot;

    FUNCTION_MARKER(0x800E1708u, "SCUS_942.40");
    dot = sf_EGSMathFIXMul(SF_DRAFT_PTR(sint32, vector)[0], SF_DRAFT_PTR(sint32, unit)[0])
        + sf_EGSMathFIXMul(SF_DRAFT_PTR(sint32, vector)[1], SF_DRAFT_PTR(sint32, unit)[1])
        + sf_EGSMathFIXMul(SF_DRAFT_PTR(sint32, vector)[2], SF_DRAFT_PTR(sint32, unit)[2]);
    SF_DRAFT_PTR(sint32, output)[0] = sf_EGSMathFIXMul(SF_DRAFT_PTR(sint32, unit)[0], dot);
    SF_DRAFT_PTR(sint32, output)[1] = sf_EGSMathFIXMul(SF_DRAFT_PTR(sint32, unit)[1], dot);
    SF_DRAFT_PTR(sint32, output)[2] = sf_EGSMathFIXMul(SF_DRAFT_PTR(sint32, unit)[2], dot);
    return 0;
}

void sf_SetSoundNoteByID(sint32 id, sint32 a, sint32 b, sint32 c, sint32 d)
{
    uint32 arguments[5];
    uint32 block;

    FUNCTION_MARKER(0x800C2694u, "SCUS_942.40");
    block = sf_FindSoundBlockByID(id);
    if (block != 0u) {
        arguments[0] = block;
        arguments[1] = (uint32)(sint32)(sint16)a;
        arguments[2] = (uint32)(sint32)(sint16)b;
        arguments[3] = (uint32)(sint32)(sint16)c;
        arguments[4] = (uint32)(sint32)(sint16)d;
        (void)sf_draft_call(0x800C2234u, 5u, arguments);
    }
}

uint32 sf_EGSDeviceCdIsStreaming(uint32 streaming)
{
    FUNCTION_MARKER(0x800D8B7Cu, "SCUS_942.40");
    *SF_DRAFT_PTR(uint8, streaming) = *SF_DRAFT_PTR(uint8, 0x80116604u); /* gIsStreamingFlag */
    return 0u;
}

uint32 sf_EGSDevicePlatformInit(void)
{
    FUNCTION_MARKER(0x800D8B94u, "SCUS_942.40");
    return 0u;
}

uint32 sf_EGSMath_VectorApplyMatrix(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800DA004u, "SCUS_942.40");
    sf_ApplyMatrixLV(matrix, input, output);
    SF_DRAFT_PTR(uint32, output)[0] += SF_DRAFT_PTR(uint32, matrix)[5];
    SF_DRAFT_PTR(uint32, output)[1] += SF_DRAFT_PTR(uint32, matrix)[6];
    SF_DRAFT_PTR(uint32, output)[2] += SF_DRAFT_PTR(uint32, matrix)[7];
    return 0u;
}

uint32 sf_EGSFileAccess(uint32 file, uint32 offset)
{
    uint32 args[4];
    sint32 handle;
    uint32 sector;

    FUNCTION_MARKER(0x800DEE4Cu, "SCUS_942.40");
    handle = SF_DRAFT_PTR(sint32, file)[2];
    if (handle <= 0) {
        args[0] = 0u - (uint32)handle;
        args[1] = offset;
        args[2] = 0u;
        (void)sf_draft_call(0x800E3D80u, 3u, args); /* PClseek */
    } else {
        args[0] = file;
        sector = sf_draft_call(0x800EDB24u, 1u, args); /* CdPosToInt */
        if (offset & 0x7FFu) {
            args[0] = 1u;
            args[1] = 0u;
            args[2] = 0x800139D4u; /* SfEgsfileSourceFile */
            args[3] = 204u;
            (void)sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
        }
        args[0] = sector + (offset >> 11);
        args[1] = file + 12u;
        (void)sf_draft_call(0x800EDA20u, 2u, args); /* CdIntToPos */
        SF_DRAFT_PTR(uint32, file)[4] = SF_DRAFT_PTR(uint32, file)[1] - offset;
    }
    return 0u;
}

void sf_StopAllSoundsInBlockByID(sint32 id)
{
    uint32 block;

    FUNCTION_MARKER(0x800C2B18u, "SCUS_942.40");
    block = sf_FindSoundBlockByID(id);
    if (block != 0u)
        (void)sf_draft_call(0x800C2AA8u, 1u, &block); /* StopAllSoundsInBlock */
}

void sf_StopAllSoundsInBlockByNum(uint32 num)
{
    uint32 block;

    FUNCTION_MARKER(0x800C2B48u, "SCUS_942.40");
    block = SF_DRAFT_PTR(uint32, 0x801311B0u)[num]; /* gVabBlock */
    if (block != 0u)
        (void)sf_draft_call(0x800C2AA8u, 1u, &block); /* StopAllSoundsInBlock */
}

void sf_StopSoundByID(sint32 id, sint32 sound)
{
    uint32 args[2];

    FUNCTION_MARKER(0x800C2A28u, "SCUS_942.40");
    args[0] = sf_FindSoundBlockByID(id);
    if (args[0] != 0u) {
        args[1] = (uint32)(sint32)(sint16)sound;
        (void)sf_draft_call(0x800C2900u, 2u, args); /* StopSound */
    }
}

void sf_StopSoundByNum(uint32 num, sint32 sound)
{
    uint32 args[2];

    FUNCTION_MARKER(0x800C2A64u, "SCUS_942.40");
    if (num < 16u && SF_DRAFT_PTR(uint32, 0x801311B0u)[num] != 0u) {
        args[0] = SF_DRAFT_PTR(uint32, 0x801311B0u)[num]; /* gVabBlock */
        args[1] = (uint32)(sint32)(sint16)sound;
        (void)sf_draft_call(0x800C2900u, 2u, args); /* StopSound */
    }
}

sint32 sf_GetSoundNoteByID(sint32 id, sint32 a, sint32 b)
{
    uint32 args[3];

    FUNCTION_MARKER(0x800C2844u, "SCUS_942.40");
    args[0] = sf_FindSoundBlockByID(id);
    if (args[0] == 0u)
        return 0;
    args[1] = (uint32)(sint32)(sint16)a;
    args[2] = (uint32)(sint32)(sint16)b;
    return (sint32)(sint16)sf_draft_call(0x800C277Cu, 3u, args); /* GetSoundNote */
}

sint32 sf_GetSoundNoteByNum(uint32 num, sint32 a, sint32 b)
{
    uint32 args[3];

    FUNCTION_MARKER(0x800C28A4u, "SCUS_942.40");
    if (num < 16u && SF_DRAFT_PTR(uint32, 0x801311B0u)[num] != 0u) {
        args[0] = SF_DRAFT_PTR(uint32, 0x801311B0u)[num]; /* gVabBlock */
        args[1] = (uint32)(sint32)(sint16)a;
        args[2] = (uint32)(sint32)(sint16)b;
        return (sint32)(sint16)sf_draft_call(0x800C277Cu, 3u, args); /* GetSoundNote */
    }
    return -1;
}

sint32 sf_GetSoundNote(uint32 resource, sint16 index, sint32 selector)
{
    uint32 base;
    sint32 i = index;

    FUNCTION_MARKER(0x800C277Cu, "SCUS_942.40");
    if (i == -1)
        return -1;
    if ((sint32)SF_DRAFT_PTR(uint8, resource + 12u)[0] - 1 < i)
        return 0;
    base = SF_DRAFT_PTR(uint32, resource + 4u)[0];
    if ((SF_DRAFT_PTR(uint16, base + 24u * (uint32)i)[0] & 31u) == 11u) {
        i = (sint32)(sint16)(i + 1);
        selector = -1;
    }
    selector = (sint16)selector;
    if (selector == -1)
        return SF_DRAFT_PTR(uint8, base + 24u * (uint32)i + 3u)[0];
    if (selector == -2)
        return SF_DRAFT_PTR(uint8, base + 24u * (uint32)i + 7u)[0];
    return 0;
}

sint32 sf_StopSound(sint32 a1, sint16 a2)
{
    uint32 block = (uint32)a1, tone, args[2];
    sint32 i = a2;

    FUNCTION_MARKER(0x800C2900u, "SCUS_942.40");
    if (i == -1 || (sint32)SF_DRAFT_PTR(uint8, block + 12u)[0] - 1 < i)
        return 0;
    tone = SF_DRAFT_PTR(uint32, block + 4u)[0] + 24u * (uint32)i;
    switch (SF_DRAFT_PTR(uint16, tone)[0] & 31u) {
    case 1u:
        if (SF_DRAFT_PTR(sint8, tone + 16u)[0] != -1) {
            args[0] = ((uint32)SF_DRAFT_PTR(uint8, tone + 2u)[0] << 8) | SF_DRAFT_PTR(uint8, tone + 5u)[0];
            args[1] = ((uint32)SF_DRAFT_PTR(uint8, tone + 17u)[0] << 8) | SF_DRAFT_PTR(uint8, tone + 8u)[0];
            (void)sf_draft_call(0x800F7974u, 2u, args); /* SsVoKeyOff */
            SF_DRAFT_PTR(sint8, tone + 16u)[0] = -1;
            args[0] = block;
            args[1] = (uint32)i;
            (void)sf_draft_call(0x800C49DCu, 2u, args); /* KillAllEventsForSound */
        }
        break;
    case 2u:
        if (SF_DRAFT_PTR(uint8, tone + 3u)[0] != 99u) {
            args[0] = SF_DRAFT_PTR(uint8, tone + 3u)[0];
            args[1] = (uint32)(sint32)SF_DRAFT_PTR(sint8, tone + 4u)[0];
            if ((sint32)args[1] == -1)
                (void)sf_draft_call(0x800F7494u, 1u, args); /* SsSeqStop */
            else
                (void)sf_draft_call(0x800F74BCu, 2u, args); /* SsSepStop */
        }
        break;
    default:
        break;
    }
    return 0;
}

sint32 sf_SoundIsLooping(sint32 a1, sint32 a2)
{
    uint32 block = (uint32)a1, base, type;
    sint32 i = (sint16)a2;

    FUNCTION_MARKER(0x800C2B84u, "SCUS_942.40");
    if (i == -1)
        return -1;
    if ((sint32)SF_DRAFT_PTR(uint8, block + 12u)[0] - 1 < i)
        return 0;
    base = SF_DRAFT_PTR(uint32, block + 4u)[0];
    if ((SF_DRAFT_PTR(uint16, base + 24u * (uint32)i)[0] & 31u) == 11u)
        i = (sint16)(i + 1);
    type = SF_DRAFT_PTR(uint16, base + 24u * (uint32)i)[0] & 31u;
    if (type == 1u)
        return 1;
    if (type == 2u && SF_DRAFT_PTR(uint8, base + 24u * (uint32)i + 5u)[0] == 0u)
        return 1;
    return 0;
}

void sf_SoundRegisterVABCompleteCallback(uint32 callback, uint32 data_1, uint32 data_2)
{
    FUNCTION_MARKER(0x800BF088u, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, 0x801163DCu)[0] = callback; /* gVABDoneCallback */
    SF_DRAFT_PTR(uint32, 0x801163E0u)[0] = data_1;
    SF_DRAFT_PTR(uint32, 0x801163E4u)[0] = data_2;
}

void sf_SetXACallbackFunction(uint32 callback, uint32 frame, uint32 data)
{
    FUNCTION_MARKER(0x800BF144u, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, 0x8011640Cu)[0] = callback; /* gUserXACallback */
    SF_DRAFT_PTR(uint32, 0x80116B40u)[0] = frame;
    SF_DRAFT_PTR(uint32, 0x80116AA0u)[0] = data;
}

uint32 sf_EGSDisplayDeleteAllSprites(void)
{
    FUNCTION_MARKER(0x800C7A84u, "SCUS_942.40");
    return 0u;
}

void sf_EGSDisplaySetFlashlightFrame(uint32 frame)
{
    FUNCTION_MARKER(0x800CC74Cu, "SCUS_942.40");
    (void)frame;
}

void sf_EGSMemDumpHeap(void)
{
    FUNCTION_MARKER(0x800DE40Cu, "SCUS_942.40");

}

uint32 sf_EGSFileSetErrorCallback(uint32 callback)
{
    FUNCTION_MARKER(0x800DF430u, "SCUS_942.40");
    SF_DRAFT_PTR(uint32, 0x80116614u)[0] = callback; /* SfFileCallback */
    return 0u;
}

sint32 sf_iXAPlayAt(uint8 mode, sint32 pos)
{
    uint8 position[4];
    uint32 args[2];

    FUNCTION_MARKER(0x800C64C0u, "SCUS_942.40");
    args[0] = (uint32)pos;
    args[1] = sf_draft_guest_address(position);
    (void)sf_draft_call(0x800C618Cu, 2u, args); /* CDLongToPos */
    SF_DRAFT_PTR(uint32, 0x80116424u)[0] = 0u; /* gXAPos */
    SF_DRAFT_PTR(uint16, 0x80116438u)[0] = 0u; /* gXAStopFrame */
    args[0] = (uint32)mode;
    args[1] = sf_draft_guest_address(position);
    (void)sf_draft_call(0x800ED6FCu, 2u, args); /* CdControlF */
    SF_DRAFT_PTR(uint32, 0x80116430u)[0] = 0u; /* gXAPaused */
    SF_DRAFT_PTR(uint32, 0x8011642Cu)[0] = 1u; /* gXAPlaying */
    return 0;
}

void sf_ContinueXA(void)
{
    uint32 args[2];

    FUNCTION_MARKER(0x800C602Cu, "SCUS_942.40");
    if (SF_DRAFT_PTR(uint32, 0x80116430u)[0] != 0u) { /* gXAPaused */
        args[0] = 6u;
        args[1] = SF_DRAFT_PTR(uint32, 0x80116424u)[0]; /* gXAPos */
        (void)sf_draft_call(0x800C64C0u, 2u, args); /* iXAPlayAt */
    }
}

void sf_checkEndOfStreamCallback(void)
{
    uint8 result[8];
    uint8 position[4];
    uint32 args[3], file;

    FUNCTION_MARKER(0x800DF588u, "SCUS_942.40");
    args[0] = 16u;
    args[1] = 0u;
    args[2] = sf_draft_guest_address(result);
    if (sf_draft_call(0x800ED5C0u, 3u, args) == 1u) { /* CdControl */
        position[0] = result[0];
        position[1] = result[1];
        position[2] = result[2];
        args[0] = sf_draft_guest_address(position);
        file = SF_DRAFT_PTR(uint32, 0x80116600u)[0]; /* gStreamFilePointer */
        if ((sint32)sf_draft_call(0x800EDB24u, 1u, args) > (sint32)SF_DRAFT_PTR(uint32, file + 8u)[0] - 12) {
            args[0] = 1u;
            (void)sf_draft_call(0x800DF6ECu, 1u, args); /* EGSFileStreamPause */
        }
    }
}

sint32 sf_checkStreamReadyCallback(void)
{
    uint8 result[8];
    uint32 args[3];
    sint32 status = 0, tries = 0;

    FUNCTION_MARKER(0x800DF464u, "SCUS_942.40");
    args[0] = 1u;
    args[1] = sf_draft_guest_address(result);
    (void)sf_draft_call(0x800ED558u, 2u, args); /* CdSync */
    if (result[0] != 2u)
        return 0;
    if (SF_DRAFT_PTR(uint32, 0x80116610u)[0] != 0u) {
        args[0] = SF_DRAFT_PTR(uint32, 0x80116610u)[0];
        (void)sf_draft_call(0x800D89D8u, 1u, args); /* EGSDeviceCounterUnsetPeriodicCallback */
    }
    SF_DRAFT_PTR(uint32, 0x80116610u)[0] = 0u;
    while (status == 0) {
        if (++tries > 10)
            break;
        args[0] = 2u;
        args[1] = SF_DRAFT_PTR(uint32, 0x80116600u)[0] + 12u;
        args[2] = 0u;
        status = (sint32)sf_draft_call(0x800ED5C0u, 3u, args); /* CdControl */
        if (status == 1) {
            args[0] = SF_DRAFT_PTR(uint8, 0x80116605u)[0] == 1u ? 192u : 448u;
            status = (sint32)sf_draft_call(0x800F0654u, 1u, args); /* CdRead2 */
        }
    }
    if (status == 0) {
        args[0] = 37u;
        (void)sf_draft_call(0x800DF43Cu, 1u, args);
        args[0] = 1u;
        (void)sf_draft_call(0x800DF6ECu, 1u, args); /* EGSFileStreamPause */
        return 0;
    }
    if (SF_DRAFT_PTR(uint8, 0x80116605u)[0] == 1u && SF_DRAFT_PTR(uint32, 0x8011660Cu)[0] == 0u) {
        args[0] = 0x800DF588u; /* checkEndOfStreamCallback */
        args[1] = 3u;
        args[2] = 0x8011660Cu;
        (void)sf_draft_call(0x800D8930u, 3u, args); /* EGSDeviceCounterSetPeriodicCallback */
    }
    return 0;
}

sint32 sf_EGSFileStreamPlay(sint32 file_, sint8 soundOnly, sint32 endCallback)
{
    uint32 file = (uint32)file_, args[4];
    sint32 status;

    FUNCTION_MARKER(0x800DF600u, "SCUS_942.40");
    if (file == 0u)
        return 1;
    if ((sint32)SF_DRAFT_PTR(uint32, file + 8u)[0] < 0) {
        args[0] = 1u; args[1] = 0u; args[2] = 0x800139D4u; args[3] = 540u;
        (void)sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    }
    if (SF_DRAFT_PTR(uint8, 0x80116604u)[0] == 1u) { /* gIsStreamingFlag */
        args[0] = 0u;
        status = (sint32)sf_draft_call(0x800DF6ECu, 1u, args); /* EGSFileStreamPause */
        if (status != 0)
            return status;
    }
    SF_DRAFT_PTR(uint32, 0x80116600u)[0] = file;
    SF_DRAFT_PTR(uint32, 0x80116608u)[0] = (uint32)endCallback;
    SF_DRAFT_PTR(uint8, 0x80116605u)[0] = (uint8)soundOnly;
    SF_DRAFT_PTR(uint8, 0x80116604u)[0] = 1u;
    if (SF_DRAFT_PTR(uint32, 0x80116610u)[0] != 0u) {
        args[0] = 1u; args[1] = 0u; args[2] = 0x800139D4u; args[3] = 555u;
        (void)sf_draft_call(0x800DDC34u, 4u, args); /* EGSDebugAssert */
    }
    args[0] = 0x800DF464u; /* checkStreamReadyCallback */
    args[1] = 1u;
    args[2] = 0x80116610u;
    status = (sint32)sf_draft_call(0x800D8930u, 3u, args); /* EGSDeviceCounterSetPeriodicCallback */
    if (status != 0)
        return status;
    return 0;
}

sint32 sf_PrepareXA(void)
{
    uint8 param[8];
    uint32 args[3], old;

    FUNCTION_MARKER(0x800C5E64u, "SCUS_942.40");
    if (SF_DRAFT_PTR(uint32, 0x80116428u)[0] == 0u) { /* gXAStatus */
        args[0] = 0x800C6298u;
        old = sf_draft_call(0x800ED5ACu, 1u, args); /* CdReadyCallback */
        if (old != 0x800C6298u)
            SF_DRAFT_PTR(uint32, 0x80116440u)[0] = old; /* oldreadycallback */
        param[0] = 200u;
        args[0] = 14u;
        args[1] = sf_draft_guest_address(param);
        args[2] = 0u;
        (void)sf_draft_call(0x800ED830u, 3u, args); /* CdControlB */
        (void)sf_draft_call(0x800C6264u, 0u, args);
        SF_DRAFT_PTR(uint32, 0x8011642Cu)[0] = 0u;
        SF_DRAFT_PTR(uint32, 0x80116430u)[0] = 0u;
        SF_DRAFT_PTR(uint32, 0x80116428u)[0] = 1u;
    }
    return 0;
}

sint32 sf_UnprepareXA(void)
{
    uint32 args[1];

    FUNCTION_MARKER(0x800C5ED4u, "SCUS_942.40");
    if (SF_DRAFT_PTR(uint32, 0x80116428u)[0] != 0u) {
        if (SF_DRAFT_PTR(uint32, 0x8011642Cu)[0] != 0u)
            (void)sf_draft_call(0x800C6058u, 0u, args); /* StopXA */
        args[0] = 0u;
        (void)sf_draft_call(0x800ED5ACu, 1u, args); /* CdReadyCallback */
        SF_DRAFT_PTR(uint32, 0x80116428u)[0] = 0u;
    }
    return 0;
}

void sf_PauseXA(void)
{
    uint32 args[2];

    FUNCTION_MARKER(0x800C5FF4u, "SCUS_942.40");
    if (SF_DRAFT_PTR(uint32, 0x8011642Cu)[0] != 0u) {
        args[0] = 9u;
        args[1] = 0u;
        (void)sf_draft_call(0x800ED6FCu, 2u, args); /* CdControlF */
        SF_DRAFT_PTR(uint32, 0x80116430u)[0] = 1u;
        SF_DRAFT_PTR(uint32, 0x8011642Cu)[0] = 0u;
    }
}

sint32 sf_StopXA(void)
{
    uint32 args[3];

    FUNCTION_MARKER(0x800C6058u, "SCUS_942.40");
    if (SF_DRAFT_PTR(uint32, 0x8011642Cu)[0] != 0u || SF_DRAFT_PTR(uint32, 0x80116430u)[0] != 0u) {
        SF_DRAFT_PTR(uint32, 0x80116430u)[0] = 0u;
        SF_DRAFT_PTR(uint32, 0x8011642Cu)[0] = 0u;
        args[0] = 9u;
        args[1] = 0u;
        (void)sf_draft_call(0x800ED6FCu, 2u, args); /* CdControlF */
        args[0] = 0u;
        args[1] = 0u;
        args[2] = 0u;
        (void)sf_draft_call(0x800F74F4u, 3u, args); /* SsSetSerialVol */
        (void)sf_draft_call(0x800C6264u, 0u, args);
    }
    return 0;
}

void sf_EGSDisplaySetFlashlightParameters(sint32 intensity, sint32 shift, sint32 base)
{
    sint32 value = (sint16)intensity;

    FUNCTION_MARKER(0x800CC754u, "SCUS_942.40");
    if (value > 128)
        value = 128;
    SF_DRAFT_PTR(uint32, 0x800D37ECu)[0] = (uint32)value; /* gFlashlightIntensity */
    SF_DRAFT_PTR(uint32, 0x800D37E8u)[0] = ((uint32)base << 16) + (uint32)(sint32)(sint16)shift; /* gFlashlightShift */
}

sint32 sf_EGSDisplayTextOverMovies(sint8 a1)
{
    FUNCTION_MARKER(0x800CDA74u, "SCUS_942.40");
    if ((uint8)a1 != 0u)
        SF_DRAFT_PTR(uint16, 0x8012D792u)[0] |= 4u;
    else
        SF_DRAFT_PTR(uint16, 0x8012D792u)[0] &= 0xfffbu;
    return 0;
}

sint32 sf_EGSDeviceGraphicsReset(sint32 mode)
{
    uint32 args[1];

    FUNCTION_MARKER(0x800D7A6Cu, "SCUS_942.40");
    if (mode >= 4 || mode == 2)
        return 1;
    args[0] = (uint32)mode;
    (void)sf_draft_call(0x800E4C84u, 1u, args); /* ResetGraph */
    return 0;
}

uint32 sf_EGSDeviceControllerInit(void)
{
    uint32 args[2];

    FUNCTION_MARKER(0x800D7AACu, "SCUS_942.40");
    args[0] = 0u;
    (void)sf_draft_call(0x8013F4E0u, 1u, args); /* MemCardInit */
    args[0] = 0x80122658u;
    args[1] = 0x80122658u + 34u;
    (void)sf_draft_call(0x80101554u, 2u, args); /* PadInitDirect */
    (void)sf_draft_call(0x800FF454u, 0u, args); /* PadStartCom */
    SF_DRAFT_PTR(uint8, 0x8011688Cu)[0] = 1u;
    return 0u;
}

sint32 sf_ReleaseXA(sint32 block)
{
    sint32 index;

    FUNCTION_MARKER(0x800BF108u, "SCUS_942.40");
    for (index = 0; index < 6; ++index) {
        if (SF_DRAFT_PTR(uint32, 0x8012FBF0u)[index] == (uint32)block) {
            SF_DRAFT_PTR(uint32, 0x8012FBF0u)[index] = 0;
            break;
        }
    }
    return 0;
}

sint32 sf_SetStereoMode(sint16 mode)
{
    FUNCTION_MARKER(0x800C3A8Cu, "SCUS_942.40");
    SF_DRAFT_PTR(sint16, 0x801163C0u)[0] = mode;
    (void)sf_draft_call(mode == 1 ? 0x800FDB84u : 0x800FDB74u, 0u, 0);
    return 1;
}

sint32 sf_GetStereoMode(void)
{
    FUNCTION_MARKER(0x800C3AD0u, "SCUS_942.40");
    return SF_DRAFT_PTR(sint16, 0x801163C0u)[0];
}

sint32 sf_GetSoundVolByID(sint32 id, sint32 a, sint32 b)
{
    uint32 args[3];

    FUNCTION_MARKER(0x800C1A98u, "SCUS_942.40");
    args[0] = sf_FindSoundBlockByID(id);
    if (args[0] == 0u)
        return 0;
    args[1] = (uint32)(sint32)(sint16)a;
    args[2] = (uint32)(sint32)(sint16)b;
    return (sint32)(sint16)sf_draft_call(0x800C19D0u, 3u, args); /* GetSoundVol */
}

sint32 sf_GetSoundVolByNum(uint32 num, sint32 a, sint32 b)
{
    uint32 args[3];

    FUNCTION_MARKER(0x800C1AF8u, "SCUS_942.40");
    if (num < 16u && SF_DRAFT_PTR(uint32, 0x801311B0u)[num] != 0u) {
        args[0] = SF_DRAFT_PTR(uint32, 0x801311B0u)[num]; /* gVabBlock */
        args[1] = (uint32)(sint32)(sint16)a;
        args[2] = (uint32)(sint32)(sint16)b;
        return (sint32)(sint16)sf_draft_call(0x800C19D0u, 3u, args); /* GetSoundVol */
    }
    return -1;
}

sint32 sf_GetSoundVol(sint32 block, uint32 input_index, sint32 selector)
{
    uint32 base;
    uint32 resource = (uint32)block;
    sint32 i = (sint16)input_index;

    FUNCTION_MARKER(0x800C19D0u, "SCUS_942.40");
    if (i == -1)
        return -1;
    if ((sint32)SF_DRAFT_PTR(uint8, resource + 12u)[0] - 1 < i)
        return 0;
    base = SF_DRAFT_PTR(uint32, resource + 4u)[0];
    if ((SF_DRAFT_PTR(uint16, base + 24u * (uint32)i)[0] & 31u) == 11u) {
        i = (sint32)(sint16)(i + 1);
        selector = -1;
    }
    selector = (sint16)selector;
    if (selector == -1)
        return SF_DRAFT_PTR(uint8, base + 24u * (uint32)i + 12u)[0];
    if (selector == -2)
        return SF_DRAFT_PTR(uint8, base + 24u * (uint32)i + 9u)[0];
    return 0;
}

void sf_SetSoundVolByID(sint32 id, sint32 a, sint32 b, sint32 c, sint32 d)
{
    uint32 arguments[5];
    uint32 block;

    FUNCTION_MARKER(0x800C18E8u, "SCUS_942.40");
    block = sf_FindSoundBlockByID(id);
    if (block != 0u) {
        arguments[0] = block;
        arguments[1] = (uint32)(sint32)(sint16)a;
        arguments[2] = (uint32)(sint32)(sint16)b;
        arguments[3] = (uint32)(sint32)(sint16)c;
        arguments[4] = (uint32)(sint32)(sint16)d;
        (void)sf_draft_call(0x800C12E4u, 5u, arguments);
    }
}

void sf_SetSoundVolByNum(uint32 num, sint32 a, sint32 b, sint32 c, sint32 d)
{
    uint32 arguments[5];

    FUNCTION_MARKER(0x800C1964u, "SCUS_942.40");
    if (num < 16u && SF_DRAFT_PTR(uint32, 0x801311B0u)[num] != 0u) {
        arguments[0] = SF_DRAFT_PTR(uint32, 0x801311B0u)[num];
        arguments[1] = (uint32)(sint32)(sint16)a;
        arguments[2] = (uint32)(sint32)(sint16)b;
        arguments[3] = (uint32)(sint32)(sint16)c;
        arguments[4] = (uint32)(sint32)(sint16)d;
        (void)sf_draft_call(0x800C12E4u, 5u, arguments);
    }
}

void sf_SetSoundPanByID(sint32 id, sint32 a, sint32 b, sint32 c, sint32 d)
{
    uint32 arguments[5];
    uint32 block;

    FUNCTION_MARKER(0x800C214Cu, "SCUS_942.40");
    block = sf_FindSoundBlockByID(id);
    if (block != 0u) {
        arguments[0] = block;
        arguments[1] = (uint32)(sint32)(sint16)a;
        arguments[2] = (uint32)(sint32)(sint16)b;
        arguments[3] = (uint32)(sint32)(sint16)c;
        arguments[4] = (uint32)(sint32)(sint16)d;
        (void)sf_draft_call(0x800C1CE0u, 5u, arguments);
    }
}

void sf_SetSoundPanByNum(uint32 num, sint32 a, sint32 b, sint32 c, sint32 d)
{
    uint32 arguments[5];

    FUNCTION_MARKER(0x800C21C8u, "SCUS_942.40");
    if (num < 16u && SF_DRAFT_PTR(uint32, 0x801311B0u)[num] != 0u) {
        arguments[0] = SF_DRAFT_PTR(uint32, 0x801311B0u)[num];
        arguments[1] = (uint32)(sint32)(sint16)a;
        arguments[2] = (uint32)(sint32)(sint16)b;
        arguments[3] = (uint32)(sint32)(sint16)c;
        arguments[4] = (uint32)(sint32)(sint16)d;
        (void)sf_draft_call(0x800C1CE0u, 5u, arguments);
    }
}

sint32 sf_EGSDeviceUnhang(void)
{
    sint32 tick;
    FUNCTION_MARKER(0x800D86C4u, "SCUS_942.40");
    tick = SF_DRAFT_PTR(sint32, 0x80116598u)[0];
    SF_DRAFT_PTR(uint8, 0x801165B8u)[0] = 0;
    SF_DRAFT_PTR(uint32, 0x801165A0u)[0] = 0;
    SF_DRAFT_PTR(uint32, 0x801165A4u)[0] = 0;
    SF_DRAFT_PTR(uint32, 0x8011659Cu)[0] = 0;
    SF_DRAFT_PTR(sint32, 0x80116594u)[0] = tick;
    return tick;
}

sint32 sf_EGSGeometry_ReverseTransformSegment(uint32 input, uint32 matrix, uint32 output)
{
    SfMatrix32 inverse;
    uint32 temporary;

    FUNCTION_MARKER(0x800E23ECu, "SCUS_942.40");
    temporary = (uint32)sf_draft_guest_address(&inverse);
    sf_EGSMath_MatrixInvert(matrix, temporary);
    sf_EGSGeometry_TransformSegment(input, temporary, output);
    return 1;
}

sint32 sf_EGSGeometry_TransformLine(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E247Cu, "SCUS_942.40");
    return sf_EGSGeometry_TransformSegment(input, matrix, output);
}

sint32 sf_EGSGeometry_ReverseTransformLine(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2508u, "SCUS_942.40");
    sf_EGSGeometry_ReverseTransformSegment(input, matrix, output);
    return 0;
}

sint32 sf_EGSGeometry_TransformRay(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E2528u, "SCUS_942.40");
    return sf_EGSGeometry_TransformSegment(input, matrix, output);
}

sint32 sf_EGSGeometry_ReverseTransformRay(uint32 input, uint32 matrix, uint32 output)
{
    FUNCTION_MARKER(0x800E25B4u, "SCUS_942.40");
    sf_EGSGeometry_ReverseTransformSegment(input, matrix, output);
    return 0;
}

sint32 sf_EGSGeometry_GetBoxPoints(uint32 box, uint32 points, uint32 matrix)
{
    FUNCTION_MARKER(0x800E29B0u, "SCUS_942.40");
    if (box == 0u || points == 0u)
        return 1;
    return EGSGeometry_GetBoxPoints(SF_DRAFT_PTR(sint32, box),
                                    SF_DRAFT_PTR(SfRotAngles, points),
                                    matrix == 0u ? NULL : SF_DRAFT_PTR(SfMatrix32, matrix));
}

sint32 sf_EGSDisplayDeleteAnim(sint32 display, uint32 animation)
{
    uint32 definition, flags, list, active;

    FUNCTION_MARKER(0x800C8218u, "SCUS_942.40");
    if (*SF_DRAFT_PTR(uint32, (uint32)display + 20u) != 0u)
        return 0;
    if (animation == 0u)
        return 1;
    definition = *SF_DRAFT_PTR(uint32, animation + 16u);
    flags = *SF_DRAFT_PTR(uint32, definition + 40u);
    list = *SF_DRAFT_PTR(uint32, animation);
    if (list != 0u) {
        if (flags & 0x400000u) {
            while ((active = (uint32)sf_EGSDisplayGetHA((sint32)animation, -1)) != 0u)
                sf_EGSDisplayHAStop((sint32)animation, *SF_DRAFT_PTR(sint16, active + 4u));
        }
        sf_EGSListRemove((uint32)display + 140u, *SF_DRAFT_PTR(uint32, animation));
        *SF_DRAFT_PTR(uint32, animation) = 0u;
    }
    return 0;
}

sint32 sf_EGSFrameSetMatrix(uint32 a1, uint32 a2, sint32 a3)
{
    uint32 matrix = (uint32)a3, owner, parent;
    uint32 inverse[8], composed[8];
    FUNCTION_MARKER(0x800DC40Cu, "SCUS_942.40");
    if (a1 == 0u)
        return 24;
    sf_get_matrix_adjust(SF_DRAFT_PTR(SfMatrix32, matrix));
    owner = *SF_DRAFT_PTR(uint32, a1 + 32u);
    if (owner != 0u)
    {
        parent = *SF_DRAFT_PTR(uint32, owner + 32u);
        if (a2 == parent)
        {
            sf_get_matrix_copy(SF_DRAFT_PTR(SfMatrix32, owner), SF_DRAFT_PTR(SfMatrix32, matrix), 4u);
        }
        else if (a2 != 0u && parent == 0u)
        {
            sf_CompMatrixLV(a2, matrix, owner);
        }
        else if (a2 == 0u && parent != 0u)
        {
            sf_EGSMath_MatrixInvert(parent, (uint32)sf_draft_guest_address(inverse));
            owner = *SF_DRAFT_PTR(uint32, a1 + 32u);
            sf_CompMatrixLV((uint32)sf_draft_guest_address(inverse), matrix, owner);
        }
        else
        {
            sf_CompMatrixLV(a2, matrix, (uint32)sf_draft_guest_address(composed));
            sf_EGSMath_MatrixInvert(*SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, a1 + 32u) + 32u), (uint32)sf_draft_guest_address(inverse));
            owner = *SF_DRAFT_PTR(uint32, a1 + 32u);
            sf_CompMatrixLV((uint32)sf_draft_guest_address(inverse), (uint32)sf_draft_guest_address(composed), owner);
        }
        *SF_DRAFT_PTR(uint8, *SF_DRAFT_PTR(uint32, a1 + 32u) + 44u) = 1u;
    }
    else if (a2 == 0u)
    {
        sf_get_matrix_copy(SF_DRAFT_PTR(SfMatrix32, a1), SF_DRAFT_PTR(SfMatrix32, matrix), 4u);
    }
    else
    {
        sf_CompMatrixLV(a2, matrix, a1);
    }
    sf_get_matrix_adjust(SF_DRAFT_PTR(SfMatrix32, matrix));
    return 0;
}

sint32 sf_EGSFrameSetRotationMatrix(sint32 frame_word, uint32 relative, uint32 matrix)
{
    uint32 frame = (uint32)frame_word, owner, parent, source, destination, i;
    SfMatrix32 inverse, product;
    uint32 inverse_address, product_address;

    FUNCTION_MARKER(0x800DC0B8u, "SCUS_942.40");
    if (frame == 0u)
        return 24;
    sf_get_matrix_adjust(SF_DRAFT_PTR(SfMatrix32, matrix));
    owner = *SF_DRAFT_PTR(uint32, frame + 32u);
    if (owner != 0u) {
        parent = *SF_DRAFT_PTR(uint32, owner + 32u);
        if (relative == parent) {
            for (i = 0u; i < 9u; ++i) {
                owner = *SF_DRAFT_PTR(uint32, frame + 32u);
                SF_DRAFT_PTR(uint16, owner)[i] = SF_DRAFT_PTR(uint16, matrix)[i];
            }
        } else if (parent == 0u) {
            sf_MulMatrix0(relative, matrix, owner);
        } else {
            source = matrix;
            if (relative != 0u) {
                product_address = (uint32)sf_draft_guest_address(&product);
                sf_MulMatrix0(relative, matrix, product_address);
                source = product_address;
                owner = *SF_DRAFT_PTR(uint32, frame + 32u);
                parent = *SF_DRAFT_PTR(uint32, owner + 32u);
            }
            inverse_address = (uint32)sf_draft_guest_address(&inverse);
            sf_TransposeMatrix(parent, (sint32)inverse_address);
            for (i = 0u; i < 3u; ++i) {
                owner = *SF_DRAFT_PTR(uint32, frame + 32u);
                parent = *SF_DRAFT_PTR(uint32, owner + 32u);
                inverse.translation[i] = SF_DRAFT_PTR(uint32, parent)[5u + i];
            }
            destination = *SF_DRAFT_PTR(uint32, frame + 32u);
            sf_MulMatrix0(inverse_address, source, destination);
        }
        owner = *SF_DRAFT_PTR(uint32, frame + 32u);
        *SF_DRAFT_PTR(uint8, owner + 44u) = 1u;
    } else if (relative != 0u) {
        sf_MulMatrix0(relative, matrix, frame);
    } else {
        for (i = 0u; i < 9u; ++i)
            SF_DRAFT_PTR(uint16, frame)[i] = SF_DRAFT_PTR(uint16, matrix)[i];
    }
    sf_get_matrix_adjust(SF_DRAFT_PTR(SfMatrix32, matrix));
    return 0;
}

sint32 sf_EGSMath_VectorModulus(uint32 vector, uint32 output)
{
    FUNCTION_MARKER(0x800D9580u, "SCUS_942.40");
    return EGSMath_VectorModulus(SF_DRAFT_PTR(sint32, vector), SF_DRAFT_PTR(sint32, output));
}

sint32 sf_EGSDisplayHASetCurrentFrame(sint32 display, sint32 id, sint32 frame)
{
    FUNCTION_MARKER(0x800CD230u, "SCUS_942.40");
    return EGSDisplayHASetCurrentFrame(SF_DRAFT_PTR(uint8, display), id, (uint32)frame);
}

sint32 sf_PlaySoundVolPanByID(sint32 key, sint32 sound, sint32 volume, sint32 pan)
{
    uint32 block;
    uint32 args[4];

    FUNCTION_MARKER(0x800C03CCu, "SCUS_942.40");
    block = sf_FindSoundBlockByID(key);
    if (block == 0u)
        return -1;
    args[0] = block;
    args[1] = (uint32)(sint32)(sint16)sound;
    args[2] = (uint32)(sint32)(sint16)volume;
    args[3] = (uint32)(sint32)(sint16)pan;
    return (sint16)sf_draft_call(0x800BFC68u, 4u, args);
}

sint32 sf_PlaySoundVolPanByNum(uint32 key, sint32 sound, sint32 volume, sint32 pan)
{
    uint32 block;
    uint32 args[4];

    FUNCTION_MARKER(0x800C0440u, "SCUS_942.40");
    if (key >= 16u)
        return -1;
    block = SF_DRAFT_PTR(uint32, 0x801311B0u)[key];
    if (block == 0u)
        return -1;
    args[0] = block;
    args[1] = (uint32)(sint32)(sint16)sound;
    args[2] = (uint32)(sint32)(sint16)volume;
    args[3] = (uint32)(sint32)(sint16)pan;
    return (sint16)sf_draft_call(0x800BFC68u, 4u, args);
}
