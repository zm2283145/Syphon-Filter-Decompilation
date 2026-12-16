#include "symbol_addresses.h"
#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
sint32 sub_8006E0D8(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10);
sint32 sub_8006E150(sint32 a1, uint32 a2);
sint32 sf_CollisionDetectorInitParams(uint32 a1, uint32 a2, sint32 a3);
sint32 sf_CollisionDetectorCreate(uint32 a1, uint32 a2, sint32 a3);
sint32 sub_8006E4FC(sint32 a1, sint32 a2);
sint32 sf_CollisionDetectorAddToList(sint32 a1, sint32 a2, uint32 a3);
sint32 CollisionGobjUpdateModePush(sint32 a1);
sint32 CollisionGobjClassifyLanding(sint32 a1);
sint32 sub_8006FB70(sint32 a1, sint32 a2);
sint32 CollisionGobjApplyBounce(sint32 a1);
sint32 sub_8006FED0(sint32 a1);
uint32 sub_80070F74(uint32 entity);
sint32 CollisionGobjPhysicsStep(uint32 a1);
sint32 sub_8007159C(uint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9, uint32 a10);
sint32 CollisionGobjExchangeMomentum(sint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 CollisionGobjDetectorDrive(sint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 sub_80072F84(uint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 a9, uint32 a10);
sint32 sf_iCollisionPhysicsFaceGetFrictionForceValue(sint32 a1, uint32 a2);
sint32 sf_iCollisionPhysicsGetKineticFrictionForce(uint32 a1, sint32 a2, uint32 a3);
sint32 CobjContactNormalPush(sint32 a1, sint32 a2, sint32 a3, uint32 a4);
sint32 sub_800734E4(sint32 a1, sint32 a2, uint32 a3, sint32 a4, sint32 a9, uint32 a10);
sint32 sub_80073B28(sint32 a1, uint32 a2);
sint32 sub_80073B78(uint32 a1, uint32 a2);
sint32 sub_80073C44(sint32 object, uint32 head);
sint32 sub_80073CD8(sint32 object, sint8 category, sint32 context, sint8 option);
sint32 sub_80073D30(sint32 object, sint8 category, sint32 context, sint8 option);
sint32 sf_CobjAddCollisionBoxGobj(sint32 a1, sint32 a2, sint32 a3, sint8 a4, sint8 a9);
sint32 sf_CobjRemoveCollisionBoxGobj(sint32 a1);
sint32 sub_80073DF8(sint32 object);
sint32 sub_80073E20(sint32 object);
sint32 sub_80073E48(void);
sint32 sub_80074D08(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_CobjHandleHotBox(uint32 a1, uint32 a2, uint32 a3);
sint32 CobjLoop(uint32 a1);
sint32 sub_80075F98(sint32 a1);
sint32 sub_80076380(void);
sint32 sub_80076630(sint32 a1, uint32 a2, sint32 a3, sint8 a4);
sint32 sub_80076990(uint32 a1);
sint32 sub_800769CC(sint32 a1, uint32 a2, uint32 a3);
sint32 sub_80076C58(uint32 a1, sint8 a2, uint8 a3);
sint32 sub_800770F8(uint32 output, uint32 source, uint32 index1, uint32 index2, uint32 index3);
sint32 sub_80077278(sint32 A0, sint32 a2, uint32 a3, sint32 a4);
sint32 sub_80077A18(uint32 input, uint32 output);
sint32 sub_80077B48(unsigned __int16 a1, sint32 a2, sint32 A2);
uint32 sub_80077B84(sint32 a1, sint32 a2);
void sub_80077BFC(uint32 matrix);
void sf_LOSSetupGTEBoth(uint32 input, uint32 output);
sint32 sf_WindowLOSLoop(sint32 a1);
sint32 sub_80077FD8(sint32 a1, sint32 a2);
sint32 sub_80078254(uint32 a1, uint32 a2, sint32 a3);
uint32 sub_80078724(uint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 sf_LosTransformFaceToWorld(uint32 a1, uint32 a2);
BOOL sub_80078DF4(void);
sint32 sf_LOSVerifyHits(sint32 a1);
sint32 sf_AddFaceToFaceList(uint32 object, uint32 node);
uint32 sub_80079228(uint32 object, uint32 owner, sint32 slot, uint8 flag);
sint32 sub_80079A70(uint32 a1, uint32 a2);
void GobjCollideLoop(sint32 a1);
sint32 AnimateAimLimbsAtPoint(sint32 a1);
sint32 AnimateSelectAimMode(sint32 a1);
BOOL sub_8007E314(uint8 a1);
sint32 AnimateDeactivateAllSlots(void);
sint32 sub_8007E6CC(sint32 a1, uint32 a2);
sint32 sub_8007E848(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_8007EAA8(sint32 a1, uint8 a2);
sint32 sub_8007EB38(sint32 a1, uint32 a2, sint8 a3);
sint32 sub_8007EC08(sint32 a1, sint8 a2, sint8 a3);
sint32 sub_8007EC58(uint32 object, uint32 output);
uint32 sub_8007ED18(uint32 object, uint32 input, uint32 output);
uint32 AnimateGobjElectrocute(uint32 entity);
sint32 AnimateAimArmPose(uint32 a1);
sint32 sub_8007FEC8(sint32 a1);
sint32 sub_8007FFD0(uint32 a1, uint32 a2);
sint32 sub_8008005C(void);
sint32 sub_8008012C(sint32 a1, sint32 a2, uint32 a3);
void sf_StreamVramPage(sint32 a1, sint32 a2);
sint32 sub_80080494(sint32 a1);
uint32 sf_FixupTerrain(void);
sint32 sub_80080674(sint32 a1);
void sub_80080748(uint32 object);
sint32 sub_80080758(sint32 a1);
sint32 sf_FindSectorInNewMap(sint16 a1, uint32 a2, sint8 a3);
uint32 sub_80080930(uint8 a1);
sint32 sub_80081790(sint32 a1, sint8 a2);
sint32 sf_GSActivateGameObject(uint32 actor);
uint32 sf_GSDeactivateGameObject(uint32 actor);
sint32 sub_800818D8(void);
sint32 sf_ActivateSector(sint32 a1, unsigned __int8 a2);
sint32 sf_DeactivateSector(sint32 a1);
sint32 sf_GSAddAnim(uint32 element);
sint32 sub_80081E20(uint32 a1);
sint32 sub_80082234(uint32 resource, uint32 object);
uint32 sub_80082358(void);
uint32 sub_800823B0(sint32 a1, sint32 a2, sint32 a3, uint32 a4, sint32 a9, sint32 a10);
sint32 sf_StreamLock(void);
uint32 StreamSynchronous(void);
uint32 sub_8008294C(unsigned __int8 a1);
uint32 sub_80082DE0(void);
void StreamWaitVramSwap(void);
void sf_UnpauseTerrainStream(void);
uint32 sf_HotboxInit(sint32 a1);
sint32 sub_800830AC(uint32 a1);
uint32 TextExpirePersistentStrings(void);
uint32 sub_80083584(uint32 a1);
sint32 TextAlignStringLines(sint32 a1);
sint32 TextMoveStringChain(sint32 a1, sint16 a2, sint16 a3);
uint32 TextClipSegmentX(uint32 first, uint32 second, uint32 slope, uint32 flags);
uint32 TextClipSegmentY(uint32 first, uint32 second, uint32 slope, uint32 flags);
uint32 TextClipSegmentToWindow(uint32 first, uint32 second);
sint32 TextPlaceObjectLabel(sint32 a1, sint32 a2);
sint32 TextDeleteWindowLines(sint32 first);
sint32 sub_80084698(sint32 a1);
sint32 sf_TextSpriteInitialize(uint32 a1, sint32 a2);
sint32 sf_TextAddWindow(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_80084B58(uint32 record);
uint32 sub_80084C30(unsigned __int8 a1);
uint32 sf_TextSetWindowJustification(uint8 window, sint32 mode);
uint32 sf_TextSetWindowMini(uint8 index, uint8 enabled);
uint32 sf_TextSetWindowColor(uint8 a1, sint8 a2, sint8 a3, sint8 a4);
sint32 sub_80085024(uint32 a1);
sint32 sub_8008507C(sint32 a1, uint32 a2, sint32 a3, sint32 a4, uint32 a9, uint32 a10);
sint32 sub_80085794(sint32 a1, uint32 a2, uint32 a3);
sint32 sub_8008582C(unsigned __int8 a1, uint32 a2, sint32 a3, sint32 a4);
sint32 sub_80085D04(uint32 text, sint32 duration);
sint32 sub_80085E04(uint32 a1, sint32 a2, sint16 a3, sint16 a4);
sint32 sub_80085EB0(uint16 a1, uint32 a2, sint32 a3, sint32 a4);
uint32 sub_80086018(uint32 a1);
void TextExpireStringChain(uint32 head);
sint32 sub_80086104(uint32 a1);
uint32 sub_800861AC(uint16 item, uint8 enabled);
uint32 sub_80086208(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_80086254(uint32 a1, sint32 a2);
sint32 sub_800862DC(uint16 a1, sint32 a2);
uint32 sub_8008634C(uint32 a1, sint32 a2);
uint32 TextExtendStringExpiry(uint16 item, uint32 delay);
uint32 TextFitWindowBackdrop(uint32 a1);
uint32 sub_80086830(void);
uint32 TextAnimateWindowStrings(sint32 a1);
uint32 sub_80086E44(unsigned __int16 a1, sint8 a2, sint8 a3, sint8 a4);
uint32 sub_80086EA0(uint32 a1, uint32 a2);
void TextFadeStringList(sint32 a1);
sint32 TextRevealString(uint32 a1);
sint32 TextRecolorString(sint32 a1);
void sub_80087660(sint32 a1);
sint32 TextGetGlyphIndex(unsigned __int8 a1, sint32 a2, sint8 a3);
sint32 TextGetButtonIconGlyph(uint32 a1, sint32 a2);
void sub_80087B10(void);
void CollisionInitFakeFacePool(void);
void sub_80087E64(void);
sint32 sub_80087FE4(sint32 a1, sint8 a2);
sint32 FriendlyGobjQueryHotBoxes(sint32 a1);
sint32 FriendlyGobjRunCollideLoopOnScratchpad(sint32 a1);
sint32 FriendlyPointInPolygonXZ(uint32 a1, uint32 a2, uint32 a3);
sint32 FriendlyGobjProbeFloor(sint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9);
void FriendlyGobjSnapToFloor(sint32 a1);
sint32 sub_80088ACC(sint32 a1, uint8 a2);
uint32 FriendlyAddEdgeInHeightRange(uint32 unused, uint32 owner, uint32 bounds, uint8 force);
sint32 FriendlyApproxDistance3D(uint32 first, uint32 second);
void FriendlyLinkConnectedEdges(sint32 a1);
uint32 FriendlyClassifyEdgeFace(uint32 unused, uint32 buckets, uint32 bounds);
sint32 sub_80089624(sint32 origin, sint32 value, sint32 divisor, sint32 slope, sint32 boundary);
sint32 FriendlyGobjSelectGroupEdge(sint32 a1, uint32 a2, uint32 a3);
sint32 FriendlyGobjAddEdgeWalls(sint32 a1, sint32 a2, uint32 a3);
sint32 FriendlyGobjFilterAndSelectGroup0(sint32 a1, uint32 a2);
void sub_8008A3B4(void);
uint32 FriendlyGobjSelectEdgeGroup2(sint32 owner, uint32 state);
sint32 FriendlyGobjSelectEdgeGroup3(sint32 a1, uint32 a2);
uint32 FriendlyGobjSelectEdgeGroup4(sint32 owner, uint32 state);
sint32 FriendlyGobjCollectEdges(uint32 a1);
void FriendlyGobjPrepareEdgeGroup(sint32 a1, sint32 a2);
sint32 FriendlyGobjGetFoundEdge(sint32 a1, sint32 a2, sint8 a3);
sint32 sf_FriendlyGobjNegateFaceListYs(sint32 a1);
sint32 sf_FriendlyGobjUnNegateFaceListYs(sint32 a1);
sint32 sub_8008B3F0(sint32 a1);
sint32 FriendlyGobjCollectEdgesOnScratchpad(uint32 a1);
void FriendlyGobjQueryAndSnapToFloor(sint32 a1);
sint32 sf_FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint32 a1);
sint32 sf_FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
uint32 UseMsgGetItemText(sint16 item);
uint32 StringGetAmmoKind(sint16 item, uint8 flag, uint8 flag2);
sint32 sf_StringTakeAmmoMsg(uint32 output, sint16 count, sint16 item, uint8 flag, uint8 flag2);
sint32 sf_StringTakeObjectMsg(sint32 a1, sint32 a2, sint32 a3);
sint32 sf_StringObjectiveObjectsRemaining2(uint32 output, uint32 format, uint32 unit, uint32 detail, uint32 completed, uint32 total);
sint32 sub_8008BB2C(void);
uint32 sub_8008BBCC(void);
sint32 sub_8008BD14(void);
sint32 sub_8008BE80(sint32 a1);
sint32 sub_8008BE90(sint32 a1);
uint32 PickupDeleteUseMsgSlot(sint32 index);
sint32 PickupDeletePendingSlot(sint32 a1);
uint32 PickupSetUseMsgText(sint32 identity, sint16 message, sint32 slot);
uint32 sub_8008C358(sint16 identity, sint16 event);
uint32 sub_8008C464(sint16 identity);
uint32 PickupSuspendUseMessages(void);
void PickupResumeUseMessages(void);
uint32 sf_PickupGetData(uint32 record);
uint32 sub_8008C928(uint32 entity, uint8 flags);
sint32 PickupObjectSet(uint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9);
sint32 PickupShowStatusMsg(uint32 a1, sint32 a2);
sint32 sub_8008CF34(void);
sint32 sub_8008CF8C(sint8 a1);
sint32 sub_8008D624(sint32 a1);
sint32 sub_8008DE18(sint32 a1);
void sub_8008DE28(sint32 a1);
uint32 sf_IsWideDoor(uint32 entity);
void DOORObjDispatch(uint32 event_address);
void sub_8008FD64(uint32 event_address);
sint32 sub_80090614(sint32 a1);
void sub_80090624(uint32 event_address);
void sub_80090D88(sint32 a1);
sint32 sub_80091220(sint32 a1);
void sub_800912A4(uint32 event_address);
sint32 ObjectBombDamagedCallback(sint16 entity);
sint32 sub_80091AF0(sint16 a1, sint32 status);
sint32 sub_80091CF8(sint32 a1);
sint32 sf_callbacks_page_3(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x8006E0D8u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8006E0D8((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5]);
        return 1;
    case 0x8006E150u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006E150((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8006E28Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_CollisionDetectorInitParams((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8006E438u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_CollisionDetectorCreate((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8006E4FCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006E4FC((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006E54Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_CollisionDetectorAddToList((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8006F8A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)CollisionGobjUpdateModePush((sint32)args[0]);
        return 1;
    case 0x8006F8C0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)CollisionGobjClassifyLanding((sint32)args[0]);
        return 1;
    case 0x8006FB70u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006FB70((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006FC48u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)CollisionGobjApplyBounce((sint32)args[0]);
        return 1;
    case 0x8006FED0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006FED0((sint32)args[0]);
        return 1;
    case 0x80070F74u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80070F74((uint32)args[0]);
        return 1;
    case 0x80071384u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)CollisionGobjPhysicsStep((uint32)args[0]);
        return 1;
    case 0x8007159Cu:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8007159C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80072274u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)CollisionGobjExchangeMomentum((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8007265Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)CollisionGobjDetectorDrive((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80072F84u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_80072F84((uint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80073190u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_iCollisionPhysicsFaceGetFrictionForceValue((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800731E4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_iCollisionPhysicsGetKineticFrictionForce((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800732D8u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)CobjContactNormalPush((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800734E4u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800734E4((sint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3], (sint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80073B28u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80073B28((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80073B78u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80073B78((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80073C44u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80073C44((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80073CD8u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80073CD8((sint32)args[0], (sint8)args[1], (sint32)args[2], (sint8)args[3]);
        return 1;
    case 0x80073D30u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80073D30((sint32)args[0], (sint8)args[1], (sint32)args[2], (sint8)args[3]);
        return 1;
    case 0x80073D88u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_CobjAddCollisionBoxGobj((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint8)args[3], (sint8)args[4]);
        return 1;
    case 0x80073DD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_CobjRemoveCollisionBoxGobj((sint32)args[0]);
        return 1;
    case 0x80073DF8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80073DF8((sint32)args[0]);
        return 1;
    case 0x80073E20u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80073E20((sint32)args[0]);
        return 1;
    case 0x80073E48u:
        *result = (uint32)sub_80073E48();
        return 1;
    case 0x80074D08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80074D08((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80074D54u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_CobjHandleHotBox((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80075B08u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)CobjLoop((uint32)args[0]);
        return 1;
    case 0x80075F98u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80075F98((sint32)args[0]);
        return 1;
    case 0x80076380u:
        *result = (uint32)sub_80076380();
        return 1;
    case 0x80076630u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80076630((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint8)args[3]);
        return 1;
    case 0x80076990u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80076990((uint32)args[0]);
        return 1;
    case 0x800769CCu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800769CC((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80076C58u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80076C58((uint32)args[0], (sint8)args[1], (uint8)args[2]);
        return 1;
    case 0x800770F8u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800770F8((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80077278u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80077278((sint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80077A18u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80077A18((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80077B48u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80077B48((unsigned __int16)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80077B84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80077B84((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80077BFCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80077BFC((uint32)args[0]); *result = 0;
        return 1;
    case 0x80077DB0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_LOSSetupGTEBoth((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x80077FA0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_WindowLOSLoop((sint32)args[0]);
        return 1;
    case 0x80077FD8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80077FD8((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80078254u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80078254((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80078724u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80078724((uint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80078BD0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_LosTransformFaceToWorld((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80078DF4u:
        *result = (uint32)sub_80078DF4();
        return 1;
    case 0x8007903Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_LOSVerifyHits((sint32)args[0]);
        return 1;
    case 0x800791E8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_AddFaceToFaceList((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80079228u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80079228((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint8)args[3]);
        return 1;
    case 0x80079A70u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80079A70((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80079AFCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        GobjCollideLoop((sint32)args[0]); *result = 0;
        return 1;
    case 0x8007A49Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)AnimateAimLimbsAtPoint((sint32)args[0]);
        return 1;
    case 0x8007DFD4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)AnimateSelectAimMode((sint32)args[0]);
        return 1;
    case 0x8007E314u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007E314((uint8)args[0]);
        return 1;
    case 0x8007E6A8u:
        *result = (uint32)AnimateDeactivateAllSlots();
        return 1;
    case 0x8007E6CCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007E6CC((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8007E848u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8007E848((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8007EAA8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007EAA8((sint32)args[0], (uint8)args[1]);
        return 1;
    case 0x8007EB38u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8007EB38((sint32)args[0], (uint32)args[1], (sint8)args[2]);
        return 1;
    case 0x8007EC08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8007EC08((sint32)args[0], (sint8)args[1], (sint8)args[2]);
        return 1;
    case 0x8007EC58u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007EC58((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8007ED18u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8007ED18((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8007EFD0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)AnimateGobjElectrocute((uint32)args[0]);
        return 1;
    case 0x8007F650u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)AnimateAimArmPose((uint32)args[0]);
        return 1;
    case 0x8007FEC8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007FEC8((sint32)args[0]);
        return 1;
    case 0x8007FFD0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007FFD0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8008005Cu:
        *result = (uint32)sub_8008005C();
        return 1;
    case 0x8008012Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008012C((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008040Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_StreamVramPage((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x80080494u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080494((sint32)args[0]);
        return 1;
    case 0x80080580u:
        *result = (uint32)sf_FixupTerrain();
        return 1;
    case 0x80080674u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080674((sint32)args[0]);
        return 1;
    case 0x80080748u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80080748((uint32)args[0]); *result = 0;
        return 1;
    case 0x80080758u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080758((sint32)args[0]);
        return 1;
    case 0x800808C4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_FindSectorInNewMap((sint16)args[0], (uint32)args[1], (sint8)args[2]);
        return 1;
    case 0x80080930u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080930((uint8)args[0]);
        return 1;
    case 0x80081790u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80081790((sint32)args[0], (sint8)args[1]);
        return 1;
    case 0x8008187Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GSActivateGameObject((uint32)args[0]);
        return 1;
    case 0x800818A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GSDeactivateGameObject((uint32)args[0]);
        return 1;
    case 0x800818D8u:
        *result = (uint32)sub_800818D8();
        return 1;
    case 0x80081A30u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_ActivateSector((sint32)args[0], (unsigned __int8)args[1]);
        return 1;
    case 0x80081CB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_DeactivateSector((sint32)args[0]);
        return 1;
    case 0x80081DBCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GSAddAnim((uint32)args[0]);
        return 1;
    case 0x80081E20u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80081E20((uint32)args[0]);
        return 1;
    case 0x80082234u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80082234((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80082358u:
        *result = (uint32)sub_80082358();
        return 1;
    case 0x800823B0u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800823B0((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (sint32)args[4], (sint32)args[5]);
        return 1;
    case 0x800826C0u:
        *result = (uint32)sf_StreamLock();
        return 1;
    case 0x80082724u:
        *result = (uint32)StreamSynchronous();
        return 1;
    case 0x800828A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_FlushStreamReqList((uint32)args[0]); *result = 0;
        return 1;
    case 0x8008294Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008294C((unsigned __int8)args[0]);
        return 1;
    case 0x80082DE0u:
        *result = (uint32)sub_80082DE0();
        return 1;
    case 0x80082E40u:
        StreamWaitVramSwap(); *result = 0;
        return 1;
    case 0x80082EC0u:
        sf_UnpauseTerrainStream(); *result = 0;
        return 1;
    case 0x80082ED4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_FlushStreamRequests((sint32)args[0]);
        *result = 0;
        return 1;
    case 0x80082FD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_HotboxInit((sint32)args[0]);
        return 1;
    case 0x800830ACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800830AC((uint32)args[0]);
        return 1;
    case 0x800834D8u:
        *result = (uint32)TextExpirePersistentStrings();
        return 1;
    case 0x80083584u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80083584((uint32)args[0]);
        return 1;
    case 0x800835C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TextAlignStringLines((sint32)args[0]);
        return 1;
    case 0x80083750u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)TextMoveStringChain((sint32)args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x80083800u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)TextClipSegmentX((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8008398Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)TextClipSegmentY((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80083B1Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)TextClipSegmentToWindow((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80083DF8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)TextPlaceObjectLabel((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80084620u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TextDeleteWindowLines((sint32)args[0]);
        return 1;
    case 0x80084698u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80084698((sint32)args[0]);
        return 1;
    case 0x800848D4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_TextSpriteInitialize((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80084998u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_TextAddWindow((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80084B58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80084B58((uint32)args[0]);
        return 1;
    case 0x80084C30u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80084C30((unsigned __int8)args[0]);
        return 1;
    case 0x80084CC0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_TextSetWindowJustification((uint8)args[0], (sint32)args[1]);
        return 1;
    case 0x80084D70u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_TextSetWindowMini((uint8)args[0], (uint8)args[1]);
        return 1;
    case 0x80084DD0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_TextSetWindowColor((uint8)args[0], (sint8)args[1], (sint8)args[2], (sint8)args[3]);
        return 1;
    case 0x80085024u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80085024((uint32)args[0]);
        return 1;
    case 0x8008507Cu:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8008507C((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80085794u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80085794((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008582Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8008582C((unsigned __int8)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80085D04u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80085D04((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80085E04u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80085E04((uint32)args[0], (sint32)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x80085EB0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80085EB0((uint16)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80086018u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80086018((uint32)args[0]);
        return 1;
    case 0x80086050u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        TextExpireStringChain((uint32)args[0]); *result = 0;
        return 1;
    case 0x80086104u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80086104((uint32)args[0]);
        return 1;
    case 0x800861ACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800861AC((uint16)args[0], (uint8)args[1]);
        return 1;
    case 0x80086208u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80086208((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80086254u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80086254((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800862DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800862DC((uint16)args[0], (sint32)args[1]);
        return 1;
    case 0x8008634Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008634C((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80086540u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)TextExtendStringExpiry((uint16)args[0], (uint32)args[1]);
        return 1;
    case 0x800865BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_TextComputeChecksum((uint32)args[0]);
        return 1;
    case 0x800865ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TextFitWindowBackdrop((uint32)args[0]);
        return 1;
    case 0x80086830u:
        *result = (uint32)sub_80086830();
        return 1;
    case 0x800869ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TextAnimateWindowStrings((sint32)args[0]);
        return 1;
    case 0x80086E44u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80086E44((unsigned __int16)args[0], (sint8)args[1], (sint8)args[2], (sint8)args[3]);
        return 1;
    case 0x80086EA0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80086EA0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80087194u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        TextFadeStringList((sint32)args[0]); *result = 0;
        return 1;
    case 0x80087208u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TextRevealString((uint32)args[0]);
        return 1;
    case 0x80087528u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TextRecolorString((sint32)args[0]);
        return 1;
    case 0x80087660u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80087660((sint32)args[0]); *result = 0;
        return 1;
    case 0x800876F0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)TextGetGlyphIndex((unsigned __int8)args[0], (sint32)args[1], (sint8)args[2]);
        return 1;
    case 0x8008798Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)TextGetButtonIconGlyph((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80087B10u:
        sub_80087B10(); *result = 0;
        return 1;
    case 0x80087DA0u:
        CollisionInitFakeFacePool(); *result = 0;
        return 1;
    case 0x80087E64u:
        sub_80087E64(); *result = 0;
        return 1;
    case 0x80087FE4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80087FE4((sint32)args[0], (sint8)args[1]);
        return 1;
    case 0x80088154u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)FriendlyGobjQueryHotBoxes((sint32)args[0]);
        return 1;
    case 0x80088244u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)FriendlyGobjRunCollideLoopOnScratchpad((sint32)args[0]);
        return 1;
    case 0x80088290u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)FriendlyPointInPolygonXZ((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008836Cu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)FriendlyGobjProbeFloor((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80088770u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        FriendlyGobjSnapToFloor((sint32)args[0]); *result = 0;
        return 1;
    case 0x80088ACCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80088ACC((sint32)args[0], (uint8)args[1]);
        return 1;
    case 0x80088E58u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)FriendlyAddEdgeInHeightRange((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint8)args[3]);
        return 1;
    case 0x80088EFCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)FriendlyApproxDistance3D((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80088FB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        FriendlyLinkConnectedEdges((sint32)args[0]); *result = 0;
        return 1;
    case 0x80089440u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)FriendlyClassifyEdgeFace((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80089624u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80089624((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        return 1;
    case 0x80089684u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)FriendlyGobjSelectGroupEdge((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008A0ACu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)FriendlyGobjAddEdgeWalls((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008A31Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)FriendlyGobjFilterAndSelectGroup0((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8008A3B4u:
        sub_8008A3B4(); *result = 0;
        return 1;
    case 0x8008A3BCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)FriendlyGobjSelectEdgeGroup2((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8008A3DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)FriendlyGobjSelectEdgeGroup3((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8008A3FCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)FriendlyGobjSelectEdgeGroup4((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8008A41Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)FriendlyGobjCollectEdges((uint32)args[0]);
        return 1;
    case 0x8008AD30u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        FriendlyGobjPrepareEdgeGroup((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8008B164u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)FriendlyGobjGetFoundEdge((sint32)args[0], (sint32)args[1], (sint8)args[2]);
        return 1;
    case 0x8008B378u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_FriendlyGobjNegateFaceListYs((sint32)args[0]);
        return 1;
    case 0x8008B3B4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_FriendlyGobjUnNegateFaceListYs((sint32)args[0]);
        return 1;
    case 0x8008B3F0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008B3F0((sint32)args[0]);
        return 1;
    case 0x8008B410u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)FriendlyGobjCollectEdgesOnScratchpad((uint32)args[0]);
        return 1;
    case 0x8008B44Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        FriendlyGobjQueryAndSnapToFloor((sint32)args[0]); *result = 0;
        return 1;
    case 0x8008B4E0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_FriendlyPreparePlayerAndCameraFaceListsBeforeUse((uint32)args[0]);
        return 1;
    case 0x8008B564u:
        *result = (uint32)sf_FriendlyRevertPlayerAndCameraFaceListsAfterUse();
        return 1;
    case 0x8008B5BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)UseMsgGetItemText((sint16)args[0]);
        return 1;
    case 0x8008B668u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)StringGetAmmoKind((sint16)args[0], (uint8)args[1], (uint8)args[2]);
        return 1;
    case 0x8008B718u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_StringTakeAmmoMsg((uint32)args[0], (sint16)args[1], (sint16)args[2], (uint8)args[3], (uint8)args[4]);
        return 1;
    case 0x8008B82Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_StringTakeObjectMsg((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8008BAB8u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sf_StringObjectiveObjectsRemaining2((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x8008BB2Cu:
        *result = (uint32)sub_8008BB2C();
        return 1;
    case 0x8008BBCCu:
        *result = (uint32)sub_8008BBCC();
        return 1;
    case 0x8008BD14u:
        *result = (uint32)sub_8008BD14();
        return 1;
    case 0x8008BE80u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008BE80((sint32)args[0]);
        return 1;
    case 0x8008BE90u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008BE90((sint32)args[0]);
        return 1;
    case 0x8008BF10u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)PickupDeleteUseMsgSlot((sint32)args[0]);
        return 1;
    case 0x8008BFECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)PickupDeletePendingSlot((sint32)args[0]);
        return 1;
    case 0x8008C10Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)PickupSetUseMsgText((sint32)args[0], (sint16)args[1], (sint32)args[2]);
        return 1;
    case 0x8008C358u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008C358((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8008C464u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008C464((sint16)args[0]);
        return 1;
    case 0x8008C5E0u:
        *result = (uint32)PickupSuspendUseMessages();
        return 1;
    case 0x8008C6A4u:
        PickupResumeUseMessages(); *result = 0;
        return 1;
    case 0x8008C844u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_PickupGetData((uint32)args[0]);
        return 1;
    case 0x8008C900u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_PickupSetDataIDs((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008C928u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008C928((uint32)args[0], (uint8)args[1]);
        return 1;
    case 0x8008CC68u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)PickupObjectSet((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x8008CD00u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)PickupShowStatusMsg((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8008CF34u:
        *result = (uint32)sub_8008CF34();
        return 1;
    case 0x8008CF8Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008CF8C((sint8)args[0]);
        return 1;
    case 0x8008D624u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008D624((sint32)args[0]);
        return 1;
    case 0x8008DE18u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008DE18((sint32)args[0]);
        return 1;
    case 0x8008DE28u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8008DE28((sint32)args[0]); *result = 0;
        return 1;
    case 0x8008E22Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_IsWideDoor((uint32)args[0]);
        return 1;
    case 0x8008EDECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        DOORObjDispatch((uint32)args[0]); *result = 0;
        return 1;
    case 0x8008FD64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8008FD64((uint32)args[0]); *result = 0;
        return 1;
    case 0x80090614u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80090614((sint32)args[0]);
        return 1;
    case 0x80090624u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80090624((uint32)args[0]); *result = 0;
        return 1;
    case 0x80090D88u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80090D88((sint32)args[0]); *result = 0;
        return 1;
    case 0x80091220u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80091220((sint32)args[0]);
        return 1;
    case 0x800912A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800912A4((uint32)args[0]); *result = 0;
        return 1;
    case 0x80091AECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)ObjectBombDamagedCallback((sint16)args[0]);
        return 1;
    case 0x80091AF0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80091AF0((sint16)args[0], (sint32)args[1]);
        return 1;
    case 0x80091CF8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80091CF8((sint32)args[0]);
        return 1;
    default: return 0;
    }
}
