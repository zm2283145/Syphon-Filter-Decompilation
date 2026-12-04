/* Host storage for main-a retail globals; PS1 builds bind originals by address. */
#include "sf/main_a_retail.h"

int16_t gMoveRequestCount;
int16_t SfCameraInitHalfword;
uint32_t sf_lower_damage_destroy_hook_word;
int16_t gLevelSpecificNpcID;
int16_t gLevelSpecificNpcID2;
int32_t npcList[64];
uint8_t gCobjDummySector_Gobj[64];
uint8_t SfDamageInitByte_801167E4;
uint8_t SfDamageInitByte_801167E0;
int16_t SfRadarNpcIds[8];
int32_t SfRadarNpcWords[8];
int32_t gPhysicsGravityAcceleration[3];
uint8_t SfWeaponNextIDTable[28];
uint8_t SfWeaponPreviousIDTable[28];
uint32_t gCameraOriginalMatrices[16];
int32_t gCameraOriginalProjections[2];
int16_t gVramHogCount;
uint8_t gTexturePageMap[16][32];
const char SfTerrainSourceFile[28] = "s/terrain.c";
uint8_t SfTargetAcquireNonePending;
uint8_t *levelLoadHeader;
char *gLevelNames[32];
char SfSOLMovieFormat[8];
const char SfPathSourceFile[12] = "s/path.c";
SfAddress SfCameraShakeList[1];
uint8_t SfCameraShakeTable[340];
int32_t SfGrenadeLauncherLight[12];
int32_t SfParticleEmitterEnd[4];
int32_t SfParticleEmitterLineSlope;
int32_t gSHCount;
uint8_t gSHArray[500];
int32_t mSystemStateDepth;
int32_t mSystemStateStack[10];
const char SfSystemSourceFile[12] = "s/system.c";
int32_t SfSysExeTickQueue[48];
const char SfGameSourceFile[12] = "s/game.c";
int16_t getNPCIndex;
#ifdef SF_HOST_TEST
/* Keep the former exported names bound to the same host storage. */
#undef SfSHRequestList
#undef SfNpcListIndex
#undef gInterfaceCurrentModeWord
#if defined(_MSC_VER) && defined(_M_IX86)
#pragma comment(linker, "/export:gInterfaceCurrentModeWord=_gInterfaceCurrentMode,DATA")
#pragma comment(linker, "/export:SfNpcListIndex=_getNPCIndex,DATA")
#pragma comment(linker, "/export:SfSHRequestList=_gSHArray,DATA")
#elif defined(_MSC_VER)
#pragma comment(linker, "/export:gInterfaceCurrentModeWord=gInterfaceCurrentMode,DATA")
#pragma comment(linker, "/export:SfNpcListIndex=getNPCIndex,DATA")
#pragma comment(linker, "/export:SfSHRequestList=gSHArray,DATA")
#elif defined(__ELF__) && defined(__GNUC__)
extern int32_t gInterfaceCurrentModeWord __attribute__((alias("gInterfaceCurrentMode")));
extern int16_t SfNpcListIndex __attribute__((alias("getNPCIndex")));
extern uint8_t SfSHRequestList[500] __attribute__((alias("gSHArray")));
#endif
#endif
int32_t losWindowCount;
int16_t losEndPointZ;
int32_t losWindowArray[6];
int32_t gSectorsPerBlock;
uint8_t gUsePCFiles;
int16_t mTargetCursorPosition[4];
uint32_t SfTargetCursorPolys[216];
int32_t SfTargetCursorActive;
int32_t gTerrSectorCount;
uint8_t mShootReqFlag;
int32_t gExploShakeVector[4];
int32_t gExploDir[4];
uint8_t mSniperCameraIsActive;
int16_t SfSniperViewFlagA;
int16_t SfSniperViewFlagB;
int32_t gNpcAllOnRadarFlag;
uint32_t SfWeaponPickupList[30];
uint8_t SfWeaponPickupFrames[1080];
uint8_t *SfWeaponPickupInfo[30];
int32_t SfWeaponPickupDefaultData;
uint32_t SfRadarFramePolys[2][9];
uint32_t SfRadarBlipPolys[2][9];
uint32_t SfRadarCenterPoly[9];
uint32_t SfRadarLinePolys[5][6];
uint16_t SfStreamFlags;
uint8_t * groupUpdateList;
int16_t groupUpdateListIndex;
int16_t numActiveGroups;
int16_t particleTaserState;
SfClearRect mVramSwapRect;
uint32_t SfRadarNpcBlipPolys[6][9];
uint32_t SfRadarNpcArrowPolys[6][12];
uint32_t SfRadarPlayerPoly[9];
uint32_t SfInterfaceChasePoly[9];
uint32_t exeTickTimerList;
uint16_t SfParticleDefaultFloor;
uint8_t *mCobjInfoUnusedList;
uint8_t mCobjInfoAllocation[2300];
uint8_t gCobjDummySector_RotBox[64];
int16_t pointActionMoveMode;
int16_t SfNpcStrafeGobjId;
int32_t SfCountdownBlink;
uint8_t SfCountdownColorA[3];
uint8_t SfCountdownColorB[3];
uint8_t gSniperView[4];
uint8_t SfSniperCamMode[264];
uint8_t SfSniperCamParams[16];
int32_t SfSniperViewFov;
int32_t SfSniperViewFovTarget;
int32_t rightHitMinCos;
int32_t leftHitMinCos;
int32_t frontHitMinCos;
int32_t backHitMinCos;
uint8_t mWhichBoneIsHitInit;
int32_t mBoneHitTorso[4];
int32_t mBoneHitRight[4];
int32_t mBoneHitLeft[4];
int32_t mBoneHitFrontBack[4];
int32_t SfWeaponGetTipM[8];
uint8_t *SfTracerGroup;
uint8_t SfDamagePacketList[512];
int32_t SfNpcFaceDelta[4];
int32_t losAnimFace[8];
uint8_t losRay[32];
uint8_t *SfFireLightGroup;
uint8_t *SfPrevFireLightGroup;
int16_t SfFireLightScale;
uint8_t SfFireLightFader;
uint8_t SfFireLightBlastMark;
uint8_t SfFireLight[48];
int32_t SfFireLightPos[4];
int32_t gObjectiveAddedMsg;
uint16_t SfWeaponRoundsStringId;
uint8_t SfDemoWindowId;
int16_t SfQueuedXaFieldB0;
int16_t SfQueuedXaFieldB2;
int16_t SfQueuedXaFieldB4;
void *losBlocker;
void (*drawFunc[5])(void *);
void (*updateFunc[9])(void *);
void * SfLevelEOLCallback;
void * SfLevelObjectiveInstructionsCallback;
void * gObjectMovieDoneCallback;
void * SfObjectQuipObjectCallback;
void * SfObjectSpecialObjectCallback;
void * SfObjectSpecialAmbientCallback;
uint8_t *SfMovementInitWord;
int32_t SfNpcDebugNoDamageFlag;
uint8_t SfSoundExciteShootByte;
SfOffset4 SfVelocityResetTemplate;
int32_t SfGameCameraAction;
void * SfInterfaceAddLevelSpecificNPCCallback;
void * SfWeaponFiredCallback;
void * SfWeaponTaserHitNpcCallback;
void * SfDamageDamagedCallback;
void * SfObjectCallback_80115E60;
void * SfObjectCallback_80115E64;
uint8_t SfJoystickFlightControls;
uint8_t SfJoystickDeactivated;
int32_t mCollisionFakeFacePool;
int32_t SfParticleAngle0;
int32_t SfParticleAngle1;
int32_t SfParticleAngle2;
int8_t SfSoundMasterVolume[16];
uint8_t gWeaponInfo[32];
uint32_t gSniperModeWords[1];
uint32_t SfParticleLife;
uint32_t SfParticleColor;
uint32_t SfParticleColorAux;
uint8_t SfTextWindows[140];
uint32_t gCameraWords[1];
SfLevelObjectRecord76 * gameObjectsInfo;
int32_t gLevelGameObjCount;
uint8_t gSniperCamView[4];
int32_t SfLOSOverride[4];
int32_t SfParticleGroupCount;
uint8_t * group;
int32_t SfParticleEmitterMaskFlag;
int32_t SfParticleEmitterMask[4];
int32_t SfParticleEmitterOrigin[4];
uint32_t gameObjectsInfoWords[1];
uint32_t losSortedCount[1];
uint8_t *losHitsSorted[64];
uint8_t SfSniperData[128];
int32_t gLevelGameObjCountWords[1];
int32_t gSniperBonesHit;
int32_t mBombPosition[4];
uint32_t gameObjectsModelInfoWords[1];
SfLevelModelRecord20 * gameObjectsModelInfo;
uint8_t gAddingObjectiveViaQuip;
uint8_t gTerrainStreamPause;
int32_t gSystemStateWords[1];
void * gStreamReqListRun;
void * gStreamReqListPause;
uint16_t SfCountdownTextId;
int32_t SfCountdownTimer;
uint8_t mFaceCollisionSectors[256];
int32_t SfCountdownPaused;
uint8_t SfAnimateRecoilTable[96 * 16];
SfHogHandleView4 * gHanHogFile;
SfHogHandleView4 * gHanLvlHogFile;
void * gInterfaceWindow;
SfSpriteRecord44 * SfDirectionSprites;
SfSpriteRecord44 * SfDirectionSpritesExtra;
void * gHogHeader;
int32_t gHogPos;
uint8_t SfInterfaceChasePointer[56];
int16_t gSysInfo;
char *gUseMsgs[32];
char * gBodyArmorHitMsg;
int32_t SfCountdownStartA;
int32_t SfCountdownStartB;
int32_t SfCountdownStartC;
int32_t gInterfaceCurrentMode[1];
int32_t SfScriptCamBusy;
uint8_t SfSysMessageQueue[4 + 28 * 32];
uint32_t SfMoveRequests[64];
int32_t gPlayerOffset;
uint32_t gExeTick;
uint8_t * gObjPlayer;
uint8_t mPMI[13 * 32];
int32_t gCASJoystickGobjID;
int32_t gSystemState;
int32_t SfPlayerWeaponValue;
uint8_t SfParticlePool[104 * 64];
int32_t SfViralRadarOn;
uint32_t mBombPoly[8];
uint8_t * gLevData;
uint32_t SfScrimState[3];
int32_t SfCountdownStep;
int32_t SfCountdownCallback;
int32_t SfCountdownState;
char SfCountdownText[16];
char *gCountdownFmt[1];
uint8_t SfBulletHoleDamage[16];
uint8_t SfInterfaceAnimating;
int32_t SfInterfaceMode;
uint32_t SfInterfaceAnimators[7];
uint32_t SfCASPendingList;
uint8_t SfCASNotifyData[16];
uint8_t sf_lower_radar_enabled_byte;
int32_t gPlayerOffsetWords[1];
uint8_t gActionInfo[16];
uint8_t gCASAnimInfo[16];
int32_t SfSongHandles[16];
int32_t mLosOverride[4];
int32_t gParticleSmokeSize;
uint8_t NPCActionData[12 * 64];
uint8_t *gTerrSector;
uint8_t *gTerrainCache;
int32_t gNumTerrainDataBlocks;
int32_t gTUTime;
int32_t gTerrainCacheInactiveBlocks;
int32_t gTerrainCacheFreeBlocks;
uint32_t mCASGobjList[1];
int16_t mCASDelayGobjID;
uint32_t mCASDelayTime;
uint32_t mCASDelayStartTime;
uint32_t gSystemTick[1];
uint8_t gPlayerRadioFlag;
uint8_t SfConfirmOrdersXAList[4];
uint8_t SfFailMissionXAList[4];
uint8_t * pathInfo;
int32_t pcPos[4];
int32_t grenadePos[4];
uint8_t gSysHaltState;
uint8_t SfMovieStatus;
char tcOverlay[28];
uint32_t gCurrentStreamReq;
const char SfStreamSourceFile[44] = "s/stream.c";
int16_t gGabeSector;
uint8_t * objActivationList;
int32_t SfSoundExciteChaseLevel;
int32_t SfSoundExciteSongChannel;
int32_t SfSoundExciteSongId;
uint8_t SfSoundExciteRequest;
uint8_t * gSectorMap;
uint8_t * generatorActivationList;
int32_t gCurrentWeapon[1];
uint32_t sf_draft_call(uint32_t target, uint32_t argc, const uint32_t *args);
void GENObjInit(void *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    (void)sf_draft_call(0x8014F6D0u, 1u, args);
}
void GENObjInit(void *gobj);
uint32_t gWeaponsAvailable[2];
uint16_t gWeaponState[32][2];
uint8_t SfSoundStereoFlag;
uint32_t sf_draft_call(uint32_t target, uint32_t argc, const uint32_t *args);
void TitleSaveScreen(void)
{
    (void)sf_draft_call(0x8014A430u, 0u, 0);
}
void TitleSaveScreen(void);
uint32_t mNextTickAllowMsgIncompleteObjectives;
int16_t SfHealthMeterRect[4];
int16_t SfHealthMeterClut[256];
uint32_t gTextureCache;
uint8_t gVRAMMap[528 * 16];
uint8_t SfOverlayLoadBase[4];
uint16_t mUseInfo;
int16_t SfUseInfoTarget[1];
int16_t gNullSequence[12];
uint32_t sf_draft_call(uint32_t target, uint32_t argc, const uint32_t *args);
void StringReplaceContactMeiXingMsg(int32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x8008BCACu, 1u, args);
}
uint32_t iTextRemoveWindow(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (uint32_t)(uintptr_t)sf_draft_call(0x80084B58u, 1u, args);
}
void doShootingLogic(void * a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x8005AE20u, 2u, args);
}
void SetMasterVolume(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x800C3814u, 2u, args);
}
void FriendlyInit(void)
{
    (void)sf_draft_call(0x80087B10u, 0u, 0);
}
void ParticleHitSnow(void * a0, void * a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x80050ED8u, 3u, args);
}
void TextRemoveString(int32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x80086018u, 1u, args);
}
int32_t JoystickGobjIsInPureStrafe(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x8003559Cu, 1u, args);
}
void GobjLOSLoop(void * a0, int32_t a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x80077FD8u, 3u, args);
}
void SysPostMessage(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7)
{
    uint32_t args[8];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    args[5] = (uint32_t)(uintptr_t)a5;
    args[6] = (uint32_t)(uintptr_t)a6;
    args[7] = (uint32_t)(uintptr_t)a7;
    (void)sf_draft_call(0x80015364u, 8u, args);
}
int32_t EGSMath_VectorModulus(void * a0, int32_t * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x800D9580u, 2u, args);
}
void ParticleHitWall(void * a0, void * a1, void * a2, uint32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x80050D1Cu, 4u, args);
}
int32_t SfAnimateGobjRecoilSlot(void * a0, uint8_t * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x8007E6CCu, 2u, args);
}
uint8_t * ParticleSparkShower(void * a0, void * a1, void * a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    return (uint8_t *)(uintptr_t)sf_draft_call(0x8005123Cu, 3u, args);
}
int32_t NPCPointIQ(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x80059574u, 1u, args);
}
int32_t CdPosToInt(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x800EDB24u, 1u, args);
}
int32_t _LOSPoint2Point(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x8003A3C8u, 1u, args);
}
void TextAddMarker(int32_t a0, void * a1, int32_t a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x80085EB0u, 4u, args);
}
void EGSMiscMemcpy(void * a0, void * a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x800C6E48u, 3u, args);
}
void SfGameSysProcessMoveRequest(uint32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x80016DA0u, 1u, args);
}
void SniperSetMode(int32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x8002FA48u, 1u, args);
}
void ParticleFree(void * a0, void * a1, int32_t a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x8004BEDCu, 4u, args);
}
int32_t GSDeleteAnim(uint32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x80081E20u, 1u, args);
}
int32_t TextAddPersistentString(void * a0, void * a1, int32_t a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    return (int32_t)(uintptr_t)sf_draft_call(0x80085E04u, 4u, args);
}
void TextSetStringJustification(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x80086254u, 2u, args);
}
void EGSDisplayRegisterDamage(void * a0, void * a1, void * a2, void * a3, void * a4)
{
    uint32_t args[5];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    (void)sf_draft_call(0x800CCDD0u, 5u, args);
}
void SfInterfaceUpdate(void)
{
    (void)sf_draft_call(0x8003DB64u, 0u, 0);
}
void SfCASApply_800297A8(void * a0, void * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x800297A8u, 2u, args);
}
void SfCASFinish_80029CC4(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x80029CC4u, 1u, args);
}
void SfCASNotify_80029924(void * a0, void * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x80029924u, 2u, args);
}
int32_t EGSMathFIXDiv(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x800C6D90u, 2u, args);
}
void CASInit(int32_t a0, void * a1, void * a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x800288BCu, 4u, args);
}
void iSndCalcVolPan(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int16_t * a4, int16_t * a5)
{
    uint32_t args[6];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    args[5] = (uint32_t)(uintptr_t)a5;
    (void)sf_draft_call(0x8006B90Cu, 6u, args);
}
void SetSoundPan(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4)
{
    uint32_t args[5];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    (void)sf_draft_call(0x800C1CE0u, 5u, args);
}
void SetSoundVol(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4)
{
    uint32_t args[5];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    (void)sf_draft_call(0x800C12E4u, 5u, args);
}
void ObjectSetLightState(void * a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x8002BA08u, 2u, args);
}
int32_t rand(void)
{
    return (int32_t)(uintptr_t)sf_draft_call(0x800EC8F4u, 0u, 0);
}
void * iParticleExplosion(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6)
{
    uint32_t args[7];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    args[5] = (uint32_t)(uintptr_t)a5;
    args[6] = (uint32_t)(uintptr_t)a6;
    return (void *)(uintptr_t)sf_draft_call(0x8004F378u, 7u, args);
}
void SysStopXA(void)
{
    (void)sf_draft_call(0x8006C7CCu, 0u, 0);
}
void SysSoundPlayRandXA(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x8006CB54u, 1u, args);
}
int32_t SysPlaySong(int32_t a0, int32_t a1, void * a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    return (int32_t)sf_draft_call(0x8006BC98u, 4u, args);
}
void EGSDebugAssert(int32_t a0, int32_t a1, const char * a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x800DDC34u, 4u, args);
}
uint32_t * StreamRequest(uint32_t a0, int32_t a1, uint32_t a2, int32_t a3, void * a4, uint32_t a5)
{
    uint32_t args[6];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    args[5] = (uint32_t)(uintptr_t)a5;
    return (uint32_t *)(uintptr_t)sf_draft_call(0x800823B0u, 6u, args);
}
void FlushSectorFromCache(int32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x80081E80u, 1u, args);
}
void WeaponAddAmmo(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x80045554u, 2u, args);
}
void WeaponSelect(void * a0, int32_t a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x80045E24u, 3u, args);
}
void SetStereoMode(int32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x800C3A8Cu, 1u, args);
}
uint32_t TextStatusMessage(const char * a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return sf_draft_call(0x80085D04u, 2u, args);
}
void SysSoundQueueXA(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x8006C9D4u, 2u, args);
}
void SysSoundPlayQueuedXA(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x8006CA74u, 2u, args);
}
uint16_t StringContactMeiXingMsg(void)
{
    return (uint16_t)(uintptr_t)sf_draft_call(0x8008BBCCu, 0u, 0);
}
void SysLoadOverlay(const char * a0, void * a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x80015A00u, 3u, args);
}
void ParticleTracer(uint8_t * a0, int32_t * a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x8004E1F0u, 3u, args);
}
uint8_t * iDamagePacketAlloc(void)
{
    return (uint8_t *)(uintptr_t)sf_draft_call(0x800671ACu, 0u, 0);
}
int32_t ParticleDamageDelay(int32_t a0, int32_t * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x8004CD24u, 2u, args);
}
void iDamageShowParticle(int32_t a0, int32_t a1, int32_t a2, int32_t * a3, int32_t * a4)
{
    uint32_t args[5];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    (void)sf_draft_call(0x8006784Cu, 5u, args);
}
void iTextDeleteString(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x80087660u, 1u, args);
}

/* Host call boundaries for the movement update callees (SIPHON.MAP iMovementUpdate*, AnimateProcess). */
int32_t sub_800498B4(void)
{
    return (int32_t)sf_draft_call(0x800498B4u, 0u, 0);
}
void sub_80049B24(void)
{
    (void)sf_draft_call(0x80049B24u, 0u, 0);
}
int32_t sub_80049DCC(void)
{
    return (int32_t)sf_draft_call(0x80049DCCu, 0u, 0);
}
void sub_80049E1C(void)
{
    (void)sf_draft_call(0x80049E1Cu, 0u, 0);
}
int32_t sub_8007E314(uint8_t mode)
{
    uint32_t args[1];
    args[0] = (uint32_t)mode;
    return (int32_t)sf_draft_call(0x8007E314u, 1u, args);
}
int32_t npcRequestKneel(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    return (int32_t)sf_draft_call(0x80058FC0u, 1u, args);
}
int32_t npcRequestKneelRelease(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    return (int32_t)sf_draft_call(0x80059108u, 1u, args);
}
void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type)
{
    uint32_t args[5];
    args[0] = (uint32_t)attacker;
    args[1] = (uint32_t)damage;
    args[2] = (uint32_t)id;
    args[3] = (uint32_t)kind;
    args[4] = (uint32_t)type;
    (void)sf_draft_call(0x80069CB0u, 5u, args);
}
void TargetAcquire(void *gobj, int32_t mode)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)mode;
    (void)sf_draft_call(0x8003320Cu, 2u, args);
}
int sf_host_sprintf_s(char *out, const char *format, const char *text)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)out;
    args[1] = (uint32_t)(uintptr_t)format;
    args[2] = (uint32_t)(uintptr_t)text;
    return (int)sf_draft_call(0x800EC924u, 3u, args);
}
void SysPlayMovie(void *request)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)request;
    (void)sf_draft_call(0x80016568u, 1u, args);
}
int32_t PathHandleEx(void *gobj, int32_t speed, int32_t mode, int32_t direction, int32_t first, int32_t last, uint8_t *reached)
{
    uint32_t args[7];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)speed;
    args[2] = (uint32_t)mode;
    args[3] = (uint32_t)direction;
    args[4] = (uint32_t)first;
    args[5] = (uint32_t)last;
    args[6] = (uint32_t)(uintptr_t)reached;
    return (int32_t)sf_draft_call(0x80022D10u, 7u, args);
}
void MovementCharacterRelative(int16_t id, void *arg)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)(uintptr_t)arg;
    (void)sf_draft_call(0x8004AC64u, 2u, args);
}
void MovementWorldRelative(int16_t id, void *arg)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)(uintptr_t)arg;
    (void)sf_draft_call(0x8004B57Cu, 2u, args);
}
int32_t rsin(int32_t angle)
{
    uint32_t args[1];
    args[0] = (uint32_t)angle;
    return (int32_t)sf_draft_call(0x800EA3A4u, 1u, args);
}
int sf_host_printf_s(const char *format, const char *text)
{
    (void)format;
    (void)text;
    return 0;
}
void SfCobjAddGobjToList(void *entry, void *list)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)entry;
    args[1] = (uint32_t)(uintptr_t)list;
    (void)sf_draft_call(0x80073B78u, 2u, args);
}
void SfCobjRemoveGobjFromList(void *gobj, void *list)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)(uintptr_t)list;
    (void)sf_draft_call(0x80073C44u, 2u, args);
}
void NPCInitSlot(uint8_t *gobj, int32_t slot)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)slot;
    (void)sf_draft_call(0x800654F4u, 2u, args);
}
uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags)
{
    uint32_t args[2];
    args[0] = (uint32_t)count;
    args[1] = (uint32_t)flags;
    return (uint8_t *)(uintptr_t)sf_draft_call(0x8004C0E8u, 2u, args);
}
void ParticleStart(uint8_t *particle, int32_t count)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)particle;
    args[1] = (uint32_t)count;
    (void)sf_draft_call(0x8004C7B0u, 2u, args);
}
void sub_80048B0C(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    (void)sf_draft_call(0x80048B0Cu, 1u, args);
}
int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)first;
    args[2] = (uint32_t)second;
    return (int32_t)sf_draft_call(0x80048F3Cu, 3u, args);
}
void SfSysStateApply(int32_t state, int32_t push)
{
    uint32_t args[2];
    args[0] = (uint32_t)state;
    args[1] = (uint32_t)push;
    (void)sf_draft_call(0x80015E80u, 2u, args);
}
int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)enabled;
    args[1] = (uint32_t)mode;
    args[2] = (uint32_t)(uintptr_t)position;
    args[3] = (uint32_t)extra;
    return (int32_t)sf_draft_call(0x80020990u, 4u, args);
}
int32_t SfCameraAccessInfo(int32_t frame, uint8_t *info, int32_t access, uint8_t *current)
{
    uint32_t args[4];
    args[0] = (uint32_t)frame;
    args[1] = (uint32_t)(uintptr_t)info;
    args[2] = (uint32_t)access;
    args[3] = (uint32_t)(uintptr_t)current;
    return (int32_t)sf_draft_call(0x80019768u, 4u, args);
}
void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)npc;
    args[1] = (uint32_t)level;
    args[2] = (uint32_t)mode;
    args[3] = (uint32_t)force;
    (void)sf_draft_call(0x80059FCCu, 4u, args);
}
void TerrainStreamCallback(uint8_t *request)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)request;
    (void)sf_draft_call(0x80080758u, 1u, args);
}
void SfGameCameraModeConfigure(SfAddress context, int32_t kind, int32_t a2, int32_t a3, SfVector3 *position, int32_t a5, int32_t option)
{
    uint32_t args[7];
    args[0] = (uint32_t)context;
    args[1] = (uint32_t)kind;
    args[2] = (uint32_t)a2;
    args[3] = (uint32_t)a3;
    args[4] = (uint32_t)(uintptr_t)position;
    args[5] = (uint32_t)a5;
    args[6] = (uint32_t)option;
    (void)sf_draft_call(0x8001D29Cu, 7u, args);
}
void EGSDisplayFromLetterbox(void (*callback)(void))
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)callback;
    (void)sf_draft_call(0x800CD9F4u, 1u, args);
}
void EGSDisplayToLetterbox(void (*callback)(void))
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)callback;
    (void)sf_draft_call(0x800CDA34u, 1u, args);
}
void iWeaponShootCB(void)
{
    (void)sf_draft_call(0x80025C04u, 0u, NULL);
}
void ParticleExplosion(int32_t particle_group, int32_t *position, int32_t *direction, int32_t radius, int32_t count)
{
    uint32_t args[5];
    args[0] = (uint32_t)particle_group;
    args[1] = (uint32_t)(uintptr_t)position;
    args[2] = (uint32_t)(uintptr_t)direction;
    args[3] = (uint32_t)radius;
    args[4] = (uint32_t)count;
    (void)sf_draft_call(0x8004F6DCu, 5u, args);
}
void CollisionGobjReleaseModeGrabCAS(int16_t id, int32_t message)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)message;
    (void)sf_draft_call(0x8006F854u, 2u, args);
}
void SniperCheckLOS(void *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    (void)sf_draft_call(0x8002FF6Cu, 1u, args);
}
void InterfaceAddNPC(int32_t index)
{
    uint32_t args[1];
    args[0] = (uint32_t)index;
    (void)sf_draft_call(0x8003D000u, 1u, args);
}
void WeaponDrop(void *weapon, int32_t mode)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)weapon;
    args[1] = (uint32_t)mode;
    (void)sf_draft_call(0x80045F84u, 2u, args);
}
void JoystickGobjTeleport(void *gobj, int32_t *position, void *orientation, int32_t flags)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)(uintptr_t)position;
    args[2] = (uint32_t)(uintptr_t)orientation;
    args[3] = (uint32_t)flags;
    (void)sf_draft_call(0x80039600u, 4u, args);
}
void TerrainUpdateActivation(int32_t flag)
{
    uint32_t args[1];
    args[0] = (uint32_t)flag;
    (void)sf_draft_call(0x80080930u, 1u, args);
}
void sub_80075E80(void)
{
    (void)sf_draft_call(0x80075E80u, 0u, NULL);
}
void sub_80082724(void)
{
    (void)sf_draft_call(0x80082724u, 0u, NULL);
}
void LOSSortHits(void)
{
    (void)sf_draft_call(0x80078DF4u, 0u, NULL);
}
void MovementAddGobj(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    (void)sf_draft_call(0x800489F8u, 1u, args);
}
void sub_8004A55C(uint8_t *gobj, uint8_t *cm)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)(uintptr_t)cm;
    (void)sf_draft_call(0x8004A55Cu, 2u, args);
}
void CheckStreamRequests(int32_t wait)
{
    uint32_t args[1];
    args[0] = (uint32_t)wait;
    (void)sf_draft_call(0x8008294Cu, 1u, args);
}
void EGSDisplayHASetCurrentFrame(void * a0, int32_t a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x800CD230u, 3u, args);
}
void EGSFrameUpdateHierarchy(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x800C777Cu, 1u, args);
}
void NPCNavigateActionPath(uint8_t *obj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)obj;
    (void)sf_draft_call(0x8005C2ACu, 1u, args);
}
int32_t TextReplaceString(uint16_t id, char *text)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)(uintptr_t)text;
    return (int32_t)sf_draft_call(0x80086EA0u, 2u, args);
}
void EGSDisplayTransformWorldToScreen(void *world, void *screen)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)world;
    args[1] = (uint32_t)(uintptr_t)screen;
    (void)sf_draft_call(0x800C6EACu, 2u, args);
}
void DamageGobjCAS2(int32_t target, int32_t owner, int32_t type, int32_t part, int32_t damage, int32_t flag, void *pos, void *dir)
{
    uint32_t args[8];
    args[0] = (uint32_t)target;
    args[1] = (uint32_t)owner;
    args[2] = (uint32_t)type;
    args[3] = (uint32_t)part;
    args[4] = (uint32_t)damage;
    args[5] = (uint32_t)flag;
    args[6] = (uint32_t)(uintptr_t)pos;
    args[7] = (uint32_t)(uintptr_t)dir;
    (void)sf_draft_call(0x80068770u, 8u, args);
}
void InitBxv2(void *box, uint8_t *faces, int32_t damage, uint32_t flags)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)box;
    args[1] = (uint32_t)(uintptr_t)faces;
    args[2] = (uint32_t)damage;
    args[3] = flags;
    (void)sf_draft_call(0x80076630u, 4u, args);
}
void LOSSetupGTE(uint8_t *frame)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)frame;
    (void)sf_draft_call(0x80077BFCu, 1u, args);
}
int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)box;
    args[1] = (uint32_t)dist;
    args[2] = (uint32_t)(uintptr_t)out;
    args[3] = (uint32_t)(uintptr_t)result;
    return (int32_t)sf_draft_call(0x80077278u, 4u, args);
}

uint8_t sub_8008B164(uint8_t *gobj, int32_t a, int32_t b)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)a;
    args[2] = (uint32_t)b;
    return (uint8_t)sf_draft_call(0x8008B164u, 3u, args);
}

void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b)
{
    uint32_t args[4];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)r;
    args[2] = (uint32_t)g;
    args[3] = (uint32_t)b;
    (void)sf_draft_call(0x80086E44u, 4u, args);
}
void iMovementGobjUpdateExtendedBodyInfo(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    (void)sf_draft_call(0x80048D58u, 1u, args);
}
uint8_t CameraInit(uint8_t *cam, uint8_t *camera, SfOffset4 *position, SfOffset4 *angle, int32_t fov, void *view, uint8_t priority, int32_t a7, uint8_t *mode, uint8_t *params, uint8_t activate, uint8_t display)
{
    uint32_t args[12];
    args[0] = (uint32_t)(uintptr_t)cam;
    args[1] = (uint32_t)(uintptr_t)camera;
    args[2] = (uint32_t)(uintptr_t)position;
    args[3] = (uint32_t)(uintptr_t)angle;
    args[4] = (uint32_t)fov;
    args[5] = (uint32_t)(uintptr_t)view;
    args[6] = (uint32_t)priority;
    args[7] = (uint32_t)a7;
    args[8] = (uint32_t)(uintptr_t)mode;
    args[9] = (uint32_t)(uintptr_t)params;
    args[10] = (uint32_t)activate;
    args[11] = (uint32_t)display;
    return (uint8_t)sf_draft_call(0x80018014u, 12u, args);
}
int32_t rcos(int32_t angle)
{
    uint32_t args[1];
    args[0] = (uint32_t)angle;
    return (int32_t)sf_draft_call(0x800EA474u, 1u, args);
}
void MovementGobjInitCAS(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f)
{
    uint32_t args[7];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)a;
    args[2] = (uint32_t)b;
    args[3] = (uint32_t)c;
    args[4] = (uint32_t)d;
    args[5] = (uint32_t)e;
    args[6] = (uint32_t)f;
    (void)sf_draft_call(0x8004A240u, 7u, args);
}
uint16_t WeaponMakeRoundsString(uint16_t previous, int32_t weapon)
{
    uint32_t args[2];
    args[0] = (uint32_t)previous;
    args[1] = (uint32_t)weapon;
    return (uint16_t)sf_draft_call(0x80047D34u, 2u, args);
}
void EGSDeviceControllerVibrate(int32_t port, int32_t small, int32_t large)
{
    uint32_t args[3];
    args[0] = (uint32_t)port;
    args[1] = (uint32_t)small;
    args[2] = (uint32_t)large;
    (void)sf_draft_call(0x800D85BCu, 3u, args);
}
void SysStopAllSongs(void)
{
    (void)sf_draft_call(0x8006BF1Cu, 0u, NULL);
}
void SysStopSound(void)
{
    (void)sf_draft_call(0x8006B868u, 0u, NULL);
}
int32_t TextInitialize(int32_t mode)
{
    uint32_t args[1];
    args[0] = (uint32_t)mode;
    return (int32_t)sf_draft_call(0x80084698u, 1u, args);
}

uint32_t SfLevelSetStringNoiseHost(uint16_t handle, uint8_t enabled)
{
    uint32_t args[2] = {handle, enabled};
    return sf_draft_call(0x800861ACu, 2u, args);
}
