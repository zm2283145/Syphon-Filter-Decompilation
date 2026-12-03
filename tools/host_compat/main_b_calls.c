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
uint8_t gFaceList[4];
void *gFaceCache;
int16_t gRevDepth;
int16_t gReverbOn;
int16_t gReverbWaiting;

static uint32_t main_b_calls;
SF_TEST_EXPORT uint32_t sf_test_main_b_calls(void) { return main_b_calls; }

int32_t DrawSync(int32_t mode) { (void)mode; main_b_calls++; return 0; }
void PadStopCom(void) { main_b_calls++; }
void SsUtSetReverbDepth(int16_t left, int16_t right) { (void)left; (void)right; main_b_calls++; }
int32_t EGSMath_VectorApplyReverseMatrix(void *a, void *b, void *c) { (void)a; (void)b; (void)c; main_b_calls++; return 0; }
int32_t EGSDisplayHAStart3(void *a, void *b, int32_t c, int32_t d, int32_t e) { (void)a; (void)b; (void)c; (void)d; (void)e; main_b_calls++; return 0; }
int32_t EGSFrameRotateYXZ(void *frame, void *reference, void *angles) { (void)frame; (void)reference; (void)angles; main_b_calls++; return 0; }
int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles) { (void)frame; (void)reference; (void)angles; main_b_calls++; return 0; }
int32_t EGSFrameSetRotationMatrix(void *frame, void *reference, void *matrix) { (void)frame; (void)reference; (void)matrix; main_b_calls++; return 0; }
int32_t EGSFrameSetMatrix(void *frame, void *reference, void *matrix) { (void)frame; (void)reference; (void)matrix; main_b_calls++; return 0; }
void SoundSeqCallback(int32_t a, int32_t b, int32_t c) { (void)a; (void)b; (void)c; main_b_calls++; }
void EGSFaceListInit(void *list, int32_t count) { (void)list; (void)count; main_b_calls++; }
void EGSDisplayPacketAreaFree(SfInfraredPacket *packet) { (void)packet; main_b_calls++; }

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
sint32 sf_EGSMath_VectorApplyReverseMatrix(sint32 a1, sint32 a2, uint32 a3) { main_b_record((uint32)a1, (uint32)a2, a3, 0, 0); return 0; }
sint32 sf_SsUtSetReverbDepth(sint16 left, sint16 right) { main_b_record((uint32)(sint32)left, (uint32)(sint32)right, 0, 0, 0); return 0; }
sint32 sf_EGSFrameSetRotationYXZ(sint32 a1, sint32 a2, sint32 a3) { main_b_record((uint32)a1, (uint32)a2, (uint32)a3, 0, 0); return 7; }
sint32 sf_EGSFrameSetRotationMatrix(sint32 a1, uint32 a2, uint32 a3) { main_b_record((uint32)a1, a2, a3, 0, 0); return 7; }
sint32 sf_EGSFrameSetMatrix(uint32 a1, uint32 a2, sint32 a3) { main_b_record(a1, a2, (uint32)a3, 0, 0); return 7; }
void sf_EGSFaceListInit(sint32 a1, sint16 a2) { main_b_record((uint32)a1, (uint32)(sint32)a2, 0, 0, 0); }
sint32 sub_800C4B1C(sint16 a1, sint32 a2, sint32 a3) { main_b_record((uint32)(sint32)a1, (uint32)a2, (uint32)a3, 0, 0); return 0; }
uint32 sub_800CB7B0(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint16 a9) { main_b_record((uint32)a1, (uint32)a2, (uint32)a3, (uint32)a4, (uint32)(sint32)a9); return 7; }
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
    case 6: return EGSFrameSetIdentityMatrix(scratch, scratch);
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