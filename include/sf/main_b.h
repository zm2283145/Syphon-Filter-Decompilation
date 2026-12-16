#ifndef SF_MAIN_B_H
#define SF_MAIN_B_H
/* Declarations for retail MAIN routines at/above 0x80088000 (main-b).
 * Function and global names come from the prototype SIPHON.MAP where a
 * counterpart exists; names marked "authored" have no MAP counterpart.
 * Layouts are authored views of observed accesses, not original types. */

typedef struct SfHAnimation {
    uint32_t active;
    uint8_t unknown_04[168];
} SfHAnimation;

typedef struct SfDamagePoly {
    uint8_t unknown_00[32];
    uint32_t active_20;
    void *owner_24;
    uint8_t unknown_28[16];
} SfDamagePoly;

typedef struct SfImageSlot {
    uint32_t unknown_00;
    uint32_t active_04;
    uint8_t unknown_08[60];
} SfImageSlot;

typedef struct SfInfraredPacket {
    uint8_t unknown_00[6];
    uint16_t flags;
} SfInfraredPacket;

extern SfHAnimation gHAnimationArray[14];
extern SfDamagePoly gDamagePolys[60];
extern SfDamagePoly *gDamagePolyPtr;
extern SfImageSlot gImages[5];
extern SfImageSlot *gImagePtr;
extern uint8_t gFaceList[];
extern void *gFaceCache;
extern int16_t gRevDepth;
extern int16_t gReverbOn;
extern int16_t gReverbWaiting;

int32_t DrawSync(int32_t mode);
void PadStopCom(void);
void SsUtSetReverbDepth(int16_t left, int16_t right);
int32_t EGSMath_VectorApplyReverseMatrix(void *a, void *b, void *c);
int32_t EGSDisplayHAStart3(void *a, void *b, int32_t c, int32_t d, int32_t e);
int32_t EGSFrameRotateYXZ(void *frame, void *reference, void *angles);
int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles);
/* Matrix node prefix observed by the frame matrix setters. */
typedef struct SfFrameMatrixNode {
    SfMatrix32 matrix;
    SfAddress parent;
    uint8_t unknown_24[8];
    uint8_t dirty_2c;
} SfFrameMatrixNode;

SF_API int32_t EGSFrameSetRotationMatrix(SfFrame *frame, SfMatrix32 *reference, SfMatrix32 *matrix);
SF_API int32_t EGSFrameSetMatrix(SfFrame *frame, SfMatrix32 *reference, SfMatrix32 *matrix);
int32_t SoundSeqCallback(int16_t access, int16_t seq, int16_t data);
void EGSFaceListInit(void *list, int32_t count);
void EGSDisplayPacketAreaFree(void);

typedef struct SfAnimDetail {
    uint8_t unknown_00[10];
    uint8_t flags;
    uint8_t unknown_0b[5];
    struct SfAnimDetailOwner *owner;
} SfAnimDetail;

typedef struct SfAnimDetailOwner {
    uint8_t unknown_00[32];
    void *box;
    void *detail_box; /* AUTHORED name: EGSAnimShowDetailDef box source (+36) */
} SfAnimDetailOwner;

typedef struct SfFrameLink {
    uint8_t unknown_00[32];
    struct SfFrameLink *parent;
} SfFrameLink;

typedef struct SfGLine {
    uint8_t unknown_00[20];
    uint32_t node;
} SfGLine;

extern uint16_t gLoadC;
extern uint16_t gLoadG;
extern uint16_t gLoadP;
extern char gErrorString[];
extern void *gFogHeader;
extern uint32_t gFogFilePtr[];
typedef struct SfXABlock {
    int32_t id;
} SfXABlock;

extern SfXABlock *gXABlock[6];
#ifndef SF_PS1_MATCHING
/* PS1 builds get these from sf/upstream_reuse_addresses.h. */
extern uint32_t gVabBlock[16];
extern uint32_t gMIDIDesc[6];
#endif

int32_t EGSFileClose(uint32_t *file);
int32_t EGSAnimInitBox(SfAnimDetailOwner *owner, void *box);
int32_t EGSFrameRevolveYXZ(void *frame, void *reference, void *angles);

/* Reconstructed routines (src/main/egsdisp.c, egshmd.c, egsframe.c, egsgeom.c, snddrv.c and neighbours). */
void EGSDisplayBuildTile1(uint32_t *packet, uint32_t color, uint32_t xy);
void EGSDisplayNoSort(void);
int32_t EGSDisplayHAStart2(void *a, void *b, int32_t c, int32_t d);
int32_t EGSDisplayHAStart(void *a, void *b, int32_t c);
void EGSHAnimationInit(void);
void InitDamagePolys(void);
void InitImages(void);
void EGSFastInitFaceList(void);
void EGSDisplayInfraredOff(SfInfraredPacket *packet);
int32_t EGSFrameRotateLocalYXZ(void *frame, void *angles);
int32_t EGSFrameSetRotationLocalYXZ(void *frame, void *angles);
int32_t EGSFrameSetIdentityRotationMatrix(void *frame, void *reference);
int32_t EGSFrameSetIdentityMatrix(void *frame, void *reference);
int32_t EGSGeometry_ReverseTransformPoint(void *a, void *b, void *c);
int32_t EGSGeometry_TransformVector(const SfVector3 *input, SfMatrix32 *matrix, SfVector3 *output);
int32_t EGSDeviceControllerStop(void);
void ResetMIDICallback(void);
void ReverbOff(void);
void ReverbOn(void);

/* Batch 3-4 views (authored layouts). */

typedef struct SfDisplayView {
    uint8_t unknown_00[20];
    int32_t sort_mode_14;
    uint8_t unknown_18[116];
    uint32_t list_8c;
    uint32_t sprites_90;
    uint32_t glines_94;
    uint32_t polys_98;
} SfDisplayView;

typedef struct SfDisplaySprite {
    uint8_t unknown_00[40];
    uint32_t node_28;
} SfDisplaySprite;

typedef struct SfTextureAnimation {
    uint32_t node;
} SfTextureAnimation;

typedef struct SfAnimTransform {
    uint8_t unknown_00[12];
    void *frame_0c;
} SfAnimTransform;

typedef struct SfGunFlashOwner {
    uint8_t unknown_00[16];
    uint32_t *flash_10;
} SfGunFlashOwner;



typedef struct SfOrderingTable {
    uint32_t first;
    uint8_t unknown_04[16];
} SfOrderingTable;

extern uint32_t gTextureAnimationList[];
extern uint16_t gCameraID;
extern SfOrderingTable gOtbl[];

void EGSDisplaySetupGTE(void *frame);
int32_t EGSFastCalculateZ(int32_t x, int32_t y, int32_t z);
void EGSAnimGunFlash(SfGunFlashOwner *owner, int32_t a1, uint32_t color);



typedef struct SfSoundBlock {
    uint8_t unknown_00[4];
    uint32_t tones_address_04;
    int32_t vab_08;
    uint8_t count_0c;
} SfSoundBlock;

typedef struct SfHMDSector {
    uint32_t active_00;
    uint8_t unknown_04[12];
    struct SfHMDSectorModel *model_10;
} SfHMDSector;

typedef struct SfHMDSectorModel {
    uint8_t unknown_00[32];
    int16_t *sector_20;
} SfHMDSectorModel;

typedef struct SfNormalFace {
    uint8_t unknown_00[68];
    int32_t normal_44[4];
    uint8_t unit_54;
} SfNormalFace;

typedef struct SfFaceListUser {
    uint8_t unknown_00[8];
    void *anim_08;
    uint8_t unknown_0c[28];
} SfFaceListUser;

typedef struct SfCameraAnimView {
    uint8_t unknown_00[40];
    uint32_t model_28;
} SfCameraAnimView;

SF_API extern uint8_t *gObjPlayer;
extern SfCameraAnimView gCameraAnim;
extern int32_t gPacketAreaMallocSize;
extern int32_t gPacketAreaSize;
extern int32_t gPacketAreaSafeSize;
extern uint8_t *gOutPacket;
extern uint8_t *sf_packet_area_end[]; /* unsized: EGSDisplayPacketAreaMalloc stores it with lui/sw */

void StopAllSoundsInBlock(SfSoundBlock *block);
int32_t SsVabClose(int16_t vab);
void GsSetProjection(uint16_t h);
int32_t EGSDisplayOnScreen(int32_t a, int32_t b);
int32_t EGSGeometry_FaceGetNonUnitNormal(SfNormalFace *face);
int32_t EGSGeometryINT_VectorGetAngleFromXZPlane(const int32_t *vector, int32_t *angles);
int32_t EGSFrameCreate(void **frame, void *a1);
int32_t EGSFrameCreateNode(void *frame, void *a1);
int32_t EGSMathINT_VectorModulus(int32_t *vector, int32_t *output);
void FriendlyGobjUnNegateFaceListYs(void *object);

/* Reconstructed routines, batch 2-4. */
void EGSDisplayGetLoad(uint16_t *c, uint16_t *g, uint16_t *p, char **error);
void FileCloseFog(void);
int32_t NextFreeVAB(void);
int32_t NextFreeMIDI(void);
int32_t NextFreeXA(void);
int32_t EGSDisplayAddGLine(SfDisplayView *view, SfGLine *line);
int32_t EGSAnimHideDetailDef(SfAnimDetail *detail);
int32_t EGSMath_VectorScaleByPowerOf2(const int32_t *input, int32_t shift, int32_t *output);
int32_t EGSFrameRotateParentYXZ(SfFrame *frame, void *value);
int32_t EGSFrameRevolveParentYXZ(SfFrame *frame, void *value);
int32_t EGSFrameSetRotationParentYXZ(SfFrame *frame, void *value);
int32_t EGSFrameSetRotationMatrixParent(SfFrame *frame, void *value);
int32_t EGSFrameSetMatrixParent(SfFrame *frame, void *value);
int32_t EGSFrameSetPositionParent(SfFrame *frame, const SfVector3 *value);
int32_t EGSFrameMoveParent(SfFrame *frame, const SfVector3 *value);
int32_t EGSGeometry_VectorGetXZAngleFromXAxis(const int32_t *vector, int32_t *angle);
int32_t EGSGeometry_VectorGetXYAngleFromYAxis(const int32_t *vector, int32_t *angle);
int32_t EGSGeometry_VectorGetYZAngleFromZAxis(const int32_t *vector, int32_t *angle);
int32_t EGSGeometry_VectorGetXYAngleFromXAxis(const int32_t *vector, int32_t *angle);
int32_t EGSGeometry_VectorGetYZAngleFromYAxis(const int32_t *vector, int32_t *angle);
int32_t EGSDisplayDeleteGLine(SfDisplayView *view, SfGLine *line);
int32_t EGSDisplayAddSprite(SfDisplayView *view, SfDisplaySprite *sprite);
int32_t EGSDisplayDeleteSprite(SfDisplayView *view, SfDisplaySprite *sprite);
int32_t EGSDisplayAddPoly(SfDisplayView *view, uint32_t *poly);
int32_t EGSDisplayDeletePoly(SfDisplayView *view, uint32_t *poly);
int32_t EGSDisplayStopTextureAnimation(SfTextureAnimation *animation);
void EGSDisplayFlushCamera(SfDisplayView *view);
int32_t EGSAnimGetTransformedZ(SfAnimTransform *anim);
void EGSDisplayBuildPoly3FT(uint32_t *packet, uint32_t color, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
void EGSAnimGunFlash2(SfGunFlashOwner *owner, int32_t a1, uint32_t color);
SfXABlock *FindXAByID(int32_t id);
SfHAnimation *FindFreeHAnimation(void);
void EGSDisplayResetOTs(void);
void ReleaseOneSoundBlock(SfSoundBlock *block);
int32_t EGSAnimOnScreen(SfAnim *anim);
int32_t EGSGeometry_VectorToRotationMatrix(uint32_t vector, void *a1, void *a2);
int32_t EGSDisplayGetAnimSector(uint32_t anim);
int32_t EGSGeometryFIX_VectorGetAngleFromYZPlane(SfOffset4 *vector, int32_t *angle);
int32_t EGSGeometry_FaceGetUnitNormal(SfNormalFace *face);
int32_t EGSGeometryINT_VectorToAngleYX(const int32_t *vector, int32_t *angles);
int32_t EGSFrameCreateWithNode(void **frame, void *a1);
int32_t EGSGeometryINT_GetDistancePointToPoint(const int32_t *a, const int32_t *b, int32_t *distance);
int32_t EGSGeometryINT_GetXZDistancePoint2Point(const int32_t *a, const int32_t *b, int32_t *distance);
/* Batch 5-6 views and callees. */
void PlayMusicUnderscoreVolPan(void *block, int16_t id, int16_t volume, int16_t pan);
int32_t EGSGeometry_GetBoundingBox(void *a, void *b, int32_t *box);
int32_t EGSGeometry_IsIntersectPoint2UnrotBox(void *p, int32_t *box, void *a2, void *a3);
int32_t EGSGeometry_IsIntersectXZPoint2UnrotBox(const int32_t *p, const int32_t *box, int32_t margin, uint8_t *hit);
void *FindSoundEvent(int32_t a, int32_t b, int32_t c);
int32_t RemoveSoundEvent(void *event);
void SsSetSerialAttr(int8_t s, int8_t attr, int8_t mode);
void SsSetSerialVol(int8_t s, int16_t l, int16_t r);
extern int16_t gCurrentMovieVol;
int32_t EGSMath_RotationMatrixOrthonormalizeYXZ(void *a, void *b);
void *MatrixNormal_0(void *a, void *b);
typedef struct SfOrthoFrame {
    uint8_t unknown_00[32];
    struct SfOrthoNode *node;
} SfOrthoFrame;
typedef struct SfOrthoNode {
    uint8_t unknown_00[44];
    uint8_t dirty;
} SfOrthoNode;

extern int16_t gRevType;
extern int32_t gHasCD;
void SsUtReverbOff(void);
int16_t SsUtSetReverbType(int16_t type);
void SpuClearReverbWorkArea(int32_t mode);
void ReleaseAllSoundBlocks(void);
void UnprepareXA(void);
void SsEnd(void);
void SsQuit(void);
int32_t WhereIsThisFilePlease(char *name);
void StopSound(void *block, int16_t index);
void SetSoundNote(void *block, int16_t a, int16_t b, int16_t c, int16_t d);
typedef struct SfXARegister {
    int32_t id;
    char name_04[128];
    int32_t file_84;
} SfXARegister;

/* Reconstructed routines, batch 5-6. */
void PlayMusicUnderscoreVolPanByID(int32_t id, int32_t a, int32_t b, int32_t c);
void EGSDisplayBuildPoly4FTrans(uint32_t *packet, uint32_t color, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t mode);
int32_t EGSGeometry_IsIntersectPoint2BoundingBox(void *point, void *a, void *b, void *c, void *d);
int32_t EGSGeometry_IsIntersectXZPoint2BoundingBox(const int32_t *point, void *a, void *b, int32_t margin, uint8_t *hit);
void PrepareMovieSound(void);
int32_t EGSFrameRotationMatrixOrthonormalizeYXZ(SfOrthoFrame *frame);
int32_t EGSFrameRotationMatrixOrthonormalize(SfOrthoFrame *frame);
void ShutdownSound(void);
SfXARegister *SoundRegisterXA(SfXARegister *xa);
int32_t EGSCollideGetUntransformedBox(const SfAnim *anim, SfBounds *box);
int32_t EGSDisplayStartTextureAnimation(SfTextureAnimation *animation);
void SetSoundNoteByNum(uint32_t num, int16_t a, int16_t b, int16_t c, int16_t d);

/* Batch 8-9 views and callees. */
typedef struct SfSwitch { uint8_t flags; uint8_t pad; int16_t id; } SfSwitch;
typedef struct SfHAInfo { uint8_t unknown_00[4]; int16_t id_04; } SfHAInfo;
typedef struct SfHAFrame { uint8_t unknown_00[32]; SfHAInfo **ha_20; } SfHAFrame;
typedef struct SfMasterAnim { uint8_t unknown_00[32]; void *source_20; } SfMasterAnim;
typedef struct SfRay { int32_t origin[4]; int32_t direction[4]; } SfRay;
typedef struct SfRayMatrix { uint8_t unknown_00[20]; int32_t t[3]; } SfRayMatrix;
SF_API extern int32_t gPlayerOffset;
void PickupAddUseMsg(int16_t id, int32_t kind);
void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void *FindMasterAnim(void *a, int32_t b, uint32_t c);
int32_t EGSGeometry_IsIntersectUnrotBox2UnrotBox(int32_t *a, int32_t *b, int32_t c, uint8_t *d);
void iSwitchReactivate(SfSwitch *sw);
int32_t EGSDisplayHAStartUnique(SfHAFrame *frame, void *anim, uint8_t loop);
SfMasterAnim *EGSAnimCreateMasterAnim(void *source, uint32_t flags);
void EGSDisplayBuildPoly4GTrans(uint32_t *packet, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, uint32_t c2, uint32_t xy2, uint32_t c3, uint32_t xy3, uint32_t mode);
int32_t EGSGeometry_RayToMatrix(SfRay *ray, void *a1, SfRayMatrix *matrix);
int32_t EGSGeometry_TransformPoint(const SfVector3 *point, SfMatrix32 *matrix, SfVector3 *output);
int32_t EGSGeometry_IsIntersectBoundingBox2BoundingBox(void *a, void *b, void *c, void *d, int32_t margin, uint8_t *hit);
int32_t EGSGeometry_IsIntersectXZUnrotBox2UnrotBox(const int32_t *a, const int32_t *b, int32_t margin, uint8_t *hit);
int32_t EGSGeometry_IsIntersectXZBoundingBox2BoundingBox(void *a, void *b, void *c, void *d, int32_t margin, uint8_t *hit);
/* Batch B3 views and callees. */
typedef struct SfMatrixCopy { int32_t m[8]; } SfMatrixCopy;
typedef struct SfWorldCamera2 { SfMatrixCopy *frame_00; uint16_t unknown_04; uint16_t projection_06; uint8_t unknown_08[16]; uint32_t zero_18; SfMatrixCopy matrix_1c; uint8_t unknown_3c[44]; uint8_t view_68[4]; } SfWorldCamera2;
typedef struct SfHmdOt { uint32_t length; void *org; uint8_t unknown_08[12]; } SfHmdOt;
typedef struct SfCdLoc { uint8_t b[4]; } SfCdLoc;
typedef struct SfFileR { SfCdLoc start; int32_t length_04; int32_t size_08; SfCdLoc current; int32_t remain_10; } SfFileR;
typedef struct SfLightModel { uint8_t unknown_00[32]; int32_t sector_20; } SfLightModel;
typedef struct SfLightAnim { uint8_t unknown_00[16]; SfLightModel *model_10; } SfLightAnim;
extern SfHmdOt hmdOtbl[24];
extern uint8_t gIsStreamingFlag;
void GsSetView2(void *view);
void GsClearOt(int32_t a, int32_t b, void *ot);
void *EGSMemMalloc(int32_t size);
int32_t EGSFileStreamPause(int32_t pause); /* retail returns 0 or the stream error 37 */
int32_t fileSetCdLocation(SfFileR *file);
uint16_t *EGSDisplayGetSectorLightArray(int32_t sector);
int32_t EGSMath_VectorScaleDownByPowerOf2(const int32_t *input, int32_t shift, int32_t *output);
int32_t EGSGeometry_TransformSegment(const SfVector3 *segment, SfMatrix32 *matrix, SfVector3 *output);
int32_t HMDInitOT(void);
void EGSDisplaySetupTransformWorldToScreen(SfWorldCamera2 *camera);
/* EGSFileRewind(SfFileR *) is defined in egs_misc_b.c; overlay_movie.h declares its own call view. */
int32_t EGSDisplayFindSectorWithLight(SfLightAnim *anim, int32_t light);
typedef struct SfCounterCallback { void *callback; int32_t period; int32_t remain; struct SfCounterCallback *next; } SfCounterCallback;
extern uint8_t sf_counter_lock;
extern void *sf_counter_list;
void *FindFreeCallback(void);
int32_t EGSFrameLookAtPoint(void *frame, void *relative, const int32_t *point, void *a3);
int32_t EGSDeviceCounterSetPeriodicCallback(void *callback, int32_t period, SfCounterCallback **handle);
int32_t EGSGeometry_GetDistancePoint2Plane(const int32_t *point, const int32_t *plane, int32_t *distance);
int32_t EGSGeometry_GetDistancePointToPlane(const int32_t *point, const int32_t *origin, const int32_t *normal, int32_t *distance);
int32_t EGSGeometry_ScalarInterpolate(int32_t from, int32_t to, int32_t step, uint8_t linear, int32_t *out, int32_t *remain);
int32_t EGSGeometry_VectorInterpolate(const int32_t *from, const int32_t *to, const int32_t *step, uint8_t linear, int32_t *out, int32_t *remain);
int32_t EGSFrameLookAt(void *frame, void *target, void *a2);

/* main-b batch 4 (scratchpad stack macros live in sf/psx_inline.h) */
#include "sf/psx_inline.h"
typedef void (*SfMainBCallback)(void);
#ifndef SF_PS1_MATCHING
int32_t FriendlyGobjSelectGroupEdge(int32_t a0, int32_t a1, int32_t a2);
#endif
int32_t FriendlyGobjRunCollideLoopOnScratchpad(); /* unprototyped: FriendlyGobjCollectGameObjectBoxFaces passes its a0 through */
#ifdef SF_PS1_MATCHING
int32_t FriendlyGobjQueryHotBoxes(void *gobj);
#else
void FriendlyGobjQueryHotBoxes(void *gobj);
#endif
void FriendlyGobjSnapToFloor(void *gobj); /* called only from scratchpad call macros */
void sub_80087E64(void);
void GobjCollideLoop(void *gobj);
void FriendlyGobjQueryAndSnapToFloor(void *gobj);
int32_t sub_80087FE4(int32_t gobj, int8_t negate);
void FriendlyGobjCollectEdges(void *object);
int32_t SoundRegisterVABPartly(int32_t a0, int32_t a1, int32_t a2);
int32_t EGSDeviceGraphicsReInit(int32_t width, int32_t height, int32_t mode);
typedef struct SfMatrix32Words { int32_t w[8]; } SfMatrix32Words;
typedef struct SfHierFrame { SfMatrix32Words matrix; struct SfHierNode *node; } SfHierFrame;
typedef struct SfHierNode { SfMatrix32Words matrix; SfHierFrame *parent; SfHierFrame *next_sibling; SfHierFrame *first_child; uint8_t dirty; } SfHierNode;
int32_t iEGSFrameUpdateHierarchyAbove(); /* unprototyped: EGSFrameUpdateNode passes its a0 through */
extern SfMainBCallback SfLockedStringCallback; /* AUTHORED name */
extern SfMainBCallback SfUseStringCallback; /* AUTHORED name */
extern SfMainBCallback SfKeyCallback; /* AUTHORED name */
extern SfMainBCallback SfBombCallback; /* AUTHORED name */
extern SfMainBCallback SfComputerCallback; /* AUTHORED name */
extern SfMainBCallback SfSwitchCallback; /* AUTHORED name */
extern SfMainBCallback gObjectInteractionCallback;
extern int32_t SfSaveGameState; /* AUTHORED name */
extern uint32_t mShadowRequestList;
extern SfMainBCallback SfPendingDisplayCallback; /* AUTHORED name */
extern int32_t SfGraphicsColorMode; /* AUTHORED name */
extern uint8_t SfByteFlags[]; /* AUTHORED name */
extern void (*SfFileCallback)(int32_t error); /* AUTHORED name */
void nullsub_9(void);
void nullsub_10(void);
#ifdef SF_PS1_MATCHING
void FriendlyGobjSelectEdgeGroup2(void *object, void *scratch);
void FriendlyGobjSelectEdgeGroup3(void *object, void *scratch);
void FriendlyGobjSelectEdgeGroup4(void *object, void *scratch);
#else
int32_t FriendlyGobjSelectEdgeGroup2(int32_t a0, int32_t a1);
int32_t FriendlyGobjSelectEdgeGroup3(int32_t a0, int32_t a1);
int32_t FriendlyGobjSelectEdgeGroup4(int32_t a0, int32_t a1);
#endif
void FriendlyGobjCollectGameObjectBoxFaces(void *object);
void FriendlyGobjNegateFaceListYs(void *object);
void FriendlyGobjCollectEdgesOnScratchpad(void *object);
SfMainBCallback SetLockedStringCallback(SfMainBCallback callback);
SfMainBCallback SetUseStringCallback(SfMainBCallback callback);
SfMainBCallback PickupSetKeyCallback(SfMainBCallback callback);
SfMainBCallback UseSetBombCallback(SfMainBCallback callback);
SfMainBCallback UseSetLevSpecObjCallback(SfMainBCallback callback);
SfMainBCallback UseSetComputerCallback(SfMainBCallback callback);
SfMainBCallback UseSetSwitchCallback(SfMainBCallback callback);
int32_t SaveIsPlayerVirginal(void);
uint32_t ShadowRequestDraw(uint32_t shadow);
int32_t SoundRegisterVABWhole(int32_t a0, int32_t a1);
void DoFadeCallback(void);
int32_t EGSDeviceGraphicsSetResolution(int32_t width, int32_t height);
void EGSDeviceVibrateStopInterrupt(int32_t index);
int32_t EGSFrameUpdateNode(void);
void sub_800DF43C(int32_t error);

/* main-b batch 6 */
typedef struct SfRecord12 { int32_t word0; int32_t word4; int32_t word8; } SfRecord12;
extern int16_t SfHalf_801164D8; /* AUTHORED name */
extern int16_t SfHalf_801164DA; /* AUTHORED name */
extern uint16_t SfFlags_8012D69E[]; /* AUTHORED name; unsized so it is addressed with lui */
extern SfRecord12 SfRecords_80122328[8]; /* AUTHORED name */
extern SfRecord12 *SfWord_80116870; /* AUTHORED name */
extern SfRecord12 *SfWord_80116874; /* AUTHORED name */
#ifdef SF_PS1_MATCHING
/* byte view of the SIPHON.MAP gAmbientLight, addressed with lui (unsized) */
extern uint8_t gAmbientLightBytes[] __asm__("gAmbientLight");
#else
#define gAmbientLightBytes ((uint8_t *)&gAmbientLight)
#endif
void EGSDisplayFadeClear(void);
int32_t sub_800D0028(uint8_t *object);
void ResetXARequestQueue(void);
/* main-b batch 7 (port of the SF2/SF3 match) */
int32_t EGSCollideGetTransformedBox(uint8_t *gobj, uint32_t unused, void *box);
/* main-b batch 8 (ports of SF2/SF3 shared-engine matches) */
typedef struct SfLocalScreenMatrix { int16_t m[3][3]; int32_t t[3]; } SfLocalScreenMatrix;
typedef struct SfClearRect { int16_t x, y, w, h; } SfClearRect;
typedef struct SfTextureInfo { uint32_t flags; SfClearRect image; uint32_t *pixels; SfClearRect clut; uint32_t *palette; } SfTextureInfo;
typedef struct SfScreenXY { uint16_t x, y; } SfScreenXY;
typedef struct SfPosition12 { int16_t x, y; uint8_t unknown_04[8]; } SfPosition12;
extern SfScreenXY SfScreenOffset; /* AUTHORED name (static in SIPHON.MAP) */
extern uint32_t gHADoneCallback;
extern long gDLA_npc_gun_flash[];
#ifdef SF_PS1_MATCHING
/* signed views of the display resolution words (gp-relative) and the 12-byte
 * SIPHON.MAP POSITION record that the multi-sprite code calls sf_multi_origin */
extern int16_t SfScreenWidth __asm__("sf_device_resolution_width");
extern int16_t SfScreenHeight __asm__("sf_device_resolution_height");
extern SfPosition12 POSITION __asm__("sf_multi_origin");
#define gte_ldbkdir(r0, r1, r2) __asm__ volatile ("ctc2 %0, $13\n\tctc2 %1, $14\n\tctc2 %2, $15" : : "r" (r0), "r" (r1), "r" (r2))
#else
#define SfScreenWidth (*(int16_t *)&sf_device_resolution_width)
#define SfScreenHeight (*(int16_t *)&sf_device_resolution_height)
#define POSITION (*(SfPosition12 *)(void *)&sf_multi_origin)
#define gte_ldbkdir(r0, r1, r2) ((void)(r0), (void)(r1), (void)(r2))
#endif
void GsInitGraph(int32_t width, int32_t height, int32_t mode, int32_t dither, int32_t vram);
void GsInitGraph2(int32_t width, int32_t height, int32_t mode, int32_t dither, int32_t vram);
void GsDefDispBuff(int32_t x0, int32_t y0, int32_t x1, int32_t y1);
void GsInit3D(void);
int32_t VSync(int32_t mode);
int32_t ResetGraph(int32_t mode);
int32_t ClearImage(SfClearRect *rect, int32_t r, int32_t g, int32_t b);
int32_t LoadImage(SfClearRect *rect, uint32_t *pixels);
typedef struct SfShadowNode { uint32_t object; uint32_t unknown_04; struct SfShadowNode *next; } SfShadowNode; /* AUTHORED layout */
typedef struct SfShadowPacket { uint8_t data[192]; } SfShadowPacket; /* AUTHORED layout */
extern SfShadowPacket mShadowPool[6];
extern uint32_t mShadowTexture[];
uint8_t ShadowUpdateObject(uint32_t object, SfShadowPacket *packet, int32_t mode);
void ShadowDeletePolys(SfShadowPacket *packet);
void ShadowProcess(void);
void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument);
void EGSDisplayHAnimate(uint8_t *display, uint8_t *object, int32_t a2);
int32_t EGSDisplayGetSectorBox(int16_t *definition, int32_t *box);
SF_API int32_t EGSMath_VectorModulus(void *vector, int32_t *modulus);
int32_t EGSFrameAddNode(void *frame, void *parent);
int32_t EGSGeometry_VectorReverseRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output);
int32_t iFriendlySolveForYOn2dLine(int32_t x1, int32_t y1, int32_t dx, int32_t dy, int32_t x);
void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, SfLocalScreenMatrix *m);
void EGSDisplayRemoveDamage(void *object);
int32_t FuzzyXZDistancePoint2Point(const int32_t *left, const int32_t *right);
void EGSDisplayAnimateHMD(uint8_t *view);
void EGSDisplaySetGTEAmbient(int32_t red, int32_t green, int32_t blue);
int32_t EGSDeviceGraphicsInit(int32_t width, int32_t height, uint32_t mode);
int32_t EGSDeviceGraphicsClearScreen(uint8_t *color);
int32_t EGSMathINT_VectorScaleToLength(const int32_t *in, int32_t length, int32_t *out);
void EGSFrameSetLocalAxes(void *frame, void *relative, int32_t *x, int32_t *y, int32_t *z);
int32_t EGSTextureLoad(uint8_t *texture);
int32_t EGSGeometry_RotationMatrixToAngleYXZ(const int16_t *m, int32_t *angles);
int32_t EGSGeometry_PointProjectOnPlane(int32_t *point, int32_t *plane, int32_t *out);
typedef struct SfBillboardAnim { uint8_t count; uint8_t delay; int16_t frame; int32_t last; int16_t *uv; } SfBillboardAnim;
extern int32_t dTicks[]; /* unsized: BillboardAnimate addresses it with lui */
void BillboardAnimate(uint8_t *billboard);
/* EGSDeviceRender frame globals (gGlobalFrameCounter: SIPHON.MAP; others: SF2 SYPHON.MAP statics; gFrameTicks authored) */
extern int32_t gFrameCounter;
extern int32_t gFrameTickCount;
extern int32_t gGlobalFrameCounter;
extern uint32_t gSystemCounter;
extern int32_t gLastFrameCount;
extern uint32_t gFrameTicks[100];
int32_t EGSDisplayDraw(void);
void EGSDeviceRender(void);
int32_t EGSDisplayProjectionAngleToDistance(int32_t angle, int32_t *distance);
typedef struct SfVec4 { int32_t v[4]; } SfVec4; /* authored 16-byte vector view */
extern int32_t *pEGSMathIdentityMatrix;
int32_t EGSFrameLookAtPoint_WithReferenceUpDirection(void *frame, void *relative, int32_t *point, void *a3, void *a4);
int32_t EGSMath_VectorApplyRotationMatrix(SfVec4 *vector, SfMatrix32 *matrix, SfVec4 *output);
#ifdef SF_PS1_MATCHING
#define SF_REG(r) __asm__(r)
#define SF_ASM(...) __asm__(__VA_ARGS__)
#define SF_ASM_VOLATILE(...) __asm__ volatile(__VA_ARGS__)
#else
#define SF_REG(r)
#define SF_ASM(...) ((void)0)
#define SF_ASM_VOLATILE(...) ((void)0)
#endif
int32_t CDPosToLong(const uint8_t *position);
uint8_t *CDLongToPos(uint32_t sector, uint8_t *position);
uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector, const uint32_t *normal, uint32_t *output);
uint32_t EGSGeometry_VectorReflectAboutUnitNormal(const uint32_t *vector, const uint32_t *normal, uint32_t *output);
uint32_t IsWideDoor(const uint8_t *gobj);
void a_prim(uint32_t *primitive, uint32_t *head);
void EGSDisplayRegisterFootprint(uint8_t *footprint, int texture, int sector);
/* batch 12 setters/getters */
extern int32_t gCollideXZ;
extern int32_t gFineCollideXZ;
extern int16_t gCollideY;
extern int32_t gFogInfo;
extern uint8_t gFrameRate;
extern int32_t gTerrainFog;
extern uint8_t gEGSDebugFlag;
extern int32_t gFlashEffect;
extern int32_t gFlashIntensity[];
extern uint8_t gCallbacksInitialized;
extern uint32_t gCallbackArray[][4];
extern void *gSectorsCollidedArray;
#ifndef SF_PS1_MATCHING
extern uint32_t gStaticChunkCurrent; /* PS1: sf/upstream_reuse_addresses.h */
#endif
void EGSDisplaySetCollideXZ(int32_t collide, int32_t fine);
void EGSDisplaySetCollideY(int16_t collide);
void EGSDisplayRegisterFogScrim(int32_t info);
void EGSDisplaySetFrameRate(int32_t rate);
void EGSDisplaySetTerrainFog(int32_t first, int32_t second);
int32_t EGSDisplaySetFogDepth(uint8_t *display, int16_t start, int32_t depth);
int32_t EGSDisplaySetAmbient(uint8_t *display, uint8_t red, uint8_t green, uint8_t blue);
int32_t EGSDebugInit(int32_t flag);
void EGSDisplaySetFlashTime(int32_t time);
void EGSDisplayFlashEffect(int32_t time, int32_t intensity);
void EGSDisplayRedFlashEffect(void);
void EGSMemSetHeap(uint32_t address);
uint32_t EGSMemGetHeap(void);
void EGSDisplayRegisterSectorFaceCollisionArray(void *array);
int32_t EGSDeviceGraphicsSetColorMode(int32_t mode);
int32_t EGSDeviceGraphicsGetColorMode(int32_t *mode);
typedef struct SfHogSectorHeaderView { SfHogHeaderView20 prefix; uint8_t unknown_14[2020]; int32_t start_sector; uint32_t tail_size_word; } SfHogSectorHeaderView; /* authored 2048-byte HOG sector header view */
#ifndef SF_PS1_MATCHING
#define strcmp sf_main_a_host_strcmp /* host: no C library; same name as main-a's mapping */
#endif
int strcmp(const char *a, const char *b);
int32_t EGSHogGetIdByName(SfHog *hog, const char *name);
int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name);
typedef struct SfClipVector { int32_t vx, vy, vz, pad; } SfClipVector; /* authored */
int32_t EGSMathFIXMul(int32_t a, int32_t b);
void iSaveCreateContinue(void);
int32_t EGSMathFIX_VectorScaleToLength(int32_t *vec, int32_t length, int32_t *out);
int32_t EGSMathFIX_VectorClipToLength(SfClipVector *v, int32_t max, SfClipVector *out);
int32_t EGSMathINT_VectorClipToLength(SfClipVector *v, int32_t max, SfClipVector *out);
int32_t EGSCameraSetProjectionAngle(uint8_t *camera, int32_t angle);
int32_t EGSCameraView(void);
int32_t SaveCreateContinue(void);
void EGSFrameUpdateHierarchy(void *frame);
void egsDisplaySetupDamage(uint32_t *flags, uint8_t *hmd);
int32_t EGSDisplaySortSmallHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd);
int32_t EGSDisplaySortHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd);
int GetTPage(int tp, int abr, int x, int y);
SF_API int32_t EGSDisplayHASetCurrentFrame(uint8_t *display, int32_t id, uint32_t frame);
int32_t EGSAnimSimpleCreate(SfAddress model, SfAddress source, uint32_t flags, uint8_t **out);
int32_t DoSortHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd);
int32_t EGSTextureCreateSprite(uint8_t *tex, uint8_t *spr, int x, int y, int16_t w, uint16_t h);
typedef struct SfCdLocation { uint8_t byte[4]; } SfCdLocation; /* CdlLOC */
typedef struct SfCdFileInfo { SfCdLocation location; uint32_t size; char name[16]; } SfCdFileInfo; /* CdlFILE */
#ifndef SF_PS1_MATCHING
#define strrchr sf_main_b_strrchr
#define strchr sf_main_b_strchr
#define strcpy sf_main_a_host_strcpy
#endif
char *strrchr(const char *s, int c);
char *strchr(const char *s, int c);
char *strcpy(char *d, const char *s);
int CdIntToPos(int i, uint8_t *p);
SfCdFileInfo *CdSearchFile(SfCdFileInfo *fp, const char *name);
uint32_t EGSDisplayGetFuzzyFoggedOutDistance(void);
void EGSDisplayClear(void);
int32_t EGSDisplayFlushClearRegions(void);
int32_t EGSDisplayClearRegion(void);

/* main-b round 5: file group (SF2 core_round46/48/49 ports). */
extern uint8_t *gStreamFilePointer;
extern uint8_t gFilesInitialized; /* AUTHORED name (static; no map entry) */
extern SfFileR gFileArray[5];
int32_t CdControl(uint8_t com, uint8_t *param, uint8_t *result);
int32_t CdRead(int32_t sectors, uint32_t *buf, int32_t mode);
int32_t CdReadSync(int32_t mode, uint8_t *result);
int32_t CdPosToInt(void *position);
uint32_t FindFreeFile(void);
int32_t EGSFileOpen(const char *name, uint32_t *file);
int32_t EGSFileRead(SfFileR *file, void *buffer, uint32_t size, uint32_t *read);
int abs(int value);
extern int32_t gXAPlaying; /* AUTHORED name (prototype static 0x8010FD8C, no map entry) */
extern int32_t gXAStatus; /* AUTHORED name (prototype static 0x8010FD88) */
extern int32_t gXAPos; /* AUTHORED name (prototype static 0x8010FD84) */
int32_t PlayingXA(void);
int32_t GetXAStatus(void);
int32_t GetXAPos(void);
void *EGSFaceListHead(void **list);
/* main-b round 5: EGSDisplayRunTextureAnimations views (AUTHORED names). */
typedef struct SfTexAnimRect { int16_t x, y, w, h; } SfTexAnimRect; /* RECT */
typedef struct SfTexAnim { int32_t unknown_00; uint8_t count_04; uint8_t delay_05; int16_t frame_06; uint8_t width_08; uint8_t height_09; int16_t pad_0a; int32_t last_0c; int16_t *dest_10; int16_t *frames_14; } SfTexAnim;
typedef struct SfTexAnimNode { SfTexAnim *anim; uint32_t prev_04; struct SfTexAnimNode *next_08; } SfTexAnimNode;
#ifdef SF_PS1_MATCHING
extern SfTexAnimNode *sfTextureAnimationHead __asm__("gTextureAnimationList"); /* gp-addressed word view of gTextureAnimationList */
extern int32_t sfTicks __asm__("dTicks"); /* gp-addressed word view of dTicks */
#else
#define sfTextureAnimationHead ((SfTexAnimNode *)(uintptr_t)gTextureAnimationList[0])
#define sfTicks (dTicks[0])
#endif
void MoveImage(SfTexAnimRect *rect, int x, int y);
void EGSDisplayRunTextureAnimations(void);
int32_t collideTransformBox(uint8_t *box_, uint8_t *matrix_, uint8_t *out_);
typedef struct SfLevelDataBits { uint32_t unknown_00 : 18; uint32_t highest_level : 5; uint32_t unknown_23 : 9; } SfLevelDataBits; /* AUTHORED view */
extern SfLevelDataBits mLevelData[]; /* unsized: SaveGetHighestLevel keeps its address in a register */
uint32_t SaveGetHighestLevel(void);
typedef struct SfRotVec { int32_t vx, vy, vz, pad; } SfRotVec; /* AUTHORED VECTOR view */
typedef struct SfRotAngles { int16_t vx, vy, vz, pad; } SfRotAngles; /* SVECTOR */
SfMatrix32 *RotMatrixYXZ(SfRotAngles *r, SfMatrix32 *m);
int32_t EGSGeometry_VectorRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output);
int32_t EGSGeometry_AngleToVectorYX(int32_t *angles, int32_t *output);
uint8_t *EGSDisplayInitTextureAnimation(void *frames, void *info, int32_t count, int32_t delay, int32_t mode);
void EGSDisplayGetSectorRotBoxList(void *animation, uint32_t *count, uint8_t **boxes);
uint32_t EGSDisplayGetMovieHeap(void);
void EGSDisplayForceUpdate(uint8_t *anim);
void OuterProduct12(void *a, void *b, void *c);
int32_t EGSGeometry_UnitVectorToRotationMatrix(SfRotVec *unit, int32_t roll, SfMatrix32 *matrix);
int32_t EGSFrameSetOrientation_WithReferenceUpDirection(void *frame, void *relative, SfRotVec *direction, SfRotVec *up, int32_t roll);
/* AUTHORED (inlined in retail, no map symbol): SF1's YXZ angle-to-matrix step - RotMatrixYXZ on (-x, y, -z),
 * then negate the four off-diagonal terms. An inline function (not open code) keeps the matrix address
 * rematerialized at each use, as in EGSFrameRotateYXZ / EGSFrameSetOrientation. */
static inline void sfAngleToMatrixYXZ(int32_t *angles, SfMatrix32 *m)
{
    SfRotAngles rot;

    rot.vx = (int16_t)-angles[0];
    rot.vy = (int16_t)angles[1];
    rot.vz = (int16_t)-angles[2];
    RotMatrixYXZ(&rot, m);
    m->rotation[1] = (uint16_t)-m->rotation[1];
    m->rotation[3] = (uint16_t)-m->rotation[3];
    m->rotation[5] = (uint16_t)-m->rotation[5];
    m->rotation[7] = (uint16_t)-m->rotation[7];
}
extern int16_t maxMasterAnims; /* SF2 SYPHON.MAP static name */
extern int32_t *masterAnims; /* SF2 SYPHON.MAP static name */
extern int32_t *masterAnimTMDs; /* SF2 SYPHON.MAP static name */
int32_t EGSAnimHMDLinkModel(uint8_t *anim, int32_t tmd);
int32_t EGSFrameRemoveNode(uint8_t *frame);
int32_t EGSDeviceCounterUnsetPeriodicCallback(int32_t *callback);
uint32_t EGSDeviceFrameRateLastNFrames(int16_t n);
extern uint32_t gFlashlightList[]; /* unsized: reached with lui */
int32_t EGSDisplayFlashlightOn(uint32_t *light);
int32_t EGSDisplayIsFlashlightOn(uint32_t *light);
extern void *gDisplayInterruptList;
extern uint8_t sfDisplayInterruptReset; /* AUTHORED (no SIPHON.MAP symbol): interrupt-pool reset flag */
extern uint32_t gDisplayInterruptArray[];
/* word +156 of gCameraArray (camera 0; SIPHON.MAP gCameraArray+0x9C): EGSDisplayCheckInterruptQueue skips a due
 * callback when it changed, egsDisplaySetupDamage compares it with the model. */
#define sfCameraWord9C (*(int32_t *)((uint8_t *)&gCameraArray + 156))
#ifdef SF_PS1_MATCHING
extern uint8_t sfDisplayInterruptListAddr[]; /* AUTHORED address-only alias of gDisplayInterruptList (lui/addiu) */
#else
#define sfDisplayInterruptListAddr ((uint8_t *)&gDisplayInterruptList)
#endif
void EGSDisplayCheckInterruptQueue(uint8_t force);
extern uint8_t gControllerInfo[]; /* SF2/SF3 SYPHON.MAP name: 8 x 60-byte controller records */
extern const char SfEgsdevSourceFile[]; /* AUTHORED: "s/egsdev.c" assert file string */
void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
int32_t EGSDeviceControllerRead(void *out_arg, uint32_t port);
int32_t EGSDeviceControllerGetStatus(uint32_t port, uint8_t *status);
extern const char SfEgsdispSourceFile[]; /* AUTHORED: "s/egsdisp.c" assert file string */
void *EGSDisplayPacketAreaMalloc(int32_t size);
uint8_t ValidateHMD(int32_t id); /* SF2/SF3 SYPHON.MAP name, main-a range */
void EGSDisplayHMDCache(uint8_t *hmd, int32_t add);
extern uint8_t *gInitHeap;
extern int16_t gHMDVertTriplets;
extern void *gSortInfo[]; /* word inside the hand-written display module, reached with lui */
extern int16_t gMaxPackets;
extern uint8_t sfPacketAreaReady; /* AUTHORED (no SIPHON.MAP pairing) */
int32_t EGSDisplayCameraMalloc(uint8_t *camera, int32_t packet_size);
int32_t EGSDisplayMalloc(int32_t size);
extern const char SfEgshmdSourceFile[]; /* AUTHORED: "s/egshmd.c" assert file string */
extern int32_t gInfraredColor;
extern int32_t gInfraredModes[];
typedef struct SfImageView { int32_t unknown_00; int32_t active_04; int32_t unknown_08; uint32_t data_0c; uint8_t unknown_10[48]; int32_t unknown_40; } SfImageView; /* AUTHORED 68-byte view of a gImages entry */
#ifdef SF_PS1_MATCHING
extern SfImageView sfImagesView[5] __asm__("gImages"); /* typed view: EGSDisplayInfraredOn indexes it directly */
#else
#define sfImagesView ((SfImageView *)(void *)gImages)
#endif
void EGSDisplayInfraredOn(SfInfraredPacket *packet, int32_t mode);
extern uint8_t gGabeCache[];
void EGSDisplayRegisterHMD(uint8_t *hmd);
/* EGSDisplayMovieMalloc saved packet-area state (AUTHORED names, no SIPHON.MAP symbols) */
extern uint8_t *sfMovieSavedBase;
extern uint8_t *sfMovieSavedCurrent;
extern int32_t sfMovieSavedSize;
extern char SfMovieMallocMessage[];
#ifdef SF_PS1_MATCHING
/* 12-byte view of sf_packet_area_end: small for cc1 -G16 (no address CSE), lui-addressed by GNU as -G8 */
extern uint8_t *sfPacketAreaEnd12[3] __asm__("sf_packet_area_end");
#else
#define sfPacketAreaEnd12 sf_packet_area_end
#endif
int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size);
/* gGabeCache / gGabeCacheEntry (SIPHON.MAP): the player-model damage cache */
typedef struct SfGabeEntry { uint8_t *owner; uint8_t *frame; int32_t unknown_08; int32_t count; int32_t list[11]; } SfGabeEntry;
typedef struct SfGabeCache { int32_t count; SfGabeEntry *entries; } SfGabeCache;
extern SfGabeEntry gGabeCacheEntry[];
#ifdef SF_PS1_MATCHING
/* sized (gp-relative) view of gGabeCache for InitGabeDamage; egsDisplaySetupDamage keeps the unsized gGabeCache (lui) */
extern SfGabeCache sfGabeCache8 __asm__("gGabeCache");
#else
extern SfGabeCache sfGabeCache8;
#endif
void InitGabeDamage(void);
/* AUTHORED helper: integer YZ length into an addressable local (EGSGeometryINT_VectorGetAngleFromYZPlane) */
static inline void sfVectorYZLength(const int32_t *vector, int32_t *out)
{
    *out = SquareRoot0(vector[1] * vector[1] + vector[2] * vector[2]);
}
int32_t EGSGeometryINT_VectorGetAngleFromYZPlane(const int32_t *vector, int32_t *angle);
/* AUTHORED helper and view for EGSGeometry_VectorProjectOnUnitVector: fixed-point dot product into an addressable local */
typedef struct SfFixVector3 { int32_t x, y, z; } SfFixVector3;
static inline void sfVectorDotFIX(const int32_t *a, const int32_t *b, int32_t *out)
{
    *out = EGSMathFIXMul(a[0], b[0]) + EGSMathFIXMul(a[1], b[1]) + EGSMathFIXMul(a[2], b[2]);
}
#ifdef SF_PS1_MATCHING
/* Friendly edge group and probe views for FriendlyGobjSelectGroupEdge. */
typedef struct SfEfVec {
    int32_t x, y, z, pad;
} SfEfVec;

typedef struct SfEfLine {
    SfEfVec start, dir;
} SfEfLine;

typedef struct SfEfEdge {
    SfEfVec a, b, dir, normal;
    int32_t midY;
    int32_t dot;
    uint8_t left, right, pad4A[2];
    uint32_t kind;
    struct SfEfEdge *head, *next;
} SfEfEdge;

typedef struct SfEfGroup {
    int32_t flagBit, leftBit, rightBit;
    int32_t dotMin, dotMax, distMin, distMax;
    int32_t probe;
    int32_t unk20;
    int32_t count;
    SfEfEdge *items[16];
    SfEfEdge *best;
} SfEfGroup;

typedef struct SfEfCollect {
    SfEfGroup groups[5];
    uint8_t pad21C[4];
    SfEfVec pos;
    SfEfVec dir;
} SfEfCollect;

typedef struct SfEfMove {
    uint8_t pad000[0x194];
    uint32_t flags194;
} SfEfMove;

typedef struct SfEfType {
    uint32_t flags;
} SfEfType;

typedef struct SfEfGobj {
    uint8_t pad00[12];
    SfEfMove *move;
    SfEfType *type;
} SfEfGobj;

/* *out = a . b in whole units, rounded toward zero */
static inline void sfEfDotWhole(SfEfVec *a, SfEfVec *b, int32_t *out)
{
    *out = a->x * b->x + a->y * b->y + a->z * b->z;
    *out = *out >= 0 ? *out >> 12 : -(-*out >> 12);
}

/* signed distance of pos from the plane through p with normal n */
static inline int32_t sfEfPlaneDist(SfEfVec *pos, SfEfVec *p, SfEfVec *n)
{
    SfEfVec rel;
    int32_t dist;

    rel.x = pos->x - p->x;
    rel.y = pos->y - p->y;
    rel.z = pos->z - p->z;
    sfVectorDotFIX(&rel.x, &n->x, &dist);
    return dist;
}

static inline void sfEfFraction(int32_t *t, int32_t num, int32_t den)
{
    *t = EGSMathFIXDiv(num, den);
}

typedef struct { SfGbVec pt, dir, normal; } SfGrabEdge;
typedef struct { SfGbVec start, dir; } SfGrabLine;

/* Like sfEfSegment, but on the infinite line, with separate XZ and height outputs. */
static inline void sfGrabProject(SfGrabLine *line, SfGrabEdge *edge, uint8_t *hit,
                                 SfGbVec *out, int32_t *y)
{
    struct { int32_t den, num; } cross;
    int32_t t, x, z;
    uint32_t den = (0u - line->dir.vx) * edge->dir.vz - (0u - line->dir.vz) * edge->dir.vx;
    uint32_t num = ((uint32_t)line->start.vz - edge->pt.vz) * (0u - line->dir.vx)
                 - ((uint32_t)line->start.vx - edge->pt.vx) * (0u - line->dir.vz);

    cross.den = den;
    cross.num = num;
    if (cross.den)
        *hit = 1;
    else
        *hit = 0;
    if (*hit) {
        sfEfFraction(&t, cross.num, cross.den);
        *y = EGSMathFIXMul(edge->dir.vy, t);
        *y += (uint32_t)edge->pt.vy;
        x = EGSMathFIXMul(edge->dir.vx, t);
        out->vy = edge->dir.vy;
        z = edge->dir.vz;
        out->vx = x;
        out->vz = EGSMathFIXMul(z, t);
        out->vx += (uint32_t)edge->pt.vx;
        out->vz += (uint32_t)edge->pt.vz;
    }
}

static inline void sfJumpDivideXZ(SfGbVec *out, const SfGbVec *in, int32_t speed)
{
    out->vx = EGSMathFIXDiv(in->vx, speed);
    out->vy = in->vy;
    out->vz = EGSMathFIXDiv(in->vz, speed);
}

/* XZ intersection of line a with segment b; optionally the Y on b */
static inline void sfEfSegment(SfEfLine *a, SfEfLine *b, uint8_t *hit, int32_t *y)
{
    struct {
        int32_t den, num;
    } cross;
    int32_t t;

    cross.den = -a->dir.x * b->dir.z - -a->dir.z * b->dir.x;
    cross.num = (a->start.z - b->start.z) * -a->dir.x - (a->start.x - b->start.x) * -a->dir.z;
    if (cross.den > 0) {
        *hit = cross.num >= 0 && !(cross.den < cross.num);
    } else if (cross.den < 0) {
        *hit = cross.num <= 0 && !(cross.num < cross.den);
    } else {
        *hit = 0;
    }
    if (*hit) {
        if (y) {
            sfEfFraction(&t, cross.num, cross.den);
            *y = EGSMathFIXMul(b->dir.y, t) + b->start.y;
        }
    }
}

static inline void sfEfSwap(int32_t *a, int32_t *b)
{
    int32_t t = *a;

    *a = *b;
    *b = t;
}

void FriendlyGobjSelectGroupEdge(SfEfGobj *gobj, SfEfCollect *c, SfEfGroup *g);
#endif
int32_t EGSGeometry_VectorProjectOnUnitVector(const int32_t *vector, SfFixVector3 *unit, SfFixVector3 *output);
int32_t EGSMathFIX_VectorModulus(int32_t *v, int32_t *out);
void SetSoundNoteByID(int32_t id, int16_t a, int16_t b, int16_t c, int16_t d);
/* AUTHORED helper for the Friendly prepare/revert pair: run fn on a GOBJ view whose animation is the camera's */
static inline void sfFriendlyCameraFaceLists(SfCameraAnimView *anim, void (*fn)(void *))
{
    struct { uint8_t unknown_00[8]; void *anim_08; uint8_t unknown_0c[28]; } user;

    if (anim->model_28 > 0x80000000u) {
        user.anim_08 = anim;
        fn(&user);
    }
}
void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t collect);
void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
int32_t EGSDeviceCdIsStreaming(uint8_t *streaming);
int32_t EGSDevicePlatformInit(void);
int32_t EGSMath_VectorApplyMatrix(const SfVector3 *input, SfMatrix32 *matrix, SfVector3 *output);
int PClseek(int fd, int offset, int mode);
extern const char SfEgsfileSourceFile[]; /* AUTHORED: "s/egsfile.c" assert file string */
int32_t EGSFileAccess(SfFileR *file, uint32_t offset);
void StopAllSoundsInBlockByID(int32_t id);
void StopAllSoundsInBlockByNum(uint32_t num);
int16_t GetSoundNote(void *block, int16_t a, int16_t b);
void StopSoundByID(int32_t id, int16_t sound);
void StopSoundByNum(uint32_t num, int16_t sound);
int16_t GetSoundNoteByID(int32_t id, int16_t a, int16_t b);
int16_t GetSoundNoteByNum(uint32_t num, int16_t a, int16_t b);
void SsVoKeyOff(int32_t voice, int32_t note);
void KillAllEventsForSound(void *block, int16_t index);
void SsSeqStop(int16_t seq);
void SsSepStop(int16_t seq, int16_t sep);
int32_t SoundIsLooping(void *block, int16_t index);
extern void *gVABDoneCallback;
extern int32_t gVABDoneCallbackData_1;
extern int32_t gVABDoneCallbackData_2;
extern void *gUserXACallback;
extern int32_t gUserXACallbackFrame;
extern int32_t gUserXACallbackData;
void SoundRegisterVABCompleteCallback(void *callback, int32_t data_1, int32_t data_2);
void SetXACallbackFunction(void *callback, int32_t frame, int32_t data);
int32_t EGSDisplayDeleteAllSprites(void);
void EGSDisplaySetFlashlightFrame(void *frame);
void EGSMemDumpHeap(void);
int32_t EGSFileSetErrorCallback(void (*callback)(int32_t error));
extern int32_t gXAPaused; /* AUTHORED name (prototype static 0x8010FD90) */
extern int16_t gXAStopFrame; /* AUTHORED name (prototype static 0x8010FD98) */
#ifdef SF_PS1_MATCHING
#define sfXAControlWithPosition(mode, position) sf_stream_cd_control((mode), (uint32_t)(uintptr_t)(position))
#else
int32_t sfXAControlWithPosition(uint8_t mode, uint8_t *position);
#endif
void iXAPlayAt(int32_t mode, int32_t pos);
void ContinueXA(void);
extern uint8_t gPlaySoundOnlyFlag;
extern void *gEndOfStreamCallback;
extern SfCounterCallback *gCheckEndOfStreamCallbackID;
extern SfCounterCallback *gCheckStreamReadyCallbackID;
int32_t CdSync(int32_t mode, uint8_t *result);
int32_t CdRead2(int32_t mode);
void checkEndOfStreamCallback(void);
void checkStreamReadyCallback(void);
#ifdef SF_PS1_MATCHING
extern SfCounterCallback *sfCheckStreamReadyCallbackIDAddr[]; /* AUTHORED address-only alias (lui/addiu) */
extern SfCounterCallback *sfCheckEndOfStreamCallbackIDAddr[]; /* AUTHORED address-only alias (lui/addiu) */
extern int32_t sfEGSFileStreamPauseStatus(int32_t pause) __asm__("EGSFileStreamPause"); /* EGSFileStreamPause returns a status */
#else
#define sfCheckStreamReadyCallbackIDAddr (&gCheckStreamReadyCallbackID)
#define sfCheckEndOfStreamCallbackIDAddr (&gCheckEndOfStreamCallbackID)
#define sfEGSFileStreamPauseStatus(pause) (EGSFileStreamPause(pause), 0)
#endif
extern void *oldreadycallback;
void *CdReadyCallback(void *callback);
int32_t CdControlB(uint8_t com, uint8_t *param, uint8_t *result);
void sub_800C6298(void);
void PrepareXA(void);
void PauseXA(void);
void StopXA(void);
extern int32_t gFlashlightIntensity;
extern int32_t gFlashlightShift;
void EGSDisplaySetFlashlightParameters(int16_t intensity, int16_t shift, int16_t base);
void EGSDisplayTextOverMovies(uint8_t on);
extern uint8_t sfPadBuffers[]; /* AUTHORED name: the two 34-byte PadInitDirect buffers */
extern uint8_t sfControllerInitFlag; /* AUTHORED name */
void MemCardInit(int32_t val);
void PadInitDirect(uint8_t *pad1, uint8_t *pad2);
void PadStartCom(void);
int32_t EGSDeviceGraphicsReset(int32_t mode);
int32_t EGSDeviceControllerInit(void);
void ReleaseXA(SfXABlock *block);
void EGSMemFree(uint32_t address);
void EGSMemRegisterVariableOverlayEnd(uint32_t address);
extern int16_t gStereoMode;
void SsSetMono(void);
void SsSetStereo(void);
void SetStereoMode(int32_t value);
int32_t GetStereoMode(void);
#ifdef SF_PS1_MATCHING
#define SF_SOUND_PTR(address) ((void *)(uintptr_t)(address))
#else
#define SF_SOUND_PTR(address) sf_stream_native_pointer((uintptr_t)(address))
#endif
int16_t GetSoundVol(void *block, int16_t index, int16_t which);
int16_t GetSoundVolByID(int32_t id, int16_t index, int16_t which);
int16_t GetSoundVolByNum(uint32_t bank, int16_t index, int16_t which);
void SetSoundVol(uint32_t block, int16_t snd, int16_t vol, int16_t time, int16_t mode);
void SetSoundPan(int32_t, int16_t, int16_t, int16_t, int16_t);
void SetSoundVolByID(int32_t id, int16_t sound, int16_t value, int16_t duration, int16_t mode);
void SetSoundVolByNum(uint32_t bank, int16_t sound, int16_t value, int16_t duration, int16_t mode);
void SetSoundPanByID(int32_t id, int16_t sound, int16_t value, int16_t duration, int16_t mode);
void SetSoundPanByNum(uint32_t bank, int16_t sound, int16_t value, int16_t duration, int16_t mode);
extern int32_t lastCounterTick;
extern uint8_t HANG;
extern int32_t HANGra;
extern int32_t HANGsp;
extern int32_t HANGpc;
extern int32_t lastCounterTickSort;
int32_t EGSDeviceUnhang(void);
static inline void sfTransformOriginDirection(const uint8_t *input, SfMatrix32 *matrix, uint8_t *output)
{
    SfVector3 *origin = (SfVector3 *)output;
    ApplyMatrixLV(matrix, (const SfVector3 *)input, origin);
    origin->word[0] += matrix->translation[0];
    origin->word[1] += matrix->translation[1];
    origin->word[2] += matrix->translation[2];
    ApplyMatrixLV(matrix, (const SfVector3 *)(input + 16), (SfVector3 *)(output + 16));
}

int32_t EGSGeometry_ReverseTransformSegment(const uint8_t *segment, const SfFrame *matrix, uint8_t *output);
int32_t EGSGeometry_TransformLine(const uint8_t *input, SfMatrix32 *matrix, uint8_t *output);
int32_t EGSGeometry_ReverseTransformLine(const uint8_t *input, const SfFrame *matrix, uint8_t *output);
int32_t EGSGeometry_TransformRay(const uint8_t *input, SfMatrix32 *matrix, uint8_t *output);
int32_t EGSGeometry_ReverseTransformRay(const uint8_t *input, const SfFrame *matrix, uint8_t *output);
SfRotAngles *ApplyMatrixSV(SfMatrix32 *matrix, SfRotAngles *input, SfRotAngles *output);
SfMatrix32 *ScaleMatrix(SfMatrix32 *matrix, SfRotVec *scale);
SF_API int32_t EGSGeometry_GetBoxPoints(int32_t *box, SfRotAngles *points, SfMatrix32 *matrix);
SF_API int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);

/* MIDI underscore and sound-event views (authored layouts; retail access offsets only). */
typedef struct SfUnderscoreRecord {
    uint8_t unknown_00[3];
    uint8_t seq;            /* +3 */
    int8_t state;           /* +4, -1 = idle */
    uint8_t unknown_05[4];
    uint8_t volume;         /* +9 */
    int16_t pan;            /* +10 */
    uint8_t default_volume; /* +12 */
    uint8_t unknown_0d;
    int16_t default_pan;    /* +14 */
    uint8_t unknown_10[2];
    uint8_t mode;           /* +18 */
    uint8_t unknown_13[5];
} SfUnderscoreRecord;
typedef struct SfUnderscoreBlock { uint8_t unknown_00[4]; SfUnderscoreRecord *records; } SfUnderscoreBlock;
typedef struct SfMidiDescView { uint8_t unknown_00[6]; int16_t sep_count; } SfMidiDescView;
typedef struct SfSoundRecord {
    uint16_t flags;   /* low 5 bits: tone kind */
    uint8_t unknown_02[5];
    uint8_t pitch_hi; /* +7 */
    uint8_t pitch_lo; /* +8 */
    uint8_t volume;   /* +9 */
    uint16_t pan;     /* +10 */
    uint8_t unknown_0c[12];
} SfSoundRecord;
typedef struct SfSoundEvent {
    int16_t type;
    int16_t index;
    int32_t sound;
    uint8_t unknown_08[8];
    uint16_t value;   /* +16 */
    uint8_t unknown_12[6];
    struct SfSoundEvent *next; /* +24 on PS1 */
} SfSoundEvent;
typedef struct SfLoopSound {
    uint8_t unknown_00[2];
    uint8_t vab;          /* +2 */
    uint8_t unknown_03[2];
    uint8_t program;      /* +5 */
    uint8_t tone;         /* +6 */
    uint8_t unknown_07[9];
    int8_t voice_count;   /* +16 */
    uint8_t unknown_11[3];
    int32_t voice_field;  /* +20 */
} SfLoopSound;
extern SfUnderscoreRecord *gPlayingMIDIUnderscore;
extern void *gPlayingMIDIUnderscoreBlock;
extern int16_t gUnderscoreID;
extern int32_t gMusicPaused;
extern int32_t gMusicNumPaused;
extern SfSoundEvent *gSEvent;
extern SfSoundEvent gEventQue[8];
void StopMusicUnderscore(void);
void AdjustRunningMusicVol(void);
void SetLoopingVolume(SfLoopSound *sound, int16_t volume, int16_t pan);
SfSoundEvent *NewSoundEvent(int16_t type, int32_t sound, int16_t index);
SfSoundEvent *GetUnusedEvent(void);
void GetVoiceVolume(uint32_t vab, int16_t program, int16_t tone, int16_t volume, int16_t pan, int16_t *left, int16_t *right);
void SsUtSetDetVVol(int16_t voice, int16_t left, int16_t right);
void GetVolumesFromPan(int32_t volume, int32_t pan, int16_t *left, int16_t *right, int32_t mode);
void sub_800F7AFC(int16_t seq, int16_t sep, int16_t left, int16_t right);
void PauseMusicUnderscore(int32_t muted);
int16_t sub_800BFC68(void *block, int16_t id, int32_t volume, int16_t pan);
int32_t EGSAnimShowDetailDef(SfAnimDetail *detail);
extern const char SfEgsanimSourceFile[]; /* AUTHORED: "s/egsanim.c" assert file string */
extern char SfEmptyString[];   /* AUTHORED: "" */
extern char SfPluralSuffix[];  /* AUTHORED: "s" */
extern char *SfTakeAmmoFormat; /* AUTHORED: StringTakeAmmoMsg format pointer */
extern char *SfTakenText;      /* AUTHORED: StringTakeAmmoMsg trailing text pointer */
char *StringGetAmmoKind(int16_t item, uint8_t named, uint8_t plural);
int32_t StringTakeAmmoMsg(char *output, int16_t count, int16_t item, uint8_t named, uint8_t plural);
uint8_t PickupGetData(int16_t *pickup);
#ifdef SF_PS1_MATCHING
extern int abs(int value);
#define sfModulusAbs(x) abs(x)
#else
static inline int32_t sfModulusAbs(int32_t value)
{
    return value < 0 ? (int32_t)(0u - (uint32_t)value) : value;
}
#endif

/* Small helpers that US retail inlined into their callers (gcc 2.7.2 auto-inlining): the collision-box owner and
 * face bit helpers of iCobjHandleCollisionBox_RegisterBox and the settled test of TGTObjDispatch. They live here
 * because the matching build compiles each routine alone with this header. */
static inline void SfCobjBitSet(void *base, int32_t n)
{
    uint8_t *p = (uint8_t *)base;
    int32_t b = n;
    int32_t w;
    uint32_t m;

    if ((uint32_t)(uintptr_t)p & 3) {
        b = n + ((uint32_t)(uintptr_t)p & 3) * 8;
        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)p & ~3);
    }
    w = b >> 5;
    m = 1 << (b & 0x1F);
    ((uint32_t *)p)[w] |= m;
}
static inline void SfCobjBitClear(void *base, int32_t n)
{
    uint8_t *p = (uint8_t *)base;
    int32_t b = n;
    int32_t w;
    uint32_t m;

    if ((uint32_t)(uintptr_t)p & 3) {
        b = n + ((uint32_t)(uintptr_t)p & 3) * 8;
        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)p & ~3);
    }
    w = b >> 5;
    m = 1 << (b & 0x1F);
    ((uint32_t *)p)[w] &= ~m;
}
static inline void SfCobjBoxSetOwner(uint16_t *pad, int32_t id)
{
    int32_t v = *pad & 0xC00F;

    v |= (id & 0x3FF) << 4;
    *pad = (uint16_t)v;
}
static inline uint8_t sfTgtHasSettled(uint8_t *move)
{
    if ((move[264] == 0 || !(*(uint32_t *)(move + 404) & 0x100000)) && move[257] != 0)
        return 0;
    if (*(int32_t *)(move + 32) < -8192 || *(int32_t *)(move + 32) > 8192)
        return 0;
    if (*(int32_t *)(move + 36) < -8192 || *(int32_t *)(move + 36) > 8192)
        return 0;
    if (*(int32_t *)(move + 40) < -8192 || *(int32_t *)(move + 40) > 8192)
        return 0;
    if (*(int32_t *)(move + 160) < -8192 || *(int32_t *)(move + 160) > 8192)
        return 0;
    if (*(int32_t *)(move + 164) < -8192 || *(int32_t *)(move + 164) > 8192)
        return 0;
    if (*(int32_t *)(move + 168) < -8192 || *(int32_t *)(move + 168) > 8192)
        return 0;
    return 1;
}
#endif
