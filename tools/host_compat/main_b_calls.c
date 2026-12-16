/* Host-only storage and inert dependency stubs for main-b reconstructions
 * (retail MAIN >= 0x80088000). Never part of the PS1/port build. Stubs only
 * record that a call happened; callee bodies are not reconstructed. */
#include "game_draft.h"
#include "sf/recovered.h"

SfHAnimation gHAnimationArray[14];
SfDamagePoly gDamagePolys[60];
SfDamagePoly *gDamagePolyPtr;
SfImageSlot gImages[5];
SfImageSlot *gImagePtr;
uint8_t gFaceList[150 * 44]; /* EGSFastInitFaceList links 150 44-byte faces through the real EGSFaceListInit */
void *gFaceCache;
int16_t gRevDepth;
int16_t gReverbOn;
int16_t gReverbWaiting;
int32_t gFrameCounter;
int32_t gFrameTickCount;
int32_t gGlobalFrameCounter;
uint32_t gSystemCounter;
int32_t gLastFrameCount;
uint32_t gFrameTicks[100];

static uint32_t main_b_calls;
SF_TEST_EXPORT uint32_t sf_test_main_b_calls(void) { return main_b_calls; }

int32_t DrawSync(int32_t mode) { (void)mode; main_b_calls++; return 0; }
void PadStopCom(void) { main_b_calls++; }
void SsUtSetReverbDepth(int16_t left, int16_t right) { (void)left; (void)right; main_b_calls++; }
/* Host-side SDK dependencies for the retail box corner calculation. */
SfRotAngles *ApplyMatrixSV(SfMatrix32 *matrix, SfRotAngles *input, SfRotAngles *output)
{
    const int16_t vector[3] = {input->vx, input->vy, input->vz};
    int16_t result[3];
    int row, axis;
    for (row = 0; row < 3; ++row) {
        SfVectorProduct64 sum = 0;
        for (axis = 0; axis < 3; ++axis)
            sum += (SfVectorProduct64)(int16_t)matrix->rotation[3 * row + axis] * vector[axis];
        sum >>= 12;
        result[row] = (int16_t)(sum > 32767 ? 32767 : sum < -32768 ? -32768 : sum);
    }
    output->vx = result[0];
    output->vy = result[1];
    output->vz = result[2];
    return output;
}

SfMatrix32 *ScaleMatrix(SfMatrix32 *matrix, SfRotVec *scale)
{
    const uint32_t factor[3] = {(uint32_t)scale->vx, (uint32_t)scale->vy, (uint32_t)scale->vz};
    int32_t shifted = 0;
    int component;
    for (component = 0; component < 9; ++component) {
        uint32_t rotation = (uint32_t)(int32_t)(int16_t)matrix->rotation[component];
        shifted = (int32_t)(rotation * factor[component % 3]) >> 12;
        matrix->rotation[component] = (uint16_t)shifted;
    }
    matrix->padding_12 = (uint16_t)((uint32_t)shifted >> 16);
    return matrix;
}
int32_t lastCounterTick;
uint8_t HANG;
int32_t HANGra;
int32_t HANGsp;
int32_t HANGpc;
int32_t lastCounterTickSort;
int16_t gStereoMode;
void SsSetMono(void) { (void)sf_draft_call(0x800FDB74u, 0u, 0); }
void SsSetStereo(void) { (void)sf_draft_call(0x800FDB84u, 0u, 0); }
uint32_t gStaticChunk;
const char SfEgsmemSourceFile[] = "s/egsmem.c";
uint8_t sfPadBuffers[68];
uint8_t sfControllerInitFlag;
void MemCardInit(int32_t val) { (void)val; main_b_calls++; }
void PadInitDirect(uint8_t *pad1, uint8_t *pad2) { (void)pad1; (void)pad2; main_b_calls++; }
void PadStartCom(void) { main_b_calls++; }
int32_t gFlashlightIntensity;
int32_t gFlashlightShift;
void *oldreadycallback;
void *CdReadyCallback(void *callback) { (void)callback; main_b_calls++; return 0; }
int32_t CdControlB(uint8_t com, uint8_t *param, uint8_t *result) { (void)com; (void)param; (void)result; main_b_calls++; return 0; }
void sub_800C6298(void) { main_b_calls++; }
uint8_t gPlaySoundOnlyFlag;
void *gEndOfStreamCallback;
SfCounterCallback *gCheckEndOfStreamCallbackID;
SfCounterCallback *gCheckStreamReadyCallbackID;
int32_t CdSync(int32_t mode, uint8_t *result) { (void)mode; if (result) result[0] = 0; main_b_calls++; return 0; }
int32_t CdRead2(int32_t mode) { (void)mode; main_b_calls++; return 0; }
int32_t gXAPaused;
int16_t gXAStopFrame;
void *gVABDoneCallback;
int32_t gVABDoneCallbackData_1;
int32_t gVABDoneCallbackData_2;
void *gUserXACallback;
int32_t gUserXACallbackFrame;
int32_t gUserXACallbackData;
void SsVoKeyOff(int32_t voice, int32_t note) { (void)voice; (void)note; main_b_calls++; }
void SsSeqStop(int16_t seq) { (void)seq; main_b_calls++; }
void SsSepStop(int16_t seq, int16_t sep) { (void)seq; (void)sep; main_b_calls++; }
int32_t EGSFileAccess(SfFileR *file, uint32_t offset) { (void)file; (void)offset; main_b_calls++; return 0; }
SfGabeCache sfGabeCache8;
SfGabeEntry gGabeCacheEntry[1];
uint8_t *sfMovieSavedBase;
uint8_t *sfMovieSavedCurrent;
int32_t sfMovieSavedSize;
const char SfEgshmdSourceFile[12] = "s/egshmd.c";
int32_t gInfraredColor;
int32_t gInfraredModes[2];
uint8_t *gInitHeap;
int16_t gHMDVertTriplets;
void *gSortInfo[1];
int16_t gMaxPackets;
uint8_t sfPacketAreaReady;
const char SfEgsdispSourceFile[12] = "s/egsdisp.c";
uint8_t gControllerInfo[480];
const char SfEgsdevSourceFile[12] = "s/egsdev.c";
const char SfEgsfileSourceFile[12] = "s/egsfile.c";
int32_t CdControl(uint8_t com, uint8_t *param, uint8_t *result) { (void)com; (void)param; if (result) result[0] = 0; main_b_calls++; return 0; }
void *gDisplayInterruptList;
uint8_t sfDisplayInterruptReset;
uint32_t gDisplayInterruptArray[36];
uint32_t gFlashlightList[1];
int16_t maxMasterAnims;
int32_t *masterAnims;
int32_t *masterAnimTMDs;
void OuterProduct12(void *a, void *b, void *c) { (void)a; (void)b; (void)c; main_b_calls++; }
SfMatrix32 *RotMatrixYXZ(SfRotAngles *r, SfMatrix32 *m) { (void)r; main_b_calls++; return m; }
SfLevelDataBits mLevelData[1];
void MoveImage(SfTexAnimRect *rect, int x, int y) { (void)rect; (void)x; (void)y; main_b_calls++; }
uint8_t *gStreamFilePointer;
uint8_t gFilesInitialized;
SfFileR gFileArray[5];
int32_t gXAPlaying;
int32_t gXAStatus;
int32_t gXAPos;
char *strrchr(const char *s, int c) { const char *r = 0; for (;; s++) { if (*s == (char)c) r = s; if (*s == 0) return (char *)r; } }
char *strchr(const char *s, int c) { for (;; s++) { if (*s == (char)c) return (char *)s; if (*s == 0) return 0; } }
int CdIntToPos(int i, uint8_t *p) { (void)i; (void)p; main_b_calls++; return 0; }
SfCdFileInfo *CdSearchFile(SfCdFileInfo *fp, const char *name) { (void)name; main_b_calls++; return fp; }
uint8_t *gHMDDLA;
int16_t GsLIGHTWSMATRIX[16];
uint8_t gDLA_none[4];
void egsDisplaySetupDamage(uint32_t *flags, uint8_t *hmd) { (void)flags; (void)hmd; main_b_calls++; }
int32_t EGSDisplaySortSmallHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd) { (void)flags; (void)ot; (void)pri; (void)hmd; main_b_calls++; return 0; }
int32_t EGSDisplaySortHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd) { (void)flags; (void)ot; (void)pri; (void)hmd; main_b_calls++; return 0; }
int GetTPage(int tp, int abr, int x, int y) { (void)abr; main_b_calls++; return (tp << 7) | ((y & 0x100) >> 4) | ((x & 0x3ff) >> 6); }
void iSaveCreateContinue(void) { main_b_calls++; }
int32_t gCollideXZ;
int32_t gFineCollideXZ;
int16_t gCollideY;
int32_t gFogInfo;
uint8_t gFrameRate;
int32_t gTerrainFog;
uint8_t gEGSDebugFlag;
int32_t gFlashEffect;
int32_t gFlashIntensity[1];
uint8_t gCallbacksInitialized;
uint32_t gCallbackArray[5][4];
void *gSectorsCollidedArray;
uint32_t gStaticChunkCurrent;
static int32_t main_b_identity_words[8] = { 4096, 0, 4096, 0, 4096, 0, 0, 0 };
int32_t *pEGSMathIdentityMatrix = main_b_identity_words;

/* Guest-side callee stubs for the main-b guest wrappers (host tests only). */
static uint32_t main_b_guest_calls;
static uint32_t main_b_guest_last[5];
SF_TEST_EXPORT uint32_t sf_test_main_b_guest_calls(void) { return main_b_guest_calls; }
SF_TEST_EXPORT uint32_t sf_test_main_b_guest_arg(uint32_t index) { return index < 5u ? main_b_guest_last[index] : 0u; }
static void main_b_record(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    main_b_guest_calls++;
    main_b_guest_last[0] = a; main_b_guest_last[1] = b; main_b_guest_last[2] = c;
    main_b_guest_last[3] = d; main_b_guest_last[4] = e;
}
sint32 sf_DrawSync(sint32 mode) { main_b_record((uint32)mode, 0, 0, 0, 0); return 0; }
sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right) { main_b_record((uint32)(sint32)left, (uint32)(sint32)right, 0, 0, 0); return 0; }
sint32 sub_800C4B1C(sint16 a1, sint32 a2, sint32 a3) { main_b_record((uint32)(sint32)a1, (uint32)a2, (uint32)a3, 0, 0); return 0; }
/* Exported trampolines so tests can drive the native reconstructions. */
SF_TEST_EXPORT void sf_test_main_b_tile1(uint32_t *packet, uint32_t color, uint32_t xy) { EGSDisplayBuildTile1(packet, color, xy); }
SF_TEST_EXPORT int32_t sf_test_main_b_native(uint32_t which)
{
    static uint8_t scratch[64];
    main_b_calls = 0;
    switch (which) {
    case 0: EGSDisplayNoSort(); return 0;
    case 1: return EGSDisplayHAStart2(scratch, scratch, 1, 2);
    case 2: return EGSDisplayHAStart(scratch, scratch, 1);
    case 3: return EGSFrameRotateLocalYXZ(scratch, scratch);
    case 4: return EGSFrameSetRotationLocalYXZ(scratch, scratch);
    case 5: return EGSFrameSetIdentityRotationMatrix(scratch, scratch);
    case 6: return EGSFrameSetIdentityMatrix(scratch, 0);
    case 7: return EGSGeometry_ReverseTransformPoint(scratch, scratch, scratch);
    case 8: return EGSDeviceControllerStop();
    case 9: ResetMIDICallback(); return 0;
    case 10: gReverbOn = 5; gReverbWaiting = 5; ReverbOff(); return gReverbOn | gReverbWaiting;
    case 11: gRevDepth = 9; gReverbOn = 0; gReverbWaiting = 5; ReverbOn(); return gReverbOn * 16 + gReverbWaiting;
    case 12: gFaceCache = 0; EGSFastInitFaceList(); return gFaceCache == (void *)gFaceList;
    default: return -1;
    }
}
SF_TEST_EXPORT uint32_t sf_test_main_b_native_calls(void) { return main_b_calls; }

/* Batch 2-4 host storage and inert native callee stubs. */
uint16_t gLoadC, gLoadG, gLoadP;
char gErrorString[4];
void *gFogHeader;
uint32_t gFogFilePtr[1];
SfXABlock *gXABlock[6];
uint32_t gTextureAnimationList[1];
uint16_t gCameraID;
SfOrderingTable gOtbl[4];
SfCameraAnimView gCameraAnim;
int32_t gPacketAreaMallocSize, gPacketAreaSize, gPacketAreaSafeSize;
uint8_t *gOutPacket;
uint8_t *sf_packet_area_end[1];

void EGSDisplaySetupGTE(void *frame) { (void)frame; main_b_calls++; }
int32_t EGSFastCalculateZ(int32_t x, int32_t y, int32_t z) { (void)x; (void)y; (void)z; main_b_calls++; return 0; }
int32_t SsVabClose(int16_t vab) { (void)vab; main_b_calls++; return 0; }
void GsSetProjection(uint16_t h) { (void)h; main_b_calls++; }
int32_t EGSDisplayOnScreen(int32_t a, int32_t b) { (void)a; (void)b; main_b_calls++; return 0; }
int32_t EGSMathINT_VectorModulus(int32_t *vector, int32_t *output) { (void)vector; (void)output; main_b_calls++; return 0; }

int16_t gCurrentMovieVol;
int16_t gRevType;
int32_t gHasCD;
/* Underscore/event state and dependencies of the verified sound_b.c and pickup.c bodies. */
SfUnderscoreRecord *gPlayingMIDIUnderscore;
void *gPlayingMIDIUnderscoreBlock;
int16_t gUnderscoreID;
int32_t gMusicPaused;
int32_t gMusicNumPaused;
SfSoundEvent *gSEvent;
SfSoundEvent gEventQue[8];
const char SfEgsanimSourceFile[12] = "s/egsanim.c";
char SfEmptyString[1];
char SfPluralSuffix[2] = "s";
char *SfTakeAmmoFormat;
char *SfTakenText;
static SfSoundEvent *sf_test_unused_event;
SF_TEST_EXPORT void sf_test_main_b_set_unused_event(SfSoundEvent *event) { sf_test_unused_event = event; }
SfSoundEvent *GetUnusedEvent(void) { main_b_calls++; return sf_test_unused_event; }
void GetVoiceVolume(uint32_t vab, int16_t program, int16_t tone, int16_t volume, int16_t pan, int16_t *left, int16_t *right)
{
    (void)vab; (void)program; (void)tone; main_b_calls++;
    *left = volume;
    *right = pan;
}
void SsUtSetDetVVol(int16_t voice, int16_t left, int16_t right) { (void)voice; (void)left; (void)right; main_b_calls++; }
void sub_800F7AFC(int16_t seq, int16_t sep, int16_t left, int16_t right) { (void)seq; (void)sep; (void)left; (void)right; main_b_calls++; }
int16_t sub_800BFC68(void *block, int16_t id, int32_t volume, int16_t pan) { (void)block; (void)id; (void)volume; (void)pan; main_b_calls++; return 0; }
char *StringGetAmmoKind(int16_t item, uint8_t named, uint8_t plural) { (void)item; (void)named; (void)plural; main_b_calls++; return SfEmptyString; }
int32_t EGSGeometry_GetBoundingBox(void *a, void *b, int32_t *box) { (void)a; (void)b; (void)box; main_b_calls++; return 0; }
void *FindSoundEvent(int32_t a, int32_t b, int32_t c) { (void)a; (void)b; (void)c; main_b_calls++; return 0; }
void SsSetSerialAttr(int8_t s, int8_t attr, int8_t mode) { (void)s; (void)attr; (void)mode; main_b_calls++; }
void SsSetSerialVol(int8_t s, int16_t l, int16_t r) { (void)s; (void)l; (void)r; main_b_calls++; }
void *MatrixNormal_0(void *a, void *b) { (void)a; (void)b; main_b_calls++; return 0; }
void SsUtReverbOff(void) { main_b_calls++; }
int16_t SsUtSetReverbType(int16_t type) { (void)type; main_b_calls++; return 0; }
void SpuClearReverbWorkArea(int32_t mode) { (void)mode; main_b_calls++; }
void ReleaseAllSoundBlocks(void) { main_b_calls++; }
void SsEnd(void) { main_b_calls++; }
void SsQuit(void) { main_b_calls++; }
void SetSoundNote(void *block, int16_t a, int16_t b, int16_t c, int16_t d) { (void)block; (void)a; (void)b; (void)c; (void)d; main_b_calls++; }
void PickupAddUseMsg(int16_t id, int32_t kind) { (void)id; (void)kind; main_b_calls++; }

void *FindMasterAnim(void *a, int32_t b, uint32_t c) { static uint8_t master[64]; (void)a; (void)b; (void)c; main_b_calls++; return master; }
uint32_t gMIDIDesc[6];

/* Batch B3 host storage and stubs. */
SfHmdOt hmdOtbl[24];
uint8_t gIsStreamingFlag;
void GsSetView2(void *view) { (void)view; main_b_calls++; }
void GsClearOt(int32_t a, int32_t b, void *ot) { (void)a; (void)b; (void)ot; main_b_calls++; }
void *EGSMemMalloc(int32_t size) { (void)size; main_b_calls++; return 0; }
int32_t EGSFileClose(uint32_t *file) { (void)file; main_b_calls++; return 0; }
/* Host contract for EGSFileStreamPause (0x800DF6EC): the exact retail body in src/main/egsfile.c is
 * PS1-only (it stores three never-written stack bytes into the stream file); the host keeps this counting stub that
 * reports success (0), as the host callers always assumed (sfEGSFileStreamPauseStatus). */
int32_t EGSFileStreamPause(int32_t pause) { (void)pause; main_b_calls++; return 0; }
int32_t EGSFileOpen(const char *name, uint32_t *file) { (void)name; (void)file; main_b_calls++; return 1; }
int32_t EGSFileRead(SfFileR *file, void *buffer, uint32_t size, uint32_t *read) { (void)file; (void)buffer; (void)size; if (read) *read = 0; main_b_calls++; return 1; }
extern const char SfEgsHogSourceName[];
const char SfEgsHogSourceName[] = "s/egshog.c";
int32_t fileSetCdLocation(SfFileR *file) { (void)file; main_b_calls++; return 0; }
uint16_t *EGSDisplayGetSectorLightArray(int32_t sector) { (void)sector; main_b_calls++; return 0; }
uint8_t sf_counter_lock;
void *sf_counter_list;
uint32_t gVabBlock[16];

/* Batch B4 host storage and stubs. */
SfMainBCallback SfLockedStringCallback;
SfMainBCallback SfUseStringCallback;
SfMainBCallback SfKeyCallback;
SfMainBCallback SfBombCallback;
SfMainBCallback SfComputerCallback;
SfMainBCallback SfSwitchCallback;
SfMainBCallback gObjectInteractionCallback;
int32_t SfSaveGameState;
uint32_t mShadowRequestList;
SfMainBCallback SfPendingDisplayCallback;
int32_t SfGraphicsColorMode;
uint8_t SfByteFlags[256];
void (*SfFileCallback)(int32_t error);
int32_t FriendlyGobjSelectGroupEdge(int32_t a0, int32_t a1, int32_t a2) { (void)a0; (void)a1; (void)a2; main_b_calls++; return 0; }
/* Keep the host integer-address boundary; the PS1 edge dispatcher uses pointers. */
int32_t FriendlyGobjSelectEdgeGroup2(int32_t a0, int32_t a1)
{
    return FriendlyGobjSelectGroupEdge(a0, a1, a1 + 216);
}

int32_t FriendlyGobjSelectEdgeGroup3(int32_t a0, int32_t a1)
{
    return FriendlyGobjSelectGroupEdge(a0, a1, a1 + 324);
}

int32_t FriendlyGobjSelectEdgeGroup4(int32_t a0, int32_t a1)
{
    return FriendlyGobjSelectGroupEdge(a0, a1, a1 + 432);
}

void FriendlyGobjCollectEdges(void *object) { (void)object; main_b_calls++; }

/* Batch B5 host stubs (scratchpad-call callees). */
void FriendlyGobjQueryHotBoxes(void *gobj) { (void)gobj; main_b_calls++; }
void FriendlyGobjSnapToFloor(void *gobj) { (void)gobj; main_b_calls++; }
void sub_80087E64(void) { main_b_calls++; }
void GobjCollideLoop(void *gobj) { (void)gobj; main_b_calls++; }

/* Batch B6 host storage. */
int16_t SfHalf_801164D8;
int16_t SfHalf_801164DA;
uint16_t SfFlags_8012D69E[1];
SfRecord12 SfRecords_80122328[8];
SfRecord12 *SfWord_80116870;
SfRecord12 *SfWord_80116874;

/* Batch B7 host stub. */
void sub_800DE958(int32_t *box, uint32_t *matrix, void *out) { (void)box; (void)matrix; (void)out; main_b_calls++; }

/* Batch B8 host storage and stubs. */
SfScreenXY SfScreenOffset;
uint32_t gHADoneCallback;
int32_t dTicks[1];
long gDLA_npc_gun_flash[45];
void GsInitGraph(int32_t width, int32_t height, int32_t mode, int32_t dither, int32_t vram) { (void)width; (void)height; (void)mode; (void)dither; (void)vram; main_b_calls++; }
void GsInitGraph2(int32_t width, int32_t height, int32_t mode, int32_t dither, int32_t vram) { (void)width; (void)height; (void)mode; (void)dither; (void)vram; main_b_calls++; }
void GsDefDispBuff(int32_t x0, int32_t y0, int32_t x1, int32_t y1) { (void)x0; (void)y0; (void)x1; (void)y1; main_b_calls++; }
void GsInit3D(void) { main_b_calls++; }
int32_t VSync(int32_t mode) { (void)mode; main_b_calls++; return 0; }
int32_t ResetGraph(int32_t mode) { (void)mode; main_b_calls++; return 0; }
int32_t ClearImage(SfClearRect *rect, int32_t r, int32_t g, int32_t b) { (void)rect; (void)r; (void)g; (void)b; main_b_calls++; return 0; }
int32_t LoadImage(SfClearRect *rect, uint32_t *pixels) { (void)rect; (void)pixels; main_b_calls++; return 0; }
SfShadowPacket mShadowPool[6];
uint32_t mShadowTexture[128];
uint8_t ShadowUpdateObject(uint32_t object, SfShadowPacket *packet, int32_t mode) { (void)object; (void)packet; (void)mode; main_b_calls++; return 0; }
void EGSDisplayHAnimate(uint8_t *display, uint8_t *object, int32_t a2) { (void)display; (void)object; (void)a2; main_b_calls++; }
int32_t EGSDisplayGetSectorBox(int16_t *definition, int32_t *box) { (void)definition; (void)box; main_b_calls++; return 0; }

/* Shape-clone sweep A host storage and stubs. */
uint32_t SfWord_80116474;
int16_t SfHalf_80116484;
uint32_t SfWord_8011694C;
uint8_t SfByte_80119440[256];
unsigned char SfByte_8011692C;
char SfByte_8010B694[256];
int32_t mCurWeaponAnimIdx;
uint32_t mPointSrcLights[8];
char taserTargetBone;
void *SfCobjInfoUnusedListAddr;
void ObjectAmbientSndRemove(char *name, int a1, int a2, int a3) { (void)name; (void)a1; (void)a2; (void)a3; main_b_calls++; }
int TargetPickForGobj(char *target) { (void)target; main_b_calls++; return 0; }
void SoundPlayRandomXAFromTable(uint8_t *gobj, int32_t all) { (void)gobj; (void)all; main_b_calls++; }
int32_t CollisionGobjUpdatePushMotion(void) { main_b_calls++; return 0; }
/* Counterpart reconstruction host storage and stubs. */
int32_t SfWord_801163E8;
uint32_t SfWord_801163EC;
uint8_t SfByte_80121FEA[52 * 16];
const char *SfWord_80116154 = "";
const char SfText_8001397C[] = "";
const char SfText_801165D8[] = "";
SfListAddNode32 SfData_80122A88[850];
int16_t SsVabTransCompleted(int16_t immediate) { (void)immediate; main_b_calls++; return 0; }
int32_t EGSFileOpenPC(int32_t a0, const char *name, uint32_t *file) { (void)a0; (void)name; (void)file; main_b_calls++; return 1; }
int32_t SfWord_8011683C;
int16_t SfHalf_8012175A[3 * 64];
void EGSMathFIX_VectorScaleForMultiplication(int32_t *in, int32_t *out) { (void)in; (void)out; main_b_calls++; }
void sub_80025204(int16_t player, int32_t message) { (void)player; (void)message; main_b_calls++; }
int32_t SfWord_80116840;
uint8_t SfHalf_80121758[6 * 64];
uint8_t SfHalf_80121738[8 * 64];
uint8_t SfData_80122478[64 * 8];
uint8_t SfData_80122658[2 * 34];
uint8_t SfData_80132BE0[256];
int16_t SfHalf_80116858[3];
uint8_t SfData_8012D698[3 * 256];
void *sf_host_display_cameras(void);
void *sf_host_display_cameras(void) { return SfData_8012D698; }
void PickupDeleteUseMsgSlot(int32_t index) { (void)index; main_b_calls++; }
void PickupDeletePendingSlot(int32_t index, int16_t id) { (void)index; (void)id; main_b_calls++; }
void sub_800F6324(void) { main_b_calls++; }
void SsInit(void) { main_b_calls++; }
void SsSetTableSize(uint8_t *table, int16_t s_max, int16_t t_max) { (void)table; (void)s_max; (void)t_max; main_b_calls++; }
void SsSetMVol(int16_t left, int16_t right) { (void)left; (void)right; main_b_calls++; }
void SsSetTickMode(int32_t mode) { (void)mode; main_b_calls++; }
uint8_t SfData_8013D560[20 * 16];
uint8_t SfData_801550E0[4096];
void SsSeqClose(int16_t access) { (void)access; main_b_calls++; }
void SsSepClose(int16_t access) { (void)access; main_b_calls++; }
void SsSetMarkCallback(int16_t access, int16_t sep, void *callback) { (void)access; (void)sep; (void)callback; main_b_calls++; }
int16_t SsIsEos(int16_t access, int16_t sep) { (void)access; (void)sep; main_b_calls++; return 0; }
void SsSepPause(int16_t access, int16_t sep) { (void)access; (void)sep; main_b_calls++; }
void SsSepReplay(int16_t access, int16_t sep) { (void)access; (void)sep; main_b_calls++; }
void EnterCriticalSection(void) { main_b_calls++; }
void ExitCriticalSection(void) { main_b_calls++; }
uint8_t SfByte_80130D08[32];
int16_t SsVabOpenHeadSticky(uint8_t *header, int16_t vab, uint32_t spu_address) { (void)header; (void)spu_address; main_b_calls++; return vab; }
int16_t SsVabTransBody(uint8_t *body, int16_t vab) { (void)body; main_b_calls++; return vab; }
int16_t SsVabTransBodyPartly(uint8_t *body, uint32_t size, int16_t vab) { (void)body; (void)size; main_b_calls++; return vab; }
uint32_t SfWord_8010DECC[16];

const char SfEgstexSourceFile[11] = "s/egstex.c";
void *SfWord_801165E0;
int16_t SfHalf_801165E4;
uint32_t SfData_80122830[200]; /* 50 slots at host pointer width */
const char SfCasSourceFile[8] = "s/cas.c";
void sub_8005FBCC(uint8_t *npc) { (void)npc; main_b_calls++; }
uint8_t SfAnimateAimRequests[96 * 16];
void PickupObjectSet(int32_t slot, int32_t category, int32_t item, uint32_t amount, int32_t flags) { (void)slot; (void)category; (void)item; (void)amount; (void)flags; main_b_calls++; }
void sub_80076C58(void *ctx, int32_t mode, int32_t flags) { (void)ctx; (void)mode; (void)flags; main_b_calls++; }
void EGSDisplaySectorLight(uint32_t sector, int32_t light, uint8_t on) { (void)sector; (void)light; (void)on; main_b_calls++; }
void EGSDisplayKillAnimatedLight(uint32_t sector, int32_t light) { (void)sector; (void)light; main_b_calls++; }
const int32_t SfCollisionZeroQuad[4] = { 0, 0, 0, 0 };
void CollisionGobjApplyBounce(uint8_t *gobj) { (void)gobj; main_b_calls++; }
void GsSortClear(int32_t red, int32_t green, int32_t blue, void *ot) { (void)red; (void)green; (void)blue; (void)ot; main_b_calls++; }
uint8_t SfParticleFloorCounts[21];
int16_t SfParticleFloorHeights[21][7];
char *SfWord_80116194;
char *SfWord_8011619C;
char *SfWord_801161A8;
char *SfWord_801161AC;
char *SfWord_801161B0;
char *SfWord_801161BC;
char *SfWord_801161C0;
int32_t SfWord_8011643C;
int32_t SfWord_8011687C;
int32_t SfXAStartPosition;
int32_t SfXAChannel;
int32_t SfWord_80116434;
int16_t SfDisplayBufferIndex;
void *SfDisplayGammaOts[8]; /* two host-sized 20-byte PS1 ordering tables */
#ifdef SF_PROTOTYPE_19981111
int32_t PathSetPositionToPoint(void *actor, uint32_t point) { (void)actor; (void)point; main_b_calls++; return 0; }
#endif

/* Counterpart round 13 host storage and stubs. */
uint32_t SfSpriteInterfaceNames[64];
struct { uint8_t r, g, b, pad; } SfSpriteInterfaceColor;
struct { int32_t x, y, z, pad; } SfHmdDefaultBoxMin, SfHmdDefaultBoxMax;
void EGSAnimHMDLink(void *anim, void *model, int32_t animations, int32_t link) { (void)anim; (void)model; (void)animations; (void)link; main_b_calls++; }
/* Counterpart round 14 host storage and stubs. */
uint32_t *SfNpcObjectiveState;
int32_t SfNpcInnocentKills;
void NPCHazmatStopAndDestroy(int16_t id, int16_t by) { (void)id; (void)by; main_b_calls++; }
void sub_80017970(int16_t objective, int32_t message, int32_t mode) { (void)objective; (void)message; (void)mode; main_b_calls++; }
/* Counterpart round 15 host storage and stubs. */
uint32_t losHitCount;
uint8_t losHitArray[1600];
uint8_t SfLosSkipNearStatic;
uint32_t SfRadarLinePolysB[4][6];
uint32_t SfRadarLinePolysC[6][6];
int32_t SfRadarPolyColor;
int32_t SfRadarLineColor;
uint16_t SfRadarTextIds[3];
uint16_t SfWeaponRoundsStringId;
uint8_t SfCasHipTableDirty;
uint8_t SfCasHipTable[14][4];
void CollisionGobjPhysicsStep(uint8_t *gobj) { (void)gobj; main_b_calls++; }
uint32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z) { (void)x; (void)y; (void)z; main_b_calls++; return 0; }

/* Counterpart round 16 host storage and stubs. */
uint32_t losSectorHitCount;
uint8_t losSectorHitArray[160];
uint8_t NPCNumEnemyAlive;
int16_t SfParticleActiveCount;
int32_t SfParticleGlowPhase;
int32_t SfParticleGlowCount;
int16_t SfCameraHeightAbs;
uint32_t EGSDisplayFogPrimColor(uint32_t primitive, int32_t depth) { (void)primitive; (void)depth; main_b_calls++; return 0; }
int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(void *ray, void *face, void *point, void *normal)
{
    (void)ray; (void)face; (void)point; (void)normal; main_b_calls++; return 0;
}uint8_t *SfHostLosHitArray(void) { return losHitArray; }
int32_t gTaserGobjID;
int32_t SfTaserTip[4];
int32_t SfTaserTipStart[4];
int32_t SfTaserDirection[3];
int16_t SfTaserLength;
int16_t SfTaserLengthStart;
int16_t SfTaserSegments;
uint8_t *SfTaserGroup;
uint8_t *SfTaserShooter;
uint8_t SfTaserPlayerAnim;
uint8_t SfTaserSniperMode;
uint8_t *SfHostParticlePool(void) { extern uint8_t SfParticlePool[]; return SfParticlePool; }
long gMultiTextures[81];
int32_t SfParticleShift;
int16_t SfNpcGenLastId;
uint32_t SfNpcGenLastTick;
uint8_t gNPCLevelAlertFlag;
uint8_t direction;
uint8_t NPCLevelAlertGenDelay;
int32_t NPCGenerate(int32_t generator) { (void)generator; return 0; }
int32_t ParticleUpdateMovement(uint8_t *group, void *particle) { (void)group; (void)particle; return 1; }
int32_t npcVisibilityDistance;
int32_t gPlayerFlashlight;
int32_t SfNpcViewOrigin[4];
int32_t *sf_host_npc_view_origin(void) { return SfNpcViewOrigin; }

uint32_t SfSniperZoomBars[72];
int16_t gSniperGobjHit = -1;
int32_t SfSniperLockTick;
uint16_t SfSniperTextId;
uint16_t SfSniperZoom;
uint8_t SfSniperZoomShown;
uint8_t SfSniperLastPart;
uint8_t gSpareTextWindow;
char *gTargetLockMsg;
char *gHeadMsg;
char *gWeaponMsg;
char *gHandMsg;
char *gBodyMsg;
char *gLimbMsg;
char *gTargetFmt;
char *gZoomFmt;

uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags)
{
    (void)window;
    (void)text;
    (void)time;
    (void)flags;
    return 0;
}

void NPCIQEveryFrame(uint8_t *gobj) { (void)gobj; main_b_calls++; }
void sub_80062220(uint8_t *gobj) { (void)gobj; main_b_calls++; }
void NPCUpdateUseMsgRange(uint8_t *gobj) { (void)gobj; main_b_calls++; }
void sub_80058BC0(int32_t id) { (void)id; main_b_calls++; }
/* SysInit (0x80014D6C) host stand-ins. */
uint8_t sf_upstream_heap_boundary[4];
uint8_t gLevelReady;
void BreakDraw(void) {}
void ShadowInit(void) {}
void SfInitOvl_8014D7AC(uint8_t mode) { (void)mode; }

/* Round 25 global stand-ins. */
uint32_t SfWord_80116468;
uint8_t SfByte_8011646C;
uint8_t SfByte_8011646D;
int16_t SfHalf_801165CA[1];
int16_t SfHalf_801168C4;
int16_t SfHalf_80116A92;
void sub_8003B030(void) { main_b_calls++; }
int32_t iSndGetLevelQuip(int32_t a, int32_t b) { (void)a; (void)b; main_b_calls++; return 0; }
void TextExpireStringChain(uint32_t text) { (void)text; main_b_calls++; }
void TextAlignStringLines(uint8_t *text) { (void)text; main_b_calls++; }

/* Round 26 stand-ins. */
int16_t gMovieInfo[12];
uint8_t SfByte_8011691C;
int16_t SfHalf_80116384[64];
void CameraUpdateInstance(SfAddress camera) { (void)camera; main_b_calls++; }
void ObjectAimModeEnter(int32_t mode) { (void)mode; main_b_calls++; }
void ObjectAimModeExit(void) { main_b_calls++; }
void ParticleFire(int32_t owner, int32_t *position, int32_t radius, uint32_t color, int32_t a4, int32_t a5, int32_t a6)
{
    (void)owner;
    (void)position;
    (void)radius;
    (void)color;
    (void)a4;
    (void)a5;
    (void)a6;
    main_b_calls++;
}

/* Round 45 stand-ins */
uint16_t D_8010C898[22] = {100, 100, 100, 100, 100, 100, 100, 150, 150, 150, 150, 150, 150, 150, 200, 200, 200, 200, 200, 200, 100, 0};
uint8_t SfNpcLiveCountSide0;
uint8_t SfNpcLiveCountSide1;

/* Round 44 stand-ins */
int8_t mExciteLevelModTable[12] = {10, 6, 6, 6, 10, 0, 1, 25, 25, 75, 25, 0};

/* Round 43 stand-ins (PsyQ libsnd names, host only) */
int32_t SsVoKeyOn(int32_t vab_prog, int32_t pitch, uint16_t left, uint16_t right) { (void)vab_prog; (void)pitch; (void)left; (void)right; main_b_calls++; return 0; }
int16_t SsVoiceCheck(int32_t voice, int32_t vab_prog, int16_t note) { (void)voice; (void)vab_prog; (void)note; main_b_calls++; return 0; }
void SsUtChangeADSR(int16_t voice, int16_t vab, int16_t prog, int16_t note, uint16_t adsr1, uint16_t adsr2) { (void)voice; (void)vab; (void)prog; (void)note; (void)adsr1; (void)adsr2; main_b_calls++; }
void SsUtKeyOffV(int16_t voice) { (void)voice; main_b_calls++; }
void SsSeqSetVol(int16_t seq, int16_t left, int16_t right) { (void)seq; (void)left; (void)right; main_b_calls++; }
void SsSeqPlay(int16_t seq, int8_t mode, int16_t count) { (void)seq; (void)mode; (void)count; main_b_calls++; }
void SsSepPlay(int16_t seq, int16_t sep, int8_t mode, int16_t count) { (void)seq; (void)sep; (void)mode; (void)count; main_b_calls++; }

/* Round 41 stand-ins */
void UseObject(int32_t id) { (void)id; main_b_calls++; }
void SysPlayXA(int32_t track, int32_t a1, int32_t a2) { (void)track; (void)a1; (void)a2; main_b_calls++; }
void ELEVATORObjInit(uint8_t *gobj, int32_t type) { (void)gobj; (void)type; main_b_calls++; }
void DoorLiftMoveUpdate(uint8_t *gobj, int32_t type) { (void)gobj; (void)type; main_b_calls++; }
void DoorLiftStart(uint8_t *gobj, int32_t type) { (void)gobj; (void)type; main_b_calls++; }

/* Round 40 stand-ins */
static int32_t sf_host_tracer_vecs[2][4];
int32_t *sf_host_tracer_vec(int32_t which) { return sf_host_tracer_vecs[which & 1]; }
void sf_host_tracer_display(uint32_t *display) { *display = 0; }
void sf_host_tracer_line(uint32_t *packet, uint32_t color, int32_t gouraud) { (void)packet; (void)color; (void)gouraud; }
void sf_host_tracer_add_poly(uint32_t display, uint32_t *poly) { (void)display; (void)poly; }

/* Round 39 stand-ins */
void *SfParticleViewMatrixRef;
int32_t *sf_host_fire_light_pos(void) { extern int32_t SfFireLightPos[4]; return SfFireLightPos; }

/* Round 38 stand-ins */
uint8_t SfData_80116564[6];
int32_t PadGetState(int32_t port) { (void)port; main_b_calls++; return 0; }
int32_t PadInfoMode(int32_t port, int32_t term, int32_t offs) { (void)port; (void)term; (void)offs; main_b_calls++; return 0; }
int32_t PadSetActAlign(int32_t port, uint8_t *table) { (void)port; (void)table; main_b_calls++; return 0; }
void PadSetAct(int32_t port, uint8_t *table, int32_t len) { (void)port; (void)table; (void)len; main_b_calls++; }

/* Round 37 stand-ins */
uint8_t SfByte_80116868[8];
void OuterProduct0(void *a, void *b, void *out) { (void)a; (void)b; (void)out; main_b_calls++; }
int32_t ShadowCalculateProjectionMatrix(void *normal, void *matrix) { (void)normal; (void)matrix; main_b_calls++; return 0; }
void CollisionGobjClassifyLanding(uint8_t *gobj) { (void)gobj; main_b_calls++; }

/* Round 36 stand-ins */
uint8_t SfByte_80116B7C;
int32_t SfWord_80127DA0;
void WeaponTaser(void *obj, int32_t arg) { (void)obj; (void)arg; main_b_calls++; }
void sub_80024190(int32_t on) { (void)on; main_b_calls++; }

/* Round 35 stand-ins */
#ifdef SF_PROTOTYPE_19981111
/* overlay_movie.c is not linked into the prototype host build. */
int32_t MovieSetStreamBufferNumSectors(int32_t sectors) { (void)sectors; main_b_calls++; return 0; }
uint32_t MovieSetDoubleDecodeBuffers(uint8_t enable) { (void)enable; main_b_calls++; return 0; }
#endif
uint8_t gPlayerOnFireFlag;
uint32_t SfData_8013D4C0[39];
char SfData_80010050[4];
char SfData_800100A8[4];
char SfData_800100B4[4];
char SfData_80115C70[1];
uint16_t SfHalf_80115F8A;
char *SfWord_80116370[1];
void sub_8005898C(int32_t id) { (void)id; main_b_calls++; }
int32_t sub_800501F8(int16_t id) { (void)id; main_b_calls++; return 0; }
void SysStopMovie(void) { main_b_calls++; }
int32_t MovieOpen(char *path, int32_t channel, int32_t halfSize, int32_t a3, void (*done)(void), uint8_t *buf, int32_t size) { (void)path; (void)channel; (void)halfSize; (void)a3; (void)done; (void)buf; (void)size; main_b_calls++; return 0; }
/* Round 34 stand-ins */
int16_t gSniperGobjBoxHit;
uint16_t SfHalf_80115E98;
char *gHeadShotMsg[1];
uint8_t **SfHostLosHitsSorted(void) { extern uint8_t *losHitsSorted[]; return losHitsSorted; }
/* Round 33 stand-ins */
uint8_t SfByte_801164ED;
int32_t SfWord_80116448;
void SetDrawMode(void *p, int dfe, int dtd, int tpage, void *tw) { (void)p; (void)dfe; (void)dtd; (void)tpage; (void)tw; main_b_calls++; }
uint32_t EGSDisplayFindAnimBoneVertexNearAndFacing(void *anim, int32_t bone, int32_t *in, int32_t *out) { (void)anim; (void)bone; (void)in; (void)out; main_b_calls++; return 0; }
uint32_t EGSDisplayFindHMDBoneNormalFacing(void *hmd, int32_t bone, int32_t *in, void *anim) { (void)hmd; (void)bone; (void)in; (void)anim; main_b_calls++; return 0; }

/* Round 32 stand-ins */
const char SfParticleSourceFile[13] = "s/particle.c";
int16_t SfHalf_801166EC;
int16_t SfHalf_801166FC;
int16_t particleBreathFlag;
uint8_t particleFireWaveFlag;
int32_t SfWord_801166E0;
int32_t SfWord_80116B80;
uint8_t SfByte_80116ACE;
int32_t gPointSourceArray[110];
uint8_t gGabeInCamera;
int32_t gPointSourceHMD;
extern uint8_t *SfFireLightGroup;
uint8_t **sf_host_fire_light_group(void) { return &SfFireLightGroup; }
/* Round 31 stand-ins */
uint32_t SfSaveBlockView[64];
uint32_t gJoyMap[8];
uint8_t SfByte_801168D0;
int32_t SfWord_801163B4;
uint32_t SfTextCameraParamsInit[4];
uint32_t SfTextCameraView;
void *gTextCamera;
uint32_t SfTextLines[60];
uint32_t SfTextBackdropPoly[6];
uint32_t SfTextSprites[1320];
int32_t SfWord_801160D0;
int16_t SfHalf_801160D4;
int32_t SfWord_80116828;
void SaveCopyGameStateToSOL(void) {}
int32_t EGSCameraCreate(int32_t a0, void *params, int32_t a2, void *view, int32_t a4, int32_t a5, int32_t a6, void **camera) { (void)a0; (void)params; (void)a2; (void)view; (void)a4; (void)a5; (void)a6; (void)camera; return 0; }
void TextSpriteInitialize(uint8_t *sprites, int32_t count) { (void)sprites; (void)count; }
/* Round 30 stand-ins */
struct { int16_t x, y, w, h; } SfTextStringRectBox;

/* Round 29 stand-ins. */
const char SfCommonPathFormat[16] = "\\COMMON\\%s;1";
const char SfLevelPathFormat[12] = "\\%s\\%s;1";
char SfRoundsInfiniteText[2] = " ";
int16_t gLoopsPaused;
struct SfInterfaceSlideRowHost {
    int32_t values[4];
    uint8_t pad[20];
} SfInterfaceSlideRows[4];

/* Round 28 stand-ins. */
const char SfOverlayPathFormat[12] = "\\BIN\\%s;1";
uint8_t gSoundFootstep[32];
int32_t mFootFx;
struct SfTargetCasSlotHost {
    int16_t id;
    int16_t pad;
    uint32_t tick;
} SfTargetCasSlots[8];

/* Round 27 stand-ins. */
uint16_t SfHalf_80121764[27];
uint8_t SfByte_8012179C[27];
uint32_t SfWord_80116B20;
uint32_t SfWord_80116B2C;
uint16_t SfHalf_80116834;
uint8_t SfByte_80116838;
uint8_t SfByte_80116844;
uint8_t SfByte_80116848;
uint8_t SfByte_80116960;
uint8_t *SfWord_8012B8A0[1];
uint32_t SfWord_801160D8;
uint8_t SfByte_801168D8;
const char SfTextSourceFile[12] = {0};
uint32_t sub_8008507C(uint8_t *window, char *str, int32_t ticks, void *sprites, int16_t *x, int16_t *y)
{
    (void)window;
    (void)str;
    (void)ticks;
    (void)sprites;
    (void)x;
    (void)y;
    main_b_calls++;
    return 0xFFFFu;
}
void LevelDoEOLMovie(int32_t movie) { (void)movie; main_b_calls++; }

/* Round 35 stand-in kept last: earlier helpers use 'bone' as a parameter name. */
uint8_t bone[4][4];

/* Round 49 stand-ins */
uint32_t dummyCobjInfo[5];

/* Round 50 stand-ins */
int32_t SfWord_80116B4C = -1;
uint8_t SfData_80118438[4];
uint8_t D_80103E38[68];
uint8_t D_80103E7C[68];
uint8_t D_80103EC0[68];
void GameCameraSetModeDeath(int32_t mode, int32_t view, uint8_t *gobj, int32_t a3, void *eye, void *look, uint8_t *slot, int32_t flag)
{ (void)mode; (void)view; (void)gobj; (void)a3; (void)eye; (void)look; (void)slot; (void)flag; main_b_calls++; }

/* Round 52 stand-ins */
uint8_t SfData_80130C98[4];
uint8_t SfData_8012DB60[32];
void *SfData_80116A34;
int32_t SfData_8012C160[3];
int16_t SfHalf_80116B38;
uint32_t D_80128040[5];
int32_t LOSVectorNormal(void *v, void *out) { (void)v; (void)out; main_b_calls++; return 0; }
void sub_800CD35C(void *frame) { (void)frame; main_b_calls++; }
void EGSDisplayLOSSectorPolys(int32_t sector, uint8_t steep, uint8_t arg2) { (void)sector; (void)steep; (void)arg2; main_b_calls++; }

/* Round 53 stand-ins */
void KeyDroppedByNPC(void *npc) { (void)npc; main_b_calls++; }
void SfOvlEntry_8014EDBC(void *key) { (void)key; main_b_calls++; }

/* Round 54 stand-ins */
void NPCDamagedByPC(int32_t id) { (void)id; main_b_calls++; }
int32_t sub_8006090C(int32_t id, int32_t from, void *dir) { (void)id; (void)from; (void)dir; main_b_calls++; return 0; }
void AnimateGobjElectrocute(void *gobj) { (void)gobj; main_b_calls++; }
uint32_t SfDamageHitPoint[4];
uint32_t SfDamageBlastOrigin[4];
uint8_t SfByte_801168D1;

/* Round 55 stand-ins */
void InterfaceScrollWeaponStrip(int32_t weapon, int32_t dir) { (void)weapon; (void)dir; main_b_calls++; }
void InterfaceDestroyWeaponStrip(void) { main_b_calls++; }
uint8_t SfLosQuickLength;
int32_t SfWeaponSelectHoldCount;
int32_t SfWeaponSelectSavedJoyMode;
uint8_t SfWeaponSelectMoved;
int32_t SfWeaponShownWeapon;
char SfWeaponSelectBlankText[4];
uint32_t SfWeaponSelectBoxes[18];
uint32_t SfWeaponSelectLines[12];
SfSpriteMulti SfWeaponIconMultis[256];
SfSpriteMulti SfWeaponStripMultis[7];

/* Round 57 stand-ins */
int32_t sWindowArray[6];
int32_t SfWord_80115EA4;
int32_t SfWord_80116658;
uint8_t SfByte_8011665C;
int32_t SfData_80116660[1];

/* Round 58 stand-ins */
const char SfPickupSourceFile[11] = "s/pickup.c";
void PickupShowStatusMsg(char *buffer, int32_t item) { (void)buffer; (void)item; main_b_calls++; }
void PickUpInventory(int32_t id) { (void)id; main_b_calls++; }

/* Round 59 stand-ins */
int32_t SfNpcIqMidGoal[4];
uint8_t *SfNpcGrenadeGobjs[2];
uint8_t SfByte_80116961;

/* Round 60 stand-ins */
uint8_t SfByte_80116AF0;
void (*SfWord_80116B34)(void);
const char *SfWord_8011634C;
void GameCameraFollowPlayerPath(void *gobj) { (void)gobj; main_b_calls++; }
void GameCameraTrackPathPair(void *gobj, void *target) { (void)gobj; (void)target; main_b_calls++; }
void PickupResumeUseMessages(void) { main_b_calls++; }
void SfOvlEntry_8015389C(void *gobj, int32_t mode) { (void)gobj; (void)mode; main_b_calls++; }
void EFFECTS2ObjDispatch(uint8_t *message) { (void)message; main_b_calls++; }
void sub_8002DE00(void *gobj, int32_t from) { (void)gobj; (void)from; main_b_calls++; }
void SfOvlEntry_8015037C(void *gobj, int16_t type) { (void)gobj; (void)type; main_b_calls++; }
void SfOvlEntry_80148BD4(void *obj) { (void)obj; main_b_calls++; }
void SfOvlEntry_80148588(void *obj) { (void)obj; main_b_calls++; }
void SfOvlEntry_80148B58(void *obj) { (void)obj; main_b_calls++; }
void SfOvlEntry_8014FA84(void *obj, int32_t type) { (void)obj; (void)type; main_b_calls++; }
int16_t SfHalf_80116750;
int16_t SfHalf_80116754;
int16_t SfHalf_80116758;
int16_t SfHalf_8011675C;
int16_t SfHalf_80116760;
int16_t SfHalf_80116764;
int16_t SfHalf_80116768;
int16_t SfHalf_8011676C;
int16_t SfHalf_80116770;
int16_t SfHalf_80116774;
uint16_t SfHalf_8011644E;
void EGSDisplaySortDamage(SfDamagePoly *poly, int32_t flag, uint32_t ot, uint8_t *verts) { (void)poly; (void)flag; (void)ot; (void)verts; main_b_calls++; }
int32_t iegsDisplay_800CF5AC(int32_t texture, void *out) { (void)texture; (void)out; main_b_calls++; return 1; }
void ParticleBuildGlass(void *particle, void *pos, void *edge, void *center, int32_t plane, int32_t textured) { (void)particle; (void)pos; (void)edge; (void)center; (void)plane; (void)textured; main_b_calls++; }
int32_t ParticleRangeMask(int32_t extent) { main_b_calls++; return extent; }
void ParticleGlassPaneCeiling(int32_t id, int32_t gobjId, void *min, void *max) { (void)id; (void)gobjId; (void)min; (void)max; main_b_calls++; }
void ParticleGlassPoint(int32_t id, int32_t gobjId, void *point) { (void)id; (void)gobjId; (void)point; main_b_calls++; }
int32_t SfWord_80116648;
int32_t SfWord_8011664C;
int32_t SfWord_80116650;
int32_t SfWord_80116654;
uint8_t SfByte_80116925;
int32_t SfWord_80116808;
int32_t SfWord_8011680C;
uint8_t SfByte_80116818;

/* SF1 publisher header batch (2026-12-06): host stand-ins for SoundSeqCallback, SetSoundPan, RegisterBox,
 * EGSDisplayDraw and TGTObjDispatch. Address views are inert byte storage; callees only count calls. */
uint8_t mCollisionBoxVertices[640];
uint8_t mCollisionBoxFaceFlags[60];
uint8_t mCollisionBoxFaces[2640];
uint8_t SfByte_8010DF8C[256];
uint8_t SfByte_8010DFAC[256];
uint8_t SfByte_8010DFCC[256];
uint8_t SfByte_8010DFEC[256];
uint8_t SfByte_80116422[256];
uint8_t SfByte_80116423[256];
uint8_t SfByte_801165BB[256];
uint8_t SfByte_80116860[256];
uint8_t SfByte_80116B70[256];
uint8_t SfData_80121FE8[256];
uint8_t SfData_80122400[256];
uint8_t SfData_80134238[256];
uint8_t SfHalf_80116420[256];
uint8_t SfOvlEntry_8013E578[256];
uint8_t SfOvlEntry_801468D8[256];
uint8_t SfOvlEntry_80146958[256];
uint8_t SfOvlEntry_80150C64[256];
uint8_t SfWord_8010DF0C[256];
uint8_t SfWord_80116540[256];
int32_t AddPrim(void) { main_b_calls++; return 0; }
int32_t EGSDeviceProtectedCall(void) { main_b_calls++; return 0; }
int32_t GetDispEnv(void) { main_b_calls++; return 0; }
int32_t GetPanChange(void) { main_b_calls++; return 0; }
int32_t GsSortBoxFill(void) { main_b_calls++; return 0; }
int32_t GsSwapDispBuff(void) { main_b_calls++; return 0; }
int32_t SetDispMask(void) { main_b_calls++; return 0; }
int32_t SetDrawArea(void) { main_b_calls++; return 0; }
int32_t SsChannelMute(void) { main_b_calls++; return 0; }
int32_t ObjectExplodeAndLaunch(void) { main_b_calls++; return 0; }
int32_t ObjectFireOn(void) { main_b_calls++; return 0; }
int32_t ObjectUpdateDamageState(void) { main_b_calls++; return 0; }
int32_t ObjectExplodeTwoPart(void) { main_b_calls++; return 0; }
int32_t DamageKillGobjWithKind(void) { main_b_calls++; return 0; }
int32_t sub_800E9C14(void) { main_b_calls++; return 0; }
uint8_t SfByte_801163B1;
uint8_t SfByte_80115CCA;
uint32_t SfData_80119398[1];
int32_t SfWord_8010BCA0;
int32_t **GameCameraFindRequest(void) { main_b_calls++; return 0; }
int32_t SfWord_80128DA0;
int16_t SfHalf_80128DA4;
int16_t SfHalf_80128DA6;
int16_t SfHalf_80128DA8;
void ObjectAmbientSndTick(void) { main_b_calls++; }
void CollisionTestPlaneContact(uint8_t *obj) { (void)obj; main_b_calls++; }
uint8_t CollisionPointInFace(uint8_t *a, int32_t b, int32_t c) { (void)a; (void)b; (void)c; main_b_calls++; return 0; }
void sub_800950C4(uint8_t *obj) { (void)obj; main_b_calls++; }
void CameraMapMoveToView(void *point, void *out) { (void)point; (void)out; main_b_calls++; }
uint32_t SfData_8011921C;
char *SfData_8010DE90[4];
void LevelRestartTimerCallback(void) { main_b_calls++; }
uint8_t SfByte_80115CC8;
uint8_t SfByte_80115CC9;
char *SfWord_801162DC;
uint32_t SfStreamRequests[270]; /* StreamRequest: 30 x 36-byte request slots */
int32_t DamageRadius(int32_t id, void *pos, int32_t damage, int32_t inner, int32_t outer, int32_t kind, int32_t self) { (void)id; (void)pos; (void)damage; (void)inner; (void)outer; (void)kind; (void)self; main_b_calls++; return 0; }
void SfOvlEntry_8014FD78(uint8_t *obj, int32_t type) { (void)obj; (void)type; main_b_calls++; }
uint32_t SfWord_8010C5F8;
void sub_800C1B54(int32_t channel) { (void)channel; main_b_calls++; }
void SfOvlEntry_801502F0(uint8_t *obj) { (void)obj; main_b_calls++; }
int32_t SfWord_80116640;
const char *SfWord_80116158 = "";
const char *SfWord_8011614C = "";
uint8_t SfByte_80116024;
int32_t SfWord_801167F0;
int32_t SfWord_801167F4;
int32_t SfWord_801167F8;
uint8_t SfByte_80116778;
int16_t SfHalf_8010CB1C[4];
void sub_80086830(void) { main_b_calls++; }
char SfData_80121718[64];
const char *SfWord_80116164 = "";
int32_t SfData_8011E8C8[30];
int32_t SfWord_80116804;
uint8_t SfByte_80116940;
uint8_t SfByte_801169F0;
char SfData_8013C720[32];
int16_t SfHalf_80116978;
SfMainBCallback SfWord_80116B04;
int16_t SfData_80116830[2];
void SysSoundScheduleExciteSong(void) { main_b_calls++; }
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/egsdisp.c). */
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
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/camera.c). */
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
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/weapon.c). */
void WeaponAddAmmo(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x80045554u, 2u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/stream.c). */
void StreamSynchronous(void)
{
    (void)sf_draft_call(0x80082724u, 0u, NULL);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/player.c). */
void iWeaponShootCB(void)
{
    (void)sf_draft_call(0x80025C04u, 0u, NULL);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/text.c). */
int32_t TextAddPersistentString(void * a0, void * a1, int32_t a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    return (int32_t)(uintptr_t)sf_draft_call(0x80085E04u, 4u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/sound.c). */
int32_t SysPlaySong(int32_t a0, int32_t a1, void * a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    return (int32_t)sf_draft_call(0x8006BC98u, 4u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/strings.c). */
void StringReplaceContactMeiXingMsg(int32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x8008BCACu, 1u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/particle.c). */
void ParticleHitWall(void * a0, void * a1, void * a2, uint32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x80050D1Cu, 4u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/terrain.c). */
int32_t GSDeleteAnim(uint32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    return (int32_t)(uintptr_t)sf_draft_call(0x80081E20u, 1u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/strings.c). */
uint16_t StringContactMeiXingMsg(void)
{
    return (uint16_t)(uintptr_t)sf_draft_call(0x8008BBCCu, 0u, 0);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/particle.c). */
void ParticleFree(void * a0, void * a1, int32_t a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x8004BEDCu, 4u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/terrain.c). */
void FlushSectorFromCache(int32_t a0)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)a0;
    (void)sf_draft_call(0x80081E80u, 1u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/npc.c). */
int32_t npcRequestKneelRelease(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    return (int32_t)sf_draft_call(0x80059108u, 1u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/particle.c). */
uint8_t * ParticleSparkShower(void * a0, void * a1, void * a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    return (uint8_t *)(uintptr_t)sf_draft_call(0x8005123Cu, 3u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/sound.c). */
void SysSoundPlayQueuedXA(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x8006CA74u, 2u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/npc.c). */
void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)npc;
    args[1] = (uint32_t)level;
    args[2] = (uint32_t)mode;
    args[3] = (uint32_t)force;
    (void)sf_draft_call(0x80059FCCu, 4u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/gtegeo.c). */
void GobjLOSLoop(void * a0, int32_t a1, int32_t a2)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    (void)sf_draft_call(0x80077FD8u, 3u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/particle.c). */
int32_t ParticleDamageDelay(int32_t a0, int32_t * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x8004CD24u, 2u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/damage.c). */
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
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/weapon.c). */
void WeaponDrop(void *weapon, int32_t mode)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)weapon;
    args[1] = (uint32_t)mode;
    (void)sf_draft_call(0x80045F84u, 2u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/sound.c). */
void SysSoundQueueXA(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x8006C9D4u, 2u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/gamecam.c). */
int32_t SfGameCameraModeRequest(uint8_t *enabled, int32_t mode, SfVector3 *position, int32_t extra)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)enabled;
    args[1] = (uint32_t)mode;
    args[2] = (uint32_t)(uintptr_t)position;
    args[3] = (uint32_t)extra;
    return (int32_t)sf_draft_call(0x80020990u, 4u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/gamecam.c). */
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
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/intrface.c). */
void InterfaceAddNPC(int32_t index)
{
    uint32_t args[1];
    args[0] = (uint32_t)index;
    (void)sf_draft_call(0x8003D000u, 1u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/text.c). */
uint32_t TextStatusMessage(const char * a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return sf_draft_call(0x80085D04u, 2u, args);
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
int32_t SfAnimateGobjRecoilSlot(void * a0, uint8_t * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    return (int32_t)(uintptr_t)sf_draft_call(0x8007E6CCu, 2u, args);
}
void FriendlyInit(void)
{
    (void)sf_draft_call(0x80087B10u, 0u, 0);
}
void SfCASNotify_80029924(void * a0, void * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x80029924u, 2u, args);
}
void SfCASApply_800297A8(void * a0, void * a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x800297A8u, 2u, args);
}
int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)first;
    args[2] = (uint32_t)second;
    return (int32_t)sf_draft_call(0x80048F3Cu, 3u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/cobj.c). */
void InitBxv2(void *box, uint8_t *faces, int32_t damage, uint32_t flags)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)box;
    args[1] = (uint32_t)(uintptr_t)faces;
    args[2] = (uint32_t)damage;
    args[3] = flags;
    (void)sf_draft_call(0x80076630u, 4u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/target.c). */
void TargetAcquire(void *gobj, int32_t mode)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)mode;
    (void)sf_draft_call(0x8003320Cu, 2u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/npc.c). */
void NPCInitSlot(uint8_t *gobj, int32_t slot)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)slot;
    (void)sf_draft_call(0x800654F4u, 2u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/cobj.c). */
void CobjHotboxSweepGabeSector(void)
{
    (void)sf_draft_call(0x80075E80u, 0u, NULL);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/movement.c). */
void MovementAddGobj(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    (void)sf_draft_call(0x800489F8u, 1u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/movement.c). */
void MovementCharacterRelative(int16_t id, void *arg)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)(uintptr_t)arg;
    (void)sf_draft_call(0x8004AC64u, 2u, args);
}

/* Existing host forwarding contract for the PS1-only matched routine. */
void MovementWorldRelative(int16_t id, void *arg)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)(uintptr_t)arg;
    (void)sf_draft_call(0x8004B57Cu, 2u, args);
}

/* Existing host forwarding contract for the recovered PS1 height helper. */
void MovementUpdateBodyHeights(uint8_t *gobj)
{
    uint32_t args[1];
    args[0] = (uint32_t)(uintptr_t)gobj;
    (void)sf_draft_call(0x80048B0Cu, 1u, args);
}

/* Preserve the existing host forwarding contract for the matched PS1 routine. */
void SetMasterVolume(int32_t a0, int32_t a1)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    (void)sf_draft_call(0x800C3814u, 2u, args);
}

void CollisionGobjReleaseModeGrabCAS(int16_t id, int32_t message)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)message;
    (void)sf_draft_call(0x8006F854u, 2u, args);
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

void SfSysStateApply(int32_t state, int32_t push)
{
    uint32_t args[2];
    args[0] = (uint32_t)state;
    args[1] = (uint32_t)push;
    (void)sf_draft_call(0x80015E80u, 2u, args);
}

uint8_t FriendlyGobjGetFoundEdge(uint8_t *gobj, int32_t a, int32_t b)
{
    uint32_t args[3];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)a;
    args[2] = (uint32_t)b;
    return (uint8_t)sf_draft_call(0x8008B164u, 3u, args);
}

/* Preserve the existing void host forwarding ABI for these PS1 routines. */
SF_API void MovementUpdateActions(uint8_t *gobj, uint8_t *cm)
{
    uint32_t args[2];
    args[0] = (uint32_t)(uintptr_t)gobj;
    args[1] = (uint32_t)(uintptr_t)cm;
    (void)sf_draft_call(0x8004A55Cu, 2u, args);
}

SF_API void MovementGobjInitCAS(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f)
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
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/snddrv.c). */
void SetSoundVol(uint32_t a0, int16_t a1, int16_t a2, int16_t a3, int16_t a4)
{
    uint32_t args[5];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    args[4] = (uint32_t)(uintptr_t)a4;
    (void)sf_draft_call(0x800C12E4u, 5u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/stream.c). */
void CheckStreamRequests(int32_t wait)
{
    uint32_t args[1];
    args[0] = (uint32_t)wait;
    (void)sf_draft_call(0x8008294Cu, 1u, args);
}
/* Host draft stand-in moved from main_a_retail_state.c: the matched retail body is PS1-only (src/main/text.c). */
int32_t TextReplaceString(uint16_t id, char *text)
{
    uint32_t args[2];
    args[0] = (uint32_t)id;
    args[1] = (uint32_t)(uintptr_t)text;
    return (int32_t)sf_draft_call(0x80086EA0u, 2u, args);
}
/* Host call boundary for TerrainUpdateActivation (PS1 definition in src/main/terrain.c). */
void TerrainUpdateActivation(uint8_t flag)
{
    uint32_t args[1];
    args[0] = (uint32_t)flag;
    (void)sf_draft_call(0x80080930u, 1u, args);
}
