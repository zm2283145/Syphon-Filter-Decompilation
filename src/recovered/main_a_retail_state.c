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
uint8_t SfSysMessageQueue[4 + 28 * 100];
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
int32_t CdPosToInt(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x800EDB24u, 1u, args);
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
void SfInterfaceUpdate(void)
{
    (void)sf_draft_call(0x8003DB64u, 0u, 0);
}
int32_t EGSMathFIXDiv(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x800C6D90u, 2u, args);
}
/* US 0x8006B90C: attenuates positional sound and computes camera-relative pan. */
#ifdef SF_PS1_MATCHING
void sub_8006B90C(int32_t type, int32_t song, int32_t source, int32_t position,
                  int16_t *outVolume, int16_t *outPan)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct {
        uint8_t reserved00[20];
        Vec position;
    } Frame;
    typedef struct {
        uint8_t reserved00[12];
        Frame *frame;
    } Anim;
    typedef struct {
        uint8_t reserved00[2];
        int16_t id;
        uint32_t reserved04;
        Anim *anim;
    } Object;
    typedef struct {
        uint8_t reserved00[24];
        Vec position;
        uint8_t reserved28[36];
    } ObjectRecord;
    typedef struct { Frame *frame; } DisplayCamera;
    typedef struct { DisplayCamera *view; } Camera;
    extern Camera *soundCamera __asm__("gCamera");
    extern ObjectRecord *soundRecords __asm__("gameObjectsInfo");
    extern int16_t currentLevel __asm__("gSysInfo");
    extern int32_t soundHandles[] __asm__("SfSongHandles");
    extern int8_t SfByte_80116022;
    extern int32_t soundVolume(int32_t, int16_t, int32_t) __asm__("GetSoundVol");
    extern void soundTransform(Vec *, void *, Frame *, Vec *) __asm__("EGSFrameTransformPoint");
    extern int32_t ratan2(int32_t, int32_t);
    Object *object = (Object *)(uintptr_t)source;
    Vec *fallback = (Vec *)(uintptr_t)position;
    int16_t volume, pan;

    if ((object && object->id != gPlayerOffset) || fallback) {
        Vec listener, point, relative;
        int32_t distance, baseVolume, attenuation, angle;

        if (object) {
            if (!object->anim) {
                ObjectRecord *record = (ObjectRecord *)((uint32_t)object->id * sizeof(ObjectRecord)
                                                        + (uintptr_t)soundRecords);
                point.x = record->position.x;
                point.y = record->position.y;
                point.z = record->position.z;
            } else {
                point.x = object->anim->frame->position.x;
                point.y = object->anim->frame->position.y;
                point.z = object->anim->frame->position.z;
                point.y = -point.y;
            }
        } else {
            point.x = fallback->x;
            point.y = fallback->y;
            point.z = fallback->z;
        }
        listener.x = soundCamera->view->frame->position.x;
        listener.y = soundCamera->view->frame->position.y;
        listener.z = soundCamera->view->frame->position.z;
        listener.y = -listener.y;
        EGSGeometryINT_GetDistancePointToPoint(&listener.x, &point.x, &distance);
        if (type == 4)
            baseVolume = 127;
        else
            baseVolume = soundVolume(soundHandles[type], (int16_t)song, -1);
        distance -= 640;
        if (distance < 0)
            distance = 0;
        if ((type == 2 && (uint32_t)(song - 29) < 4 && currentLevel != 18)
            || (type == 1 && (uint32_t)(song - 38) < 4 && currentLevel == 0)
            || (type == 0 && song == 11))
            attenuation = 1600;
        else if (type == 4)
            attenuation = 1920;
        else
            attenuation = 3840;
        volume = baseVolume - (int16_t)baseVolume * distance / attenuation;
        if (volume <= 0) {
            if (type == 0 && (uint32_t)song < 2)
                volume = 30;
            else
                volume = 0;
        }
        soundTransform(&point, 0, soundCamera->view->frame, &relative);
        angle = ratan2(relative.x, relative.z) * 360;
        pan = (uint32_t)angle >> 12;
        if (angle < 0)
            pan = -(-angle >> 12);
        if (pan < 0)
            pan += 360;
    } else {
        if (type == 4) {
            uint8_t rawVolume = SfByte_80116022;
            pan = -1;
            volume = (int8_t)rawVolume;
        } else {
            volume = -1;
            pan = -1;
        }
    }
    *outVolume = volume;
    *outPan = pan;
}
#else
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
#endif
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
int32_t rand(void)
{
    return (int32_t)(uintptr_t)sf_draft_call(0x800EC8F4u, 0u, 0);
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

/* Host call boundaries for the movement update callees (SIPHON.MAP iMovementUpdate*, AnimateProcess). */
int32_t sub_800498B4(void)
{
    return (int32_t)sf_draft_call(0x800498B4u, 0u, 0);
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
int sf_host_sprintf_s(char *out, const char *format, const char *text)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)out;
    args[1] = (uint32_t)(uintptr_t)format;
    args[2] = (uint32_t)(uintptr_t)text;
    return (int)sf_draft_call(0x800EC924u, 3u, args);
}
int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t args[6];
    args[0] = (uint32_t)(uintptr_t)out;
    args[1] = (uint32_t)(uintptr_t)format;
    args[2] = a;
    args[3] = b;
    args[4] = c;
    args[5] = d;
    return (int)sf_draft_call(0x800EC924u, 6u, args);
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

/* US retail 0x80080758: relocates streamed sector offsets and initializes the loaded sector. */
void TerrainStreamCallback(uint8_t *request)
{
#ifdef SF_PS1_MATCHING
    typedef struct {
        uint8_t reserved[16];
        SfAddress box;
    } TerrainGeometry;
    typedef struct {
        TerrainGeometry *geometry;
        uint32_t pages[4];
        uint8_t reserved[40];
    } TerrainSector;
    typedef struct {
        uint32_t header;
        uint32_t offsets[33];
        uint32_t reserved;
        uint32_t pages[4];
    } TerrainDefinition;
    extern TerrainSector *sectors __asm__("gTerrSector");
    extern int32_t gSectorsPerBlock;
    extern const char SfTerrainSourceFile[];
    extern void SectorActivated(int32_t), HotboxInit(void *), InitBxv(SfAddress);
    extern void ClearTerrainCachePending(int32_t);
    extern int32_t ObjectSetSectorLighting(int32_t);
    int32_t sector = *(int32_t *)(request + 24);
    TerrainSector *entry = &sectors[sector];
    TerrainDefinition *definition = (TerrainDefinition *)(uintptr_t)entry->pages[0];
    TerrainGeometry *geometry = entry->geometry;
    int32_t i;

    for (i = 0; i < 4; ++i) {
        definition->pages[i] = entry->pages[i];
    }

    for (i = 0; i < 33; ++i) {
        uint32_t offset = definition->offsets[i];
        int32_t page = offset / ((uint32_t)gSectorsPerBlock << 11);

        if (offset != (uint32_t)-1 && offset != 0) {
            uint32_t remainder = offset;

            if (page >= 4) {
                EGSDebugAssert(1, 0, SfTerrainSourceFile, 486);
            }
            remainder %= (uint32_t)gSectorsPerBlock << 11;
            definition->offsets[i] = definition->pages[page] + remainder;
        }
    }

    SectorActivated(sector);
    HotboxInit(geometry);
    EGSDisplayGetSectorBox((int16_t *)definition, (int32_t *)(uintptr_t)geometry->box);
    InitBxv(geometry->box);
    ObjectSetSectorLighting(sector);
    ClearTerrainCachePending(sector);
#else
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)request;
    (void)sf_draft_call(0x80080758u, 1u, args);
#endif
}
void TerrainUpdateActivation(int32_t flag)
{
    uint32_t args[1];
    args[0] = (uint32_t)flag;
    (void)sf_draft_call(0x80080930u, 1u, args);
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
void EGSFrameUpdateHierarchy(void * a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x800C777Cu, 1u, args);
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

int32_t rcos(int32_t angle)
{
    uint32_t args[1];
    args[0] = (uint32_t)angle;
    return (int32_t)sf_draft_call(0x800EA474u, 1u, args);
}

uint32_t SfLevelSetStringNoiseHost(uint16_t handle, uint8_t enabled)
{
    uint32_t args[2] = {handle, enabled};
    return sf_draft_call(0x800861ACu, 2u, args);
}
