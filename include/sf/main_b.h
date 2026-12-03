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
    uint8_t unknown_24[20];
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
int32_t EGSFrameSetRotationMatrix(void *frame, void *reference, void *matrix);
int32_t EGSFrameSetMatrix(void *frame, void *reference, void *matrix);
void SoundSeqCallback(int32_t a, int32_t b, int32_t c);
void EGSFaceListInit(void *list, int32_t count);
void EGSDisplayPacketAreaFree(SfInfraredPacket *packet);

typedef struct SfAnimDetail {
    uint8_t unknown_00[10];
    uint8_t flags;
    uint8_t unknown_0b[5];
    struct SfAnimDetailOwner *owner;
} SfAnimDetail;

typedef struct SfAnimDetailOwner {
    uint8_t unknown_00[32];
    void *box;
} SfAnimDetailOwner;

typedef struct SfFrameLink {
    uint8_t unknown_00[32];
    struct SfFrameLink *parent;
} SfFrameLink;

typedef struct SfGLineOwner {
    uint8_t unknown_00[148];
    uint32_t lines;
} SfGLineOwner;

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
extern void *gXABlock[6];

int32_t EGSFileClose(uint32_t *file);
int32_t EGSAnimInitBox(SfAnimDetailOwner *owner, void *box);
int32_t EGSFrameRevolveYXZ(void *frame, void *reference, void *angles);

/* Reconstructed routines (src/recovered/egs_display_b.c, egs_frame_b.c, sound_b.c). */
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

#endif
