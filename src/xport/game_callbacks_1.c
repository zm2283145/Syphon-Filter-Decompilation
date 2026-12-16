#include "symbol_addresses.h"
#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
sint32 sf_ObjectRemoveAndIgnoreBulletHoles(uint32 object);
sint32 sf_ObjectInvisibleMatchToRefID(sint16 a1, sint16 a2);
sint32 sub_8002A634(sint16 a1, sint16 a2);
sint32 sf_ObjectMatchToRefIDByCatID(sint16 a1, sint16 a2);
void sf_EFFECTSObjDispatch(uint32 event_address);
void EFFECTS2ObjDispatch(uint32 event_address);
void ObjectSmallFireSndStart(sint32 entity);
sint32 ObjectSmallFireSndStop(sint32 entity);
void ObjectFireDispatch(uint32 event_address);
uint32 sf_GENObjDispatch(uint32 event_address);
void sub_8002B38C(uint32 event_address);
sint32 sub_8002BA08(sint32 a1, sint32 a2);
sint32 sf_ObjectSetSectorLighting(sint32 a1);
sint32 sf_iObjectFindNearbyLight(sint32 a1, sint32 a2);
sint32 ObjectLightSetAlive(sint32 a1, sint32 a2, sint8 a3);
sint32 sf_UseBeaconUpdate(sint32 a1);
void sub_8002C3E8(sint32 a1);
uint32 sf_ObjectDoQuip(sint32 entity);
sint32 sub_8002D2C8(sint32 a1);
sint32 sub_8002D2D8(sint32 a1);
sint32 sub_8002D2E8(sint32 a1);
uint32 sf_ObjectUpdateAmbientObjectSetting(uint32 entity_index, sint32 expected_type);
sint32 sub_8002D56C(sint32 a1);
sint32 sub_8002D57C(sint32 a1);
void sub_8002D58C(sint32 a1);
uint32 ObjectShowDamageFire(uint32 entity);
void ObjectFireOn(uint32 entity);
sint32 ObjectFireOff(uint32 object);
uint32 ObjectSetStateAndRef(uint32 entity, uint32 value);
uint32 ObjectUpdateDamageState(uint32 entity, sint16 type);
void ObjectExplodeTwoPart(uint32 entity, sint16 type, sint32 source);
sint32 ObjectUprightFrameMatrix(uint32 entity);
void sub_8002EB38(uint32 event_address);
sint32 ObjectAimModeReset(void);
sint32 ObjectAimModeGetHighest(void);
uint32 ObjectAimModeEnter(sint32 mode);
sint32 ObjectAimModeExit(void);
sint32 sub_8002FA48(sint8 mode);
sint32 sub_8002FB1C(void);
uint32 sf_SniperGetCam(void);
uint32 sf_SniperGetTarget(uint32 output);
uint32 sub_8002FD18(sint32 phase);
uint32 sub_8002FF6C(sint32 actor);
sint32 sf_SniperUpdate(void);
uint32 sub_80030684(void);
sint32 sub_80030CB8(void);
sint32 sub_80030CC0(void);
uint32 SniperCameraSetup(uint32 object);
sint32 TargetUpdateLinkRange(sint32 a1);
sint32 TargetUpdateAnimationFrame(sint32 a1);
uint32 sub_80030FA4(sint32 a1);
uint32 TargetUpdateAimSway(sint32 a1);
sint32 TargetCalcAimScore(sint32 a1);
uint32 TargetResetRecord(sint32 a1);
uint32 sub_8003194C(sint32 a1);
sint32 sub_80031D00(sint32 a1);
sint32 TargetCameraWatchTarget(void);
sint32 TargetCheckCandidateVisible(sint32 a1, sint32 a2, uint8 mode);
sint32 TargetPickForGobj(sint32 a1);
uint32 TargetResetLevelState(void);
sint32 TargetInitGobj(sint32 a1, sint32 a2, sint32 a3, uint8 a4);
uint32 TargetPickOrKeepCurrent(sint32 object);
sint32 sub_800329E8(void);
sint32 sub_80032A1C(uint32 a1, sint32 a2);
sint32 sub_80032BA8(sint16 a1, sint32 a2);
sint32 sub_80032C24(uint32 a1);
sint32 sub_80033090(sint32 a1, sint32 a2);
uint32 sub_8003320C(sint32 a1, sint32 a2);
sint32 TargetResolveShot(sint32 a1, uint8 a2);
sint32 TargetPickSurfacePoint(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_80034450(sint32 a1, uint32 a2, uint32 a3, sint32 a4, sint32 a9, uint32 a10);
sint32 JoystickClearExtraBindings(sint32 a1);
sint32 JoystickLoadConfig0Defaults(void);
uint32 JoystickCopyConfig0To1(void);
sint32 JoystickCopyConfig0To3(void);
sint32 JoystickLoadConfig2Defaults(void);
uint32 JoystickLoadConfig6Defaults(void);
BOOL JoystickCopyConfig0To7(void);
uint32 sub_80034A58(void);
sint32 sf_GameSysJoystick(void);
sint32 sub_80034C30(sint32 entity_index);
void sf_JoystickActivate(void);
void sf_JoystickDirInputDeactivate(uint32 value, sint8 flag);
sint32 sf_JoystickIsDirInputDeactivated(void);
void sf_JoystickDeactivateMenu(sint8 value);
BOOL sub_8003559C(sint32 a1);
BOOL sf_JoystickGobjIsInFullRetreat(sint32 a1);
BOOL JoystickGobjIsInFastWalkBack(sint32 a1);
sint32 JoystickGobjShouldCollideWithEdges(sint32 a1);
sint32 JoystickUpdateButtonPair(sint32 a1, sint32 a2);
sint32 JoystickStickToDirection(uint32 a1, sint8 a2, uint32 a3);
sint32 JoystickUpdateDirSlots(sint32 a1);
uint32 JoystickReloadDirDefaults(uint32 a1);
sint32 JoystickUpdateInputState(uint32 a1);
void sub_80035F44(sint32 a1);
sint32 JoystickTransformCameraVector(uint32 a1, uint32 a2, uint32 a3);
sint32 JoystickUpdateMovement(uint32 a1);
sint32 JoystickUpdateLook(sint32 a1);
sint32 JoystickUpdateAimState(uint32 a1);
void JoystickUpdateFacing(uint32 a1);
void JoystickUpdateController(sint32 a1, sint32 a2);
uint32 JoystickGobjTurn(uint32 a1);
sint32 JoystickUpdateWeaponSelect(sint32 a1);
void sub_80039708(sint8 a1);
sint32 sf_SpriteSuperSetXY(uint32 a1, sint32 a2, sint32 a3, sint16 a4);
uint32 sub_80039CF4(sint32 a1);
sint32 sf_SetupMultiTextures(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_LOSGetGobjLOSTestPoint(sint32 a1, uint32 a2);
sint32 sub_8003A3C8(sint32 a1);
sint32 sf__LOSPointAlongDirection(sint32 a1);
sint32 sf__LOSPointAlongAngleDirectionYXZ(sint32 request);
sint32 sub_8003B020(sint32 a1);
uint32 sub_8003B030(void);
sint32 sf_InterfaceAnimate(void);
sint32 sf_InterfaceSetRadarWorldRadius(sint32 a1);
sint32 sub_8003B320(void);
uint32 InterfaceCycleRadarArrows(void);
sint32 InterfaceUpdateRadarBlipColor(sint32 a1, sint32 a2);
void InterfacePlaceRadarBlip(sint32 index, uint32 position);
uint32 sf_iInterfaceRadarRemove(void);
sint32 sf_iInterfaceRadarAdd(void);
sint32 sub_8003CA74(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_8003CCD8(sint32 a1);
sint32 sf_InterfaceViralRadarInit(void);
uint32 sf_InterfaceDeleteBomb(void);
sint32 InterfacePlaceRadarBomb(uint32 a1);
sint32 sub_8003D000(sint32 a1);
BOOL InterfaceRadarUpdate(void);
sint32 InterfaceAnimateRadarLine(sint32 a1, uint32 a2);
sint32 InterfaceMetersUpdate(void);
BOOL InterfacePlaceRadarHeading(uint32 a1);
sint32 InterfaceCreateTargetCursor(sint8 a1);
uint32 sub_8003E87C(void);
sint32 InterfaceAdjustTargetCursorCount(sint32 a1);
sint32 InterfaceLayoutLargeTargetCursor(uint32 a1, sint32 a2);
uint32 InterfaceLayoutSmallTargetCursor(const sint32 *position, sint32 changed, sint32 kind);
sint32 InterfaceGetTargetCursorAnchor(uint32 a1);
sint32 InterfaceClampTargetCursorPoint(uint32 a1);
sint32 InterfaceUpdateTargetCursor(void);
uint32 sf_InterfaceUpdate(void);
uint32 sub_8003FB14(uint32 incoming_v0);
sint32 sf_InterfaceHealthMeterTexture(sint32 a1);
sint32 sub_8003FDD0(void);
sint32 sf_InterfaceCountdownDisplay(void);
uint32 sf_InterfaceCountdownUpdate(void);
uint32 sub_8004008C(uint32 incoming_v0);
sint32 sub_80040128(void);
void sf_InterfaceStartCountdownAfterGameCam(sint16 a1, sint16 a2, sint32 a3);
uint32 sf_InterfaceStartCountdown(sint16 start, sint16 limit, uint32 callback);
sint32 InterfaceRefreshWeaponIcon(void);
sint32 sub_800405F4(unsigned __int8 a1, sint32 a2);
sint32 InterfaceStepAnimLevel(uint32 a1, uint32 a2);
uint32 sf_iDestroyDirectionSprites(void);
uint32 sub_80040F04(uint32 phase);
sint32 InterfaceInitLinePolys(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 InterfaceModeRadarAnimate(uint32 a1);
uint32 InterfaceModeScopeAnimate(uint32 a1);
sint32 InterfaceModeNightvisionAnimate(uint32 a1);
sint32 InterfaceModeMenuAnimate(uint8 a1);
sint32 InterfaceModeInfraredAnimate(unsigned __int8 a1);
sint32 sub_80044780(uint8 a1);
sint32 sub_800447E4(unsigned __int8 a1);
sint32 sub_80044848(sint32 a1);
uint32 InterfaceUpdateScopeFlicker(void);
sint32 sub_80044968(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_80045138(void);
sint32 sf_WeaponAdd(sint32 a1, sint32 a2);
sint32 WeaponIsFull(uint32 index);
sint32 sub_80045554(sint32 a1, sint32 a2);
sint32 sub_800456AC(sint32 a1);
sint32 sf_WeaponGetTip(sint32 a1, uint32 a2);
sint32 sub_80045A84(sint32 a1);
sint32 sub_80045B10(sint32 a1, uint32 a2);
sint32 sub_80045C04(sint32 a1);
sint32 sub_80045E24(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_80045F84(sint32 a1, uint32 a2);
sint32 sub_800463D0(sint32 a1);
sint32 sf_WeaponPlayReloadSndCASAnimCB(uint32 a1, sint32 a2, sint32 a3);
uint32 sf_WeaponDoFiredCallback(sint16 a1, sint16 a2);
uint32 sub_80046584(sint32 a1);
sint32 sub_800469B8(sint32 a1, uint32 a2, uint32 a3);
sint32 sub_80046A3C(sint32 a1);
uint32 sub_80046A54(uint32 value);
uint32 sub_80046A64(uint32 value);
void WeaponTaser(sint32 a1, sint8 a2);
sint32 sub_80047D34(sint32 a1, sint32 a2);
sint32 sf_MovementGobjGetPosition(sint32 a1, uint32 a2);
sint32 sf_MovementBasicInfoReset(uint32 a1, uint32 a2);
sint32 sf_MovementBasicInfoUpdate(uint32 a1, uint32 a2);
sint32 sf_MovementBasicInfoUpdateCurrent(uint32 a1);
void sub_80048628(sint32 a1, uint32 a2);
sint32 sub_80048884(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint8 a9);
void sub_800489EC(void);
uint32 sub_800489F8(sint32 a1);
sint32 sub_80048A70(sint32 object);
sint32 MovementUpdateBodyHeights(sint32 a1);
sint32 sub_80048D58(sint32 a1);
sint32 sf_MovementGobjUpdatePosition(sint32 a1, sint8 a2, sint8 a3);
sint32 sf_MovementGobjUpdateVelocity(sint32 a1, sint8 a2, uint8 a3);
sint32 sf_MovementGobjUpdateMovement(sint32 a1, uint32 a2, uint32 a3);
void sub_80049774(void);
sint32 sub_80049854(void);
sint32 sub_800498B4(void);
sint32 sub_80049ACC(void);
void sub_80049B24(void);
void sub_80049D20(void);
sint32 sf_callbacks_page_1(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x8002A404u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_ObjectRemoveAndIgnoreBulletHoles((uint32)args[0]);
        return 1;
    case 0x8002A528u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_ObjectInvisibleMatchToRefID((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8002A634u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002A634((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8002A784u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_ObjectMatchToRefIDByCatID((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8002AB34u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EFFECTSObjDispatch((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002AD54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        EFFECTS2ObjDispatch((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002AF78u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        ObjectSmallFireSndStart((sint32)args[0]); *result = 0;
        return 1;
    case 0x8002AFB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)ObjectSmallFireSndStop((sint32)args[0]);
        return 1;
    case 0x8002AFF0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        ObjectFireDispatch((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002B2C0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GENObjDispatch((uint32)args[0]);
        return 1;
    case 0x8002B38Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002B38C((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002BA08u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002BA08((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8002BDC0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_ObjectSetSectorLighting((sint32)args[0]);
        return 1;
    case 0x8002BF74u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_iObjectFindNearbyLight((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8002C2E8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)ObjectLightSetAlive((sint32)args[0], (sint32)args[1], (sint8)args[2]);
        return 1;
    case 0x8002C378u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_UseBeaconUpdate((sint32)args[0]);
        return 1;
    case 0x8002C3E8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002C3E8((sint32)args[0]); *result = 0;
        return 1;
    case 0x8002D224u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_ObjectDoQuip((sint32)args[0]);
        return 1;
    case 0x8002D2C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002D2C8((sint32)args[0]);
        return 1;
    case 0x8002D2D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002D2D8((sint32)args[0]);
        return 1;
    case 0x8002D2E8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002D2E8((sint32)args[0]);
        return 1;
    case 0x8002D2F8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_ObjectUpdateAmbientObjectSetting((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8002D56Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002D56C((sint32)args[0]);
        return 1;
    case 0x8002D57Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002D57C((sint32)args[0]);
        return 1;
    case 0x8002D58Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002D58C((sint32)args[0]); *result = 0;
        return 1;
    case 0x8002E13Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)ObjectShowDamageFire((uint32)args[0]);
        return 1;
    case 0x8002E230u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        ObjectFireOn((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002E344u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)ObjectFireOff((uint32)args[0]);
        return 1;
    case 0x8002E390u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)ObjectSetStateAndRef((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8002E55Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)ObjectUpdateDamageState((uint32)args[0], (sint16)args[1]);
        return 1;
    case 0x8002E6F4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        ObjectExplodeTwoPart((uint32)args[0], (sint16)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x8002EAF8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)ObjectUprightFrameMatrix((uint32)args[0]);
        return 1;
    case 0x8002EB38u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002EB38((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002F568u:
        *result = (uint32)ObjectAimModeReset();
        return 1;
    case 0x8002F598u:
        *result = (uint32)ObjectAimModeGetHighest();
        return 1;
    case 0x8002F5D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)ObjectAimModeEnter((sint32)args[0]);
        return 1;
    case 0x8002F804u:
        *result = (uint32)ObjectAimModeExit();
        return 1;
    case 0x8002FA48u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002FA48((sint8)args[0]);
        return 1;
    case 0x8002FB1Cu:
        *result = (uint32)sub_8002FB1C();
        return 1;
    case 0x8002FC18u:
        *result = (uint32)sf_SniperGetCam();
        return 1;
    case 0x8002FC5Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SniperGetTarget((uint32)args[0]);
        return 1;
    case 0x8002FD18u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002FD18((sint32)args[0]);
        return 1;
    case 0x8002FF6Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002FF6C((sint32)args[0]);
        return 1;
    case 0x80030574u:
        *result = (uint32)sf_SniperUpdate();
        return 1;
    case 0x80030684u:
        *result = (uint32)sub_80030684();
        return 1;
    case 0x80030CB8u:
        *result = (uint32)sub_80030CB8();
        return 1;
    case 0x80030CC0u:
        *result = (uint32)sub_80030CC0();
        return 1;
    case 0x80030CC8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)SniperCameraSetup((uint32)args[0]);
        return 1;
    case 0x80030DA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TargetUpdateLinkRange((sint32)args[0]);
        return 1;
    case 0x80030EECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TargetUpdateAnimationFrame((sint32)args[0]);
        return 1;
    case 0x80030FA4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80030FA4((sint32)args[0]);
        return 1;
    case 0x8003129Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TargetUpdateAimSway((sint32)args[0]);
        return 1;
    case 0x80031488u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TargetCalcAimScore((sint32)args[0]);
        return 1;
    case 0x80031918u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TargetResetRecord((sint32)args[0]);
        return 1;
    case 0x8003194Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003194C((sint32)args[0]);
        return 1;
    case 0x80031D00u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80031D00((sint32)args[0]);
        return 1;
    case 0x80031E7Cu:
        *result = (uint32)TargetCameraWatchTarget();
        return 1;
    case 0x80031F2Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)TargetCheckCandidateVisible((sint32)args[0], (sint32)args[1], (uint8)args[2]);
        return 1;
    case 0x80032340u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TargetPickForGobj((sint32)args[0]);
        return 1;
    case 0x80032730u:
        *result = (uint32)TargetResetLevelState();
        return 1;
    case 0x80032784u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)TargetInitGobj((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint8)args[3]);
        return 1;
    case 0x800329A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)TargetPickOrKeepCurrent((sint32)args[0]);
        return 1;
    case 0x800329E8u:
        *result = (uint32)sub_800329E8();
        return 1;
    case 0x80032A1Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80032A1C((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80032BA8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80032BA8((sint16)args[0], (sint32)args[1]);
        return 1;
    case 0x80032C24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80032C24((uint32)args[0]);
        return 1;
    case 0x80033090u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80033090((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8003320Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8003320C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8003352Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)TargetResolveShot((sint32)args[0], (uint8)args[1]);
        return 1;
    case 0x800340ACu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)TargetPickSurfacePoint((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80034450u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_80034450((sint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3], (sint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80034734u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickClearExtraBindings((sint32)args[0]);
        return 1;
    case 0x8003477Cu:
        *result = (uint32)JoystickLoadConfig0Defaults();
        return 1;
    case 0x80034810u:
        *result = (uint32)JoystickCopyConfig0To1();
        return 1;
    case 0x80034870u:
        *result = (uint32)JoystickCopyConfig0To3();
        return 1;
    case 0x800348D0u:
        *result = (uint32)JoystickLoadConfig2Defaults();
        return 1;
    case 0x80034964u:
        *result = (uint32)JoystickLoadConfig6Defaults();
        return 1;
    case 0x800349F8u:
        *result = (uint32)JoystickCopyConfig0To7();
        return 1;
    case 0x80034A58u:
        *result = (uint32)sub_80034A58();
        return 1;
    case 0x80034C28u:
        *result = (uint32)sf_GameSysJoystick();
        return 1;
    case 0x80034C30u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80034C30((sint32)args[0]);
        return 1;
    case 0x8003545Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_GameSysJoystickSetMode((sint32)args[0]);
        return 1;
    case 0x800354D8u:
        *result = (uint32)sf_GameSysJoystickGetMode();
        return 1;
    case 0x800354FCu:
        sf_JoystickActivate(); *result = 0;
        return 1;
    case 0x8003550Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_JoystickDirInputDeactivate((uint32)args[0], (sint8)args[1]); *result = 0;
        return 1;
    case 0x80035524u:
        *result = (uint32)sf_JoystickIsDirInputDeactivated();
        return 1;
    case 0x8003558Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_JoystickDeactivateMenu((sint8)args[0]); *result = 0;
        return 1;
    case 0x8003559Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003559C((sint32)args[0]);
        return 1;
    case 0x80035638u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_JoystickGobjIsInFullRetreat((sint32)args[0]);
        return 1;
    case 0x8003566Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickGobjIsInFastWalkBack((sint32)args[0]);
        return 1;
    case 0x800356CCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickGobjShouldCollideWithEdges((sint32)args[0]);
        return 1;
    case 0x800357CCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)JoystickUpdateButtonPair((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800358DCu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)JoystickStickToDirection((uint32)args[0], (sint8)args[1], (uint32)args[2]);
        return 1;
    case 0x80035B24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickUpdateDirSlots((sint32)args[0]);
        return 1;
    case 0x80035C04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickReloadDirDefaults((uint32)args[0]);
        return 1;
    case 0x80035D58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickUpdateInputState((uint32)args[0]);
        return 1;
    case 0x80035F44u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80035F44((sint32)args[0]); *result = 0;
        return 1;
    case 0x80035F4Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)JoystickTransformCameraVector((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800362C4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickUpdateMovement((uint32)args[0]);
        return 1;
    case 0x80036A1Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickUpdateLook((sint32)args[0]);
        return 1;
    case 0x80038098u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickUpdateAimState((uint32)args[0]);
        return 1;
    case 0x800382B0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        JoystickUpdateFacing((uint32)args[0]); *result = 0;
        return 1;
    case 0x80038AB4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        JoystickUpdateController((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x80038E1Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickGobjTurn((uint32)args[0]);
        return 1;
    case 0x80039410u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)JoystickUpdateWeaponSelect((sint32)args[0]);
        return 1;
    case 0x80039708u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80039708((sint8)args[0]); *result = 0;
        return 1;
    case 0x80039718u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_SpriteInitTextureRam((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80039778u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_SpriteCreateMulti((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        *result = 0u;
        return 1;
    case 0x800398A8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_SpriteSetMultiXY((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        *result = 0u;
        return 1;
    case 0x80039920u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_SpriteShowMulti((sint32)args[0], (sint32)args[1]);
        *result = 0u;
        return 1;
    case 0x800399ACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_SpriteHideMulti((sint32)args[0], (sint32)args[1]);
        *result = 0u;
        return 1;
    case 0x80039B44u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_SpriteSuperSetXY((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint16)args[3]);
        return 1;
    case 0x80039CF4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80039CF4((sint32)args[0]);
        return 1;
    case 0x80039E38u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_SetupMultiTextures((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80039F60u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SpriteGet((sint32)args[0]);
        return 1;
    case 0x80039F84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_BulletTextureGet((uint32)args[0]);
        return 1;
    case 0x80039FDCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SpriteCreateFootFx((sint32)args[0]);
        return 1;
    case 0x8003A050u:
        sf_SpriteInitTemporary();
        *result = 0u;
        return 1;
    case 0x8003A090u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SpriteGetTemporary((sint32)args[0]);
        return 1;
    case 0x8003A1A8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SpriteDisposeTemporary((uint32)args[0]);
        return 1;
    case 0x8003A2A8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_LOSGetGobjLOSTestPoint((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8003A3C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003A3C8((sint32)args[0]);
        return 1;
    case 0x8003A7FCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf__LOSPointAlongDirection((sint32)args[0]);
        return 1;
    case 0x8003A8BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf__LOSPointAlongAngleDirectionYXZ((sint32)args[0]);
        return 1;
    case 0x8003B020u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003B020((sint32)args[0]);
        return 1;
    case 0x8003B030u:
        *result = (uint32)sub_8003B030();
        return 1;
    case 0x8003B1FCu:
        *result = (uint32)sf_InterfaceAnimate();
        return 1;
    case 0x8003B2A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_InterfaceSetRadarWorldRadius((sint32)args[0]);
        return 1;
    case 0x8003B320u:
        *result = (uint32)sub_8003B320();
        return 1;
    case 0x8003BD80u:
        *result = (uint32)InterfaceCycleRadarArrows();
        return 1;
    case 0x8003BE84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)InterfaceUpdateRadarBlipColor((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8003C0B0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        InterfacePlaceRadarBlip((sint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x8003C718u:
        *result = (uint32)sf_iInterfaceRadarRemove();
        return 1;
    case 0x8003C8F0u:
        *result = (uint32)sf_iInterfaceRadarAdd();
        return 1;
    case 0x8003CA74u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8003CA74((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8003CCD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003CCD8((sint32)args[0]);
        return 1;
    case 0x8003CD50u:
        *result = (uint32)sf_InterfaceViralRadarInit();
        return 1;
    case 0x8003CE88u:
        *result = (uint32)sf_InterfaceDeleteBomb();
        return 1;
    case 0x8003CED0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfacePlaceRadarBomb((uint32)args[0]);
        return 1;
    case 0x8003D000u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003D000((sint32)args[0]);
        return 1;
    case 0x8003D100u:
        *result = (uint32)InterfaceRadarUpdate();
        return 1;
    case 0x8003D99Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)InterfaceAnimateRadarLine((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8003DB64u:
        *result = (uint32)InterfaceMetersUpdate();
        return 1;
    case 0x8003E2D4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfacePlaceRadarHeading((uint32)args[0]);
        return 1;
    case 0x8003E6E0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceCreateTargetCursor((sint8)args[0]);
        return 1;
    case 0x8003E87Cu:
        *result = (uint32)sub_8003E87C();
        return 1;
    case 0x8003E908u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceAdjustTargetCursorCount((sint32)args[0]);
        return 1;
    case 0x8003E984u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)InterfaceLayoutLargeTargetCursor((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8003EE3Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)InterfaceLayoutSmallTargetCursor(SF_DRAFT_PTR(const sint32, args[0]), (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8003F2F0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceGetTargetCursorAnchor((uint32)args[0]);
        return 1;
    case 0x8003F4B0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceClampTargetCursorPoint((uint32)args[0]);
        return 1;
    case 0x8003F634u:
        *result = (uint32)InterfaceUpdateTargetCursor();
        return 1;
    case 0x8003FB0Cu:
        *result = (uint32)sf_InterfaceUpdate();
        return 1;
    case 0x8003FB14u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003FB14((uint32)args[0]);
        return 1;
    case 0x8003FD24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_InterfaceHealthMeterTexture((sint32)args[0]);
        return 1;
    case 0x8003FDD0u:
        *result = (uint32)sub_8003FDD0();
        return 1;
    case 0x8003FE58u:
        *result = (uint32)sf_InterfaceCountdownDisplay();
        return 1;
    case 0x80040088u:
        *result = (uint32)sf_InterfaceCountdownUpdate();
        return 1;
    case 0x8004008Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004008C((uint32)args[0]);
        return 1;
    case 0x80040128u:
        *result = (uint32)sub_80040128();
        return 1;
    case 0x80040154u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_InterfaceStartCountdownAfterGameCam((sint16)args[0], (sint16)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x800401A0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_InterfaceStartCountdown((sint16)args[0], (sint16)args[1], (uint32)args[2]);
        return 1;
    case 0x80040294u:
        *result = (uint32)InterfaceRefreshWeaponIcon();
        return 1;
    case 0x800405F4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800405F4((unsigned __int8)args[0], (sint32)args[1]);
        return 1;
    case 0x80040B50u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)InterfaceStepAnimLevel((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80040BA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        return 1;
    case 0x80040E7Cu:
        *result = (uint32)sf_iDestroyDirectionSprites();
        return 1;
    case 0x80040F04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80040F04((uint32)args[0]);
        return 1;
    case 0x80040FDCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)InterfaceInitLinePolys((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800410D0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceModeRadarAnimate((uint32)args[0]);
        return 1;
    case 0x80041830u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceModeScopeAnimate((uint32)args[0]);
        return 1;
    case 0x800426A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceModeNightvisionAnimate((uint32)args[0]);
        return 1;
    case 0x8004308Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceModeMenuAnimate((uint8)args[0]);
        return 1;
    case 0x80044008u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)InterfaceModeInfraredAnimate((unsigned __int8)args[0]);
        return 1;
    case 0x80044780u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80044780((uint8)args[0]);
        return 1;
    case 0x800447E4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800447E4((unsigned __int8)args[0]);
        return 1;
    case 0x80044848u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80044848((sint32)args[0]);
        return 1;
    case 0x80044870u:
        *result = (uint32)InterfaceUpdateScopeFlicker();
        return 1;
    case 0x80044968u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80044968((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80045138u:
        *result = (uint32)sub_80045138();
        return 1;
    case 0x8004532Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_WeaponAdd((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800454C4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)WeaponIsFull((uint32)args[0]);
        return 1;
    case 0x80045554u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80045554((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800456ACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800456AC((sint32)args[0]);
        return 1;
    case 0x800456D0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_WeaponGetTip((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80045A84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80045A84((sint32)args[0]);
        return 1;
    case 0x80045B10u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80045B10((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80045C04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80045C04((sint32)args[0]);
        return 1;
    case 0x80045E24u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80045E24((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80045F84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80045F84((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800463D0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800463D0((sint32)args[0]);
        return 1;
    case 0x80046468u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_WeaponPlayReloadSndCASAnimCB((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80046550u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_WeaponDoFiredCallback((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x80046584u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046584((sint32)args[0]);
        return 1;
    case 0x800469B8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800469B8((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80046A3Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046A3C((sint32)args[0]);
        return 1;
    case 0x80046A54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046A54((uint32)args[0]);
        return 1;
    case 0x80046A64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046A64((uint32)args[0]);
        return 1;
    case 0x80046A74u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        WeaponTaser((sint32)args[0], (sint8)args[1]); *result = 0;
        return 1;
    case 0x80047D34u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80047D34((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80048210u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_MovementGobjGetPosition((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800482B8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_MovementBasicInfoReset((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80048354u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_MovementBasicInfoUpdate((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80048420u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_MovementBasicInfoUpdateCurrent((uint32)args[0]);
        return 1;
    case 0x80048628u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_80048628((sint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x80048884u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80048884((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint8)args[4]);
        return 1;
    case 0x800489ECu:
        sub_800489EC(); *result = 0;
        return 1;
    case 0x800489F8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800489F8((sint32)args[0]);
        return 1;
    case 0x80048A70u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80048A70((sint32)args[0]);
        return 1;
    case 0x80048B0Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)MovementUpdateBodyHeights((sint32)args[0]);
        return 1;
    case 0x80048D58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80048D58((sint32)args[0]);
        return 1;
    case 0x80048F3Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_MovementGobjUpdatePosition((sint32)args[0], (sint8)args[1], (sint8)args[2]);
        return 1;
    case 0x800493F0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_MovementGobjUpdateVelocity((sint32)args[0], (sint8)args[1], (uint8)args[2]);
        return 1;
    case 0x80049690u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_MovementGobjUpdateMovement((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80049774u:
        sub_80049774(); *result = 0;
        return 1;
    case 0x80049854u:
        *result = (uint32)sub_80049854();
        return 1;
    case 0x800498B4u:
        *result = (uint32)sub_800498B4();
        return 1;
    case 0x80049ACCu:
        *result = (uint32)sub_80049ACC();
        return 1;
    case 0x80049B24u:
        sub_80049B24(); *result = 0;
        return 1;
    case 0x80049D20u:
        sub_80049D20(); *result = 0;
        return 1;
    default: return 0;
    }
}
