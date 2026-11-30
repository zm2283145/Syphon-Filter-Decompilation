#include "symbol_addresses.h"
#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
void sub_800D2424(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sf_EGSDisplayGetSectorBox(sint32 a1, uint32 a2);
sint32 sf_EGSDisplayPointColor(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayFindHMDBoneNormalFacing(sint32 model, sint32 index, sint32 output, sint32 descriptor);
sint32 sf_EGSDisplayFindAnimBoneVertexNearAndFacing(sint32 a1, sint32 a2, sint32 a3, uint32 a4);
BOOL sub_800D3050(sint32 a1);
sint32 sub_800D3100(uint32 a1, uint32 a2, sint32 a3);
void sub_800D39D8(uint32 A0);
uint32 sub_800D3CB4(uint32 packed_color, uint32 increment, uint32 channel_mask);
void sub_800D3D50(uint32 record, uint32 rgbflags, uint32 index, uint32 polygon, uint32 primitive, uint32 mode, uint32 buffer_base, uint32 channel_mask, uint32 *vertex_buffer, sint16 coords[4]);
void sub_800D3EF4(sint32 record_count, sint32 vertical_radius, uint32 packed_xy0, uint32 packed_xy1, uint32 packed_xy2, uint32 polygon, uint32 rgb_base, uint32 mode, uint32 buffer_base, uint32 channel_mask, uint32 *vertex_buffer);
sint32 sub_800D40A4(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
uint32 sub_800D5100(uint32 region, uint32 scratch, uint32 vertex0, uint32 vertex1, uint32 vertex2, sint32 extent, uint32 record, uint32 vertex_pool);
void sub_800D5624(uint32 scratch, sint16 output[4]);
sint32 sub_800D5680(uint32 record_base);
uint32 sub_800D57A4(uint32 fourth_sxy, uint32 primitive_kind);
sint32 sub_800D5824(uint32 fourthSXY, uint32 triangle);
sint32 sub_800D59CC(uint32 a1, uint32 ordering_table);
void sub_800D5B50(uint32 polygon, uint32 *cursor, uint32 ordering_table, uint32 depth_flags);
void sf_EGSDisplaySortDamage(sint32 geometry, sint32 mode, sint32 ordering_table, uint32 uv);
sint32 sf_EGSDisplaySectorOnScreen(sint32 a1);
sint32 sub_800D6C14(sint32 a1, sint32 a2, sint32 a3);
sint32 sf_EGSDisplaySortFog(uint32 a1, sint32 a2);
void sub_800D7110(uint32 polygon, uint32 *cursor, uint32 ordering_table, uint32 depth_flags);
uint32 sub_800D7614(void);
uint32 sub_800D769C(void);
uint32 sub_800D7758(uint32 value);
uint32 sf_EGSDeviceGraphicsInit(uint32 width, uint32 height, uint32 mode);
sint32 sub_800D7854(sint32 a1, sint32 a2, uint32 a3);
uint32 sf_EGSDeviceGraphicsClearScreen(uint32 color);
sint32 sf_EGSDeviceGraphicsSetColorMode(uint32 a1);
sint32 sub_800D7A14(uint32 result);
sint32 sub_800D7A28(sint32 a1, sint32 a2);
uint32 sf_EGSDeviceGraphicsGetResolution(uint16 *screen_x, uint16 *screen_y);
uint32 sub_800D7AAC(void);
sint32 sub_800D7AEC(sint32 a1, uint32 a2, sint32 a3);
uint32 sub_800D837C(void);
uint32 sub_800D84E8(uint32 *output, uint32 port);
void sub_800D85A8(uint32 index);
sint32 sub_800D85BC(sint32 a1, uint32 a2, uint32 a3);
sint32 sub_800D87E0(void);
uint32 sf_EGSDeviceCounterInitSystemClock(void);
sint32 sf_EGSDeviceCounterSetPeriodicCallback(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSDeviceCounterUnsetPeriodicCallback(sint32 a1);
sint32 sub_800D8B38(uint32 *descriptor_output);
uint32 sf_EGSDeviceCdInit(void);
uint32 sf_FindMasterAnim(uint32 a1, sint32 a2, sint32 a3);
sint32 sub_800D8CDC(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
uint32 sf_EGSAnimCreateMasterAnim(uint32 a1, sint32 a2);
uint32 sf_EGSAnimGetBox(uint32 object, uint32 reserved, uint32 output);
uint32 sf_EGSAnimGetFrame(uint32 object, uint32 output);
sint32 sf_EGSAnimInitBox(uint32 a1, uint32 a2);
sint32 sf_EGSAnimShowDetailDef(sint32 object);
sint32 sf_InitMasters(void);
sint32 sub_800D9110(uint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 a9, sint32 a10);
sint32 sf_EGSAnimHMDLinkModel(uint32 a1, uint32 a2);
sint32 sf_EGSMath_ValueModulus(sint32 value, sint32 period, uint32 output);
sint32 sf_EGSMath_ValueTan(sint32 a1, uint32 a2);
sint32 sf_EGSMath_VectorINTtoFIX(uint32 a1, uint32 a2);
sint32 sf_EGSMath_VectorModulus(uint32 a1, uint32 a2);
sint32 sub_800D9738(uint32 a1, uint32 a2);
sint32 sf_EGSMathINT_VectorScaleToLength(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSMath_VectorApplyReverseMatrix(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSMathFIX_VectorGetXZComponent(uint32 a1, uint32 a2);
sint32 sf_EGSMath_MatrixInvert(uint32 a1, uint32 a2);
BOOL sf_EGSMathINT_Solve2LinearEquationsIn2Unknowns(uint32 a1, uint32 a2);
sint32 sf_EGSMathINT_ValueGetScaleForMultiplication(sint32 value, uint32 output);
sint32 sub_800DA628(uint32 matrix, uint32 output);
BOOL sub_800DB244(uint32 a1, uint32 a2);
uint32 sf_EGSMathINT_SolveLinear3VectorEquationForParameters(uint32 input, uint32 output);
sint32 sub_800DB41C(uint32 a1);
sint32 sf_EGSFrameCreate(sint32 a1);
sint32 sf_EGSFrameCreateWithNode(uint32 a1, sint32 a2);
sint32 sf_EGSFrameCreateNode(sint32 a1, sint32 a2);
sint32 sf_EGSFrameAddNode(sint32 a1, sint32 a2);
sint32 sf_EGSFrameRemoveNode(sint32 a1);
sint32 sub_800DB9C0(uint32 a1);
sint32 sf_EGSFrameGetRotationMatrix(uint32 a1, uint32 a2, sint32 a3);
sint32 sf_EGSFrameGetMatrix(uint32 a1, uint32 a2, sint32 a3);
sint32 sf_EGSFrameSetRotationParentYXZ(sint32 a1, sint32 a2);
sint32 sf_EGSFrameSetRotationYXZ(sint32 a1, sint32 a2, sint32 a3);
sint32 sf_EGSFrameSetRotationMatrixParent(sint32 object, uint32 vector);
sint32 sf_EGSFrameSetRotationMatrix(sint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameSetMatrixParent(sint32 a1, sint32 a2);
sint32 sf_EGSFrameSetMatrix(uint32 a1, uint32 a2, sint32 a3);
sint32 sf_EGSFrameGetOrientation(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameGetPosition(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameSetPosition(uint32 a1, sint32 a2, sint32 a3);
sint32 sf_EGSFrameSetPositionParent(uint32 object, uint32 vector);
sint32 sf_EGSFrameGetLocalY(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameGetLocalZ(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameGetLocalAxes(uint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9);
sint32 sf_EGSFrameSetLocalAxes(sint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9);
sint32 sf_EGSFrameSetOrientation(sint32 a1, uint32 a2, uint32 a3, sint32 a4);
sint32 sf_EGSFrameTransformPoint(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sf_EGSFrameTransformVector(sint32 a1, uint32 a2, uint32 a3, sint32 a4);
uint32 sub_800DDB88(uint32 value);
sint32 sf_EGSTextureCreate(sint32 a1);
sint32 sf_EGSTextureLoad(sint32 a1);
sint32 sf_EGSTextureCreateSprite(sint32 a1, sint32 a2, sint16 a3, sint16 a4, sint32 a9, sint16 a10);
sint32 sf_EGSTextureGetSpriteXY(sint32 a1, uint32 a2);
sint32 sf_EGSTextureSetSpriteTransparency(uint32 a1, sint32 a2);
uint32 sf_EGSMemInit(uint32 address);
void sf_EGSMemRegisterVariableOverlayEnd(sint32 a1);
uint32 sub_800DE3FC(void);
uint32 sf_EGSMemMalloc(sint32 a1);
void sf_EGSMemFree(sint32 a1);
void sub_800DE4EC(sint32 a1);
sint32 sub_800DE4F8(void);
uint32 sub_800DE504(void);
sint32 sf_EGSListFind(uint32 a1, uint32 a2, sint32 a3);
sint32 sub_800DE5E0(uint32 a1, sint32 a2);
sint32 sub_800DE644(uint32 a1, sint32 i, sint32 a3);
uint32 sub_800DE6E0(uint32 head, uint32 node);
uint32 sf_EGSCollideGetUntransformedBox(uint32 object, uint32 output);
sint32 sub_800DE958(uint32 bounds, uint32 matrix, uint32 output);
sint32 sf_EGSCollideGetTransformedBox(sint32 object, sint32 unused, uint32 output);
sint32 sf_EGSFileSearchCD(sint32 a1, sint32 a2);
sint32 sf_FileCloseFog(void);
sint32 sub_800DEC7C(sint32 a1);
uint32 sub_800DED2C(void);
sint32 sub_800DEDB4(sint32 a1);
sint32 sf_EGSFileOpen(sint32 a1, uint32 a2);
sint32 sf_EGSFileGetBufferSize(sint32 a1, uint32 a2);
sint32 sf_EGSFileRead(sint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 sf_EGSFileRewind(uint32 a1);
sint32 sf_EGSFileClose(sint32 a1);
uint32 sub_800DF43C(uint32 context);
sint32 sub_800DF464(void);
sint32 sub_800DF600(sint32 a1, sint8 a2, sint32 a3);
sint32 sf_EGSFileStreamPause(sint8 mode);
sint32 sf_EGSHogOpen_Common(sint32 a1, sint32 a2, uint32 a3, sint32 a4, sint32 a5);
sint32 sf_EGSHogOpenDirectoryOnly(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSHogOpen(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSHogClose(uint32 a1);
sint32 sf_EGSHogGetBlockCount(uint32 a1);
sint32 sf_EGSHogGetBlock(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSHogGetBlockByName(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSHogGetBlockName(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSGeometryINT_GetDistancePointToPoint(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSGeometryINT_GetXZDistancePoint2Point(uint32 first, uint32 second, uint32 output);
uint32 sf_EGSGeometry_GetFuzzyXZDistancePoint2Point(uint32 first, uint32 second, uint32 output);
sint32 sf_EGSGeometry_GetFuzzyDistancePoint2Point(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSGeometry_VectorRotateYXZ(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSGeometry_VectorReverseRotateYXZ(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSGeometryINT_VectorGetAngleFromXZPlane(uint32 a1, uint32 a2);
sint32 sf_EGSGeometryFIX_VectorGetAngleFromXZPlane(uint32 a1, uint32 a2);
sint32 sub_800E0D14(uint32 a1, uint32 a2);
sint32 sf_EGSGeometry_RotationMatrixToAngleYXZ(uint32 a1, uint32 a2);
sint32 sf_EGSGeometry_AngleToVectorYX(sint32 a1, uint32 a2);
sint32 sf_EGSGeometry_UnitVectorToRotationMatrix(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSGeometry_VectorToRotationMatrix(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSGeometry_AngleInterpolate(sint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 a9, uint32 a10);
sint32 sf_EGSGeometryINT_PointProjectOnFacePlaneAlongY(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sf_EGSGeometryINT_PointProjectOnPlaneAlongY(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_800E2274(uint32 vector, uint32 matrix, uint32 output);
sint32 sf_EGSGeometry_ReverseTransformPoint(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSGeometry_GetBoundingBox(uint32 a1, sint32 a2, uint32 a3);
uint32 sf_EnterCriticalSection(void);
void sf_ExitCriticalSection(void);
uint32 sf_VSync(sint32 mode);
uint32 sf_ResetCallback(void);
uint32 sf_InterruptCallback(sint32 irq, uint32 callback);
uint32 sf_DMACallback(uint32 channel, uint32 callback);
uint32 sf_VSyncCallbacks(uint32 slot, uint32 callback);
uint32 sub_800E4250(uint32 callback_table, uint32 slot, uint32 callback);
uint32 sub_800E4958(uint32 slot, uint32 callback);
uint32 sub_800E4C54(uint32 value);
uint32 sf_GetVideoMode(void);
sint32 sub_800E4C84(sint32 mode);
void sf_SetDispMask(sint32 enabled);
sint32 sf_DrawSync(sint32 mode);
sint32 sf_ClearImage(uint32 rectangle, uint8 red, uint8 green, uint8 blue);
sint32 sf_LoadImage(uint32 rectangle, sint32 pixels);
uint32 sf_DrawOTag(uint32 ordering_table);
uint32 sf_PutDrawEnv(uint32 environment);
uint32 sub_800E5830(uint32 environment);
uint32 sf_GetDispEnv(uint32 destination);
uint32 sf_SetDrawArea(uint32 packet, uint32 rectangle);
sint32 sf_SetDrawMode(sint32 packet, sint32 dfe, sint32 dtd, uint16 page, sint32 window);
uint32 sub_800E63B0(sint16 x, sint16 y);
uint32 sub_800E6448(sint16 x, sint16 y);
uint32 sf_BreakDraw(void);
sint32 sf_GetTPage(sint8 depth, sint8 blend, sint16 x, sint16 y);
uint32 sf_AddPrim(uint32 ordering_tag, uint32 packet);
sint32 sf_SetDrawTPage(sint32 packet, sint32 dither, sint32 draw_display, sint16 page);
uint32 sf_SetDrawMove(uint32 packet, uint32 rectangle, uint32 x, uint32 y);
void sf_GsSortGLine(uint32 primitive, uint32 ordering_table, uint16 depth);
void sf_GsSortBoxFill(uint32 box, uint32 ordering_table, uint16 depth);
void sf_GsSortSprite(sint32 source, sint32 ordering_table, uint16 depth);
void sf_GsSortFastSprite(sint32 source, sint32 ordering_table, uint16 depth);
sint32 sf_GsInitGraph2(uint16 width, uint16 height, uint32 flags, uint8 dither, uint16 rgb24);
sint32 sub_800E8B2C(uint16 width, uint16 height);
uint32 sub_800E8D4C(uint8 red, uint8 green, uint8 blue, uint32 ordering_table);
void sub_800E8E94(void);
void sub_800E8FA4(void);
void sub_800E9024(void);
uint32 sf_GsInitCoordinate2(uint32 parent, uint32 output);
sint32 sf_GsMulCoord2(uint32 left, uint32 right);
void sf_GsDefDispBuff(sint16 x0, sint16 y0, sint16 x1, sint16 y1);
void sf_GsSetProjection(sint32 screen);
sint32 sf_GsSetFlatLight(sint32 light, uint32 descriptor);
sint32 sf_GsSetLightMode(sint32 mode);
void sf_GsSetFogParam(uint32 descriptor);
sint32 sf_GsDrawOt(sint32 a1);
uint32 sf_GsClearOt(uint16 offset, uint16 point, uint32 descriptor);
uint32 sf_GsSortOt(uint32 source_ot, uint32 destination_ot);
uint32 sf_GsGetTimInfo(uint32 data, uint32 descriptor);
void sub_800E9F74(sint32 a1);
sint32 sf_GsSetView2(uint32 a1);
sint32 sf_GsGetLw(uint32 coordinate, uint32 output);
sint32 sf_rsin(sint32 angle);
sint32 sub_800EA474(sint32 angle);
sint32 sf_MatrixNormal_0(uint32 a1, uint32 a2);
uint32 sub_800EA904(sint32 value);
uint32 sub_800EAC44(sint32 input);
uint32 sf_MulMatrix0(uint32 a1, uint32 a2, uint32 a3);
uint32 sf_ApplyMatrixLV(uint32 matrix, uint32 input, uint32 output);
uint32 sf_ApplyRotMatrix(uint32 input, uint32 output);
uint32 sf_CompMatrixLV(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_callbacks_page_5(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x800D2424u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800D2424((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800D2850u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayGetSectorBox((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D298Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayPointColor((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800D2BF0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSDisplayFindHMDBoneNormalFacing((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800D2DD4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSDisplayFindAnimBoneVertexNearAndFacing((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800D3050u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D3050((sint32)args[0]);
        return 1;
    case 0x800D3100u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D3100((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800D39D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800D39D8((uint32)args[0]); *result = 0;
        return 1;
    case 0x800D3CB4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D3CB4((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D3D50u:
        if (argc < 10u) sf_callback_arity_error(target, 10u, argc);
        sub_800D3D50((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7], SF_DRAFT_PTR(uint32, args[8]), SF_DRAFT_PTR(sint16, args[9])); *result = 0;
        return 1;
    case 0x800D3EF4u:
        if (argc < 11u) sf_callback_arity_error(target, 11u, argc);
        sub_800D3EF4((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7], (uint32)args[8], (uint32)args[9], SF_DRAFT_PTR(uint32, args[10])); *result = 0;
        return 1;
    case 0x800D40A4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800D40A4((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800D5100u:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sub_800D5100((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (sint32)args[5], (uint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800D5624u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800D5624((uint32)args[0], SF_DRAFT_PTR(sint16, args[1])); *result = 0;
        return 1;
    case 0x800D5680u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D5680((uint32)args[0]);
        return 1;
    case 0x800D57A4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D57A4((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D5824u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D5824((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D59CCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D59CC((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D5B50u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800D5B50((uint32)args[0], SF_DRAFT_PTR(uint32, args[1]), (uint32)args[2], (uint32)args[3]); *result = 0;
        return 1;
    case 0x800D69D8u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sf_EGSDisplaySortDamage((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3]); *result = 0;
        return 1;
    case 0x800D6B04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplaySectorOnScreen((sint32)args[0]);
        return 1;
    case 0x800D6C14u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D6C14((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800D6F50u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplaySortFog((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800D7110u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800D7110((uint32)args[0], SF_DRAFT_PTR(uint32, args[1]), (uint32)args[2], (uint32)args[3]); *result = 0;
        return 1;
    case 0x800D7614u:
        *result = (uint32)sub_800D7614();
        return 1;
    case 0x800D769Cu:
        *result = (uint32)sub_800D769C();
        return 1;
    case 0x800D7758u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D7758((uint32)args[0]);
        return 1;
    case 0x800D77A0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDeviceGraphicsInit((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D7854u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D7854((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D7930u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDeviceGraphicsClearScreen((uint32)args[0]);
        return 1;
    case 0x800D79E8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDeviceGraphicsSetColorMode((uint32)args[0]);
        return 1;
    case 0x800D7A14u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D7A14((uint32)args[0]);
        return 1;
    case 0x800D7A28u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D7A28((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800D7A4Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDeviceGraphicsGetResolution(SF_DRAFT_PTR(uint16, args[0]), SF_DRAFT_PTR(uint16, args[1]));
        return 1;
    case 0x800D7AACu:
        *result = (uint32)sub_800D7AAC();
        return 1;
    case 0x800D7AECu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D7AEC((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800D837Cu:
        *result = (uint32)sub_800D837C();
        return 1;
    case 0x800D84E8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D84E8(SF_DRAFT_PTR(uint32, args[0]), (uint32)args[1]);
        return 1;
    case 0x800D85A8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800D85A8((uint32)args[0]); *result = 0;
        return 1;
    case 0x800D85BCu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D85BC((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D87E0u:
        *result = (uint32)sub_800D87E0();
        return 1;
    case 0x800D88FCu:
        *result = (uint32)sf_EGSDeviceCounterInitSystemClock();
        return 1;
    case 0x800D8930u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDeviceCounterSetPeriodicCallback((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D89D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDeviceCounterUnsetPeriodicCallback((sint32)args[0]);
        return 1;
    case 0x800D8B38u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D8B38(SF_DRAFT_PTR(uint32, args[0]));
        return 1;
    case 0x800D8B4Cu:
        *result = (uint32)sf_EGSDeviceCdInit();
        return 1;
    case 0x800D8B9Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_FindMasterAnim((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800D8CDCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800D8CDC((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800D8DE8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSAnimCreateMasterAnim((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800D8E60u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSAnimGetBox((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D8EB0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSAnimGetFrame((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D8ED0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSAnimInitBox((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D8F60u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSAnimShowDetailDef((sint32)args[0]);
        return 1;
    case 0x800D9054u:
        *result = (uint32)sf_InitMasters();
        return 1;
    case 0x800D9110u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800D9110((uint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4], (sint32)args[5]);
        return 1;
    case 0x800D9284u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSAnimHMDLinkModel((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D92F0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSMath_ValueModulus((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D9464u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMath_ValueTan((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D94C8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMath_VectorINTtoFIX((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D9580u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMath_VectorModulus((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D9738u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D9738((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D97D4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSMathINT_VectorScaleToLength((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DA080u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSMath_VectorApplyReverseMatrix((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DA15Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMathFIX_VectorGetXZComponent((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DA474u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMath_MatrixInvert((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DA52Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMathINT_Solve2LinearEquationsIn2Unknowns((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DA5C0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMathINT_ValueGetScaleForMultiplication((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DA628u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800DA628((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DB244u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800DB244((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DB3C4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMathINT_SolveLinear3VectorEquationForParameters((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DB41Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800DB41C((uint32)args[0]);
        return 1;
    case 0x800DB558u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSFrameCreate((sint32)args[0]);
        return 1;
    case 0x800DB5ECu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameCreateWithNode((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DB648u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameCreateNode((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DB730u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameAddNode((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DB8D4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSFrameRemoveNode((sint32)args[0]);
        return 1;
    case 0x800DB9C0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800DB9C0((uint32)args[0]);
        return 1;
    case 0x800DB9E0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameGetRotationMatrix((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800DBBD4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameGetMatrix((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800DBF98u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameSetRotationParentYXZ((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DBFD4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameSetRotationYXZ((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800DC07Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameSetRotationMatrixParent((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DC0B8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameSetRotationMatrix((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DC3D0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameSetMatrixParent((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DC40Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameSetMatrix((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800DC730u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameGetOrientation((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DC780u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameGetPosition((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DC8ACu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameSetPosition((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800DC99Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameSetPositionParent((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DCB1Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameGetLocalY((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DCB6Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSFrameGetLocalZ((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DCBBCu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSFrameGetLocalAxes((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x800DCEDCu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSFrameSetLocalAxes((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x800DD0DCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSFrameSetOrientation((sint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800DD8C0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSFrameTransformPoint((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800DD950u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSFrameTransformVector((sint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800DDB88u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800DDB88((uint32)args[0]);
        return 1;
    case 0x800DDD24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSTextureCreate((sint32)args[0]);
        return 1;
    case 0x800DDF84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSTextureLoad((sint32)args[0]);
        return 1;
    case 0x800DE120u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sf_EGSTextureCreateSprite((sint32)args[0], (sint32)args[1], (sint16)args[2], (sint16)args[3], (sint32)args[4], (sint16)args[5]);
        return 1;
    case 0x800DE2DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSTextureGetSpriteXY((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DE31Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSTextureSetSpriteTransparency((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DE388u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSMemInit((uint32)args[0]);
        return 1;
    case 0x800DE3B4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSMemRegisterVariableOverlayEnd((sint32)args[0]); *result = 0;
        return 1;
    case 0x800DE3FCu:
        *result = (uint32)sub_800DE3FC();
        return 1;
    case 0x800DE414u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSMemMalloc((sint32)args[0]);
        return 1;
    case 0x800DE4A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSMemFree((sint32)args[0]); *result = 0;
        return 1;
    case 0x800DE4ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800DE4EC((sint32)args[0]); *result = 0;
        return 1;
    case 0x800DE4F8u:
        *result = (uint32)sub_800DE4F8();
        return 1;
    case 0x800DE504u:
        *result = (uint32)sub_800DE504();
        return 1;
    case 0x800DE5A0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSListFind((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800DE5E0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800DE5E0((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DE644u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800DE644((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800DE6E0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800DE6E0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DE824u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSCollideGetUntransformedBox((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DE958u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800DE958((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DEAE8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSCollideGetTransformedBox((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DEB50u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFileSearchCD((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DEC48u:
        *result = (uint32)sf_FileCloseFog();
        return 1;
    case 0x800DEC7Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800DEC7C((sint32)args[0]);
        return 1;
    case 0x800DED2Cu:
        *result = (uint32)sub_800DED2C();
        return 1;
    case 0x800DEDB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800DEDB4((sint32)args[0]);
        return 1;
    case 0x800DEEF4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFileOpen((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DF148u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFileGetBufferSize((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800DF198u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSFileRead((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800DF32Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSFileRewind((uint32)args[0]);
        return 1;
    case 0x800DF3B0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSFileClose((sint32)args[0]);
        return 1;
    case 0x800DF43Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800DF43C((uint32)args[0]);
        return 1;
    case 0x800DF464u:
        *result = (uint32)sub_800DF464();
        return 1;
    case 0x800DF600u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800DF600((sint32)args[0], (sint8)args[1], (sint32)args[2]);
        return 1;
    case 0x800DF6ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSFileStreamPause((sint8)args[0]);
        return 1;
    case 0x800DF83Cu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSHogOpen_Common((sint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3], (sint32)args[4]);
        return 1;
    case 0x800DF99Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSHogOpenDirectoryOnly((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DFB74u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSHogOpen((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DFC64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSHogClose((uint32)args[0]);
        return 1;
    case 0x800DFCD0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSHogGetBlockCount((uint32)args[0]);
        return 1;
    case 0x800DFCF4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSHogGetBlock((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DFD64u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSHogGetBlockByName((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800DFF9Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSHogGetBlockName((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E0220u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometryINT_GetDistancePointToPoint((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E027Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometryINT_GetXZDistancePoint2Point((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E02DCu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_GetFuzzyXZDistancePoint2Point((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E0364u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_GetFuzzyDistancePoint2Point((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E098Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_VectorRotateYXZ((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E0A8Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_VectorReverseRotateYXZ((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E0B8Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSGeometryINT_VectorGetAngleFromXZPlane((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E0C00u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSGeometryFIX_VectorGetAngleFromXZPlane((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E0D14u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800E0D14((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E0E88u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSGeometry_RotationMatrixToAngleYXZ((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E0FE8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSGeometry_AngleToVectorYX((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E1088u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_UnitVectorToRotationMatrix((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E1244u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_VectorToRotationMatrix((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E1480u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sf_EGSGeometry_AngleInterpolate((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x800E1E64u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSGeometryINT_PointProjectOnFacePlaneAlongY((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800E2004u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSGeometryINT_PointProjectOnPlaneAlongY((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800E2274u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800E2274((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E22F0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_ReverseTransformPoint((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E2814u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSGeometry_GetBoundingBox((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E3F34u:
        *result = (uint32)sf_EnterCriticalSection();
        return 1;
    case 0x800E3F44u:
        sf_ExitCriticalSection(); *result = 0;
        return 1;
    case 0x800E3F54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_VSync((sint32)args[0]);
        return 1;
    case 0x800E4184u:
        *result = (uint32)sf_ResetCallback();
        return 1;
    case 0x800E41B4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_InterruptCallback((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E41E4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_DMACallback((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E4248u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_VSyncCallbacks((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E4250u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800E4250((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800E4958u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800E4958((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E4C54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800E4C54((uint32)args[0]);
        return 1;
    case 0x800E4C68u:
        *result = (uint32)sf_GetVideoMode();
        return 1;
    case 0x800E4C84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800E4C84((sint32)args[0]);
        return 1;
    case 0x800E4F68u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_SetDispMask((sint32)args[0]); *result = 0;
        return 1;
    case 0x800E5000u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_DrawSync((sint32)args[0]);
        return 1;
    case 0x800E5184u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_ClearImage((uint32)args[0], (uint8)args[1], (uint8)args[2], (uint8)args[3]);
        return 1;
    case 0x800E52ACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_LoadImage((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800E55F4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_DrawOTag((uint32)args[0]);
        return 1;
    case 0x800E5664u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_PutDrawEnv((uint32)args[0]);
        return 1;
    case 0x800E5830u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800E5830((uint32)args[0]);
        return 1;
    case 0x800E5D28u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GetDispEnv((uint32)args[0]);
        return 1;
    case 0x800E5DC4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_SetDrawArea((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E5ED4u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_SetDrawMode((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint16)args[3], (sint32)args[4]);
        return 1;
    case 0x800E63B0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800E63B0((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800E6448u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800E6448((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800E7CA4u:
        *result = (uint32)sf_BreakDraw();
        return 1;
    case 0x800E7F14u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_GetTPage((sint8)args[0], (sint8)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x800E7F54u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_AddPrim((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E7F94u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_SetDrawTPage((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint16)args[3]);
        return 1;
    case 0x800E7FC4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_SetDrawMove((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800E8024u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_GsSortGLine((uint32)args[0], (uint32)args[1], (uint16)args[2]); *result = 0;
        return 1;
    case 0x800E81D4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_GsSortBoxFill((uint32)args[0], (uint32)args[1], (uint16)args[2]); *result = 0;
        return 1;
    case 0x800E82B4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_GsSortSprite((sint32)args[0], (sint32)args[1], (uint16)args[2]); *result = 0;
        return 1;
    case 0x800E87B4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_GsSortFastSprite((sint32)args[0], (sint32)args[1], (uint16)args[2]); *result = 0;
        return 1;
    case 0x800E8AC4u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_GsInitGraph2((uint16)args[0], (uint16)args[1], (uint32)args[2], (uint8)args[3], (uint16)args[4]);
        return 1;
    case 0x800E8B2Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800E8B2C((uint16)args[0], (uint16)args[1]);
        return 1;
    case 0x800E8D4Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800E8D4C((uint8)args[0], (uint8)args[1], (uint8)args[2], (uint32)args[3]);
        return 1;
    case 0x800E8E94u:
        sub_800E8E94(); *result = 0;
        return 1;
    case 0x800E8FA4u:
        sub_800E8FA4(); *result = 0;
        return 1;
    case 0x800E9024u:
        sub_800E9024(); *result = 0;
        return 1;
    case 0x800E90D4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_GsInitCoordinate2((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E92F0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_GsMulCoord2((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E9494u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sf_GsDefDispBuff((sint16)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3]); *result = 0;
        return 1;
    case 0x800E95B4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_GsSetProjection((sint32)args[0]); *result = 0;
        return 1;
    case 0x800E95D4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_GsSetFlatLight((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E9B44u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GsSetLightMode((sint32)args[0]);
        return 1;
    case 0x800E9BC4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_GsSetFogParam((uint32)args[0]); *result = 0;
        return 1;
    case 0x800E9C14u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GsDrawOt((sint32)args[0]);
        return 1;
    case 0x800E9C44u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_GsClearOt((uint16)args[0], (uint16)args[1], (uint32)args[2]);
        return 1;
    case 0x800E9CA4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_GsSortOt((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E9DB4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_GsGetTimInfo((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800E9F74u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800E9F74((sint32)args[0]); *result = 0;
        return 1;
    case 0x800E9F84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GsSetView2((uint32)args[0]);
        return 1;
    case 0x800EA0E4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_GsGetLw((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EA3A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_rsin((sint32)args[0]);
        return 1;
    case 0x800EA474u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800EA474((sint32)args[0]);
        return 1;
    case 0x800EA514u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_MatrixNormal_0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EA904u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800EA904((sint32)args[0]);
        return 1;
    case 0x800EAC44u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800EAC44((sint32)args[0]);
        return 1;
    case 0x800EACE4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_MulMatrix0((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800EADF4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_ApplyMatrixLV((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800EAF54u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_ApplyRotMatrix((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EB0D4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_CompMatrixLV((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    default: return 0;
    }
}
