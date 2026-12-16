#include "game_draft.h"

/* Return 1 for handled, 0 for unknown, or negative required arity. */
sint32 sf_recovered_callbacks(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target)
    {
    case 0x80028b20u:
        if (argc < 3u || args == NULL) return -3;
        sf_CASGetCurrentAnim((sint32)args[0], args[1], args[2]);
        if (result) *result = 0u;
        return 1;
#ifndef SF_PROTOTYPE_19981111
    case 0x80083584u:
        if (argc < 1u || args == NULL) return -1;
        if (result) *result = sf_SfTextLookupStringHandle((uint16)args[0]);
        else (void)sf_SfTextLookupStringHandle((uint16)args[0]);
        return 1;
    case 0x800861acu:
#else
    case 0x80085118u:
#endif
        if (argc < 2u || args == NULL) return -2;
        if (result) *result = sf_TextStringMakeNoise((uint16)args[0], (uint8)args[1]);
        else (void)sf_TextStringMakeNoise((uint16)args[0], (uint8)args[1]);
        return 1;
#ifdef SF_PROTOTYPE_19981111
    case 0x800850d4u:
#else
    case 0x8008616cu:
#endif
        if (argc < 2u || args == NULL) return -2;
        if (result) *result = sf_TextSetStringSpeed((uint16)args[0], (uint16)args[1]);
        else (void)sf_TextSetStringSpeed((uint16)args[0], (uint16)args[1]);
        return 1;
#ifdef SF_PROTOTYPE_19981111
    case 0x80085268u:
#else
    case 0x800862dcu:
#endif
        if (argc < 2u || args == NULL) return -2;
        if (result) *result = sf_TextStringLength((uint16)args[0], (sint32)args[1]);
        else (void)sf_TextStringLength((uint16)args[0], (sint32)args[1]);
        return 1;
    case 0x80024604u:
        if (argc < 3u || args == NULL) return -3;
        if (result) *result = (uint32)sf_PlayerRightFootCASAnimCB((int16_t)args[0], (sint32)args[1], (sint32)args[2]);
        else (void)sf_PlayerRightFootCASAnimCB((int16_t)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8002462cu:
        if (argc < 3u || args == NULL) return -3;
        if (result) *result = (uint32)sf_PlayerLeftFootCASAnimCB((int16_t)args[0], (sint32)args[1], (sint32)args[2]);
        else (void)sf_PlayerLeftFootCASAnimCB((int16_t)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80024c40u:
        if (argc < 4u || args == NULL) return -4;
        if (result) *result = sf_PlayerJumpCASAnimCB((int16_t)args[0], args[1], args[2], args[3]);
        else (void)sf_PlayerJumpCASAnimCB((int16_t)args[0], args[1], args[2], args[3]);
        return 1;
    case 0x8006a2b8u:
        if (argc < 2u || args == NULL) return -2;
        if (result) *result = sf_DamageDestroyImmediately((sint32)args[0], (sint32)args[1]);
        else (void)sf_DamageDestroyImmediately((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80081dbcu:
        if (argc < 1u || args == NULL) return -1;
        if (result) *result = (uint32)sf_GSAddAnim(args[0]);
        else (void)sf_GSAddAnim(args[0]);
        return 1;
    case 0x8002faf8u:
        if (result) *result = sf_SniperToggleMode();
        else (void)sf_SniperToggleMode();
        return 1;
    case 0x8002dd98u:
        if (argc < 1u || args == NULL) return -1;
        if (result) *result = sf_iElectronicStopShockSnd(args[0]);
        else (void)sf_iElectronicStopShockSnd(args[0]);
        return 1;
    case 0x8003c8c4u:
        if (result) *result = sf_InterfaceRadarTurnOff();
        else (void)sf_InterfaceRadarTurnOff();
        return 1;
    case 0x8003ca38u:
        if (result) *result = sf_InterfaceRadarTurnOn();
        else (void)sf_InterfaceRadarTurnOn();
        return 1;
    case 0x800cacc8u:
        if (argc < 1u || args == NULL) return -1;
        if (result) *result = (uint32)sf_EGSCameraGetFrame(args[0]);
        else (void)sf_EGSCameraGetFrame(args[0]);
        return 1;
    case 0x800cd7e8u:
        if (argc < 3u || args == NULL) return -3;
        sf_EGSDisplaySetAmbientLight(args[0], args[1], args[2]);
        if (result) *result = 0;
        return 1;
    case 0x800cf98cu:
        if (argc < 1u || args == NULL) return -1;
        if (result) *result = (uint32)sf_EGSDisplayGetHMDSector((sint32)args[0]);
        else (void)sf_EGSDisplayGetHMDSector((sint32)args[0]);
        return 1;
    case 0x800dcbbcu:
        if (argc < 5u || args == NULL) return -5;
        if (result) *result = (uint32)sf_EGSFrameGetLocalAxes(args[0], args[1], args[2], args[3], args[4]);
        else (void)sf_EGSFrameGetLocalAxes(args[0], args[1], args[2], args[3], args[4]);
        return 1;
    case 0x800dd8c0u:
        if (argc < 4u || args == NULL) return -4;
        if (result) *result = (uint32)sf_EGSFrameTransformPoint((sint32)args[0], args[1], args[2], args[3]);
        else (void)sf_EGSFrameTransformPoint((sint32)args[0], args[1], args[2], args[3]);
        return 1;
    case 0x800dd950u:
        if (argc < 4u || args == NULL) return -4;
        if (result) *result = (uint32)sf_EGSFrameTransformVector((sint32)args[0], args[1], args[2], (sint32)args[3]);
        else (void)sf_EGSFrameTransformVector((sint32)args[0], args[1], args[2], (sint32)args[3]);
        return 1;
    case 0x8005B438u:
        if (argc < 4u || args == NULL) return -4;
        *result = (uint32)sf_NPCPathDeltaToAction(args[0], args[1], args[2], args[3]);
        return 1;
    case 0x800C7A58u:
        if (argc < 1u || args == NULL) return -1;
        if (result) *result = sf_EGSDisplayAddMovie(args[0]);
        else (void)sf_EGSDisplayAddMovie(args[0]);
        return 1;
    case 0x80039F60u:
        if (argc < 1u || args == NULL) return -1;
        *result = sf_SpriteGet(args[0]);
        return 1;
    case 0x8003A090u:
        if (argc < 1u || args == NULL) return -1;
        *result = sf_SpriteGetTemporary((sint32)args[0]);
        return 1;

    case 0x80039778u:
        if (argc<3u || args==NULL) return -3;
        sf_SpriteCreateMulti(args[0],(sint32)args[1],args[2]);
        *result=0;
        return 1;
    case 0x800398A8u:
        if (argc<3u || args==NULL) return -3;
        sf_SpriteSetMultiXY(args[0],(sint32)args[1],(sint32)args[2]);
        *result=0;
        return 1;
    case 0x80039920u:
        if (argc<2u || args==NULL) return -2;
        sf_SpriteShowMulti(args[0],args[1]);
        *result=0;
        return 1;

#ifndef SF_PROTOTYPE_19981111
    case 0x80014CF0u:
    {
        sint32 value = sf_iSysCloseWindows();
        if (result) *result = (uint32)value;
        return 1;
    }
    case 0x8006C5F0u:
    {
        sint32 value = sf_iSndQueueXACB();
        if (result) *result = (uint32)value;
        return 1;
    }
    case 0x80017DD4u:
    {
        sint32 value = sf_iLevelAddingObjectiveMsgDelayed();
        if (result) *result = (uint32)value;
        return 1;
    }
    case 0x80034C00u:
    {
        sint32 value = sf_iJoystickFadeCB();
        if (result) *result = (uint32)value;
        return 1;
    }
    case 0x8006CA48u:
    {
        sint32 value = sf_SysSoundClearQueuedInterrupt();
        if (result) *result = (uint32)value;
        return 1;
    }
    case 0x80016a58u: /* SYSGameInit */
        { sint32 value = sf_SYSGameInit(); if (result) *result = (uint32)value; }
        return 1;
    case 0x80018008u: /* SYSCameraInit */
        { sint32 value = sf_SYSCameraInit(); if (result) *result = (uint32)value; }
        return 1;
    case 0x8001745cu: /* LevelSetEOLCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_LevelSetEOLCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8001746cu: /* LevelSetObjectiveInstructionsCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_LevelSetObjectiveInstructionsCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8002a3f4u: /* ObjectSetMovieDoneCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_ObjectSetMovieDoneCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8002d2c8u: /* ObjectSetQuipObjectCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_ObjectSetQuipObjectCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8002d2d8u: /* ObjectSetSpecialObjectCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_ObjectSetSpecialObjectCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8002d2e8u: /* ObjectSetSpecialAmbientCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_ObjectSetSpecialAmbientCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x800489ecu: /* SYSMovementInit */
        { sint32 value = sf_SYSMovementInit(); if (result) *result = (uint32)value; }
        return 1;
    case 0x8005a688u: /* NPCDebugGetNoDamageFlag */
        { sint32 value = sf_NPCDebugGetNoDamageFlag(); if (result) *result = (uint32)value; }
        return 1;
    case 0x8006d37cu: /* iSndExciteShootCB */
        { sint32 value = sf_iSndExciteShootCB(); if (result) *result = (uint32)value; }
        return 1;
    case 0x80073b28u: /* SfListPrependUnique */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_SfListPrependUnique(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8006da20u: /* SfSelectLinkedEntry */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_SfSelectLinkedEntry(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x800493f0u: /* MovementGobjUpdateVelocity */
        if (argc < 3u || args == NULL) return -3;
        { sint32 value = sf_MovementGobjUpdateVelocity((sint32)args[0], (sint8)args[1], (uint8)args[2]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8001c9c8u: /* GameCameraSetAction */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_GameCameraSetAction(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8003b020u: /* InterfaceSetAddLevelSpecificNPCCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_InterfaceSetAddLevelSpecificNPCCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80046a54u: /* WeaponSetWeaponFiredCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_WeaponSetWeaponFiredCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80046a64u: /* WeaponSetTaserHitNpcCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_WeaponSetTaserHitNpcCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x800686e4u: /* DamageSetDamagedCallback */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_DamageSetDamagedCallback(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8002d56cu: /* SfObjectSetCallback8002D56C */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_SfObjectSetCallback8002D56C(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8002d57cu: /* SfObjectSetCallback8002D57C */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_SfObjectSetCallback8002D57C(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80039708u: /* JoystickSetFlightControls */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_JoystickSetFlightControls(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80087e64u: /* CollisionClearFakeFaces */
        { sint32 value = sf_CollisionClearFakeFaces(); if (result) *result = (uint32)value; }
        return 1;
    case 0x800354e8u: /* JoystickDeactivate */
        { sint32 value = sf_JoystickDeactivate(); if (result) *result = (uint32)value; }
        return 1;
    case 0x8004c5c8u: /* ParticleInitAngle */
        if (argc < 3u || args == NULL) return -3;
        { sint32 value = sf_ParticleInitAngle(args[0], args[1], args[2]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8006b854u: /* SysSoundGetMasterVolume */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_SysSoundGetMasterVolume(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80046a3cu: /* WeaponGetDeathAction */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_WeaponGetDeathAction(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8006e5a8u: /* CollisionDetectorRemoveFromList */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_CollisionDetectorRemoveFromList(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80017e60u: /* LevelRemoveContactMeiXingMsgForRadio */
        { sint32 value = sf_LevelRemoveContactMeiXingMsgForRadio(); if (result) *result = (uint32)value; }
        return 1;
    case 0x80084bd8u: /* TextRemoveWindow */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_TextRemoveWindow(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x800484a8u: /* MovementGobjTranslationInfoReset */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_MovementGobjTranslationInfoReset(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x800484e8u: /* MovementGobjRotationInfoReset */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_MovementGobjRotationInfoReset(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80048528u: /* MovementGobjTranslationInfoUpdateCurrent */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_MovementGobjTranslationInfoUpdateCurrent(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80048568u: /* MovementGobjRotationInfoUpdateCurrent */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_MovementGobjRotationInfoUpdateCurrent(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x800485a8u: /* MovementGobjTranslationInfoUpdate */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_MovementGobjTranslationInfoUpdate(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x800485e8u: /* MovementGobjRotationInfoUpdate */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_MovementGobjRotationInfoUpdate(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8006b824u: /* SysSoundSetMasterVolume */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_SysSoundSetMasterVolume(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8006e064u: /* CollisionInit */
        { sint32 value = sf_CollisionInit(); if (result) *result = (uint32)value; }
        return 1;
    case 0x800510e4u: /* ParticleHitWallChopper */
        if (argc < 2u || args == NULL) return -2;
        { sint32 value = sf_ParticleHitWallChopper(args[0], args[1]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80074d08u: /* CobjHandleHotBoxXZ */
        if (argc < 3u || args == NULL) return -3;
        { sint32 value = sf_CobjHandleHotBoxXZ(args[0], args[1], args[2]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80066efcu: /* NPCGetCamera */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_NPCGetCamera(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x8003fe00u: /* InterfaceCountdownPause */
        if (argc < 1u || args == NULL) return -1;
        { sint32 value = sf_InterfaceCountdownPause(args[0]); if (result) *result = (uint32)value; }
        return 1;
    case 0x80087fe4u:
        if (argc < 2u || args == NULL) return -2;
        if (result) *result = (uint32)sf_CollisionNegateYValues(args[0], args[1]);
        else (void)sf_CollisionNegateYValues(args[0], args[1]);
        return 1;
    case 0x80022aa8u:
        if (argc < 2u || args == NULL) return -2;
        if (result) *result = (uint32)sf_PathSetPositionToPoint((sint32)args[0], (sint32)args[1]);
        else (void)sf_PathSetPositionToPoint((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800396d8u:
        if (argc < 2u || args == NULL) return -2;
        sf_JoystickSetDirectionalInputType(args[0], args[1]);
        if (result) *result = 0u;
        return 1;
    case 0x80039b44u:
        if (argc < 4u || args == NULL) return -4;
        if (result) *result = (uint32)sf_SpriteSuperSetXY(args[0], (sint32)args[1], (sint32)args[2], (int16_t)args[3]);
        else (void)sf_SpriteSuperSetXY(args[0], (sint32)args[1], (sint32)args[2], (int16_t)args[3]);
        return 1;
    case 0x80019B94u:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_CameraTransformPointLevel((sint32)args[0], (sint32)args[1], args[2]);
        return 1;
#endif

case 0x80019630u:
    if(argc<2u || args==NULL)return -2;
    sf_CameraWrapAngle((sint32)args[0],args[1]);*result=0u;return 1;
case 0x800196ACu:
    if(argc<3u || args==NULL)return -3;
    sf_CameraUnwrapAngleNear((sint32)args[0],(sint32)args[1],args[2]);*result=0u;return 1;
case 0x800D92F0u:
    if(argc<3u || args==NULL)return -3;
    *result=(uint32)sf_EGSMath_ValueModulus((sint32)args[0],(sint32)args[1],args[2]);return 1;

    case 0x80040328u:
        if (argc < 1u || args == NULL) return -1;
        *result = (uint32)sf_InterfaceBuildWeaponStrip(args[0]);
        return 1;

    case 0x80040BA8u:
        if (argc < 1u || args == NULL) return -1;
        *result = (uint32)sf_iSetupDirectionSprites((sint32)args[0]);
        return 1;

    case 0x8001902Cu:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveSetVectorClamped(args[0], (sint32)args[1]);
        return 1;
    case 0x800191F0u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveSetAngleClamped(args[0], (sint32)args[1]);
        return 1;
    case 0x800193ECu:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveSetAngleFromDirection(args[0], args[1]);
        return 1;

    case 0x800E0C00u:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSGeometryFIX_VectorGetAngleFromXZPlane(args[0],args[1]);
        return 1;
    case 0x800E0D14u:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSGeometry_VectorGetXZAngleFromZAxis(args[0],args[1]);
        return 1;

    case 0x800201dcu:
        sf_GameCameraRequestCut();
        *result = 0u;
        return 1;
    case 0x800201f0u:
        sf_GameCameraRequestCutToBehind();
        *result = 0u;
        return 1;
    case 0x80020210u:
        sf_GameCameraRequestGetBehind();
        *result = 0u;
        return 1;

    case 0x800E2338u:
        if(argc<3u || args==NULL)return -3;
        *result=(uint32)sf_EGSGeometry_ReverseTransformVector((sint32)args[0],(sint32)args[1],args[2]);
        return 1;

    case 0x800dc780u:
        if(argc<3u || args==NULL)return -3;
        *result=(uint32)sf_EGSFrameGetPosition(args[0],args[1],args[2]);
        return 1;
    case 0x800dc8acu:
        if(argc<3u || args==NULL)return -3;
        *result=(uint32)sf_EGSFrameSetPosition(args[0],args[1],args[2]);
        return 1;
    case 0x800dc730u:
        if(argc<3u || args==NULL)return -3;
        *result=(uint32)sf_EGSFrameGetOrientation(args[0],args[1],args[2]);
        return 1;
    case 0x800db9e0u:
        if(argc<3u || args==NULL)return -3;
        *result=(uint32)sf_EGSFrameGetRotationMatrix(args[0],args[1],args[2]);
        return 1;

    case 0x80019A3Cu:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_CameraUpdatePositionState(args[0], args[1], args[2]);
        return 1;
    case 0x800D94C8u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_EGSMath_VectorINTtoFIX(args[0], args[1]);
        return 1;

    case 0x80018804u:
        if (argc < 3u || args == NULL) return -3;
        sf_CameraSetLeadFrame(args[0], args[1], args[2]);
        *result = 0u;
        return 1;
    case 0x8001888cu:
        if (argc < 3u || args == NULL) return -3;
        sf_CameraSetWatchFrame(args[0], args[1], args[2]);
        *result = 0u;
        return 1;
    case 0x80019d60u:
        if (argc < 1u || args == NULL) return -1;
        sf_CameraUpdateLeadPosition(args[0]);
        *result = 0u;
        return 1;
    case 0x80019dbcu:
        if (argc < 1u || args == NULL) return -1;
        sf_CameraUpdateWatchPosition(args[0]);
        *result = 0u;
        return 1;

    case 0x80018C6Cu:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_sub_80018C6C((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80018E78u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveSetTarget(args[0], args[1]);
        return 1;
    case 0x80018EF4u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveSetDirection(args[0], args[1]);
        return 1;
    case 0x80018F3Cu:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveAddTarget(args[0], args[1]);
        return 1;
    case 0x80018FB8u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveSetScalarClamped(args[0], args[1]);
        return 1;
    case 0x80019550u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveAddScalar(args[0], args[1]);
        return 1;
    case 0x80019580u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveAddVector(args[0], args[1]);
        return 1;
    case 0x800195D8u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveAddAngle(args[0], args[1]);
        return 1;
    case 0x800196E4u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraMoveSnapToTarget(args[0], args[1]);
        return 1;

    case 0x80018CFCu:
        if (argc < 4u || args == NULL) return -4;
        *result = (uint32)sf_CameraMoveReadValue(args[0], (sint32)args[1], args[2], args[3]);
        return 1;
    case 0x80018D68u:
        if (argc < 4u || args == NULL) return -4;
        *result = (uint32)sf_CameraMoveWriteValue(args[0], args[1], args[2], (sint32)args[3]);
        return 1;
    case 0x80018994u:
        if (argc < 4u || args == NULL) return -4;
        *result = (uint32)sf_CameraAccessMoveInfo((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80018A70u:
        if (argc < 4u || args == NULL) return -4;
        *result = (uint32)sf_CameraMoveChannelAccess((sint32)args[0], args[1], (sint32)args[2], args[3]);
        return 1;
    case 0x80018BCCu:
        if (argc < 5u || args == NULL) return -5;
        *result = (uint32)sf_sub_80018BCC((sint32)args[0], args[1], args[2], args[3], args[4]);
        return 1;
    case 0x80018C0Cu:
        if (argc < 5u || args == NULL) return -5;
        *result = (uint32)sf_CameraMoveAccessValue((sint32)args[0], args[1], args[2], args[3], args[4]);
        return 1;
    case 0x8003545Cu:
        if (argc < 1u || args == NULL) return -1;
        *result = (uint32)sf_GameSysJoystickSetMode((sint32)args[0]);
        return 1;
    case 0x8001C838u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_GameCameraRequestJoystickMode((sint32)args[0], (sint8)args[1]);
        return 1;
    case 0x800354D8u:
        *result = (uint32)sf_GameSysJoystickGetMode();
        return 1;
    case 0x8001C950u:
        *result = (uint32)sf_GameCameraGetMode();
        return 1;
    case 0x8001C9A0u:
        *result = (uint32)sf_GameCameraGetAction();
        return 1;
    case 0x8001C780u:
        if (argc < 4u || args == NULL) return -4;
        *result = (uint32)sf_GameCameraRequestModeBit((sint32)args[0], (sint8)args[1], (sint32)args[2], args[3]);
        return 1;
    case 0x8001C9F0u:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_GameCameraSetModeDefault((uint8)args[0], (sint32)args[1], (sint8)args[2]);
        return 1;
    case 0x800182C0u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraActivate((sint32)args[0], (uint8)args[1]);
        return 1;
    case 0x80020100u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_GameCameraActivate((uint8)args[0], (sint32)args[1]);
        return 1;
    case 0x800201A8u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_GameCameraActivateAndDisplay((sint8)args[0], (sint32)args[1]);
        return 1;
    case 0x80020180u:
        if (argc < 1u || args == NULL) return -1;
        *result = (uint32)sf_GameCameraDisplay((sint8)args[0]);
        return 1;
    case 0x800183D4u:
        if (argc < 2u || args == NULL) return -2;
        *result = sf_CameraActivateAndDisplay(args[0], (uint8)args[1]);
        return 1;
    case 0x80018388u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraDisplay(args[0], args[1]);
        return 1;
    case 0x800D9E64u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_EGSMath_VectorNegate(args[0], args[1]);
        return 1;
    case 0x800DE5A0u:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_EGSListFind(args[0], args[1], (sint32)args[2]);
        return 1;
    case 0x800DE7DCu:
        if (argc < 1u || args == NULL) return -1;
        *result = sf_EGSListCount(args[0]);
        return 1;
    case 0x800DE7FCu:
        if (argc < 3u || args == NULL) return -3;
        sf_EGSMiscMemset(args[0], args[1], args[2]);
        *result = 0u;
        return 1;
    case 0x800DF11Cu:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_EGSFileGetFileSize(args[0], args[1]);
        return 1;
    case 0x800DF148u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_EGSFileGetBufferSize((sint32)args[0], args[1]);
        return 1;
    case 0x800DFCD0u:
        if (argc < 1u || args == NULL) return -1;
        *result = (uint32)sf_EGSHogGetBlockCount(args[0]);
        return 1;
    case 0x800208A4u:
        if (argc < 2u || args == NULL) return -2;
        sf_GameCameraShakeModifyMagnitude(args[0], args[1]);
        *result = 0u;
        return 1;
    case 0x800223E0u:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_PhysicsGobjBasicInit((sint32)args[0], (sint32)args[1], (sint8)args[2]);
        return 1;
    case 0x800334F0u:
        if (argc < 1u || args == NULL) return -1;
        sf_TargetClear(args[0]);
        *result = 0u;
        return 1;
    case 0x800865BCu:
        if (argc < 1u || args == NULL) return -1;
        *result = (uint32)sf_TextComputeChecksum(args[0]);
        return 1;
    case 0x8008C900u:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_PickupSetDataIDs(args[0], args[1], args[2]);
        return 1;
    case 0x80018430u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraGetDisplay((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8001845Cu:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraSetDisplayRegion((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80018490u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraSetDisplayPriority((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80018914u:
        if (argc < 2u || args == NULL) return -2;
        sf_CameraSetLeadFrameOffset((uint32)args[0], (uint32)args[1]);
        *result = 0u;
        return 1;
    case 0x8001893Cu:
        if (argc < 2u || args == NULL) return -2;
        sf_CameraSetWatchFrameOffset((uint32)args[0], (uint32)args[1]);
        *result = 0u;
        return 1;
    case 0x80018964u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_CameraSetParent((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DE2BCu:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_EGSTextureSetSpriteDimensions((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D8E60u:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_EGSAnimGetBox((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D9008u:
        if (argc < 3u || args == NULL) return -3;
        *result = (uint32)sf_EGSAnimSetBox((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800D8EB0u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_EGSAnimGetFrame((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CBF10u:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_EGSFrameLinkParent((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DE31Cu:
        if (argc < 2u || args == NULL) return -2;
        *result = (uint32)sf_EGSTextureSetSpriteTransparency((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800DE5E0u:
        if (argc<2u || args==NULL) return -2;
        *result=sf_EGSListAdd(args[0],args[1]);
        return 1;
    case 0x800DE644u:
        if (argc<3u || args==NULL) return -3;
        *result=sf_EGSListAddToEnd(args[0],args[1],args[2]);
        return 1;
    case 0x800DE784u:
        if (argc<1u || args==NULL) return -1;
        sf_EGSListFlush(args[0]);
        *result=0;
        return 1;
    case 0x800DA15Cu:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSMathFIX_VectorGetXZComponent(args[0],args[1]);
        return 1;
    case 0x800DA108u:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSMathINT_VectorGetXZComponent(args[0],args[1]);
        return 1;
    case 0x800DA214u:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSMathFIX_VectorGetXYComponent(args[0],args[1]);
        return 1;
    case 0x800DA2CCu:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSMathFIX_VectorGetYZComponent(args[0],args[1]);
        return 1;
    case 0x800DA1C0u:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSMathINT_VectorGetXYComponent(args[0],args[1]);
        return 1;
    case 0x800DA278u:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSMathINT_VectorGetYZComponent(args[0],args[1]);
        return 1;
#ifdef SF_HOST_TEST
    /* Scoped scalar behavior candidates; production keeps legacy SDK routes. */
    case 0x800C6D4Cu:
        if(argc<2u || args==NULL)return -2;
        *result=(uint32)sf_EGSMathFIXMul((sint32)args[0],(sint32)args[1]);return 1;
    case 0x800EAC44u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_SquareRoot12((sint32)args[0]);return 1;
#endif
    case 0x80039F84u:
        if (argc<1u || args==NULL) return -1;
        *result=sf_BulletTextureGet(args[0]);
        return 1;
    case 0x8003A02Cu:
        if (argc<1u || args==NULL) return -1;
        *result=sf_SpriteFootFxTextureGet(args[0]);
        return 1;
    case 0x8003A050u:
        sf_SpriteInitTemporary();
        *result=0;
        return 1;
    case 0x8003A1A8u:
        if (argc<1u || args==NULL) return -1;
        *result=(uint32)sf_SpriteDisposeTemporary(args[0]);
        return 1;
    case 0x800DE2DCu:
        if (argc<2u || args==NULL) return -2;
        *result=sf_EGSTextureGetSpriteXY(args[0],args[1]);
        return 1;
    case 0x800398A0u:
        if (argc<1u || args==NULL) return -1;
        sf_SpriteDestroyMulti(args[0]);
        *result=0;
        return 1;
    case 0x800399ACu:
        if (argc<2u || args==NULL) return -2;
        sf_SpriteHideMulti(args[0],args[1]);
        *result=0;
        return 1;
#ifdef SF_ROOT0_CONTRACT_TEST
    /* Host-only behavior profile. Production retains its raw SDK callback. */
    case 0x800EA904u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_SquareRoot0((sint32)args[0]);return 1;
#endif
    case 0x800DE6E0u:
        if (argc<2u || args==NULL) return -2;
        sf_EGSListRemove(args[0],args[1]);
        *result=0;
        return 1;
case 0x800DCACCu:
    if(argc<3u || args==NULL)return -3;
    *result=(uint32)sf_EGSFrameGetLocalX(args[0],args[1],args[2]);return 1;
case 0x800DCB1Cu:
    if(argc<3u || args==NULL)return -3;
    *result=(uint32)sf_EGSFrameGetLocalY(args[0],args[1],args[2]);return 1;
case 0x800DCB6Cu:
    if(argc<3u || args==NULL)return -3;
    *result=(uint32)sf_EGSFrameGetLocalZ(args[0],args[1],args[2]);return 1;
    case 0x800828A4u:
        if (argc<1u || args==NULL) return -1;
        sf_FlushStreamReqList(args[0]);
        *result=0;
        return 1;
    case 0x800828F8u:
        sf_FlushAllStreamRequests();
        *result=0;
        return 1;
    case 0x80082ED4u:
        if (argc<1u || args==NULL) return -1;
        sf_FlushStreamRequests(args[0]);
        *result=0;
        return 1;
case 0x800DC978u:
    if(argc<2u || args==NULL)return -2;
    *result=(uint32)sf_EGSFrameSetPositionLocal(args[0],args[1]);return 1;
case 0x800DC9D8u:
    if(argc<3u || args==NULL)return -3;
    *result=(uint32)sf_EGSFrameMove(args[0],args[1],args[2]);return 1;
case 0x800DCA6Cu:
    if(argc<2u || args==NULL)return -2;
    *result=(uint32)sf_EGSFrameMoveLocal(args[0],args[1]);return 1;
/* Merge into existing sf_recovered_callbacks, not a second dispatcher. */
    case 0x800CB544u:
        *result=sf_EGSDisplayGetDefaultCamera();
        return 1;
    case 0x800CB554u:
        if(argc<1u || args==NULL)return -1;
        sf_EGSAnimSetReferenceAnim(args[0]);
        *result=0;
        return 1;
    case 0x800CB564u:
        if(argc<1u || args==NULL)return -1;
        sf_EGSDisplayRegisterScrimModel(args[0]);
        *result=0;
        return 1;
/* Merge into existing sf_recovered_callbacks; retain five-word ABI. */
    case 0x80073D88u:
        if(argc<5u || args==NULL)return -5;
        *result=(uint32)sf_CobjAddCollisionBoxGobj((sint32)args[0],(sint32)args[1],(sint32)args[2],(sint8)args[3],(sint8)args[4]);
        return 1;
    case 0x80073DD8u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_CobjRemoveCollisionBoxGobj((sint32)args[0]);
        return 1;
    case 0x800DFCF4u:
        if (argc<3u || args==NULL) return -3;
        *result=(uint32)sf_EGSHogGetBlock(args[0],(sint32)args[1],args[2]);return 1;
    case 0x800DFD64u:
        if (argc<3u || args==NULL) return -3;
        *result=(uint32)sf_EGSHogGetBlockByName((sint32)args[0],(sint32)args[1],args[2]);return 1;
    case 0x80039718u:
        if (argc<3u || args==NULL) return -3;
        *result=sf_SpriteInitTextureRam(args[0],args[1],args[2]);return 1;
    case 0x80039FDCu:
        if (argc<1u || args==NULL) return -1;
        *result=sf_SpriteCreateFootFx(args[0]);return 1;
    case 0x800DDD24u:
        if (argc<1u || args==NULL) return -1;
        *result=sf_EGSTextureCreate(args[0]);return 1;
case 0x8004C354u:
    if(argc<1u || args==NULL)return -1;
    *result=(uint32)sf_ParticleInitEmitterPoint(args[0]);return 1;
case 0x8004C5DCu:
    if(argc<2u || args==NULL)return -2;
    sf_ParticleInitLifeColorNoInfrared(args[0],args[1]);*result=0;return 1;
case 0x8004C70Cu:
    if(argc<3u || args==NULL)return -3;
    *result=(uint32)sf_ParticleInitDirection(args[0],(sint32)args[1],(sint32)args[2]);return 1;
case 0x8004C758u:
    if(argc<3u || args==NULL)return -3;
    *result=(uint32)sf_ParticleInitNegativeDirection(args[0],(sint32)args[1],(sint32)args[2]);return 1;
    case 0x8005FC80u:
        if(argc<1u || args==NULL)return -1;
        *result=sf_NPCInitTerrainGenerator(args[0]);return 1;
    case 0x8005FCD0u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_NPCDisableGenerator((sint32)args[0]);return 1;
    case 0x8005FD04u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_NPCEnableGenerator((sint32)args[0]);return 1;

    case 0x80066f40u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_NPCCombatModeCallback((sint32)args[0]);return 1;
    case 0x80066f50u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_NPCSetCopDeactivateCallback((sint32)args[0]);return 1;
    case 0x80066f60u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_NPCSetInteractEnteredRangeCallback((sint32)args[0]);return 1;
    case 0x80066f70u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_NPCSetInteractExitedRangeCallback((sint32)args[0]);return 1;
    case 0x80066f80u:
        if(argc<1u || args==NULL)return -1;
        *result=(uint32)sf_NPCSetInteractOtherCallback((sint32)args[0]);return 1;
    case 0x80056548u:
        (void)argc;(void)args;
        *result=(uint32)sf_NPCInitData();return 1;

    case 0x800C5D58u:
        if(argc<2u || args==NULL)return -2;
        sf_SetMIDIVolPan(args[0],args[1]);*result=0;return 1;
    case 0x800E4C68u:
        (void)argc;(void)args;
        *result=sf_GetVideoMode();return 1;
    case 0x800E4C54u:
        if(argc<1u || args==NULL)return -1;
        *result=sf_SetVideoMode(args[0]);return 1;
    case 0x800D7758u:
        if(argc<1u || args==NULL)return -1;
        *result=sf_EGSDeviceSetVideoType(args[0]);return 1;
    case 0x800D777Cu:
        (void)argc;(void)args;
        *result=(uint32)sf_EGSDeviceGetVideoType();return 1;
    case 0x8008be60u:
        if(argc<1u || args==NULL)return -1;
        *result=sf_SetNextTickAllowMsgLongText(args[0]);return 1;
    case 0x800cc72cu:
        if(argc<1u || args==NULL)return -1;
        *result=sf_EGSDisplayRegisterFaceCollisionAnim(args[0]);return 1;
    case 0x800D0D9Cu:
        if(argc<1u || args==NULL || result==NULL)return -1;
        sf_EGSDisplayRegisterSnifferAnim(args[0]);*result=0;return 1;
    case 0x800E90D4u:
        if(argc<2u || args==NULL || result==NULL)return -2;
        *result=sf_GsInitCoordinate2(args[0],args[1]);return 1;
    case 0x800D88FCu:
        if(result==NULL)return -2;
        *result=sf_EGSDeviceCounterInitSystemClock();return 1;
    case 0x800D8B38u:
        if(argc<1u || args==NULL || result==NULL)return -1;
        *result=(uint32)sf_EGSDeviceGraphicsGetDrawingEnvironment(SF_DRAFT_PTR(uint32,args[0]));return 1;
    case 0x800D8B4Cu:
        if(result==NULL)return -2;
        *result=sf_EGSDeviceCdInit();return 1;
    case 0x800D9464u:
        if(argc<2u || args==NULL || result==NULL)return -2;
        *result=(uint32)sf_EGSMath_ValueTan((sint32)args[0],args[1]);return 1;
    case 0x800C3470u:
        if(argc<2u || args==NULL || result==NULL)return -2;
        *result=(uint32)sf_GetVoiceFromField((sint32)args[0],args[1]);return 1;
    case 0x8006C180u:
        if(result==NULL)return -2;
        *result=(uint32)sf_SysSoundIsXAPlaying();return 1;
    case 0x8006CB3Cu:
        if(result==NULL)return -2;
        *result=sf_SysSoundIsXAQueued();return 1;
    case 0x800CD630u:
        if(argc<1u || args==NULL || result==NULL)return -1;
        *result=sf_EGSDisplayPointSourceOn(args[0]);return 1;
    case 0x800CD68Cu:
        if(argc<1u || args==NULL || result==NULL)return -1;
        *result=sf_EGSDisplayPointSourceOff(args[0]);return 1;
    case 0x800D7A4Cu:
    {
        uint32 a,b;
        if(argc<2u || args==NULL)return -2;
        a=args[0];b=args[1];
        if(a<0x00200000u)a|=0x80000000u;
        if(b<0x00200000u)b|=0x80000000u;
        *result=sf_EGSDeviceGraphicsGetResolution(SF_DRAFT_PTR(uint16,a),SF_DRAFT_PTR(uint16,b));
        return 1;
    }
case 0x800DBBD4u:
    if(argc<3||!args)return -3;
    if(result)*result=(uint32)sf_EGSFrameGetMatrix(args[0],args[1],(sint32)args[2]);
    else(void)sf_EGSFrameGetMatrix(args[0],args[1],(sint32)args[2]);
    return 1;

    case 0x800DF83Cu:
        if(argc<5u || args==NULL)return -5;
        *result=(uint32)sf_EGSHogOpen_Common((sint32)args[0],(sint32)args[1],args[2],(sint32)args[3],(sint32)args[4]);return 1;
    case 0x800DFAE4u:
        if(argc<5u || args==NULL)return -5;
        *result=(uint32)sf_EGSHogOpenWithBuffer((sint32)args[0],(sint32)args[1],args[2],(sint32)args[3],(sint32)args[4]);return 1;
    case 0x800DFB74u:
        if(argc<3u || args==NULL)return -3;
        *result=(uint32)sf_EGSHogOpen(args[0],(sint32)args[1],args[2]);return 1;

    case 0x800DFC64u:
    {
        if(argc<1 || args==0)return -1;
        *result=(uint32)sf_EGSHogClose(args[0]);
        return 1;
    }

case 0x800172B4u:
    if(argc<1u || args==NULL)return -1;
    *result=sf_LevelGameObjectIsInvisibleClass((sint16)args[0]);return 1;

case 0x8001704Cu:
    if(argc<2u || args==NULL)return -2;
    *result=(uint32)sf_LevelGetGameObjectMatrix((sint32)args[0],args[1]);return 1;

case 0x80017270u:
    if(argc<2u || args==NULL)return -2;
    *result=(uint32)sf_LevelGetModel((sint32)args[0],args[1]);return 1;

case 0x800DA52Cu:
    {
        uint32 a,b,value;
        if(argc<2u || args==NULL)return -2;
        a=args[0];b=args[1];
        value=(uint32)sf_EGSMathINT_Solve2LinearEquationsIn2Unknowns(a,b);
        if(result)*result=value;
        return 1;
    }
case 0x800DA5C0u:
    {
        uint32 a,b,value;
        if(argc<2u || args==NULL)return -2;
        a=args[0];b=args[1];
        value=(uint32)sf_EGSMathINT_ValueGetScaleForMultiplication((sint32)a,b);
        if(result)*result=value;
        return 1;
    }
case 0x800D9374u:
    {
        uint32 input,output,value;
        if(argc<2u || args==NULL)return -2;
        input=args[0];output=args[1];
        value=sf_EGSMathFIX_ValueSquareRoot(input,output);
        if(result)*result=value;
        return 1;
    }
case 0x800D93A4u:
    {
        uint32 input,output,value;
        if(argc<2u || args==NULL)return -2;
        input=args[0];output=args[1];
        value=sf_EGSMathINT_ValueSquareRoot(input,output);
        if(result)*result=value;
        return 1;
    }
case 0x800D93D4u:
    {
        uint32 first,second,output,value;
        if(argc<3u || args==NULL)return -2;
        first=args[0];second=args[1];output=args[2];
        value=sf_EGSMath_ValueArctan(first,second,output);
        if(result)*result=value;
        return 1;
    }
case 0x800D9404u:
    {
        uint32 input,output,value;
        if(argc<2u || args==NULL)return -2;
        input=args[0];output=args[1];
        value=sf_EGSMath_ValueSin(input,output);
        if(result)*result=value;
        return 1;
    }
case 0x800D9434u:
    {
        uint32 input,output,value;
        if(argc<2u || args==NULL)return -2;
        input=args[0];output=args[1];
        value=sf_EGSMath_ValueCos(input,output);
        if(result)*result=value;
        return 1;
    }
case 0x800DB3C4u:
    {
        uint32 input,forwarded_word,value;
        if(argc<2u || args==NULL)return -2;
        input=args[0];forwarded_word=args[1];
        value=sf_EGSMathINT_SolveLinear3VectorEquationForParameters(input,forwarded_word);
        if(result)*result=value;
        return 1;
    }

case 0x80017244u:
    if(argc<2u || args==NULL)return -2;
    *result=(uint32)sf_LevelGetHMDModel((sint32)args[0],(sint32)args[1]);return 1;

case 0x800E42D8u:
    *result=sf_CheckCallback();return 1;
case 0x800ED414u:
    *result=sf_CdStatus();return 1;

case 0x800ED598u:
    if(argc<1u || args==NULL)return -1;
    *result=sf_CdSyncCallback(args[0]);return 1;

case 0x800D9500u:
    {
        uint32 input,output,value;
        if(argc<2u || args==NULL)return -2;
        input=args[0];output=args[1];
        value=(uint32)sf_EGSMath_VectorFIXtoINT(input,output);
        if(result)*result=value;
        return 1;
    }
case 0x800D9DE4u:
    {
        uint32 input,output,value;
        if(argc<2u || args==NULL)return -2;
        input=args[0];output=args[1];
        value=(uint32)sf_EGSMath_VectorHalf(input,output);
        if(result)*result=value;
        return 1;
    }

    case 0x800cccd4u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_EGSDisplayGetPointSector(args[0]);else(void)sf_EGSDisplayGetPointSector(args[0]);
        return 1;
    case 0x800de3fcu:
        if(result)*result=sf_EGSMemAvail();else(void)sf_EGSMemAvail();
        return 1;
    case 0x800de388u:
        if(argc<1u||args==0)return -1;
        if(result)*result=sf_EGSMemInit(args[0]);else(void)sf_EGSMemInit(args[0]);
        return 1;
    case 0x80035524u:
        if(result)*result=(uint32)sf_JoystickIsDirInputDeactivated();else(void)sf_JoystickIsDirInputDeactivated();
        return 1;
    case 0x80082ec0u:
        sf_UnpauseTerrainStream();if(result)*result=0;
        return 1;
    case 0x800c5d34u:
        if(result)*result=sf_ClearMIDIMuteStatus();else(void)sf_ClearMIDIMuteStatus();
        return 1;
    case 0x800c5d04u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_SetGlobalExcite((uint8)args[0]);else(void)sf_SetGlobalExcite((uint8)args[0]);
        return 1;
    case 0x800c5d28u:
        if(result)*result=(uint32)sf_GetGlobalExcite();else(void)sf_GetGlobalExcite();
        return 1;
    case 0x8006cf48u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_SysSetMusicExciteLevel((uint8)args[0]);else(void)sf_SysSetMusicExciteLevel((uint8)args[0]);
        return 1;
    case 0x8006cf68u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_SysUpdateMusicExciteLevel((sint32)args[0]);else(void)sf_SysUpdateMusicExciteLevel((sint32)args[0]);
        return 1;
    case 0x80020714u:
        if(result)*result=(uint32)sf_GameCameraGetPrimaryGobj();else(void)sf_GameCameraGetPrimaryGobj();
        return 1;
    case 0x800354fcu:
        sf_JoystickActivate();if(result)*result=0;
        return 1;
    case 0x8003558cu:
        if(argc<1u||args==0)return -1;
        sf_JoystickDeactivateMenu((sint8)args[0]);if(result)*result=0;
        return 1;
    case 0x800482b8u:
        if(argc<2u||args==0)return -2;
        if(result)*result=(uint32)sf_MovementBasicInfoReset(args[0],args[1]);else(void)sf_MovementBasicInfoReset(args[0],args[1]);
        return 1;
    case 0x80016ae0u:
        if(argc<2u||args==0)return -2;
        if(result)*result=(uint32)sf_GameSysIsTime((sint32)args[0],args[1]);else(void)sf_GameSysIsTime((sint32)args[0],args[1]);
        return 1;
    case 0x80055530u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_getShift((sint32)args[0]);else(void)sf_getShift((sint32)args[0]);
        return 1;
    case 0x8003550cu:
        if(argc<2u||args==0)return -2;
        sf_JoystickDirInputDeactivate(args[0],(sint8)args[1]);if(result)*result=0;
        return 1;
    case 0x800fb08cu:
        if(result)*result=sf__spu_getInTransfer();else(void)sf__spu_getInTransfer();
        return 1;
    case 0x800cd61cu:
        if(argc<2u||args==0)return -2;
        sf_EGSDisplayPointSourceFrame((sint32)args[0],(sint32)args[1]);if(result)*result=0;
        return 1;
    case 0x800cd710u:
        if(argc<3u||args==0)return -3;
        sf_EGSDisplayFlashlightFrame((sint32)args[0],(sint32)args[1],args[2]);if(result)*result=0;
        return 1;
    case 0x800c7a8cu:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_EGSDisplayDeleteMovie((sint32)args[0]);else(void)sf_EGSDisplayDeleteMovie((sint32)args[0]);
        return 1;
    case 0x800cb570u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_EGSDisplayFogOn((sint32)args[0]);else(void)sf_EGSDisplayFogOn((sint32)args[0]);
        return 1;
    case 0x800cd608u:
        if(argc<1u||args==0)return -1;
        sf_EGSDisplayPointSourceInit((sint32)args[0]);if(result)*result=0;
        return 1;
    case 0x800cd624u:
        if(argc<3u||args==0)return -3;
        sf_EGSDisplayPointSourceParams((sint32)args[0],(sint16)args[1],(sint32)args[2]);if(result)*result=0;
        return 1;
    case 0x800cd724u:
        if(argc<4u||args==0)return -4;
        sf_EGSDisplayFlashlightParams(args[0],(sint32)args[1],(sint32)args[2],(sint32)args[3]);if(result)*result=0;
        return 1;
    case 0x800ccbe8u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_EndFlash(args[0]);else(void)sf_EndFlash(args[0]);
        return 1;
    case 0x800c8148u:
        if(argc<4u||args==0)return -4;
        if(result)*result=(uint32)sf_EGSDisplayBuildLineF(args[0], args[1], args[2], args[3]);else(void)sf_EGSDisplayBuildLineF(args[0], args[1], args[2], args[3]);
        return 1;
    case 0x800c7c40u:
        if(argc<5u||args==0)return -5;
        if(result)*result=(uint32)sf_EGSDisplayBuildPoly3F(args[0], args[1], args[2], args[3], args[4]);else(void)sf_EGSDisplayBuildPoly3F(args[0], args[1], args[2], args[3], args[4]);
        return 1;
    case 0x800c811cu:
        if(argc<5u||args==0)return -5;
        if(result)*result=(uint32)sf_EGSDisplayBuildLineG(args[0], args[1], args[2], args[3], args[4]);else(void)sf_EGSDisplayBuildLineG(args[0], args[1], args[2], args[3], args[4]);
        return 1;
    case 0x80035638u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_JoystickGobjIsInFullRetreat(args[0]);else(void)sf_JoystickGobjIsInFullRetreat(args[0]);
        return 1;
    case 0x800cb580u:
        if(argc<2u||args==0)return -2;
        if(result)*result=(uint32)sf_EGSDisplaySetFogColor(args[0], args[1]);else(void)sf_EGSDisplaySetFogColor(args[0], args[1]);
        return 1;
    case 0x800cd6d8u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_EGSDisplayFlashlightInit(args[0]);else(void)sf_EGSDisplayFlashlightInit(args[0]);
        return 1;
    case 0x800c7cb0u:
        if(argc<7u||args==0)return -7;
        if(result)*result=(uint32)sf_EGSDisplayBuildPoly3G(args[0], args[1], args[2], args[3], args[4], args[5], args[6]);else(void)sf_EGSDisplayBuildPoly3G(args[0], args[1], args[2], args[3], args[4], args[5], args[6]);
        return 1;
    case 0x800c7cecu:
        if(argc<6u||args==0)return -6;
        if(result)*result=(uint32)sf_EGSDisplayBuildPoly4F(args[0], args[1], args[2], args[3], args[4], args[5]);else(void)sf_EGSDisplayBuildPoly4F(args[0], args[1], args[2], args[3], args[4], args[5]);
        return 1;
    case 0x800791e8u:
        if(argc<2u||args==0)return -2;
        if(result)*result=(uint32)sf_AddFaceToFaceList(args[0], args[1]);else(void)sf_AddFaceToFaceList(args[0], args[1]);
        return 1;
    case 0x800cb720u:
        if(argc<2u||args==0)return -2;
        if(result)*result=(uint32)sf_EGSDisplayGetHAWithType(args[0], args[1]);else(void)sf_EGSDisplayGetHAWithType(args[0], args[1]);
        return 1;
    case 0x800922b8u:
        sf_SaveObjectivesNTimersClear();if(result)*result=0;
        return 1;
    case 0x800c7ee0u:
        if(argc<9u||args==0)return -9;
        if(result)*result=(uint32)sf_EGSDisplayBuildPoly4G(args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8]);else(void)sf_EGSDisplayBuildPoly4G(args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8]);
        return 1;

    case 0x800c2ee0u:
        if(argc<1u||args==0)return -1;
        if(result)*result=sf_FindSoundBlockByID((sint32)args[0]);else(void)sf_FindSoundBlockByID((sint32)args[0]);
        return 1;
    case 0x800c2f28u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_FindSoundBlockByNum((sint32)args[0]);else(void)sf_FindSoundBlockByNum((sint32)args[0]);
        return 1;
    case 0x800c302cu:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_FindMIDIByID((sint16)args[0]);else(void)sf_FindMIDIByID((sint16)args[0]);
        return 1;
    case 0x800c2fa8u:
        if(argc<1u||args==0)return -1;
        if(result)*result=sf_FindMIDIDesc((sint32)args[0]);else(void)sf_FindMIDIDesc((sint32)args[0]);
        return 1;
    case 0x800e0364u:
        if(argc<3u||args==0)return -3;
        if(result)*result=(uint32)sf_EGSGeometry_GetFuzzyDistancePoint2Point(args[0],args[1],args[2]);else(void)sf_EGSGeometry_GetFuzzyDistancePoint2Point(args[0],args[1],args[2]);
        return 1;
    case 0x80049690u:
        if(argc<3u||args==0)return -3;
        if(result)*result=(uint32)sf_MovementGobjUpdateMovement((sint32)args[0],args[1],args[2]);else(void)sf_MovementGobjUpdateMovement((sint32)args[0],args[1],args[2]);
        return 1;
    case 0x80048420u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_MovementBasicInfoUpdateCurrent(args[0]);else(void)sf_MovementBasicInfoUpdateCurrent(args[0]);
        return 1;
    case 0x800cb6dcu:
        if(argc<2u||args==0)return -2;
        if(result)*result=(uint32)sf_EGSDisplayGetHA((sint32)args[0],(sint32)args[1]);else(void)sf_EGSDisplayGetHA((sint32)args[0],(sint32)args[1]);
        return 1;
    case 0x800cb764u:
        if(argc<1u||args==0)return -1;
        if(result)*result=sf_EGSDisplayHAGetHipMotionArray((sint32)args[0]);else(void)sf_EGSDisplayHAGetHipMotionArray((sint32)args[0]);
        return 1;
    case 0x800cb994u:
        if(argc<2u||args==0)return -2;
        if(result)*result=(uint32)sf_EGSDisplayHAStop((sint32)args[0],(sint32)args[1]);else(void)sf_EGSDisplayHAStop((sint32)args[0],(sint32)args[1]);
        return 1;
    case 0x8003b2a4u:
        if(argc<1u||args==0)return -1;
        if(result)*result=(uint32)sf_InterfaceSetRadarWorldRadius((sint32)args[0]);else(void)sf_InterfaceSetRadarWorldRadius((sint32)args[0]);
        return 1;
    case 0x80084dd0u:
        if(argc<4u||args==0)return -4;
        if(result)*result=sf_TextSetWindowColor((uint8)args[0],(sint8)args[1],(sint8)args[2],(sint8)args[3]);else(void)sf_TextSetWindowColor((uint8)args[0],(sint8)args[1],(sint8)args[2],(sint8)args[3]);
        return 1;
    case 0x800d0d90u:
        if(argc<1u||args==0)return -1;
        sf_EGSDisplayRegisterInfraredModel(args[0]);
        if(result)*result=0;
        return 1;
#ifndef SF_PROTOTYPE_19981111
    /* main-b entries (retail only) */
    case 0x800C816Cu:
        if (argc < 3u || args == NULL) return -3;
        sf_EGSDisplayBuildTile1(args[0], args[1], args[2]);
        if (result) *result = 0u;
        return 1;
    case 0x800CACF0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayProjectionAngleToDistance((sint32)args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800DD508u:
        if (argc < 5u || args == NULL) return -5;
        { uint32 value = (uint32)sf_EGSFrameLookAtPoint_WithReferenceUpDirection((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]); if (result) *result = value; }
        return 1;
    case 0x800D9E9Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMath_VectorApplyRotationMatrix((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C610Cu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_CDPosToLong((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C618Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_CDLongToPos((sint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E17C0u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_VectorProjectOnPlane((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E0798u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_VectorReflectAboutUnitNormal((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x8008E22Cu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_IsWideDoor((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C84B4u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_a_prim((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CD15Cu:
        if (argc < 3u || args == NULL) return -3;
        (void)sf_EGSDisplayRegisterFootprint((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        if (result) *result = 0u;
        return 1;
    case 0x800CD808u:
        if (argc < 2u || args == NULL) return -2;
        sf_EGSDisplaySetCollideXZ((sint32)args[0], (sint32)args[1]);
        if (result) *result = 0u;
        return 1;
    case 0x800CD818u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplaySetCollideY((sint16)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800CDB34u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayRegisterFogScrim((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CDB48u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplaySetFrameRate((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800CB5B8u:
        if (argc < 2u || args == NULL) return -2;
        sf_EGSDisplaySetTerrainFog((uint32)args[0], (uint32)args[1]);
        if (result) *result = 0u;
        return 1;
    case 0x800CB5D4u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDisplaySetFogDepth((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800CB5E4u:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSDisplaySetAmbient((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800DDB88u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDebugInit((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CC790u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplaySetFlashTime((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800CC7A8u:
        if (argc < 2u || args == NULL) return -2;
        sf_EGSDisplayFlashEffect((uint32)args[0], (uint32)args[1]);
        if (result) *result = 0u;
        return 1;
    case 0x800CC7BCu:
        sf_EGSDisplayRedFlashEffect();
        if (result) *result = 0u;
        return 1;
    case 0x800D7614u:
        { uint32 value = (uint32)sf_FindFreeCallback(); if (result) *result = value; }
        return 1;
    case 0x800DE4ECu:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSMemSetHeap((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800DE4F8u:
        { uint32 value = (uint32)sf_EGSMemGetHeap(); if (result) *result = value; }
        return 1;
    case 0x800C831Cu:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplayRegisterSectorFaceCollisionArray((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800D79E8u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDeviceGraphicsSetColorMode((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800D7A14u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDeviceGraphicsGetColorMode((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800E0B8Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometryINT_VectorGetAngleFromXZPlane((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DFEB0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSHogGetIdByName((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DFF9Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSHogGetBlockName((uint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E0070u:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSHogGetBlockInfoFromHeader((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800D990Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMathFIX_VectorScaleToLength((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D99C8u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMathFIX_VectorClipToLength((uint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D9AD0u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMathINT_VectorClipToLength((uint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800CAD98u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSCameraSetProjectionAngle((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CADDCu:
        { uint32 value = (uint32)sf_EGSCameraView(); if (result) *result = value; }
        return 1;
    case 0x80092808u:
        { uint32 value = (uint32)sf_SaveCreateContinue(); if (result) *result = value; }
        return 1;
    case 0x800D8CDCu:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSAnimSimpleCreate((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800CFE64u:
        if (argc < 4u || args == NULL) return -4;
        sf_DoSortHMD((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        if (result) *result = 0u;
        return 1;
    case 0x800CB7B0u:
        if (argc < 5u || args == NULL) return -5;
        { uint32 value = (uint32)sf_EGSDisplayHAStart3((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint16)args[4]); if (result) *result = value; }
        return 1;
    case 0x800DE120u:
        if (argc < 6u || args == NULL) return -6;
        { uint32 value = (uint32)sf_EGSTextureCreateSprite((sint32)args[0], (sint32)args[1], (sint16)args[2], (sint16)args[3], (sint32)args[4], (sint16)args[5]); if (result) *result = value; }
        return 1;
    case 0x800CDAB0u:
        { uint32 value = (uint32)sf_EGSDisplayGetFuzzyFoggedOutDistance(); if (result) *result = value; }
        return 1;
    case 0x800C82B8u:
        { uint32 value = (uint32)sf_EGSDisplayClear(); if (result) *result = value; }
        return 1;
    case 0x800C830Cu:
        { uint32 value = (uint32)sf_EGSDisplayFlushClearRegions(); if (result) *result = value; }
        return 1;
    case 0x800C8314u:
        { uint32 value = (uint32)sf_EGSDisplayClearRegion(); if (result) *result = value; }
        return 1;
    case 0x800DEB50u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFileSearchCD((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DED2Cu:
        { uint32 value = (uint32)sf_FindFreeFile(); if (result) *result = value; }
        return 1;
    case 0x800C60B4u:
        { uint32 value = (uint32)sf_PlayingXA(); if (result) *result = value; }
        return 1;
    case 0x800C60C0u:
        { uint32 value = (uint32)sf_GetXAStatus(); if (result) *result = value; }
        return 1;
    case 0x800C60CCu:
        { uint32 value = (uint32)sf_GetXAPos(); if (result) *result = value; }
        return 1;
    case 0x800CC6D0u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSFaceListHead((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800DA474u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSMath_MatrixInvert((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DA080u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMath_VectorApplyReverseMatrix((sint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C83C4u:
        sf_EGSDisplayRunTextureAnimations();
        if (result) *result = 0u;
        return 1;
    case 0x800DE958u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_collideTransformBox((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800934DCu:
        { uint32 value = (uint32)sf_SaveGetHighestLevel(); if (result) *result = value; }
        return 1;
    case 0x800E098Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_VectorRotateYXZ((uint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E0A8Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_VectorReverseRotateYXZ((uint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E0FE8u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometry_AngleToVectorYX((sint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DBFD4u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameSetRotationYXZ((sint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800CC7C4u:
        if (argc < 5u || args == NULL) return -5;
        { uint32 value = (uint32)sf_EGSDisplayInitTextureAnimation((uint32)args[0], (uint32)args[1], (uint8)args[2], (uint8)args[3], (sint32)args[4]); if (result) *result = value; }
        return 1;
    case 0x800CCA38u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDisplayGetSectorRotBoxList((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800CCA98u:
        { uint32 value = (uint32)sf_EGSDisplayGetMovieHeap(); if (result) *result = value; }
        return 1;
    case 0x800CCAA8u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplayForceUpdate((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800DBD18u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameRotateYXZ((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800DBDF8u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameRevolveYXZ((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800DD0DCu:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSFrameSetOrientation((sint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800DD290u:
        if (argc < 5u || args == NULL) return -5;
        { uint32 value = (uint32)sf_EGSFrameSetOrientation_WithReferenceUpDirection((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (sint32)args[4]); if (result) *result = value; }
        return 1;
    case 0x800E1088u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_UnitVectorToRotationMatrix((uint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D9284u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSAnimHMDLinkModel((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DB8D4u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSFrameRemoveNode((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800DB730u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameAddNode((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800D89D8u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDeviceCounterUnsetPeriodicCallback((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800D8A70u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDeviceFrameRateLastNFrames((sint16)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CD734u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayFlashlightOn((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CD7DCu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayIsFlashlightOn((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C8A9Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDisplayQueueInterrupt((sint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C8BB0u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplayCheckInterruptQueue((uint8)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800D84E8u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDeviceControllerRead(SF_DRAFT_PTR(uint32, args[0]), (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800D8548u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDeviceControllerGetStatus((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CB118u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayPacketAreaMalloc((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CBA34u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayHMDCache((uint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CB000u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayMalloc((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CB1FCu:
        sf_EGSDisplayPacketAreaFree();
        if (result) *result = 0u;
        return 1;
    case 0x800CFD84u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayInfraredOff((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CFC9Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayInfraredOn((uint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CFDB0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_egsDisplaySetupDamage((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CBBD8u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayRegisterHMD((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CADE4u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayMovieMalloc((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CBC7Cu:
        { uint32 value = (uint32)sf_InitGabeDamage(); if (result) *result = value; }
        return 1;
    case 0x800E0C54u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometryINT_VectorGetAngleFromYZPlane((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E1708u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_VectorProjectOnUnitVector((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D9738u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSMathFIX_VectorModulus((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C2694u:
        if (argc < 5u || args == NULL) return -5;
        sf_SetSoundNoteByID((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        if (result) *result = 0u;
        return 1;
    case 0x8008B4E0u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_FriendlyPreparePlayerAndCameraFaceListsBeforeUse((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x8008B564u:
        { uint32 value = (uint32)sf_FriendlyRevertPlayerAndCameraFaceListsAfterUse(); if (result) *result = value; }
        return 1;
    case 0x800D8B7Cu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDeviceCdIsStreaming((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800D8B94u:
        { uint32 value = (uint32)sf_EGSDevicePlatformInit(); if (result) *result = value; }
        return 1;
    case 0x800DA004u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMath_VectorApplyMatrix((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800DEDB4u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_fileSetCdLocation((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800DEE4Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFileAccess((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C2B18u:
        if (argc < 1u || args == NULL) return -1;
        sf_StopAllSoundsInBlockByID((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800C2B48u:
        if (argc < 1u || args == NULL) return -1;
        sf_StopAllSoundsInBlockByNum((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800C2A28u:
        if (argc < 2u || args == NULL) return -2;
        sf_StopSoundByID((sint32)args[0], (sint32)args[1]);
        if (result) *result = 0u;
        return 1;
    case 0x800C2A64u:
        if (argc < 2u || args == NULL) return -2;
        sf_StopSoundByNum((uint32)args[0], (sint32)args[1]);
        if (result) *result = 0u;
        return 1;
    case 0x800C2844u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_GetSoundNoteByID((sint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C28A4u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_GetSoundNoteByNum((uint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C277Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_GetSoundNote((uint32)args[0], (sint16)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C2900u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_StopSound((sint32)args[0], (sint16)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C2B84u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_SoundIsLooping((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800BF088u:
        if (argc < 3u || args == NULL) return -3;
        sf_SoundRegisterVABCompleteCallback((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        if (result) *result = 0u;
        return 1;
    case 0x800BF144u:
        if (argc < 3u || args == NULL) return -3;
        sf_SetXACallbackFunction((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        if (result) *result = 0u;
        return 1;
    case 0x800C7A84u:
        { uint32 value = (uint32)sf_EGSDisplayDeleteAllSprites(); if (result) *result = value; }
        return 1;
    case 0x800CC74Cu:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplaySetFlashlightFrame((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800DE40Cu:
        sf_EGSMemDumpHeap();
        if (result) *result = 0u;
        return 1;
    case 0x800DF430u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSFileSetErrorCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C64C0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_iXAPlayAt((uint8)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C602Cu:
        sf_ContinueXA();
        if (result) *result = 0u;
        return 1;
    case 0x800DF588u:
        sf_checkEndOfStreamCallback();
        if (result) *result = 0u;
        return 1;
    case 0x800DF464u:
        { uint32 value = (uint32)sf_checkStreamReadyCallback(); if (result) *result = value; }
        return 1;
    case 0x800DF600u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFileStreamPlay((sint32)args[0], (sint8)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C5E64u:
        { uint32 value = (uint32)sf_PrepareXA(); if (result) *result = value; }
        return 1;
    case 0x800C5ED4u:
        { uint32 value = (uint32)sf_UnprepareXA(); if (result) *result = value; }
        return 1;
    case 0x800C5FF4u:
        sf_PauseXA();
        if (result) *result = 0u;
        return 1;
    case 0x800C6058u:
        { uint32 value = (uint32)sf_StopXA(); if (result) *result = value; }
        return 1;
    case 0x800CC754u:
        if (argc < 3u || args == NULL) return -3;
        sf_EGSDisplaySetFlashlightParameters((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        if (result) *result = 0u;
        return 1;
    case 0x800CDA74u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayTextOverMovies((sint8)args[0]); if (result) *result = value; }
        return 1;
    case 0x800D7A6Cu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDeviceGraphicsReset((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800D7AACu:
        { uint32 value = (uint32)sf_EGSDeviceControllerInit(); if (result) *result = value; }
        return 1;
    case 0x800BF108u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_ReleaseXA((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800DE4A4u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSMemFree((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800DE3B4u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSMemRegisterVariableOverlayEnd((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800C3A8Cu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_SetStereoMode((sint16)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C3AD0u:
        { uint32 value = (uint32)sf_GetStereoMode(); if (result) *result = value; }
        return 1;
    case 0x800C1A98u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_GetSoundVolByID((sint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C1AF8u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_GetSoundVolByNum((uint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C19D0u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_GetSoundVol((sint32)args[0], (uint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C18E8u:
        if (argc < 5u || args == NULL) return -5;
        sf_SetSoundVolByID((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        if (result) *result = 0u;
        return 1;
    case 0x800C1964u:
        if (argc < 5u || args == NULL) return -5;
        sf_SetSoundVolByNum((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        if (result) *result = 0u;
        return 1;
    case 0x800C214Cu:
        if (argc < 5u || args == NULL) return -5;
        sf_SetSoundPanByID((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        if (result) *result = 0u;
        return 1;
    case 0x800C21C8u:
        if (argc < 5u || args == NULL) return -5;
        sf_SetSoundPanByNum((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        if (result) *result = 0u;
        return 1;
    case 0x800D86C4u:
        { uint32 value = (uint32)sf_EGSDeviceUnhang(); if (result) *result = value; }
        return 1;
    case 0x800E23ECu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_ReverseTransformSegment((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E247Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_TransformLine((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E2508u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_ReverseTransformLine((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E2528u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_TransformRay((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E25B4u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_ReverseTransformRay((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E29B0u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_GetBoxPoints((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C8218u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayDeleteAnim((sint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DC40Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameSetMatrix((uint32)args[0], (uint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800DC0B8u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameSetRotationMatrix((sint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D9580u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSMath_VectorModulus((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CD230u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDisplayHASetCurrentFrame((sint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D769Cu:
        (void)sf_EGSDeviceRender();
        if (result) *result = 0u;
        return 1;
    case 0x800CDB60u:
        (void)sf_EGSDisplayNoSort();
        if (result) *result = 0u;
        return 1;
    case 0x800CB948u:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = sf_EGSDisplayHAStart2(args[0], args[1], args[2], args[3]); if (result) *result = value; }
        return 1;
    case 0x800CB96Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = sf_EGSDisplayHAStart(args[0], args[1], args[2]); if (result) *result = value; }
        return 1;
    case 0x800CC700u:
        sf_EGSFastInitFaceList();
        if (result) *result = 0u;
        return 1;
    case 0x800DBED8u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = sf_EGSFrameRotateLocalYXZ(args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800DBF74u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = sf_EGSFrameSetRotationLocalYXZ(args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800DC6E0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = sf_EGSFrameSetIdentityRotationMatrix(args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800DC708u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = sf_EGSFrameSetIdentityMatrix(args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800E22F0u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_ReverseTransformPoint((sint32)args[0], (sint32)args[1], args[2]); if (result) *result = value; }
        return 1;
    case 0x800E2310u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = sf_EGSGeometry_TransformVector(args[0], args[1], args[2]); if (result) *result = value; }
        return 1;
    case 0x800D86A4u:
        { uint32 value = sf_EGSDeviceControllerStop(); if (result) *result = value; }
        return 1;
    case 0x800C5D68u:
        (void)sf_ResetMIDICallback();
        if (result) *result = 0u;
        return 1;
    case 0x800C2C68u:
        (void)sf_ReverbOff();
        if (result) *result = 0u;
        return 1;
    case 0x800C2C38u:
        (void)sf_ReverbOn();
        if (result) *result = 0u;
        return 1;
    case 0x800CD5D4u:
        if (argc < 4u || args == NULL) return -4;
        sf_EGSDisplayGetLoad((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        if (result) *result = 0u;
        return 1;
    case 0x800DEC48u:
        { uint32 value = (uint32)sf_FileCloseFog(); if (result) *result = value; }
        return 1;
    case 0x800C2F70u:
        { uint32 value = (uint32)sf_NextFreeVAB(); if (result) *result = value; }
        return 1;
    case 0x800C2FF4u:
        { uint32 value = (uint32)sf_NextFreeMIDI(); if (result) *result = value; }
        return 1;
    case 0x800C3074u:
        { uint32 value = (uint32)sf_NextFreeXA(); if (result) *result = value; }
        return 1;
    case 0x800C7AA4u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayAddGLine((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800D8FD4u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSAnimHideDetailDef((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800D9BD8u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMath_VectorScaleByPowerOf2((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800DBEFCu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameRotateParentYXZ((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DBF38u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameRevolveParentYXZ((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DBF98u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameSetRotationParentYXZ((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DC07Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameSetRotationMatrixParent((sint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DC3D0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameSetMatrixParent((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DC99Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameSetPositionParent((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DCA90u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameMoveParent((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E0D54u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometry_VectorGetXZAngleFromXAxis((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E0DD0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometry_VectorGetXYAngleFromYAxis((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E0E4Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometry_VectorGetYZAngleFromZAxis((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E0D90u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometry_VectorGetXYAngleFromXAxis((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E0E0Cu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometry_VectorGetYZAngleFromYAxis((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CB5F8u:
        sf_EGSHAnimationInit();
        if (result) *result = 0u;
        return 1;
    case 0x800CCDA8u:
        sf_InitDamagePolys();
        if (result) *result = 0u;
        return 1;
    case 0x800D0000u:
        sf_InitImages();
        if (result) *result = 0u;
        return 1;
    case 0x800C7AD8u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayDeleteGLine((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C7B20u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayAddSprite((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C7B68u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayDeleteSprite((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C7BB0u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayAddPoly((sint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C7BF8u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayDeletePoly((sint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CC8C0u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayStopTextureAnimation((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CDAF0u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplayFlushCamera((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800D90CCu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSAnimGetTransformedZ((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C7C6Cu:
        if (argc < 8u || args == NULL) return -8;
        { uint32 value = (uint32)sf_EGSDisplayBuildPoly3FT((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7]); if (result) *result = value; }
        return 1;
    case 0x800CCC8Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSAnimGunFlash2((sint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C30ACu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_FindXAByID((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800CB61Cu:
        { uint32 value = (uint32)sf_FindFreeHAnimation(); if (result) *result = value; }
        return 1;
    case 0x800CDB80u:
        sf_EGSDisplayResetOTs();
        if (result) *result = 0u;
        return 1;
    case 0x800BF9E4u:
        if (argc < 1u || args == NULL) return -1;
        sf_ReleaseOneSoundBlock((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800CD588u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSAnimOnScreen((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800E1244u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_VectorToRotationMatrix((uint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800CFA20u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayGetAnimSector((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800E0CC4u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometryFIX_VectorGetAngleFromYZPlane((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E1D18u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSGeometry_FaceGetUnitNormal((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800E0F90u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSGeometryINT_VectorToAngleYX((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DB5ECu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSFrameCreateWithNode((uint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800E0220u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometryINT_GetDistancePointToPoint((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E027Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometryINT_GetXZDistancePoint2Point((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C0A14u:
        if (argc < 4u || args == NULL) return -4;
        sf_PlayMusicUnderscoreVolPanByID((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        if (result) *result = 0u;
        return 1;
    case 0x800C7D28u:
        if (argc < 7u || args == NULL) return -7;
        sf_EGSDisplayBuildPoly4FTrans((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6]);
        if (result) *result = 0u;
        return 1;
    case 0x800E2DD0u:
        if (argc < 5u || args == NULL) return -5;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectPoint2BoundingBox((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]); if (result) *result = value; }
        return 1;
    case 0x800E2E34u:
        if (argc < 5u || args == NULL) return -5;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectXZPoint2BoundingBox((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]); if (result) *result = value; }
        return 1;
    case 0x800C2D4Cu:
        sf_PrepareMovieSound();
        if (result) *result = 0u;
        return 1;
    case 0x800DC610u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSFrameRotationMatrixOrthonormalizeYXZ((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800DC678u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSFrameRotationMatrixOrthonormalize((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800BFBFCu:
        sf_ShutdownSound();
        if (result) *result = 0u;
        return 1;
    case 0x800BF09Cu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_SoundRegisterXA((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C2AA8u:
        if (argc < 1u || args == NULL) return -1;
        sf_StopAllSoundsInBlock((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800C2710u:
        if (argc < 5u || args == NULL) return -5;
        sf_SetSoundNoteByNum((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        if (result) *result = 0u;
        return 1;
    case 0x800DE824u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSCollideGetUntransformedBox((uint32)args[0], (uint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CC878u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSDisplayStartTextureAnimation((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x80091230u:
        if (argc < 1u || args == NULL) return -1;
        sf_iSwitchReactivate((uint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800CB664u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDisplayHAStartUnique((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D8DE8u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSAnimCreateMasterAnim((uint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800C7F34u:
        if (argc < 10u || args == NULL) return -10;
        sf_EGSDisplayBuildPoly4GTrans((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7], (uint32)args[8], (uint32)args[9]);
        if (result) *result = 0u;
        return 1;
    case 0x800E1290u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_RayToMatrix((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E2274u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_TransformPoint((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E2CD8u:
        if (argc < 6u || args == NULL) return -6;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectBoundingBox2BoundingBox((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]); if (result) *result = value; }
        return 1;
    case 0x800E267Cu:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectXZUnrotBox2UnrotBox((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800E279Cu:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectXZPoint2UnrotBox((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800E2D54u:
        if (argc < 6u || args == NULL) return -6;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectXZBoundingBox2BoundingBox((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]); if (result) *result = value; }
        return 1;
    case 0x800D9C10u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMath_VectorScaleDownByPowerOf2((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E2360u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_TransformSegment((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800CFC08u:
        { uint32 value = (uint32)sf_HMDInitOT(); if (result) *result = value; }
        return 1;
    case 0x800C8D98u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDisplaySetupTransformWorldToScreen((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800DF32Cu:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_EGSFileRewind((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800E25D4u:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectUnrotBox2UnrotBox((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800E26F4u:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSGeometry_IsIntersectPoint2UnrotBox((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800DD464u:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSFrameLookAtPoint((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800D8930u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDeviceCounterSetPeriodicCallback((sint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E055Cu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_GetDistancePoint2Plane((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800E060Cu:
        if (argc < 4u || args == NULL) return -4;
        { uint32 value = (uint32)sf_EGSGeometry_GetDistancePointToPlane((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]); if (result) *result = value; }
        return 1;
    case 0x800E130Cu:
        if (argc < 6u || args == NULL) return -6;
        { uint32 value = (uint32)sf_EGSGeometry_ScalarInterpolate((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]); if (result) *result = value; }
        return 1;
    case 0x800E13B8u:
        if (argc < 6u || args == NULL) return -6;
        { uint32 value = (uint32)sf_EGSGeometry_VectorInterpolate((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]); if (result) *result = value; }
        return 1;
    case 0x800DCF64u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameLookAt((uint32)args[0], (uint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800C8328u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDisplayFindSectorWithLight((uint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x8008A3B4u:
        sf_nullsub_9();
        if (result) *result = 0u;
        return 1;
    case 0x8008AD28u:
        sf_nullsub_10();
        if (result) *result = 0u;
        return 1;
    case 0x8008A3BCu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_FriendlyGobjSelectEdgeGroup2((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x8008A3DCu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_FriendlyGobjSelectEdgeGroup3((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x8008A3FCu:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_FriendlyGobjSelectEdgeGroup4((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x8008B3F0u:
        sf_FriendlyGobjCollectGameObjectBoxFaces();
        if (result) *result = 0u;
        return 1;
    case 0x8008B378u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_FriendlyGobjNegateFaceListYs((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x8008B3B4u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_FriendlyGobjUnNegateFaceListYs((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x8008B410u:
        sf_FriendlyGobjCollectEdgesOnScratchpad();
        if (result) *result = 0u;
        return 1;
    case 0x8008BE80u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_SetLockedStringCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x8008BE90u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_SetUseStringCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x8008D624u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_PickupSetKeyCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x8008DE18u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_UseSetBombCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x80090614u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_UseSetLevSpecObjCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x80091220u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_UseSetComputerCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x80091CF8u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_UseSetSwitchCallback((uint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x80093530u:
        { uint32 value = (uint32)sf_SaveIsPlayerVirginal(); if (result) *result = value; }
        return 1;
    case 0x80094DC0u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_ShadowRequestDraw((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800BED04u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_SoundRegisterVABWhole((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CA6ECu:
        sf_DoFadeCallback();
        if (result) *result = 0u;
        return 1;
    case 0x800D7A28u:
        if (argc < 2u || args == NULL) return -2;
        { uint32 value = (uint32)sf_EGSDeviceGraphicsSetResolution((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800D85A8u:
        if (argc < 1u || args == NULL) return -1;
        sf_EGSDeviceVibrateStopInterrupt((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800DB9C0u:
        { uint32 value = (uint32)sf_EGSFrameUpdateNode(); if (result) *result = value; }
        return 1;
    case 0x800DF43Cu:
        sf_sub_800DF43C();
        if (result) *result = 0u;
        return 1;
    case 0x80088244u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_FriendlyGobjRunCollideLoopOnScratchpad((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x8008B44Cu:
        if (argc < 1u || args == NULL) return -1;
        sf_FriendlyGobjQueryAndSnapToFloor((sint32)args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800CA750u:
        sf_EGSDisplayFadeClear();
        if (result) *result = 0u;
        return 1;
    case 0x800D0028u:
        if (argc < 1u || args == NULL) return -1;
        { uint32 value = (uint32)sf_sub_800D0028((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800C6264u:
        sf_ResetXARequestQueue();
        if (result) *result = 0u;
        return 1;
    case 0x800DEAE8u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSCollideGetTransformedBox((sint32)args[0], (sint32)args[1], (uint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x80089624u:
        if (argc < 5u || args == NULL) return -3;
        { uint32 value = (uint32)sf_iFriendlySolveForYOn2dLine((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]); if (result) *result = value; }
        return 1;
    case 0x800C8C8Cu:
        if (argc < 2u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDisplaySetupTransformLocalToScreen((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800CC678u:
        if (argc < 2u || args == NULL) return -3;
        sf_EGSFaceListInit((sint32)args[0], (sint16)args[1]);
        if (result) *result = 0u;
        return 1;
    case 0x800CCC08u:
        if (argc < 3u || args == NULL) return -3;
        sf_EGSAnimGunFlash(args[0], (sint32)args[1], args[2]);
        if (result) *result = 0u;
        return 1;
    case 0x800CD1ECu:
        if (argc < 1u || args == NULL) return -3;
        sf_EGSDisplayRemoveDamage(args[0]);
        if (result) *result = 0u;
        return 1;
    case 0x800CDE04u:
        if (argc < 2u || args == NULL) return -3;
        { uint32 value = (uint32)sf_FuzzyXZDistancePoint2Point(args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800D0DA8u:
        if (argc < 1u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDisplayAnimateHMD(args[0]); if (result) *result = value; }
        return 1;
    case 0x800D1910u:
        if (argc < 3u || args == NULL) return -3;
        sf_EGSDisplaySetGTEAmbient((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        if (result) *result = 0u;
        return 1;
    case 0x800D77A0u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDeviceGraphicsInit(args[0], args[1], args[2]); if (result) *result = value; }
        return 1;
    case 0x800D7854u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDeviceGraphicsReInit((sint32)args[0], (sint32)args[1], (sint32)args[2]); if (result) *result = value; }
        return 1;
    case 0x800D7930u:
        if (argc < 1u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSDeviceGraphicsClearScreen(args[0]); if (result) *result = value; }
        return 1;
    case 0x800D8ED0u:
        if (argc < 2u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSAnimInitBox(args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800D97D4u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSMathINT_VectorScaleToLength(args[0], (sint32)args[1], args[2]); if (result) *result = value; }
        return 1;
    case 0x800DB41Cu:
        if (argc < 1u || args == NULL) return -3;
        { uint32 value = (uint32)sf_iEGSFrameUpdateHierarchyAbove(args[0]); if (result) *result = value; }
        return 1;
    case 0x800DB558u:
        if (argc < 2u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameCreate((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800DB648u:
        if (argc < 2u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameCreateNode((sint32)args[0], (sint32)args[1]); if (result) *result = value; }
        return 1;
    case 0x800DCEDCu:
        if (argc < 5u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSFrameSetLocalAxes((sint32)args[0], args[1], args[2], args[3], args[4]); if (result) *result = value; }
        return 1;
    case 0x800DDF84u:
        if (argc < 1u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSTextureLoad((sint32)args[0]); if (result) *result = value; }
        return 1;
    case 0x800E02DCu:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_GetFuzzyXZDistancePoint2Point(args[0], args[1], args[2]); if (result) *result = value; }
        return 1;
    case 0x800E0E88u:
        if (argc < 2u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_RotationMatrixToAngleYXZ(args[0], args[1]); if (result) *result = value; }
        return 1;
    case 0x800E1650u:
        if (argc < 3u || args == NULL) return -3;
        { uint32 value = (uint32)sf_EGSGeometry_PointProjectOnPlane(args[0], args[1], args[2]); if (result) *result = value; }
        return 1;
    case 0x800CDD04u:
        if (argc < 1u || args == NULL) return -3;
        (void)sf_BillboardAnimate(args[0]);
        if (result) *result = 0u;
        return 1;
#endif
    default:
        return 0;
    }
}
