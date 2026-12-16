#include "symbol_addresses.h"
#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
void sub_80091D08(sint32 a1);
void sf_SaveObjectivesNTimersClear(void);
void sf_SaveObjectivesNTimersReinit(uint32 a1, uint32 a2);
sint32 sub_80092590(void);
sint32 SaveGetMemoryCardBlock(uint32 address, uint32 count, uint32 flags);
uint32 sub_80093530(void);
uint32 sub_80093540(void);
sint32 ShadowGetIntensity(sint32 a1, uint32 a2);
sint32 ShadowBuildPolys(sint32 a1, sint32 a2, uint32 a3, sint32 a4, uint32 a5);
sint32 ShadowCalculateFootprint(sint32 a1, uint32 a2, uint32 a3, sint32 a4);
sint32 ShadowUpdateObject(sint32 a1, sint32 a2, sint32 a3);
uint32 ShadowDeletePolys(uint32 a1);
sint32 sf_ShadowProcess(void);
sint32 sf_ShadowCalculateProjectionMatrix(uint32 a1, sint32 a2);
sint32 sf_ShadowRequestDraw(sint32 a1);
sint32 CollisionBuildSweepBounds(uint32 a1, sint32 a2, sint32 a3, sint32 a4, uint32 a9, sint32 a10, sint32 a11, uint32 a12);
sint32 sub_800950C4(uint32 a1);
sint32 CollisionPointInsideEdges(uint32 a1, uint32 a2, sint32 a3);
sint32 CollisionPointInFace(uint32 a1, uint32 a2, sint32 a3);
sint32 GameCamCollide(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 CollisionTestPlaneContact(sint32 a1);
sint32 CollisionTestFaceContact(sint32 a1);
sint32 CollisionDetectorCollideFaces(sint32 a1, uint32 a2, sint32 a3, sint32 a4, uint32 a9);
sint32 CollisionCopyPolygonPoints(sint32 a1, sint32 a2);
uint32 sub_80097F98(uint32 actor);
sint32 sub_800BEB64(sint32 enabled);
sint32 SoundRegisterVABWhole(sint32 a1, sint32 a2);
uint32 SoundRegisterVABPartly(uint32 a1, sint32 a2, sint32 a3);
sint32 sub_800BF02C(void);
sint32 sub_800BF09C(sint32 a1);
sint32 sf_SoundRegisterMIDI(sint32 a1);
sint32 SetupAllLoaded(uint32 a1, uint32 a2);
sint32 sub_800BFC68(sint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 sub_800C04A4(sint32 a1, sint16 a2, sint16 a3, sint16 a4, sint16 a9, sint32 a10, sint32 a11);
sint32 sf_PlayMusicUnderscoreVolPan(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
void PauseMusicUnderscore(sint32 a1);
void sf_StopMusicUnderscore(void);
void sf_AdjustRunningMusicVol(void);
sint32 SetXAVolumePan(sint32 a1, sint32 a2, sint16 a3, sint16 a4);
void sub_800C12E4(sint32 a1, sint16 a2, sint32 a3, sint16 a4, sint32 a9);
sint32 sf_GetSoundVol(sint32 a1, uint32 a2, sint32 a3);
sint32 sub_800C1B54(sint32 a1);
void sub_800C1CE0(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 steps);
void sf_SetSoundNote(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 mode);
sint32 sf_GetSoundNote(uint32 resource, sint16 index, sint32 selector);
sint32 sf_StopSound(sint32 a1, sint16 a2);
void sf_StopAllSoundsInBlock(uint32 resource);
sint32 sf_SoundIsLooping(sint32 a1, sint32 a2);
sint32 sf_ReverbOn(void);
sint32 sf_ReverbOff(void);
sint32 sf_ReverbSet(sint16 a1, sint16 a2);
sint32 sub_800C2D4C(void);
uint32 sf_FindSoundBlockByID(sint32 a1);
sint32 sf_FindSoundBlockByNum(sint32 a1);
uint32 sf_FindMIDIDesc(sint32 a1);
sint32 sub_800C2FF4(void);
sint32 sf_FindMIDIByID(sint16 sequence_id);
sint32 sub_800C3074(void);
sint32 sf_SetLoopingVolume(sint32 a1, sint16 a2, sint16 a3);
sint32 sf_GetVoiceVolume(sint32 a1, sint32 a2, sint32 a3, sint16 a4, sint16 a9, uint32 a10, uint32 a11);
sint32 sf_GetVoiceFromField(sint32 a1, uint32 a2);
sint32 GetVolumesFromPan(sint16 a1, sint16 a2, uint32 a3, uint32 a4, sint16 a9);
sint32 sub_800C3814(sint32 a1, sint16 a2);
sint32 sf_SetStereoMode(sint16 a1);
uint32 sf_FindSoundEvent(sint16 a1, sint32 a2, sint16 a3);
sint32 sf_RemoveSoundEvent(sint32 a1);
uint32 sf_KillAllEventsForSound(sint32 a1, sint16 a2);
sint32 sub_800C4B1C(sint16 a1, sint32 a2, sint32 a3);
sint32 sf_SetGlobalExcite(uint8 a1);
sint32 sf_GetGlobalExcite(void);
uint32 sf_ClearMIDIMuteStatus(void);
void sf_SetMIDIVolPan(uint32 a1, uint32 a2);
sint32 sf_ResetMIDICallback(void);
sint32 sf_PrepareXA(void);
sint32 sf_UnprepareXA(void);
uint32 sub_800C5F18(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sf_StopXA(void);
sint32 sub_800C60B4(void);
sint32 sf_CDPosToLong(uint32 a1);
uint32 sf_CDLongToPos(sint32 a1, uint32 a2);
uint32 ResetXARequestQueue(void);
uint32 sub_800C6298(sint32 a1);
sint32 sf_iXAPlayAt(uint8 a1, sint32 a2);
void sub_800C6510(sint32 a1, uint32 initial_palette, sint32 accumulator);
void sub_800C67CC(uint32 object, sint32 identity);
sint32 sf_EGSDisplayGetSectorLightArray(sint32 a1);
sint32 sf_EGSMathFIXMul(sint32 left, sint32 right);
sint32 sf_EGSMathFIXDiv(sint32 a1, uint32 a2);
sint32 sf_EGSMiscMemcpy(uint32 a1, uint32 a2, sint32 a3);
void sf_EGSDisplayTransformWorldToScreen(uint32 A0, uint32 a2);
sint32 sub_800C6F08(uint16 x, sint32 y, sint32 z);
void sf_EGSDisplaySetupGTE(uint32 matrix);
sint32 sub_800C720C(uint32 a1, uint32 a2);
void sf_EGSCompMatrixLV(uint32 a1, uint32 a2, uint32 a3);
sint32 sf_EGSFrameUpdateHierarchyDown(uint32 target, sint32 flags);
sint32 sf_EGSFrameUpdateHierarchy(uint32 a1);
void sub_800C77F4(uint32 target, sint32 mode, sint32 cancellation, sint32 argument);
void sub_800C7940(sint32 value);
uint32 sub_800C794C(void);
uint32 sf_EGSDisplayAddMovie(uint32 display);
sint32 sf_EGSDisplayDeleteMovie(sint32 a1);
sint32 sf_EGSDisplayAddSprite(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayDeleteSprite(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayAddPoly(sint32 a1, uint32 a2);
sint32 sf_EGSDisplayDeletePoly(sint32 a1, uint32 a2);
sint32 sf_EGSDisplayBuildPoly3F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9);
uint32 sf_EGSDisplayBuildPoly3FT(uint32 packet, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2);
sint32 sf_EGSDisplayBuildPoly3G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11);
sint32 sf_EGSDisplayBuildPoly4F(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10);
sint32 sf_EGSDisplayBuildPoly4FT(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12);
sint32 sf_EGSDisplayBuildPoly4G(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12, sint32 a13);
sint32 sf_EGSDisplayBuildLineG(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9);
sint32 sf_EGSDisplayBuildLineF(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sf_EGSDisplayAddAnim(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayDeleteAnim(sint32 a1, uint32 a2);
sint32 sf_EGSDisplayClear(void);
void sf_EGSDisplayRegisterSectorFaceCollisionArray(sint32 a1);
sint32 sf_EGSDisplayFindSectorWithLight(uint32 object, sint32 identity);
void sf_EGSDisplayRunTextureAnimations(void);
uint32 sf_a_prim(uint32 a1, uint32 a2);
sint32 iEGSDisplaySort(sint32 a1, sint8 a2);
sint32 sf_EGSDisplayQueueInterrupt(sint32 a1, sint32 a2, sint32 a3);
void sf_EGSDisplayCheckInterruptQueue(uint8 a1);
sint32 sf_EGSDisplaySetupTransformLocalToScreen(sint32 a1, sint32 a2);
void sf_EGSDisplaySetupTransformWorldToScreen(sint32 a1);
uint32 sub_800C8EE8(sint32 a1);
uint32 EGSDisplaySortFogScrim(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint8 a10);
sint32 sub_800C956C(sint8 a1);
sint32 sub_800C964C(void);
uint32 EGSDisplaySort(uint32 a1, sint32 a2);
sint32 EGSDisplayResetBuffers(void);
uint32 DoFadeCallback(void);
uint32 sub_800CA718(void);
uint32 EGSDisplayFadeClear(void);
sint32 EGSDisplayFadeStart(uint32 a1, uint32 a2, sint32 a3);
sint32 sub_800CA7FC(void);
sint32 sf_EGSDisplayProjectionAngleToDistance(sint32 a1, uint32 a2);
sint32 sf_EGSCameraSetProjectionAngle(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayMovieMalloc(sint32 a1, sint32 a2);
sint32 sub_800CAED0(sint32 a1, sint32 a2);
uint32 sf_EGSDisplayMalloc(sint32 a1);
sint32 sf_EGSDisplayPacketAreaMalloc(sint32 a1);
void sf_EGSDisplayPacketAreaFree(void);
sint32 sf_EGSCameraCreate(sint32 a1, uint32 a2, sint16 a3, sint32 a4, sint8 a9, sint8 a10, sint32 a11, uint32 a12);
sint32 sf_EGSDisplayTransformWorldPointToScreen(sint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSDisplayFogOn(sint32 a1);
sint32 sf_EGSDisplaySetFogColor(uint32 a1, uint32 a2);
void sub_800CB5B8(sint16 depth, sint32 config);
sint32 sub_800CB5F8(void);
uint32 sub_800CB61C(void);
sint32 sf_EGSDisplayGetHA(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayGetHAWithType(sint32 a1, sint32 a2);
uint32 sf_EGSDisplayHAGetHipMotionArray(sint32 a1);
uint32 sf_EGSDisplayHAStart3(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint16 a9);
sint32 sf_EGSDisplayHAStop(sint32 a1, sint32 a2);
sint32 sf_EGSDisplayHMDCache(uint32 a1, sint32 a2);
sint32 sf_EGSDisplayRegisterHMD(uint32 a1);
sint32 sf_InitGabeDamage(void);
sint32 sub_800CBCB8(sint32 a1, sint32 a2, sint32 a3, uint32 a4, sint8 a9);
sint32 sf_EGSAnimHMDLink(uint32 a1, uint32 a2, sint32 a3, sint32 a4);
sint32 sub_800CC214(sint32 a1);
void sub_800CC47C(void);
void sf_EGSFaceListInit(sint32 a1, sint16 a2);
void sf_EGSFastInitFaceList(void);
uint32 sf_EGSDisplayInitTextureAnimation(uint32 first_field, uint32 second_field, uint8 mode, uint8 kind, sint32 priority);
sint32 sf_EGSDisplayGetSectorRotBoxList(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_800CCB40(void);
sint32 sf_EndFlash(sint32 a1);
sint32 sub_800CCC08(sint32 a1, sint32 a2);
sint32 sf_EGSAnimGunFlash2(sint32 a1, sint32 a2, sint32 a3);
sint32 sf_EGSDisplayGetPointSector(uint32 a1);
sint32 sub_800CCDA8(void);
sint32 sf_EGSDisplayRegisterDamage(sint32 a1, sint32 a2, sint32 a3, uint32 a4, sint32 a9);
sint32 sub_800CD1EC(uint32 object);
sint32 sf_EGSDisplayHASetCurrentFrame(sint32 a1, sint32 a2, sint32 a3);
void sf_EGSDisplaySetAlternateViewpoint(uint32 a1);
void sf_EGSDisplayPointSourceInit(sint32 a1);
void sf_EGSDisplayPointSourceFrame(sint32 a1, sint32 a2);
void sf_EGSDisplayPointSourceParams(sint32 a1, sint16 a2, sint32 a3);
uint32 sf_EGSDisplayPointSourceOn(uint32 slot);
uint32 sf_EGSDisplayPointSourceOff(uint32 slot);
sint32 sf_EGSDisplayFlashlightInit(uint32 a1);
void sf_EGSDisplayFlashlightFrame(sint32 a1, sint32 a2, uint32 a3);
void sf_EGSDisplayFlashlightParams(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
void sf_EGSDisplaySetCollideXZ(sint32 first, sint32 second);
void sf_EGSDisplaySetCollideY(sint16 value);
sint32 sub_800CD824(uint32 arg0);
sint32 sub_800CD90C(uint32 arg0);
sint32 sub_800CD9F4(uint32 callback);
sint32 sub_800CDA34(uint32 arg0);
sint32 sf_EGSDisplayTextOverMovies(sint8 a1);
sint32 sf_EGSDisplayGetFuzzyFoggedOutDistance(void);
uint32 sf_EGSDisplayRegisterFogScrim(uint32 callback);
uint32 sf_EGSDisplayNoSort(void);
uint32 EGSDisplayFogPrimColor(uint32 primitive, sint32 depth);
sint32 sub_800CDE88(sint32 a1, uint32 a2, sint32 a3);
void sub_800CEDA4(uint32 A0);
uint32 sub_800CF06C(sint32 maximum_depth, sint32 horizontal_limit);
sint32 sub_800CF0E4(sint32 a1, uint32 a2, sint32 a3, sint32 a4);
uint32 sub_800CF5AC(uint32 texture, uint32 output);
sint32 sf_EGSDisplayCalculateHMDTerrainLighting(uint32 a1, sint32 a2, uint32 a3);
sint32 sf_EGSDisplayGetHMDSector(sint32 a1);
BOOL sf_EGSDisplayHMDInActiveSector(sint32 a1);
sint32 sub_800CFC08(void);
sint32 sf_egsDisplaySetupDamage(sint32 a1, sint32 a2);
void sf_DoSortHMD(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_800D0000(void);
sint32 sub_800D0028(sint32 a1);
sint32 SortHMDs(sint32 a1, uint32 a2, sint32 a3);
void sf_EGSDisplayRegisterInfraredModel(uint32 model);
uint32 sf_EGSDisplayAnimateHMD(uint32 arg0);
sint32 sf_EGSDisplayHAnimate(sint32 a1, sint32 a2, sint8 a3);
uint32 sub_800D1608(uint32 a1, uint32 a2);
uint32 sub_800D1898(sint32 a1, sint32 a2);
void sub_800D1910(sint32 A0, sint32 A1, sint32 A2);
void sf_EGSDisplaySetupGTE_SP(uint32 matrix);
void sub_800D1BE0(uint32 model, sint32 packed_mode, sint32 ordering_table, sint32 descriptor);
void sub_800D2168(uint32 A0);
sint32 sf_callbacks_page_4(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x80091D08u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80091D08((sint32)args[0]); *result = 0;
        return 1;
    case 0x800922B8u:
        sf_SaveObjectivesNTimersClear(); *result = 0;
        return 1;
    case 0x80092308u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_SaveObjectivesNTimersReinit((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x80092590u:
        *result = (uint32)sub_80092590();
        return 1;
    case 0x800932ACu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)SaveGetMemoryCardBlock((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80093530u:
        *result = (uint32)sub_80093530();
        return 1;
    case 0x80093540u:
        *result = (uint32)sub_80093540();
        return 1;
    case 0x800937DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)ShadowGetIntensity((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800938CCu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)ShadowBuildPolys((sint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80093AC0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)ShadowCalculateFootprint((sint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80094668u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)ShadowUpdateObject((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80094820u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)ShadowDeletePolys((uint32)args[0]);
        return 1;
    case 0x80094888u:
        *result = (uint32)sf_ShadowProcess();
        return 1;
    case 0x8009498Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_ShadowCalculateProjectionMatrix((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80094DC0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_ShadowRequestDraw((sint32)args[0]);
        return 1;
    case 0x80094DECu:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)CollisionBuildSweepBounds((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (uint32)args[4], (sint32)args[5], (sint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800950C4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800950C4((uint32)args[0]);
        return 1;
    case 0x800952A4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)CollisionPointInsideEdges((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80095464u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)CollisionPointInFace((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800959ECu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)GameCamCollide((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80096708u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)CollisionTestPlaneContact((sint32)args[0]);
        return 1;
    case 0x80096A30u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)CollisionTestFaceContact((sint32)args[0]);
        return 1;
    case 0x80096A90u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)CollisionDetectorCollideFaces((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80097ED8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)CollisionCopyPolygonPoints((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80097F98u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80097F98((uint32)args[0]);
        return 1;
    case 0x800BEB64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800BEB64((sint32)args[0]);
        return 1;
    case 0x800BED04u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)SoundRegisterVABWhole((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800BED9Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)SoundRegisterVABPartly((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800BF02Cu:
        *result = (uint32)sub_800BF02C();
        return 1;
    case 0x800BF09Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800BF09C((sint32)args[0]);
        return 1;
    case 0x800BF158u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SoundRegisterMIDI((sint32)args[0]);
        return 1;
    case 0x800BF2A0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)SetupAllLoaded((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800BFC68u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800BFC68((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800C04A4u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sub_800C04A4((sint32)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4], (sint32)args[5], (sint32)args[6]);
        return 1;
    case 0x800C087Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_PlayMusicUnderscoreVolPan((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800C0A78u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        PauseMusicUnderscore((sint32)args[0]); *result = 0;
        return 1;
    case 0x800C0C74u:
        sf_StopMusicUnderscore(); *result = 0;
        return 1;
    case 0x800C0D4Cu:
        sf_AdjustRunningMusicVol(); *result = 0;
        return 1;
    case 0x800C1234u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)SetXAVolumePan((sint32)args[0], (sint32)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x800C12E4u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_800C12E4((sint32)args[0], (sint16)args[1], (sint32)args[2], (sint16)args[3], (sint32)args[4]); *result = 0;
        return 1;
    case 0x800C19D0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_GetSoundVol((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800C1B54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C1B54((sint32)args[0]);
        return 1;
    case 0x800C1CE0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_800C1CE0((uint32)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4]); *result = 0;
        return 1;
    case 0x800C2234u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sf_SetSoundNote((uint32)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4]); *result = 0;
        return 1;
    case 0x800C277Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_GetSoundNote((uint32)args[0], (sint16)args[1], (sint32)args[2]);
        return 1;
    case 0x800C2900u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_StopSound((sint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800C2AA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_StopAllSoundsInBlock((uint32)args[0]); *result = 0;
        return 1;
    case 0x800C2B84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_SoundIsLooping((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C2C38u:
        *result = (uint32)sf_ReverbOn();
        return 1;
    case 0x800C2C68u:
        *result = (uint32)sf_ReverbOff();
        return 1;
    case 0x800C2C94u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_ReverbSet((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800C2D4Cu:
        *result = (uint32)sub_800C2D4C();
        return 1;
    case 0x800C2EE0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_FindSoundBlockByID((sint32)args[0]);
        return 1;
    case 0x800C2F28u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_FindSoundBlockByNum((sint32)args[0]);
        return 1;
    case 0x800C2FA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_FindMIDIDesc((sint32)args[0]);
        return 1;
    case 0x800C2FF4u:
        *result = (uint32)sub_800C2FF4();
        return 1;
    case 0x800C302Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_FindMIDIByID((sint16)args[0]);
        return 1;
    case 0x800C3074u:
        *result = (uint32)sub_800C3074();
        return 1;
    case 0x800C30ECu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_SetLoopingVolume((sint32)args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x800C31E8u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sf_GetVoiceVolume((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint16)args[3], (sint16)args[4], (uint32)args[5], (uint32)args[6]);
        return 1;
    case 0x800C3470u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_GetVoiceFromField((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C34C0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)GetVolumesFromPan((sint16)args[0], (sint16)args[1], (uint32)args[2], (uint32)args[3], (sint16)args[4]);
        return 1;
    case 0x800C3814u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C3814((sint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800C3A8Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SetStereoMode((sint16)args[0]);
        return 1;
    case 0x800C484Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_FindSoundEvent((sint16)args[0], (sint32)args[1], (sint16)args[2]);
        return 1;
    case 0x800C4978u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_RemoveSoundEvent((sint32)args[0]);
        return 1;
    case 0x800C49DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_KillAllEventsForSound((sint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800C4B1Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C4B1C((sint16)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800C5D04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_SetGlobalExcite((uint8)args[0]);
        return 1;
    case 0x800C5D28u:
        *result = (uint32)sf_GetGlobalExcite();
        return 1;
    case 0x800C5D34u:
        *result = (uint32)sf_ClearMIDIMuteStatus();
        return 1;
    case 0x800C5D68u:
        *result = (uint32)sf_ResetMIDICallback();
        return 1;
    case 0x800C5E64u:
        *result = (uint32)sf_PrepareXA();
        return 1;
    case 0x800C5ED4u:
        *result = (uint32)sf_UnprepareXA();
        return 1;
    case 0x800C5F18u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800C5F18((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800C6058u:
        *result = (uint32)sf_StopXA();
        return 1;
    case 0x800C60B4u:
        *result = (uint32)sub_800C60B4();
        return 1;
    case 0x800C610Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_CDPosToLong((uint32)args[0]);
        return 1;
    case 0x800C618Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_CDLongToPos((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C6264u:
        *result = (uint32)ResetXARequestQueue();
        return 1;
    case 0x800C6298u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C6298((sint32)args[0]);
        return 1;
    case 0x800C64C0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_iXAPlayAt((uint8)args[0], (sint32)args[1]);
        return 1;
    case 0x800C6510u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800C6510((sint32)args[0], (uint32)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x800C67CCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800C67CC((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x800C6A94u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayGetSectorLightArray((sint32)args[0]);
        return 1;
    case 0x800C6D4Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMathFIXMul((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C6D90u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSMathFIXDiv((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C6E48u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSMiscMemcpy((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800C6EACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_EGSDisplayTransformWorldToScreen((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x800C6F08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C6F08((uint16)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800C6F44u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplaySetupGTE((uint32)args[0]); *result = 0;
        return 1;
    case 0x800C720Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C720C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C733Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_EGSCompMatrixLV((uint32)args[0], (uint32)args[1], (uint32)args[2]); *result = 0;
        return 1;
    case 0x800C7628u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameUpdateHierarchyDown((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C777Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSFrameUpdateHierarchy((uint32)args[0]);
        return 1;
    case 0x800C77F4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800C77F4((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800C7940u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C7940((sint32)args[0]); *result = 0;
        return 1;
    case 0x800C794Cu:
        *result = (uint32)sub_800C794C();
        return 1;
    case 0x800C7A58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayAddMovie((sint32)args[0]);
        return 1;
    case 0x800C7A8Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayDeleteMovie((sint32)args[0]);
        return 1;
    case 0x800C7B20u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayAddSprite((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C7B68u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayDeleteSprite((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C7BB0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayAddPoly((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C7BF8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayDeletePoly((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C7C40u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSDisplayBuildPoly3F((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        return 1;
    case 0x800C7C6Cu:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sf_EGSDisplayBuildPoly3FT((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800C7CB0u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sf_EGSDisplayBuildPoly3G((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6]);
        return 1;
    case 0x800C7CECu:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sf_EGSDisplayBuildPoly4F((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5]);
        return 1;
    case 0x800C7D8Cu:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sf_EGSDisplayBuildPoly4FT((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6], (sint32)args[7]);
        return 1;
    case 0x800C7EE0u:
        if (argc < 9u) sf_callback_arity_error(target, 9u, argc);
        *result = (uint32)sf_EGSDisplayBuildPoly4G((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6], (sint32)args[7], (sint32)args[8]);
        return 1;
    case 0x800C811Cu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSDisplayBuildLineG((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        return 1;
    case 0x800C8148u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSDisplayBuildLineF((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800C818Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayAddAnim((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C8218u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayDeleteAnim((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C82B8u:
        *result = (uint32)sf_EGSDisplayClear();
        return 1;
    case 0x800C831Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplayRegisterSectorFaceCollisionArray((sint32)args[0]); *result = 0;
        return 1;
    case 0x800C8328u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayFindSectorWithLight((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C83C4u:
        sf_EGSDisplayRunTextureAnimations(); *result = 0;
        return 1;
    case 0x800C84B4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_a_prim((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C84F4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)iEGSDisplaySort((sint32)args[0], (sint8)args[1]);
        return 1;
    case 0x800C8A9Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDisplayQueueInterrupt((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800C8BB0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplayCheckInterruptQueue((uint8)args[0]); *result = 0;
        return 1;
    case 0x800C8C8Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplaySetupTransformLocalToScreen((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C8D98u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplaySetupTransformWorldToScreen((sint32)args[0]); *result = 0;
        return 1;
    case 0x800C8EE8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C8EE8((sint32)args[0]);
        return 1;
    case 0x800C9140u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)EGSDisplaySortFogScrim((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint8)args[5]);
        return 1;
    case 0x800C956Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C956C((sint8)args[0]);
        return 1;
    case 0x800C964Cu:
        *result = (uint32)sub_800C964C();
        return 1;
    case 0x800C973Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)EGSDisplaySort((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CA618u:
        *result = (uint32)EGSDisplayResetBuffers();
        return 1;
    case 0x800CA6ECu:
        *result = (uint32)DoFadeCallback();
        return 1;
    case 0x800CA718u:
        *result = (uint32)sub_800CA718();
        return 1;
    case 0x800CA750u:
        *result = (uint32)EGSDisplayFadeClear();
        return 1;
    case 0x800CA780u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)EGSDisplayFadeStart((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800CA7FCu:
        *result = (uint32)sub_800CA7FC();
        return 1;
    case 0x800CACF0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayProjectionAngleToDistance((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CAD98u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSCameraSetProjectionAngle((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CADE4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayMovieMalloc((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CAED0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CAED0((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CB000u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayMalloc((sint32)args[0]);
        return 1;
    case 0x800CB118u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayPacketAreaMalloc((sint32)args[0]);
        return 1;
    case 0x800CB1FCu:
        sf_EGSDisplayPacketAreaFree(); *result = 0;
        return 1;
    case 0x800CB250u:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sf_EGSCameraCreate((sint32)args[0], (uint32)args[1], (sint16)args[2], (sint32)args[3], (sint8)args[4], (sint8)args[5], (sint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800CB424u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDisplayTransformWorldPointToScreen((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CB554u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSAnimSetReferenceAnim((uint32)args[0]); *result = 0;
        return 1;
    case 0x800CB570u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayFogOn((sint32)args[0]);
        return 1;
    case 0x800CB580u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplaySetFogColor((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CB5B8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800CB5B8((sint16)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x800CB5F8u:
        *result = (uint32)sub_800CB5F8();
        return 1;
    case 0x800CB61Cu:
        *result = (uint32)sub_800CB61C();
        return 1;
    case 0x800CB6DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayGetHA((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CB720u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayGetHAWithType((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CB764u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayHAGetHipMotionArray((sint32)args[0]);
        return 1;
    case 0x800CB7B0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSDisplayHAStart3((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint16)args[4]);
        return 1;
    case 0x800CB994u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayHAStop((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CBA34u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSDisplayHMDCache((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CBBD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayRegisterHMD((uint32)args[0]);
        return 1;
    case 0x800CBC7Cu:
        *result = (uint32)sf_InitGabeDamage();
        return 1;
    case 0x800CBCB8u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800CBCB8((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (sint8)args[4]);
        return 1;
    case 0x800CBF10u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_EGSFrameLinkParent((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CBF44u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sf_EGSAnimHMDLink((uint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800CC214u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CC214((sint32)args[0]);
        return 1;
    case 0x800CC47Cu:
        sub_800CC47C(); *result = 0;
        return 1;
    case 0x800CC678u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_EGSFaceListInit((sint32)args[0], (sint16)args[1]); *result = 0;
        return 1;
    case 0x800CC700u:
        sf_EGSFastInitFaceList(); *result = 0;
        return 1;
    case 0x800CC7C4u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSDisplayInitTextureAnimation((uint32)args[0], (uint32)args[1], (uint8)args[2], (uint8)args[3], (sint32)args[4]);
        return 1;
    case 0x800CCA38u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDisplayGetSectorRotBoxList((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CCB40u:
        *result = (uint32)sub_800CCB40();
        return 1;
    case 0x800CCBE8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EndFlash((sint32)args[0]);
        return 1;
    case 0x800CCC08u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CCC08((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CCC8Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSAnimGunFlash2((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800CCCD4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayGetPointSector((uint32)args[0]);
        return 1;
    case 0x800CCDA8u:
        *result = (uint32)sub_800CCDA8();
        return 1;
    case 0x800CCDD0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sf_EGSDisplayRegisterDamage((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (sint32)args[4]);
        return 1;
    case 0x800CD1ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD1EC((uint32)args[0]);
        return 1;
    case 0x800CD230u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDisplayHASetCurrentFrame((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800CD35Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplaySetAlternateViewpoint((uint32)args[0]); *result = 0;
        return 1;
    case 0x800CD608u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplayPointSourceInit((sint32)args[0]); *result = 0;
        return 1;
    case 0x800CD61Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_EGSDisplayPointSourceFrame((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x800CD624u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_EGSDisplayPointSourceParams((sint32)args[0], (sint16)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x800CD630u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayPointSourceOn((uint32)args[0]);
        return 1;
    case 0x800CD68Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayPointSourceOff((uint32)args[0]);
        return 1;
    case 0x800CD6D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayFlashlightInit((uint32)args[0]);
        return 1;
    case 0x800CD710u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sf_EGSDisplayFlashlightFrame((sint32)args[0], (sint32)args[1], args[2]); *result = 0;
        return 1;
    case 0x800CD724u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sf_EGSDisplayFlashlightParams((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800CD808u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sf_EGSDisplaySetCollideXZ((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x800CD818u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplaySetCollideY((sint16)args[0]); *result = 0;
        return 1;
    case 0x800CD824u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD824((uint32)args[0]);
        return 1;
    case 0x800CD90Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD90C((uint32)args[0]);
        return 1;
    case 0x800CD9F4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD9F4((uint32)args[0]);
        return 1;
    case 0x800CDA34u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CDA34((uint32)args[0]);
        return 1;
    case 0x800CDA74u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayTextOverMovies((sint8)args[0]);
        return 1;
    case 0x800CDAB0u:
        *result = (uint32)sf_EGSDisplayGetFuzzyFoggedOutDistance();
        return 1;
    case 0x800CDB34u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayRegisterFogScrim((uint32)args[0]);
        return 1;
    case 0x800CDB60u:
        *result = (uint32)sf_EGSDisplayNoSort();
        return 1;
    case 0x800CDBC8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)EGSDisplayFogPrimColor((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CDE88u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CDE88((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800CEDA4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800CEDA4((uint32)args[0]); *result = 0;
        return 1;
    case 0x800CF06Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CF06C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CF0E4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800CF0E4((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800CF5ACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CF5AC((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CF77Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDisplayCalculateHMDTerrainLighting((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CF98Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayGetHMDSector((sint32)args[0]);
        return 1;
    case 0x800CF9E8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayHMDInActiveSector((sint32)args[0]);
        return 1;
    case 0x800CFC08u:
        *result = (uint32)sub_800CFC08();
        return 1;
    case 0x800CFDB0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sf_egsDisplaySetupDamage((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CFE64u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sf_DoSortHMD((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800D0000u:
        *result = (uint32)sub_800D0000();
        return 1;
    case 0x800D0028u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D0028((sint32)args[0]);
        return 1;
    case 0x800D0058u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)SortHMDs((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800D0D90u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplayRegisterInfraredModel((uint32)args[0]); *result = 0;
        return 1;
    case 0x800D0DA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sf_EGSDisplayAnimateHMD((uint32)args[0]);
        return 1;
    case 0x800D0F08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sf_EGSDisplayHAnimate((sint32)args[0], (sint32)args[1], (sint8)args[2]);
        return 1;
    case 0x800D1608u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D1608((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D1898u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D1898((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800D1910u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800D1910((sint32)args[0], (sint32)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x800D1924u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sf_EGSDisplaySetupGTE_SP((uint32)args[0]); *result = 0;
        return 1;
    case 0x800D1BE0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800D1BE0((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800D2168u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800D2168((uint32)args[0]); *result = 0;
        return 1;
    default: return 0;
    }
}
