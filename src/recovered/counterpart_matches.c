#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#pragma warning(disable: 4146) /* frame axis components are negated as words */
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#endif

/* Retail routines with a prototype counterpart, reconstructed independently
   from the US retail executable. Names come from address-order alignment with
   the SCUS-94362 demo SIPHON.MAP (sha256 a53e94afceadd6550cbad22605889bcebd757f0d6cddb5997599d3535799853c)
   where neighbouring routines and sizes agree; other slots keep sub_ names. */

/* 0x80035F44: clears the camera shake magnitude word. */
void sub_80035F44(uint8_t *camera)
{
    *(int32_t *)(camera + 0x168) = 0;
}

/* 0x800BF02C */
int16_t SoundRegisterVABComplete(void)
{
    extern int16_t SsVabTransCompleted(int16_t immediate);
    extern int32_t SfWord_801163E8;
    extern uint32_t SfWord_801163EC;
    int16_t result;

    result = SsVabTransCompleted(0);
    if (result != 0 && SfWord_801163E8 != -1) {
        gVabBlock[SfWord_801163E8] = SfWord_801163EC;
        SfWord_801163E8 = -1;
    }
    return result;
}

/* 0x800C5D90 */
void GetGroupMember(int32_t group, int32_t member, int32_t *a, int32_t *b, int32_t *c)
{
    typedef struct SfGroupMembers {
        uint8_t a[0x10];
        uint8_t b[0x10];
        uint8_t c[0x10];
        uint8_t unknown_30[4];
    } SfGroupMembers;
    extern SfGroupMembers SfByte_80121FEA[];

    *a = SfByte_80121FEA[group].a[member];
    *b = SfByte_80121FEA[group].b[member];
    *c = SfByte_80121FEA[group].c[member];
}

/* 0x8008B7C8 */
void StringMaxedAmmoMsg(char *buffer, int16_t item, uint8_t named, uint8_t plural)
{
    extern char *gUseMsgs[];
    extern const char *SfWord_80116154;
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_MAXED_SPRINTF(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_MAXED_SPRINTF(out, format, a, b) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif

    SF_MAXED_SPRINTF(buffer, SfWord_80116154, gUseMsgs[item], sub_8008B668(item, named, plural));
#undef SF_MAXED_SPRINTF
}

/* 0x800C8E28 */
void EGSDisplaySetupTransformFrameToScreen(uint8_t *camera, SfLocalScreenMatrix *m)
{
    SfLocalScreenMatrix local;

    local.m[0][0] = m->m[0][0];
    local.m[0][1] = -m->m[0][1];
    local.m[0][2] = m->m[0][2];
    local.m[1][0] = -m->m[1][0];
    local.m[1][1] = m->m[1][1];
    local.m[1][2] = -m->m[1][2];
    local.m[2][0] = m->m[2][0];
    local.m[2][1] = -m->m[2][1];
    local.m[2][2] = m->m[2][2];
    local.t[0] = m->t[0];
    local.t[1] = -m->t[1];
    local.t[2] = m->t[2];
    EGSDisplaySetupTransformLocalToScreen(camera, &local);
}

/* 0x800CD9F4 */
void EGSDisplayFromLetterbox(void (*callback)(void))
{
    extern void iEGSDisplayFromLetterbox(void (*callback)(void));
    extern void iEGSDisplayToLetterbox(void (*callback)(void));

    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayToLetterbox, 0, (uint32_t)(uintptr_t)callback);
    iEGSDisplayFromLetterbox(callback);
}

/* 0x800CDA34 */
void EGSDisplayToLetterbox(void (*callback)(void))
{
    extern void iEGSDisplayFromLetterbox(void (*callback)(void));
    extern void iEGSDisplayToLetterbox(void (*callback)(void));

    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayFromLetterbox, 0, (uint32_t)(uintptr_t)callback);
    iEGSDisplayToLetterbox(callback);
}

/* 0x800DCC6C: transforms an axis into the frame's space and writes matrix column 0. */
int32_t EGSFrameSetLocalX(uint8_t *frame, SfAddress reference, const SfVector3 *axis)
{
    int32_t result;

    if (*(uint8_t **)(frame + 0x20) != 0) {
        SfVector3 v;

        result = EGSFrameTransformVector(axis, reference, *(SfAddress *)(*(uint8_t **)(frame + 0x20) + 0x20), &v);
        v.word[1] = -v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x0) = v.word[0];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x6) = v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0xC) = v.word[2];
        *(*(uint8_t **)(frame + 0x20) + 0x2C) = 1;
    } else {
        SfVector3 w;

        result = EGSFrameTransformVector(axis, reference, 0, &w);
        w.word[1] = -w.word[1];
        *(int16_t *)(frame + 0x0) = w.word[0];
        *(int16_t *)(frame + 0x6) = w.word[1];
        *(int16_t *)(frame + 0xC) = w.word[2];
    }
    return result;
}

/* 0x800DCD38: as EGSFrameSetLocalX for matrix column 1. */
int32_t EGSFrameSetLocalY(uint8_t *frame, SfAddress reference, const SfVector3 *axis)
{
    int32_t result;

    if (*(uint8_t **)(frame + 0x20) != 0) {
        SfVector3 v;

        result = EGSFrameTransformVector(axis, reference, *(SfAddress *)(*(uint8_t **)(frame + 0x20) + 0x20), &v);
        v.word[0] = -v.word[0];
        v.word[2] = -v.word[2];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x2) = v.word[0];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x8) = v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0xE) = v.word[2];
        *(*(uint8_t **)(frame + 0x20) + 0x2C) = 1;
    } else {
        SfVector3 w;

        result = EGSFrameTransformVector(axis, reference, 0, &w);
        w.word[0] = -w.word[0];
        w.word[2] = -w.word[2];
        *(int16_t *)(frame + 0x2) = w.word[0];
        *(int16_t *)(frame + 0x8) = w.word[1];
        *(int16_t *)(frame + 0xE) = w.word[2];
    }
    return result;
}

/* 0x800DCE10: as EGSFrameSetLocalX for matrix column 2. */
int32_t EGSFrameSetLocalZ(uint8_t *frame, SfAddress reference, const SfVector3 *axis)
{
    int32_t result;

    if (*(uint8_t **)(frame + 0x20) != 0) {
        SfVector3 v;

        result = EGSFrameTransformVector(axis, reference, *(SfAddress *)(*(uint8_t **)(frame + 0x20) + 0x20), &v);
        v.word[1] = -v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x4) = v.word[0];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0xA) = v.word[1];
        *(int16_t *)(*(uint8_t **)(frame + 0x20) + 0x10) = v.word[2];
        *(*(uint8_t **)(frame + 0x20) + 0x2C) = 1;
    } else {
        SfVector3 w;

        result = EGSFrameTransformVector(axis, reference, 0, &w);
        w.word[1] = -w.word[1];
        *(int16_t *)(frame + 0x4) = w.word[0];
        *(int16_t *)(frame + 0xA) = w.word[1];
        *(int16_t *)(frame + 0x10) = w.word[2];
    }
    return result;
}

/* 0x800DDBE8 */
void DoAssertPrint(const char *message, const char *file, int32_t line)
{
    extern const char SfText_8001397C[];
    extern const char SfText_801165D8[];
#ifdef SF_PS1_MATCHING
    extern int printf(const char *format, ...);
#define SF_ASSERT_PRINT2(format, a) printf(format, a)
#define SF_ASSERT_PRINT3(format, a, b) printf(format, a, b)
#else
#define SF_ASSERT_PRINT2(format, a) ((void)(format), (void)(a))
#define SF_ASSERT_PRINT3(format, a, b) ((void)(format), (void)(a), (void)(b))
#endif

    SF_ASSERT_PRINT3(SfText_8001397C, file, line);
    if (message != 0) {
        SF_ASSERT_PRINT2(SfText_801165D8, message);
    }
#undef SF_ASSERT_PRINT2
#undef SF_ASSERT_PRINT3
}

/* 0x800DE504: links the 850-node pool into the free list. */
void EGSListInit(void)
{
    extern SfListAddNode32 SfData_80122A88[];
    int32_t i;

    sf_list_state.count = 0;
    for (i = 0; i < 850; i++) {
        if (i < 849) {
            SfData_80122A88[i].next = (uint32_t)(uintptr_t)&SfData_80122A88[i + 1];
        } else {
            SfData_80122A88[i].next = 0;
        }
        if (i != 0) {
            SfData_80122A88[i].previous = (uint32_t)(uintptr_t)&SfData_80122A88[i - 1];
        } else {
            SfData_80122A88[i].previous = 0;
        }
        SfData_80122A88[i].value = 0;
    }
    sf_list_state.free_head = (uint32_t)(uintptr_t)SfData_80122A88;
}

/* 0x800DFBEC */
int32_t EGSHogOpenPC(int32_t a0, const char *name, uint32_t unused_word, uint32_t *output)
{
    extern int32_t EGSFileOpenPC(int32_t a0, const char *name, uint32_t *file);
    uint32_t file;
    int32_t result;

    if (name == 0 || name == sf_hog_open_invalid_name || output == 0) {
        return 1;
    }
    result = EGSFileOpenPC(a0, name, &file);
    if (result == 0) {
        result = EGSHogOpen_Common(file, unused_word, output, 0, 0);
    }
    return result;
}

/* 0x800E01A0 */
int32_t EGSFileReadHogDirectory(SfFileR *file, uint8_t *directory)
{
    extern const char SfEgsHogSourceName[];
    uint32_t read;

    if (EGSFileRead(file, directory, 0x800, &read) != 0) {
        return 0;
    }
    if (*(int32_t *)(directory + 0x10) != 0x800) {
        EGSDebugAssert(1, 0, SfEgsHogSourceName, 597);
    }
    *(int32_t *)(directory + 0x7F8) = CdPosToInt(file);
    *(int32_t *)(directory + 0x7FC) = *(int32_t *)((uint8_t *)file + 4);
    return 1;
}

/* 0x800DE058 */
int32_t EGSTextureMove(uint8_t *texture)
{
    SfTexAnimRect rect;
    uint8_t *image;
    uint8_t move;

    image = texture + 0xC;
    move = 1;
    if (image == 0) {
        return 19;
    }
    if (texture[9] != 1) {
        return 25;
    }
    if (*(uint8_t **)(texture + 4) != 0 && (*(uint8_t **)(texture + 4))[4] == 1) {
        move = 0;
    }
    if (move == 1) {
        (*(uint8_t **)(texture + 4))[4] = 1;
        rect.x = *(int16_t *)(image + 4);
        rect.y = *(int16_t *)(image + 6);
        rect.w = *(int16_t *)(image + 8);
        rect.h = *(int16_t *)(image + 10);
        MoveImage(&rect, *(int16_t *)*(uint8_t **)(texture + 4), *(int16_t *)(*(uint8_t **)(texture + 4) + 2));
    }
    return 0;
}

/* 0x8008D634 */
int32_t UseKey(void)
{
    typedef struct SfKeyRecord {
        int16_t ref_id;
        int16_t kind;
        int16_t unknown_04;
    } SfKeyRecord;
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    extern void sub_80025204(int16_t player, int32_t message);
    extern int32_t SfWord_8011683C;
    extern int32_t gPlayerOffsetWords[];
    extern SfKeyRecord SfHalf_8012175A[];
    int32_t i;

    for (i = 0; i < SfWord_8011683C; i++) {
        if (SfHalf_8012175A[i].kind == 4) {
            if (*(int16_t *)(ObjectMatchToRefID(SfHalf_8012175A[i].ref_id, 99) + 2) != SfHalf_8012175A[i].ref_id) {
                sub_80025204((int16_t)gPlayerOffsetWords[0], 34);
                return 1;
            }
        }
    }
    return 0;
}

/* 0x800DD018 */
int32_t EGSFrameLookAt_WithReferenceUpDirection(void *frame, void *target, SfRotVec *up, int32_t roll)
{
    SfVector3 from;
    SfVector3 to;
    SfRotVec direction;
    int32_t result;

    result = EGSFrameGetPosition(frame, NULL, &from);
    if (result == 0) {
        result = EGSFrameGetPosition(target, NULL, &to);
    }
    direction.vx = to.word[0] - from.word[0];
    direction.vy = to.word[1] - from.word[1];
    direction.vz = to.word[2] - from.word[2];
    if (result == 0) {
        result = EGSFrameSetOrientation_WithReferenceUpDirection(frame, NULL, &direction, up, roll);
    }
    return result;
}

/* 0x800E03F8 */
int32_t EGSGeometryINT_GetDistancePoint2Line(int32_t *point, int32_t *line, int32_t *distance)
{
    int32_t delta[4];
    int32_t direction[4];
    int32_t along[4];
    int32_t foot[4];
    int32_t offset[4];
    int32_t dot;

    delta[0] = point[0] - line[0];
    delta[1] = point[1] - line[1];
    delta[2] = point[2] - line[2];
    GTEMath_VectorNormal((uint32_t)(uintptr_t)(line + 4), (uint32_t)(uintptr_t)direction);
    sfVectorDotFIX(delta, direction, &dot);
    along[0] = EGSMathFIXMul(direction[0], dot);
    along[1] = EGSMathFIXMul(direction[1], dot);
    along[2] = EGSMathFIXMul(direction[2], dot);
    foot[0] = line[0] + along[0];
    foot[1] = line[1] + along[1];
    foot[2] = line[2] + along[2];
    offset[0] = point[0] - foot[0];
    offset[1] = point[1] - foot[1];
    offset[2] = point[2] - foot[2];
    EGSMath_VectorModulus(offset, distance);
    return 0;
}

/* 0x800E06B8 */
int32_t EGSGeometry_GetOrientationPoint2Plane(int32_t *point, int32_t *plane, int32_t *side)
{
    extern void sub_800D9C90(int32_t *in, int32_t *out);
    int32_t delta[4];
    int32_t normal[4];
    int32_t scaled[4];
    int32_t dot;
    int32_t sign;

    delta[0] = point[0] - plane[0];
    delta[1] = point[1] - plane[1];
    delta[2] = point[2] - plane[2];
    sub_800D9C90(delta, scaled);
    sub_800D9C90(plane + 4, normal);
    dot = EGSMathFIXMul(scaled[0], normal[0]) + EGSMathFIXMul(scaled[1], normal[1]) + EGSMathFIXMul(scaled[2], normal[2]);
    *side = dot;
    if (dot != 0) {
        sign = 1;
        if (dot < 0) {
            sign = -1;
        }
    } else {
        sign = 0;
    }
    *side = sign;
    return 0;
}

/* 0x800E0890 */
int32_t EGSGeometryFIX_VectorReflect(int32_t *vector, void *plane_normal, int32_t *reflected)
{
    int32_t normal[4];
    int32_t projected[4];
    int32_t dot;

    GTEMath_VectorNormal((uint32_t)(uintptr_t)plane_normal, (uint32_t)(uintptr_t)normal);
    sfVectorDotFIX(vector, normal, &dot);
    projected[0] = EGSMathFIXMul(normal[0], dot * 2);
    projected[1] = EGSMathFIXMul(normal[1], dot * 2);
    projected[2] = EGSMathFIXMul(normal[2], dot * 2);
    reflected[0] = vector[0] - projected[0];
    reflected[1] = vector[1] - projected[1];
    reflected[2] = vector[2] - projected[2];
    return 0;
}

/* 0x800E1D6C */
int32_t EGSGeometry_FaceGetNonUnitNormal(SfNormalFace *normal_face)
{
    extern void sub_800D9C90(int32_t *in, int32_t *out);
    extern void OuterProduct12(void *a, void *b, void *c);
    uint8_t *face = (uint8_t *)normal_face;
    int32_t *v0 = (int32_t *)(face + 4);
    int32_t *v1 = (int32_t *)(face + 0x14);
    int32_t *v2 = (int32_t *)(face + 0x24);
    int32_t edge_a[4];
    int32_t edge_b[4];
    int32_t scaled_a[4];
    int32_t scaled_b[4];
    int32_t result;

    if ((uint32_t)(*(int32_t *)face - 3) < 2) {
        edge_a[0] = v2[0] - v1[0];
        edge_a[1] = v2[1] - v1[1];
        edge_a[2] = v2[2] - v1[2];
        edge_b[0] = v0[0] - v1[0];
        edge_b[1] = v0[1] - v1[1];
        edge_b[2] = v0[2] - v1[2];
        sub_800D9C90(edge_a, scaled_a);
        sub_800D9C90(edge_b, scaled_b);
        OuterProduct12(scaled_a, scaled_b, face + 0x44);
        face[0x54] = 0;
        result = 0;
    } else {
        result = 1;
    }
    return result;
}
