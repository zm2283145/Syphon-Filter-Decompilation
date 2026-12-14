#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#pragma warning(disable: 4146) /* frame axis components are negated as words */
#pragma warning(disable: 4244) /* narrowing stores mirror the original halfword writes */
#pragma warning(disable: 4701) /* box-face hit points are only read after the face test assigns them */
#pragma warning(disable: 4703) /* hot-box node-type switches have no default case, as compiled */
#endif
#if defined(__GNUC__) && __GNUC__ >= 5 && !defined(__clang__)
/* Hot-box node-type switches have no default case, as compiled. */
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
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

/* 0x8008C464: drops the use-message for a removed pickup and frees its key slot. */
void PickupRemoveUseMsg(int16_t id)
{
    typedef struct SfUseRecord {
        uint16_t message;
        int16_t ref_id;
        int16_t kind;
    } SfUseRecord;
    typedef struct SfUseSlot {
        int16_t ref_id;
        int16_t unknown_02[3];
    } SfUseSlot;
    extern int32_t SfWord_8011683C;
    extern int32_t SfWord_80116840;
    extern SfUseRecord SfHalf_80121758[];
    extern SfUseSlot SfHalf_80121738[];
    extern uint32_t gameObjectsInfoWords[];
    extern uint32_t gameObjectsModelInfoWords[];
    extern void TextRemoveString(int32_t message);
    extern void sub_8008BF10(int32_t index);
#ifdef SF_PS1_MATCHING
    extern void sub_8008BFEC(int32_t index);
#else
    extern void sub_8008BFEC(int32_t index, int16_t id);
#endif
    int32_t i;
    int16_t kind;

    for (i = 0; i < SfWord_8011683C; i++) {
        if (id == SfHalf_80121758[i].ref_id) {
            if (SfHalf_80121758[i].message != 0xFFFF) {
                TextRemoveString(SfHalf_80121758[i].message);
            }
            sub_8008BF10(i);
            break;
        }
    }
    if (id != 666) {
        kind = *(uint16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + *(int32_t *)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + id * 76) * 20);
    } else {
        kind = 666;
    }
    if (kind == 79 || kind == 80 || kind == 44) {
        for (i = 0; i < SfWord_80116840; i++) {
            if (id == SfHalf_80121738[i].ref_id) {
#ifdef SF_PS1_MATCHING
                sub_8008BFEC(i);
#else
                sub_8008BFEC(i, id);
#endif
                break;
            }
        }
    }
}

/* 0x800BEB64 */
int32_t SetupSound(int32_t has_cd)
{
    extern void SsInit(void);
    extern void SsSetTableSize(uint8_t *table, int16_t s_max, int16_t t_max);
    extern void SsSetMVol(int16_t left, int16_t right);
    extern void SsSetTickMode(int32_t mode);
    extern void sub_800F6324(void);
    extern uint8_t SfData_80132BE0[];
    extern int16_t SfHalf_80116858[];
    int16_t i;

    SsInit();
    gHasCD = has_cd;
    SsSetTableSize(SfData_80132BE0, 2, 16);
    for (i = 0; i < 8; i++) {
        gEventQue[i].index = -1;
    }
    for (i = 0; i < 16; i++) {
        gVabBlock[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        gMIDIDesc[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        SfHalf_80116858[i] = 127;
    }
    SsSetMVol(127, 127);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 127, 127);
    gReverbOn = 0;
    SsUtReverbOff();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    ClearMIDIMuteStatus();
    SsSetTickMode(3);
    sub_800F6324();
    SetStereoMode(1);
    return 1;
}

/* 0x800C7FB0: POLY_GT4 packet after a two-word link header; UVs from a texture record. */
void EGSDisplayBuildPoly4GT(uint32_t *packet, uint32_t xy0, uint32_t xy1, uint32_t xy2, uint32_t xy3, uint32_t c0, uint32_t c1, uint32_t c2, uint32_t c3, uint8_t *tex, int32_t abr)
{
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t u;
    int32_t v;
    int32_t w;
    int32_t h;
    uint8_t *p = (uint8_t *)packet;

    packet[1] = 0;
    packet[2] = 0x0C000000;
    packet[3] = c0 | 0x3C000000;
    packet[4] = xy0;
    packet[6] = c1;
    packet[7] = xy1;
    packet[9] = c2;
    packet[10] = xy2;
    packet[12] = c3;
    packet[13] = xy3;
    mode = *(uint32_t *)(tex + 12) & 3;
    shift = 0;
    if (mode == 0) {
        shift = 2;
    } else if (mode == 1) {
        shift = 1;
    }
    tpage = GetTPage(mode, abr, *(int16_t *)(tex + 16), *(int16_t *)(tex + 18)) & 0xFFFF;
    if (tpage < 16) {
        u = (*(int16_t *)(tex + 16) - tpage * 64) << shift;
    } else {
        u = (*(int16_t *)(tex + 16) - (tpage - 16) * 64) << shift;
    }
    if (*(int16_t *)(tex + 18) < 256) {
        v = *(int16_t *)(tex + 18);
    } else {
        v = *(int16_t *)(tex + 18) - 256;
    }
    w = (*(uint16_t *)(tex + 20) << shift) - 1;
    h = *(uint16_t *)(tex + 22) - 1;
    p[20] = u;
    p[21] = v;
    *(uint16_t *)(p + 22) = (*(uint16_t *)(tex + 30) << 6) | ((*(uint16_t *)(tex + 28) >> 4) & 0x3F);
    p[32] = u + w;
    p[33] = v;
    *(uint16_t *)(p + 34) = tpage;
    p[44] = u;
    p[45] = v + h;
    p[56] = u + w;
    p[57] = v + h;
}

/* 0x800CD824 */
void iEGSDisplayFromLetterbox(void (*callback)(void))
{
    typedef struct SfLetterboxCamera {
        uint8_t unknown_00[12];
        int16_t *rect;
        uint8_t unknown_10[228];
    } SfLetterboxCamera;
    extern SfLetterboxCamera SfData_8012D698[];
    uint8_t pending;
    int32_t i;
    int16_t *rect;

    pending = 0;
    for (i = 0; i < 3; i++) {
        rect = SfData_8012D698[i].rect;
        if (callback == 0) {
            while (rect[3] < 240) {
                rect[3] += 4;
                rect[1] -= 2;
            }
        } else if (rect[3] < 240) {
            pending = 1;
            rect[3] += 4;
            rect[1] -= 2;
        }
    }
    if (callback != 0) {
        if (pending) {
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iEGSDisplayFromLetterbox, 2, (uint32_t)(uintptr_t)callback);
        } else {
            callback();
        }
    }
}

/* 0x800D837C */
int32_t EGSDeviceControllerPoll(void)
{
    typedef struct SfPadDevice {
        uint8_t unknown_00;
        uint8_t present;
        uint8_t unknown_02[58];
    } SfPadDevice;
    extern SfPadDevice SfData_80122478[8];
    extern uint8_t SfData_80122658[2][34];
    extern void sub_800D7AEC(void *device, uint8_t *packet, int32_t port);
    int32_t port;

    for (port = 0; port < 2; port++) {
        if (SfData_80122658[port][1] == 0x80) {
            sub_800D7AEC(&SfData_80122478[port * 4 + 0], &SfData_80122658[port][2], port);
            sub_800D7AEC(&SfData_80122478[port * 4 + 1], &SfData_80122658[port][10], port);
            sub_800D7AEC(&SfData_80122478[port * 4 + 2], &SfData_80122658[port][18], port);
            sub_800D7AEC(&SfData_80122478[port * 4 + 3], &SfData_80122658[port][26], port);
        } else {
            sub_800D7AEC(&SfData_80122478[port * 4 + 0], &SfData_80122658[port][0], port);
            SfData_80122478[port * 4 + 1].present = 0;
            SfData_80122478[port * 4 + 2].present = 0;
            SfData_80122478[port * 4 + 3].present = 0;
        }
    }
    return 0;
}

/* 0x800CAED0 */
int32_t EGSDisplayCameraMalloc(uint8_t *camera, int32_t packet_size)
{
    typedef struct SfGsOT {
        uint32_t length;
        void *org;
        uint32_t offset;
        uint32_t point;
        void *tag;
    } SfGsOT;
    /* SfData_8013D560 is an address-only view of gOtbl as an array of GsOT headers. */
    extern SfGsOT SfData_8013D560[];
    extern uint8_t SfData_801550E0[];
    int32_t i;
    int32_t bits;
    int32_t size;
    int32_t j;

    i = camera[9] * 2;
    bits = camera[10];
    size = 0;
    if (SfData_8013D560[i].length != 0) {
        return 0;
    }
    for (j = i; j < i + 2; j++) {
        size = 4 << bits;
        SfData_8013D560[j].length = bits;
        SfData_8013D560[j].org = EGSMemMalloc(size);
        GsClearOt(0, 0, &SfData_8013D560[j]);
    }
    if (packet_size > 0) {
        sf_packet_area_end[0] = SfData_801550E0;
        gOutPacket = SfData_801550E0 + packet_size * 64;
        gPacketAreaSize = packet_size * 64;
        gPacketAreaSafeSize = packet_size * 64;
        gInitHeap = gOutPacket + packet_size * 64;
    }
    return size * 2;
}

/* 0x800CC908 */
void EGSDisplayInitBillboardAnimation(uint8_t *billboard, int16_t *frames, int32_t count)
{
    typedef struct SfBillboardAnim {
        uint8_t count;
        uint8_t speed;
        int16_t frame;
        int32_t timer;
        int16_t *frames;
    } SfBillboardAnimState;
    extern int rand(void);
    SfBillboardAnimState *anim;
    int16_t *table;
    int32_t i;
    int16_t u;
    int16_t v;
    /* Never referenced; retail still reserves its 8-byte stack slot. */
    int16_t unused[4];

    (void)unused;
    anim = EGSMemMalloc(12);
    table = EGSMemMalloc(count * 4);
    for (i = 0; i < count; i++) {
        u = frames[i * 2];
        v = frames[i * 2 + 1];
        table[i * 2] = u - ((u >> 6) << 6);
        table[i * 2 + 1] = v & 0xFF;
    }
    anim->frames = table;
    anim->count = count;
    anim->frame = rand() % count;
    anim->speed = rand() % 3 + 4;
    anim->timer = 0;
    *(uint32_t *)(*(uint8_t **)(billboard + 16) + 40) |= 0x10000000;
    *(SfBillboardAnimState **)(billboard + 24) = anim;
}

/* 0x800E18B4 */
int32_t EGSGeometryFIX_VectorProjectOnPlaneAlongY(int32_t *point, int32_t *normal, int32_t *out)
{
    typedef struct SfFixVector { int32_t x; int32_t y; int32_t z; int32_t pad; } SfFixVector;
    extern void OuterProduct12(void *a, void *b, void *c);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    SfFixVector up = { 0, 0x1000, 0, 0 };
    SfFixVector across;
    SfFixVector slope;
    int32_t scaled;
    int32_t ax;
    int32_t product;
    int32_t divisor;
    int32_t az;

    OuterProduct12(&up, point, &across);
    OuterProduct12(&across, normal, &slope);
    out[0] = point[0];
    out[2] = point[2];
    ax = slope.x;
    if (ax != 0 || slope.z != 0) {
        az = slope.z;
        if (ax < 0) ax = -ax;
        if (az < 0) az = -az;
        ax = ax < az;
        if (!ax) {
            product = EGSMathFIXMul(out[0], slope.y);
            divisor = slope.x;
        } else {
            product = EGSMathFIXMul(out[2], slope.y);
            divisor = slope.z;
        }
        /* Retail keeps the product in an addressable stack slot. */
        *(&scaled) = product;
        out[1] = EGSMathFIXDiv(scaled, divisor);
    } else {
        out[1] = 0;
    }
    return 0;
}

/* 0x800BFA30: ReleaseMIDI (demo MAP name). Stops and closes a loaded
   MIDI descriptor, then compacts the six-entry descriptor table. */
void ReleaseMIDI(void *midi)
{
    typedef struct SfMidiDescriptor {
        uint8_t unknown_00[4];
        int16_t is_sep;
        int16_t sep_count;
        uint8_t unknown_08[4];
        int16_t access;
    } SfMidiDescriptor;
    extern void SsSeqClose(int16_t access);
    extern void SsSepClose(int16_t access);
    extern void SsSetMarkCallback(int16_t access, int16_t sep, void *callback);
    int16_t i;
    int16_t j;

    for (i = 0; SF_SOUND_PTR(gMIDIDesc[i]) != midi && i < 6; i++) {
    }
    if (i == 6) {
        return;
    }
    if (((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->is_sep == 0) {
        SsSeqStop(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access);
        SsSeqClose(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access);
    } else {
        for (j = 0; j < ((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->sep_count; j++) {
            SsSepStop(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access, j);
            SsSetMarkCallback(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access, j, 0);
        }
        SsSepClose(((SfMidiDescriptor *)SF_SOUND_PTR(gMIDIDesc[i]))->access);
    }
    for (; i < 5; i++) {
        gMIDIDesc[i] = gMIDIDesc[i + 1];
    }
    gMIDIDesc[i] = 0;
}

/* 0x800C0A78: PauseMusicUnderscore (demo MAP name). Pauses the playing
   underscore separators, or replays the paused ones on resume. */
void sub_800C0A78(int32_t muted)
{
    extern int16_t SsIsEos(int16_t access, int16_t sep);
    extern void SsSepPause(int16_t access, int16_t sep);
    extern void SsSepReplay(int16_t access, int16_t sep);
    extern void EnterCriticalSection(void);
    extern void ExitCriticalSection(void);
    extern uint8_t SfByte_80130D08[];
    int32_t n;
    int32_t i;

    if (gPlayingMIDIUnderscore == 0) {
        return;
    }
    if (gPlayingMIDIUnderscore[gUnderscoreID].state == -1) {
        return;
    }
    if (gMusicPaused == muted) {
        return;
    }
    if (muted) {
        gMusicNumPaused = 0;
        n = FindMIDIByID(gPlayingMIDIUnderscore[gUnderscoreID].seq);
        for (i = 0; i < ((SfMidiDescView *)SF_SOUND_PTR(gMIDIDesc[n]))->sep_count; i++) {
            if (SsIsEos(gPlayingMIDIUnderscore[gUnderscoreID].seq, i)) {
                gMusicPaused = 1;
                SfByte_80130D08[gMusicNumPaused] = i;
                gMusicNumPaused++;
                SsSepPause(gPlayingMIDIUnderscore[gUnderscoreID].seq, i);
            }
        }
    } else {
        gMusicPaused = 0;
        if (gMusicNumPaused != 0) {
            EnterCriticalSection();
            for (i = 0; i < gMusicNumPaused; i++) {
                SsSepReplay(gPlayingMIDIUnderscore[gUnderscoreID].seq, SfByte_80130D08[i]);
            }
            gMusicNumPaused = 0;
            ExitCriticalSection();
        } else if (sub_800BFC68(gPlayingMIDIUnderscoreBlock, gUnderscoreID,
                                gPlayingMIDIUnderscore[gUnderscoreID].volume,
                                gPlayingMIDIUnderscore[gUnderscoreID].pan) == -1) {
            gMusicPaused = 1;
        }
    }
}

/* 0x800C34C0: GetVolumesFromPan (demo MAP name). Splits a volume into
   left/right levels from a 0-359 degree pan, attenuating sounds behind. */
void sub_800C34C0(int32_t volume, int32_t pan, int16_t *left, int16_t *right, int32_t mode)
{
    extern int16_t SfHalf_80116858[];
    extern int16_t gStereoMode;
    int16_t level;
    int16_t angle;
    int16_t position;
    int32_t behind;

    level = (int16_t)volume * SfHalf_80116858[(int16_t)mode] / 127;
    if (level == 0) {
        *right = 0;
        *left = 0;
        return;
    }
    angle = pan;
    behind = 0;
    if (angle >= 91 && angle <= 269) {
        behind = 90 - abs(angle - 180);
        angle = 180 - angle;
        if (angle < 0) {
            angle += 360;
        }
    }
    if (angle > 90) {
        angle -= 360;
    }
    position = (angle + 91) * 127 / 180;
    if (gStereoMode == 0) {
        if (behind) {
            *left = *right = level * 95 / 100;
        } else {
            *left = *right = level;
        }
    } else {
        if (position == 64) {
            *left = level;
            *right = level;
        } else if (position < 64) {
            *left = level;
            *right = level * position / 64;
        } else {
            *left = level * (127 - position) / 64;
            *right = level;
        }
        if (behind) {
            *left = *left - *left / 4 * behind / 90;
            *right = *right - *right / 4 * behind / 90;
        }
    }
    if (*left == 0) {
        *left = 1;
    }
    if (*right == 0) {
        *right = 1;
    }
}

/* 0x800BED9C: SoundRegisterVABPartly (prototype MAP name). Opens a VAB header
   in the next free slot 8-15, transfers its body (whole or partly) and
   restores the game sound records the header carries. */
int32_t sub_800BED9C(int32_t a0, int32_t a1, int32_t a2)
{
    typedef struct SfVabRecordView {
        uint16_t kind;
        uint8_t vab;
        uint8_t seq;
        uint8_t unk4[3];
        uint8_t tone;
        uint32_t unk8[4];
    } SfVabRecordView;

    typedef struct SfVabHeaderView {
        uint32_t tag;
        uint32_t records;
        int32_t vab_id;
        uint8_t count;
    } SfVabHeaderView;

    extern int16_t SsVabOpenHeadSticky(uint8_t *header, int16_t vab, uint32_t spu_address);
    extern int16_t SsVabTransBody(uint8_t *body, int16_t vab);
    extern int16_t SsVabTransBodyPartly(uint8_t *body, uint32_t size, int16_t vab);
    extern uint32_t SfWord_8010DECC[];
    extern int32_t SfWord_801163E8;
    extern uint32_t SfWord_801163EC;
    SfVabRecordView saved[69];
    SfVabRecordView *records;
    uint32_t offset;
    uint32_t tag;
    int32_t count;
    int32_t vab;
    int32_t result;
    int32_t kind;
    int32_t i;

    if (((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id == -1) {
        for (result = 8; result < 16; result++) {
            if (gVabBlock[result] == 0) {
                break;
            }
        }
        if (result == 16) {
            return 0;
        }
        ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id = result;
    }
    vab = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id;
    if (SfWord_8010DECC[vab] == 0) {
        return 0;
    }
    offset = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records;
    count = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->count;
    tag = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->tag;
    records = (SfVabRecordView *)((uint8_t *)SF_SOUND_PTR(a0) + offset);
    for (i = 0; i < count; i++) {
        saved[i] = records[i];
    }
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->tag = 0x56414270;
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records = 7;
    result = SsVabOpenHeadSticky((uint8_t *)SF_SOUND_PTR(a0), ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id, SfWord_8010DECC[((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id]);
    if (result == -1) {
        return 0;
    }
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id = result;
    if (a2 == 0) {
        result = SsVabTransBody((uint8_t *)SF_SOUND_PTR(a1), ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id);
    } else {
        result = SsVabTransBodyPartly((uint8_t *)SF_SOUND_PTR(a1), a2, ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id);
    }
    SfWord_801163EC = a0;
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->tag = tag;
    ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records = (uint32_t)(uintptr_t)records;
    SfWord_801163E8 = ((SfVabHeaderView *)SF_SOUND_PTR(a0))->vab_id;
    for (i = 0; i < count; i++) {
        records[i] = saved[i];
        kind = records[i].kind & 0x1F;
        if (!(kind == 7 || kind == 8) && !(kind == 9 || kind == 10)) {
            records[i].vab = vab;
            if (kind != 2) {
                records[i].seq = records[i].tone;
            }
        }
    }
    if (result == -1) {
        ((SfVabHeaderView *)SF_SOUND_PTR(a0))->records = offset;
        SfWord_801163E8 = result;
        SfWord_801163EC = 0;
        return 0;
    }
    if (a2 == 0 || result >= 0) {
        return a0;
    }
    return 0;
}

/* 0x800DD5BC: EGSFrameScale (prototype MAP name). Scales each matrix column
   by the matching vector component, clamping to +/-32767. */
int32_t EGSFrameScale(int16_t *matrix, int32_t *scale)
{
#define SF_FRAME_FIXMUL(a, b, out) (*(out) = EGSMathFIXMul((a), (b)))
#define SF_FRAME_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SF_FRAME_MAX(a, b) ((a) < (b) ? (b) : (a))
#define SF_FRAME_CLAMP(v) SF_FRAME_MAX(SF_FRAME_MIN((v), 32767), -32767)
    int32_t product;
    int16_t *elements;

    elements = matrix;

    SF_FRAME_FIXMUL(elements[0], scale[0], &product);
    elements[0] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[3], scale[0], &product);
    elements[3] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[6], scale[0], &product);
    elements[6] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[1], scale[1], &product);
    elements[1] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[4], scale[1], &product);
    elements[4] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[7], scale[1], &product);
    elements[7] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[2], scale[2], &product);
    elements[2] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[5], scale[2], &product);
    elements[5] = SF_FRAME_CLAMP(product);
    SF_FRAME_FIXMUL(elements[8], scale[2], &product);
    elements[8] = SF_FRAME_CLAMP(product);
    return 0;
}

/* 0x800DDD88: EGSTextureCreateAnimated (prototype MAP name). Links a texture to
   the shared animation slot for its size, allocating a new slot from the
   50-entry pool when none matches. */
int32_t EGSTextureCreateAnimated(uint8_t *texture, int16_t *size)
{
    typedef struct SfTexAnimSlot {
        int16_t x;
        int16_t y;
        uint8_t used;
        uint8_t pad5[3];
        struct SfTexAnimSlot *next;
    } SfTexAnimSlot;
    extern SfTexAnimSlot *SfWord_801165E0;
    extern int16_t SfHalf_801165E4;
    extern SfTexAnimSlot SfData_80122830[];
    extern const char SfEgstexSourceFile[];
    SfTexAnimSlot *slot;
    SfTexAnimSlot *entry;

    if (texture == 0) {
        return 19;
    }
    if ((uint16_t)size[0] >= 1024) {
        return 14;
    }
    if ((uint16_t)size[1] >= 512) {
        return 14;
    }
    texture[8] = 1;
    slot = SfWord_801165E0;
    if (slot != 0) {
        do {
            if (slot->x == size[0] && slot->y == size[1]) {
                *(SfTexAnimSlot **)(texture + 4) = slot;
                slot = 0;
            } else if (slot->next == 0) {
                entry = &SfData_80122830[SfHalf_801165E4++];
                if (SfHalf_801165E4 >= 50) {
                    EGSDebugAssert(1, 0, SfEgstexSourceFile, 158);
                }
                if (entry != 0) {
                    entry->x = size[0];
                    entry->y = size[1];
                    entry->used = 0;
                    entry->next = 0;
                    *(SfTexAnimSlot **)(texture + 4) = entry;
                    slot->next = entry;
                    slot = 0;
                }
            } else {
                slot = slot->next;
            }
        } while (slot != 0);
    } else {
        entry = &SfData_80122830[SfHalf_801165E4++];
        if (SfHalf_801165E4 >= 50) {
            EGSDebugAssert(1, 0, SfEgstexSourceFile, 182);
        }
        if (entry != 0) {
            entry->x = size[0];
            entry->y = size[1];
            entry->used = 0;
            entry->next = 0;
            SfWord_801165E0 = entry;
            *(SfTexAnimSlot **)(texture + 4) = entry;
        }
    }
    return 0;
}

/* 0x800CCABC: EGSDisplayStopLevel (prototype MAP name). Clears per-level
   display lists and state, then flushes the three cameras. */
void EGSDisplayStopLevel(void)
{
    typedef struct SfStopLevelCamera {
        uint8_t head[6];
        uint16_t flags_6;
        uint8_t mid[0x9C - 8];
        int32_t word_9c;
        uint8_t tail[244 - 0xA0];
    } SfStopLevelCamera;
#ifdef SF_PS1_MATCHING
    extern SfStopLevelCamera sfStopLevelCameras[] __asm__("SfData_8012D698");
#define SF_STOP_CAMERAS sfStopLevelCameras
    extern int32_t sfStopTexAnimHead __asm__("gTextureAnimationList");
    extern int32_t sfStopFlashlightHead __asm__("gFlashlightList");
    extern int32_t sfStopPointSourceHead __asm__("gPointSourceList");
#define SF_STOP_TEXANIM sfStopTexAnimHead
#define SF_STOP_FLASHLIGHT sfStopFlashlightHead
#define SF_STOP_POINTSOURCE sfStopPointSourceHead
#else
    extern void *sf_host_display_cameras(void);
#define SF_STOP_CAMERAS ((SfStopLevelCamera *)sf_host_display_cameras())
#define SF_STOP_TEXANIM gTextureAnimationList[0]
#define SF_STOP_FLASHLIGHT gFlashlightList[0]
#define SF_STOP_POINTSOURCE gPointSourceList[0]
#endif
    int32_t i;

    gFrameRate = 0;
    SF_STOP_TEXANIM = 0;
    SF_STOP_CAMERAS[0].word_9c = 0;
    SF_STOP_FLASHLIGHT = 0;
    SF_STOP_POINTSOURCE = 0;
    gFlashEffect = 0;
    SF_STOP_CAMERAS[0].flags_6 &= 0xFF2E;
    for (i = 0; i < 3; i++) {
        EGSDisplayFlushCamera((SfDisplayView *)&SF_STOP_CAMERAS[i]);
    }
    sub_800CA750();
#undef SF_STOP_CAMERAS
#undef SF_STOP_TEXANIM
#undef SF_STOP_FLASHLIGHT
#undef SF_STOP_POINTSOURCE
}

/* 0x80049E1C: iMovementUpdate7 (prototype MAP name). Counts consecutive frames a
   timed movement object has been settled (all velocities within +/-8192) and not
   held, and removes it from movement once the count reaches its limit. On PS1 the
   two GNU statement expressions stand in for small inlined tests in the original. */
void iMovementUpdate7(void)
{
    extern uint8_t *SfMovementInitWord;
    extern int32_t MovementRemoveGobj(uint8_t *gobj);
#define SF_MOVE7_SMALL(v, offset) (*(int32_t *)((v) + (offset)) >= -8192 && *(int32_t *)((v) + (offset)) <= 8192)
#define SF_MOVE7_SETTLED_TEST(v) \
    (((v[264] != 0 && (*(uint32_t *)(v + 404) & 0x100000) != 0) || v[257] == 0) \
        && SF_MOVE7_SMALL(v, 32) && SF_MOVE7_SMALL(v, 36) && SF_MOVE7_SMALL(v, 40) \
        && SF_MOVE7_SMALL(v, 160) && SF_MOVE7_SMALL(v, 164) && SF_MOVE7_SMALL(v, 168))
#define SF_MOVE7_HELD_TEST(owner) \
    (((*(uint32_t *)(*(uint8_t **)((owner) + 16) + 40) & 0x400000) != 0 \
        && (((owner)[8] & 0x10) != 0 || *(uint8_t **)(gobj + 12) == 0)) || cm[256] != 0)
#ifdef SF_PS1_MATCHING
#define SF_MOVE7_SETTLED ({ \
        uint8_t *v = *(uint8_t **)(gobj + 12); \
        uint8_t settled; \
        if (SF_MOVE7_SETTLED_TEST(v)) \
            settled = 1; \
        else \
            settled = 0; \
        settled; \
    })
#define SF_MOVE7_HELD ({ \
        uint8_t *owner = *(uint8_t **)(gobj + 8); \
        int32_t held = 0; \
        if (SF_MOVE7_HELD_TEST(owner)) \
            held = 1; \
        held; \
    })
#else
#define SF_MOVE7_SETTLED ((uint8_t)(SF_MOVE7_SETTLED_TEST((*(uint8_t **)(gobj + 12))) ? 1 : 0))
#define SF_MOVE7_HELD (SF_MOVE7_HELD_TEST((*(uint8_t **)(gobj + 8))) ? 1 : 0)
#endif
    uint8_t *gobj;
    uint8_t *next;
    uint8_t *cm;

    for (gobj = SfMovementInitWord; gobj != 0; gobj = next) {
        cm = *(uint8_t **)(gobj + 12);
        next = *(uint8_t **)(cm + 420);
        if (cm[352] != 0) {
            if (SF_MOVE7_SETTLED && !(int16_t)SF_MOVE7_HELD) {
                cm[353]++;
            } else {
                cm[353] = 0;
            }
            if (cm[353] >= cm[352]) {
                MovementRemoveGobj(gobj);
            }
        }
    }
#undef SF_MOVE7_HELD
#undef SF_MOVE7_SETTLED
#undef SF_MOVE7_HELD_TEST
#undef SF_MOVE7_SETTLED_TEST
#undef SF_MOVE7_SMALL
}

/* 0x800498B4: iMovementUpdate1_2 (prototype MAP name). For each movement object,
   refreshes humans via sub_80048B0C; for collision mode 3, finds the lowest of
   the eight Y-mirrored bounding-box corners and caches it in the movement block. */
void iMovementUpdate1_2(void)
{
    extern uint8_t *SfMovementInitWord;
    extern void sub_80048B0C(uint8_t *gobj);
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfLowMatrix;
    typedef struct { int16_t x, y, z, w; } SfLowPoint;
    typedef struct { int32_t x, y, z, w; } SfLowVec;
    uint8_t *gobj;
    uint8_t *cm;

    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        cm = *(uint8_t **)(gobj + 12);
        {
            uint8_t *move = *(uint8_t **)(gobj + 12);
            SfLowVec lowest;
            struct { int32_t box[8]; SfLowPoint points[8]; } bp;
            SfLowMatrix m;
            SfLowMatrix *src;
            SfLowVec *low;
            int32_t *box;
            int32_t t;
            int32_t i;

            box = bp.box;
            if ((uint8_t)(gobj[34] - 1) < 2) {
                sub_80048B0C(gobj);
            } else if (move[265] == 3) {
                low = &lowest;
                src = *(SfLowMatrix **)(*(uint8_t **)(gobj + 8) + 12);
                m.m[0] = src->m[0];
                m.m[1] = -src->m[1];
                m.m[2] = src->m[2];
                m.m[3] = -src->m[3];
                m.m[4] = src->m[4];
                m.m[5] = -src->m[5];
                m.m[6] = src->m[6];
                m.m[7] = -src->m[7];
                m.m[8] = src->m[8];
                m.t[0] = src->t[0];
                m.t[1] = -src->t[1];
                m.t[2] = src->t[2];
                EGSAnimGetBox((void *)*(uint8_t **)(gobj + 8), 0, (void *)box);
                t = bp.box[1];
                bp.box[1] = -bp.box[5];
                bp.box[5] = -t;
                EGSGeometry_GetBoxPoints(box, (void *)bp.points, (void *)&m);
                lowest.x = bp.points[0].x;
                lowest.y = bp.points[0].y;
                lowest.z = bp.points[0].z;
                for (i = 1; i < 8; i++) {
                    if ((bp.points + i)->y < low->y) {
                        low->x = bp.points[i].x;
                        low->y = bp.points[i].y;
                        low->z = bp.points[i].z;
                    }
                }
                *(SfLowVec *)(move + 268) = lowest;
            }
        }
    }
}

/* 0x80060334: NPCRemoveDead (prototype MAP name). Picks the highest-scoring dead
   NPC that is not the player's target and retires it (generated NPCs through
   sub_8005FBCC, others by flagging the object). */
void NPCRemoveDead(void)
{
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void sub_8005FBCC(uint8_t *npc);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfRemoveDeadObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfRemoveDeadPlayer[] __asm__("gObjPlayer");
#define SF_OBJECTS_INFO sfRemoveDeadObjects[0]
#define SF_PLAYER sfRemoveDeadPlayer[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_OBJECTS_INFO gameObjectsInfo
#define SF_PLAYER gObjPlayer
#endif
    int32_t best = 0;
    uint8_t *victim = 0;
    int32_t id;
    int32_t i;
    uint8_t *obj;
    uint8_t *ai;
    int32_t score;

    getNPCIndex = 0;
    {
        int32_t k;
        for (k = 0; k < 6; k++) {
            id = npcList[k];
            if (id >= 0) {
                getNPCIndex = (int16_t)(k + 1);
                break;
            }
        }
    }
    while (id >= 0) {
        obj = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
        if (*(int16_t *)(*(uint8_t **)(obj + 24) + 8) == -1 && obj[34] != 8
                && ((*(uint8_t **)(obj + 8))[8] & 0x40) == 0
                && id != **(int16_t **)(SF_PLAYER + 20)) {
            ai = *(uint8_t **)(obj + 28);
            score = *(int16_t *)(ai + 44);
            if (*(uint32_t *)(ai + 32) & 0x20) {
                score += 100;
            }
            if (best < score) {
                best = score;
                victim = obj;
            }
        }
        id = -1;
        for (i = getNPCIndex; i < 6; i++) {
            id = npcList[i];
            if (id >= 0) {
                getNPCIndex = (int16_t)(i + 1);
                break;
            }
        }
    }
    if (victim != 0) {
        (*(uint8_t **)(victim + 28))[65] = 0;
        if (*(uint32_t *)(*(uint8_t **)(victim + 28) + 32) & 0x20) {
            sub_8005FBCC(victim);
        } else {
            victim[35] |= 2;
        }
    }
#undef SF_OBJECTS_INFO
#undef SF_PLAYER
}

/* 0x800288BC: CASInit (prototype MAP name). Counts each animation set's
   sequences, allocates the object's CAS state and request queue, and lazily
   allocates the shared notify list. */
void CASInit(int32_t id, uint8_t *sets, uint8_t *actions, int32_t maxRequests)
{
    extern const char SfCasSourceFile[];
    extern uint8_t SfCASNotifyData[16];
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfCasInitObjects[] __asm__("gameObjectsInfo");
#define SF_OBJECTS_INFO sfCasInitObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_OBJECTS_INFO gameObjectsInfo
#endif
    uint8_t *base = sets;
    uint8_t *act = actions;
    int32_t max = maxRequests;
    uint8_t *runtime;
    uint8_t *cas;
    uint8_t *queue;
    int16_t *seq;
    int16_t n;
    int32_t i;

    runtime = *(uint8_t **)((uint8_t *)&SF_OBJECTS_INFO[id] + 52);
    i = 0;
next_set:
    n = 0;
    seq = *(int16_t **)(sets + 24);
count:
    if (*seq >= 0) {
        seq += 12;
        n++;
        goto count;
    }
    *(int16_t *)(sets + 42) = n;
    i++;
    sets += 44;
    if (i < 108) {
        goto next_set;
    }
    cas = EGSMemMalloc(24);
    if (cas == 0) {
        EGSDebugAssert(1, 0, SfCasSourceFile, 615);
    }
    queue = EGSMemMalloc(172);
    if (queue == 0) {
        EGSDebugAssert(1, 0, SfCasSourceFile, 619);
    }
    *(void **)(queue + 4) = EGSMemMalloc(max * 4);
    if (*(void **)(queue + 4) == 0) {
        EGSDebugAssert(1, 0, SfCasSourceFile, 622);
    }
    queue[0] = 0;
    queue[1] = max;
    *(int32_t *)(queue + 8) = -1;
    *(int16_t *)(queue + 108) = 0;
    for (i = 0; i < 3; i++) {
        ((int32_t *)(queue + 12))[i] = 255;
        ((int32_t *)(queue + 24))[i] = 0;
    }
    cas[8] = 1;
    cas[9] = 1;
    *(uint8_t **)(cas + 12) = queue;
    *(uint8_t **)(cas + 16) = base;
    *(uint8_t **)(cas + 20) = act;
    *(uint8_t **)(runtime + 16) = cas;
    *(int32_t *)cas = 0;
    *(int32_t *)(*(uint8_t **)(runtime + 16) + 4) = 0;
    if (*(void **)(SfCASNotifyData + 4) == 0) {
        SfCASNotifyData[0] = 0;
        SfCASNotifyData[1] = 20;
        *(void **)(SfCASNotifyData + 4) = EGSMemMalloc(172);
        if (*(void **)(SfCASNotifyData + 4) == 0) {
            EGSDebugAssert(1, 0, SfCasSourceFile, 663);
        }
    }
#undef SF_OBJECTS_INFO
}

/* 0x80045138: WeaponUpdate (prototype MAP name). Shows dropped weapon pickups
   while their sector is visible and lets the player collect them within 192
   units. Built without --dont-force-G0, so every global is lui-addressed. */
void WeaponUpdate(void)
{
    typedef struct SfWeaponPickupAnim {
        uint8_t opaque00[12];
        uint32_t frame_0c;
        uint8_t opaque10[6];
        uint8_t pickup_16;
    } SfWeaponPickupAnim;
    typedef struct SfWeaponPickupVec {
        int32_t w[4];
    } SfWeaponPickupVec;
    extern uint8_t *gTerrSector;
    extern uint8_t *gObjPlayer;
    extern uint32_t SfWeaponPickupList[];
    extern uint8_t *SfWeaponPickupInfo[];
    extern uint8_t SfWeaponPickupFrames[];
    extern uint8_t gWeaponInfo[];
    extern void sub_8008CC68(int32_t slot, int32_t category, int32_t item, uint32_t amount, int32_t flags);
    extern uint8_t PickupObjectTake(uint8_t manual);
    extern int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);
    int32_t i;

    for (i = 0; i < 30; i++) {
        SfWeaponPickupAnim *anim = (SfWeaponPickupAnim *)SfWeaponPickupInfo[i];
        int32_t sector = (int32_t)SfWeaponPickupList[i];
        if (sector >= 0) {
            if (**(int32_t **)(gTerrSector + sector * 60) != 0) {
                SfWeaponPickupVec pos;
                int32_t dist;
                int16_t category;
                int16_t item;
                uint8_t amount;

                if (anim->frame_0c == 0) {
                    anim->frame_0c = (uint32_t)(uintptr_t)(SfWeaponPickupFrames + i * 36);
                    EGSDisplayAddAnim(*(uint32_t *)gCamera, (uint32_t)(uintptr_t)anim);
                }
                pos = *(SfWeaponPickupVec *)(uintptr_t)*(uint32_t *)(gObjPlayer + 12);
                pos.w[1] = -pos.w[1];
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pos,
                    anim->frame_0c + 20, (uint32_t)(uintptr_t)&dist);
                if (dist < 192) {
                    PickupSetDataIDs(anim->pickup_16, (uint16_t *)&category, (uint16_t *)&item);
                    if (item != 0) {
                        amount = gWeaponInfo[item * 32 + 11];
                    } else {
                        amount = 0;
                    }
                    if (item != 15) {
                        sub_8008CC68(-1, category, item, amount, 0);
                        if (PickupObjectTake(0)) {
                            SfWeaponPickupList[i] = (uint32_t)-1;
                            EGSDisplayDeleteAnim((uint8_t *)(uintptr_t)*(uint32_t *)gCamera, (uint8_t *)anim);
                        }
                    }
                }
            } else if (anim->frame_0c != 0) {
                anim->frame_0c = 0;
                EGSDisplayDeleteAnim((uint8_t *)(uintptr_t)*(uint32_t *)gCamera, (uint8_t *)anim);
            }
        }
    }
}

/* 0x80045C04: WeaponReplace (prototype MAP name). Re-attaches an NPC's weapon
   animation for its current weapon, or releases the pickup slot when the
   weapon has no master animation. The incomplete-struct asm aliases give
   lui-addressed scalar loads that may still be scheduled across stores. */
void WeaponReplace(uint8_t *gobj)
{
    typedef struct SfWeaponReplaceAnim {
        uint8_t opaque00[9];
        uint8_t kind_09;
        uint8_t opaque0a[2];
        uint32_t frame_0c;
        uint32_t master_10;
        uint8_t opaque14[2];
        uint16_t weapon_16;
        uint32_t source_18;
    } SfWeaponReplaceAnim;
#ifdef SF_PS1_MATCHING
    extern struct SfWeaponReplaceObjectsWord sfWeaponReplaceObjects __asm__("gameObjectsInfo");
    extern struct SfWeaponReplaceCameraWord sfWeaponReplaceCamera __asm__("gCamera");
#define SF_WPN_REPL_OBJECTS (*(uint8_t **)&sfWeaponReplaceObjects)
#define SF_WPN_REPL_CAMERA (*(uint32_t **)&sfWeaponReplaceCamera)
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_WPN_REPL_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_WPN_REPL_CAMERA ((uint32_t *)gCamera)
#endif
#define SF_WPN_REPL_RECORD(g) (SF_WPN_REPL_OBJECTS + *(int16_t *)((g) + 2) * 76)
#define SF_WPN_REPL_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    extern uint32_t SfWeaponPickupList[];
    extern uint8_t *SfWeaponPickupInfo[];
    extern uint8_t gWeaponInfo[];
    extern int32_t mCurWeaponAnimIdx;
    extern uint8_t *iWeaponAllocateAnim(uint8_t *gobj, uint8_t *source);
    extern int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation);
    uint8_t *info;
    SfWeaponReplaceAnim *anim;
    int32_t i;

    info = gWeaponInfo + SF_WPN_REPL_INDEX(SF_WPN_REPL_RECORD(gobj)) * 32;
    for (i = 30; i >= 0; i--) {
        if (SfWeaponPickupList[i] == (uint32_t)(uintptr_t)gobj) {
            break;
        }
    }
    if (i >= 0) {
        anim = (SfWeaponReplaceAnim *)SfWeaponPickupInfo[i];
    } else {
        anim = (SfWeaponReplaceAnim *)iWeaponAllocateAnim(gobj, 0);
    }
    if (*(uint32_t *)(info + 4) != 0) {
        uint8_t *frames;
        anim->source_18 = 0;
        anim->kind_09 = 17;
        anim->source_18 = *(uint32_t *)(gobj + 8);
        frames = (uint8_t *)(uintptr_t)*(uint32_t *)((uintptr_t)*(uint32_t *)(gobj + 8) + 24);
        anim->frame_0c = *(uint32_t *)(gobj[34] != 8 ? frames + 32 : frames + 16);
        anim->master_10 = *(uint32_t *)(info + 4);
        anim->weapon_16 = (uint8_t)SF_WPN_REPL_INDEX(SF_WPN_REPL_RECORD(gobj));
        EGSDisplayAddAnim(*SF_WPN_REPL_CAMERA, (uint32_t)(uintptr_t)anim);
    } else {
        uint32_t display;
        anim->frame_0c = 0;
        SfWeaponPickupList[mCurWeaponAnimIdx] = (uint32_t)-1;
        display = *SF_WPN_REPL_CAMERA;
        mCurWeaponAnimIdx--;
        EGSDisplayDeleteAnim((uint8_t *)(uintptr_t)display, (uint8_t *)anim);
    }
#undef SF_WPN_REPL_OBJECTS
#undef SF_WPN_REPL_CAMERA
#undef SF_WPN_REPL_RECORD
#undef SF_WPN_REPL_INDEX
}

/* 0x8005C2AC: NPCNavigateActionPath (prototype MAP name). Stops the NPC's
   forward drive once its facing no longer points toward its current action
   path point. */
void NPCNavigateActionPath(uint8_t *gobj)
{
    typedef struct SfNavigateVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfNavigateVec;
    extern uint8_t *pathInfo;
#ifdef SF_PS1_MATCHING
    extern void sfNavigateNormal(SfNavigateVec *in, SfNavigateVec *out) __asm__("GTEMath_VectorNormal");
#define SF_NAV_NORMAL(v) sfNavigateNormal((v), (v))
#else
#define SF_NAV_NORMAL(v) GTEMath_VectorNormal((uint32_t)(uintptr_t)(v), (uint32_t)(uintptr_t)(v))
#endif
    uint8_t *npc = (uint8_t *)(uintptr_t)*(uint32_t *)(gobj + 28);
    SfNavigateVec target;
    SfNavigateVec pos;
    SfNavigateVec dir;
    SfNavigateVec offset;
#define SF_NAV_FIX_TO_INT(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))

    target.x = *(int16_t *)(pathInfo + npc[73] * 12);
    target.y = *(int16_t *)(pathInfo + npc[73] * 12 + 2);
    target.z = *(int16_t *)(pathInfo + npc[73] * 12 + 4);
    offset.x = SF_NAV_FIX_TO_INT(*(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 80));
    offset.y = SF_NAV_FIX_TO_INT(*(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 84));
    offset.z = SF_NAV_FIX_TO_INT(*(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 88));
    pos.x = *(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 64) + offset.x;
    pos.y = *(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 68) + offset.y;
    pos.z = *(int32_t *)((uintptr_t)*(uint32_t *)(gobj + 12) + 72) + offset.z;
    dir.x = target.x - pos.x;
    dir.y = 0;
    dir.z = target.z - pos.z;
    SF_NAV_NORMAL(&dir);
    if (*(int32_t *)npc * dir.x + *(int32_t *)(npc + 8) * dir.z <= 0) {
        *(int16_t *)(npc + 48) = 0;
    }
#undef SF_NAV_FIX_TO_INT
#undef SF_NAV_NORMAL
}

/* 0x8007E848: AnimateGobjRequestAim (prototype MAP name). Fills the object's
   aim request with an explicit point, the target's LOS test point, or a point
   1600 units along its own facing. */
void AnimateGobjRequestAim(uint8_t *gobj, void *point, uint8_t mode, uint8_t heavy)
{
    typedef struct SfAnimateAimVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfAnimateAimVec;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfAnimateAimObjects[] __asm__("gameObjectsInfo");
#define SF_AIM_OBJECTS sfAnimateAimObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_AIM_OBJECTS ((uint8_t *)gameObjectsInfo)
#endif
    typedef struct SfAnimateAimRequest {
        int32_t active_00;
        uint8_t mode_04;
        uint8_t opaque05[3];
        int32_t state_08;
        SfAnimateAimVec aim_0c;
        uint8_t opaque1c[68];
    } SfAnimateAimRequest;
    extern SfAnimateAimRequest SfAnimateAimRequests[];
    extern int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *heavy);
    extern void LOSGetGobjLOSTestPoint(void *gobj, void *point);
    SfAnimateAimVec aim;
    SfAnimateAimVec pos;
    SfAnimateAimVec offset;
    int32_t slot = SfAnimateGobjRecoilSlot(gobj, &heavy);

    if (slot >= 0) {
        SfAnimateAimRequests[slot].active_00 = 1;
        SfAnimateAimRequests[slot].mode_04 = mode;
        SfAnimateAimRequests[slot].state_08 = 2;
        if (point != 0) {
            aim = *(SfAnimateAimVec *)point;
        } else {
            uint8_t *target = (uint8_t *)(uintptr_t)*(uint32_t *)(gobj + 20);
            if (target != 0 && *(int16_t *)target >= 0) {
                LOSGetGobjLOSTestPoint((void *)(uintptr_t)*(uint32_t *)(SF_AIM_OBJECTS
                    + *(int16_t *)target * 76 + 52), &aim);
            } else {
#define SF_AIM_MOVE ((uint8_t *)(uintptr_t)*(uint32_t *)((uintptr_t)*(uint32_t *)(gobj + 8) + 12))
                pos.x = *(int32_t *)(SF_AIM_MOVE + 20);
                pos.y = *(int32_t *)(SF_AIM_MOVE + 24);
                pos.z = *(int32_t *)(SF_AIM_MOVE + 28);
                pos.y = -pos.y;
                offset.x = *(int16_t *)(SF_AIM_MOVE + 4);
                offset.y = *(int16_t *)(SF_AIM_MOVE + 10);
                offset.z = *(int16_t *)(SF_AIM_MOVE + 16);
                offset.y = -offset.y;
#undef SF_AIM_MOVE
                offset.x = EGSMathFIXMul(offset.x, 1600);
                offset.y = EGSMathFIXMul(offset.y, 1600);
                offset.z = EGSMathFIXMul(offset.z, 1600);
                aim.x = pos.x + offset.x;
                aim.y = pos.y + offset.y;
                aim.z = pos.z + offset.z;
            }
        }
        SfAnimateAimRequests[slot].aim_0c = aim;
    }
#undef SF_AIM_OBJECTS
}

/* 0x8002BA08: ObjectSetLightState (prototype MAP name). Toggles a light object's
   lit flag and animation state, then switches (or, for animated light types,
   kills) its light in the player's sector and each linked sector. Built
   without --dont-force-G0. */
void ObjectSetLightState(uint8_t *gobj, int32_t on)
{
#ifdef SF_PS1_MATCHING
    extern struct SfObjectLightObjectsWord sfObjectLightObjects __asm__("gameObjectsInfo");
#define SF_OBJ_LIGHT_OBJECTS (*(uint8_t **)&sfObjectLightObjects)
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define SF_OBJ_LIGHT_OBJECTS ((uint8_t *)gameObjectsInfo)
#endif
#define SF_OBJ_LIGHT_SECTOR(s) ((s) < gTerrSectorCount && (s) >= 0 ? gTerrSector + (s) * 60 : 0)
    extern int16_t gGabeSector;
    extern uint8_t *gLevData;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern void EGSDisplaySectorLight(uint32_t sector, int32_t light, uint8_t on);
    extern void EGSDisplayKillAnimatedLight(uint32_t sector, int32_t light);
    int32_t ref;
    uint8_t *links;
    uint8_t *p;
    uint8_t *ts;
    uint8_t *model;
    int32_t i;
    int32_t s;
    int16_t type;
    int16_t id;

    ref = *(int32_t *)(SF_OBJ_LIGHT_OBJECTS + *(int16_t *)(gobj + 2) * 76 + 48);
    links = gLevData + (gGabeSector * 15 + 144);
    if (on && (gobj[0] & 2)) {
        return;
    }
    if (!on && !(gobj[0] & 2)) {
        return;
    }
    if (on) {
        gobj[0] |= 2;
        *(uint32_t *)(*(uint8_t **)(gobj + 8) + 24) = 0;
        (*(uint8_t **)(gobj + 8))[9] = 23;
        if ((*(uint8_t **)(gobj + 8))[10] & 8) {
            EGSAnimHideDetailDef(*(SfAnimDetail **)(gobj + 8));
        }
    } else {
        gobj[0] &= ~2;
        (*(uint8_t **)(gobj + 8))[9] = 64;
        if ((*(uint8_t **)(gobj + 8))[10] & 8) {
            EGSAnimShowDetailDef(*(SfAnimDetail **)(gobj + 8));
        }
    }
    for (i = -1, p = links - 1;; p++, i++) {
        if (i == -1) {
            s = gGabeSector;
            ts = SF_OBJ_LIGHT_SECTOR(s);
        } else {
            s = *p;
            ts = SF_OBJ_LIGHT_SECTOR(s);
        }
        if (ts == 0) {
            break;
        }
        model = *(uint8_t **)ts;
        if (EGSDisplayFindSectorWithLight((SfLightAnim *)model, ref) == 0) {
            id = *(int16_t *)(gobj + 2);
            if (id != 666) {
                type = *(uint16_t *)((uint8_t *)gameObjectsModelInfo
                    + *(int32_t *)(SF_OBJ_LIGHT_OBJECTS + id * 76) * 20);
            } else {
                type = 666;
            }
            if (type != 20 && type != 40 && type != 109 && type != 52) {
                EGSDisplaySectorLight(*(uint32_t *)(*(uint8_t **)(model + 16) + 32), ref, on);
            } else {
                EGSDisplayKillAnimatedLight(*(uint32_t *)(*(uint8_t **)(model + 16) + 32), ref);
            }
        }
    }
#undef SF_OBJ_LIGHT_OBJECTS
#undef SF_OBJ_LIGHT_SECTOR
}

/* 0x8003ACA0: _LOSPoint2PointCollide (prototype MAP name). Builds a line-of-sight
   context for the segment between two points, runs the LOS sweep
   (sub_80076C58) and copies the requested hit results back. Built without
   --dont-force-G0. */
uint8_t _LOSPoint2PointCollide(uint8_t *req)
{
    typedef struct SfLosP2PVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosP2PVec;
    typedef struct SfLosP2PHit {
        uint32_t obj;
        uint8_t kind;
        uint8_t b05;
        uint8_t b06;
        uint8_t b07;
        uint8_t b08;
        uint8_t pad09[3];
        uint32_t w0c;
        uint32_t w10;
    } SfLosP2PHit;
    typedef struct SfLosP2PRequest {
        SfLosP2PVec *from;
        SfLosP2PVec *to;
        uint32_t from_obj;
        uint32_t to_obj;
        uint8_t opaque10[12];
        uint8_t *no_hit;
        SfLosP2PVec *hit_pos;
        SfLosP2PVec *hit_normal;
        SfLosP2PHit *hit_info;
    } SfLosP2PRequest;
    typedef struct SfLosP2PContext {
        int16_t sector;
        uint8_t pad02[2];
        uint32_t w04;
        uint8_t want_none;
        uint8_t opaque09[151];
        uint32_t ignore;
        uint32_t target;
        uint8_t first;
        uint8_t pad_a9[3];
        SfLosP2PVec from;
        SfLosP2PVec delta;
        SfLosP2PVec mid;
        int32_t radius;
        int32_t length;
        int32_t half_length;
        int32_t nearest;
        uint8_t hit;
        uint8_t pad_ed[3];
        SfLosP2PVec hit_pos;
        SfLosP2PVec hit_normal;
        SfLosP2PHit hit_info;
    } SfLosP2PContext;
#define SF_LOS_P2P_HALF(v) ((v) >= 0 ? (v) >> 1 : -(-(v) >> 1))
    extern int16_t gGabeSector;
    extern void sub_80076C58(SfLosP2PContext *ctx, int32_t mode, int32_t flags);
    SfLosP2PRequest *r = (SfLosP2PRequest *)req;
    SfLosP2PVec from;
    SfLosP2PVec delta;
    SfLosP2PVec half;
    SfLosP2PVec mid;
    SfLosP2PContext ctx;
    int32_t length;
    int32_t half_length;

    from = *r->from;
    delta.x = r->to->x - r->from->x;
    delta.y = r->to->y - r->from->y;
    delta.z = r->to->z - r->from->z;
    EGSMath_VectorModulus(&delta, &length);
    half_length = SF_LOS_P2P_HALF(length);
    half.x = SF_LOS_P2P_HALF(delta.x);
    half.y = SF_LOS_P2P_HALF(delta.y);
    half.z = SF_LOS_P2P_HALF(delta.z);
    mid.x = from.x + half.x;
    mid.y = from.y + half.y;
    mid.z = from.z + half.z;
    ctx.w04 = 0;
    ctx.sector = gGabeSector;
    ctx.want_none = r->hit_pos == 0 && r->hit_normal == 0 && r->hit_info == 0;
    ctx.from = from;
    ctx.delta = delta;
    ctx.mid = mid;
    ctx.ignore = r->from_obj;
    ctx.target = r->to_obj;
    ctx.radius = half_length + 0xF00;
    ctx.length = length;
    ctx.half_length = half_length;
    ctx.first = 1;
    ctx.nearest = 0x7FFFFFFF;
    ctx.hit = 0;
    ctx.hit_pos = *r->to;
    if (r->to_obj != 0) {
        ctx.hit_info.obj = r->to_obj;
        ctx.hit_info.kind = 2;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    } else {
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    }
    sub_80076C58(&ctx, 1, 0);
    if (r->no_hit != 0) {
        *r->no_hit = ctx.hit != 1;
    }
    if (r->hit_pos != 0) {
        *r->hit_pos = ctx.hit_pos;
    }
    if (r->hit_normal != 0 && ctx.hit == 1) {
        *r->hit_normal = ctx.hit_normal;
    }
    if (r->hit_info != 0) {
        *r->hit_info = ctx.hit_info;
    }
    return 0;
#undef SF_LOS_P2P_HALF
}

/* 0x80022D10: PathHandleEx (prototype MAP name). Advances an object along its
   level path (one-way or ping-pong between first and last points), sets the
   pending move toward the current point and optionally faces along it. */
int32_t PathHandleEx(uint8_t *gobj, int32_t unused, int32_t orient, uint8_t ping_pong,
                     int16_t first, int16_t last, uint8_t *reached_end)
{
    typedef struct SfPathHandleMove {
        uint8_t opaque000[356];
        int32_t point_164;
        int32_t stall_168;
        int32_t reverse_16c;
        uint8_t opaque170[16];
        int32_t speed_180;
        int32_t step_184[3];
    } SfPathHandleMove;
    extern const char SfPathSourceFile[12];
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void GameSysRequestMove(uint32_t gobj);
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, void *direction, int32_t roll);
#ifdef SF_PROTOTYPE_19981111
    extern int32_t PathSetPositionToPoint(void *actor, uint32_t point);
#endif
    int32_t cur[4];
    int32_t target[4];
    int32_t dir[4];
    int32_t speed;
    uint8_t *path = 0;
    SfAddress frame = 0;
    int32_t dist;
    SfPathHandleMove *move = *(SfPathHandleMove **)(gobj + 12);
    const SfAnim *anim;
    int32_t lo;
    int32_t hi;

    (void)unused;
    if (move == 0) {
        sf_ui_assert(1, 0, SfPathSourceFile, 467);
    }
    if ((uint8_t)LevelGetPathInfo(*(int16_t *)(gobj + 2), &speed, (int32_t *)&path) != 1) {
        sf_ui_assert(1, 0, SfPathSourceFile, 471);
    }
    anim = *(const SfAnim **)(gobj + 8);
    speed = move->speed_180;
    if (EGSAnimGetFrame(anim, &frame) != 0) {
        return 0;
    }
    if (EGSFrameGetPosition((const SfFrame *)(uintptr_t)frame, 0, (SfVector3 *)cur) != 0) {
        return 0;
    }
    target[0] = *(int16_t *)(*(uint8_t **)(path + 4) + move->point_164 * 8 + 0);
    target[1] = *(int16_t *)(*(uint8_t **)(path + 4) + move->point_164 * 8 + 2);
    target[2] = *(int16_t *)(*(uint8_t **)(path + 4) + move->point_164 * 8 + 4);
    EGSGeometryINT_GetDistancePointToPoint(cur, target, &dist);
    lo = first != -1 ? first : 0;
    *reached_end = 0;
    if (last == -1) {
        hi = *(int32_t *)path - 1;
    } else {
        hi = last;
    }
    if (dist <= speed) {
        if (ping_pong) {
            if (move->reverse_16c == 0) {
                if (++move->point_164 > hi) {
                    *reached_end = 1;
                    move->point_164 = hi;
                    move->reverse_16c = 1;
                }
            } else {
                if (--move->point_164 < lo) {
                    *reached_end = 1;
                    move->point_164 = lo;
                    move->reverse_16c = 0;
                }
            }
        } else {
            if (move->reverse_16c == 0) {
                if (++move->point_164 > hi) {
                    *reached_end = 1;
                    move->point_164 = lo;
                    PathSetPositionToPoint(gobj, lo);
                }
            } else {
                if (--move->point_164 < lo) {
                    *reached_end = 1;
                    move->point_164 = hi;
                    PathSetPositionToPoint(gobj, hi);
                }
            }
            if (EGSFrameGetPosition((const SfFrame *)(uintptr_t)frame, 0, (SfVector3 *)cur) != 0) {
                return 0;
            }
        }
        EGSGeometryINT_GetDistancePointToPoint(cur, target, &dist);
        move->stall_168 = 0;
    } else {
        move->stall_168++;
    }
    if (*reached_end) {
        move->step_184[0] = target[0] - cur[0];
        move->step_184[1] = target[1] - cur[1];
        move->step_184[2] = target[2] - cur[2];
    } else {
        dir[0] = target[0] - cur[0];
        dir[1] = target[1] - cur[1];
        dir[2] = target[2] - cur[2];
        GTEMath_VectorNormal((uint32_t)(uintptr_t)dir, (uint32_t)(uintptr_t)dir);
        move->step_184[0] = EGSMathFIXMul(dir[0], speed >= dist ? dist : speed);
        move->step_184[1] = EGSMathFIXMul(dir[1], speed >= dist ? dist : speed);
        move->step_184[2] = EGSMathFIXMul(dir[2], speed >= dist ? dist : speed);
    }
    if (move->step_184[0] != 0 || move->step_184[1] != 0 || move->step_184[2] != 0) {
        if (orient == 2) {
            EGSFrameSetOrientation(*(void **)(*(uint8_t **)(gobj + 8) + 12), 0, move->step_184, 0);
        }
        GameSysRequestMove((uint32_t)(uintptr_t)gobj);
    }
    return 1;
}

/* 0x80070F74: CollisionGobjBasicUpdate_NonHuman (prototype MAP name). Floor
   collision for non-human objects: pushes the pending move back above the
   floor height, flags ground contact, applies bounce and friction to the
   acceleration, then runs the position/velocity/movement updates. The zero
   quad is the 16-byte constant at 0x800122B4. */
void CollisionGobjBasicUpdate_NonHuman(uint8_t *gobj)
{
    typedef struct SfCollisionBasicQuad {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfCollisionBasicQuad;
    typedef struct SfCollisionBasicMove {
        SfCollisionBasicQuad pos_000;
        uint8_t opaque010[64];
        int32_t delta_050[3];
        int32_t pad_05c;
        SfCollisionBasicQuad vel_060;
        SfCollisionBasicQuad acc_070;
        uint8_t opaque080[137];
        uint8_t mode_109;
        uint8_t pad_10a[2];
        SfCollisionBasicQuad lowest_10c;
        uint8_t opaque11c[16];
        int32_t floor_12c;
        int32_t bounce_130;
        int32_t friction_134;
        uint8_t opaque138[92];
        uint32_t flags_194;
    } SfCollisionBasicMove;
#define SF_COLL_BASIC_MOVE ((SfCollisionBasicMove *)*(uint8_t **)(gobj + 12))
#define SF_COLL_BASIC_FIX(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
    extern const SfCollisionBasicQuad SfCollisionZeroQuad;
    extern int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second);
    extern int32_t MovementGobjUpdateVelocity(const void *gobj, uint32_t first, uint32_t second);
    extern void sub_8006FC48(uint8_t *gobj);
    SfCollisionBasicQuad push;
    SfCollisionBasicQuad base;
    SfCollisionBasicQuad v;
    SfCollisionBasicQuad vel;
    SfCollisionBasicQuad acc;
    int32_t bounce;
    int32_t friction;
    SfCollisionBasicMove *move = SF_COLL_BASIC_MOVE;

    (void)&bounce;
    push = SfCollisionZeroQuad;
    SF_COLL_BASIC_MOVE->flags_194 &= ~4;
    SF_COLL_BASIC_MOVE->flags_194 &= ~0x100000;
    if (move->mode_109 == 3) {
        base = move->lowest_10c;
    } else {
        base = move->pos_000;
    }
    push.y = move->floor_12c - base.y - SF_COLL_BASIC_FIX(move->delta_050[1]);
    if ((push.y < 0 ? -push.y : push.y) <= 0x7FFFE) {
        push.y <<= 12;
        if (push.y >= -0x4CC0 && move->delta_050[1] <= 0x54C0) {
            v.x = SF_COLL_BASIC_MOVE->vel_060.x + SF_COLL_BASIC_MOVE->acc_070.x;
            v.y = SF_COLL_BASIC_MOVE->vel_060.y + SF_COLL_BASIC_MOVE->acc_070.y;
            v.z = SF_COLL_BASIC_MOVE->vel_060.z + SF_COLL_BASIC_MOVE->acc_070.z;
            if (v.y <= 0x54C0) {
                SF_COLL_BASIC_MOVE->flags_194 |= 4;
                SF_COLL_BASIC_MOVE->flags_194 |= 0x100000;
            }
            move->delta_050[0] += push.x;
            move->delta_050[1] += push.y;
            move->delta_050[2] += push.z;
            if (SF_COLL_BASIC_MOVE->flags_194 & 4) {
                v = SfCollisionZeroQuad;
                vel = move->vel_060;
                acc = move->acc_070;
                vel.x += acc.x;
                vel.y += acc.y;
                vel.z += acc.z;
                bounce = move->bounce_130;
                friction = move->friction_134;
                v.y = 0;
                if (vel.y < 0) {
                    v.y = -vel.y;
                }
                if (bounce != 0 && vel.y < 0) {
                    bounce = EGSMathFIXMul(vel.y, -bounce);
                    v.y += bounce;
                }
                if (friction != 0 && vel.y < 0) {
                    vel.y = 0;
                    acc.x = EGSMathFIXMul(vel.x, -friction);
                    acc.y = EGSMathFIXMul(vel.y, -friction);
                    acc.z = EGSMathFIXMul(vel.z, -friction);
                    v.x += acc.x;
                    v.y += acc.y;
                    v.z += acc.z;
                }
                move->acc_070.x += v.x;
                move->acc_070.y += v.y;
                move->acc_070.z += v.z;
            }
        }
    }
    MovementGobjUpdatePosition(gobj, 1, 0);
    MovementGobjUpdateVelocity(gobj, 1, 0);
    MovementGobjUpdateMovement((int32_t)(uintptr_t)gobj, 1, 0);
    sub_8006FC48(gobj);
#undef SF_COLL_BASIC_MOVE
#undef SF_COLL_BASIC_FIX
}

/* 0x800E2E98: EGSGeometry_GetIntersectRaySegment2UnrotBox (prototype MAP name).
   Intersects a ray segment (origin + direction) with an axis-aligned box,
   returning the entry point and face normal of the first face hit. Built with
   --expand-div (zero/overflow divide traps). */
int32_t EGSGeometry_GetIntersectRaySegment2UnrotBox(void *ray_view, int32_t *box_view, int32_t margin, uint8_t *hit, void *point_view, void *normal_view)
{
    typedef struct SfRayBoxVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfRayBoxVec;
    typedef struct SfRayBoxPair { SfRayBoxVec a; SfRayBoxVec b; } SfRayBoxPair;
    SfRayBoxPair *ray_in = (SfRayBoxPair *)ray_view;
    SfRayBoxPair *box_in = (SfRayBoxPair *)box_view;
    SfRayBoxVec *out_point = (SfRayBoxVec *)point_view;
    SfRayBoxVec *out_normal = (SfRayBoxVec *)normal_view;
    SfRayBoxPair ray;
    SfRayBoxPair box;
    SfRayBoxVec tip;
    SfRayBoxVec ends[2];
    SfRayBoxPair bounds;
    SfRayBoxVec at;
    uint8_t side;
    int32_t inner;
    int32_t num;
    int32_t den;

    ray = *ray_in;
    box = *box_in;
    tip.x = ray.a.x + ray.b.x;
    tip.y = ray.a.y + ray.b.y;
    tip.z = ray.a.z + ray.b.z;
    out_point->x = out_point->y = out_point->z = 0;
    ends[0] = ray.a;
    ends[1] = tip;
    EGSGeometry_GetBoundingBox(ends, (void *)2, (int32_t *)&bounds);
    inner = abs(margin);
    EGSGeometry_IsIntersectUnrotBox2UnrotBox((int32_t *)&bounds, (int32_t *)box_in, margin, hit);
    if (*hit == 0)
        return 0;
    *hit = 0;
    if (box_in->a.x + inner < ray.a.x && ray.a.x < box_in->b.x - inner
        && box_in->a.y + inner < ray.a.y && ray.a.y < box_in->b.y - inner
        && box_in->a.z + inner < ray.a.z && ray.a.z < box_in->b.z - inner)
        return 0;

    if (ray.b.x > 0 && box.a.x + margin >= ray.a.x && tip.x >= box.a.x - margin) {
        at.x = box.a.x;
        out_normal->x = -0x1000;
        out_normal->y = 0;
        out_normal->z = 0;
        side = 1;
    } else if (ray.b.x < 0 && ray.a.x >= box.b.x - margin && box.b.x + margin >= tip.x) {
        at.x = box.b.x;
        out_normal->x = 0x1000;
        out_normal->y = 0;
        out_normal->z = 0;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.x - ray.a.x;
        den = ray.b.x;
        at.y = ray.a.y + ray.b.y * num / den;
        at.z = ray.a.z + ray.b.z * num / den;
        if (at.y >= box.a.y - margin && box.b.y + margin >= at.y
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z)
            goto hit_found;
    }

    if (ray.b.y > 0 && box.a.y + margin >= ray.a.y && tip.y >= box.a.y - margin) {
        at.y = box.a.y;
        out_normal->x = 0;
        out_normal->y = -0x1000;
        out_normal->z = 0;
        side = 1;
    } else if (ray.b.y < 0 && ray.a.y >= box.b.y - margin && box.b.y + margin >= tip.y) {
        at.y = box.b.y;
        out_normal->x = 0;
        out_normal->y = 0x1000;
        out_normal->z = 0;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.y - ray.a.y;
        den = ray.b.y;
        at.x = ray.a.x + ray.b.x * num / den;
        at.z = ray.a.z + ray.b.z * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z)
            goto hit_found;
    }

    if (ray.b.z > 0 && box.a.z + margin >= ray.a.z && tip.z >= box.a.z - margin) {
        at.z = box.a.z;
        out_normal->x = 0;
        out_normal->y = 0;
        out_normal->z = -0x1000;
        side = 1;
    } else if (ray.b.z < 0 && ray.a.z >= box.b.z - margin && box.b.z + margin >= tip.z) {
        at.z = box.b.z;
        out_normal->x = 0;
        out_normal->y = 0;
        out_normal->z = 0x1000;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.z - ray.a.z;
        den = ray.b.z;
        at.x = ray.a.x + ray.b.x * num / den;
        at.y = ray.a.y + ray.b.y * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.y >= box.a.y - margin && box.b.y + margin >= at.y)
            goto hit_found;
    }
    return 0;

hit_found:
    *hit = 1;
    *out_point = at;
    return 0;
}

/* 0x800E35F4: EGSGeometry_IsIntersectLineSegment2UnrotBox (prototype MAP name).
   Tests whether a line segment touches an axis-aligned box (with an absolute
   margin), checking both endpoints and then each pair of box faces. Built with
   --expand-div. */
int32_t EGSGeometry_IsIntersectLineSegment2UnrotBox(void *segment_view, int32_t *box_view, int32_t margin, uint8_t *hit)
{
    typedef struct SfLineBoxVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfLineBoxVec;
    typedef struct SfLineBoxPair { SfLineBoxVec a; SfLineBoxVec b; } SfLineBoxPair;
    SfLineBoxPair seg;
    SfLineBoxPair box;
    SfLineBoxVec tip;
    SfLineBoxVec ends[2];
    SfLineBoxPair bounds;
    SfLineBoxVec at;
    uint8_t side;
    int32_t num;
    int32_t den;

    seg = *(SfLineBoxPair *)segment_view;
    box = *(SfLineBoxPair *)box_view;
    margin = abs(margin);
    tip.x = seg.a.x + seg.b.x;
    tip.y = seg.a.y + seg.b.y;
    tip.z = seg.a.z + seg.b.z;
    ends[0] = seg.a;
    ends[1] = tip;
    EGSGeometry_GetBoundingBox(ends, (void *)2, (int32_t *)&bounds);
    EGSGeometry_IsIntersectUnrotBox2UnrotBox((int32_t *)&bounds, box_view, margin, hit);
    if (*hit == 0)
        return 0;
    *hit = 0;
    EGSGeometry_IsIntersectPoint2UnrotBox(&seg.a, box_view, (void *)(uintptr_t)margin, hit);
    if (*hit == 1)
        return 0;
    EGSGeometry_IsIntersectPoint2UnrotBox(&tip, box_view, (void *)(uintptr_t)margin, hit);
    if (*hit == 1)
        return 0;

    if (seg.b.x > 0
        && ((box.a.x + margin >= seg.a.x && tip.x >= box.a.x - margin)
            || (box.a.x + margin >= tip.x && seg.a.x >= box.a.x - margin))) {
        at.x = box.a.x;
        side = 1;
    } else if (seg.b.x < 0
        && ((seg.a.x >= box.b.x - margin && box.b.x + margin >= tip.x)
            || (tip.x >= box.b.x - margin && box.b.x + margin >= seg.a.x))) {
        at.x = box.b.x;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.x - seg.a.x;
        den = seg.b.x;
        at.y = seg.a.y + seg.b.y * num / den;
        at.z = seg.a.z + seg.b.z * num / den;
        if (at.y >= box.a.y - margin && box.b.y + margin >= at.y
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z) {
            *hit = 1;
            return 0;
        }
    }

    if (seg.b.y > 0
        && ((box.a.y + margin >= seg.a.y && tip.y >= box.a.y - margin)
            || (box.a.y + margin >= tip.y && seg.a.y >= box.a.y - margin))) {
        at.y = box.a.y;
        side = 1;
    } else if (seg.b.y < 0
        && ((seg.a.y >= box.b.y - margin && box.b.y + margin >= tip.y)
            || (tip.y >= box.b.y - margin && box.b.y + margin >= seg.a.y))) {
        at.y = box.b.y;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.y - seg.a.y;
        den = seg.b.y;
        at.x = seg.a.x + seg.b.x * num / den;
        at.z = seg.a.z + seg.b.z * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.z >= box.a.z - margin && box.b.z + margin >= at.z) {
            *hit = 1;
            return 0;
        }
    }

    if (seg.b.z > 0
        && ((box.a.z + margin >= seg.a.z && tip.z >= box.a.z - margin)
            || (box.a.z + margin >= tip.z && seg.a.z >= box.a.z - margin))) {
        at.z = box.a.z;
        side = 1;
    } else if (seg.b.z < 0
        && ((seg.a.z >= box.b.z - margin && box.b.z + margin >= tip.z)
            || (tip.z >= box.b.z - margin && box.b.z + margin >= seg.a.z))) {
        at.z = box.b.z;
        side = 1;
    } else {
        side = 0;
    }
    if (side == 1) {
        num = at.z - seg.a.z;
        den = seg.b.z;
        at.x = seg.a.x + seg.b.x * num / den;
        at.y = seg.a.y + seg.b.y * num / den;
        if (at.x >= box.a.x - margin && box.b.x + margin >= at.x
            && at.y >= box.a.y - margin && box.b.y + margin >= at.y) {
            *hit = 1;
            return 0;
        }
    }
    return 0;
}

/* 0x80073FC8: CobjHandleHotBoxLosXZ (prototype MAP name). Hot-box line of sight
   test in the XZ plane: rejects boxes outside the query radius/reach, moves the
   query segment into the box frame (inverse matrix for rotated boxes, origin
   offset for axis-aligned model bounds), then flags the query as blocked when
   the segment start lies inside the box or the ray crosses it. Node types:
   1 = rotated box, 2 = animated object, 3 = static model bounds. */
int32_t CobjHandleHotBoxLosXZ(void *node_view, void *query_view, uint8_t *hit)
{
    typedef struct SfHbVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfHbVec;
    typedef struct SfHbMtx {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfHbMtx;
    typedef struct SfHbBox {
        SfHbVec lo;
        SfHbVec hi;
    } SfHbBox;
    typedef struct SfHbSeg {
        SfHbVec a;
        SfHbVec b;
    } SfHbSeg;
    typedef struct SfHbRot {
        uint8_t pad00[4];
        SfHbVec center;
        SfHbMtx frame;
        SfHbVec size;
    } SfHbRot;
    typedef struct SfHbModel {
        uint8_t pad00[12];
        SfHbMtx *frame;
        SfHbBox *bounds;
    } SfHbModel;
    typedef struct SfHbGobj {
        uint8_t pad00[8];
        SfHbModel *model;
    } SfHbGobj;
    typedef struct SfHbNode {
        void *obj;
        uint8_t type;
    } SfHbNode;
    typedef struct SfHbQuery {
        int32_t unk00;
        void *last;
        void *self;
        void *ignore;
        int32_t unk10;
        SfHbSeg seg;
        SfHbVec point;
        int32_t radius;
        int32_t unk48;
        int32_t margin;
        int32_t unk50;
        uint8_t blocked;
    } SfHbQuery;
    extern int32_t EGSGeometry_GetIntersectRaySegment2UnrotBox(void *ray_view, int32_t *box_view, int32_t margin, uint8_t *hit, void *point_view, void *normal_view);
#define node ((SfHbNode *)node_view)
#define q ((SfHbQuery *)query_view)
    SfHbVec point;
    SfHbVec center;
    SfHbVec d;
    SfHbVec half;
    SfHbVec v;
    int32_t radius;
    int32_t adx;
    int32_t adz;
    int32_t reach;
    int32_t span;
    int32_t margin;
    uint8_t type;

    q->last = q->self;
    *hit = 0;
    type = node->type;
    radius = q->radius;
    point = q->point;
    switch (type) {
    case 1:
        center = ((SfHbRot *)node->obj)->center;
        break;
    case 2:
        center.x = ((SfHbGobj *)node->obj)->model->frame->t[0];
        center.y = ((SfHbGobj *)node->obj)->model->frame->t[1];
        center.z = ((SfHbGobj *)node->obj)->model->frame->t[2];
        center.y = -center.y;
        break;
    case 3: {
        SfHbBox *b = ((SfHbModel *)node->obj)->bounds;

        center.x = b->hi.x + b->lo.x;
        center.y = b->hi.y + b->lo.y;
        center.z = b->hi.z + b->lo.z;
        center.x = center.x >= 0 ? center.x >> 1 : -(-center.x >> 1);
        center.y = center.y >= 0 ? center.y >> 1 : -(-center.y >> 1);
        center.z = center.z >= 0 ? center.z >> 1 : -(-center.z >> 1);
        break;
    }
    }
    d.x = center.x - point.x;
    adx = abs(d.x);
    if (radius < adx) {
        return 1;
    }
    d.z = center.z - point.z;
    adz = abs(d.z);
    if (radius < adz) {
        return 1;
    }
    margin = q->margin;
    switch (type) {
    case 1:
        v = ((SfHbRot *)node->obj)->size;
        half.x = v.x >> 1;
        half.y = v.y >> 1;
        half.z = v.z >> 1;
        break;
    case 2: {
        SfHbBox *b = ((SfHbGobj *)node->obj)->model->bounds;

        half.x = b->hi.x - b->lo.x;
        half.y = b->hi.y - b->lo.y;
        half.z = b->hi.z - b->lo.z;
        break;
    }
    case 3: {
        SfHbBox *b = ((SfHbModel *)node->obj)->bounds;

        half.x = b->hi.x - b->lo.x;
        half.y = b->hi.y - b->lo.y;
        half.z = b->hi.z - b->lo.z;
        half.x >>= 1;
        half.y >>= 1;
        half.z >>= 1;
        break;
    }
    }
    reach = half.x + half.z + margin;
    if (reach < adx || reach < adz) {
        return 1;
    }
    span = adz;
    if (span < adx) {
        span = adx;
    }
    if (reach < span) {
        return 1;
    }
    if (type == 2 && node->obj == q->self) {
        return 1;
    }
    {
        SfHbSeg seg;
        SfHbMtx inv;
        SfHbBox box;
        SfHbVec at;
        SfHbVec normal;
        uint8_t aligned;
        SfHbMtx *m;

        (void)&aligned;
        (void)&m;
        seg = q->seg;
        switch (type) {
        case 1:
            aligned = 0;
            break;
        case 2:
            aligned = 0;
            break;
        case 3:
            aligned = 1;
            break;
        }
        if (!aligned) {
            switch (type) {
            case 1:
                m = &((SfHbRot *)node->obj)->frame;
                break;
            case 2:
                inv.m[0][0] = ((SfHbGobj *)node->obj)->model->frame->m[0][0];
                inv.m[0][1] = -((SfHbGobj *)node->obj)->model->frame->m[0][1];
                inv.m[0][2] = ((SfHbGobj *)node->obj)->model->frame->m[0][2];
                inv.m[1][0] = -((SfHbGobj *)node->obj)->model->frame->m[1][0];
                inv.m[1][1] = ((SfHbGobj *)node->obj)->model->frame->m[1][1];
                inv.m[1][2] = -((SfHbGobj *)node->obj)->model->frame->m[1][2];
                inv.m[2][0] = ((SfHbGobj *)node->obj)->model->frame->m[2][0];
                inv.m[2][1] = -((SfHbGobj *)node->obj)->model->frame->m[2][1];
                inv.m[2][2] = ((SfHbGobj *)node->obj)->model->frame->m[2][2];
                inv.t[0] = ((SfHbGobj *)node->obj)->model->frame->t[0];
                inv.t[1] = -((SfHbGobj *)node->obj)->model->frame->t[1];
                inv.t[2] = ((SfHbGobj *)node->obj)->model->frame->t[2];
                EGSMath_MatrixInvert((const SfFrame *)&inv, (SfMatrix32 *)&inv);
                m = &inv;
                break;
            case 3:
                inv.m[0][0] = ((SfHbModel *)node->obj)->frame->m[0][0];
                inv.m[0][1] = -((SfHbModel *)node->obj)->frame->m[0][1];
                inv.m[0][2] = ((SfHbModel *)node->obj)->frame->m[0][2];
                inv.m[1][0] = -((SfHbModel *)node->obj)->frame->m[1][0];
                inv.m[1][1] = ((SfHbModel *)node->obj)->frame->m[1][1];
                inv.m[1][2] = -((SfHbModel *)node->obj)->frame->m[1][2];
                inv.m[2][0] = ((SfHbModel *)node->obj)->frame->m[2][0];
                inv.m[2][1] = -((SfHbModel *)node->obj)->frame->m[2][1];
                inv.m[2][2] = ((SfHbModel *)node->obj)->frame->m[2][2];
                inv.t[0] = ((SfHbModel *)node->obj)->frame->t[0];
                inv.t[1] = -((SfHbModel *)node->obj)->frame->t[1];
                inv.t[2] = ((SfHbModel *)node->obj)->frame->t[2];
                EGSMath_MatrixInvert((const SfFrame *)&inv, (SfMatrix32 *)&inv);
                m = &inv;
                break;
            }
            EGSGeometry_TransformRay((const uint8_t *)&seg, (SfMatrix32 *)m, (uint8_t *)&seg);
        } else {
            switch (type) {
            case 1:
                v.x = -((SfHbRot *)node->obj)->frame.t[0];
                v.y = -((SfHbRot *)node->obj)->frame.t[1];
                v.z = -((SfHbRot *)node->obj)->frame.t[2];
                break;
            case 2:
                v.x = ((SfHbGobj *)node->obj)->model->frame->t[0];
                v.y = ((SfHbGobj *)node->obj)->model->frame->t[1];
                v.z = ((SfHbGobj *)node->obj)->model->frame->t[2];
                v.y = -v.y;
                break;
            case 3: {
                SfHbBox *b = ((SfHbModel *)node->obj)->bounds;

                v.x = b->hi.x + b->lo.x;
                v.y = b->hi.y + b->lo.y;
                v.z = b->hi.z + b->lo.z;
                v.x = v.x >= 0 ? v.x >> 1 : -(-v.x >> 1);
                v.y = v.y >= 0 ? v.y >> 1 : -(-v.y >> 1);
                v.z = v.z >= 0 ? v.z >> 1 : -(-v.z >> 1);
                break;
            }
            }
            seg.a.x -= v.x;
            seg.a.y -= v.y;
            seg.a.z -= v.z;
        }
        switch (type) {
        case 1:
            box.lo.x = 0;
            box.lo.y = 0;
            box.lo.z = 0;
            box.hi = ((SfHbRot *)node->obj)->size;
            break;
        case 2: {
            int32_t swap;

            box = *((SfHbGobj *)node->obj)->model->bounds;
            swap = box.lo.y;
            box.lo.y = box.hi.y;
            box.hi.y = swap;
            box.lo.y = -box.lo.y;
            box.hi.y = -box.hi.y;
            break;
        }
        case 3: {
            int32_t swap;
            SfHbVec c;

            box = *((SfHbModel *)node->obj)->bounds;
            swap = box.lo.y;
            box.lo.y = box.hi.y;
            box.hi.y = swap;
            box.lo.y = -box.lo.y;
            box.hi.y = -box.hi.y;
            c.x = box.hi.x + box.lo.x;
            c.y = box.hi.y + box.lo.y;
            c.z = box.hi.z + box.lo.z;
            c.x = c.x >= 0 ? c.x >> 1 : -(-c.x >> 1);
            c.y = c.y >= 0 ? c.y >> 1 : -(-c.y >> 1);
            c.z = c.z >= 0 ? c.z >> 1 : -(-c.z >> 1);
            box.lo.x -= c.x;
            box.lo.y -= c.y;
            box.lo.z -= c.z;
            box.hi.x -= c.x;
            box.hi.y -= c.y;
            box.hi.z -= c.z;
            break;
        }
        }
        if (seg.a.x >= box.lo.x && seg.a.x <= box.hi.x && seg.a.z >= box.lo.z && seg.a.z <= box.hi.z) {
            *hit = 1;
            at = seg.a;
            normal.x = 0;
            normal.y = 0;
            normal.z = 0;
        } else {
            box.hi.y = 0x27100;
            box.lo.y = -0x27100;
            EGSGeometry_GetIntersectRaySegment2UnrotBox(&seg, (int32_t *)&box, 0, hit, &at, &normal);
        }
        if (*hit && (type != 2 || node->obj != q->ignore)) {
            q->blocked = 1;
        }
    }
    return 1;
#undef node
#undef q
}

/* 0x80020514: GameCameraModeGetDefaultLeadOffset (prototype MAP name). Copies the default lead offset vector for a camera mode: the mode table
   (60-byte entries) selects a lead-table entry (168-byte entries). */
void GameCameraModeGetDefaultLeadOffset(int32_t mode, void *out)
{
    typedef struct LeadVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } LeadVec;
    typedef struct LeadMode {
        int32_t lead;
        uint8_t opaque04[56];
    } LeadMode;
    typedef struct LeadEntry {
        LeadVec offset;
        uint8_t opaque10[152];
    } LeadEntry;
    LeadEntry *leads = (LeadEntry *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[0];
    LeadMode *modes = (LeadMode *)(uintptr_t)*(uint32_t *)&sf_game_camera_control.unknown_70[4];

    *(LeadVec *)out = leads[modes[mode].lead].offset;
}

/* 0x800511A0: ParticleFindFloor (prototype MAP name). Returns the first per-level floor height (minus 96) whose height-128 lies
   below y; levels 21+ use the default floor. */
int32_t ParticleFindFloor(int32_t y)
{
    extern uint16_t gSysInfo[];
    extern int16_t SfParticleDefaultFloor;
    extern uint8_t SfParticleFloorCounts[];
    extern int16_t SfParticleFloorHeights[][7];
    int32_t floor;
    int32_t i;
    int32_t count;
    int16_t *heights;

    if (gSysInfo[0] < 21) {
        count = SfParticleFloorCounts[(int16_t)gSysInfo[0]];
        floor = y;
        i = 0;
        heights = SfParticleFloorHeights[(int16_t)gSysInfo[0]];
        for (; i < count; i++) {
            if (heights[i] - 128 < y) {
                floor = heights[i] - 96;
                break;
            }
        }
    } else {
        floor = SfParticleDefaultFloor;
    }
    return floor;
}

/* 0x80084C30: TextRemoveWindowNow (prototype MAP name). Deletes every string attached to a text window, clears its flags and
   refreshes the window state. */
int32_t TextRemoveWindowNow(uint32_t index)
{
    extern uint8_t SfTextWindows[];
    extern void iTextDeleteString(void *string);
    extern void sub_800834D8(void);
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[12];
        uint32_t strings;
    } Window;
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window == 0)
        return 0;
    while (window->strings != 0) {
        iTextDeleteString((void *)(uintptr_t)*(uint32_t *)(uintptr_t)window->strings);
        EGSListRemove(&window->strings, window->strings);
    }
    window->flags = 0;
    sub_800834D8();
    return 1;
}

/* 0x8008B8DC: StringObjectiveMsg (prototype MAP name). Formats the objective status line from two completion flags. */
void StringObjectiveMsg(char *buffer, int32_t unused, uint32_t primary, uint32_t secondary)
{
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_OBJECTIVE_SPRINTF3(out, format, a, b, c) sprintf(out, format, a, b, c)
#define SF_OBJECTIVE_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_OBJECTIVE_SPRINTF3(out, format, a, b, c) \
    sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), (uint32_t)(uintptr_t)(c), 0)
#define SF_OBJECTIVE_SPRINTF2(out, format, a, b) \
    sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern char *SfWord_80116194;
    extern char *SfWord_8011619C;
    extern char *SfWord_801161A8;
    extern char *SfWord_801161AC;
    extern char *SfWord_801161B0;
    extern char *SfWord_801161BC;
    extern char *SfWord_801161C0;
    (void)unused;
    if ((uint8_t)primary && (uint8_t)secondary) {
        SF_OBJECTIVE_SPRINTF2(buffer, SfWord_80116194, SfWord_801161AC, SfWord_801161C0);
        return;
    }
    SF_OBJECTIVE_SPRINTF3(buffer, SfWord_8011619C, SfWord_801161A8, (uint8_t)primary ? SfWord_801161AC : SfWord_801161B0,
                          (uint8_t)secondary ? SfWord_801161C0 : SfWord_801161BC);
#undef SF_OBJECTIVE_SPRINTF3
#undef SF_OBJECTIVE_SPRINTF2
}

/* 0x800C2DB4: FadeDownMovieSound (prototype MAP name). Starts (or cancels, for rate 0) the movie sound fade event. */
void FadeDownMovieSound(int32_t rate)
{
    typedef struct FadeEvent {
        uint8_t opaque00[8];
        uint16_t span;
        int16_t step;
        int16_t remaining;
        int16_t slow;
        uint16_t value;
    } FadeEvent;
    FadeEvent *event = (FadeEvent *)FindSoundEvent(11, 0, 100);
    int32_t limit;

    if (rate == 0) {
        RemoveSoundEvent(event);
        SsSetSerialVol(0, 0, 0);
        return;
    }
    limit = -127;
    if (event == 0)
        event = (FadeEvent *)NewSoundEvent(11, 0, 100);
    if (rate > -limit) {
        int32_t step = rate / limit;

        event->slow = 1;
        event->span = (uint16_t)abs(step);
        event->step = -1;
        event->remaining = (int16_t)event->span;
    } else {
        event->slow = 0;
        event->step = (int16_t)(limit / rate);
    }
    event->value = 0;
}

/* 0x800C5F18: PlayXA (prototype MAP name). Starts an XA track immediately when idle; otherwise queues the request
   in the 8-entry ring when forced. */
void PlayXA(int32_t position, int32_t channel, int32_t force, int32_t argument)
{
    extern int32_t SfWord_8011643C;
    extern int32_t SfWord_8011687C;
    extern int32_t SfXAStartPosition;
    extern int32_t SfXAChannel;
    extern int32_t SfWord_80116434;
    uint8_t param[2];

    if ((gXAPlaying == 0 && gXAPaused == 0) || force != 0) {
        SfWord_8011643C = 0;
        if (gXAPlaying == 0 && gXAPaused == 0) {
            SfWord_8011687C = 0x40;
            param[0] = 1;
            SfXAStartPosition = position;
            gXAPos = 0;
            SfXAChannel = param[1] = (uint8_t)channel;
            SfWord_80116434 = 0;
            sf_stream_cd_control(13, (uint32_t)(uintptr_t)param);
            iXAPlayAt(6, SfXAStartPosition);
        } else {
            SfWord_80116874->word0 = position;
            SfWord_80116874->word4 = channel;
            SfWord_80116874->word8 = argument;
            SfWord_80116874++;
            if (SfWord_80116874 > &SfRecords_80122328[7])
                SfWord_80116874 = SfRecords_80122328;
        }
    }
}

/* 0x800C794C: EGSDisplayInit (prototype MAP name). Initialises display lists, clears the ordering tables and allocates the
   two gamma ordering tables. */
int32_t EGSDisplayInit(void)
{
    typedef struct DisplayOt {
        uint32_t length;
        void *org;
        uint8_t opaque08[12];
    } DisplayOt;
    extern void EGSListInit(void);
    extern void GsSortClear(int32_t red, int32_t green, int32_t blue, void *ot);
    extern int16_t SfDisplayBufferIndex;
    extern DisplayOt SfDisplayGammaOts[];
    int32_t i;
    int32_t offset;

    EGSListInit();
    EGSHAnimationInit();
    GsSortClear(0, 0, 0, &gOtbl[SfDisplayBufferIndex]);
    EGSDeviceRender();
    EGSDeviceRender();
    gCameraID = 0;
    for (offset = 9 * (int32_t)sizeof(SfOrderingTable); offset >= 0; offset -= (int32_t)sizeof(SfOrderingTable))
        ((SfOrderingTable *)((uint8_t *)gOtbl + offset))->first = 0;
    for (i = 0; i < 2; i++) {
        SfDisplayGammaOts[i].length = 2;
        SfDisplayGammaOts[i].org = EGSMemMalloc(16);
        GsClearOt(0, 0, &SfDisplayGammaOts[i]);
    }
    gHMDVertTriplets = 0;
    *(int16_t *)&gCameraAnim.unknown_00[20] = 0;
    gCameraAnim.model_28 = 0;
    return 0;
}

/* 0x80039CF4: SpriteSetupInterface (prototype MAP name). Loads the 64 interface sprite textures, creates their sprites, applies
   the interface tint and sets transparency (opaque for slots 44-58). */
uint8_t SpriteSetupInterface(uint32_t archive)
{
    typedef struct { uint8_t r, g, b, pad; } SfSpriteRgb;
    extern uint32_t SfSpriteInterfaceNames[64];
    extern SfSpriteRgb SfSpriteInterfaceColor;
    extern void InterfaceHealthMeterTexture(uint8_t *texture);
    SfSpriteRecord44 texture;
    SfSpriteRgb color;
    uint8_t *sprite;
    uint8_t ok;
    int32_t i;

    for (i = 0; i < 64; i++) {
        ok = SpriteInitTextureRam(archive, SfSpriteInterfaceNames[i], &texture);
        if (ok) {
            if (EGSTextureLoad((uint8_t *)&texture) != 0)
                ok = 0;
            sprite = (uint8_t *)&sf_sprite_templates[i];
            if (EGSTextureCreateSprite((uint8_t *)&texture, sprite, 128, 128, 0, 0) != 0)
                ok = 0;
            color = SfSpriteInterfaceColor;
            sprite[20] = color.r;
            sprite[21] = color.g;
            sprite[22] = color.b;
            if (i == 0)
                InterfaceHealthMeterTexture((uint8_t *)&texture);
            if (i >= 44 && i < 59)
                EGSTextureSetSpriteTransparency((SfSprite *)sprite, 0);
            else
                EGSTextureSetSpriteTransparency((SfSprite *)sprite, 4);
        }
    }
    return ok;
}

/* 0x800CFA70: EGSDisplayHAInterpolate (prototype MAP name). Advances a hierarchical animation by the given step count while keeping
   the displayed pose, then swaps saved and current poses and rewinds. */
void EGSDisplayHAInterpolate(void *anim_pointer, void *motion_pointer, int32_t steps)
{
    typedef struct { int16_t value[4]; } SfHaPose;
    typedef struct { uint8_t opaque00[4]; int32_t part_count; } SfHaModelInfo;
    typedef struct { uint8_t opaque00[32]; SfHaModelInfo *info; } SfHaModel;
    typedef struct {
        uint8_t opaque00[16];
        SfHaModel *model;
        uint8_t opaque14[16];
        SfHaPose *pose;
    } SfHaAnim;
    typedef struct {
        uint8_t opaque00[8];
        uint32_t flags;
        uint32_t start;
        uint32_t cursor;
        int32_t frame;
        uint8_t opaque18[28];
        SfHaPose saved[1];
    } SfHaMotion;
    SfHaAnim *anim = anim_pointer;
#define motion ((SfHaMotion *)motion_pointer)
    int32_t parts = anim->model->info->part_count;
    int32_t i;
    SfHaPose swap;

    for (i = 0; i < parts; i++)
        motion->saved[i] = anim->pose[i];
    for (i = 0; i < steps; i++)
        EGSDisplayHAnimate((uint8_t *)anim_pointer, (uint8_t *)motion_pointer, 0);
    for (i = 0; i < parts; i++) {
        swap = anim->pose[i];
        anim->pose[i] = motion->saved[i];
        motion->saved[i] = swap;
    }
    motion->frame = 1;
    motion->cursor = motion->start;
    motion->flags |= steps + 0x20000000;
}
#undef motion

/* 0x800CFBFC: EGSDisplayHADoneCallback (prototype MAP name). Stores the hierarchical-animation completion callback. */
void EGSDisplayHADoneCallback(uint32_t callback)
{
    gHADoneCallback = callback;
}

/* 0x800D9110: EGSAnimHMDCreate (prototype MAP name). Allocates an HMD animation and its state, binds the master animation with
   the default bounding box and links the model animations. */
int32_t EGSAnimHMDCreate(void *model, int32_t animations, int32_t unused, uint8_t shaded, void **out, int32_t link)
{
    typedef struct { int32_t x, y, z, pad; } SfHmdBoxCorner;
    typedef struct {
        SfHmdBoxCorner min;
        SfHmdBoxCorner max;
        uint32_t opaque20[2];
        uint32_t flags;
    } SfHmdMaster;
    typedef struct {
        uint32_t word0;
        int16_t scale[3];
        int16_t pad0a;
        int16_t rotation[3];
        int16_t pad12;
    } SfHmdState;
    typedef struct {
        uint32_t word0;
        uint32_t word4;
        uint8_t byte8;
        uint8_t intensity;
        uint8_t byte10;
        uint8_t byte11;
        void *frame;
        SfHmdMaster *master;
        int16_t half20;
        int16_t half22;
        uint32_t word24;
        SfHmdState *hmd;
        uint32_t opaque20[2];
        uint32_t word40;
    } SfHmdAnim;
    extern SfHmdBoxCorner SfHmdDefaultBoxMin;
    extern SfHmdBoxCorner SfHmdDefaultBoxMax;
    extern void sub_800CBF44(SfHmdAnim *anim, void *model, int32_t animations, int32_t link);
    SfHmdAnim *anim;
    SfHmdState *hmd;
    SfHmdMaster *master;

    (void)unused;
    anim = EGSMemMalloc(sizeof(SfHmdAnim));
    hmd = EGSMemMalloc(sizeof(SfHmdState));
    master = FindMasterAnim(model, (int32_t)(uintptr_t)anim, 0x400000);
    if (!shaded)
        master->flags |= 0x2000000;
    master->min = SfHmdDefaultBoxMin;
    master->max = SfHmdDefaultBoxMax;
    EGSFrameCreateWithNode(&anim->frame, 0);
    anim->intensity = 128;
    anim->word0 = 0;
    anim->word4 = 0;
    anim->byte8 = 0;
    anim->byte10 = 0;
    anim->byte11 = 0;
    anim->master = master;
    anim->half20 = 0;
    anim->half22 = 0;
    anim->word40 = 0;
    hmd->scale[2] = 500;
    hmd->scale[1] = 500;
    hmd->scale[0] = 500;
    hmd->rotation[2] = 0;
    hmd->rotation[1] = 0;
    hmd->rotation[0] = 0;
    hmd->word0 = 0;
    anim->hmd = hmd;
    sub_800CBF44(anim, model, animations, link);
    *out = anim;
    return 0;
}

/* 0x80066B08: NPCCopKilledWashington (prototype MAP 0x800660B8).
   See MrSapps/UnfilteredSyphon 8950f27, src/main/npc.c. Retail reads
   gPlayerOffset before stack setup. The three callers pass objective
   zero and a second index of zero, one or three. The first innocent
   killed by the player fails the objective. NPC kills of model-46
   targets trigger the second objective message. */
void NPCCopKilledWashington(int16_t id, int16_t by, int32_t ref, int32_t objective, int32_t objective2)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t *gObjectives __asm__("SfNpcObjectiveState");
    extern int32_t gLevelInnocentsKilled __asm__("SfNpcInnocentKills");
#else
    /* Host: MSVC has no asm labels; use the host definitions directly. */
    extern uint32_t *SfNpcObjectiveState;
    extern int32_t SfNpcInnocentKills;
#define gObjectives SfNpcObjectiveState
#define gLevelInnocentsKilled SfNpcInnocentKills
#endif
    extern uint32_t gameObjectsModelInfoWords[];
    extern void sub_800669F4(int16_t id, int16_t by);
    extern int32_t SysSoundIsXAPlaying(void);
    extern void SysStopXA(void);
    extern void sub_80017970(int16_t objective, int32_t message, int32_t mode);
    extern int32_t gPlayerOffset;
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#endif

    if (by == gPlayerOffset) {
        if (gObjectives == 0 || !(gObjectives[8] & (1 << objective))) {
            if (++gLevelInnocentsKilled == 1) {
                if (ref != -1) {
                    if (!(((uint8_t *)(uintptr_t)*(uint32_t *)((uint8_t *)&gameObjectsInfo[ref] + 52))[1] & 0x80) && ref != 666
                        && *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + gameObjectsInfo[ref].definition_00 * 20) == 46) {
                        sub_800669F4(id, by);
                        if (gObjectives != 0)
                            gObjectives[5] |= 1 << objective2;
                    }
                }
                if ((uint8_t)SysSoundIsXAPlaying())
                    SysStopXA();
                sub_80017970(objective, 105, 0);
            }
        }
    } else if (ref != -1) {
        if (!(((uint8_t *)(uintptr_t)*(uint32_t *)((uint8_t *)&gameObjectsInfo[ref] + 52))[1] & 0x80) && ref != 666
            && *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + gameObjectsInfo[ref].definition_00 * 20) == 46
            && (gObjectives == 0 || !(gObjectives[5] & (1 << objective2)))) {
            if ((uint8_t)SysSoundIsXAPlaying())
                SysStopXA();
            sub_800669F4(id, by);
            sub_80017970(objective2, 100, 1);
        }
    }
}
#ifndef SF_PS1_MATCHING
#undef gObjectives
#undef gLevelInnocentsKilled
#endif

/* 0x8002CFAC: ObjectTeleportPlayer (prototype MAP name). Teleports the player to an object position and facing; for negative
   sectors it keeps the player height, mirrors through a linked door when the
   player is on its other side, and uses the current sector. */
void ObjectTeleportPlayer(int16_t id, int32_t sector)
{
    typedef struct { int32_t x, y, z, pad; } SfTeleportVector;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTeleportMatrix;
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#endif
    extern uint8_t *gObjPlayer;
    extern int16_t gGabeSector;
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void TerrainZoom(int32_t *position, int32_t sector);
    extern void TerrainZoomAndOrient(int32_t *position, void *orientation, int32_t sector);
    SfTeleportVector dir;
    SfTeleportVector door_dir;
    SfTeleportVector pos;
    SfTeleportVector door_pos;
    SfTeleportVector local;
    SfTeleportVector player;
    SfTeleportMatrix *frame;
    uint8_t *door;
    uint8_t orient = 1;

    dir.x = ((SfTeleportMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->m[0][2];
    dir.y = ((SfTeleportMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->m[1][2];
    dir.z = ((SfTeleportMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->m[2][2];
    pos.x = ((SfTeleportMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->t[0];
    pos.y = ((SfTeleportMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->t[1];
    pos.z = ((SfTeleportMatrix *)(void *)((uint8_t *)gameObjectsInfo + id * (int32_t)sizeof(SfLevelObjectRecord76) + 4))->t[2];
    if (sector < 0) {
        player = *(SfTeleportVector *)*(uint8_t **)(gObjPlayer + 12);
        pos.y = player.y;
        if (sector < -1) {
            orient = 0;
        } else {
            door = ObjectMatchToRefIDByCatID(id, 9);
            if (door != 0 && id != *(int16_t *)(door + 2)) {
                frame = *(SfTeleportMatrix **)(*(uint8_t **)(door + 8) + 12);
                door_dir.x = frame->m[0][2];
                door_dir.y = frame->m[1][2];
                door_dir.z = frame->m[2][2];
                door_dir.y = -door_dir.y;
                door_pos.x = frame->t[0];
                door_pos.y = frame->t[1];
                door_pos.z = frame->t[2];
                door_pos.y = -door_pos.y;
                if (((player.x - door_pos.x) * door_dir.x + (player.z - door_pos.z) * door_dir.z > 0)
                    != ((pos.x - door_pos.x) * door_dir.x + (pos.z - door_pos.z) * door_dir.z > 0)) {
                    EGSFrameTransformPoint((SfVector3 *)&pos, 0,
                                           (SfAddress)*(uint32_t *)(*(uint8_t **)(door + 8) + 12), (SfVector3 *)&local);
                    local.z = -local.z;
                    EGSFrameTransformPoint((SfVector3 *)&local,
                                           (SfAddress)*(uint32_t *)(*(uint8_t **)(door + 8) + 12), 0, (SfVector3 *)&pos);
                    dir.x = -dir.x;
                    dir.y = -dir.y;
                    dir.z = -dir.z;
                }
            }
        }
        sector = gGabeSector;
    }
    if (orient)
        TerrainZoomAndOrient(&pos.x, &dir, sector);
    else
        TerrainZoom(&pos.x, sector);
}

/* 0x80049B24: iMovementUpdate3 (prototype MAP name). Per-frame movement pass over the
   movement list: runs human/non-human or full collision, then gravity and the
   position/velocity updates, or the physics update for physics-driven objects. */
void iMovementUpdate3(void)
{
    extern int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second);
    extern int32_t MovementGobjUpdateVelocity(const void *gobj, uint32_t first, uint32_t second);
    extern uint8_t *SfMovementInitWord;
#ifdef SF_PS1_MATCHING
    extern int32_t SfGravX[] __asm__("gPhysicsGravityAcceleration");
    extern int32_t SfGravY[] __asm__("gPhysicsGravityAcceleration+4");
    extern int32_t SfGravZ[] __asm__("gPhysicsGravityAcceleration+8");
#else
    extern int32_t gPhysicsGravityAcceleration[3];
#define SfGravX (&gPhysicsGravityAcceleration[0])
#define SfGravY (&gPhysicsGravityAcceleration[1])
#define SfGravZ (&gPhysicsGravityAcceleration[2])
#endif
    extern int32_t PhysicsGobjUpdate(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_Human(uint8_t *gobj);
    extern void sub_80071384(uint8_t *gobj);
    uint8_t *gobj;
    uint8_t *move;
    uint8_t *anim;
    int16_t frozen;

    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(move + 420)) {
        anim = *(uint8_t **)(gobj + 8);
        move = *(uint8_t **)(gobj + 12);
        frozen = ((*(uint32_t *)(*(uint8_t **)(anim + 16) + 40) & 0x400000) && ((anim[8] & 0x10) || move == 0)) || move[256];
        if (!frozen) {
            if (move[265]) {
                if (*(int32_t *)(move + 416) == 0) {
                    if (gobj[34] == 1 || gobj[34] == 2)
                        CollisionGobjBasicUpdate_Human(gobj);
                    else
                        CollisionGobjBasicUpdate_NonHuman(gobj);
                } else {
                    sub_80071384(gobj);
                }
            } else {
                MovementGobjUpdatePosition(gobj, 1, 0);
                MovementGobjUpdateVelocity(gobj, 1, 0);
                MovementGobjUpdateMovement((int32_t)(uintptr_t)gobj, 1, 0);
            }
            move[264] = 1;
        } else {
            MovementBasicInfoReset((uint32_t)(uintptr_t)move, 0);
            *(int32_t *)(move + 404) = 0;
            move[264] = 0;
        }
        if (*(int32_t *)(move + 412) == 0) {
            if (move[257]) {
                if (*(int32_t *)(move + 416) == 0 || ((*(uint8_t **)(gobj + 8))[10] & 2)) {
                    *(int32_t *)(*(uint8_t **)(gobj + 12) + 112) += SfGravX[0];
                    *(int32_t *)(*(uint8_t **)(gobj + 12) + 116) += SfGravY[0];
                    *(int32_t *)(*(uint8_t **)(gobj + 12) + 120) += SfGravZ[0];
                }
            }
        } else {
            PhysicsGobjUpdate(gobj);
        }
    }
#ifndef SF_PS1_MATCHING
#undef SfGravX
#undef SfGravY
#undef SfGravZ
#endif
}

/* 0x80078DF4: LOSSortHits (prototype MAP name). Computes view depth for each LOS hit and
   insertion-sorts the hit pointers; retail also skips near static hits when
   the skip flag is set. */
void LOSSortHits(void)
{
    typedef struct SfLosHit {
        uint32_t pad_00;
        uint32_t z;
        int32_t type;
        uint8_t pad_0c[20];
        int32_t point[3];
        uint8_t pad_2c[28];
        uint8_t *owner;
        uint8_t pad_4c[4];
    } SfLosHit;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfLosSortedCount __asm__("losSortedCount");
#define SF_LOS_SORTED sfLosSortedCount
#else
    extern uint32_t losSortedCount[];
#define SF_LOS_SORTED losSortedCount[0]
#endif
    extern SfLosHit *losHitsSorted[];
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint8_t SfLosSkipNearStatic;
    extern void LOSSetupGTE(SfMatrix32 *matrix);
    extern uint32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z);
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#endif
    SfLosHit *hit;
    SfLosHit *a;
    SfLosHit *b;
    uint8_t *runtime;
    int32_t *t;
    uint32_t i;
    uint32_t swapped;
    uint8_t is_object;

    SF_LOS_SORTED = 0;
    LOSSetupGTE(&gEGSIdentityMatrix);
    for (i = 0; i < losHitCount; i++) {
        hit = &losHitArray[i];
        is_object = hit->type == 1;
        hit->z = LOSCalculateZ(hit->point[0], hit->point[1], hit->point[2]);
        if (SfLosSkipNearStatic && hit->type == 0 && hit->z < 80)
            continue;
        if (is_object) {
            runtime = *(uint8_t **)((uint8_t *)&gameObjectsInfo[*(uint16_t *)(hit->owner + 20) & 0x3FF] + 52);
            if (runtime != 0 && (uint32_t)(runtime[34] - 1) < 2) {
                t = (int32_t *)(*(uint8_t **)(*(uint8_t **)(runtime + 8) + 12) + 20);
                hit->z = LOSCalculateZ(t[0], -t[1], t[2]);
            }
        }
        if (hit->z > 32 && is_object)
            hit->z -= 32;
        if (hit->z != 0)
            losHitsSorted[SF_LOS_SORTED++] = &losHitArray[i];
    }
    if (SF_LOS_SORTED < 2)
        return;
    swapped = SF_LOS_SORTED;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < SF_LOS_SORTED - 1; i++) {
            a = losHitsSorted[i];
            b = losHitsSorted[i + 1];
            if (a->z > b->z) {
                swapped++;
                losHitsSorted[i] = b;
                losHitsSorted[i + 1] = a;
            }
        }
    }
}
#undef SF_LOS_SORTED

/* 0x8003CA74: Authored name (the SIPHON.MAP slot here is misaligned). Sets the radar
   polygon, line and text colours and keeps the primitives semi-transparent. */
void InterfaceRadarSetColors(int32_t poly_color, int32_t line_color, int32_t text_color)
{
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint32_t SfRadarBlipPolys[2][9];
    extern uint32_t SfRadarCenterPoly[9];
    extern uint32_t SfRadarLinePolys[5][6];
    extern uint32_t SfRadarLinePolysB[4][6];
    extern uint32_t SfRadarLinePolysC[6][6];
    extern int32_t SfRadarPolyColor;
    extern int32_t SfRadarLineColor;
    extern uint16_t SfRadarTextIds[3];
    extern uint16_t SfWeaponRoundsStringId;
    extern int32_t SfCountdownState;
    extern uint8_t SfCountdownColorB[3];
    extern void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b);
    typedef struct { uint32_t tag; uint8_t r, g, b, code; } SfRadarPrimTag;
    int32_t i;
    uint8_t r;
    uint8_t g;
    uint8_t b;

    poly_color &= 0xFFFFFF;
    SfRadarPolyColor = poly_color;
    for (i = 0; i < 2; i++) {
        SfRadarFramePolys[i][3] = poly_color | 0x28000000;
        ((SfRadarPrimTag *)&SfRadarFramePolys[i][2])->code |= 2;
    }
    line_color &= 0xFFFFFF;
    SfRadarCenterPoly[3] = 0x30000000;
    SfRadarCenterPoly[5] = poly_color;
    SfRadarCenterPoly[7] = poly_color;
    SfRadarLineColor = line_color;
    ((uint8_t *)&SfRadarCenterPoly[3])[3] |= 2;
    for (i = 0; i < 5; i++) {
        SfRadarLinePolys[i][3] = line_color | 0x40000000;
        ((SfRadarPrimTag *)&SfRadarLinePolys[i][2])->code |= 2;
    }
    for (i = 0; i < 4; i++) {
        SfRadarLinePolysB[i][3] = line_color | 0x40000000;
        ((SfRadarPrimTag *)&SfRadarLinePolysB[i][2])->code |= 2;
    }
    for (i = 0; i < 6; i++) {
        SfRadarLinePolysC[i][3] = line_color | 0x40000000;
        ((SfRadarPrimTag *)&SfRadarLinePolysC[i][2])->code |= 2;
    }
    for (i = 0; i < 2; i++) {
        SfRadarBlipPolys[i][3] = line_color | 0x28000000;
        ((SfRadarPrimTag *)&SfRadarBlipPolys[i][2])->code |= 2;
    }
#ifdef SF_PS1_MATCHING
    *(int32_t *)SfCountdownColorB = text_color;
#else
    SfCountdownColorB[0] = ((uint8_t *)&text_color)[0];
    SfCountdownColorB[1] = ((uint8_t *)&text_color)[1];
    SfCountdownColorB[2] = ((uint8_t *)&text_color)[2];
#endif
    r = ((uint8_t *)&text_color)[0];
    g = ((uint8_t *)&text_color)[1];
    b = ((uint8_t *)&text_color)[2];
    if (SfRadarTextIds[0] != 0xFFFF)
        TextSetStringIntensity(SfRadarTextIds[0], r, g, b);
    if (SfRadarTextIds[1] != 0xFFFF)
        TextSetStringIntensity(SfRadarTextIds[1], r, g, b);
    if (SfRadarTextIds[2] != 0xFFFF)
        TextSetStringIntensity(SfRadarTextIds[2], r, g, b);
    TextSetStringIntensity(SfWeaponRoundsStringId, r, g, b);
    SfCountdownState = 5;
}

/* 0x80028C7C: CASGetHipMotion (prototype MAP name). Returns the hip-motion entry for the
   object animation frame, using a generated sway table for the default
   human hierarchy. */
uint8_t *CASGetHipMotion(int32_t id)
{
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfCasHipObjects[] __asm__("gameObjectsInfo");
    extern SfLevelModelRecord20 *sfCasHipModels[] __asm__("gameObjectsModelInfo");
#define SF_CAS_OBJECTS sfCasHipObjects[0]
#define SF_CAS_MODELS sfCasHipModels[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define SF_CAS_OBJECTS gameObjectsInfo
#define SF_CAS_MODELS gameObjectsModelInfo
#endif
    extern uint8_t SfCasHipTableDirty;
    extern uint8_t SfCasHipTable[14][4];
    extern int32_t EGSDisplayGetHAWithType(int32_t a1, int32_t a2);
    extern uint32_t EGSDisplayHAGetHipMotionArray(int32_t a1);
    extern int32_t rcos(int32_t angle);
    uint8_t *rt;
    uint8_t *ha;
    int32_t frame;
    uint8_t *hips;
    uint8_t *model;
    uint8_t *data;
    int32_t i;
    int32_t t;

    rt = *(uint8_t **)((uint8_t *)&SF_CAS_OBJECTS[id] + 52);
    ha = (uint8_t *)(uintptr_t)EGSDisplayGetHAWithType(*(int32_t *)(rt + 8), 0x4000);
    if (ha != 0 || (ha = (uint8_t *)(uintptr_t)EGSDisplayGetHAWithType(*(int32_t *)(rt + 8), 0)) != 0) {
        frame = *(int32_t *)(ha + 20);
        hips = (uint8_t *)(uintptr_t)EGSDisplayHAGetHipMotionArray((int32_t)(uintptr_t)ha);
        if (hips != 0) {
            if (id == 666 || SF_CAS_MODELS[SF_CAS_OBJECTS[id].definition_00].class_00 != 60) {
                model = *(uint8_t **)(*(uint8_t **)(rt + 8) + 16);
                if (*(uint32_t *)(model + 40) & 0x2000000) {
                    data = *(uint8_t **)(model + 44);
                } else {
                    data = *(uint8_t **)(*(uint8_t **)(model + 44) + 348);
                }
                if (data[0] == 0xEA) {
                    data += data[1] + (data[2] << 8);
                }
                if (*(uint8_t **)(ha + 12) == data) {
                    if (SfCasHipTableDirty != 0) {
                        for (i = 0; i < 14; i++) {
                            t = (i + 1) * 4096;
                            SfCasHipTable[i][0] = rcos(t / 14) / 4096;
                            SfCasHipTable[i][1] = 98 - rcos(t / 7) / 2048;
                            SfCasHipTable[i][2] = 25 - rcos(t / 7) / 1024;
                        }
                        SfCasHipTableDirty = 0;
                    }
                    return SfCasHipTable[frame - 1];
                }
            }
            if (frame == 1 && *(int32_t *)(ha + 44) == 0) {
                return hips + 4;
            }
            return hips + (frame * 4 - 4);
        }
    }
    return 0;
#undef SF_CAS_OBJECTS
#undef SF_CAS_MODELS
}

/* 0x800769CC: GTELOSFinish (prototype MAP name). Resolves the queued LOS sector hits
   against animated face planes and records the resulting hits; retail
   caps the hit count instead of asserting. */
void GTELOSFinish(void *query, uint8_t windows, uint8_t flags)
{
    typedef struct SfLosSectorHit {
        uint8_t *face;
        int32_t verts;
    } SfLosSectorHit;
    typedef struct SfLosHitRecord {
        uint8_t pad_00[8];
        int32_t type;
        void *box;
        int32_t normal[4];
        int32_t point[4];
        uint8_t pad_30[28];
        uint8_t *window;
    } SfLosHitRecord;
    extern uint32_t losSectorHitCount;
    extern SfLosSectorHit losSectorHitArray[];
    extern int32_t losAnimFace[];
    extern int32_t losRay[];
    extern uint32_t losHitCount;
#ifdef SF_PS1_MATCHING
    extern SfLosHitRecord losHitArray[];
#define SF_GLF_HITS losHitArray
#else
    /* Host: LOSSortHits declares losHitArray with its own view in this file. */
    extern uint8_t *SfHostLosHitArray(void);
#define SF_GLF_HITS ((SfLosHitRecord *)(void *)SfHostLosHitArray())
#endif
    extern int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(void *ray, void *face, void *point, void *normal);
    extern void GobjLOSLoop(void *gobj, int32_t mode, int32_t flags);
    extern void LOSVerifyHits(void *gobj);
    uint32_t i;
    SfLosSectorHit *sh;
    uint8_t *face;
    SfLosHitRecord *hit;
    int32_t kind;

    for (i = 0; i < losSectorHitCount; i++) {
        sh = &losSectorHitArray[i];
        face = sh->face;
        kind = 3;
        if (*(int32_t *)face < 0)
            kind = 4;
        losAnimFace[0] = kind;
        losAnimFace[2] = (int32_t)(uintptr_t)&losAnimFace[3];
        hit = &SF_GLF_HITS[losHitCount];
        if (kind == 3) {
            losAnimFace[5] = sh->verts + (face[7] << 3) / 3;
            losAnimFace[6] = sh->verts + (face[10] << 3) / 3;
            losAnimFace[7] = sh->verts + (face[11] << 3) / 3;
        } else if (kind == 4) {
            losAnimFace[5] = sh->verts + (face[7] << 3) / 3;
            losAnimFace[6] = sh->verts + (face[10] << 3) / 3;
            losAnimFace[7] = sh->verts + (face[8] << 3) / 3;
#ifdef SF_PS1_MATCHING
            /* Retail losAnimFace spans 36 bytes; the host view stops at 32. */
            losAnimFace[8] = sh->verts + (face[11] << 3) / 3;
#endif
        }
        if (LOSGeometry_GetIntersectLine2AnimFacePlane(losRay, losAnimFace, hit->point, hit->normal) == 0) {
            hit->window = face;
            hit->type = 0;
            hit->box = 0;
            if (losHitCount < 19)
                losHitCount++;
        }
    }
    GobjLOSLoop(query, 1, flags);
    if (windows)
        GobjLOSLoop(query, 2, 0);
    LOSVerifyHits(query);
#undef SF_GLF_HITS
}

/* 0x80061F78: NPCPickAimer (prototype MAP name). Chooses which NPC may aim at the
   player this frame and sets or clears the in-range flag from the
   weapon range limit. */
void NPCPickAimer(int32_t id, int32_t dist)
{
    typedef struct { uint8_t pad_00[12]; uint32_t flags; uint8_t pad_10[16]; } SfAimWeaponInfo;
#ifdef SF_PS1_MATCHING
    extern SfAimWeaponInfo sfAimWeapons[] __asm__("gWeaponInfo");
#define SF_AIM_WEAPONS sfAimWeapons
    extern int16_t sfAimSysLevel[] __asm__("gSysInfo");
    extern uint8_t *sfAimObjects[] __asm__("gameObjectsInfo");
    extern SfLevelModelRecord20 *sfAimModels[] __asm__("gameObjectsModelInfo");
    extern int32_t sfAimPlayerOffset[] __asm__("gPlayerOffset");
    extern int32_t sfAimCurrentWeapon[] __asm__("gCurrentWeapon");
#define SF_AIM_LEVEL sfAimSysLevel[0]
#define SF_AIM_OBJECTS sfAimObjects[0]
#define SF_AIM_MODELS sfAimModels[0]
#define SF_AIM_PLAYER sfAimPlayerOffset[0]
#define SF_AIM_WEAPON sfAimCurrentWeapon[0]
#else
    extern uint8_t gWeaponInfo[];
#define SF_AIM_WEAPONS ((SfAimWeaponInfo *)(void *)gWeaponInfo)
    extern uint16_t gSysInfo[];
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
#define SF_AIM_LEVEL ((int16_t)gSysInfo[0])
#define SF_AIM_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_AIM_MODELS gameObjectsModelInfo
#define SF_AIM_PLAYER gPlayerOffset
#define SF_AIM_WEAPON gCurrentWeapon[0]
#endif
#define SF_AIM_RECORD(i) (SF_AIM_OBJECTS + (i) * 76)
#define SF_AIM_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    extern int16_t SfNpcStrafeGobjId;
    extern uint8_t NPCNumEnemyAlive;
    uint8_t *obj;
    uint8_t *npc;
    int32_t limit;

    if (SF_AIM_LEVEL != 4) {
        obj = *(uint8_t **)(SF_AIM_RECORD(id) + 52);
        npc = *(uint8_t **)(obj + 28);
        limit = 1024;
        if (*(uint32_t *)(npc + 32) & 0x10) {
            SfNpcStrafeGobjId = id;
        } else if (SfNpcStrafeGobjId < 0
                   && (!(**(uint32_t **)(obj + 16) & 2) || NPCNumEnemyAlive == 1)
                   && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0 && npc[72] == 2) {
            if ((*(int16_t *)(obj + 2) != SF_AIM_PLAYER
                    ? (SF_AIM_RECORD(*(int16_t *)(obj + 2))[36] != 0
                       || (*(uint32_t *)(SF_AIM_RECORD(*(int16_t *)(obj + 2)) + 36) & 0x3000) == 0x1000
                       || (*(uint32_t *)(SF_AIM_RECORD(*(int16_t *)(obj + 2)) + 36) & 0x3000) == 0x2000)
                    : SF_AIM_WEAPON != 0)
                && (id == 666 || SF_AIM_MODELS[*(uint32_t *)SF_AIM_RECORD(id)].class_00 != 76))
                SfNpcStrafeGobjId = id;
        } else if (id == SfNpcStrafeGobjId) {
            if (dist < 819 && (**(uint32_t **)(obj + 16) & 2) && NPCNumEnemyAlive >= 2)
                SfNpcStrafeGobjId = -1;
            limit = 8192;
        }
        if (((SF_AIM_WEAPONS[SF_AIM_INDEX(SF_AIM_RECORD(*(int16_t *)(obj + 2)))].flags >> 3) & 7) == 2)
            limit = 819;
        if (dist <= limit)
            *(uint32_t *)(npc + 32) |= 0x2000;
        else
            *(uint32_t *)(npc + 32) &= ~0x2000;
    }
#undef SF_AIM_LEVEL
#undef SF_AIM_OBJECTS
#undef SF_AIM_MODELS
#undef SF_AIM_PLAYER
#undef SF_AIM_WEAPON
#undef SF_AIM_RECORD
#undef SF_AIM_INDEX
#undef SF_AIM_WEAPONS
}

/* 0x800546F0: ParticleUpdateGlass (prototype MAP name). Moves falling glass particles;
   particles that reach the floor spawn a small shard burst and are freed. */
void ParticleUpdateGlass(uint8_t *group)
{
    typedef struct SfGlassParticle {
        int32_t x, y, z, pad_0c;
        int32_t vx, vy, vz;
        uint8_t pad_1c[10];
        int16_t next;
        uint8_t pad_28[4];
        int32_t depth;
        uint8_t pad_30[46];
        int16_t fade;
        uint8_t pad_60[2];
        int16_t spin;
        int16_t spin_rate;
        uint8_t pad_66[2];
    } SfGlassParticle;
    extern SfGlassParticle SfParticlePool[];
    extern int16_t SfParticleActiveCount;
    extern int rand(void);
    extern int32_t gParticleSmokeSize;
    extern int32_t sub_800EA474(int32_t angle);
    extern int32_t rsin(int32_t angle);
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    int32_t mask[4] = { 31, 31, 31 };
    int32_t pos[4];
    int32_t screen[4];
    int32_t prev = 0;
    int32_t index = *(int16_t *)(group + 30);
    while (index >= 0) {
        SfGlassParticle *p = &SfParticlePool[index];
        int32_t next = p->next;
        if (p->y < *(int16_t *)(group + 28)) {
            if (!(index & 1) && SfParticleActiveCount + 12 < 120) {
                uint8_t *shards;
                p->vy = ~p->vy >> 3;
                pos[0] = p->x;
                pos[1] = *(int16_t *)(group + 28);
                pos[2] = p->z;
                ParticleInitEmitterMask(pos, mask);
                ParticleInitAngle(1365, 3, 0);
                ParticleInitLifeColor(8, 0xEF9F9F);
                gParticleSmokeSize = 802;
                ParticleInitDirection((const SfVector3 *)&p->vx, 2047, 0);
                shards = ParticlePoolAllocate(6, 0);
                if (shards != 0) {
                    int32_t j;
                    shards[35] = 4;
                    *(int16_t *)(shards + 26) = -10518;
                    *(int16_t *)(shards + 28) = 0;
                    *(int32_t *)(shards + 44) = 9;
                    *(int32_t *)(shards + 48) = 0;
                    ParticleStart(shards, 6);
                    *(int16_t *)(shards + 26) = 0;
                    shards[38] = group[38];
                    j = *(int16_t *)(shards + 30);
                    while (j >= 0) {
                        int32_t angle = rand();
                        SfGlassParticle *q = &SfParticlePool[j];
                        int32_t depth;
                        q->vx = sub_800EA474(angle) >> 8;
                        q->vy = 0;
                        q->vz = rsin(angle) >> 8;
                        EGSDisplayTransformWorldToScreen(q, screen);
                        {
                        int32_t z = screen[2];
                        int32_t bias;
                        depth = (z >> 2) - (z >> 4);
                        bias = *(int8_t *)(group + 38) - 16;
                        depth += bias;
                        if (depth >= 0)
                            q->depth = depth;
                        else
                            q->depth = 0;
                        }
                        j = q->next;
                    }
                }
            }
            ParticleFree(group, p, prev, index);
        } else {
            prev = index;
            if (p->vy >= 0)
                p->y += p->vy >> 12;
            else
                p->y -= -p->vy >> 12;
            p->spin += p->spin_rate;
            p->fade -= 3;
            p->x += p->vx;
            p->z += p->vz;
            p->vy += *(int16_t *)(group + 26);
        }
        index = next;
    }
}

/* 0x8004D278: ParticleTaser (prototype and demo MAP name). Updates the taser wire:
   tracks the shooter tip and target bone, extends or retracts the wire
   and emits its spark segments. */
void ParticleTaser(int32_t *pos)
{
    typedef struct SfTaserVec { int32_t x, y, z, pad; } SfTaserVec;
    typedef struct SfTaserBone { uint8_t pad_00[20]; int32_t x, y, z; } SfTaserBone;
#ifdef SF_PS1_MATCHING
    extern int16_t sfTaserTargetId[] __asm__("gTaserGobjID");
    extern uint8_t *sfTaserObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfTaserPlayer[] __asm__("gObjPlayer");
    extern uint8_t *sfTaserShooterSrc[] __asm__("gObjPlayer");
    extern uint8_t *sfTaserAnimSrc[] __asm__("gObjPlayer");
    extern uint32_t sfTaserSniper[] __asm__("gSniperMode");
#define SF_TASER_TARGET sfTaserTargetId[0]
#define SF_TASER_OBJECTS sfTaserObjects[0]
#define SF_TASER_PLAYER sfTaserPlayer[0]
#define SF_TASER_PLAYER2 sfTaserShooterSrc[0]
#define SF_TASER_PLAYER3 sfTaserAnimSrc[0]
#define SF_TASER_SNIPER sfTaserSniper[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gTaserGobjID;
    extern uint8_t *gObjPlayer;
#define SF_TASER_TARGET ((int16_t)gTaserGobjID)
#define SF_TASER_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_TASER_PLAYER gObjPlayer
#define SF_TASER_PLAYER2 gObjPlayer
#define SF_TASER_PLAYER3 gObjPlayer
#define SF_TASER_SNIPER gSniperMode
#endif
    extern SfTaserVec SfTaserTip;
    extern SfTaserVec SfTaserTipStart;
    extern int32_t SfTaserDirection[];
    extern int16_t SfTaserLength;
    extern int16_t SfTaserLengthStart;
    extern int16_t SfTaserSegments;
    extern uint8_t *SfTaserGroup;
    extern uint8_t *SfTaserShooter;
    extern uint8_t SfTaserPlayerAnim;
    extern uint8_t SfTaserSniperMode;
    extern uint8_t taserTargetBone;
    extern int16_t particleTaserState;
    extern int32_t gParticleSmokeSize;
    extern int32_t SfGrenadeLauncherLight[];
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern void EGSDisplayPointSourceParams(int32_t a1, int16_t a2, int32_t a3);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfTaserVec dir;
    SfTaserVec target;
    int32_t dist;
    uint8_t *gobj = 0;
    uint8_t *group;
    if (SF_TASER_TARGET >= 0)
        gobj = *(uint8_t **)(SF_TASER_OBJECTS + SF_TASER_TARGET * 76 + 52);
    WeaponGetTip(SF_TASER_PLAYER, &SfTaserTip.x);
    SfTaserShooter = SF_TASER_PLAYER2;
    SfTaserSniperMode = SF_TASER_SNIPER;
    if (gobj != 0) {
        target.x = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone]->x;
        target.y = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone]->y;
        target.z = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone]->z;
        target.y = -target.y;
    } else {
        target = *(SfTaserVec *)pos;
    }
    dir.x = SfTaserTip.x - target.x;
    dir.y = SfTaserTip.y - target.y;
    dir.z = SfTaserTip.z - target.z;
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&SfTaserTip, (uint32_t)(uintptr_t)&target,
                                            (uint32_t)(uintptr_t)&dist);
    if (dist > 2560)
        SfTaserSegments = 128;
    else
        SfTaserSegments = dist / 20;
    SfTaserDirection[0] = -dir.x >> 4;
    SfTaserDirection[1] = -dir.y >> 4;
    SfTaserDirection[2] = -dir.z >> 4;
    SfTaserLength = dist >> 8;
    if (SfTaserLength < 0)
        SfTaserLength = 0;
    gParticleSmokeSize = 0x100000;
    SfTaserLengthStart = SfTaserLength;
    ParticleInitEmitterPoint((const SfOffset4 *)&target);
    ParticleInitLifeColor(1, 0xFFFFFF);
    ParticleInitDirection((const SfVector3 *)SfTaserDirection, 0, 0);
    group = ParticlePoolAllocate(32, 0);
    if (group != 0) {
        group[35] = 10;
        *(int32_t *)(group + 44) = 5;
        *(int16_t *)(group + 28) = 0;
        *(int16_t *)(group + 26) = 0;
        *(int32_t *)(group + 48) = 3;
        ParticleStart(group, 32);
        group[39] = 0;
        *(int8_t *)(group + 38) = -5;
        SfTaserTipStart = SfTaserTip;
        particleTaserState = 1;
        SfTaserGroup = group;
        EGSFrameSetPosition((SfFrame *)(uintptr_t)SfGrenadeLauncherLight[11], 0, (const SfVector3 *)&SfTaserTip);
        EGSDisplayPointSourceParams((int32_t)(uintptr_t)SfGrenadeLauncherLight, 100, 0xFF0000);
        if (SfGrenadeLauncherLight[0] == 0)
            EGSDisplayPointSourceOn((uint32_t)(uintptr_t)SfGrenadeLauncherLight);
    }
    SfTaserPlayerAnim = *(uint16_t *)(*(uint8_t **)(SF_TASER_PLAYER3 + 20) + 96);
#undef SF_TASER_TARGET
#undef SF_TASER_OBJECTS
#undef SF_TASER_PLAYER
#undef SF_TASER_PLAYER2
#undef SF_TASER_PLAYER3
#undef SF_TASER_SNIPER
}

/* 0x8004F378: iParticleExplosion (prototype MAP name). Allocates and seeds a burst
   particle group around a world position. */
uint8_t *iParticleExplosion(int32_t unused, int32_t *pos, int32_t count, int32_t type, int32_t id, int32_t size, int32_t range)
{
    typedef struct SfBurstParticle
    {
        uint8_t pad_00[4];
        int32_t y;
        uint8_t pad_08[12];
        int32_t vel_y;
        uint8_t pad_18[12];
        int16_t frame;
        int16_t next;
        uint8_t sprite[56];
        int16_t frame_start;
        int16_t texture;
        int16_t frame_base;
        uint8_t pad_66[2];
    } SfBurstParticle;
    extern long gMultiTextures[];
    extern int rand(void);
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
#ifdef SF_PS1_MATCHING
    extern SfBurstParticle sfBurstPool[] __asm__("SfParticlePool");
#define SF_BURST_POOL sfBurstPool
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_BURST_POOL ((SfBurstParticle *)(void *)SfHostParticlePool())
#endif
#define SF_BURST_FRAMES(t) (*(int16_t *)((uint8_t *)gMultiTextures + (t) * 12))
    int32_t mask[3];
    int32_t cam[3];
    int32_t dir[4] = { 0, 0, 0, 0 };
    uint8_t *group;
    SfBurstParticle *p;
    int32_t index;
    int32_t next;
    int32_t base;
    int32_t mode;
    int32_t size64;

    (void)unused;
    cam[0] = *(int32_t *)(**(uint8_t ***)gCamera + 20);
    cam[1] = *(int32_t *)(**(uint8_t ***)gCamera + 24);
    cam[2] = *(int32_t *)(**(uint8_t ***)gCamera + 28);
    cam[1] = -cam[1];
    if (id < 0)
    {
        dir[0] = pos[0] - cam[0];
        dir[1] = pos[1] - cam[1];
        dir[2] = pos[2] - cam[2];
        GTEMath_VectorNormal((uint32_t)(uintptr_t)dir, (uint32_t)(uintptr_t)dir);
        range = 1023;
        dir[0] = -dir[0] >> 5;
        dir[1] = -dir[1] >> 5;
        dir[2] = -dir[2] >> 5;
    }
    size64 = size << 6;
    mask[2] = mask[1] = mask[0] = (size64 - size) >> 12;
    ParticleInitEmitterMask(pos, mask);
    ParticleInitDirection((const SfVector3 *)dir, range, 0);
    group = ParticlePoolAllocate(count, 0);
    if (group != 0)
    {
        group[35] = 0x80;
        *(int16_t *)(group + 26) = -size << 8;
        *(int16_t *)(group + 28) = 0;
        *(int32_t *)(group + 44) = 0;
        *(int32_t *)(group + 48) = 4;
        ParticleStart(group, count);
        index = *(int16_t *)(group + 30);
        group[35] = (size64 + (size << 5)) >> 12;
        group[37] = 0;
        if (type == 0)
        {
            if (id < 0)
            {
                *(int16_t *)(group + 28) = 2;
                base = SF_BURST_FRAMES(2) - 1;
            }
            else
            {
                *(int16_t *)(group + 28) = 2;
                base = SF_BURST_FRAMES(2) - 5;
            }
            mode = 1;
        }
        else if (type == 3)
        {
            *(int16_t *)(group + 28) = 1;
            base = SF_BURST_FRAMES(1) - 1;
            mode = 1;
            *(int16_t *)(group + 26) = 0;
        }
        else
        {
            *(int16_t *)(group + 28) = type == 1 ? 3 : 4;
            base = SF_BURST_FRAMES(*(int16_t *)(group + 28)) - 1;
            mode = 3;
        }
        for (; index >= 0; index = next)
        {
            p = &SF_BURST_POOL[index];
            next = p->next;
            if (p->y < pos[1])
                p->y = pos[1] * 2 - p->y;
            p->vel_y = p->vel_y < 0 ? -p->vel_y : p->vel_y;
            p->frame = (rand() & 7) + base;
            p->frame_start = p->frame;
            EGSTextureSetSpriteTransparency((SfSprite *)p->sprite, mode);
            p->frame_base = base;
            p->texture = *(int16_t *)(group + 28);
        }
        *(int16_t *)(group + 8) = PARTICLE_POINT(0);
        *(int16_t *)(group + 10) = PARTICLE_POINT(1);
        *(int16_t *)(group + 12) = PARTICLE_POINT(2);
        *(int16_t *)(group + 32) = id;
        *(int32_t *)group = 0;
        *(int8_t *)(group + 38) = -16;
    }
    return group;
#undef SF_BURST_FRAMES
#undef SF_BURST_POOL
}

/* 0x8004F6DC: ParticleExplosion (prototype MAP name). Spawns the explosion smoke and
   fire groups for an object or world position and plays its sound. */
uint8_t *ParticleExplosion(int32_t id, int32_t *pos, int32_t unused, int32_t size, int32_t big)
{
    typedef struct SfExplosionParticle
    {
        int32_t x;
        int32_t y;
        int32_t z;
        uint8_t pad_0c[4];
        int32_t vx;
        int32_t vy;
        int32_t vz;
        uint8_t pad_1c[76];
    } SfExplosionParticle;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfParticleActiveCount;
    extern int rand(void);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern uint8_t *iParticleExplosion(int32_t unused, int32_t *pos, int32_t count, int32_t type, int32_t id, int32_t size, int32_t range);
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfBlastObjects[] __asm__("gameObjectsInfo");
    extern SfLevelModelRecord20 *sfBlastModels[] __asm__("gameObjectsModelInfo");
    extern uint8_t ***sfBlastCamera[] __asm__("gCamera");
    extern SfExplosionParticle sfBlastPool[] __asm__("SfParticlePool");
#define SF_BLAST_OBJECTS sfBlastObjects[0]
#define SF_BLAST_MODELS sfBlastModels[0]
#define SF_BLAST_CAMERA sfBlastCamera[0]
#define SF_BLAST_POOL sfBlastPool
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint8_t *SfHostParticlePool(void);
#define SF_BLAST_OBJECTS gameObjectsInfo
#define SF_BLAST_MODELS gameObjectsModelInfo
#define SF_BLAST_CAMERA ((uint8_t ***)gCamera)
#define SF_BLAST_POOL ((SfExplosionParticle *)(void *)SfHostParticlePool())
#endif
    int32_t v[3];
    uint8_t *group;
    int32_t obj;
    int32_t on_object = 0;
    int32_t count;
    int32_t i;
    uint8_t ***cam;

    (void)unused;
    obj = id;
    if (id == 666)
        obj = -1;
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    gParticleSmokeSize = 16;
    count = 1;
    if (big)
        count = 3;
    if (obj >= 0 && obj != 666
        && *(int16_t *)&SF_BLAST_MODELS[*(int32_t *)&SF_BLAST_OBJECTS[obj]] == 108)
    {
        on_object = 1;
        obj = -1;
    }
    group = iParticleExplosion(obj, pos, count, 0, 0, size, 0);
    if (group != 0)
    {
        *(uint32_t *)group = 0x80000F00;
        if (on_object)
        {
            SF_BLAST_POOL[*(int16_t *)(group + 30)].x = pos[0];
            SF_BLAST_POOL[*(int16_t *)(group + 30)].y = pos[1];
            SF_BLAST_POOL[*(int16_t *)(group + 30)].z = pos[2];
            SF_BLAST_POOL[*(int16_t *)(group + 30)].vx = 0;
            SF_BLAST_POOL[*(int16_t *)(group + 30)].vy = -0x8000;
            SF_BLAST_POOL[*(int16_t *)(group + 30)].vz = 0;
        }
        if (big)
        {
            SysPlaySong(0, 0, 0, (int32_t)(uintptr_t)pos);
            *(uint32_t *)(group + 4) |= 0x80000;
            if (id == 666 && SfParticleActiveCount + 24 < 120)
            {
                ParticleInitLifeColorNoInfrared(16, 0xFFFFFF);
                gParticleSmokeSize = 0x810;
                for (i = 0; i < (rand() & 1) + 2; i++)
                {
                    group = iParticleExplosion(-1, pos, 9, 0, 666, 256, 0);
                    if (group != 0)
                    {
                        v[0] = (rand() & 0xFFF) - 2047;
                        v[2] = (rand() & 0xFFF) - 2047;
                        v[1] = 0;
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)v, (uint32_t)(uintptr_t)v);
                        *(int16_t *)(group + 14) = v[0] >> 2;
                        cam = SF_BLAST_CAMERA;
                        *(int16_t *)(group + 18) = v[2] >> 2;
                        v[0] = *(int32_t *)(**cam + 20);
                        v[1] = *(int32_t *)(**cam + 24);
                        v[2] = *(int32_t *)(**cam + 28);
                        v[1] = -v[1];
                        v[0] -= pos[0];
                        v[1] -= pos[1];
                        v[2] -= pos[2];
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)v, (uint32_t)(uintptr_t)v);
                        *(int16_t *)(group + 14) += v[0] >> 1;
                        *(int16_t *)(group + 18) += v[2] >> 1;
                        *(int16_t *)(group + 14) >>= 1;
                        *(int16_t *)(group + 18) >>= 1;
                        *(int16_t *)(group + 16) = ((rand() & 0x1FF) + 700) * 2;
                        *(int16_t *)(group + 26) = -10518;
                        *(uint32_t *)group = 0x800007FF;
                    }
                }
            }
        }
    }
    return group;
#undef SF_BLAST_OBJECTS
#undef SF_BLAST_MODELS
#undef SF_BLAST_CAMERA
#undef SF_BLAST_POOL
}

/* 0x8005554C: ParticleDisplayPolyFlat (prototype and demo MAP name). Advances each
   live flat particle, frees expired ones and emits its depth-sorted
   flat-shaded triangle. */
void ParticleDisplayPolyFlat(uint8_t *group)
{
    typedef struct SfFlatParticle {
        int32_t x, y, z;
        uint8_t pad_0c[20];
        uint32_t color;
        uint8_t pad_24[2];
        int16_t next;
        uint32_t tag;
        int32_t depth;
        uint8_t pad_30[4];
        uint32_t rgb;
        int32_t xy0;
        int32_t xy1;
        int32_t xy2;
        uint8_t pad_44[18];
        int16_t spread1;
        uint8_t pad_58[4];
        int16_t spread2;
        uint8_t pad_5e[4];
        int16_t angle;
        uint8_t pad_64[4];
    } SfFlatParticle;
    typedef struct SfFlatPoly { uint32_t tag; int32_t depth; uint8_t pad_08[4]; uint32_t rgb; int32_t xy0, xy1, xy2; } SfFlatPoly;
    typedef struct SfFlatVec { int32_t x, y, z, pad; } SfFlatVec;
#ifdef SF_PS1_MATCHING
    extern SfFlatParticle sfFlatPool[] __asm__("SfParticlePool");
    extern uint32_t sfFlatTick[] __asm__("gSystemTick");
    extern uint32_t sfFlatSniper[] __asm__("gSniperMode");
    extern int32_t sfFlatWeapon[] __asm__("gCurrentWeapon");
#define SF_FLAT_POOL sfFlatPool
#define SF_FLAT_TICK sfFlatTick[0]
#define SF_FLAT_SNIPER sfFlatSniper[0]
#define SF_FLAT_WEAPON sfFlatWeapon[0]
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_FLAT_POOL ((SfFlatParticle *)(void *)SfHostParticlePool())
    extern uint32_t gSystemTick[];
    extern int32_t gCurrentWeapon[];
#define SF_FLAT_TICK gSystemTick[0]
#define SF_FLAT_SNIPER gSniperMode
#define SF_FLAT_WEAPON gCurrentWeapon[0]
#endif
    extern int32_t SfParticleShift;
    extern int32_t getShift(int32_t size);
    extern int32_t ParticleUpdateMovement(uint8_t *group, SfFlatParticle *p);
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t rcos(int32_t angle);
    extern int32_t rsin(int32_t angle);
    SfFlatVec top;
    SfFlatVec screen;
    SfFlatVec center;
    int32_t i = *(int16_t *)(group + 30);
    int32_t prev;
    int32_t next;
    int32_t size = *(uint8_t *)(group + 35);
    int32_t depth;
    int32_t bias;
    int32_t color;
    int32_t angle;
    int32_t x;
    int32_t y;
    SfFlatParticle *p;
    SfFlatPoly *poly;
    SfFlatParticle *first = &SF_FLAT_POOL[i];

    EGSDisplayTransformWorldToScreen(first, (int32_t *)&screen);
    top.x = first->x;
    prev = 0;
    top.y = first->y + size;
    size = screen.y;
    top.z = first->z;
    EGSDisplayTransformWorldToScreen(&top, (int32_t *)&screen);
    size = screen.y - size;
    if (*(uint8_t *)(group + 36) < size)
        size = *(uint8_t *)(group + 36);
    SfParticleShift = getShift(size);
    while (i >= 0) {
        p = &SF_FLAT_POOL[i];
        angle = p->angle;
        next = p->next;
        if (*(int32_t *)(group + 44) == 9 && !ParticleUpdateMovement(group, p)) {
            ParticleFree(group, p, prev, i);
            goto cont;
        }
        poly = (SfFlatPoly *)&p->tag;
        if (p->color & 0xFF000000)
            poly->rgb = (p->color & 0xFFFFFF) | 0x20000000;
        else {
            do {
                poly->rgb = p->color | 0x20000000;
            } while (0);
        }
        if ((*(uint32_t *)(group + 4) & 2) && !((SF_FLAT_TICK + i) & 0xF)) {
            color = 0xFFFFFF;
            if (SF_FLAT_SNIPER && SF_FLAT_WEAPON == 12)
                color = 0xFF00;
            poly->rgb = color | 0x20000000;
        }
        EGSDisplayTransformWorldToScreen(p, (int32_t *)&center);
        if (center.z <= 0) {
            ParticleFree(group, p, prev, i);
        } else {
            if (!(*(uint32_t *)(group + 4) & 0x100)) {
                depth = (center.z >> 2) - (center.z >> 4) + (bias = *(int8_t *)(group + 38) - 16);
                if (depth >= 0)
                    poly->depth = depth;
                else
                    poly->depth = 0;
            }
            x = center.x + (rcos(angle) >> (12 - SfParticleShift));
            y = center.y + (rsin(angle) >> (12 - SfParticleShift));
            poly->xy0 = -(y << 16) + (uint16_t)x;
            x = center.x + (rcos(angle + p->spread1) >> (12 - SfParticleShift));
            y = center.y + (rsin(angle + p->spread1) >> (12 - SfParticleShift));
            poly->xy1 = -(y << 16) + (uint16_t)x;
            x = center.x + (rcos(angle + p->spread2) >> (12 - SfParticleShift));
            y = center.y + (rsin(angle + p->spread2) >> (12 - SfParticleShift));
            poly->xy2 = -(y << 16) + (uint16_t)x;
            if (*(uint32_t *)(group + 4) & 0x200)
                ((uint8_t *)&poly->rgb)[3] |= 2;
            prev = i;
        }
    cont:
        i = next;
    }
}

/* 0x8005F834: NPCCheckGenerators (prototype and demo MAP name). Walks the player
   sector and its neighbours, alternating direction each spawn, and
   fires the first eligible generator. */
int32_t NPCCheckGenerators(void)
{
    typedef struct SfGenBits {
        uint16_t count : 11;
        uint16_t pad : 3;
        uint16_t enabled : 1;
        uint16_t perm : 1;
    } SfGenBits;
    typedef struct SfGenLevel { uint8_t pad_00[144]; uint8_t adj[1][15]; } SfGenLevel;
    typedef struct SfGenActivation { int32_t count; uint8_t *gens; } SfGenActivation;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfGenExeTick[] __asm__("gExeTick");
    extern int32_t sfGenSectorCount[] __asm__("gTerrSectorCount");
    extern int16_t sfGenGabeSector[] __asm__("gGabeSector");
    extern uint8_t *sfGenTerrSector[] __asm__("gTerrSector");
    extern uint8_t *sfGenLevData[] __asm__("gLevData");
    extern SfGenActivation *sfGenActivation[] __asm__("generatorActivationList");
    extern uint8_t *sfGenInfo[] __asm__("generatorInfo");
    extern uint8_t sfGenAlertFlag[] __asm__("gNPCLevelAlertFlag");
#define SF_GEN_TICK sfGenExeTick[0]
#define SF_GEN_SECTOR_COUNT sfGenSectorCount[0]
#define SF_GEN_GABE sfGenGabeSector[0]
#define SF_GEN_TERR sfGenTerrSector[0]
#define SF_GEN_LEVDATA sfGenLevData[0]
#define SF_GEN_ACTIVATION sfGenActivation[0]
#define SF_GEN_INFO sfGenInfo[0]
#define SF_GEN_ALERT sfGenAlertFlag[0]
#else
    extern uint32_t gExeTick;
    extern int32_t gTerrSectorCount;
    extern int16_t gGabeSector;
    extern uint8_t *gTerrSector;
    extern uint8_t *gLevData;
    extern uint8_t *generatorActivationList;
    extern uint8_t gNPCLevelAlertFlag;
#define SF_GEN_TICK gExeTick
#define SF_GEN_SECTOR_COUNT gTerrSectorCount
#define SF_GEN_GABE gGabeSector
#define SF_GEN_TERR gTerrSector
#define SF_GEN_LEVDATA gLevData
#define SF_GEN_ACTIVATION ((SfGenActivation *)(void *)generatorActivationList)
#define SF_GEN_INFO ((uint8_t *)(uintptr_t)generatorInfo[0])
#define SF_GEN_ALERT gNPCLevelAlertFlag
#endif
#define SF_GEN_GET_SECTOR(id) ((id) < SF_GEN_SECTOR_COUNT && (id) >= 0 ? SF_GEN_TERR + (id) * 60 : 0)
    extern int16_t SfNpcGenLastId;
    extern uint32_t SfNpcGenLastTick;
    extern uint8_t direction;
    extern uint8_t NPCLevelAlertGenDelay;
    extern int32_t NPCGenerate(int32_t generator);
    int32_t tried;
    int32_t n;
    uint8_t *adj;
    int32_t i;
    int32_t end;
    int32_t step;
    uint8_t *sector;
    uint8_t *terr;
    int32_t cnt;
    int32_t sectorId;
    SfGenActivation *act;
    int32_t j;
    int32_t g;
    int32_t bit;
    SfGenBits *gen;
    uint16_t w;

    if (SfNpcGenLastId >= 0 && SF_GEN_TICK - SfNpcGenLastTick < 21)
        return 0;
    tried = 0;
    i = 0;
    adj = ((SfGenLevel *)SF_GEN_LEVDATA)->adj[SF_GEN_GABE];
    cnt = SF_GEN_SECTOR_COUNT;
    terr = SF_GEN_TERR;
    for (;;) {
        int32_t id = adj[i];
        if (id >= cnt || id < 0 || (uintptr_t)(terr + id * 60) == 0)
            break;
        i++;
    }
    if (!(direction & 1)) {
        n = -1;
        end = i;
        step = 1;
    } else {
        n = i - 1;
        end = -2;
        step = -1;
    }
    for (i = n; i != end; i += step) {
        if (i == -1) {
            sector = SF_GEN_GET_SECTOR(SF_GEN_GABE);
            sectorId = SF_GEN_GABE;
        } else {
            int32_t s = adj[i];
            sector = SF_GEN_GET_SECTOR(s);
            sectorId = adj[i];
        }
        if (sector == 0)
            break;
        act = &SF_GEN_ACTIVATION[sectorId];
        for (j = 0; j < act->count; j++) {
            if (!(direction & 1))
                g = act->gens[j];
            else
                g = act->gens[act->count - j - 1];
            bit = 1 << (g & 0x1F);
            if (!(tried & bit)) {
                gen = (SfGenBits *)(SF_GEN_INFO + g * 16);
                tried |= bit;
                if (gen->perm) {
                    if (gen->enabled && NPCGenerate(g)) {
                                                w = (*(uint16_t *)gen & 0xF800) | (((*(uint16_t *)gen & 0x7FF) - 1) & 0x7FF);
                        *(uint16_t *)gen = w;
                        if ((w & 0x7FF) == 0) {
                            if (!(w & 0x8000))
                                *(uint16_t *)gen = w & 0xBFFF;
                            else
                                NPCDisableGenerator(g);
                        }
                        direction++;
                        return 1;
                    }
                } else if (SF_GEN_ALERT && gen->count && !NPCLevelAlertGenDelay && NPCGenerate(g)) {
                                        w = (*(uint16_t *)gen & 0xF800) | (((*(uint16_t *)gen & 0x7FF) - 1) & 0x7FF);
                    *(uint16_t *)gen = w;
                    if ((w & 0x7FF) == 0) {
                        if (!(w & 0x8000))
                            *(uint16_t *)gen = w & 0xBFFF;
                        else
                            NPCDisableGenerator(g);
                    }
                    direction++;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* 0x8005A2B0: NPCViewConeCheck (prototype and demo MAP name). Chooses the NPC view
   cone and range from its awareness state, then checks whether the
   player is visible from the NPC eye position. */
int32_t NPCViewConeCheck(uint8_t *obj)
{
    typedef struct SfVccVec { int32_t vx, vy, vz, pad; } SfVccVec;
    typedef struct SfVccTarget { int16_t id; int16_t pad02; uint32_t flags; } SfVccTarget;
    typedef struct SfVccNpc {
        uint8_t pad_00[16];
        int32_t seen_x, seen_y, seen_z;
        uint8_t pad_1c[4];
        uint32_t flags;
        uint8_t pad_24[8];
        int16_t dist;
        uint8_t pad_2e[26];
        uint8_t awareness;
    } SfVccNpc;
    typedef struct SfVccInfo { uint8_t pad_00[52]; uint8_t *runtime; uint8_t pad_38[20]; } SfVccInfo;
    typedef struct SfVccAnim { uint8_t pad_00[12]; int16_t *frame; uint8_t pad_10[8]; int16_t **frames; } SfVccAnim;
#ifdef SF_PS1_MATCHING
    extern int32_t sfVccPlayer[] __asm__("gPlayerOffset");
    extern uint8_t *sfVccInfo[] __asm__("gameObjectsInfo");
    extern int16_t sfVccLevel[] __asm__("gSysInfo");
    extern int32_t sfVccFlashlight[] __asm__("gPlayerFlashlight");
    extern SfVccVec sfVccEye[] __asm__("pcPos");
#define SF_VCC_PLAYER sfVccPlayer[0]
#define SF_VCC_INFO sfVccInfo[0]
#define SF_VCC_LEVEL sfVccLevel[0]
#define SF_VCC_FLASHLIGHT sfVccFlashlight[0]
#define SF_VCC_EYE sfVccEye
#else
    extern int32_t gPlayerOffset;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint16_t gSysInfo[];
    extern int32_t gPlayerFlashlight;
    extern int32_t pcPos[4];
#define SF_VCC_PLAYER gPlayerOffset
#define SF_VCC_INFO ((uint8_t *)(void *)gameObjectsInfo)
#define SF_VCC_LEVEL ((int16_t)gSysInfo[0])
#define SF_VCC_FLASHLIGHT gPlayerFlashlight
#define SF_VCC_EYE ((SfVccVec *)(void *)pcPos)
#endif
    extern int32_t npcVisibilityDistance;
    extern SfVccVec SfNpcViewOrigin;
    extern void TargetAcquire(uint8_t *gobj, int32_t mode);
    extern int32_t TargetViewConeCheck(int32_t id, SfFixVector3 *origin, SfFixVector3 *dir, int32_t range, int32_t cone, SfFixVector3 *eye);
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    int32_t seen = 0;
    SfVccVec *eye = SF_VCC_EYE;
    SfVccNpc *npc = *(SfVccNpc **)(obj + 28);
    SfVccTarget *target;
    SfVccVec dir;
    SfVccVec tpos;
    int32_t dist;
    int32_t range;
    int32_t cone;
    int32_t tid;
    int32_t near;

    TargetAcquire(obj, 0);
    dist = npc->dist;
    if ((dist < npcVisibilityDistance - 160 || ((npc->flags & 1) && (*(SfVccTarget **)(obj + 20))->id != SF_VCC_PLAYER))
        && ((target = *(SfVccTarget **)(obj + 20))->id != SF_VCC_PLAYER || !SF_VCC_FLASHLIGHT || dist >= 2560
            || (seen = 1, !(target->flags & 2)))) {
        if (npc->awareness == 0) {
            cone = 682;
            if (SF_VCC_LEVEL != 18) {
                near = (((npcVisibilityDistance - 160) * 6) >> 4) + 160;
                range = npcVisibilityDistance - near;
            } else {
                range = 1184;
            }
        } else {
            cone = 1934;
            range = npcVisibilityDistance - 160;
        }
        if (npc->awareness == 2) {
            tid = (*(SfVccTarget **)(obj + 20))->id;
            if (tid == SF_VCC_PLAYER) {
                dir.vx = npc->seen_x - SfNpcViewOrigin.vx;
                dir.vy = npc->seen_y - SfNpcViewOrigin.vy;
                dir.vz = npc->seen_z - SfNpcViewOrigin.vz;
            } else if (tid >= 0) {
                dir.vx = (*(SfVccVec **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12))->vx - SfNpcViewOrigin.vx;
                dir.vy = (*(SfVccVec **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12))->vy - SfNpcViewOrigin.vy;
                dir.vz = (*(SfVccVec **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12))->vz - SfNpcViewOrigin.vz;
                tpos = **(SfVccVec **)(((SfVccInfo *)SF_VCC_INFO)[tid].runtime + 12);
                eye = &tpos;
            } else {
                dir.vx = (*(*(SfVccAnim **)(obj + 8))->frames)[2];
                dir.vy = (*(*(SfVccAnim **)(obj + 8))->frames)[5];
                dir.vz = (*(*(SfVccAnim **)(obj + 8))->frames)[8];
                dir.vy = -dir.vy;
                dir.vx = -dir.vx;
                dir.vz = -dir.vz;
            }
        } else {
            dir.vx = (*(SfVccAnim **)(obj + 8))->frame[2];
            dir.vy = (*(SfVccAnim **)(obj + 8))->frame[5];
            dir.vz = (*(SfVccAnim **)(obj + 8))->frame[8];
            dir.vy = 0;
        }
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
        seen = TargetViewConeCheck(*(int16_t *)(obj + 2), (SfFixVector3 *)&SfNpcViewOrigin, (SfFixVector3 *)&dir, range, cone, (SfFixVector3 *)eye);
    }
    if (seen) {
        if ((*(SfVccTarget **)(obj + 20))->flags & 2)
            NPCRecordPlayerSighting(obj);
        else
            seen = 0;
    }
    return seen;
}

/* 0x80044968: InterfaceSetSniperDoodads (prototype and demo MAP name). Positions the
   sniper-scope direction sprites from the view angle and pitch, updates
   the zoom bars in scope mode 3, and shows the target-lock, hit-part
   and zoom-factor text strings. */
void InterfaceSetSniperDoodads(int32_t angle, int32_t pitch, int32_t zoom)
{
    typedef struct SfIsdSprite { uint32_t pad_00; int16_t x, y; uint8_t pad_08[36]; } SfIsdSprite;
    typedef struct SfIsdBar { uint8_t pad_00[12]; uint32_t color; uint8_t pad_10[20]; } SfIsdBar;
    typedef struct SfIsdInfo { uint8_t pad_00[52]; uint8_t *runtime; uint8_t pad_38[20]; } SfIsdInfo;
#ifdef SF_PS1_MATCHING
    typedef struct SfIsdView { int16_t x, y; uint16_t width; int16_t height; } SfIsdView;
    extern SfIsdView sfIsdView __asm__("sf_ui_direction_view");
    extern SfIsdSprite *sfIsdFirst __asm__("sf_ui_direction_first");
    extern SfIsdSprite *sfIsdSecond __asm__("sf_ui_direction_second");
    extern SfIsdBar SfSniperZoomBars[8];
    extern int16_t sfIsdGobjHit[] __asm__("gSniperGobjHit");
    extern int32_t sfIsdBonesHit[] __asm__("gSniperBonesHit");
    extern SfIsdInfo *sfIsdInfo[] __asm__("gameObjectsInfo");
    extern uint32_t sfIsdTick[] __asm__("gSystemTick");
    extern char *sfIsdLockMsg[] __asm__("gTargetLockMsg");
    extern char *sfIsdHeadMsg[] __asm__("gHeadMsg");
    extern char *sfIsdWeaponMsg[] __asm__("gWeaponMsg");
    extern char *sfIsdHandMsg[] __asm__("gHandMsg");
    extern char *sfIsdBodyMsg[] __asm__("gBodyMsg");
    extern char *sfIsdLimbMsg[] __asm__("gLimbMsg");
    extern char *sfIsdTargetFmt[] __asm__("gTargetFmt");
    extern char *sfIsdZoomFmt[] __asm__("gZoomFmt");
#define SF_ISD_WIDTH sfIsdView.width
#define SF_ISD_HEIGHT sfIsdView.height
#define SF_ISD_FIRST sfIsdFirst
#define SF_ISD_SECOND sfIsdSecond
#define SF_ISD_BARS SfSniperZoomBars
#define SF_ISD_GOBJ sfIsdGobjHit[0]
#define SF_ISD_BONES sfIsdBonesHit[0]
#define SF_ISD_INFO sfIsdInfo[0]
#define SF_ISD_TICK sfIsdTick[0]
#define SF_ISD_LOCK_MSG sfIsdLockMsg[0]
#define SF_ISD_HEAD_MSG sfIsdHeadMsg[0]
#define SF_ISD_WEAPON_MSG sfIsdWeaponMsg[0]
#define SF_ISD_HAND_MSG sfIsdHandMsg[0]
#define SF_ISD_BODY_MSG sfIsdBodyMsg[0]
#define SF_ISD_LIMB_MSG sfIsdLimbMsg[0]
#define SF_ISD_TARGET_FMT sfIsdTargetFmt[0]
#define SF_ISD_ZOOM_FMT sfIsdZoomFmt[0]
#else
    extern uint32_t SfSniperZoomBars[];
    extern int16_t gSniperGobjHit;
    extern int32_t gSniperBonesHit;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSystemTick[];
    extern char *gTargetLockMsg;
    extern char *gHeadMsg;
    extern char *gWeaponMsg;
    extern char *gHandMsg;
    extern char *gBodyMsg;
    extern char *gLimbMsg;
    extern char *gTargetFmt;
    extern char *gZoomFmt;
#define SF_ISD_WIDTH ((uint16_t)sf_ui_direction_view.width)
#define SF_ISD_HEIGHT sf_ui_direction_view.height
#define SF_ISD_FIRST ((SfIsdSprite *)(void *)sf_ui_direction_first)
#define SF_ISD_SECOND ((SfIsdSprite *)(void *)sf_ui_direction_second)
#define SF_ISD_BARS ((SfIsdBar *)(void *)SfSniperZoomBars)
#define SF_ISD_GOBJ gSniperGobjHit
#define SF_ISD_BONES gSniperBonesHit
#define SF_ISD_INFO ((SfIsdInfo *)(void *)gameObjectsInfo)
#define SF_ISD_TICK gSystemTick[0]
#define SF_ISD_LOCK_MSG gTargetLockMsg
#define SF_ISD_HEAD_MSG gHeadMsg
#define SF_ISD_WEAPON_MSG gWeaponMsg
#define SF_ISD_HAND_MSG gHandMsg
#define SF_ISD_BODY_MSG gBodyMsg
#define SF_ISD_LIMB_MSG gLimbMsg
#define SF_ISD_TARGET_FMT gTargetFmt
#define SF_ISD_ZOOM_FMT gZoomFmt
#endif
    extern int32_t SfInterfaceMode;
    extern int32_t SfSniperLockTick;
    extern uint16_t SfSniperTextId;
    extern uint16_t SfSniperZoom;
    extern uint8_t SfSniperZoomShown;
    extern uint8_t SfSniperLastPart;
    extern uint8_t gSpareTextWindow;
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern int32_t TextIsStringShowing(uint16_t id);
    extern void TextRemoveString(int32_t id);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buf, const char *fmt, ...);
#define SF_ISD_SPRINTF(out, format, a) sprintf(out, format, a)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_ISD_SPRINTF(out, format, a) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), 0, 0, 0)
#endif
    char buf[16];
    int32_t hi, lo, h, step, mid, n, i, y;
    char *msg;
    SfIsdSprite *sp;

    switch (SfInterfaceMode) {
    case 2:
        h = SF_ISD_HEIGHT;
        hi = (int16_t)SF_ISD_WIDTH / 2;
        lo = -(int16_t)SF_ISD_WIDTH / 2;
        break;
    case 3:
        hi = 0;
        lo = -140;
        h = 100;
        break;
    default:
        return;
    }
    step = (hi - lo) * 3 / 10;
    angle *= 60;
    mid = (hi + lo) / 2;
    angle /= 1024;
    angle = -angle;
    sp = SF_ISD_FIRST;
    if (sp != 0) {
        for (i = 0; i < 5; i++) {
            y = i * 30 - 60;
            n = y + angle;
            if (n <= h / 2 && n >= -h / 2) {
                sp[i].y = n;
            } else {
                sp[i].y = -256;
            }
        }
    }
    {
        int32_t t = pitch * 8;
        pitch = t * step;
    }
    pitch /= 4096;
    pitch = -pitch;
    sp = SF_ISD_SECOND;
    for (i = 0; i < 8; i++) {
        n = pitch + i * step + mid;
        if (n > hi) {
            n -= step * 8;
            pitch -= step * 8;
            if (n > hi) {
                sp[i].x = -256;
                continue;
            }
        }
        if (n >= lo) {
            sp[i].x = n;
        } else {
            sp[i].x = -256;
        }
    }
    if (SfInterfaceMode == 3) {
        h = (zoom - 215) * 8;
        h /= 612;
        h = 8 - h;
        for (i = 0; i < 8; i++) {
            SfIsdBar *bar = &SF_ISD_BARS[i];
            if (i < h) {
                bar->color = 0x2840FF40;
            } else {
                bar->color = 0x28106010;
            }
        }
        return;
    }
    if (SF_ISD_GOBJ >= 0 && SF_ISD_INFO[SF_ISD_GOBJ].runtime[34] == 2) {
        if (SfSniperLockTick == -1) {
            SfSniperLockTick = SF_ISD_TICK + 10;
        } else if ((uint32_t)SfSniperLockTick == SF_ISD_TICK) {
            TextAddString(gSpareTextWindow, SF_ISD_LOCK_MSG, 60, 0);
        } else if (SF_ISD_TICK >= (uint32_t)(SfSniperLockTick + 10)) {
            msg = 0;
            if (SF_ISD_BONES & 1) {
                if (SfSniperLastPart != 1) {
                    msg = SF_ISD_HEAD_MSG;
                    SfSniperLastPart = 1;
                }
            } else if (SF_ISD_BONES & 0x8000) {
                if (SfSniperLastPart != 5) {
                    msg = SF_ISD_WEAPON_MSG;
                    SfSniperLastPart = 5;
                }
            } else if (SF_ISD_BONES & 0x104) {
                if (SfSniperLastPart != 3) {
                    msg = SF_ISD_HAND_MSG;
                    SfSniperLastPart = 3;
                }
            } else if (SF_ISD_BONES & 0x6000) {
                if (SfSniperLastPart != 2) {
                    msg = SF_ISD_BODY_MSG;
                    SfSniperLastPart = 2;
                }
            } else if (SfSniperLastPart != 4) {
                msg = SF_ISD_LIMB_MSG;
                SfSniperLastPart = 4;
            }
            if (msg != 0) {
                SF_ISD_SPRINTF(buf, SF_ISD_TARGET_FMT, msg);
                if (TextIsStringShowing(SfSniperTextId)) {
                    TextRemoveString(SfSniperTextId);
                }
                SfSniperTextId = TextAddString(gSpareTextWindow, buf, -1, 0);
            }
            SfSniperLockTick = -2;
        }
    } else {
        if (TextIsStringShowing(SfSniperTextId)) {
            TextRemoveString(SfSniperTextId);
        }
        SfSniperTextId = 0xFFFF;
        SfSniperLockTick = -1;
        SfSniperLastPart = 0;
    }
    if (zoom == SfSniperZoom) {
        if (!SfSniperZoomShown) {
            SfSniperZoomShown = 1;
            h = 0xA6F99 / (zoom * zoom);
            SF_ISD_SPRINTF(buf, SF_ISD_ZOOM_FMT, h);
            TextAddString(gSpareTextWindow, buf, 50, 0);
        }
    } else {
        SfSniperZoom = zoom;
        SfSniperZoomShown = 0;
    }
#undef SF_TIS_TICK
#undef SF_TIS_RECORDS
}
#undef SF_ISD_WIDTH
#undef SF_ISD_HEIGHT
#undef SF_ISD_FIRST
#undef SF_ISD_SECOND
#undef SF_ISD_BARS
#undef SF_ISD_GOBJ
#undef SF_ISD_BONES
#undef SF_ISD_INFO
#undef SF_ISD_TICK
#undef SF_ISD_LOCK_MSG
#undef SF_ISD_HEAD_MSG
#undef SF_ISD_WEAPON_MSG
#undef SF_ISD_HAND_MSG
#undef SF_ISD_BODY_MSG
#undef SF_ISD_LIMB_MSG
#undef SF_ISD_TARGET_FMT
#undef SF_ISD_ZOOM_FMT
#undef SF_ISD_SPRINTF

/* 0x8004C7B0: ParticleStart (prototype MAP name). Spawns every particle of
 * a group from the emitter, direction, life and colour words set up by the
 * ParticleInit* calls. Structure adapted from MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) and re-derived
 * against US retail: retail reads the group flags from gParticleSmokeSize
 * and does not clear bit 0x40 of the sprite packet. gCamera is read through
 * a cast so gcc 2.7 treats it as a scalar load (sched1 may hoist it above
 * the group stores); the empty asm keeps the LineF colour load after the
 * 400 argument, as upstream also needed. */
void ParticleStart(uint8_t *group, int32_t count)
{
    typedef struct SfPsVec { int32_t x, y, z, pad; } SfPsVec;
    typedef struct SfPsDir { int32_t x, y, z; } SfPsDir;
    typedef struct SfPsParticle {
        SfPsVec pos;
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint32_t prim[11];
        uint8_t pad_54[2];
        int16_t size;
        uint8_t pad_58[4];
        int16_t half;
        uint8_t pad_5e[4];
        int16_t spin;
        int16_t drift;
        uint8_t pad_66[2];
    } SfPsParticle;
    typedef struct SfPsGroup {
        uint32_t fade;
        uint32_t flags;
        uint8_t pad_08[22];
        int16_t head;
        uint8_t pad_20[2];
        uint8_t life_half;
        uint8_t pad_23[13];
        uint32_t draw_type;
    } SfPsGroup;
    extern int rand(void);
#ifdef SF_PS1_MATCHING
    extern int32_t SfParticleLife;
    extern uint32_t SfParticleColor;
    extern uint32_t SfParticleColorAux;
    extern int32_t gParticleSmokeSize;
    extern int32_t SfParticleEmitterLineSlope;
    extern int32_t SfParticleEmitterMaskFlag;
    extern int32_t SfParticleAngle0;
    extern int32_t SfParticleAngle1;
    extern int32_t SfParticleAngle2;
    extern int32_t sfPsSpread __asm__("sf_particle_spread_word");
    extern int32_t sfPsShift __asm__("sf_particle_direction_mode");
    extern SfPsVec sfPsOrigin __asm__("SfParticleEmitterOrigin");
    extern SfPsVec sfPsEnd __asm__("SfParticleEmitterEnd");
    extern SfPsVec sfPsMask __asm__("SfParticleEmitterMask");
    extern SfPsDir sfPsDir __asm__("sf_particle_direction");
    extern SfPsParticle sfPsPool[] __asm__("SfParticlePool");
    extern SfCamera *sfPsCamera[] __asm__("gCamera");
    extern uint8_t *sfPsTextures[] __asm__("gMultiTextures");
    extern void sfPsBuildPoly3F(uint32_t *packet, uint32_t color, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayBuildPoly3F");
    extern void sfPsBuildLineF(uint32_t *packet, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfPsBuildLineG(uint32_t *packet, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
#define SF_PS_LIFE SfParticleLife
#define SF_PS_COLOR SfParticleColor
#define SF_PS_FADE SfParticleColorAux
#define SF_PS_FLAGS gParticleSmokeSize
#define SF_PS_SLOPE SfParticleEmitterLineSlope
#define SF_PS_KIND SfParticleEmitterMaskFlag
#define SF_PS_ANGLE0 SfParticleAngle0
#define SF_PS_ANGLE1 SfParticleAngle1
#define SF_PS_ANGLE2 SfParticleAngle2
#define SF_PS_SPREAD sfPsSpread
#define SF_PS_SHIFT sfPsShift
#define SF_PS_ORIGIN sfPsOrigin
#define SF_PS_END sfPsEnd
#define SF_PS_MASK sfPsMask
#define SF_PS_DIR sfPsDir
#define SF_PS_POOL sfPsPool
#define SF_PS_CAMERA (*(SfCamera **)&sfPsCamera)
#define SF_PS_TEXTURE sfPsTextures[5]
#define SF_PS_POLY3F(prim, c, a, b, d) sfPsBuildPoly3F(prim, c, a, b, d)
#define SF_PS_LINEF(prim, c, a, b) sfPsBuildLineF(prim, c, a, b)
#define SF_PS_LINEG(prim, c, a, b, d) sfPsBuildLineG(prim, c, a, b, d)
#define SF_PS_BARRIER() __asm__("" : "=m"(display))
#else
    extern uint8_t *SfHostParticlePool(void);
    extern long gMultiTextures[];
#define SF_PS_WORD(address) ((int32_t)PARTICLE_HOST_WORD(address))
#define SF_PS_HOST_VEC(type, address) (*(type *)(void *)&sf_particle_host_words[((address) - 0x80100000u) / 4u])
#define SF_PS_LIFE SF_PS_WORD(0x801166D0u)
#define SF_PS_COLOR ((uint32_t)SF_PS_WORD(0x801166D4u))
#define SF_PS_FADE ((uint32_t)SF_PS_WORD(0x801166D8u))
#define SF_PS_FLAGS SF_PS_WORD(0x8011697Cu)
#define SF_PS_SLOPE SF_PS_WORD(0x80116710u)
#define SF_PS_KIND SF_PS_WORD(0x80116714u)
#define SF_PS_ANGLE0 SF_PS_WORD(0x80116718u)
#define SF_PS_ANGLE1 SF_PS_WORD(0x8011671Cu)
#define SF_PS_ANGLE2 SF_PS_WORD(0x80116720u)
#define SF_PS_SPREAD SF_PS_WORD(0x80116724u)
#define SF_PS_SHIFT SF_PS_WORD(0x80116728u)
#define SF_PS_ORIGIN SF_PS_HOST_VEC(SfPsVec, 0x8011CE48u)
#define SF_PS_END SF_PS_HOST_VEC(SfPsVec, 0x8011CE58u)
#define SF_PS_MASK SF_PS_HOST_VEC(SfPsVec, 0x8011CE68u)
#define SF_PS_DIR SF_PS_HOST_VEC(SfPsDir, 0x8011CE78u)
#define SF_PS_POOL ((SfPsParticle *)(void *)SfHostParticlePool())
#define SF_PS_CAMERA gCamera
#define SF_PS_TEXTURE ((uint8_t *)&gMultiTextures[5])
#define SF_PS_POLY3F(prim, c, a, b, d) EGSDisplayBuildPoly3F((uint32_t)(uintptr_t)(prim), (int32_t)(c), a, b, d)
#define SF_PS_LINEF(prim, c, a, b) EGSDisplayBuildLineF((uint32_t)(uintptr_t)(prim), (int32_t)(c), a, b)
#define SF_PS_LINEG(prim, c, a, b, d) EGSDisplayBuildLineG((uint32_t)(uintptr_t)(prim), (int32_t)(c), a, b, (int32_t)(d))
#define SF_PS_BARRIER() ((void)0)
#endif
#define g ((SfPsGroup *)group)
    SfAddress display;
    int32_t shift;
    uint32_t *prim;
    int32_t i;
    SfPsParticle *p;
    int16_t size;
    int32_t odd = rand() & 1;
    int32_t n = count;

    i = g->head;
    g->flags = SF_PS_FLAGS;
    g->life_half = SF_PS_LIFE >> 1;
    g->fade = SF_PS_FADE;
    shift = odd + 2;
    CameraGetDisplay(SF_PS_CAMERA, &display);
    while (i >= 0) {
        p = &SF_PS_POOL[i];
        if (SF_PS_KIND == 1) {
            p->pos.x = SF_PS_ORIGIN.x + (SF_PS_MASK.x & rand());
            p->pos.y = SF_PS_ORIGIN.y + (SF_PS_MASK.y & rand());
            p->pos.z = SF_PS_ORIGIN.z + (SF_PS_MASK.z & rand());
        } else if (SF_PS_KIND == 0) {
            p->pos = SF_PS_ORIGIN;
        } else {
            p->pos.x = SF_PS_ORIGIN.x + (rand() & SF_PS_MASK.x) * (SF_PS_END.x - SF_PS_ORIGIN.x) / SF_PS_MASK.x;
            p->pos.y = SF_PS_ORIGIN.y - (SF_PS_MASK.y & rand());
            p->pos.z = SF_PS_ORIGIN.z + (((p->pos.x - SF_PS_ORIGIN.x) * SF_PS_SLOPE) >> 8);
        }
        if (SF_PS_SPREAD != 0) {
            p->vx = SF_PS_DIR.x + ((SF_PS_SPREAD & rand()) << 8) >= 0
                ? (SF_PS_DIR.x + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT)
                : -(-(SF_PS_DIR.x + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT));
            p->vy = (SF_PS_DIR.y + ((SF_PS_SPREAD & rand()) << 8)) << SF_PS_SHIFT;
            p->vz = SF_PS_DIR.z + ((SF_PS_SPREAD & rand()) << 8) >= 0
                ? (SF_PS_DIR.z + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT)
                : -(-(SF_PS_DIR.z + ((SF_PS_SPREAD & rand()) << 8)) >> (12 - SF_PS_SHIFT));
        } else {
            p->vx = SF_PS_DIR.x >> (12 - SF_PS_SHIFT);
            p->vy = SF_PS_DIR.y << SF_PS_SHIFT;
            p->vz = SF_PS_DIR.z >> (12 - SF_PS_SHIFT);
        }
        p->pos.x += p->vx;
        p->pos.y += p->vy >> 12;
        p->pos.z += p->vz;
        p->life = SF_PS_LIFE + (n >> shift);
        n--;
        if (g->draw_type < 2) {
            p->color = SF_PS_COLOR;
            p->spin = rand();
            size = (SF_PS_ANGLE1 & rand()) - (SF_PS_ANGLE1 >> 1) + SF_PS_ANGLE0;
            p->size = size;
            p->half = (size >> 1) + 0x800;
            p->drift = (SF_PS_ANGLE2 & rand()) - (SF_PS_ANGLE2 >> 1);
            prim = p->prim;
            if (g->flags & 0x8000) {
                do {
                    EGSDisplayBuildPoly3FT(prim, SF_PS_COLOR, 400, 0, 400, 0, 400, 0);
                } while (0);
            } else {
                do {
                    SF_PS_POLY3F(prim, SF_PS_COLOR, 400, 400, 400);
                } while (0);
            }
        } else if (g->draw_type == 4) {
            EGSTextureCreateSprite(SF_PS_TEXTURE, (uint8_t *)p->prim, 128, 128, 0, 0);
            p->color = SF_PS_COLOR;
            goto next;
        } else if (g->draw_type == 2) {
            int32_t c = SF_PS_COLOR;
            SF_PS_BARRIER();
            prim = p->prim;
            SF_PS_LINEF(prim, c, 400, 400);
        } else if (g->draw_type == 3) {
            prim = p->prim;
            p->color = SF_PS_COLOR;
            SF_PS_LINEG(prim, 0, 400, 400, SF_PS_COLOR);
        } else {
            goto next;
        }
        do { do { do { do {
            EGSDisplayAddPoly((SfDisplayView *)(uintptr_t)display, prim);
        } while (0); } while (0); } while (0); } while (0);
    next:
        do { do { do { do {
            i = p->next;
        } while (0); } while (0); } while (0); } while (0);
    }
#undef g
#undef SF_PS_LIFE
#undef SF_PS_COLOR
#undef SF_PS_FADE
#undef SF_PS_FLAGS
#undef SF_PS_SLOPE
#undef SF_PS_KIND
#undef SF_PS_ANGLE0
#undef SF_PS_ANGLE1
#undef SF_PS_ANGLE2
#undef SF_PS_SPREAD
#undef SF_PS_SHIFT
#undef SF_PS_ORIGIN
#undef SF_PS_END
#undef SF_PS_MASK
#undef SF_PS_DIR
#undef SF_PS_POOL
#undef SF_PS_CAMERA
#undef SF_PS_TEXTURE
#undef SF_PS_POLY3F
#undef SF_PS_LINEF
#undef SF_PS_LINEG
#undef SF_PS_BARRIER
#ifndef SF_PS1_MATCHING
#undef SF_PS_WORD
#undef SF_PS_HOST_VEC
#endif
}

/* 0x800549DC: ParticleDisplayPolyWorld (prototype MAP name). Draws debris
 * particles as world-space triangles spinning in the XY (mode 3) or ZY
 * (mode 6) plane, freeing a particle when any vertex falls behind the
 * camera. Structure adapted from MrSapps/UnfilteredSyphon (upstream
 * 8950f27, used with the author's permission) and re-derived against US
 * retail, which drops the prototype's per-particle frame counter. The
 * do/while(0) around the colour load keeps it ahead of the mode test. */
void ParticleDisplayPolyWorld(uint8_t *group)
{
    typedef struct SfWorldVertex { int16_t angle; int16_t radius; int16_t offset; } SfWorldVertex;
    typedef struct SfWorldParticle {
        int32_t x, y, z;
        uint8_t pad_0c[20];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint8_t prim[40];
        SfWorldVertex verts[3];
        int16_t angle;
        uint8_t pad_64[4];
    } SfWorldParticle;
    typedef struct SfWorldPoly { uint32_t tag; int32_t depth; uint8_t pad_08[4]; uint32_t rgb; int32_t xy[6]; } SfWorldPoly;
    typedef struct SfWorldVec { int32_t x, y, z, pad; } SfWorldVec;
#ifdef SF_PS1_MATCHING
    extern SfWorldParticle sfWorldPool[] __asm__("SfParticlePool");
#define SF_WORLD_POOL sfWorldPool
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_WORLD_POOL ((SfWorldParticle *)(void *)SfHostParticlePool())
#endif
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t rcos(int32_t angle);
    extern int32_t rsin(int32_t angle);
    SfWorldVec screen;
    SfWorldVec v;
    SfWorldVec w;
    SfWorldParticle *p;
    SfWorldPoly *poly;
    int32_t angle;
    int32_t i;
    int32_t prev;
    uint32_t color;
    int32_t xy2;
    int32_t xy0;
    int32_t xy1;
    int32_t depth;
    int32_t bias;

    prev = 0;
    i = *(int16_t *)(group + 30);
    xy2 = 0x7FFFFFFF;
    while (i >= 0) {
        p = &SF_WORLD_POOL[i];
        angle = p->angle;
        if (p->life > 0) {
            if (p->life < *(uint8_t *)(group + 34))
                p->color -= *(uint32_t *)group;
            do {
                color = p->color;
            } while (0);
            if (*(uint8_t *)(group + 37) == 3) {
                v.x = p->x + ((p->verts[0].radius * rcos(angle + p->verts[0].angle)) >> 12);
                v.y = p->y + ((p->verts[0].radius * rsin(angle + p->verts[0].angle)) >> 12);
                v.z = p->z + p->verts[0].offset;
                EGSDisplayTransformWorldToScreen(&v, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                xy0 = (uint16_t)screen.x - (screen.y << 16);
                v.x = p->x + ((p->verts[1].radius * rcos(angle + p->verts[1].angle)) >> 12);
                v.y = p->y + ((p->verts[1].radius * rsin(angle + p->verts[1].angle)) >> 12);
                v.z = p->z + p->verts[1].offset;
                EGSDisplayTransformWorldToScreen(&v, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                xy1 = (uint16_t)screen.x - (screen.y << 16);
                v.x = p->x + ((p->verts[2].radius * rcos(angle + p->verts[2].angle)) >> 12);
                v.y = p->y + ((p->verts[2].radius * rsin(angle + p->verts[2].angle)) >> 12);
                v.z = p->z + p->verts[2].offset;
                EGSDisplayTransformWorldToScreen(&v, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                prev = i;
                xy2 = (uint16_t)screen.x - (screen.y << 16);
            } else if (*(uint8_t *)(group + 37) == 6) {
                w.z = p->z + ((p->verts[0].radius * rcos(angle + p->verts[0].angle)) >> 12);
                w.y = p->y + ((p->verts[0].radius * rsin(angle + p->verts[0].angle)) >> 12);
                w.x = p->x + p->verts[0].offset;
                EGSDisplayTransformWorldToScreen(&w, (int32_t *)&screen);
                xy0 = (uint16_t)screen.x - (screen.y << 16);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                w.z = p->z + ((p->verts[1].radius * rcos(angle + p->verts[1].angle)) >> 12);
                w.y = p->y + ((p->verts[1].radius * rsin(angle + p->verts[1].angle)) >> 12);
                w.x = p->x + p->verts[1].offset;
                EGSDisplayTransformWorldToScreen(&w, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                    goto done;
                }
                xy1 = (uint16_t)screen.x - (screen.y << 16);
                w.z = p->z + ((p->verts[2].radius * rcos(angle + p->verts[2].angle)) >> 12);
                w.y = p->y + ((p->verts[2].radius * rsin(angle + p->verts[2].angle)) >> 12);
                w.x = p->x + p->verts[2].offset;
                EGSDisplayTransformWorldToScreen(&w, (int32_t *)&screen);
                if (screen.z <= 0) {
                    ParticleFree(group, p, prev, i);
                } else {
                    prev = i;
                    xy2 = (uint16_t)screen.x - (screen.y << 16);
                }
            }
        done:
            if (xy2 != 0x7FFFFFFF) {
                if (*(uint32_t *)(group + 4) & 0x8000) {
                    poly = (SfWorldPoly *)p->prim;
                    if (color & 0xFF000000)
                        poly->rgb = (color & 0xFFFFFF) | 0x24000000;
                    else
                        poly->rgb = color | 0x24000000;
                    if (*(uint32_t *)(group + 4) & 0x200)
                        ((uint8_t *)&poly->rgb)[3] |= 2;
                    poly->xy[0] = xy0;
                    poly->xy[2] = xy1;
                    poly->xy[4] = xy2;
                    depth = (screen.z >> 2) - (screen.z >> 4);
                    depth += (bias = *(int8_t *)(group + 38) - 16);
                    if (depth >= 0)
                        poly->depth = depth;
                    else
                        poly->depth = 0;
                } else {
                    poly = (SfWorldPoly *)p->prim;
                    if (color & 0xFF000000)
                        poly->rgb = (color & 0xFFFFFF) | 0x20000000;
                    else
                        poly->rgb = color | 0x20000000;
                    if (*(uint32_t *)(group + 4) & 0x200)
                        ((uint8_t *)&poly->rgb)[3] |= 2;
                    poly->xy[0] = xy0;
                    poly->xy[1] = xy1;
                    poly->xy[2] = xy2;
                    depth = (screen.z >> 2) - (screen.z >> 4);
                    depth += (bias = *(int8_t *)(group + 38) - 16);
                    if (depth >= 0)
                        poly->depth = depth;
                    else
                        poly->depth = 0;
                }
            }
        }
        i = p->next;
    }
#undef SF_WORLD_POOL
}

/* 0x800540DC: ParticleDisplayPolyFlat4 (prototype MAP name). Draws glows
 * as camera-facing sprites sized by the group's projected height, adding or
 * deleting the sprites when the glow comes into or leaves view. Structure
 * adapted from MrSapps/UnfilteredSyphon (upstream 8950f27, used with the
 * author's permission) and re-derived against US retail, which halves the
 * flicker height, scales it by the camera height word and applies the
 * depth-fog helper sub_800CDBC8 under group flag 0x200000. The inline
 * origin helpers (GNU nested inline functions on the PS1 build) keep gcc 2.7's
 * loop pass from hoisting the origin address. */
void ParticleDisplayPolyFlat4(uint8_t *group)
{
#ifdef SF_PS1_MATCHING
    auto inline int16_t SfGlowOriginX(void) { return POSITION.x - 0xC0; }
    auto inline int16_t SfGlowOriginY(void) { return POSITION.y - 0x78; }
    auto inline int16_t SfGlowScreenY(int32_t y) { y = -y; return y - SfGlowOriginY(); }
#else
#define SfGlowOriginX() ((int16_t)(POSITION.x - 0xC0))
#define SfGlowOriginY() ((int16_t)(POSITION.y - 0x78))
#define SfGlowScreenY(y) ((int16_t)(-(int32_t)(y) - SfGlowOriginY()))
#endif
    typedef struct SfGlowSprite {
        uint32_t tag;
        int16_t x, y;
        uint8_t pad_08[12];
        uint8_t r, g, b;
        uint8_t pad_17[5];
        int16_t w, h;
        uint8_t pad_20[4];
        int32_t depth;
    } SfGlowSprite;
    typedef struct SfGlowParticle {
        int32_t x, y, z;
        uint8_t pad_0c[20];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint8_t prim[58];
        int16_t angle;
        uint8_t pad_64[4];
    } SfGlowParticle;
    typedef struct SfGlowVec { int32_t x, y, z, pad; } SfGlowVec;
    typedef struct SfGlowMatrix { int16_t m[3][3]; int32_t t[3]; } SfGlowMatrix;
#ifdef SF_PS1_MATCHING
    extern SfGlowParticle sfGlowPool[] __asm__("SfParticlePool");
    extern int16_t ***sfGlowCamera[] __asm__("gCamera");
    extern int32_t sfGlowTick[] __asm__("gSystemTick");
#define SF_GLOW_POOL sfGlowPool
#define SF_GLOW_CAMERA sfGlowCamera[0]
#define SF_GLOW_TICK sfGlowTick[0]
#else
    extern uint8_t *SfHostParticlePool(void);
    extern uint32_t gSystemTick[];
#define SF_GLOW_POOL ((SfGlowParticle *)(void *)SfHostParticlePool())
#define SF_GLOW_CAMERA ((int16_t ***)(void *)gCamera)
#define SF_GLOW_TICK ((int32_t)gSystemTick[0])
#endif
#define SF_GLOW_MATRIX (*SF_GLOW_CAMERA[0])
#define SF_GLOW_SPRITE(q) ((SfGlowSprite *)(q)->prim)
    extern int32_t SfParticleGlowPhase;
    extern int32_t SfParticleGlowCount;
    extern int16_t SfCameraHeightAbs;
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern void EGSDisplayTransformWorldToScreen(const void *world, int32_t *screen);
    extern int32_t rcos(int32_t angle);
    extern uint32_t sub_800CDBC8(uint32_t primitive, int32_t depth);
    SfGlowVec screen;
    SfAddress display[2];
    SfGlowVec pos;
    SfGlowVec up;
    SfGlowMatrix m;
    SfAddress display2[6];
    int32_t i;
    int32_t height;
    int32_t infrared;
    int32_t prev;
    int32_t added;
    int32_t scale;
    int32_t top;
    int32_t w;
    int32_t depth;
    int32_t bias;
    int16_t h;
    int32_t dy;
    SfGlowParticle *p;
    SfGlowParticle *q;
    SfGlowParticle *e;
    SfGlowParticle *f;
    SfGlowSprite *sprite;

    CameraGetDisplay((const SfCamera *)SF_GLOW_CAMERA, display);
    i = *(int16_t *)(group + 30);
    height = *(uint8_t *)(group + 35);
    infrared = ((uint8_t *)(uintptr_t)display[0])[6] & 0x10;
    m.m[0][0] = SF_GLOW_MATRIX[0];
    m.m[0][1] = -SF_GLOW_MATRIX[1];
    m.m[0][2] = SF_GLOW_MATRIX[2];
    m.m[1][0] = -SF_GLOW_MATRIX[3];
    m.m[1][1] = SF_GLOW_MATRIX[4];
    m.m[1][2] = -SF_GLOW_MATRIX[5];
    m.m[2][0] = SF_GLOW_MATRIX[6];
    m.m[2][1] = -SF_GLOW_MATRIX[7];
    m.m[2][2] = SF_GLOW_MATRIX[8];
    prev = 0;
    added = 0;
    height *= 16;
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    p = &SF_GLOW_POOL[i];
    pos.x = p->x + ((up.x * height) >> 12);
    pos.y = p->y + ((up.y * height) >> 12);
    pos.z = p->z + ((up.z * height) >> 12);
    EGSDisplayTransformWorldToScreen(&pos, (int32_t *)&screen);
    scale = 0;
    if (screen.z > 0 && (uint32_t)(screen.x + 0xFF) < 0x1FF) {
        scale = screen.y;
        EGSDisplayTransformWorldToScreen(p, (int32_t *)&screen);
        if (screen.y >= scale) {
            scale = 0;
        } else {
            top = scale - screen.y;
            scale = top << 6;
            if (*(int32_t *)group >= 0 && *(int16_t *)(group + 28) == 3)
                scale = top << 7;
            if (scale > 0x7FFF)
                scale = 0x7FFF;
        }
    }
    if (*(uint8_t *)(group + 37) == 0) {
        if (scale != 0) {
            added = 1;
            *(uint8_t *)(group + 37) = 1;
        }
    } else if (scale == 0) {
        CameraGetDisplay((const SfCamera *)SF_GLOW_CAMERA, display2);
        for (i = *(int16_t *)(group + 30); i >= 0; i = e->next) {
            e = &SF_GLOW_POOL[i];
            EGSDisplayDeleteSprite((SfDisplayView *)(uintptr_t)display2[0], (SfDisplaySprite *)e->prim);
        }
        *(uint8_t *)(group + 37) = 0;
        return;
    }
    while (i >= 0) {
        q = &SF_GLOW_POOL[i];
        sprite = SF_GLOW_SPRITE(q);
        if (i != *(int16_t *)(group + 30))
            EGSDisplayTransformWorldToScreen(q, (int32_t *)&screen);
        if (screen.z <= 0) {
            if (*(int16_t *)(group + 32) < 0) {
                ParticleFree(group, q, prev, i);
                goto next;
            }
        } else {
            if (*(int16_t *)(group + 28) == 1) {
                SfParticleGlowCount++;
                SfParticleGlowPhase += (rcos(SF_GLOW_TICK) + 0x2000) >> 6;
                SF_GLOW_SPRITE(q)->w = scale + ((scale * rcos(SfParticleGlowPhase * ((SfParticleGlowCount + 1) & 1))) >> 14);
                h = (scale + ((scale * rcos(SfParticleGlowPhase * ((SfParticleGlowCount + 1) & 3))) >> 15)) >> 1;
                SF_GLOW_SPRITE(q)->h = h;
                h += (h * (4096 - SfCameraHeightAbs)) >> 12;
                SF_GLOW_SPRITE(q)->h = h;
                dy = (h >> 8) - 0x78;
                SF_GLOW_SPRITE(q)->x = screen.x - SfGlowOriginX();
                SF_GLOW_SPRITE(q)->y = -screen.y - dy - POSITION.y;
            } else {
                w = scale;
                if (*(int32_t *)group < 0 && q->angle == 3 && w < 0x4000)
                    w *= 2;
                sprite->x = screen.x - SfGlowOriginX();
                sprite->y = SfGlowScreenY(screen.y);
                sprite->w = w;
                sprite->h = w;
            }
            depth = (screen.z >> 2) - (screen.z >> 4);
            depth += (bias = *(int8_t *)(group + 38) - 16);
            if (depth >= 0)
                sprite->depth = depth;
            else
                sprite->depth = 0;
            do {
                sprite->tag &= 0x7FFFFFFF;
            } while (0);
            if (infrared) {
                sprite->r = 0;
                sprite->g = (uint32_t)(((uint8_t *)&q->color)[2] + ((uint8_t *)&q->color)[1] + ((uint8_t *)&q->color)[0]) >> 2;
                sprite->b = 0;
            } else {
                sprite->r = q->color;
                sprite->g = q->color >> 8;
                sprite->b = ((uint16_t *)&q->color)[1];
            }
            if (*(uint32_t *)(group + 4) & 0x200000)
                sub_800CDBC8((uint32_t)(uintptr_t)sprite, screen.z);
        }
        prev = i;
    next:
        i = q->next;
    }
    if (added) {
        for (i = *(int16_t *)(group + 30); i >= 0; i = f->next) {
            f = &SF_GLOW_POOL[i];
            EGSDisplayAddSprite((SfDisplayView *)(uintptr_t)display[0], (SfDisplaySprite *)f->prim);
        }
    }
#undef SF_GLOW_SPRITE
#undef SF_GLOW_MATRIX
#undef SF_GLOW_TICK
#undef SF_GLOW_CAMERA
#undef SF_GLOW_POOL
#ifndef SF_PS1_MATCHING
#undef SfGlowScreenY
#undef SfGlowOriginY
#undef SfGlowOriginX
#endif
}

/* 0x80050ED8: ParticleHitSnow (prototype MAP name). Spawns a burst of
 * snow flecks and a fading puff at the hit point; class-3 models get the
 * larger burst. Reconstructed from the US retail code (which drops the
 * prototype's floor-height test and parks the first burst 32 units above
 * the hit) with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the
 * author's permission) as orientation. The mask and direction vectors are
 * compiler-generated .rodata copies. */
void *ParticleHitSnow(int32_t id, int32_t *pos, int32_t unused)
{
    typedef struct SfSnowVec { int32_t x, y, z, pad; } SfSnowVec;
    typedef struct SfSnowGroup { uint8_t pad_00[26]; int16_t wind; int16_t floor; uint8_t pad_1e[5]; uint8_t kind; uint8_t pad_24[8]; int32_t update; int32_t draw; } SfSnowGroup;
    extern int32_t gParticleSmokeSize;
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#endif
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    int32_t big = 0;
    SfSnowVec mask = { 7, 7, 7, 0 };
    SfSnowVec dir = { 0, 4096, 0, 0 };
    SfSnowVec *pMask = &mask;
    SfSnowVec *pDir = &dir;
    int32_t speed;
    int32_t count;
    SfSnowGroup *g;

    (void)unused;
    if (id != 666) {
        big = gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 3;
    }
    ParticleInitEmitterPoint((const SfOffset4 *)pos);
    ParticleInitLifeColor(16, 0xA08282);
    gParticleSmokeSize = 0x692;
    speed = big + 3;
    ParticleInitDirection((const SfVector3 *)pDir, 0x1FFF, speed);
    count = big * 8 + 8;
    g = (SfSnowGroup *)ParticlePoolAllocate(count, 0);
    if (g != 0) {
        g->kind = 3;
        g->floor = pos[1] - 32;
        g->wind = -0x1000;
        g->update = 7;
        g->draw = 3;
        ParticleStart((uint8_t *)g, count);
    }
    ParticleInitEmitterMask(pos, (const int32_t *)pMask);
    gParticleSmokeSize = 0x630;
    ParticleInitDirection((const SfVector3 *)pDir, 0x1FFF, speed);
    ParticleInitLifeColorFade(4, 0xFFFFFF);
    g = (SfSnowGroup *)ParticlePoolAllocate(count, 0);
    if (g != 0) {
        g->kind = 3;
        g->update = 7;
        g->floor = 0;
        g->wind = 0;
        g->draw = 3;
        ParticleStart((uint8_t *)g, count);
    }
    return g;
}

/* 0x8006075C: NPCDoAction (prototype MAP name). Per-frame NPC action
 * step: refreshes the shared view origin from the model matrix, runs the
 * NPC action helpers for live, non-tasered NPCs, and ages the two NPC
 * counter bytes. Reconstructed from US retail with MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) as orientation. */
void NPCDoAction(uint8_t *gobj)
{
    typedef struct SfNdaVec { int32_t vx, vy, vz, pad; } SfNdaVec;
    typedef struct SfNdaMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfNdaMatrix;
#ifdef SF_PS1_MATCHING
    extern SfNdaVec sfNdaOrigin[] __asm__("SfNpcViewOrigin");
#define SF_NDA_ORIGIN sfNdaOrigin[0]
    extern int16_t sfNdaTaser[] __asm__("gTaserGobjID");
    extern int32_t sfNdaPathInfo[] __asm__("pathInfo");
#define SF_NDA_TASER sfNdaTaser[0]
#define SF_NDA_PATH_INFO sfNdaPathInfo
#else
    extern int32_t gTaserGobjID;
    extern uint8_t *pathInfo;
#define SF_NDA_TASER ((int16_t)gTaserGobjID)
#define SF_NDA_PATH_INFO ((int32_t *)(void *)&pathInfo)
    extern int32_t *sf_host_npc_view_origin(void);
#define SF_NDA_ORIGIN (*(SfNdaVec *)(void *)sf_host_npc_view_origin())
#endif
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void sub_8005DE18(uint8_t *gobj);
    extern void sub_80062220(uint8_t *gobj);
    extern void sub_80066F90(uint8_t *gobj);
    extern void sub_80058BC0(int32_t id);
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#endif
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, SF_NDA_PATH_INFO);
    SF_NDA_ORIGIN.vx = (*(SfNdaMatrix **)(*(uint8_t **)(gobj + 8) + 12))->t[0];
    SF_NDA_ORIGIN.vy = (*(SfNdaMatrix **)(*(uint8_t **)(gobj + 8) + 12))->t[1];
    SF_NDA_ORIGIN.vz = (*(SfNdaMatrix **)(*(uint8_t **)(gobj + 8) + 12))->t[2];
    SF_NDA_ORIGIN.vy = -SF_NDA_ORIGIN.vy;
    if (npc != 0 && (*(uint32_t *)(npc + 32) & 0x200)) {
        if ((*(int16_t **)(gobj + 24))[4] > 0 && *(int16_t *)(gobj + 2) != SF_NDA_TASER) {
            sub_8005DE18(gobj);
            sub_80062220(gobj);
            if (*(int16_t *)(gobj + 2) != 666
                && gameObjectsModelInfo[gameObjectsInfo[*(int16_t *)(gobj + 2)].definition_00].class_00 == 92) {
                sub_80066F90(gobj);
            }
        }
        if (*(uint32_t *)(npc + 32) & 4) {
            sub_80058BC0(*(int16_t *)(gobj + 2));
        }
        if (npc[79] < 255) {
            npc[79]++;
        }
        if (npc[78] != 0) {
            npc[78]--;
        }
    }
#undef SF_NDA_TASER
#undef SF_NDA_PATH_INFO
#undef SF_NDA_ORIGIN
}

/* 0x80069980: DamageDeathCAS (prototype MAP name). CAS death hook: marks
 * health -1, clears the player's armour and sniper mode, and re-shows the
 * detail model unless the state byte is 1 or 2. Reconstructed from US
 * retail, which drops the prototype's pickup drop, with
 * MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's
 * permission) as orientation. */
void DamageDeathCAS(int16_t id, int32_t action)
{
#ifdef SF_PS1_MATCHING
    extern int32_t sfDdcPlayer[] __asm__("gPlayerOffset");
    extern uint32_t sfDdcSniper[] __asm__("gSniperMode");
#define SF_DDC_PLAYER sfDdcPlayer[0]
#define SF_DDC_SNIPER sfDdcSniper[0]
#else
    extern int32_t gPlayerOffset;
#define SF_DDC_PLAYER gPlayerOffset
#define SF_DDC_SNIPER gSniperMode
#endif
    extern uint32_t sf_lower_sniper_mode_request(uint32_t enabled);
#ifndef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#endif
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    int32_t player = SF_DDC_PLAYER;

    (void)action;
    (*(int16_t **)(gobj + 24))[4] = -1;
    if (id == player) {
        uint32_t sniper = SF_DDC_SNIPER;

        (*(int16_t **)(gobj + 24))[3] = 0;
        if (sniper) {
            sf_lower_sniper_mode_request(0);
        }
    }
    if ((uint32_t)(gobj[34] - 1) >= 2 && ((*(uint8_t **)(gobj + 8))[10] & 8)) {
        EGSAnimShowDetailDef(*(SfAnimDetail **)(gobj + 8));
    }
#undef SF_DDC_PLAYER
#undef SF_DDC_SNIPER
}

/* 0x80086104: TextIsStringShowing (prototype MAP name). True while the
 * handle's serial still owns its text record and the record has not
 * expired. Reconstructed from US retail (no prototype +8 grace ticks) with
 * MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's
 * permission) as orientation. */
int32_t TextIsStringShowing(uint16_t id)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t sfTisTick[] __asm__("gSystemTick");
#define SF_TIS_TICK sfTisTick[0]
#define SF_TIS_RECORDS sf_text_string_records
#else
    extern uint32_t gSystemTick[];
#define SF_TIS_TICK gSystemTick[0]
#define SF_TIS_RECORDS ((uint8_t *)sf_draft_guest_ptr(SF_TEXT_RECORD_BASE))
#endif
    uint8_t *record;
    int32_t showing;

    if (id != 0xFFFF) {
        record = SF_TIS_RECORDS + (uint8_t)id * 28;
        showing = record[21] == (id >> 8);
        if (*(uint32_t *)(record + 8) != (uint32_t)-1) {
            showing &= SF_TIS_TICK < *(uint32_t *)(record + 8);
        }
    } else {
        showing = 0;
    }
    return showing;
#undef SF_TIS_TICK
}

/* 0x80014D6C: SysInit (prototype and demo MAP name). System start-up for
 * a mode: resets the tick, memory and debug state, quiets flagged object
 * timers on mode 3, brings up the devices and MOVIE.OVL on mode 1 or
 * reinitializes the display otherwise, loads INIT.OVL, runs the subsystem
 * initializers and clears the 100-entry system message queue. Retail hands
 * the mode to an INIT.OVL entry point where the prototype posted a
 * message. Reconstructed from US retail with MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) as orientation;
 * the overlay names are compiler-generated .rodata strings. */
void SysInit(uint8_t mode)
{
    typedef struct SfSysInitEntry { int16_t type; uint8_t pad_02[26]; } SfSysInitEntry;
    typedef struct SfSysInitQueue { int32_t count; SfSysInitEntry entries[100]; } SfSysInitQueue;
    typedef struct SfSysInitTimer { uint8_t pad_00[16]; int32_t active; } SfSysInitTimer;
    typedef struct SfSysInitAnim { uint8_t pad_00[32]; SfSysInitTimer *timer; uint8_t pad_24[4]; uint32_t flags; } SfSysInitAnim;
    typedef struct SfSysInitModel { uint8_t pad_00[16]; SfSysInitAnim *anim; } SfSysInitModel;
    typedef struct SfSysInitRuntime { uint8_t pad_00[8]; SfSysInitModel *model; } SfSysInitRuntime;
    typedef struct SfSysInitObject { uint8_t pad_00[52]; SfSysInitRuntime *runtime; uint8_t pad_38[20]; } SfSysInitObject;
#ifdef SF_PS1_MATCHING
    extern uint32_t gSystemTick;
    extern SfSysInitQueue SfSysMessageQueue;
#define SF_SYSI_TICK gSystemTick
#define SF_SYSI_QUEUE SfSysMessageQueue
#define SF_SYSI_OBJECTS ((SfSysInitObject *)gameObjectsInfo)
#else
    extern uint32_t gSystemTick[];
    extern uint8_t SfSysMessageQueue[];
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gLevelGameObjCount;
#define SF_SYSI_TICK gSystemTick[0]
#define SF_SYSI_QUEUE (*(SfSysInitQueue *)(void *)SfSysMessageQueue)
#define SF_SYSI_OBJECTS ((SfSysInitObject *)(void *)gameObjectsInfo)
#endif
    extern int32_t mSystemStateDepth;
    extern uint8_t sf_upstream_heap_boundary[];
    extern uint8_t gLevelReady;
    extern uint8_t SfDemoWindowId;
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    extern int32_t EGSDisplayInit(void);
    extern void EGSDisplayReinitCameras(void);
    extern void PauseTerrainStream(void);
    extern void BreakDraw(void);
    extern int32_t SysLoadOverlay(const char *name, void *base, uint8_t flags);
    extern void SYSCasInit(void);
    extern void SYSCameraInit(void);
    extern void SYSMovementInit(void);
    extern void SYSGameInit(void);
    extern void ShadowInit(void);
    extern void GameSysTableHook(void);
    extern void SfInitOvl_8014D7AC(uint8_t mode);
    extern void TerrainUpdateActivation(int32_t on);
    extern void SysStatePush(int32_t state);
    int32_t i;
    int32_t offset;

    SF_SYSI_TICK = 0;
    EGSDebugInit(0);
    EGSMemInit(0x801FF000);
    EGSDebugInit(0);
    if (mode == 3) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            SfSysInitRuntime *rt = SF_SYSI_OBJECTS[i].runtime;
            SfSysInitAnim *anim = 0;

            if (rt != 0) {
                if (rt->model != 0) {
                    anim = rt->model->anim;
                }
                if (anim != 0 && (anim->flags & 0x400000)) {
                    anim->timer->active = 0;
                }
            }
        }
    }
    if (mode == 1) {
        EGSDeviceGraphicsInit(384, 240, 0);
        EGSDeviceCounterInitSystemClock();
        EGSDeviceCdInit();
        SysLoadTextureCacheOverlay("MOVIE.OVL", 0);
        EGSDeviceControllerInit();
        EGSDisplayInit();
        if (mSystemStateDepth != mode) {
            mSystemStateDepth = mode;
        }
    } else {
        EGSDisplayInit();
        EGSDisplayReinitCameras();
        EGSDeviceRender();
        EGSDeviceRender();
        PauseTerrainStream();
        UnpauseTerrainStream();
        BreakDraw();
    }
    SysLoadOverlay("INIT.OVL", sf_upstream_heap_boundary, 0);
    SYSCasInit();
    SYSCameraInit();
    SYSMovementInit();
    SYSGameInit();
    ShadowInit();
    for (offset = 99 * 28; offset >= 0; offset -= 28) {
        *(int16_t *)((uint8_t *)SF_SYSI_QUEUE.entries + offset) = 0;
    }
    SF_SYSI_QUEUE.count = 0;
    GameSysTableHook();
    gLevelReady = 0;
    SfInitOvl_8014D7AC(mode);
    if (mode != 1) {
        TerrainUpdateActivation(1);
    } else {
        SysStatePush(4);
    }
    SfDemoWindowId = 255;
#undef SF_SYSI_TICK
#undef SF_SYSI_QUEUE
#undef SF_SYSI_OBJECTS
}

/* 0x80017778: LevelDoRestart (prototype and demo MAP name: the slot before LevelZoom2 in both maps). Stops XA, runs the restart hook and halts in mode 3. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void LevelDoRestart(void)
{
    extern void SysStopXA(void);
    extern int32_t SysHalt(uint8_t mode);
    extern void sub_8003B030(void);

    SysStopXA();
    sub_8003B030();
    SysHalt(3);
}

/* 0x80027DF8: PlayerRollSndCASAnimCB (demo MAP name only: the slot between PlayerFailMission and SYSCasInit). Requests CAS action 13 for the player while sniper mode is active. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PlayerRollSndCASAnimCB(void)
{
    extern uint32_t gSniperMode;
    extern int32_t gPlayerOffset;
    extern void CASRequestAction(int32_t id, int32_t action);

    if (gSniperMode != 0) {
        CASRequestAction(gPlayerOffset, 13);
    }
}

/* 0x8003FDD0: InterfaceWeaponDisplayUpdate (prototype MAP name). Rebuilds the weapon rounds string for the current weapon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InterfaceWeaponDisplayUpdate(void)
{
    extern uint16_t SfWeaponRoundsStringId;
    extern int32_t gCurrentWeapon[];
    extern uint16_t WeaponMakeRoundsString(uint16_t previous, int32_t weapon);

    SfWeaponRoundsStringId = WeaponMakeRoundsString(SfWeaponRoundsStringId, gCurrentWeapon[0]);
}

/* 0x8005EE00: NPCFindGobjIDForGenerator (prototype and demo MAP name, placed by order after the NPCIQEveryFrame slot; the retail neighbourhood is merged, so the binding is probable rather than certain). Steps a 5-slot round-robin cursor and returns the id of the first generator object whose 0x200 flag is clear, or -1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t NPCFindGobjIDForGenerator(void)
{
#ifdef SF_PS1_MATCHING
    extern SfLevelObjectRecord76 *sfGeneratorObjects[] __asm__("gameObjectsInfo");
#define SF_GENERATOR_OBJECTS sfGeneratorObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_GENERATOR_OBJECTS gameObjectsInfo
#endif
    extern int16_t SfHalf_801168C4;
    extern int16_t SfHalf_80116A92;
    uint8_t *object;
    int32_t i;

    for (i = 0; i < 5; i++) {
        if (++SfHalf_80116A92 >= 5) {
            SfHalf_80116A92 = 0;
        }
        object = *(uint8_t **)((uint8_t *)&SF_GENERATOR_OBJECTS[SfHalf_801168C4 + SfHalf_80116A92] + 52);
        if ((*(uint32_t *)(*(uint8_t **)(object + 28) + 32) & 0x200) == 0) {
            return *(int16_t *)(object + 2);
        }
    }
    return -1;
}

/* 0x8006C9A0: SysSoundIsThisRightQuip (demo MAP name only; same 52-byte size and slot after iSndGetLevelQuip). Tests whether the level quip lookup returns the expected id. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SysSoundIsThisRightQuip(int32_t a, int32_t expected, int32_t b)
{
    extern int32_t sub_8006C874(int32_t a, int32_t b);

    return sub_8006C874(a, b) == expected;
}

/* 0x80084B58: iTextRemoveWindow (prototype and demo MAP name). Deletes every string attached to one of the first six text windows, or clears its active bit when it has none. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t iTextRemoveWindow(uint32_t *window)
{
    extern uint8_t SfTextWindows[];
    extern void sub_80086050(SfAddress text);
    typedef struct SfTextNode {
        SfAddress text;
        uint32_t unknown_04;
        struct SfTextNode *next;
    } SfTextNode;
    SfTextNode *node;

    if (window >= (uint32_t *)(SfTextWindows + 120)) {
        return 0;
    }
    if (window[4] != 0) {
        node = (SfTextNode *)(uintptr_t)window[4];
        while (node != 0) {
            sub_80086050(node->text);
            node = node->next;
        }
    } else {
        window[0] &= ~1;
    }
    return 1;
}

/* 0x80086018: TextRemoveString (prototype and demo MAP name). Deletes a text string by handle and refreshes the text state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextRemoveString(int32_t id)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern void sub_80086050(SfAddress text);
    extern void sub_800834D8(void);
    SfAddress text;

    text = SfTextLookupStringHandle(id);
    if (text != 0) {
        sub_80086050(text);
        sub_800834D8();
    }
}

/* 0x80086208: TextMoveString (prototype and demo MAP name: the slot between TextStringMakeNoise and TextSetStringJustification). Moves a text string by handle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextMoveString(int32_t id, int32_t a, int32_t b)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern void sub_80083750(SfAddress text, int32_t a, int32_t b);
    SfAddress text;

    text = SfTextLookupStringHandle(id);
    if (text != 0) {
        sub_80083750(text, a, b);
    }
}

/* 0x80086254: TextSetStringJustification (prototype and demo MAP name). Sets the left, centre or default justification bits of a text string and refreshes it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextSetStringJustification(int32_t id, int32_t mode)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern void sub_800835C8(uint8_t *text);
    uint8_t *text;

    text = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(id);
    if (text == 0) {
        return;
    }
    if (mode == 0) {
        text[20] = (text[20] | 0x08) & 0xBF;
    } else if (mode == 1) {
        text[20] = (text[20] | 0x40) & 0xF7;
    } else {
        text[20] &= 0xB7;
    }
    sub_800835C8(text);
}

/* 0x80094820: Shadow pool helper with no MAP symbol (the prototype ShadowInit covers this span). Deletes the four display polys of a shadow packet. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void sub_80094820(SfShadowPacket *packet)
{
    int32_t i;
    uint32_t *poly;

    i = 0;
    poly = (uint32_t *)packet;
    for (; i < 4; i++) {
        if (poly[0] != 0) {
            EGSDisplayDeletePoly(*(SfDisplayView **)gCamera, poly);
        }
        poly += 12;
    }
}

/* 0x800CA718: EGSDisplayFadeFull (prototype and demo MAP name; the demo map gives the same 56-byte size after DoFadeCallback). Sets the full fade level and applies it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void EGSDisplayFadeFull(void)
{
    extern void sub_800CA618(void);

    SfHalf_801164D8 = 1;
    SfHalf_801164DA = 255;
    sub_800CA618();
    sub_800CA6EC();
}

/* 0x800CCB40: EGSDisplayReinitCameras (prototype and demo MAP name). Resets the camera, display-list, flash, point-source and fade state, clears the 12 display interrupts and reinitializes the damage and image tables. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void EGSDisplayReinitCameras(void)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t sfReinitTexAnim __asm__("gTextureAnimationList");
    extern uint32_t sfReinitFlashlight __asm__("gFlashlightList");
    extern uint32_t sfReinitPointSource __asm__("gPointSourceList");
#else
#define sfReinitTexAnim gTextureAnimationList[0]
#define sfReinitFlashlight gFlashlightList[0]
#define sfReinitPointSource gPointSourceList[0]
#endif
    extern uint32_t SfWord_80116468;
    extern uint8_t SfByte_8011646C;
    extern uint8_t SfByte_8011646D;
    extern int16_t SfHalf_801165CA[];
    extern void InitGabeDamage(void);
    extern void InitImages(void);
    extern void InitDamagePolys(void);
    int32_t i;

    gCameraID = 0;
    gHMDVertTriplets = 0;
    gDisplayInterruptList = 0;
    sfReinitTexAnim = 0;
    sfReinitFlashlight = 0;
    SfWord_80116468 = 0;
    SfByte_8011646C = 1;
    gFlashEffect = 0;
    sfReinitPointSource = 0;
    gScrimModel = 0;
    SfByte_8011646D = 0;
    gFrameRate = 0;
    SfHalf_801164D8 = 0;
    SfHalf_801164DA = 0;
    SfPendingDisplayCallback = 0;
    for (i = 132; i >= 0; i -= 12) {
        *(uint32_t *)((uint8_t *)gDisplayInterruptArray + i) = 0;
    }
    gPointSourceCount = 0;
    *(int16_t *)(gCameraAnim.unknown_00 + 20) = 0;
    gCameraAnim.model_28 = 0;
    SfHalf_801165CA[0] = -1;
    InitGabeDamage();
    InitImages();
    InitDamagePolys();
}

/* 0x800164AC: SysPlayMovieCB (prototype and demo MAP name). Movie start callback: stops pad vibration, reserves the movie heap from gMovieInfo, pushes the movie system state when not already streaming, switches to the movie resolution and adds the movie display. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SysPlayMovieCB(void)
{
    extern int16_t gMovieInfo[];
    extern uint8_t sf_upstream_heap_boundary[];
    extern void EGSDeviceControllerVibrate(int32_t port, int32_t small, int32_t large);
    extern void SysStatePush(int32_t state);
    extern void sub_800CA618(void);
#ifdef SF_PS1_MATCHING
    extern int32_t sfMovieState __asm__("sf_stream_system_state");
    extern uint32_t *sfMovieCamera[] __asm__("gCamera");
    extern uint8_t sfMovieStatus[] __asm__("SfMovieStatus");
    extern uint32_t sfAddMovie(uint32_t display, int32_t mode) __asm__("EGSDisplayAddMovie");
#define SF_MOVIE_HEAP_SIZE (*(int32_t *)&gMovieInfo[10])
#define SF_MOVIE_DISPLAY (*sfMovieCamera[0])
#else
    extern uint8_t SfMovieStatus;
    extern uint32_t EGSDisplayAddMovie(uint32_t display);
#define sfMovieState ((int32_t)sf_stream_system_state[0])
#define SF_MOVIE_HEAP_SIZE ((int32_t)((uint32_t)(uint16_t)gMovieInfo[10] | ((uint32_t)(uint16_t)gMovieInfo[11] << 16)))
#define SF_MOVIE_DISPLAY (*(uint32_t *)(void *)gCamera)
#define sfMovieStatus (&SfMovieStatus)
#define sfAddMovie(display, mode) EGSDisplayAddMovie(display)
#endif

    EGSDeviceControllerVibrate(2, 0, 0);
    EGSDisplayMovieMalloc(sf_upstream_heap_boundary, SF_MOVIE_HEAP_SIZE + 0x11000);
    if (sfMovieState != 4) {
        SysStatePush(3);
        SysSetMusicExciteLevel(1);
    }
    sfMovieStatus[0] = 1;
    sub_800CA618();
    EGSDeviceGraphicsSetResolution(gMovieInfo[0], gMovieInfo[1]);
    sub_800CA750();
    sfAddMovie(SF_MOVIE_DISPLAY, 1);
    PrepareMovieSound();
}

/* 0x8001B040: CameraUpdateBeforeDisplay (prototype and demo MAP name). Restores the saved matrix and projection of both cameras, then refreshes each active camera. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t CameraUpdateBeforeDisplay(void)
{
    extern uint32_t gCameraOriginalMatrices[16];
    extern int32_t gCameraOriginalProjections[2];
    extern void sub_80019954(SfAddress camera);
    int32_t i;

    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0) {
            EGSFrameSetMatrix(**(SfFrame ***)(uintptr_t)gCameraList[i], 0,
                              (SfMatrix32 *)&gCameraOriginalMatrices[i * 8]);
            *(int16_t *)(*(uint8_t **)(uintptr_t)gCameraList[i] + 4) = gCameraOriginalProjections[i];
        }
    }
    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0)
            sub_80019954(gCameraList[i]);
    }
    return 1;
}

/* 0x8002FA48: SniperSetMode (prototype and demo MAP name). Enters scope mode 2 for the sniper weapons (12, 13, 18) when the player is not in state 8, otherwise mode 1 (mode 0 for weapons 19 and 20); clears the mode when switched off. Returns whether sniper mode is active. The retail body adds a call to sub_80082E40 on the scope path. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t SniperSetMode(uint8_t on)
{
    extern int32_t gCurrentWeapon[];
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfSniperPlayer[] __asm__("gObjPlayer");
#else
#define sfSniperPlayer (&gObjPlayer)
#endif
    extern void sub_80082E40(void);
    extern void sub_8002F5D8(int32_t mode);
    extern void sub_8002F804(void);
    int32_t mode;

    if (on == 1) {
        if ((gCurrentWeapon[0] == 12 || gCurrentWeapon[0] == 13 || gCurrentWeapon[0] == 18)
            && *(*(uint8_t **)(sfSniperPlayer[0] + 16) + 8) != 8) {
            sub_80082E40();
            mode = 2;
        } else {
            mode = 1;
            if (gCurrentWeapon[0] == 19 || gCurrentWeapon[0] == 20)
                mode = 0;
        }
        sub_8002F5D8(mode);
    } else {
        sub_8002F804();
    }
    return gSniperMode != 0;
}

/* 0x80058FC0: npcRequestKneel (prototype and demo MAP name). Requests CAS action 10 (kneel) for an NPC that is idle, not already kneeling, not of model type 92 and allowed to move; returns 1 when requested. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t npcRequestKneel(uint8_t *gobj)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfKneelObjs __asm__("gameObjectsInfo");
    extern uint8_t *sfKneelModels __asm__("gameObjectsModelInfo");
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
#define sfKneelObjs ((uint8_t *)gameObjectsInfo)
#define sfKneelModels ((uint8_t *)gameObjectsModelInfo)
#endif
    extern uint8_t SfByte_8011691C;
    extern void CASRequestAction(int32_t id, int32_t action);
    uint8_t *state = *(uint8_t **)(gobj + 16);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t result = 0;

    if (!(*(uint32_t *)state & 0x80) && npc[83] == 0 && npc[65] == 0 && state[8] != 2 &&
        npc[71] >= 11 &&
        (*(int16_t *)(gobj + 2) == 666 ||
         *(int16_t *)(sfKneelModels + *(int32_t *)(sfKneelObjs + *(int16_t *)(gobj + 2) * 76) * 20) != 92) &&
        SfByte_8011691C == 0 && !(*(uint32_t *)(npc + 32) & 0x10000) &&
        **(int16_t **)(gobj + 20) >= 0) {
        CASRequestAction(*(int16_t *)(gobj + 2), 10);
        result = 1;
        npc[83] = 100;
        *(uint32_t *)(npc + 32) |= 0x10000;
    }
    return result;
}

/* 0x8005A17C: npcSetLevelAlert (prototype and demo MAP name). Walks npcList with the getNPCIndex cursor, makes every conscious NPC record a player sighting at awareness level 1, then raises gNPCLevelAlertFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void npcSetLevelAlert(void)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t sfLvlAlertObjs[] __asm__("gameObjectsInfo");
#define SF_LVL_ALERT_OBJS (*(uint8_t **)sfLvlAlertObjs)
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_LVL_ALERT_OBJS ((uint8_t *)gameObjectsInfo)
#endif
    extern uint8_t gNPCLevelAlertFlag;
    extern int32_t npcList[];
    extern int16_t getNPCIndex;
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    int32_t idx;
    int32_t i;
    uint8_t *gobj;
    uint8_t *npc;

    getNPCIndex = 0;
    idx = -1;
    for (i = getNPCIndex; i < 6; i++) {
        idx = npcList[i];
        if (idx >= 0) {
            getNPCIndex = i + 1;
            break;
        }
    }
    while (idx >= 0) {
        gobj = *(uint8_t **)(SF_LVL_ALERT_OBJS + idx * 76 + 52);
        npc = *(uint8_t **)(gobj + 28);
        if (npc != 0 && npc[72] == 0) {
            NPCRecordPlayerSighting(gobj);
            NPCSetAwarenessLevel(gobj, 1, 0, 1);
        }
        idx = -1;
        for (i = getNPCIndex; i < 6; i++) {
            idx = npcList[i];
            if (idx >= 0) {
                getNPCIndex = i + 1;
                break;
            }
        }
    }
    gNPCLevelAlertFlag = 1;
}

/* 0x8005C470: NPCWalkToPoint (prototype and demo MAP name). On the first step converts the current path point delta into an action and marks the NPC as walking; otherwise resumes path navigation unless it is already moving. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCWalkToPoint(uint8_t *gobj)
{
    extern uint8_t *pathInfo;
    extern int16_t pointActionMoveMode;
    extern void NPCNavigateActionPath(uint8_t *obj);
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    int32_t delta[3];

    if (*(int16_t *)(npc + 48) == 32766) {
        delta[0] = *(int16_t *)(pathInfo + npc[67] * 12 + 0);
        delta[1] = *(int16_t *)(pathInfo + npc[67] * 12 + 2);
        delta[2] = *(int16_t *)(pathInfo + npc[67] * 12 + 4);
        NPCPathDeltaToAction((uint32_t)(uintptr_t)pathInfo, (uint32_t)(uintptr_t)gobj,
                             (uint32_t)(uintptr_t)delta, (uint32_t)(uintptr_t)npc);
        *(int16_t *)(npc + 48) = 32767;
        {
            uint32_t flags = *(uint32_t *)(npc + 32);
            pointActionMoveMode = 5;
            *(uint32_t *)(npc + 32) = flags | 0x1000;
        }
    } else if (!(*(uint32_t *)(npc + 32) & 0x1000)) {
        npc[70] = 6;
        NPCNavigateActionPath(gobj);
    }
}

/* 0x8006E150: CollisionGobjInit (prototype and demo MAP name). Performs the basic collision setup, allocates and clears the 68-byte collision record and applies the requested mode; returns 0 on failure. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t CollisionGobjInit(uint8_t *gobj, int32_t mode)
{
    extern int32_t CollisionGobjBasicInit(uint8_t *gobj, int32_t mode, int32_t min_x, int32_t max_x, int32_t min_y, int32_t max_y);
    extern int32_t CollisionGobjSetMode(uint8_t *gobj, int32_t *mode);
    uint8_t *obj;
    uint8_t *col;

    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0) {
        return 0;
    }
    CollisionGobjBasicInit(gobj, (int32_t)0x80000001, -1, -1, -1, -1);
    obj = *(uint8_t **)(gobj + 12);
    col = EGSMemMalloc(68);
    *(uint8_t **)(obj + 416) = col;
    if (col == 0) {
        return 0;
    }
    *(int32_t *)(*(uint8_t **)(obj + 416) + 8) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 12) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 16) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 20) = 0;
    (*(uint8_t **)(obj + 416))[28] = 1;
    (*(uint8_t **)(obj + 416))[29] = 0;
    (*(uint8_t **)(obj + 416))[30] = 0;
    (*(uint8_t **)(obj + 416))[31] = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 36) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 40) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 44) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 52) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 56) = 0;
    *(int32_t *)(*(uint8_t **)(obj + 416) + 60) = 0;
    (*(uint8_t **)(obj + 416))[64] = 0;
    CollisionGobjSetMode(gobj, (int32_t *)(uintptr_t)mode);
    return 1;
}

/* 0x8008C928: PickupObjectAddUseMsgs (prototype and demo MAP name). Adds the item and category use messages for a pickup and registers its ammunition count from gWeaponInfo. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PickupObjectAddUseMsgs(uint8_t *obj, uint32_t id)
{
    struct SfPkWeaponInfo {
        uint8_t pad0[9];
        uint8_t perClip;
        uint8_t single;
        uint8_t pad1;
        uint32_t flags;
        uint8_t pad2[8];
        int16_t useMsg;
        uint8_t pad3[6];
    };
#ifdef SF_PS1_MATCHING
    extern struct SfPkWeaponInfo sfPkWeapon[] __asm__("gWeaponInfo");
#else
    extern uint8_t gWeaponInfo[];
#define sfPkWeapon ((struct SfPkWeaponInfo *)gWeaponInfo)
#endif
    extern int16_t SfHalf_80116384[];
    extern void sub_8008CC68(int32_t slot, int32_t category, int32_t item, uint32_t amount, int32_t flags);
    int16_t ids[2];
    int32_t count;

    PickupSetDataIDs(id & 0xff, (uint16_t *)&ids[0], (uint16_t *)&ids[1]);
    count = 0;
    if (ids[1] != 0) {
        PickupAddUseMsg(*(int16_t *)(obj + 2), sfPkWeapon[ids[1]].useMsg);
        if (ids[1] != 19 && ids[1] != 20 && ids[1] != 16) {
            count = sfPkWeapon[ids[1]].perClip * ((sfPkWeapon[ids[1]].flags & 7) + 1);
        } else {
            count = sfPkWeapon[ids[1]].single;
        }
    }
    if (ids[0] != 0) {
        PickupAddUseMsg(*(int16_t *)(obj + 2), SfHalf_80116384[ids[0]]);
    }
    sub_8008CC68(*(int16_t *)(obj + 2), ids[0], ids[1], count, 1);
}

/* 0x80091C14: ObjectDetonateBomb (prototype and demo MAP name). Spawns the explosion at the bomb position, removes the bomb from the interface and use messages, zeroes its timer and shows its detail model. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ObjectDetonateBomb(uint8_t *gobj)
{
    extern void sub_8004FBA0(int32_t owner, int32_t *position, int32_t radius, uint32_t color,
                             int32_t a4, int32_t a5, int32_t a6);
    extern void InterfaceDeleteBomb(void);
    int32_t position[3];

    position[0] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 20);
    position[1] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 24);
    position[2] = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 28);
    position[1] = -position[1];
    sub_8004FBA0(-1, position, 5120, 0x203C5A14, 100, 0, 100);
    InterfaceDeleteBomb();
    PickupRemoveUseMsg(*(int16_t *)(gobj + 2));
    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0)
        *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = 0;
    if (*(*(uint8_t **)(gobj + 8) + 10) & 8)
        EGSAnimShowDetailDef(*(SfAnimDetail **)(gobj + 8));
}

/* 0x8008BD14: PickupInitData (prototype and demo MAP name). Clears the two use-message slots, the four pickup slots and the 27-entry key table, zeroes the pickup counters, resyncs the long-text tick with gExeTick and clears the locked-string, use-string, key, switch, bomb, level-object and computer callbacks. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PickupInitData(void)
{
    struct SfPickupSlot6 {
        uint16_t id;
        int16_t a;
        int16_t b;
    };
    struct SfPickupSlot8 {
        int16_t id;
        uint8_t a;
        uint8_t b;
        int16_t c;
        int16_t d;
    };
    extern uint16_t SfHalf_80121764[];
    extern uint8_t SfByte_8012179C[];
    extern int32_t SfWord_8011683C;
    extern int32_t SfWord_80116840;
    extern uint32_t SfWord_80116B2C;
    extern uint32_t SfWord_80116B20;
    extern uint16_t SfHalf_80116834;
    extern uint8_t SfByte_80116838;
    extern uint8_t SfByte_80116844;
    extern uint8_t SfByte_80116848;
    extern uint8_t SfByte_80116960;
#ifdef SF_PS1_MATCHING
    extern struct SfPickupSlot6 sfPickupSlots6[] __asm__("SfHalf_80121758");
    extern struct SfPickupSlot8 sfPickupSlots8[] __asm__("SfHalf_80121738");
    extern uint32_t sfPickupExeTick __asm__("gExeTick");
    extern uint32_t sfPickupLongTextTick __asm__("gNextTickAllowMsgLongText");
#else
    extern uint32_t gExeTick;
#define sfPickupSlots6 ((struct SfPickupSlot6 *)sf_draft_guest_ptr(0x80121758u))
#define sfPickupSlots8 ((struct SfPickupSlot8 *)sf_draft_guest_ptr(0x80121738u))
#define sfPickupExeTick gExeTick
#define sfPickupLongTextTick gNextTickAllowMsgLongText
#endif
    int32_t i;

    for (i = 0; i < 2; i++) {
        sfPickupSlots6[i].id = 0xFFFF;
        sfPickupSlots6[i].b = -1;
        sfPickupSlots6[i].a = -1;
    }
    for (i = 0; i < 4; i++) {
        sfPickupSlots8[i].id = -1;
        sfPickupSlots8[i].a = 0;
        sfPickupSlots8[i].b = 0;
        sfPickupSlots8[i].c = 0;
        sfPickupSlots8[i].d = 0;
    }
    SfWord_8011683C = 0;
    SfWord_80116840 = 0;
    SfWord_80116B2C = 0;
    SfWord_80116B20 = 0;
    sfPickupLongTextTick = sfPickupExeTick;
    for (i = 0; i < 27; i++) {
        SfHalf_80121764[i] = 0xFFFF;
        SfByte_8012179C[i] = 0;
    }
    SfHalf_80116834 = 0xFFFF;
    SfByte_80116838 = 0;
    SfByte_80116844 = 0;
    SfByte_80116848 = 0;
    SfByte_80116960 = 0;
    SetLockedStringCallback(0);
    SetUseStringCallback(0);
    PickupSetKeyCallback(0);
    UseSetSwitchCallback(0);
    UseSetBombCallback(0);
    UseSetLevSpecObjCallback(0);
    UseSetComputerCallback(0);
}

/* 0x80045E24: WeaponSelect (prototype and demo MAP name). For the player, weapons 28 and 27 step to the previous or next weapon (skipping empty ones unless quiet), the choice becomes gCurrentWeapon and, unless quiet, the weapon is reloaded and CAS action 37 requested; the first selecting object is latched. The weapon is then stored in the object record. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t quiet)
{
    struct SfSelWeaponInfo {
        uint8_t pad0[9];
        uint8_t perClip;
        uint8_t pad1[22];
    };
#ifdef SF_PS1_MATCHING
    extern struct SfSelWeaponInfo sfSelWeapon[] __asm__("gWeaponInfo");
    extern uint16_t sfSelWeaponState[][2] __asm__("gWeaponState");
    extern int32_t sfSelCurWeapon __asm__("gCurrentWeapon");
    extern uint8_t *sfSelPlayer[] __asm__("gObjPlayer");
    extern uint8_t *sfSelObjs[] __asm__("gameObjectsInfo");
#define SF_SEL_OBJS (sfSelObjs[0])
#else
    extern uint8_t gWeaponInfo[];
    extern uint16_t gWeaponState[][2];
    extern int32_t gCurrentWeapon[];
    extern uint8_t *gObjPlayer;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define sfSelWeapon ((struct SfSelWeaponInfo *)(void *)gWeaponInfo)
#define sfSelWeaponState gWeaponState
#define sfSelCurWeapon (gCurrentWeapon[0])
#define sfSelPlayer (&gObjPlayer)
#define SF_SEL_OBJS ((uint8_t *)gameObjectsInfo)
#endif
    extern uint8_t *SfWord_8012B8A0[];
    extern void sub_80040294(void);
    extern int32_t WeaponGetPreviousID(int32_t weapon);
    extern int32_t WeaponGetNextID(int32_t weapon);
    extern int32_t WeaponReload(int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);

    if (gobj == sfSelPlayer[0]) {
        if (weapon == 28) {
            weapon = WeaponGetPreviousID(sfSelCurWeapon);
            sfSelCurWeapon = weapon;
        } else if (weapon == 27) {
            int32_t next = WeaponGetNextID(sfSelCurWeapon);

            if (!quiet) {
                while (sfSelWeapon[next].perClip == 0 ||
                       (sfSelWeaponState[next][1] == 0 && sfSelWeaponState[next][0] == 0)) {
                    next = WeaponGetNextID(next);
                }
            }
            sfSelCurWeapon = next;
            weapon = next;
        } else {
            sfSelCurWeapon = weapon;
        }
        if (!quiet) {
            sub_80040294();
            WeaponReload(weapon);
            CASRequestAction(*(int16_t *)(gobj + 2), 37);
        }
        if (SfWord_8012B8A0[0] == (uint8_t *)-1) {
            SfWord_8012B8A0[0] = gobj;
        }
    }
    *(SF_SEL_OBJS + *(int16_t *)(gobj + 2) * 76 + 36) = weapon;
}

/* 0x80085EB0: TextAddMarker (prototype and demo MAP name). Refuses a marker that is already shown (asserting fewer than five markers), adds the string, links it into the marker list, flags it as a marker and tints it grey. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint16_t TextAddMarker(uint16_t marker, char *str, int32_t ticks, void *sprites)
{
    extern const char SfTextSourceFile[12];
    extern uint32_t SfWord_801160D8;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfMarkerList[] __asm__("SfTextMarkerListAddr");
#else
#define sfMarkerList (&SfWord_801160D8)
#endif
    extern uint32_t sub_8008507C(uint8_t *window, char *str, int32_t ticks, void *sprites, int16_t *x, int16_t *y);
    extern void sub_800834D8(void);
    extern void sub_800835C8(uint8_t *string);
    uint32_t *node;
    uint8_t *s;
    int16_t x;
    int16_t y;
    uint16_t id;

    x = 0;
    y = 300;
    for (node = (uint32_t *)(uintptr_t)SfWord_801160D8; node != 0; node = (uint32_t *)(uintptr_t)node[2]) {
        s = (uint8_t *)(uintptr_t)node[0];
        if (s[20] & 2) {
            if (*(uint16_t *)(s + 22) == marker) {
                return 0xFFFF;
            }
            x++;
        }
    }
    if (x >= 5) {
        sf_ui_assert(1, 0, SfTextSourceFile, 2087);
    }
    x = 0;
    id = sub_8008507C(0, str, ticks, sprites, &x, &y);
    if (id != 0xFFFF) {
        s = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(id);
        sub_800834D8();
        EGSListAdd(sfMarkerList, (uint32_t)(uintptr_t)s);
        s[20] = (s[20] & 0x7F) | 2;
        sub_800835C8(s);
        *(uint16_t *)(s + 22) = marker;
        s[16] = 224;
        s[17] = 224;
        s[18] = 224;
    }
    return id;
}

/* 0x80017530: LevelMissionCtrMsg (prototype and demo MAP name). Opens the centred mission-message window, adds the string at full intensity with the typing noise and returns the display time. Retail takes the time from the caller instead of deriving it from the string length. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t LevelMissionCtrMsg(char *msg, int32_t ticks)
{
    extern uint8_t TextAddWindow(int16_t x, int16_t y, int16_t width, int16_t height);
    extern void TextSetWindowJustification(uint32_t index, int32_t justification);
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b);
    uint8_t window;
    uint16_t id;

    window = TextAddWindow(-140, -6, 280, 25);
    TextSetWindowJustification(window, 0);
    id = TextAddString(window, msg, ticks, 0);
    TextSetStringIntensity(id, 255, 255, 255);
    TextStringMakeNoise(id, 1);
    return ticks;
}

/* 0x800175C8: Static callback inside the demo MAP span of LevelMissionCtrMsg (no MAP symbol). Requeues itself while XA audio plays; then stops the song on level 19 and calls sub_8001748C(0) (LevelDoEOLMovie by demo MAP order; unconfirmed). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void sub_800175C8(void)
{
    extern int32_t SysSoundIsXAPlaying(void);
    extern void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument);
    extern uint32_t sf_lower_stop_song_request(uint32_t kind, uint32_t channel);
    extern void sub_8001748C(int32_t movie);
    extern uint16_t gSysInfo[];

    if ((uint8_t)SysSoundIsXAPlaying()) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)sub_800175C8, 1, 0xE0C00000u);
        return;
    }
    if ((int16_t)gSysInfo[0] == 19) {
        sf_lower_stop_song_request(3, 0);
    }
    sub_8001748C(0);
}

/* 0x80017630: Static helper inside the demo MAP span of LevelMissionCtrMsg (no MAP symbol). When the player is alive it raises the end-of-level flag, pushes system state 5 and queues sub_800175C8; otherwise it restarts the level. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void sub_80017630(void)
{
    extern uint8_t *gObjPlayer;
#ifdef SF_PS1_MATCHING
    extern uint8_t gInEOLState __asm__("SfByte_801168D8");
#else
    /* Host: MSVC has no asm labels; use the host definition directly. */
    extern uint8_t SfByte_801168D8;
#define gInEOLState SfByte_801168D8
#endif
    extern void SysStatePush(int32_t state);
    extern void EGSDisplayQueueInterrupt(uint32_t callback, int32_t delay, uint32_t argument);
    extern void sub_800175C8(void);
    extern void LevelDoRestart(void);

    if (*(int16_t *)(*(uint8_t **)(gObjPlayer + 24) + 8) > 0) {
        gInEOLState = 1;
        SysStatePush(5);
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)sub_800175C8, 1, 0xE0C00000u);
    } else {
        LevelDoRestart();
    }
}
#ifndef SF_PS1_MATCHING
#undef gInEOLState
#endif

/* 0x80015A00: SysLoadOverlay (prototype and demo MAP name). Waits for DrawSync, then up to six times builds the \BIN\name;1 path, opens it through the HOG layer and reads it either straight to its destination or, for a buffered load, into the overlay load base; a buffered load is rounded to words, capped to the overlay region, copied to the destination, registered as the variable overlay end and clears tcOverlay. Returns the loaded size, or 0 after six failed tries. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SysLoadOverlay(const char *name, void *base, uint8_t flags)
{
    extern const char SfOverlayPathFormat[12];
    extern uint8_t SfOverlayLoadBase[];
    extern uint8_t sf_upstream_heap_boundary[];
    extern char tcOverlay[];
    extern int32_t DrawSync(int32_t mode);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_OVL_SPRINTF(out, format, a) sprintf(out, format, a)
#define SF_OVL_COPY_END (SfOverlayLoadBase + 0x9000)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_OVL_SPRINTF(out, format, a) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), 0, 0, 0)
#define SF_OVL_COPY_END ((uint8_t *)sf_draft_guest_ptr(0x80146630u))
#endif
    extern int32_t EGSFileRead(SfFileR *file, void *buffer, uint32_t size, uint32_t *read);
    extern int32_t EGSFileClose(uint32_t *file);
    extern void EGSMiscMemcpy(void *destination, void *source, int32_t words);
    extern void EGSMemRegisterVariableOverlayEnd(uint32_t address);
    char path[56];
    uint32_t file;
    uint32_t size;
    uint32_t read;
    uint32_t limit;
    void *dst;
    int32_t tries;

    tries = 0;
    DrawSync(0);
retry:
    if (tries++ >= 6) {
        return 0;
    }
    {
        SF_OVL_SPRINTF(path, SfOverlayPathFormat, name);
        if (sf_hog_open_file_open(path, &file) != 0) {
            goto retry;
        }
        EGSFileGetBufferSize((const SfFile *)(uintptr_t)file, &size);
        dst = SfOverlayLoadBase;
        if (!flags) {
            dst = base;
        }
        if (EGSFileRead((SfFileR *)(uintptr_t)file, dst, size, &read) != 0) {
            EGSFileClose(&file);
            goto retry;
        }
        if (flags) {
            size = (size + 3) & ~3;
            limit = size < (uint32_t)(sf_upstream_heap_boundary - SF_OVL_COPY_END) ? size : (uint32_t)(sf_upstream_heap_boundary - SF_OVL_COPY_END);
            size = limit;
            EGSMiscMemcpy(base, SfOverlayLoadBase, limit >> 2);
            EGSMemRegisterVariableOverlayEnd(size + (uint32_t)(uintptr_t)SF_OVL_COPY_END);
            tcOverlay[0] = 0;
        }
        EGSFileClose(&file);
        return size;
    }
#undef SF_OVL_SPRINTF
#undef SF_OVL_COPY_END
}

/* 0x80024284: PlayerLandCASAnimCB (prototype and demo MAP name). Copies the ground position; for the player plays the footstep sound of the floor material (when there is a floor) and vibrates both pads, otherwise plays the default footstep; with footprint effect 2 it registers left and right footprints. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PlayerLandCASAnimCB(int16_t id)
{
    struct SfLandPos {
        int32_t v[4];
    };
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern uint8_t gSoundFootstep[];
    extern int32_t mFootFx;
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void EGSDeviceControllerVibrate(int32_t port, int32_t small, int32_t large);
    uint8_t *gobj;
    struct SfLandPos pos;
    int32_t *floor;
    uint8_t *material;

    gobj = *(uint8_t **)((uint8_t *)gameObjectsInfo + id * 76 + 52);
    pos = *(struct SfLandPos *)(*(uint8_t **)(gobj + 12) + 336);
    if (id == gPlayerOffset) {
        floor = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 416) + 60);
        if (floor != 0) {
            material = (uint8_t *)(uintptr_t)(uint32_t)floor[1] - (floor[0] == 4 ? 2 : 13);
            SysPlaySong(0, gSoundFootstep[*material & 0x1F] + 2, (int32_t)(uintptr_t)gobj, 0);
        }
        EGSDeviceControllerVibrate(0, 1, 3);
        EGSDeviceControllerVibrate(1, 200, 3);
    } else {
        SysPlaySong(0, gSoundFootstep[0] + 2, (int32_t)(uintptr_t)gobj, 0);
    }
    if (mFootFx == 2) {
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 28), (int)(uintptr_t)SpriteFootFxTextureGet(0), (int)(uintptr_t)&pos);
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 4), (int)(uintptr_t)SpriteFootFxTextureGet(1), (int)(uintptr_t)&pos);
    }
}

/* 0x80031D00: TargetSetThreatLevel (prototype and demo MAP name). Clears the threat when the target id is unset or the owner cannot threaten (an unflagged object of neither 0x1000 nor 0x2000 kind, or the unarmed player); otherwise scales the visibility percentage to 0..4096 (1 for alerted NPCs). The 0xC000 flag bits are preserved only in sniper mode. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetSetThreatLevel(int32_t id)
{
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
#ifdef SF_PS1_MATCHING
    extern uint32_t sfThreatSniper[] __asm__("gSniperMode");
#define SF_THREAT_SNIPER sfThreatSniper[0]
#else
    extern uint32_t gSniperMode;
#define SF_THREAT_SNIPER gSniperMode
#endif
    uint8_t *rt;
    uint8_t *target;
    int32_t threat;
    int32_t kind;
    int32_t owner;

    rt = *(uint8_t **)((uint8_t *)gameObjectsInfo + id * 76 + 52);
    target = *(uint8_t **)(rt + 20);
    threat = *(int32_t *)(target + 212) & 0xFFFF3FFF;
    if (*(int16_t *)target < 0 ||
        ((owner = *(int16_t *)(rt + 2)) != gPlayerOffset
             ? (*((uint8_t *)gameObjectsInfo + owner * 76 + 36) == 0 &&
                (kind = *(int32_t *)((uint8_t *)gameObjectsInfo + owner * 76 + 36) & 0x3000) != 0x1000 && kind != 0x2000)
             : gCurrentWeapon[0] == 0)) {
        threat = 0;
        *(int32_t *)(target + 184) = 0;
        *(uint32_t *)(target + 4) &= ~2;
        *(int32_t *)(target + 176) = *(int32_t *)(target + 172);
    } else if (rt[34] != 2 || (*(uint8_t **)(rt + 28))[72] == 2) {
        if (threat < 2744) {
            *(int32_t *)(target + 184) = 0;
        }
        threat = (*(int16_t *)(target + 88) << 12) / 100;
        if (threat <= 0) {
            threat = 1;
        }
    } else {
        threat = 1;
    }
    if (threat > 4096) {
        threat = 4096;
    }
    if (SF_THREAT_SNIPER != 0) {
        threat |= *(int32_t *)(target + 212) & 0xC000;
    }
    *(int32_t *)(target + 212) = threat;
#undef SF_THREAT_SNIPER
}

/* 0x80033090: TargetSetCAS (prototype and demo MAP name). Keeps an 8-slot table of target ids and request ticks: action 43 records or refreshes a slot, 44 frees it and 45 requests CAS action 44 once the slot is over 60 ticks old (not for the player while the flashlight is on) or when no slot exists for a non-player. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetSetCAS(int16_t id, int32_t action)
{
    struct SfTargetCasSlot {
        int16_t id;
        int16_t pad;
        uint32_t tick;
    };
    extern struct SfTargetCasSlot SfTargetCasSlots[8];
#ifdef SF_PS1_MATCHING
    extern uint32_t sfCasTick[] __asm__("gExeTick");
    extern int32_t sfCasPlayer[] __asm__("gPlayerOffset");
    extern int32_t sfCasFlashlight[] __asm__("gPlayerFlashlight");
#define SF_CAS_TICK sfCasTick[0]
#define SF_CAS_PLAYER sfCasPlayer[0]
#define SF_CAS_FLASHLIGHT sfCasFlashlight[0]
#else
    extern uint32_t gExeTick;
    extern int32_t gPlayerOffset;
    extern int32_t gPlayerFlashlight;
#define SF_CAS_TICK gExeTick
#define SF_CAS_PLAYER gPlayerOffset
#define SF_CAS_FLASHLIGHT gPlayerFlashlight
#endif
    extern void CASRequestAction(int32_t id, int32_t action);
    int32_t i;
    int32_t slot;
    uint8_t found;

    slot = -1;
    found = 0;
    for (i = 0; i < 8; i++) {
        if (SfTargetCasSlots[i].id == id) {
            if (action == 43) {
                SfTargetCasSlots[i].tick = SF_CAS_TICK;
            } else if (action == 44) {
                SfTargetCasSlots[i].id = -1;
            } else if (action == 45) {
                if (SF_CAS_TICK - SfTargetCasSlots[i].tick >= 61 &&
                    (id != SF_CAS_PLAYER || SF_CAS_FLASHLIGHT == 0)) {
                    CASRequestAction(id, 44);
                }
            }
            found = 1;
            break;
        }
        if (SfTargetCasSlots[i].id == -1) {
            slot = i;
        }
    }
    if (!found) {
        if (slot != -1 && action == 43) {
            uint32_t t = SF_CAS_TICK;
            SfTargetCasSlots[slot].id = id;
            SfTargetCasSlots[slot].tick = t;
        }
        if (action == 45 && id != SF_CAS_PLAYER) {
            CASRequestAction(id, 44);
        }
    }
#undef SF_CAS_TICK
#undef SF_CAS_PLAYER
#undef SF_CAS_FLASHLIGHT
}

/* 0x80015850: SysLoadData (prototype and demo MAP name). Up to six tries: copies the name, opens it from \COMMON\ (or the current level directory while the game is playing, falling back to \COMMON\), allocates a buffer of the file size when none is supplied, reads the file and closes it. Returns the size read, or 0 after six failures. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SysLoadData(const char *name, void **buf, int32_t size)
{
    extern const char SfCommonPathFormat[16];
    extern const char SfLevelPathFormat[12];
    extern char *gLevelNames[];
    extern uint16_t gSysInfo[];
    extern char *strcpy(char *dest, const char *source);
    extern int32_t SfSysStateIsPlaying_80016160(void);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_SLD_SPRINTF1(out, format, a) sprintf(out, format, a)
#define SF_SLD_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_SLD_SPRINTF1(out, format, a) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), 0, 0, 0)
#define SF_SLD_SPRINTF2(out, format, a, b) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern int32_t EGSFileRead(SfFileR *file, void *buffer, uint32_t size, uint32_t *read);
    extern int32_t EGSFileClose(uint32_t *file);
    char path[56];
    uint32_t file;
    uint32_t len;
    uint32_t nread;
    int32_t err;
    int32_t tries;

    tries = 0;
retry:
    if (tries++ >= 6) {
        return 0;
    }
    strcpy(path, name);
    if (sf_hog_open_file_open(path, &file) != 0) {
        SF_SLD_SPRINTF1(path, SfCommonPathFormat, name);
        if (sf_hog_open_file_open(path, &file) != 0) {
            SF_SLD_SPRINTF2(path, SfLevelPathFormat, gLevelNames[(int16_t)gSysInfo[0]], name);
            if (sf_hog_open_file_open(path, &file) != 0) {
                SfSysStateIsPlaying_80016160();
                goto retry;
            }
        }
    }
    if (size < 0) {
        EGSFileGetBufferSize((const SfFile *)(uintptr_t)file, &len);
        if (len < (uint32_t)(size < 0 ? -size : size)) {
            len = size < 0 ? -size : size;
        }
        *buf = EGSMemMalloc(len);
    } else if (size != 0) {
        len = size;
    } else {
        EGSFileGetBufferSize((const SfFile *)(uintptr_t)file, &len);
        *buf = EGSMemMalloc(len);
    }
    if (*buf == 0) {
        EGSFileClose(&file);
        goto retry;
    }
    err = EGSFileRead((SfFileR *)(uintptr_t)file, *buf, len, &nread);
    EGSFileClose(&file);
    if (err != 0) {
        *buf = 0;
        goto retry;
    }
    return len;
#undef SF_SLD_SPRINTF1
#undef SF_SLD_SPRINTF2
}

/* 0x8003B030: InterfaceForceOff (prototype and demo MAP name). Shortens every running interface fade timer (seven words at gMultiTextures+0x128, inside that MAP data span) to one tick, switches the interface mode to 0 and animates it twice, then parks the six radar line polygons off screen and snaps the four slide rows to their start positions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InterfaceForceOff(void)
{
    typedef struct SfIfaceLinePoly {
        uint32_t pad_0[4];
        uint32_t xy0;
        uint32_t xy1;
    } SfIfaceLinePoly;
    typedef struct SfIfaceSlideRow {
        int32_t from_a;
        int32_t to_a;
        int32_t from_b;
        int32_t to_b;
        uint8_t pad_10[20];
    } SfIfaceSlideRow;
    extern SfIfaceSlideRow SfInterfaceSlideRows[4];
#ifdef SF_PS1_MATCHING
    extern int32_t sfIfaceMulti[] __asm__("gMultiTextures");
#define SF_IFO_FADE (sfIfaceMulti + 74)
    extern SfIfaceLinePoly sfIfaceLinePolys[6] __asm__("SfRadarLinePolysC");
#define SF_IFO_POLYS sfIfaceLinePolys
#else
    extern long gMultiTextures[];
#define SF_IFO_FADE ((int32_t *)gMultiTextures + 74)
    extern uint32_t SfRadarLinePolysC[6][6];
#define SF_IFO_POLYS ((SfIfaceLinePoly *)SfRadarLinePolysC)
#endif
    extern int32_t InterfaceSetMode(int32_t mode);
    extern uint8_t InterfaceAnimate(void);
    int32_t i;
    uint32_t off;
    SfIfaceLinePoly *poly;

    for (i = 1; i < 8; i++) {
        if (SF_IFO_FADE[i - 1] > 0) {
            SF_IFO_FADE[i - 1] = 1;
        }
    }
    InterfaceSetMode(0);
    InterfaceAnimate();
    InterfaceAnimate();
    i = 0;
    off = 0x04000400;
    poly = SF_IFO_POLYS;
    for (; i < 6; i++) {
        (poly++)->xy1 = off;
        SF_IFO_POLYS[i].xy0 = off;
    }
    SfInterfaceSlideRows[1].from_a = SfInterfaceSlideRows[0].from_a;
    SfInterfaceSlideRows[1].from_b = SfInterfaceSlideRows[0].from_b;
    for (i = 0; i < 4; i++) {
        SfInterfaceSlideRows[i].to_a = SfInterfaceSlideRows[i].from_a;
        SfInterfaceSlideRows[i].to_b = SfInterfaceSlideRows[i].from_b;
    }
}
#undef SF_IFO_FADE
#undef SF_IFO_POLYS

/* 0x80047D34: WeaponMakeRoundsString (prototype and demo MAP name). Builds the reserve/loaded rounds text for a weapon (blank for infinite reserve, single count for weapons without a clip) and replaces the previous text id; 0xFFFF passes through. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint16_t WeaponMakeRoundsString(uint16_t textId, int32_t weapon)
{
    typedef struct SfRoundsWeapon {
        uint8_t pad_0[9];
        uint8_t clip;
        uint8_t pad_a[2];
        uint32_t flags;
        uint8_t pad_10[16];
    } SfRoundsWeapon;
#ifdef SF_PS1_MATCHING
    extern SfRoundsWeapon sfRoundsWeapons[] __asm__("gWeaponInfo");
#define SF_ROUNDS_WEAPONS sfRoundsWeapons
#else
    extern uint8_t gWeaponInfo[];
#define SF_ROUNDS_WEAPONS ((SfRoundsWeapon *)gWeaponInfo)
#endif
    extern uint16_t gWeaponState[][2];
    extern char SfRoundsInfiniteText[];
    extern int32_t TextReplaceString(uint16_t id, char *text);
    int32_t reserve = gWeaponState[weapon][0];
    int32_t loaded = gWeaponState[weapon][1];
    char buf[7];
    char *p;

    if (textId == 0xFFFF) {
        return 0xFFFF;
    }
    if ((weapon != 24 && SF_ROUNDS_WEAPONS[weapon].clip * ((SF_ROUNDS_WEAPONS[weapon].flags & 7) + 1) == 0) || weapon == 14) {
        return TextReplaceString(textId, SfRoundsInfiniteText);
    }
    if (loaded >= 100) {
        loaded = 99;
    }
    buf[0] = loaded / 10 + '0';
    buf[1] = loaded % 10 + '0';
    if (reserve > 0) {
        buf[2] = '/';
        if (reserve >= 100) {
            p = &buf[4];
            buf[3] = reserve / 100 + '0';
            reserve %= 100;
        } else {
            p = &buf[3];
        }
        p[2] = '\0';
        p[0] = reserve / 10 + '0';
        p[1] = reserve % 10 + '0';
    } else {
        buf[2] = '\0';
    }
    return TextReplaceString(textId, buf);
}
#undef SF_ROUNDS_WEAPONS

/* 0x80050584: ParticleNPCFireMove (prototype and demo MAP name). Finds the NPC fire particle group, mirrors the new position into the fire light when it owns it, moves every particle by a quarter of the group displacement, refreshes the light level from the owner animation and stores the new group position. Returns 1 when no group exists. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t ParticleNPCFireMove(uint16_t id, int32_t *pos)
{
    typedef struct SfFireGroup {
        uint8_t pad_0[8];
        int16_t x;
        int16_t y;
        int16_t z;
        uint8_t pad_e[16];
        int16_t head;
        uint8_t pad_20[6];
        uint8_t light;
    } SfFireGroup;
    typedef struct SfFireParticle {
        int32_t x;
        int32_t y;
        int32_t z;
        uint8_t pad_c[26];
        int16_t next;
        uint8_t pad_28[64];
    } SfFireParticle;
    typedef struct SfFireRuntime { uint8_t pad_0[8]; uint8_t *anim; } SfFireRuntime;
    typedef struct SfFireObject { uint8_t pad_0[52]; SfFireRuntime *runtime; uint8_t pad_38[20]; } SfFireObject;
    extern void *ParticleFindGroup(int32_t id);
    extern SfFireGroup *SfFireLightGroup;
    typedef struct SfFireVec { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } SfFireVec;
    extern SfFireVec SfFireLightPos;
#ifdef SF_PS1_MATCHING
    extern SfFireParticle sfFirePool[] __asm__("SfParticlePool");
#define SF_NFM_POOL sfFirePool
    extern SfFireObject *sfFireObjects __asm__("gameObjectsInfo");
#define SF_NFM_OBJECTS sfFireObjects
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_NFM_POOL ((SfFireParticle *)(void *)SfHostParticlePool())
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_NFM_OBJECTS ((SfFireObject *)gameObjectsInfo)
#endif
    int32_t notFound = 0;
    SfFireGroup *g;
    int32_t i;
    SfFireParticle *p;
    uint8_t *anim;

    g = (SfFireGroup *)ParticleFindGroup((int16_t)(id | 0x4000));
    if (g != 0) {
        i = g->head;
        if (g == SfFireLightGroup) {
            SfFireLightPos = *(SfFireVec *)pos;
        }
        for (; i >= 0; i = p->next) {
            p = &SF_NFM_POOL[i];
            p->x += (pos[0] - g->x) >> 2;
            p->y += (pos[1] - g->y) >> 2;
            p->z += (pos[2] - g->z) >> 2;
        }
        anim = SF_NFM_OBJECTS[id & 0xFFF].runtime->anim;
        if (anim != 0) {
            g->light = sub_800D0028(anim) + 15;
        }
        g->x = pos[0];
        g->y = pos[1];
        g->z = pos[2];
    } else {
        notFound = 1;
    }
    return notFound;
}
#undef SF_NFM_POOL
#undef SF_NFM_OBJECTS

/* 0x800C1B54: PauseAllLoops (prototype and demo MAP name). Once per state change, walks the 16 VAB blocks and their voices and mutes (pause) or restores the volume of every active looping voice of loop kinds 1 and 3 and every kind-2 voice. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PauseAllLoops(int32_t pause)
{
    typedef struct SfPalLoopSound {
        uint16_t flags;
        uint8_t pad_2[7];
        uint8_t vol;
        uint8_t pad_a[6];
        int8_t voices;
        uint8_t pad_11[7];
    } SfPalLoopSound;
    extern int16_t gLoopsPaused;
    extern int16_t SfHalf_80116858[];
#ifdef SF_PS1_MATCHING
#define SF_PAL_BLOCK(i) ((uint8_t *)gVabBlock[i])
#else
#define SF_PAL_BLOCK(i) ((uint8_t *)sf_draft_guest_ptr(gVabBlock[i]))
#endif
    uint16_t saved[3];
    SfPalLoopSound *sounds;
    int32_t i;
    int32_t j;
    int16_t type;
    uint8_t n;

    if (pause != gLoopsPaused) {
        if (pause) {
            for (i = 0; i < 3; i++) {
                saved[i] = SfHalf_80116858[i];
                SfHalf_80116858[i] = 0;
            }
        }
        for (i = 0; i < 16; i++) {
            if (gVabBlock[i] != 0) {
                n = SF_PAL_BLOCK(i)[12];
                sounds = *(SfPalLoopSound **)(SF_PAL_BLOCK(i) + 4);
                for (j = 0; j < n; j++) {
                    type = sounds[j].flags & 0x1F;
                    if (((type == 1 || type == 3) && sounds[j].voices != -1) || type == 2) {
                        SetSoundVol((int32_t)gVabBlock[i], (int16_t)j, sounds[j].vol, 0, 2);
                    }
                }
            }
        }
        if (pause) {
            for (i = 0; i < 3; i++) {
                SfHalf_80116858[i] = saved[i];
            }
        }
        gLoopsPaused = pause;
    }
}
#undef SF_PAL_BLOCK

/* 0x80048D58: iMovementGobjUpdateExtendedBodyInfo (AUTHORED name from the SF2 SYPHON.MAP; unnamed func_800498A4 in the prototype MAP, which iMovementUpdate1_2 inlines). Delegates object kinds 1-2 to sub_80048B0C; for movement mode 3 it builds the Y-mirrored animation matrix, takes the Y-flipped animation box, expands it to eight box points and stores the lowest point at movement+268. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void iMovementGobjUpdateExtendedBodyInfo(uint8_t *gobj)
{
    extern void sub_80048B0C(uint8_t *gobj);
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfLowMatrix;
    typedef struct { int16_t x, y, z, w; } SfLowPoint;
    typedef struct { int32_t x, y, z, w; } SfLowVec;
    uint8_t *move = *(uint8_t **)(gobj + 12);
    SfLowVec lowest;
    struct { int32_t box[8]; SfLowPoint points[8]; } bp;
    SfLowMatrix m;
    SfLowMatrix *src;
    SfLowVec *low;
    int32_t *box;
    int32_t t;
    int32_t i;

    if ((uint8_t)(gobj[34] - 1) < 2) {
        sub_80048B0C(gobj);
        return;
    }
    if (move[265] != 3) {
        return;
    }
    low = &lowest;
    src = *(SfLowMatrix **)(*(uint8_t **)(gobj + 8) + 12);
    m.m[0] = src->m[0];
    m.m[1] = -src->m[1];
    m.m[2] = src->m[2];
    m.m[3] = -src->m[3];
    m.m[4] = src->m[4];
    m.m[5] = -src->m[5];
    m.m[6] = src->m[6];
    m.m[7] = -src->m[7];
    m.m[8] = src->m[8];
    m.t[0] = src->t[0];
    m.t[1] = -src->t[1];
    m.t[2] = src->t[2];
    box = bp.box;
    EGSAnimGetBox((void *)*(uint8_t **)(gobj + 8), 0, (void *)box);
    t = bp.box[1];
    bp.box[1] = -bp.box[5];
    bp.box[5] = -t;
    EGSGeometry_GetBoxPoints(box, (void *)bp.points, (void *)&m);
    lowest.x = bp.points[0].x;
    lowest.y = bp.points[0].y;
    lowest.z = bp.points[0].z;
    for (i = 1; i < 8; i++) {
        if ((bp.points + i)->y < low->y) {
            low->x = bp.points[i].x;
            low->y = bp.points[i].y;
            low->z = bp.points[i].z;
        }
    }
    *(SfLowVec *)(move + 268) = lowest;
}

/* 0x8008634C: SfTextStringRectOf (AUTHORED name; no SIPHON.MAP symbol, the prototype inlines it into TextStringRect). Measures the screen rectangle covered by a text string (all lines, or the first only) into the shared static box and returns its address. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int16_t *SfTextStringRectOf(uint8_t *s, int32_t all)
{
    typedef struct SfTextRectBox { int16_t x; int16_t y; int16_t w; int16_t h; } SfTextRectBox;
    typedef struct SfTextRectChar { uint8_t pad_0[4]; int16_t x; int16_t y; uint16_t w; uint8_t pad_a[34]; } SfTextRectChar;
    typedef struct SfTextRectString {
        SfTextRectChar *chars;
        uint8_t pad_4[8];
        uint16_t length;
        uint8_t pad_e[6];
        uint8_t flags;
        uint8_t pad_15[3];
        uint8_t *next;
    } SfTextRectString;
    extern SfTextRectBox SfTextStringRectBox;
#ifdef SF_PS1_MATCHING
    extern int16_t SfTextStringRectBoxAddress[];
#define SF_TSR_BOX_ADDRESS SfTextStringRectBoxAddress
#else
#define SF_TSR_BOX_ADDRESS (&SfTextStringRectBox.x)
#endif
    SfTextRectString *str = (SfTextRectString *)s;
    SfTextRectChar *ch;
    int32_t i;
    int32_t lineHeight;

    if (str == 0) {
        return 0;
    }
    lineHeight = 8;
    if (str->flags & 0x80) {
        lineHeight = 6;
    }
    ch = str->chars;
    SfTextStringRectBox.x = ch->x;
    SfTextStringRectBox.y = ch->y;
    SfTextStringRectBox.w = ch->w;
    SfTextStringRectBox.h = lineHeight;
    if (all && str->next != 0) {
        SfTextStringRectOf(str->next, 1);
    }
    for (i = 0; i < str->length; i++, ch++) {
        if (SfTextStringRectBox.x > ch->x) {
            SfTextStringRectBox.w += SfTextStringRectBox.x - ch->x;
            SfTextStringRectBox.x = ch->x;
        }
        if (SfTextStringRectBox.y > ch->y) {
            SfTextStringRectBox.h += SfTextStringRectBox.y - ch->y;
            SfTextStringRectBox.y = ch->y;
        }
        if (SfTextStringRectBox.w + SfTextStringRectBox.x < ch->x + ch->w) {
            SfTextStringRectBox.w = ch->x + ch->w - SfTextStringRectBox.x;
        }
        if (SfTextStringRectBox.h + SfTextStringRectBox.y < ch->y + lineHeight) {
            SfTextStringRectBox.h = ch->y + lineHeight - SfTextStringRectBox.y;
        }
    }
    return SF_TSR_BOX_ADDRESS;
}
#undef SF_TSR_BOX_ADDRESS

/* 0x800864F8: TextStringRect (prototype MAP name; demo MAP 0x800891BC). Looks up a text handle and returns its string rectangle, or 0 when the handle is unused. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int16_t *TextStringRect(uint16_t id, int32_t all)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern int16_t *SfTextStringRectOf(uint8_t *s, int32_t all);
    uint8_t *s;

    s = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(id);
    if (s == 0) {
        return 0;
    }
    return SfTextStringRectOf(s, all);
}

/* 0x800932DC: SaveMemoryCardLoaded (prototype and demo MAP name). Verifies the additive and XOR checksums of the 0x100-byte memory-card save block, then restores the continue weapon state, health and armour, the joystick map, flight controls, ambient light, master volumes, stereo flag, screen offset and the retail-only flag and word, and changes to the saved level. Returns 0 on a checksum mismatch, otherwise 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t SaveMemoryCardLoaded(void)
{
    typedef struct SfSaveSlot { uint8_t b[4]; } SfSaveSlot;
    typedef struct SfSaveBits { uint32_t level : 8; uint32_t weapon : 8; uint32_t radar : 1; uint32_t flight : 1; uint32_t highest : 5; uint32_t stereo : 1; uint32_t ambient : 6; uint32_t flag30 : 1; uint32_t unk31 : 1; } SfSaveBits;
    typedef struct SfSaveBlock {
        uint16_t health;
        uint16_t armor;
        uint32_t bits;
        uint8_t volume[3];
        uint8_t joyMap[8];
        uint8_t unk13;
        uint32_t weaponsAvailable;
        SfSaveSlot weapons[25];
        uint16_t screen[2];
        uint32_t unk80;
        uint8_t pad_84[0x74];
        uint32_t xorSum;
        uint32_t sum;
    } SfSaveBlock;
    typedef struct SfContinueBlock {
        int32_t weapon;
        uint32_t weaponsAvailable;
        SfSaveSlot weapons[26];
        uint8_t pad_70[0x44];
        uint16_t health;
        uint16_t armor;
    } SfContinueBlock;
    extern int32_t gJoyMap[];
    extern uint8_t SfByte_801168D0;
    extern int32_t SfWord_801163B4;
    extern void sub_800924D0(void);
    extern void sub_80014D24(int32_t level);
    extern void JoystickSetFlightControls(int32_t on);
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysSoundSetStereoFlag(int32_t on);
    extern SfSaveBlock SfSaveBlockView;
#define SF_SAVE (&SfSaveBlockView)
#ifdef SF_PS1_MATCHING
    extern SfSaveBits sfSaveBits[] __asm__("mLevelData");
    extern SfContinueBlock sfContinue __asm__("SfSaveGameState");
#define SF_CONT (&sfContinue)
#else
#define sfSaveBits ((SfSaveBits *)sf_draft_guest_ptr(0x801217BCu))
#define SF_CONT ((SfContinueBlock *)sf_draft_guest_ptr(0x801218C0u))
#endif
    uint32_t sum = 0;
    uint32_t xorSum = 0;
    int32_t i;
    uint32_t *p;

    for (p = (uint32_t *)SF_SAVE; p < &SF_SAVE->xorSum; p++) {
        sum += *p;
        xorSum ^= *p;
    }
    if (SF_SAVE->xorSum != xorSum) {
        return 0;
    }
    if (SF_SAVE->sum != sum) {
        return 0;
    }
    SF_CONT->weapon = sfSaveBits[0].weapon;
    SF_CONT->weaponsAvailable = SF_SAVE->weaponsAvailable;
    for (i = 0; i < 25; i++) {
        SF_CONT->weapons[i + 1] = SF_SAVE->weapons[i];
    }
    SF_CONT->health = SF_SAVE->health;
    SF_CONT->armor = SF_SAVE->armor;
    for (i = 0; i < 8; i++) {
        gJoyMap[i] = SF_SAVE->joyMap[i];
    }
    JoystickSetFlightControls(sfSaveBits[0].flight);
    gAmbientLight = (sfSaveBits[0].ambient << 16) + (sfSaveBits[0].ambient << 8) + sfSaveBits[0].ambient;
    SysSoundSetMasterVolume(0, SF_SAVE->volume[0]);
    SysSoundSetMasterVolume(1, SF_SAVE->volume[1]);
    SysSoundSetMasterVolume(2, SF_SAVE->volume[2]);
    SysSoundSetStereoFlag(sfSaveBits[0].stereo);
    SfByte_801168D0 = sfSaveBits[0].flag30;
    SfScreenOffset.x = SF_SAVE->screen[0];
    SfScreenOffset.y = SF_SAVE->screen[1];
    sub_800924D0();
    sub_80014D24(sfSaveBits[0].level);
    SfWord_801163B4 = SF_SAVE->unk80;
    return 1;
#undef SF_SAVE
#undef SF_CONT
#ifndef SF_PS1_MATCHING
#undef sfSaveBits
#endif
}

/* 0x80084698: TextInitialize (prototype and demo MAP name). Optionally creates the text camera, resets the six text windows and the spare window, clears the 40 text string records and the marker list, initialises the 120 text sprites, builds the ten text lines and the retail-only backdrop polygon. Defined void here (retail leaves 3 in v0); the shared declaration still says int32_t. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextInitialize(int32_t createCamera)
{
    typedef struct SfTxtParams { int32_t v[4]; } SfTxtParams;
    typedef struct SfTxtWindow {
        uint32_t flags;
        uint8_t r, g, b;
        int8_t yAdjust;
        int16_t x, y, w, h;
        void *strings;
    } SfTxtWindow;
    typedef struct SfTxtString {
        void *chars;
        int32_t startTick;
        int32_t endTick;
        uint16_t length;
        uint8_t pad_e[6];
        uint8_t flags;
        uint8_t pad_15[3];
        void *next;
    } SfTxtString;
    typedef struct SfTxtLine { uint32_t tag; uint8_t pad_4[20]; } SfTxtLine;
    typedef struct SfTxtPoly { uint32_t tag; int32_t mode; } SfTxtPoly;
    extern SfTxtParams SfTextCameraParamsInit;
    extern uint8_t SfTextCameraView;
    extern void *gTextCamera;
#ifdef SF_PS1_MATCHING
    extern void *SfTextCameraAddress[];
#define SF_TIN_CAMERA_ADDRESS SfTextCameraAddress
#define SF_TIN_RECORDS sf_text_string_records
#else
#define SF_TIN_CAMERA_ADDRESS (&gTextCamera)
#define SF_TIN_RECORDS ((uint8_t *)sf_draft_guest_ptr(SF_TEXT_RECORD_BASE))
#endif
    extern SfTxtLine SfTextLines[];
    extern SfTxtPoly SfTextBackdropPoly[];
    extern uint8_t SfTextSprites[];
    extern uint8_t SfTextWindows[];
    extern uint32_t SfWord_801160D8;
    extern int32_t SfWord_801160D0;
    extern int16_t SfHalf_801160D4;
    extern int32_t SfWord_80116828;
    extern int32_t sub_800CB250(int32_t a0, SfTxtParams *params, int32_t a2, void *view, int32_t a4, int32_t a5, int32_t a6, void **camera);
    extern void sub_800848D4(uint8_t *sprites, int32_t count);
    SfTxtParams params = SfTextCameraParamsInit;
    SfTxtWindow *w;
    SfTxtString *s;
    int32_t i;

    w = (SfTxtWindow *)SfTextWindows;
    s = (SfTxtString *)SF_TIN_RECORDS;
    if (createCamera) {
        sub_800CB250(0, &params, 1, &SfTextCameraView, 4, 2, 0, SF_TIN_CAMERA_ADDRESS);
        ((uint16_t *)gTextCamera)[3] |= 1;
    }
    SfWord_801160D0 = 0;
    SfHalf_801160D4 = 0;
    SfWord_80116828 = -1;
    for (i = 0; i < 6; i++, w++) {
        w->y = 0;
        w->x = 0;
        w->h = 0;
        w->w = 0;
        w->strings = 0;
        w->flags = 0;
        w->b = 0x80;
        w->g = 0x80;
        w->r = 0x80;
        w->yAdjust = 0;
    }
    w->x = -0x7A;
    w->y = 0x5A;
    w->w = 0xD2;
    w->h = 0x3C;
    w->strings = 0;
    w->b = 0x80;
    w->g = 0x80;
    w->r = 0x80;
    w->yAdjust = 0;
    w[1].strings = 0;
    w->flags |= 4;
    for (i = 0; i < 40; i++, s++) {
        s->length = 0;
        s->endTick = 0;
        s->startTick = 0;
        s->chars = 0;
        s->next = 0;
        s->flags = 0;
    }
    SfWord_801160D8 = 0;
    sub_800848D4(SfTextSprites, 120);
    for (i = 0; i < 10; i++) {
        EGSDisplayBuildLineF((uint32_t)(uintptr_t)&SfTextLines[i], 0, 0x4000400, 0x4000400);
        SfTextLines[i].tag = 0;
    }
    EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)SfTextBackdropPoly, 0x503028, 0x4000400, 0x4000400, 0x4000400, 0x4000400);
    SfTextBackdropPoly[0].tag = 0;
    SfTextBackdropPoly[0].mode = 3;
}
#undef SF_TIN_CAMERA_ADDRESS
#undef SF_TIN_RECORDS

/* 0x8004BBB0: ParticleInit (prototype and demo MAP name). Sizes the particle group pool by level (80 groups for level 16, 88 for level 1, otherwise 40), allocates and asserts it, links each group into the free state, marks all 160 particles free, resets the particle counters and retail-only state words, creates the grenade-launcher light frames and point sources, and posts the particle-ready message. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ParticleInit(void)
{
    typedef struct SfPiGroup {
        uint8_t pad_00[22];
        int16_t unk16;
        uint8_t pad_18[6];
        int16_t head;
        int16_t id;
        uint8_t pad_22[2];
        uint8_t unk24;
        uint8_t unk25;
        uint8_t unk26;
        uint8_t unk27;
        uint8_t index;
        uint8_t pad_29[11];
    } SfPiGroup;
    typedef struct SfPiParticle {
        uint8_t pad_00[36];
        int16_t state;
        uint8_t pad_26[66];
    } SfPiParticle;
    typedef struct SfPiLight {
        uint8_t pad_00[44];
        int32_t frame;
    } SfPiLight;
    extern uint16_t gSysInfo[];
    extern int32_t SfParticleGroupCount;
    extern uint8_t *group;
    extern uint8_t *groupUpdateList;
    extern int16_t groupUpdateListIndex;
    extern int16_t numActiveGroups;
    extern int16_t SfParticleActiveCount;
    extern int16_t SfParticleDefaultFloor;
    extern int16_t particleTaserState;
    extern uint8_t *SfTracerGroup;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfPiFireLight __asm__("SfFireLightGroup");
#else
    extern uint8_t **sf_host_fire_light_group(void);
#define sfPiFireLight (*sf_host_fire_light_group())
#endif
    extern uint8_t *SfPrevFireLightGroup;
    extern const char SfParticleSourceFile[];
    extern int16_t SfHalf_801166EC;
    extern int16_t SfHalf_801166FC;
    extern int16_t particleBreathFlag;
    extern uint8_t particleFireWaveFlag;
    extern int32_t SfWord_801166E0;
    extern int32_t SfWord_80116B80;
    extern uint8_t SfByte_80116ACE;
#ifdef SF_PS1_MATCHING
    extern SfPiParticle sfPiPool[] __asm__("SfParticlePool");
    extern SfPiLight sfPiLights[] __asm__("SfGrenadeLauncherLight");
    extern int32_t sfPiFrameCreate(int32_t *frame) __asm__("EGSFrameCreate");
#else
#define sfPiPool ((SfPiParticle *)sf_draft_guest_ptr(0x80137740u))
#define sfPiLights ((SfPiLight *)sf_draft_guest_ptr(0x8011CDD8u))
#define sfPiFrameCreate(frame) EGSFrameCreate((void **)(void *)(frame), 0)
#endif
    int32_t i;

    SfParticleGroupCount = 40;
    if ((int16_t)gSysInfo[0] == 16) {
        SfParticleGroupCount = 80;
    } else if ((int16_t)gSysInfo[0] == 1) {
        SfParticleGroupCount = 88;
    }
    group = EGSMemMalloc(SfParticleGroupCount * sizeof(SfPiGroup));
    if (group == 0) {
        sf_ui_assert(1, 0, SfParticleSourceFile, 242);
    }
    groupUpdateList = EGSMemMalloc(SfParticleGroupCount + 1);
    if (groupUpdateList == 0) {
        sf_ui_assert(1, 0, SfParticleSourceFile, 244);
    }
    for (i = 0; i < SfParticleGroupCount; i++) {
        ((SfPiGroup *)group)[i].head = -1;
        ((SfPiGroup *)group)[i].unk24 = 0xFF;
        ((SfPiGroup *)group)[i].unk27 = 0;
        ((SfPiGroup *)group)[i].unk25 = 0;
        ((SfPiGroup *)group)[i].unk26 = 0;
        ((SfPiGroup *)group)[i].id = -1;
        ((SfPiGroup *)group)[i].unk16 = 0;
        ((SfPiGroup *)group)[i].index = i;
        groupUpdateList[i] = 0xFF;
    }
    groupUpdateList[SfParticleGroupCount] = 0xFF;
    groupUpdateListIndex = 0;
    SfHalf_801166EC = 0;
    for (i = 0; i < 160; i++) {
        sfPiPool[i].state = -0x8000;
    }
    SfHalf_801166FC = 0;
    numActiveGroups = 0;
    SfParticleActiveCount = 0;
    SfParticleDefaultFloor = 0;
    particleBreathFlag = 0;
    particleFireWaveFlag = 0;
    sfPiFireLight = 0;
    SfPrevFireLightGroup = 0;
    particleTaserState = 0;
    SfTracerGroup = 0;
    SfWord_801166E0 = 0;
    SfWord_80116B80 = 0;
    SfByte_80116ACE = 0;
    for (i = 0; i < 2; i++) {
        EGSDisplayPointSourceInit((int32_t)(uintptr_t)&sfPiLights[i]);
        sfPiFrameCreate(&sfPiLights[i].frame);
        EGSDisplayPointSourceFrame((int32_t)(uintptr_t)&sfPiLights[i], sfPiLights[i].frame);
        EGSDisplayPointSourceParams((int32_t)(uintptr_t)&sfPiLights[i], 100, 0x20FFFFFF);
    }
    SysPostMessage(16, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#ifndef SF_PS1_MATCHING
#undef sfPiPool
#undef sfPiLights
#undef sfPiFrameCreate
#undef sfPiFireLight
#endif

/* 0x8004C0E8: ParticlePoolAllocate (prototype and demo MAP name). Finds a free particle group, applies the per-frame count throttles unless the retail-only smoke flag bit is set, claims the requested number of free particles from the 160-entry pool, links them into the group and returns it (or the caller-supplied group). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags)
{
    typedef struct SfPpGroup {
        uint8_t pad_00[30];
        int16_t head;
        uint8_t pad_20[20];
    } SfPpGroup;
    typedef struct SfPpParticle {
        uint8_t pad_00[36];
        int16_t state;
        int16_t next;
        uint8_t pad_28[64];
    } SfPpParticle;
    extern int32_t SfParticleGroupCount;
    extern uint8_t *group;
    extern int16_t numActiveGroups;
    extern int16_t SfParticleActiveCount;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfHalf_801166EC;
    extern int16_t SfHalf_801166FC;
    extern void particleGroupAdd(uint8_t *grp);
#ifdef SF_PS1_MATCHING
    extern SfPpParticle sfPpPool[] __asm__("SfParticlePool");
#else
#define sfPpPool ((SfPpParticle *)sf_draft_guest_ptr(0x80137740u))
#endif
    SfPpGroup *found = 0;
    int32_t n = 0;
    int32_t first = -1;
    int32_t last = 0;
    int32_t i;

    if (flags == 0) {
        if (numActiveGroups < SfParticleGroupCount) {
            for (i = 0; i < SfParticleGroupCount; i++) {
                if (++SfHalf_801166FC >= SfParticleGroupCount) {
                    SfHalf_801166FC = 0;
                }
                if (((SfPpGroup *)group)[SfHalf_801166FC].head == -1) {
                    found = &((SfPpGroup *)group)[SfHalf_801166FC];
                    break;
                }
            }
        }
    } else {
        found = (SfPpGroup *)(uintptr_t)flags;
    }
    if (found != 0) {
        if (!(gParticleSmokeSize & 0x100000)) {
            if (count > 8 && SfParticleActiveCount + count > 128) {
                count >>= 2;
            }
            if (count > 3 && SfParticleActiveCount + count > 120) {
                count >>= 1;
            }
        }
        for (i = SfHalf_801166EC; i < 160; i++) {
            if (sfPpPool[i].state == -0x8000) {
                if (first < 0) {
                    first = i;
                } else {
                    sfPpPool[last].next = i;
                }
                n++;
                SfParticleActiveCount++;
                last = i;
                if (n == count) {
                    break;
                }
            }
        }
        if (first >= 0) {
            if (flags == 0) {
                sfPpPool[last].next = -1;
                particleGroupAdd((uint8_t *)found);
            } else {
                sfPpPool[last].next = found->head;
            }
            found->head = first;
            if (SfHalf_801166EC < last) {
                SfHalf_801166EC = last;
            }
        } else {
            return 0;
        }
    }
    return (uint8_t *)found;
}
#ifndef SF_PS1_MATCHING
#undef sfPpPool
#endif

/* 0x800CC214: InitPointSources (prototype and demo MAP name). Walks the point-source list, skipping nodes without a frame, and fills the point-source array with the frame position relative to the camera, the colour and the falloff, records whether Gabe is in camera and stores the active count in gPointSourceHMD. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InitPointSources(void *anim)
{
    typedef struct SfIpsFrame { int16_t m[9]; int16_t pad; int32_t t[3]; } SfIpsFrame;
    typedef struct SfIpsAnim {
        uint8_t pad_00[12];
        SfIpsFrame *frame;
        uint8_t pad_10[4];
        int16_t unk14;
        uint8_t pad_16[6];
        int16_t *color;
    } SfIpsAnim;
    typedef struct SfIpsSource {
        uint32_t pad_0;
        SfIpsFrame *frame;
        void *anim;
        int32_t color;
        int16_t pos[3];
        int16_t radius;
        int32_t count;
        int32_t sum[3];
        SfIpsAnim *anim2;
    } SfIpsSource;
    typedef struct SfIpsNode { SfIpsSource *data; uint32_t pad; struct SfIpsNode *next; } SfIpsNode;
    extern SfIpsSource gPointSourceArray[];
#ifdef SF_PS1_MATCHING
    extern int32_t sfIpsCount __asm__("gPointSourceCount");
    extern SfIpsNode *sfIpsList __asm__("gPointSourceList");
    extern SfIpsAnim sfIpsCameraAnim __asm__("gCameraAnim");
    extern SfIpsFrame *sfIpsCameraFrame[] __asm__("gCameraArray");
#else
#define sfIpsCount (*(int32_t *)sf_draft_guest_ptr(0x801164C4u))
#define sfIpsList (*(SfIpsNode **)sf_draft_guest_ptr(0x80116478u))
#define sfIpsCameraAnim (*(SfIpsAnim *)sf_draft_guest_ptr(0x80128DC0u))
#define sfIpsCameraFrame ((SfIpsFrame **)sf_draft_guest_ptr(0x8012D698u))
#endif
    extern uint8_t gGabeInCamera;
    extern int32_t gPointSourceHMD;
    SfIpsNode *node = sfIpsList;
    SfIpsSource *p;
    SfIpsSource *ps;
    SfIpsFrame *frame;
    int16_t *color;
    int32_t cnt;
    int32_t i;

    for (i = 0; i < sfIpsCount; i++) {
        p = &gPointSourceArray[i];
        if (p->anim2 != 0) {
            cnt = p->count;
            color = p->anim2->color;
            if (cnt != 0 && (i != 0 || gGabeInCamera)) {
                color[2] = p->sum[0] / cnt * 8 + 500;
                color[3] = p->sum[1] / cnt * 8 + 500;
                color[4] = p->sum[2] / cnt * 8 + 500;
            }
        }
    }
    gPointSourceArray[0].anim = anim;
    sfIpsCount = 2;
    gPointSourceArray[0].anim2 = anim;
    gPointSourceArray[1].anim = &sfIpsCameraAnim;
    gPointSourceArray[1].anim2 = 0;
    sfIpsCameraAnim.unk14 = 0;
    sfIpsCameraAnim.frame = sfIpsCameraFrame[0];
    while (node != 0 && sfIpsCount + 1 < 10) {
        ps = node->data;
        frame = ps->frame;
        if (frame != 0) {
            ps->pos[0] = frame->t[0];
            ps->pos[1] = frame->t[1];
            ps->pos[2] = frame->t[2];
            ps->anim = 0;
            ps->anim2 = 0;
            gPointSourceArray[sfIpsCount++] = *ps;
        }
        node = node->next;
    }
    gPointSourceHMD = sfIpsCount;
}
#ifndef SF_PS1_MATCHING
#undef sfIpsCount
#undef sfIpsList
#undef sfIpsCameraAnim
#undef sfIpsCameraFrame
#endif

/* 0x800C8EE8: EGSDisplaySortFade (prototype and demo MAP name). On the first call after a fade request builds the two full-screen fade tiles and their draw-mode packets; then steps the fade level (gFadeRGB, demo MAP 0x80115542) by the fade rate (gFadeRate, demo MAP 0x80115540) between the ambient level and 255, invoking the fade callback when the fade completes, and links the current buffer's tile and draw-mode packet into the ordering table. Retail forces full white while the retail-only frame counter word is below 8. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void EGSDisplaySortFade(uint32_t **ot)
{
    typedef struct SfSfTile { uint32_t tag; uint8_t r0, g0, b0, code; int16_t x0, y0, w, h; } SfSfTile;
    typedef struct SfSfMode { uint32_t tag; uint32_t code[2]; } SfSfMode;
    extern int16_t SfDisplayBufferIndex;
    extern uint8_t SfByte_801164ED;
    extern int16_t SfHalf_801164DA;
    extern int16_t SfHalf_801164D8;
    extern int32_t SfWord_80116448;
#ifdef SF_PS1_MATCHING
    extern SfSfTile SfFadeTiles[];
    extern SfSfMode SfFadeModes[];
#else
#define SfFadeTiles ((SfSfTile *)sf_draft_guest_ptr(0x801223C8u))
#define SfFadeModes ((SfSfMode *)sf_draft_guest_ptr(0x801223E8u))
#endif
    extern void SetDrawMode(void *p, int dfe, int dtd, int tpage, void *tw);
    extern void sub_800CA6EC(void);
    uint32_t *otp = ot[1];
    SfSfTile *tile = &SfFadeTiles[SfDisplayBufferIndex];
    SfSfMode *mode = &SfFadeModes[SfDisplayBufferIndex];
    int32_t ambient = gAmbientLightBytes[0];
    int32_t i;
    int32_t c;
    SfSfTile *t;
    SfSfMode *m;

    if (SfByte_801164ED) {
        SfByte_801164ED = 0;
        SfHalf_801164DA = ambient;
        for (i = 0; i < 2; i++) {
            m = &SfFadeModes[i];
            t = &SfFadeTiles[i];
            *((uint8_t *)t + 3) = 3;
            t->code = 0x60;
            t->x0 = -0xD0;
            t->y0 = -0x88;
            t->w = 0x1A0;
            t->h = 0x110;
            t->code |= 2;
            SetDrawMode(m, 0, 1, GetTPage(1, 2, 0, 0) & 0xFFFF, 0);
        }
    }
    if ((SfHalf_801164DA == 0xFF && SfHalf_801164D8 > 0) || (SfHalf_801164DA == ambient && SfHalf_801164D8 < 0)) {
        sub_800CA6EC();
        c = SfHalf_801164DA;
    } else {
        SfHalf_801164DA += SfHalf_801164D8;
        if (SfHalf_801164DA >= 0x100) {
            SfHalf_801164DA = 0xFF;
        } else if (SfHalf_801164DA < ambient) {
            SfHalf_801164DA = ambient;
        }
        if (SfWord_80116448 < 8) {
            c = 0xFF;
        } else if (SfHalf_801164D8 == 0) {
            c = ambient;
        } else {
            c = SfHalf_801164DA;
        }
    }
    tile->r0 = c;
    tile->g0 = c;
    tile->b0 = c;
    tile->tag = (tile->tag & 0xFF000000) | (*otp & 0xFFFFFF);
    *otp = (*otp & 0xFF000000) | ((uint32_t)(uintptr_t)tile & 0xFFFFFF);
    mode->tag = (mode->tag & 0xFF000000) | (*otp & 0xFFFFFF);
    *otp = (*otp & 0xFF000000) | ((uint32_t)(uintptr_t)mode & 0xFFFFFF);
}
#ifndef SF_PS1_MATCHING
#undef SfFadeTiles
#undef SfFadeModes
#endif

/* 0x800CBCB8: EGSDisplayRegisterHMDDamage (prototype and demo MAP name). For the camera target it refreshes the Gabe damage cache when empty or stale; then finds the cache entry for the animation frame, locates the hit vertex (by vertex search or bone normal, transforming the hit point by the bone matrix in the latter case) and inserts its id into the entry's sorted ten-slot damage list, returning 1 when added. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t EGSDisplayRegisterHMDDamage(void *anim, int32_t bone, int32_t *in, int32_t *out, uint8_t byVertex)
{
    typedef struct SfRhMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfRhMatrix;
    typedef struct SfRhHmd { uint8_t pad_0[16]; SfGabeCache *cache; } SfRhHmd;
    typedef struct SfRhModel { uint8_t pad_0[32]; SfRhHmd *info; } SfRhModel;
    typedef struct SfRhAnim { uint8_t pad_0[16]; SfRhModel *model; uint32_t pad_14; uint8_t *key; } SfRhAnim;
    typedef struct SfRhCamera { uint8_t pad_0[0x9C]; SfRhAnim *ref; } SfRhCamera;
#ifdef SF_PS1_MATCHING
    extern SfRhCamera sfRhCamera[] __asm__("gCameraArray");
#else
#define sfRhCamera ((SfRhCamera *)sf_draft_guest_ptr(0x8012D698u))
#endif
#ifdef SF_PS1_MATCHING
    extern SfGabeCache SfGabeCacheAddress[];
#else
#define SfGabeCacheAddress (&sfGabeCache8)
#endif
    extern uint32_t EGSDisplayFindAnimBoneVertexNearAndFacing(void *anim, int32_t bone, int32_t *in, int32_t *out);
    extern uint32_t EGSDisplayFindHMDBoneNormalFacing(void *hmd, int32_t bone, int32_t *in, void *anim);
    SfRhHmd *hmd = ((SfRhAnim *)anim)->model->info;
    SfGabeCache *list = hmd->cache;
    SfGabeEntry *e;
    SfRhMatrix *m;
    uint32_t found;
    uint32_t id;
    int32_t i;
    int32_t j;
    int32_t n;
    int32_t k;

    if (anim == (void *)sfRhCamera[0].ref) {
        if (sfGabeCache8.count == 0 || gGabeCacheEntry[0].frame != ((SfRhAnim *)anim)->key) {
            InitGabeDamage();
        }
        list = SfGabeCacheAddress;
    }
    GsSetProjection(300);
    if (list == 0) {
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        e = &list->entries[i];
        if (e->frame == ((SfRhAnim *)anim)->key) {
            m = ((SfRhMatrix **)e->frame)[bone];
            found = byVertex ? EGSDisplayFindAnimBoneVertexNearAndFacing(anim, bone, in, out)
                             : EGSDisplayFindHMDBoneNormalFacing(hmd, bone, in, anim);
            if (found == 0) {
                return 0;
            }
            id = found;
            j = 0;
            n = e->count;
            if (!byVertex) {
                ApplyMatrixLV((SfMatrix32 *)m, (const SfVector3 *)in, (SfVector3 *)out);
                out[0] += m->t[0];
                out[1] += m->t[1];
                out[2] += m->t[2];
                out[1] = -out[1];
            }
            if (n == 10) {
                return 0;
            }
            for (; j < n; j++) {
                if (id == (uint32_t)e->list[j]) {
                    return 0;
                }
                if (id < (uint32_t)e->list[j]) {
                    break;
                }
            }
            for (k = n; j < k; k--) {
                e->list[k] = e->list[k - 1];
            }
            e->list[j] = id;
            e->count++;
            return 1;
        }
    }
    return 0;
}
#ifndef SF_PS1_MATCHING
#undef sfRhCamera
#undef SfGabeCacheAddress
#endif

/* 0x8002FD18: SniperCheckHits (prototype and demo MAP name). Walks the sorted LOS hits for the sniper shot: records the first non-object blocker, stops at the first hit that is not a live character, and for a character hit runs the bone LOS test; on a bone hit it records the hit bones and object, shows or refreshes the head-shot marker for a head hit with a head-shot-capable weapon, and flags the object as shot. Characters whose boxes were hit without a bone hit are recorded as the box hit and have their shot flags cleared. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SniperCheckHits(int32_t weapon)
{
    extern uint32_t losSortedCount[];
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfSchSorted[] __asm__("losHitsSorted");
#else
    extern uint8_t **SfHostLosHitsSorted(void);
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define sfSchSorted (SfHostLosHitsSorted())
#endif
    extern int32_t gSniperBonesHit;
    extern void *losBlocker;
    extern uint32_t gSniperMode;
    extern uint32_t HMDLOSLoop(uint8_t *gobj);
    extern uint16_t TextAddMarker(uint16_t marker, char *str, int32_t ticks, void *sprites);
    extern int16_t gSniperGobjHit;
    extern int16_t gSniperGobjBoxHit;
    extern uint16_t SfHalf_80115E98;
    extern char *gHeadShotMsg[];
    typedef struct SfSchWeapon { uint8_t pad_0[9]; uint8_t headshot; uint8_t pad_a[22]; } SfSchWeapon;
#ifdef SF_PS1_MATCHING
    extern SfSchWeapon sfSchWeapon[] __asm__("gWeaponInfo");
#else
    extern uint8_t gWeaponInfo[];
#define sfSchWeapon ((SfSchWeapon *)(void *)gWeaponInfo)
#endif
    extern void sub_80086540(uint16_t marker, int32_t ticks);
    int32_t count = losSortedCount[0];
    int32_t i;
    uint8_t *hit;
    uint8_t *obj;
    int32_t id;
    uint32_t bones;

    gSniperBonesHit = 0;
    gSniperGobjHit = -1;
    gSniperGobjBoxHit = -1;
    for (i = 0; i < count; i++) {
        hit = sfSchSorted[i];
        id = -1;
        if (hit != 0 && *(int32_t *)(hit + 8) == 1) {
            id = *(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3FF;
        }
        if (*(int32_t *)(hit + 8) != 2) {
            losBlocker = hit;
        }
        if (id == -1) {
            if (*(int32_t *)(hit + 8) == 2) {
                continue;
            }
            break;
        }
        obj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
        if (obj[34] != 2) {
            break;
        }
        *(uint32_t *)(*(uint8_t **)(obj + 20) + 212) &= 0xFFFF3FFF;
        bones = HMDLOSLoop(*(uint8_t **)(obj + 8));
        if (bones != 0) {
            gSniperBonesHit = bones;
            gSniperGobjHit = id;
            if ((bones & 1) && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0 && gSniperMode == 1
                && sfSchWeapon[weapon].headshot != 0 && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) != 32767) {
                if (SfHalf_80115E98 == 0xFFFF) {
                    SfHalf_80115E98 = TextAddMarker((uint16_t)id, gHeadShotMsg[0], 8, 0);
                } else {
                    sub_80086540(SfHalf_80115E98, 8);
                }
                *(uint32_t *)(*(uint8_t **)(obj + 20) + 212) |= 0x8000;
            }
            *(uint32_t *)(*(uint8_t **)(obj + 20) + 212) |= 0x4000;
            break;
        }
        {
            uint32_t *flags = (uint32_t *)(*(uint8_t **)(obj + 20) + 212);
            uint32_t value = *flags;
            gSniperGobjBoxHit = id;
            *flags = value & 0xFFFF3FFF;
        }
    }
}
#ifndef SF_PS1_MATCHING
#undef sfSchWeapon
#undef sfSchSorted
#endif

/* 0x80058BC0: NPCPutFireOnNPCMove (prototype and demo MAP name). Per-tick update of the flames on a burning character: for a character with an NPC block it shows the flames once (sub_8005898C, demo MAP NPCPutFireOnNPCShow), posts the on-fire alert message when the player is not burning, the character still has fire particles (sub_800501F8, demo MAP ParticleIsNPCOnFire) and its heat is below 128, refreshes the fire timer of a living character and moves one tick-selected flame; otherwise it moves all four. Each flame follows a random bone from its bone-table row, and flames of dead characters (or of a player whose fire is going out) are faded. When the last move reports done the NPC burning flag is cleared. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCPutFireOnNPCMove(int32_t id)
{
    typedef struct SfFireFrame { uint8_t pad_0[20]; int32_t x; int32_t y; int32_t z; } SfFireFrame;
    typedef struct SfFireAnim { uint8_t pad_0[24]; SfFireFrame **frames; } SfFireAnim;
    typedef struct SfFireHealth { uint8_t pad_0[8]; int16_t health; } SfFireHealth;
    typedef struct SfFireNpc { uint8_t pad_0[32]; uint32_t flags; uint8_t pad_24[8]; int16_t heat; uint8_t pad_2e[6]; int16_t timer; } SfFireNpc;
    typedef struct SfFireGobj { uint8_t pad_0[8]; SfFireAnim *anim; uint8_t pad_c[12]; SfFireHealth *healthInfo; SfFireNpc *npc; } SfFireGobj;
    typedef struct SfFirePos { int32_t x; int32_t y; int32_t z; } SfFirePos;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfFireObjects[] __asm__("gameObjectsInfo");
#define SF_FIRE_OBJECTS sfFireObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_FIRE_OBJECTS ((uint8_t *)gameObjectsInfo)
#endif
    extern uint8_t gPlayerOnFireFlag;
    extern uint8_t bone[][4];
    extern int32_t gPlayerOffset;
    extern uint32_t gExeTick;
    extern int rand(void);
    extern void sub_8005898C(int32_t id);
    extern int32_t sub_800501F8(int16_t id);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
#ifdef SF_PS1_MATCHING
    extern int32_t ParticleNPCFireMove(int16_t id, SfFirePos *pos, int32_t size);
#else
#define ParticleNPCFireMove(id, pos, size) ParticleNPCFireMove((uint16_t)(id), (int32_t *)(void *)(pos))
#endif
    extern void ParticleNPCFireFade(int32_t id);
    SfFireGobj *obj = *(SfFireGobj **)(SF_FIRE_OBJECTS + id * 76 + 52);
    int32_t done = 0;
    int32_t i;
    int32_t last;
    SfFirePos pos;
    int16_t pid;

    if (obj->npc != NULL) {
        if (!(obj->npc->flags & 4)) {
            sub_8005898C(id);
        }
        if (!gPlayerOnFireFlag && sub_800501F8(id) && obj->npc->heat < 128) {
            SysPostMessage(13, 4, 666, gPlayerOffset, 0, 0, 0, 0);
        }
        if (obj->healthInfo->health != -1) {
            obj->npc->timer = 100;
        }
        last = (gExeTick + id) & 3;
        i = last;
    } else {
        i = 0;
        last = 3;
    }
    for (; i <= last; i++) {
        pos.x = obj->anim->frames[bone[i][rand() & 3]]->x;
        pos.y = obj->anim->frames[bone[i][rand() & 3]]->y;
        pos.z = obj->anim->frames[bone[i][rand() & 3]]->z;
        pos.y = -pos.y;
        pid = id | (i << 12);
        done = ParticleNPCFireMove(pid, &pos, 0);
        if (obj->healthInfo->health == -1 || (id == gPlayerOffset && gPlayerOnFireFlag == 2)) {
            ParticleNPCFireFade(pid);
        }
    }
    if (done && obj->npc != NULL) {
        obj->npc->flags &= ~2;
    }
}

/* 0x80056994: NPCInitHostageTaker (prototype and demo MAP name). Toggles the hostage-taker state of a character: entering sets the hostage flags and fog level, leaving clears them and plays the release sound. Then it names the taker, targets its linked object and walks the linked object chain, toggling each living linked character between held (armoured, health 50) and released (release animation and fog by NPC kind), resetting its awareness and marking it activated. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCInitHostageTaker(int32_t id)
{
    typedef struct SfHtHealth { uint8_t pad_0[6]; int16_t armor; int16_t health; } SfHtHealth;
    typedef struct SfHtNpc { uint8_t pad_0[32]; uint32_t flags; uint8_t pad_24[33]; uint8_t b45; uint8_t pad_46; uint8_t nameMsgId; uint8_t awareness; uint8_t pad_49[9]; uint8_t kind; } SfHtNpc;
    typedef struct SfHtTarget { int16_t targetId; } SfHtTarget;
    typedef struct SfHtGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[8]; void *move; uint8_t pad_10[4]; SfHtTarget *target; SfHtHealth *healthInfo; SfHtNpc *npc; uint8_t pad_20; uint8_t fog; uint8_t pad_22; uint8_t flags23; } SfHtGobj;
    typedef struct SfHtRecord { uint8_t pad_0[48]; int32_t refId; SfHtGobj *runtime; uint8_t pad_38[20]; } SfHtRecord;
#ifdef SF_PS1_MATCHING
    extern SfHtRecord *sfHtObjects[] __asm__("gameObjectsInfo");
#define SF_HT_OBJECTS sfHtObjects[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_HT_OBJECTS ((SfHtRecord *)(void *)gameObjectsInfo)
#endif
    extern void NPCSound(int32_t sound, void *pos, int32_t volume, int32_t id);
    extern void CASRequestAction(int32_t id, int32_t action);
    SfHtGobj *cur = SF_HT_OBJECTS[id].runtime;
    SfHtNpc *npc = cur->npc;
    uint32_t flags = npc->flags;
    int32_t ref;
    SfHtHealth *health;
    SfHtGobj *taker = cur;

    if (!(flags & 0x80000)) {
        npc->flags = flags | 0x10;
        cur->npc->flags |= 0x80000;
        cur->fog = 100;
    } else {
        npc->flags = flags & ~0x10;
        cur->npc->flags &= ~0x80000;
        NPCSound(5, cur->move, 32000, cur->id);
    }
    taker->npc->nameMsgId = 99;
    taker->target->targetId = SF_HT_OBJECTS[cur->id].refId;
do {
next:
    ref = SF_HT_OBJECTS[cur->id].refId;
    if (ref >= 0) {
        cur = SF_HT_OBJECTS[ref].runtime;
        npc = cur->npc;
        if (npc != NULL) {
        if (cur->healthInfo->health > 0) {
            if (!(npc->flags & 0x80000)) {
                npc->flags |= 0x80000;
            } else {
                npc->flags &= ~0x80000;
            }
            if (cur->npc->flags & 0x80000) {
                cur->npc->flags |= 0x400000;
                health = cur->healthInfo;
                cur->fog = 1;
                health->armor = 50;
                health->health = 50;
            } else {
                cur->npc->flags &= ~0x400000;
                CASRequestAction(cur->id, 87);
                if (cur->npc->kind != 4) {
                    cur->fog = 0;
                } else {
                    cur->fog = 80;
                }
                cur->flags23 |= 8;
            }
            cur->npc->nameMsgId &= ~1;
            cur->npc->awareness = 0;
            cur->npc->b45 = 0;
            cur->npc->flags |= 8;
            cur->npc->flags |= 0x8000;
        }
        goto next;
        }
    }
    } while (0);
}

/* 0x80016568: SysPlayMovie (prototype and demo MAP name). Starts an FMV: hides movie text, releases the stream lock (stopping XA or cycling the terrain stream), loads MOVIE.OVL, sets the stream sector count, stops a movie already playing, builds the CD path (adding the MOVIES directory to bare names), copies the request into the movie state, sizes the decode heap for half or full size and opens the movie from the CD. On success it fades and starts playback through SysPlayMovieCB; on failure it clears the playing flag, fades, pops the movie system state and runs the stop routine. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SysPlayMovie(uint8_t *info)
{
    typedef struct SfMovieRequest { char name[128]; int16_t width; int16_t height; int16_t channel; int16_t halfSize; uint8_t trueColor; uint8_t pad_89[11]; int32_t bufferSize; uint8_t playing; uint8_t pad_99[3]; } SfMovieRequest;
    extern SfMovieRequest SfData_8013D4C0;
    extern uint8_t sf_upstream_heap_boundary[];
    extern uint8_t gUsePCFiles;
    extern char SfData_80010050[];
    extern char SfData_800100A8[];
    extern char SfData_800100B4[];
    extern char SfData_80115C70[];
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buffer, const char *format, ...);
#define SF_MOVIE_SPRINTF(out, format, a, b) sprintf(out, format, a, b)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_MOVIE_SPRINTF(out, format, a, b) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), (uint32_t)(uintptr_t)(b), 0, 0)
#endif
    extern void EGSDisplayTextOverMovies(uint8_t on);
    extern void InterfaceWeaponSelect(uint8_t held, int32_t dir);
    extern int32_t StreamLock(void);
    extern int32_t SysSoundIsXAPlaying(void);
    extern void SysStopXA(void);
    extern void PauseTerrainStream(void);
    extern void UnpauseTerrainStream(void);
    extern void SysLoadTextureCacheOverlay(const char *name, uint32_t flags);
    extern int32_t EGSDeviceGraphicsSetColorMode(int32_t mode);
    extern void SysStatePop(void);
    extern int32_t MovieSetStreamBufferNumSectors(int32_t sectors);
    extern void SysStopMovie(void);
    extern int32_t EGSFileSearchCD(int32_t *pos, char *path);
    extern uint32_t MovieSetDoubleDecodeBuffers(uint8_t enable);
    extern int32_t MovieOpen(char *path, int32_t channel, int32_t halfSize, int32_t a3, void (*done)(void), uint8_t *buf, int32_t size);
    extern void EGSDisplayFadeFull(void);
    extern void SysPlayMovieCB(void);
#ifdef SF_PS1_MATCHING
    extern int32_t sfPlayState __asm__("sf_stream_system_state");
#else
#define sfPlayState ((int32_t)sf_stream_system_state[0])
#endif
    SfMovieRequest *req = (SfMovieRequest *)info;
    int32_t pos[6];
    char path[56];
    uint8_t *buf;
    int32_t err;

    err = 5;
    EGSDisplayTextOverMovies(0);
    InterfaceWeaponSelect(0, 0);
    buf = sf_upstream_heap_boundary;
    if (!(uint8_t)StreamLock()) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            SysStopXA();
        } else {
            PauseTerrainStream();
            UnpauseTerrainStream();
            StreamLock();
        }
    }
    SysLoadTextureCacheOverlay(SfData_80010050, 0);
    MovieSetStreamBufferNumSectors(25);
    if (SfData_8013D4C0.playing) {
        SysStopMovie();
        SfData_8013D4C0.playing = 0;
    }
    SF_MOVIE_SPRINTF(path, SfData_800100A8, (req->name[0] != '\\' && req->name[0] != '/') ? SfData_800100B4 : SfData_80115C70, req);
    SfData_8013D4C0 = *req;
    if (gUsePCFiles) {
        err = 5;
    } else if (EGSFileSearchCD(pos, path) != 0) {
        MovieSetDoubleDecodeBuffers(0);
        if (req->trueColor) {
            EGSDeviceGraphicsSetColorMode(1);
        }
        if (req->halfSize) {
            SfData_8013D4C0.bufferSize = 0x20F58;
        } else {
            SfData_8013D4C0.bufferSize = 0x25D78;
        }
        err = MovieOpen(path, req->channel, req->halfSize, -1, SysStopMovie, buf, SfData_8013D4C0.bufferSize);
    }
    if (err == 0) {
        if (sfPlayState != 4) {
            EGSDisplayFadeFull();
        }
        SysPlayMovieCB();
        return;
    }
    SfData_8013D4C0.playing = 0;
    if (sfPlayState != 4) {
        EGSDisplayFadeFull();
    }
    if (sfPlayState == 3) {
        SysStatePop();
    }
    SysStopMovie();
}

/* 0x800167EC: SysExeTickQueueInit (prototype and demo MAP name). Clears the exe-tick timer list and all 16 timer slots (callback, ticks and argument). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SysExeTickQueueInit(void)
{
    typedef struct SfExeTickTimer { void *callback; int32_t ticks; int32_t arg; } SfExeTickTimer;
    extern void *exeTickTimerList;
    extern SfExeTickTimer SfSysExeTickQueue[];
    int32_t i;

    exeTickTimerList = NULL;
    for (i = 0; i < 16; i++) {
        SfSysExeTickQueue[i].callback = NULL;
        SfSysExeTickQueue[i].ticks = 0;
        SfSysExeTickQueue[i].arg = 0;
    }
}

/* 0x80044E68: iInterfaceDoSniffer (prototype and demo MAP name). Bomb sniffer HUD update: projects the bomb position to the screen and derives a lock distance when it is near the centre, clamps it around the current bracket half-width, shows the sniffer-lock text (with noise) while locked and flashes the bracket colour, removes the text otherwise, recolours all 18 bracket lines (inside SfTargetCursorPolys) when the colour changes and slides the two bracket halves and their end caps by the change. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void iInterfaceDoSniffer(void)
{
    typedef struct SfSniffLine { uint8_t pad_0[12]; int32_t color; union { int32_t w; uint16_t h; } x0; uint16_t x1; uint8_t pad_16[2]; } SfSniffLine;
    typedef struct SfSniffVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfSniffVec;
    extern SfSniffVec mBombPosition;
    extern uint16_t SfHalf_80115F8A;
    extern char *SfWord_80116370[];
    extern uint8_t gSpareTextWindow;
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern void TextRemoveString(int32_t id);
    extern void EGSDisplayTransformWorldPointToScreen(SfSniffVec *point, uint32_t camera, SfSniffVec *out);
#ifdef SF_PS1_MATCHING
    extern SfSniffLine sfSniffPolys[] __asm__("SfTargetCursorPolys");
    extern uint32_t *sfSniffCamera[] __asm__("gCamera");
    extern uint32_t sfSniffTick[] __asm__("gSystemTick");
#define SF_SNIFF_CAMERA (*sfSniffCamera[0])
#define SF_SNIFF_TICK sfSniffTick[0]
#else
    extern uint32_t SfTargetCursorPolys[];
    extern uint32_t gSystemTick[];
#define sfSniffPolys ((SfSniffLine *)(void *)SfTargetCursorPolys)
#define SF_SNIFF_CAMERA (*(uint32_t *)(void *)gCamera)
#define SF_SNIFF_TICK gSystemTick[0]
#endif
    SfSniffVec scr;
    int32_t color = 0x404DAEFF;
    int32_t dist;
    int32_t half;
    int32_t i;
    SfSniffLine *lines;

    if (mBombPosition.x != 0 || mBombPosition.y != 0 || mBombPosition.z != 0) {
        EGSDisplayTransformWorldPointToScreen(&mBombPosition, SF_SNIFF_CAMERA, &scr);
        dist = 0;
        if (scr.z > 0 && (scr.x < 0 ? -scr.x : scr.x) < 51) {
            dist = -((scr.y < 0 ? -scr.y : scr.y) < 21) & 30;
        }
    } else {
        dist = 0;
    }
    lines = &sfSniffPolys[10];
    half = (int16_t)(sfSniffPolys[10].x0.w - sfSniffPolys[17].x0.w) / 2;
    if (half + 5 < dist) {
        dist = half + 5;
    }
    dist = (dist < half - 5) ? half - 5 : dist;
    if (dist == 30) {
        if (SF_SNIFF_TICK & 4) {
            color = 0x40070EDB;
        }
        if (SfHalf_80115F8A == 0xFFFF) {
            SfHalf_80115F8A = TextAddString(gSpareTextWindow, SfWord_80116370[0], -1, 0);
            TextStringMakeNoise(SfHalf_80115F8A, 1);
        }
    } else if (SfHalf_80115F8A != 0xFFFF) {
        TextRemoveString(SfHalf_80115F8A);
        SfHalf_80115F8A = 0xFFFF;
    }
    dist -= half;
    if (lines->color != color) {
        for (i = 17; i >= 0; i--) {
            lines[i].color = color;
        }
    }
    if (dist != 0) {
        for (i = 0; i < 5; i++) {
            lines[i].x0.h += dist;
            lines[i].x1 += dist;
        }
        for (i = 5; i < 10; i++) {
            lines[i].x0.h -= dist;
            lines[i].x1 -= dist;
        }
        ((SfSniffLine *)((uint8_t *)sfSniffPolys + 144))->x1 += dist;
        sfSniffPolys[7].x1 -= dist;
        sfSniffPolys[8].x0.h += dist;
        sfSniffPolys[8].x1 += dist;
        sfSniffPolys[9].x0.h -= dist;
        sfSniffPolys[9].x1 -= dist;
    }
}

/* 0x80034450: TargetViewConeCheck (prototype and demo MAP name). View-cone test from a position along a direction to a point: returns 0 beyond the range; otherwise compares the yaw to the point with the facing yaw (wrapped to +/-2048) and returns 1 inside half the field of view, or 2 for the player just outside it when holding a kind-1 weapon or closer than 641 and within 1024. For the player with a kind-2 weapon outside target mode it also checks the pitch against half the field of view and reports 0 when that fails. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t TargetViewConeCheck(int32_t id, SfFixVector3 *from, SfFixVector3 *dir, int32_t range, int32_t fov, SfFixVector3 *to)
{
    typedef struct SfConeWeapon { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[16]; } SfConeWeapon;
    typedef struct SfConeVec { int32_t x; int32_t y; int32_t z; } SfConeVec;
    typedef struct SfConeAngles { int32_t dirYaw; int32_t toYaw; int32_t dYaw; int32_t dirPitch; int32_t toPitch; int32_t dPitch; } SfConeAngles;
#ifdef SF_PS1_MATCHING
    extern SfConeWeapon sfConeWeapon[] __asm__("gWeaponInfo");
    extern int32_t sfConeCurrent __asm__("gCurrentWeapon");
#else
    extern uint8_t gWeaponInfo[];
    extern int32_t gCurrentWeapon[];
#define sfConeWeapon ((SfConeWeapon *)(void *)gWeaponInfo)
#define sfConeCurrent (gCurrentWeapon[0])
#endif
    extern int32_t gPlayerOffset;
    extern uint8_t SfByte_80116B7C;
    int32_t dist;
    int32_t result;
    uint8_t visible;
    int32_t d;

    result = 0;
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)from, (uint32_t)(uintptr_t)to, (uint32_t)(uintptr_t)&dist);
    visible = 1;
    if (dist < range) {
        SfConeVec diff;
        SfConeAngles a;
        int32_t *yaw = &a.dirYaw;

        *yaw = ratan2(dir->x, dir->z);
        diff.x = to->x - from->x;
        diff.y = to->y - from->y;
        diff.z = to->z - from->z;
        a.toYaw = ratan2(diff.x, diff.z);
        a.dYaw = a.toYaw - a.dirYaw;
        if (a.dYaw > 2048) {
            a.dYaw -= 4096;
        } else if (a.dYaw < -2048) {
            a.dYaw += 4096;
        }
        if (id == gPlayerOffset && ((sfConeWeapon[sfConeCurrent].flags >> 3) & 7) == 2 && !SfByte_80116B7C) {
            EGSGeometryINT_VectorGetAngleFromXZPlane(&dir->x, &a.dirPitch);
            EGSGeometryINT_VectorGetAngleFromXZPlane(&diff.x, &a.toPitch);
            a.dPitch = a.toPitch - a.dirPitch;
            if (a.dPitch > 2048) {
                a.dPitch -= 4096;
            } else if (a.dPitch < -2048) {
                a.dPitch += 4096;
            }
            if (abs(a.dPitch) > fov >> 1) {
                visible = 0;
            }
        }
        d = abs(a.dYaw);
        if (fov >> 1 >= d) {
            result = 1;
        } else if (id == gPlayerOffset && (((sfConeWeapon[sfConeCurrent].flags >> 3) & 7) == 1 || dist < 641) && d < 1025) {
            result = 2;
        }
    }
    if (!visible) {
        result = 0;
    }
    return result;
#undef sfConeWeapon
#undef sfConeCurrent
}

/* 0x800258B4: PlayerChangeWpnCAS (prototype and demo MAP name). Weapon-change action callback: releases an active taser on the player (sub_80046A74, demo MAP WeaponTaser), then for the holster action (37) clears the weapon selection (InterfaceWeaponSelect), drops the flashlight (sub_80024190), swaps the weapon model and requests the draw action for the weapon hold type (38, 39, 40 or 41; the kind-21 weapon also drives its owner action 43 and relights the flashlight). For the sniper exit action (52) it leaves sniper mode when it is on, clears the zoom state and reselects the weapon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PlayerChangeWpnCAS(int16_t id, int32_t action)
{
    typedef struct SfWpnGobj { uint8_t pad_0[2]; int16_t owner; uint8_t pad_4[12]; uint32_t *flags; } SfWpnGobj;
    typedef struct SfWpnInfo { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[16]; } SfWpnInfo;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfWpnObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfWpnCurrent[] __asm__("gCurrentWeapon");
#define SF_WPN_OBJECTS sfWpnObjects[0]
#define SF_WPN_CURRENT sfWpnCurrent[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gCurrentWeapon[];
#define SF_WPN_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_WPN_CURRENT gCurrentWeapon[0]
#endif
#ifdef SF_PS1_MATCHING
    extern SfWpnInfo sfWpnInfo[] __asm__("gWeaponInfo");
#else
    extern uint8_t gWeaponInfo[];
#define sfWpnInfo ((SfWpnInfo *)(void *)gWeaponInfo)
#endif
    extern int32_t gPlayerOffset;
    extern int16_t particleTaserState;
    extern int32_t gPlayerFlashlight;
    extern int32_t SfWord_80127DA0;
    extern void sub_80046A74(SfWpnGobj *obj, int32_t arg);
    extern uint8_t SniperSetMode(uint8_t on);
    extern void InterfaceWeaponSelect(uint8_t held, int32_t dir);
    extern void sub_80024190(int32_t on);
    extern void WeaponReplace(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
#define SF_WPN_RECORD(i) (SF_WPN_OBJECTS + (i) * 76)
#define SF_WPN_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    SfWpnGobj *obj = *(SfWpnGobj **)(SF_WPN_RECORD(id) + 52);
    uint32_t flags;
    int32_t kind;

    if ((obj->owner != gPlayerOffset ? SF_WPN_INDEX(SF_WPN_RECORD(obj->owner)) : SF_WPN_CURRENT) == 14
        && id == gPlayerOffset && particleTaserState != 0) {
        sub_80046A74(obj, 0);
    }
    if (action != 37) {
        if (action == 52) {
        flags = *obj->flags;
        if ((flags & 0x1000200) != 0x1000200) {
            if (flags & 0x200) {
                SniperSetMode(0);
            }
            SfWord_80127DA0 = 0;
            InterfaceWeaponSelect(1, 0);
        }
        }
    } else {
        if (id == gPlayerOffset) {
            InterfaceWeaponSelect(0, 0);
            if (gPlayerFlashlight != 0) {
                sub_80024190(0);
            }
        }
        WeaponReplace((uint8_t *)obj);
        kind = (sfWpnInfo[SF_WPN_INDEX(SF_WPN_RECORD(obj->owner))].flags >> 3);
        kind &= 7;
        switch (kind) {
        case 0:
            CASRequestAction(id, 38);
            break;
        case 4:
            CASRequestAction(id, 39);
            break;
        case 1:
            if (SF_WPN_INDEX(SF_WPN_RECORD(obj->owner)) == 21) {
                CASRequestAction(obj->owner, 43);
                sub_80024190(1);
            }
            CASRequestAction(id, 40);
            break;
        case 2:
            CASRequestAction(id, 41);
            break;
        }
    }
#undef SF_WPN_RECORD
#undef SF_WPN_INDEX
#undef SF_WPN_OBJECTS
#undef SF_WPN_CURRENT
#undef sfWpnInfo
}

/* 0x8003194C: TargetCalcProb (prototype and demo MAP name). Recomputes the hit probability of a character target: dropping the target (sub_80031918) when the character is dead or tased, clearing the 15 modifier slots and running the target modifier callbacks up to the first empty one, applying a darkness penalty against small dim targets (-20 for the player without the flashlight, -40 otherwise), adding the weapon accuracy and all modifiers, clamping at 0 and giving the player a floor of 15 in target mode with a kind-1 weapon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetCalcProb(int32_t id)
{
    typedef struct SfProbTarget {
        int16_t id; uint8_t pad_2[2]; uint32_t flags;
        void (*mods[10])(void *obj);
        uint8_t pad_30[4]; int16_t bonus[15]; uint8_t pad_4e[6]; int16_t prob;
    } SfProbTarget;
    typedef struct SfProbBounds { uint8_t pad_0[4]; int16_t x; int16_t y; int16_t z; } SfProbBounds;
    typedef struct SfProbModel { uint8_t pad_0[28]; SfProbBounds *bounds; } SfProbModel;
    typedef struct SfProbHealth { uint8_t pad_0[8]; int16_t health; } SfProbHealth;
    typedef struct SfProbGobj {
        uint8_t pad_0[2]; int16_t owner; uint8_t pad_4[4]; SfProbModel *model; uint8_t pad_c[8];
        SfProbTarget *target; SfProbHealth *health;
    } SfProbGobj;
    typedef struct SfProbWeapon { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[4]; uint8_t accuracy; uint8_t pad_15[11]; } SfProbWeapon;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfProbObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfProbCurrent[] __asm__("gCurrentWeapon");
#define SF_PROB_OBJECTS sfProbObjects[0]
#define SF_PROB_CURRENT sfProbCurrent[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gCurrentWeapon[];
#define SF_PROB_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_PROB_CURRENT gCurrentWeapon[0]
#endif
#define SF_PROB_RECORD(i) (SF_PROB_OBJECTS + (i) * 76)
#define SF_PROB_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#ifdef SF_PS1_MATCHING
    extern SfProbWeapon sfProbWeapon[] __asm__("gWeaponInfo");
    extern int16_t sfProbTaser __asm__("gTaserGobjID");
#else
    extern uint8_t gWeaponInfo[];
    extern int32_t gTaserGobjID;
#define sfProbWeapon ((SfProbWeapon *)(void *)gWeaponInfo)
#define sfProbTaser ((int16_t)gTaserGobjID)
#endif
    extern int32_t gPlayerOffset;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern void sub_80031918(SfProbTarget *target);
    SfProbGobj *obj = *(SfProbGobj **)(SF_PROB_RECORD(id) + 52);
    SfProbTarget *target = obj->target;
    SfProbGobj *other;
    int32_t penalty = 0;
    int16_t i;

    if (obj->health->health <= 0 || sfProbTaser == id) {
        sub_80031918(target);
        target->id = -1;
        return;
    }
    if (target->id < 0) {
        sub_80031918(target);
        return;
    }
    other = *(SfProbGobj **)(SF_PROB_RECORD(target->id) + 52);
    for (i = 0; i < 15; i++) {
        target->bonus[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        if (target->mods[i] == NULL) {
            break;
        }
        target->mods[i](obj);
    }
    if ((uint8_t)(((uint8_t *)other)[34] - 1) < 2
        && other->model->bounds->x + other->model->bounds->y + other->model->bounds->z < 1024) {
        if (obj->owner == gPlayerOffset) {
            if (gPlayerFlashlight == 0) {
                penalty = -20;
            }
        } else {
            penalty = -40;
        }
    }
    target->prob = (sfProbWeapon[obj->owner != gPlayerOffset ? SF_PROB_INDEX(SF_PROB_RECORD(obj->owner)) : SF_PROB_CURRENT].accuracy & 0x3F) + penalty;
    for (i = 0; i < 15; i++) {
        target->prob += target->bonus[i];
    }
    if (target->prob < 0) {
        target->prob = 0;
    }
    if (id == gPlayerOffset && target->prob < 15 && (target->flags & 2) && SfByte_80116B7C
        && ((sfProbWeapon[obj->owner != gPlayerOffset ? SF_PROB_INDEX(SF_PROB_RECORD(obj->owner)) : SF_PROB_CURRENT].flags >> 3) & 7) == 1) {
        target->prob = 15;
    }
#undef SF_PROB_RECORD
#undef SF_PROB_INDEX
#undef SF_PROB_OBJECTS
#undef SF_PROB_CURRENT
#undef sfProbWeapon
#undef sfProbTaser
}

/* 0x8006FED0: CollisionGobjBasicUpdate_Human (prototype and demo MAP name). Floor and wall collision for human characters: clamps the pending move against the floor (using the hip motion of the current animation frame), derives the ground normal from two edge samples (OuterProduct0) and refreshes the shadow matrix (sub_8009498C), applies slope push, bounce and friction to the acceleration, then runs the position/velocity/movement updates and the post-collision helpers sub_8006F8C0 and sub_8006FB70. The zero quad is the 16-byte constant at 0x800122B4. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void CollisionGobjBasicUpdate_Human(uint8_t *gobj)
{
    typedef struct SfHumQuad { int32_t x; int32_t y; int32_t z; int32_t w; } SfHumQuad;
    typedef struct SfHumChar {
        uint8_t opaque000[68];
        uint8_t dirty_044;
        uint8_t pad_045[3];
        SfHumQuad end0_048;
        SfHumQuad end1_058;
        int32_t len_068;
        SfHumQuad dir_06c;
        uint8_t opaque07c[48];
        int32_t push_z_0ac;
        int32_t push_y_0b0;
        uint8_t opaque0b4[128];
        uint8_t shadow_ok_134;
        uint8_t pad_135[3];
        int16_t shadow_138[16];
    } SfHumChar;
    typedef struct SfHumMove {
        SfHumQuad pos_000;
        uint8_t opaque010[64];
        SfHumQuad delta_050;
        SfHumQuad vel_060;
        SfHumQuad acc_070;
        uint8_t opaque080[140];
        SfHumQuad lowest_10c;
        uint8_t opaque11c[16];
        int32_t height_12c;
        uint8_t opaque130[16];
        SfHumQuad edge_base_140;
        SfHumQuad edge_normal_150;
        uint8_t opaque160[52];
        uint32_t flags_194;
        SfHumChar *chr_198;
    } SfHumMove;
    typedef struct SfHumFrame { int16_t m[9]; } SfHumFrame;
    typedef struct SfHumAnim { uint8_t opaque0[12]; SfHumFrame *frame; } SfHumAnim;
    typedef struct SfHumGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[4]; SfHumAnim *anim; SfHumMove *move; } SfHumGobj;
#define SF_HUM_MOVE (((SfHumGobj *)gobj)->move)
#define SF_HUM_FRAME (((SfHumGobj *)gobj)->anim->frame->m)
#define SF_HUM_FIX(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
#define SF_HUM_ABS(v) ((v) >= 0 ? (v) : -(v))
#define SF_HUM_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SF_HUM_DOT(a, b) (EGSMathFIXMul((a).x, (b).x) + EGSMathFIXMul((a).y, (b).y) + EGSMathFIXMul((a).z, (b).z))
    /* The zero quad is the 16-byte constant at 0x800122B4. */
#ifdef SF_PS1_MATCHING
    extern const SfHumQuad sfHumZeroQuad __asm__("SfCollisionZeroQuad");
#else
    static const SfHumQuad sfHumZeroQuad = { 0, 0, 0, 0 };
#endif
    extern uint8_t *CASGetHipMotion(int32_t id);
    extern void OuterProduct0(void *a, void *b, void *out);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second);
    extern int32_t MovementGobjUpdateVelocity(const void *gobj, uint32_t first, uint32_t second);
    extern int32_t sub_8009498C(void *normal, void *matrix);
    extern void sub_8006F8C0(uint8_t *gobj);
    extern void sub_8006FB70(uint8_t *gobj, int32_t height);
    extern void sub_8006FC48(uint8_t *gobj);
    SfHumQuad pos;
    SfHumQuad push;
    SfHumQuad e0;
    SfHumQuad e1;
    SfHumQuad base;
    SfHumQuad nrm;
    SfHumQuad dir;
    SfHumQuad tmp;
    SfHumQuad d;
    SfHumQuad q;
    int32_t dist0;
    int32_t dist1;
    int32_t len;
    SfHumMove *move;
    SfHumChar *chr;
    int8_t *hip;
    int32_t k;
    int32_t y;

    push = sfHumZeroQuad;
    if (gobj != 0 && SF_HUM_MOVE != 0 && SF_HUM_MOVE->chr_198 != 0) {
        move = SF_HUM_MOVE;
        chr = move->chr_198;
        pos = move->pos_000;
        hip = (int8_t *)CASGetHipMotion(((SfHumGobj *)gobj)->id);
        if (hip != 0) {
            push.z -= hip[2] << 12;
            push.x -= hip[0] << 12;
            pos.y -= hip[1];
        } else {
            d = sfHumZeroQuad;
            q = move->lowest_10c;
            q.y -= 9;
            pos.y = q.y + d.y;
        }
        e0 = move->chr_198->end0_048;
        e1 = move->chr_198->end1_058;
        if (chr->dirty_044) {
            d.x = e1.x - e0.x;
            d.y = e1.y - e0.y;
            d.z = e1.z - e0.z;
            if (d.x == 0 && d.z == 0) {
                nrm.y = 0x1000;
                nrm.x = 0;
                nrm.z = 0;
                base.x = e0.x;
                base.y = SF_HUM_MIN(e0.y, e1.y);
                base.z = e0.z;
            } else {
                q.y = 0;
                q.x = d.z;
                q.z = -d.x;
                OuterProduct0(&d, &q, &nrm);
                GTEMath_VectorNormal((uint32_t)(uintptr_t)&nrm, (uint32_t)(uintptr_t)&nrm);
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&e0, (uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&dist0);
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&e1, (uint32_t)(uintptr_t)&pos, (uint32_t)(uintptr_t)&dist1);
                if (dist0 <= dist1) {
                    base = e0;
                } else {
                    base = e1;
                }
            }
            dir.y = 0;
            dir.x = d.x;
            dir.z = d.z;
            EGSMath_VectorModulus(&dir, &len);
            if (len != 0) {
                dir.x = EGSMathFIXDiv(dir.x, len);
                dir.y = dir.y;
                dir.z = EGSMathFIXDiv(dir.z, len);
            } else {
                dir.x = 0;
                dir.y = 0;
                dir.z = 0;
            }
            len <<= 12;
            move->edge_base_140 = base;
            move->edge_normal_150 = nrm;
            chr->len_068 = len;
            chr->dir_06c = dir;
            chr->dirty_044 = 0;
            chr->shadow_ok_134 = sub_8009498C(&nrm, chr->shadow_138);
        } else {
            base = move->edge_base_140;
            nrm = move->edge_normal_150;
            len = chr->len_068;
            dir = chr->dir_06c;
        }
        {
            SfHumQuad acc;
            SfHumQuad fwd;
            SfHumQuad right;
            SfHumQuad tmp2;
            int32_t dot;
            int32_t dot2;
            int32_t h;
            int32_t h2;

            if (SF_HUM_MOVE->flags_194 & 4) {
                acc = sfHumZeroQuad;
                if (SF_HUM_MOVE->flags_194 & 0x100000) {
                    push.z -= chr->push_z_0ac;
                    push.y -= chr->push_y_0b0;
                    fwd.x = SF_HUM_FRAME[2];
                    fwd.y = SF_HUM_FRAME[5];
                    fwd.z = SF_HUM_FRAME[8];
                    fwd.y = -fwd.y;
                    right.x = fwd.z;
                    right.y = 0;
                    right.z = -fwd.x;
                    if (push.x != 0) {
                        tmp.x = EGSMathFIXMul(right.x, push.x);
                        tmp.y = EGSMathFIXMul(right.y, push.x);
                        tmp.z = EGSMathFIXMul(right.z, push.x);
                        acc.x += tmp.x;
                        acc.y += tmp.y;
                        acc.z += tmp.z;
                    }
                    if (push.z != 0) {
                        tmp.x = EGSMathFIXMul(fwd.x, push.z);
                        tmp.y = EGSMathFIXMul(fwd.y, push.z);
                        tmp.z = EGSMathFIXMul(fwd.z, push.z);
                        acc.x += tmp.x;
                        acc.y += tmp.y;
                        acc.z += tmp.z;
                    }
                    (void)&dot;
                    dot = SF_HUM_DOT(acc, nrm);
                    tmp2.x = EGSMathFIXMul(nrm.x, dot);
                    tmp2.y = EGSMathFIXMul(nrm.y, dot);
                    tmp2.z = EGSMathFIXMul(nrm.z, dot);
                    acc.x -= tmp2.x;
                    acc.y -= tmp2.y;
                    acc.z -= tmp2.z;
                    acc.y += push.y;
                }
                fwd = move->vel_060;
                acc.x += fwd.x;
                acc.y += fwd.y;
                acc.z += fwd.z;
                right = move->acc_070;
                acc.x += right.x;
                acc.y += right.y;
                acc.z += right.z;
                (void)&dot2;
                dot2 = SF_HUM_DOT(acc, nrm);
                if (dot2 < 0) {
                    if (chr->push_y_0b0 == 0) {
                        k = 0xCCCC;
                        if (SF_HUM_MOVE->flags_194 & 0x100000) {
                            fwd.x = EGSMathFIXMul(nrm.x, 0xCCCC);
                            fwd.y = EGSMathFIXMul(nrm.y, 0xCCCC);
                            fwd.z = EGSMathFIXMul(nrm.z, 0xCCCC);
                            acc.x += fwd.x;
                            acc.y += fwd.y;
                            acc.z += fwd.z;
                        } else {
                            acc.x = EGSMathFIXMul(nrm.x, dot2 + k);
                            acc.y = EGSMathFIXMul(nrm.y, dot2 + k);
                            acc.z = EGSMathFIXMul(nrm.z, dot2 + k);
                        }
                    }
                    acc.x = -acc.x;
                    acc.y = -acc.y;
                    acc.z = -acc.z;
                    SF_HUM_MOVE->acc_070.x += acc.x;
                    SF_HUM_MOVE->acc_070.y += acc.y;
                    SF_HUM_MOVE->acc_070.z += acc.z;
                }
            }
            MovementGobjUpdateVelocity(gobj, 1, 0);
            MovementGobjUpdateMovement((int32_t)(uintptr_t)gobj, 1, 0);
            SF_HUM_MOVE->flags_194 &= ~0x100;
            SF_HUM_MOVE->flags_194 &= ~4;
            SF_HUM_MOVE->flags_194 &= ~0x100000;
            right = sfHumZeroQuad;
            fwd = SF_HUM_MOVE->delta_050;
            tmp.x = pos.x - base.x;
            tmp.y = pos.y - base.y;
            tmp.z = pos.z - base.z;
            tmp.x <<= 12;
            tmp.y <<= 12;
            tmp.z <<= 12;
            tmp.x += fwd.x;
            tmp.y += fwd.y;
            tmp.z += fwd.z;
            (void)&h;
            h = SF_HUM_DOT(tmp, nrm);
            if (h <= 0x4CC0) {
                (void)&h2;
                h2 = -SF_HUM_DOT(fwd, nrm);
                SF_HUM_MOVE->flags_194 |= 4;
                if (nrm.y >= 0xB50) {
                    SF_HUM_MOVE->flags_194 |= 0x100000;
                }
                right.x = EGSMathFIXMul(nrm.x, -h);
                right.y = EGSMathFIXMul(nrm.y, -h);
                right.z = EGSMathFIXMul(nrm.z, -h);
            }
            SF_HUM_MOVE->delta_050.x += right.x;
            SF_HUM_MOVE->delta_050.y += right.y;
            SF_HUM_MOVE->delta_050.z += right.z;
            chr->push_z_0ac = 0;
            chr->push_y_0b0 = 0;
            {
                SfHumQuad dl;
                SfHumQuad p;
                SfHumQuad r;
                SfHumQuad perp;
                int32_t cross;
                int32_t side;

                if (len != 0 || e0.y == e1.y) {
                    tmp2 = sfHumZeroQuad;
                    dl = SF_HUM_MOVE->delta_050;
                    dl.x = SF_HUM_FIX(dl.x);
                    dl.y = SF_HUM_FIX(dl.y);
                    dl.z = SF_HUM_FIX(dl.z);
                    p.x = pos.x + dl.x;
                    p.y = pos.y + dl.y;
                    p.z = pos.z + dl.z;
                    r.x = p.x - e0.x;
                    r.y = p.y - e0.y;
                    r.z = p.z - e0.z;
                    if (e0.x != e1.x || e0.y != e1.y || e0.z != e1.z) {
                        (void)&cross;
                        cross = r.x * dir.x + r.z * dir.z;
                        if (cross < -6) {
                            tmp2.x = -(r.x << 12);
                            tmp2.y = r.y > 0 ? 0 : -(r.y << 12);
                            tmp2.z = -(r.z << 12);
                            if (nrm.y < 0xB50 && e0.y <= e1.y) {
                                SF_HUM_MOVE->chr_198->dirty_044 = 1;
                                SF_HUM_MOVE->chr_198->end0_048 = e0;
                                SF_HUM_MOVE->chr_198->end1_058 = e0;
                            }
                        } else if (cross > len + 6) {
                            tmp2.x = (e1.x - p.x) << 12;
                            tmp2.y = ((e1.y - p.y) > 0 ? (e1.y - p.y) : 0) << 12;
                            tmp2.z = (e1.z - p.z) << 12;
                            if (nrm.y < 0xB50 && e0.y >= e1.y) {
                                SF_HUM_MOVE->chr_198->dirty_044 = 1;
                                SF_HUM_MOVE->chr_198->end0_048 = e1;
                                SF_HUM_MOVE->chr_198->end1_058 = e1;
                            }
                        } else {
                            perp.x = dir.z;
                            perp.y = 0;
                            perp.z = -dir.x;
                            (void)&side;
                            side = r.x * perp.x + r.z * perp.z;
                            if (SF_HUM_ABS(side) > 0x6660) {
                                tmp2.x = EGSMathFIXMul(perp.x, -side);
                                tmp2.y = EGSMathFIXMul(perp.y, -side);
                                tmp2.z = EGSMathFIXMul(perp.z, -side);
                            }
                        }
                    } else {
                        tmp2.x = -(r.x << 12);
                        tmp2.y = 0;
                        tmp2.z = -(r.z << 12);
                    }
                    SF_HUM_MOVE->delta_050.x += tmp2.x;
                    SF_HUM_MOVE->delta_050.y += tmp2.y;
                    SF_HUM_MOVE->delta_050.z += tmp2.z;
                }
                MovementGobjUpdatePosition(gobj, 1, 0);
                dl = SF_HUM_MOVE->pos_000;
                p.x = e1.x - e0.x;
                p.y = e1.y - e0.y;
                p.z = e1.z - e0.z;
                if (p.x == 0 && p.z == 0) {
                    y = SF_HUM_MIN(e0.y, e1.y);
                } else if (SF_HUM_ABS(p.x) > SF_HUM_ABS(p.z)) {
                    y = e0.y + p.y * (dl.x - e0.x) / p.x;
                } else {
                    y = e0.y + p.y * (dl.z - e0.z) / p.z;
                }
                SF_HUM_MOVE->height_12c = y;
                sub_8006F8C0(gobj);
                sub_8006FB70(gobj, h);
                sub_8006FC48(gobj);
            }
        }
    }
#undef SF_HUM_MOVE
#undef SF_HUM_FRAME
#undef SF_HUM_FIX
#undef SF_HUM_ABS
#undef SF_HUM_MIN
#undef SF_HUM_DOT
}

/* 0x800C5CB0: SetMIDIRegister (prototype and demo MAP name). Stores a value clamped to 0..127 into the sequencer MIDI register table at 0x80116868. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SetMIDIRegister(int32_t reg, int16_t value)
{
    extern uint8_t SfByte_80116868[];

    if (value >= 128) {
        value = 127;
    }
    if (value < 0) {
        value = 0;
    }
    SfByte_80116868[reg] = value;
}

/* 0x800C5CF0: GetMIDIRegister (prototype and demo MAP name). Reads a sequencer MIDI register from the table at 0x80116868. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t GetMIDIRegister(int32_t reg)
{
    extern uint8_t SfByte_80116868[];

    return SfByte_80116868[reg];
}

/* 0x800D7AEC: sub_800D7AEC (no MAP symbol; the counterpart list pairs it with EGSDeviceControllerInit, but that routine is at 0x800D7AAC). Static pad-packet decoder called by EGSDeviceControllerPoll for each device slot: copies status, type, active-high buttons and stick bytes, arms the DualShock actuators when the pad reports state 6, derives the digital direction vector from the d-pad bits (cancelling opposing presses), and for analog pad types fills both stick vectors and promotes a stick deflection beyond 96 to a d-pad bit when no d-pad direction is held. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. The bit helpers are GNU nested inline functions on the PS1 build (the repo convention for routines whose helpers retail inlined). */
void sub_800D7AEC(void *device, uint8_t *packet, int32_t port)
{
    typedef struct SfPadAxis {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPadAxis;
    typedef struct SfPadState {
        uint8_t status;
        uint8_t type;
        uint8_t analog;
        uint8_t pad_3;
        uint16_t buttons;
        uint8_t right_x;
        uint8_t right_y;
        uint8_t left_x;
        uint8_t left_y;
        uint8_t pad_a[2];
        SfPadAxis axis[3];
    } SfPadState;
    extern int32_t PadGetState(int32_t port);
    extern int32_t PadInfoMode(int32_t port, int32_t term, int32_t offs);
    extern int32_t PadSetActAlign(int32_t port, uint8_t *table);
    extern void PadSetAct(int32_t port, uint8_t *table, int32_t len);
    extern uint8_t SfData_80116564[];
    int32_t state;
    int32_t v;
    int32_t i;
    int32_t x;
    int32_t z;
    int32_t az;
#ifdef SF_PS1_MATCHING
    auto inline int32_t sf_pad_button_test(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        return (((uint32_t *)bits)[word] & mask) != 0;
    }
    auto inline void sf_pad_button_set(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] |= mask;
    }
    auto inline void sf_pad_button_clear(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] &= ~mask;
    }
#else
#define sf_pad_button_test(bits, bit) (((pad->buttons) >> (bit)) & 1)
#define sf_pad_button_set(bits, bit) ((void)(bits), pad->buttons |= (uint16_t)(1 << (bit)))
#define sf_pad_button_clear(bits, bit) ((void)(bits), pad->buttons &= (uint16_t)~(1 << (bit)))
#endif

#define pad ((SfPadState *)device)
#define SF_PAD_BITS ((uint8_t *)&pad->buttons)
    if (packet[0] == 0xFF) {
        pad->status = 0xFF;
        pad->type = 0;
        pad->buttons = 0;
        return;
    }
    pad->status = packet[0];
    pad->type = packet[1] >> 4;
    pad->analog = 0;
    pad->buttons = ~((packet[2] << 8) | packet[3]);
    pad->right_x = packet[4];
    pad->right_y = packet[5];
    pad->left_x = packet[6];
    pad->left_y = packet[7];
    state = PadGetState(port);
    if (PadInfoMode(port, 2, 0) != 0 && sfControllerInitFlag != 0 && state == 6) {
        if (PadSetActAlign(port, SfData_80116564) != 0) {
            PadSetAct(port, SfByteFlags, 2);
        }
    }
    pad->axis[0].x = 0;
    pad->axis[0].y = 0;
    pad->axis[0].z = 0;
    if (sf_pad_button_test(SF_PAD_BITS, 12)) {
        pad->axis[0].z = 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 14)) {
        pad->axis[0].z -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13)) {
        pad->axis[0].x += 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 15)) {
        pad->axis[0].x -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) && sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13) && sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) || sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    } else if (sf_pad_button_test(SF_PAD_BITS, 13) || sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (pad->type == 2 || pad->type == 5 || pad->type == 7) {
        pad->analog = 1;
        v = pad->left_x - 127;
        if (v >= 128) {
            v = 127;
        }
        pad->axis[1].x = v;
        pad->axis[1].y = 0;
        pad->axis[1].z = (pad->left_y - 127 < 128) ? 127 - pad->left_y : -127;
        v = pad->right_x - 127;
        if (v >= 128) {
            v = 127;
        }
        pad->axis[2].x = v;
        pad->axis[2].y = 0;
        pad->axis[2].z = (pad->right_y - 127 < 128) ? 127 - pad->right_y : -127;
        if (pad->axis[0].x == 0 && pad->axis[0].y == 0 && pad->axis[0].z == 0) {
            for (i = 1; i < 2; i++) {
                z = pad->axis[i].z;
                az = z >= 0 ? z : -z;
                if (az > 96 || (pad->axis[i].x >= 0 ? pad->axis[i].x : -pad->axis[i].x) > 96) {
                    x = pad->axis[i].x;
                    if ((x >= 0 ? x : -x) < az) {
                        if (z > 96) {
                            sf_pad_button_set(SF_PAD_BITS, 12);
                        } else if (z < -96) {
                            sf_pad_button_set(SF_PAD_BITS, 14);
                        }
                    } else if (x > 96) {
                        sf_pad_button_set(SF_PAD_BITS, 13);
                    } else if (x < -96) {
                        sf_pad_button_set(SF_PAD_BITS, 15);
                    }
                    break;
                }
            }
        }
    }
#undef SF_PAD_BITS
#undef pad
#ifndef SF_PS1_MATCHING
#undef sf_pad_button_test
#undef sf_pad_button_set
#undef sf_pad_button_clear
#endif
}

/* 0x800536C0: ParticleUpdateExplosion (prototype MAP name). Per-frame update for an explosion/fire particle group: steps the three-stage fade word (stage counters in bits 16-23, 8-15 and 0-7), hands the scene fire light to the group while its middle stage burns and releases it at the end, drifts moving groups toward the floor with a darkening smoke tint, respawns expired particles with a random lifetime around the group origin (camera-anchored, directional or radial velocity by group flags), selects the animation frame texture for each sprite, and integrates velocity with optional drag. The camera-anchored branch reads the view matrix through the pointer at 0x801166F8 (AUTHORED name SfParticleViewMatrixRef). Retail builds the frame division with the assembler divide checks (--expand-div). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ParticleUpdateExplosion(uint8_t *group)
{
    typedef struct SfExpVec { int32_t x, y, z, pad; } SfExpVec;
    typedef struct SfExpSprite {
        uint32_t attribute;
        int16_t x, y;
        uint16_t w, h;
        uint16_t tpage;
        uint8_t u, v;
        int16_t cx, cy;
        uint8_t r, g, b, pad_17;
        int16_t mx, my;
    } SfExpSprite;
    typedef struct SfExpParticle {
        SfExpVec pos;
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint8_t prim[56];
        int16_t span;
        int16_t set;
        int16_t frames;
        uint8_t pad_66[2];
    } SfExpParticle;
    typedef struct SfExpGroup {
        uint32_t fade;
        uint32_t flags;
        int16_t x, y, z;
        int16_t dx, dy, dz;
        uint8_t pad_14[6];
        int16_t wind;
        int16_t kind;
        int16_t head;
        int16_t id;
        uint8_t pad_22;
        uint8_t size;
    } SfExpGroup;
    typedef struct SfExpTexture {
        uint8_t pad_00[12];
        uint32_t pmode;
        int16_t px, py;
        uint16_t pw, ph;
        uint8_t pad_18[4];
        uint16_t cx, cy;
        uint8_t pad_20[12];
    } SfExpTexture;
    typedef struct SfExpMulti { int16_t frames; uint8_t pad_02[6]; SfExpTexture *tex; } SfExpMulti;
    typedef struct SfExpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfExpMatrix;
    extern int rand(void);
    extern void ParticleFree(void *owner, void *particle, int32_t prev, int32_t index);
    extern int16_t SfFireLightScale;
    extern int16_t SfParticleDefaultFloor;
    extern SfExpMatrix **SfParticleViewMatrixRef;
#ifdef SF_PS1_MATCHING
    extern SfExpParticle sfExpPool[] __asm__("SfParticlePool");
#define SF_EXP_POOL sfExpPool
    extern SfExpGroup *sfExpFireGroup __asm__("SfFireLightGroup");
#define SF_EXP_FIRE_GROUP sfExpFireGroup
    extern SfExpVec sfExpFirePos __asm__("SfFireLightPos");
#define SF_EXP_FIRE_POS sfExpFirePos
    extern SfExpMulti sfExpMulti[] __asm__("gMultiTextures");
#define SF_EXP_MULTI sfExpMulti
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_EXP_POOL ((SfExpParticle *)(void *)SfHostParticlePool())
    extern uint8_t **sf_host_fire_light_group(void);
#define SF_EXP_FIRE_GROUP (*(SfExpGroup **)(void *)sf_host_fire_light_group())
    extern int32_t *sf_host_fire_light_pos(void);
#define SF_EXP_FIRE_POS (*(SfExpVec *)(void *)sf_host_fire_light_pos())
    extern long gMultiTextures[];
#define SF_EXP_MULTI ((SfExpMulti *)gMultiTextures)
#endif
#define g ((SfExpGroup *)group)
    SfExpVec cam;
    SfExpVec dir;
    SfExpParticle *p;
    int32_t prev = 0;
    int32_t set = 0;
    int32_t i = g->head;
    uint32_t fade = g->fade;
    int32_t next;
    int32_t j;
    int32_t c;
    int32_t min;
    int32_t col;
    int32_t range;
    int32_t spread;
    int32_t offset;
    int32_t frame;
    int32_t mode;
    int32_t shift;
    int32_t tpage;
    int32_t vy;
    int32_t drag;
    SfExpSprite *sprite;
    SfExpTexture *tex;

    if ((int32_t)fade < 0) {
        if (fade & 0xFF0000) {
            set = 3;
            g->fade = fade - 0x10000;
        } else if (fade & 0xFF00) {
            set = 2;
            if ((fade & 0xFF00) != 0xFF00) {
                g->fade = fade - 0x100;
            }
            if (!(g->flags & 0x800)) {
                if ((g->id & 0x3FFF) < 0xFFF && SF_EXP_FIRE_GROUP != g
                    && (SF_EXP_FIRE_GROUP == 0 || !(SF_EXP_FIRE_GROUP->flags & 0x80000))) {
                    SF_EXP_FIRE_GROUP = g;
                    SfFireLightScale = g->size;
                    SF_EXP_FIRE_POS = SF_EXP_POOL[i].pos;
                }
                if (g->id == 0) {
                    SF_EXP_FIRE_POS = SF_EXP_POOL[i].pos;
                }
            }
        } else {
            set = 3;
            if ((fade & 0xFF) != 0xFF && fade != 0x80000000) {
                g->fade = fade - 1;
            }
            if (SF_EXP_FIRE_GROUP == g) {
                SF_EXP_FIRE_GROUP = 0;
            }
        }
    }
    if ((g->flags & 0x800) && g->kind != 1) {
        g->x += g->dx >= 0 ? g->dx >> 6 : -(-g->dx >> 6);
        g->y += g->dy >= 0 ? g->dy >> 6 : -(-g->dy >> 6);
        g->z += g->dz >= 0 ? g->dz >> 6 : -(-g->dz >> 6);
        g->dy += g->wind >> 7;
        if (g->y < SfParticleDefaultFloor) {
            g->fade = 0x80000000;
            g->y = SfParticleDefaultFloor;
        }
        min = 100;
        for (c = j = g->head; c >= 0; c = p->next) {
            p = &SF_EXP_POOL[c];
            if (--p->life < min) {
                j = c;
                min = p->life;
            }
        }
        SF_EXP_POOL[j].life = 0;
        col = (g->y - SfParticleDefaultFloor) >> 1;
        if (col >= 256) {
            col = 255;
        }
        SF_EXP_POOL[j].color = (col << 16) | (col << 8) | col;
    }
    while (i >= 0) {
        p = &SF_EXP_POOL[i];
        p->life--;
        next = p->next;
        if (g->id >= 0) {
            if (p->life > 0) {
                goto show;
            }
            if (g->fade == 0x80000000) {
                ParticleFree(g, p, prev, i);
                i = next;
                continue;
            }
            if ((int32_t)g->fade < 0) {
                p->set = set;
                if (set == 3) {
                    EGSTextureSetSpriteTransparency((SfSprite *)p->prim, 3);
                    p->frames = SF_EXP_MULTI[3].frames - 1;
                } else {
                    if (!(g->flags & 0x800)) {
                        EGSTextureSetSpriteTransparency((SfSprite *)p->prim, 1);
                    } else {
                        EGSTextureSetSpriteTransparency((SfSprite *)p->prim, 3);
                    }
                    p->frames = SF_EXP_MULTI[set].frames - 5;
                }
                if (!(g->fade & 0xFFFF00)) {
                    g->size -= g->size >> 4;
                }
            }
            p->life = p->span = p->frames + (rand() & 7);
            range = g->size * 127;
            spread = range >> 7;
            p->pos.x = (spread & rand()) - (offset = range >> 8) + g->x;
            p->pos.z = (spread & rand()) - offset + g->z;
            if (g->flags & 0x2000) {
                cam.x = (*SfParticleViewMatrixRef)->t[0];
                cam.y = (*SfParticleViewMatrixRef)->t[1];
                cam.z = (*SfParticleViewMatrixRef)->t[2];
                cam.y = -cam.y;
                dir.x = (*SfParticleViewMatrixRef)->m[0][2];
                dir.y = (*SfParticleViewMatrixRef)->m[1][2];
                dir.z = (*SfParticleViewMatrixRef)->m[2][2];
                dir.y = -dir.y;
                p->pos.x = cam.x + (dir.x >> 4);
                p->pos.z = cam.z + (dir.z >> 4);
                p->pos.y = cam.y + (dir.y >> 4);
                if (g->x < 0) {
                    p->pos.x -= dir.z >> 5;
                    p->pos.z += dir.x >> 5;
                }
                if (g->x > 0) {
                    p->pos.x += dir.z >> 5;
                    p->pos.z -= dir.x >> 5;
                }
                p->vx = (rand() & 0xF) - 7;
                p->vy = ((rand() & 0xF) - 7) << 12;
                p->vz = (rand() & 0xF) - 7;
            } else if (g->flags & 0x40000) {
                if (g->kind != 1) {
                    p->pos.y = (spread & rand()) - offset + g->y;
                    spread = range >> 9;
                    p->vx = g->dx + (spread & rand()) - (range >> 10);
                    p->vy = (g->dy + (spread & rand()) - (range >> 10)) << 12;
                    p->vz = g->dz + (spread & rand()) - (range >> 10);
                }
            } else {
                range >>= 9;
                p->pos.y = (spread & rand()) + g->y;
                p->vx = (offset & rand()) - range;
                p->vy = (offset & rand()) << 10;
                p->vz = (offset & rand()) - range;
            }
        } else if (p->life <= 0) {
            ParticleFree(g, p, prev, i);
            i = next;
            continue;
        }
    show:
        frame = p->frames * p->life / p->span;
        sprite = (SfExpSprite *)p->prim;
        if ((int32_t)g->fade >= 0) {
            set = g->kind;
        } else {
            set = p->set;
        }
        tex = &SF_EXP_MULTI[set].tex[p->frames - frame];
        mode = tex->pmode & 3;
        shift = 2 - mode;
        tpage = GetTPage(mode, 0, tex->px, tex->py) & 0x1F;
        if (tpage < 16) {
            sprite->u = (tex->px - tpage * 64) << shift;
        } else {
            sprite->u = (tex->px - (tpage - 16) * 64) << shift;
        }
        sprite->v = tex->py;
        sprite->tpage = tpage;
        sprite->w = tex->pw << shift;
        sprite->h = tex->ph;
        sprite->mx = sprite->w >> 1;
        sprite->my = sprite->h >> 1;
        sprite->cx = tex->cx;
        sprite->cy = tex->cy;
        sprite->attribute |= 0x80000000 | (mode << 24);
        if (!(g->flags & 0x800) && g->kind != 1) {
            p->pos.x += p->vx;
            p->pos.y += (vy = p->vy + g->wind) >= 0 ? vy >> 12 : -(-vy >> 12);
            p->pos.z += p->vz;
            if (g->flags & 0x10) {
                drag = (g->flags & 0x1000) ? 4 : 2;
                p->vx -= (p->vx + 1) >> drag;
                p->vy -= (p->vy + 1) >> drag;
                p->vz -= (p->vz + 1) >> drag;
            }
        }
        prev = i;
        i = next;
    }
#undef g
#undef SF_EXP_MULTI
#undef SF_EXP_POOL
#undef SF_EXP_FIRE_GROUP
#undef SF_EXP_FIRE_POS
}

/* 0x8004E1F0: ParticleTracer (prototype MAP name). Emits gunfire tracer particles: finds the muzzle tip (WeaponGetTip for the player, the gun model matrix for armed NPCs), aims a normalised direction at the target, spawns a gouraud tracer line every N shots by the weapon fire-rate bits, and for the player also ejects a lit shell-casing particle from the hand bone. SfTracerDir (0x8011CDB8) and SfTracerTip (0x8011CDC8) are AUTHORED names for the static direction and tip vectors. Retail builds the shot-rate modulo with the assembler divide checks (--expand-div). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ParticleTracer(uint8_t *gobj, int32_t *target, int32_t unused)
{
    typedef struct SfTrVec { int32_t x, y, z, pad; } SfTrVec;
    typedef struct SfTrMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTrMat;
    typedef struct SfTrAnim { int32_t active; uint8_t pad_04[20]; SfTrMat **frames; int16_t *light; } SfTrAnim;
    typedef struct SfTrNpc { uint8_t pad_00[32]; uint32_t flags; uint8_t pad_24[20]; int16_t shots; } SfTrNpc;
    typedef struct SfTrGobj {
        uint8_t pad_00[2];
        int16_t id;
        uint8_t pad_04[4];
        SfTrAnim *anim;
        uint8_t pad_0c[16];
        SfTrNpc *npc;
        uint8_t pad_20[2];
        uint8_t state;
    } SfTrGobj;
    typedef struct SfTrGroup {
        uint8_t pad_00[26];
        int16_t wind;
        int16_t floor;
        int16_t head;
        uint8_t pad_20[6];
        uint8_t fade;
        uint8_t pad_27[5];
        int32_t update;
        int32_t draw;
    } SfTrGroup;
    typedef struct SfTrParticle {
        SfTrVec pos;
        int32_t vx, vy, vz;
        uint8_t pad_1c[4];
        uint32_t color;
        int16_t life;
        int16_t next;
        uint32_t prim[10];
        int16_t wx, wy, wz;
        uint8_t pad_56[10];
        int16_t frames;
        int16_t seed;
        int16_t scale;
        uint8_t pad_66[2];
    } SfTrParticle;
    typedef struct SfTrWpn { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[16]; } SfTrWpn;
    extern int16_t SfParticleActiveCount;
    extern int16_t SfParticleDefaultFloor;
    extern uint8_t *SfTracerGroup;
    extern int32_t SfWord_801166E0;
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern int rand(void);
#ifdef SF_PS1_MATCHING
    extern SfTrParticle sfTrPool[] __asm__("SfParticlePool");
    extern uint8_t *sfTrObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfTrModels[] __asm__("gameObjectsModelInfo");
    extern int32_t sfTrCurrent[] __asm__("gCurrentWeapon");
    extern SfTrWpn sfTrWpn[] __asm__("gWeaponInfo");
    extern SfTrVec sfTrDir __asm__("SfTracerDir");
    extern SfTrVec sfTrTip __asm__("SfTracerTip");
    extern void *sfTrCamera[] __asm__("gCamera");
    extern uint32_t sfTrSniper[] __asm__("gSniperMode");
    extern int32_t sfTrPlayer[] __asm__("gPlayerOffset");
    extern void sfTrGetDisplay(void *camera, uint32_t *display) __asm__("CameraGetDisplay");
    extern void sfTrNormal(SfTrVec *in, SfTrVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfTrLineG(uint32_t *packet, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
    extern void sfTrLineF(uint32_t *packet, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfTrAddPoly(uint32_t display, uint32_t *poly) __asm__("EGSDisplayAddPoly");
#define SF_TR_ABS(x) __builtin_abs(x)
#define SF_TR_POOL sfTrPool
#define SF_TR_OBJECTS sfTrObjects[0]
#define SF_TR_MODELS sfTrModels[0]
#define SF_TR_CURRENT sfTrCurrent[0]
#define SF_TR_WPN sfTrWpn
#define SF_TR_DIR sfTrDir
#define SF_TR_TIP sfTrTip
#define SF_TR_GET_DISPLAY(d) sfTrGetDisplay(sfTrCamera[0], (d))
#define SF_TR_SNIPER sfTrSniper[0]
#define SF_TR_PLAYER sfTrPlayer[0]
#define SF_TR_NORMAL(v) sfTrNormal((v), (v))
#define SF_TR_LINE_G(p, c) sfTrLineG((p), 0, 400, 400, (c))
#define SF_TR_LINE_F(p, c) sfTrLineF((p), (c), 400, 400)
#define SF_TR_ADD_POLY(d, p) sfTrAddPoly((d), (p))
#else
    extern uint8_t *SfHostParticlePool(void);
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gCurrentWeapon[];
    extern uint8_t gWeaponInfo[];
    extern uint32_t gSniperMode;
    extern int32_t gPlayerOffset;
    extern int32_t *sf_host_tracer_vec(int32_t which);
    extern void sf_host_tracer_display(uint32_t *display);
    extern void sf_host_tracer_line(uint32_t *packet, uint32_t color, int32_t gouraud);
    extern void sf_host_tracer_add_poly(uint32_t display, uint32_t *poly);
#define SF_TR_ABS(x) ((x) < 0 ? -(x) : (x))
#define SF_TR_POOL ((SfTrParticle *)(void *)SfHostParticlePool())
#define SF_TR_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_TR_MODELS ((uint8_t *)gameObjectsModelInfo)
#define SF_TR_CURRENT gCurrentWeapon[0]
#define SF_TR_WPN ((SfTrWpn *)(void *)gWeaponInfo)
#define SF_TR_DIR (*(SfTrVec *)(void *)sf_host_tracer_vec(0))
#define SF_TR_TIP (*(SfTrVec *)(void *)sf_host_tracer_vec(1))
#define SF_TR_GET_DISPLAY(d) sf_host_tracer_display((d))
#define SF_TR_SNIPER gSniperMode
#define SF_TR_PLAYER gPlayerOffset
#define SF_TR_NORMAL(v) GTEMath_VectorNormal((uint32_t)(uintptr_t)(v), (uint32_t)(uintptr_t)(v))
#define SF_TR_LINE_G(p, c) sf_host_tracer_line((p), (c), 1)
#define SF_TR_LINE_F(p, c) sf_host_tracer_line((p), (c), 0)
#define SF_TR_ADD_POLY(d, p) sf_host_tracer_add_poly((d), (p))
#endif
#define SF_TR_RECORD(i) (SF_TR_OBJECTS + (i) * 76)
#define SF_TR_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#define g ((SfTrGobj *)gobj)
    uint32_t display;
    int32_t dist;
    int32_t id;
    int32_t kind;
    int32_t steps;
    int32_t shots;
    int32_t rate;
#ifdef SF_PS1_MATCHING
    /* Placement hint only (no instructions): retail keeps the light level in $20. */
    register int32_t light __asm__("$20");
#else
    int32_t light;
#endif
    int32_t light9;
    int32_t c;
    int32_t tmp;
    int32_t floor;
    SfTrGroup *group;
    SfTrParticle *line;
    SfTrParticle *p;
    SfTrMat *gun;
    SfTrVec *tip;
    uint32_t *prim;

    (void)unused;
    id = g->id;
    kind = SF_TR_INDEX(SF_TR_RECORD(id));
    if (SF_TR_SNIPER && id == SF_TR_PLAYER
        && (kind == 12 || kind == 13 || kind == 18)) {
        return;
    }
    if (kind == 6 || kind == 7) {
        return;
    }
    SF_TR_GET_DISPLAY(&display);
    if ((g->state == 1 || g->state == 2) && g->anim->active != 0 && (g->npc->flags & 0x200)) {
        WeaponGetTip(gobj, &SF_TR_TIP.x);
    } else if (id != 666 && *(int16_t *)(SF_TR_MODELS + *(int32_t *)SF_TR_RECORD(id) * 20) == 3) {
        struct { int32_t x, y, z, pad; } dir;

        gun = g->anim->frames[4];
        SF_TR_TIP.x = gun->t[0];
        SF_TR_TIP.y = gun->t[1];
        SF_TR_TIP.z = gun->t[2];
        SF_TR_TIP.y = -SF_TR_TIP.y;
        dir.x = gun->m[0][2];
        dir.y = gun->m[1][2];
        dir.z = gun->m[2][2];
        dir.y = -dir.y;
        dir.x = EGSMathFIXMul(dir.x, 256);
        dir.y = EGSMathFIXMul(dir.y, 256);
        dir.z = EGSMathFIXMul(dir.z, 256);
        SF_TR_TIP.x += dir.x;
        SF_TR_TIP.y += dir.y;
        SF_TR_TIP.z += dir.z;
    } else {
        return;
    }
    SF_TR_DIR.x = SF_TR_TIP.x - target[0];
    SF_TR_DIR.y = SF_TR_TIP.y - target[1];
    SF_TR_DIR.z = SF_TR_TIP.z - target[2];
    SF_TR_NORMAL(&SF_TR_DIR);
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&SF_TR_TIP, (uint32_t)(uintptr_t)target, (uint32_t)(uintptr_t)&dist);
    SF_TR_DIR.x = -SF_TR_DIR.x >> 3;
    SF_TR_DIR.y = -SF_TR_DIR.y >> 3;
    SF_TR_DIR.z = -SF_TR_DIR.z >> 3;
    steps = (dist - 512) >> 9;
    if (g->npc != 0) {
        shots = SF_TR_ABS(g->npc->shots);
        rate = SF_TR_WPN[SF_TR_INDEX(SF_TR_RECORD(g->id))].flags >> 11;
    } else {
        rate = SF_TR_WPN[SF_TR_CURRENT].flags >> 11;
        shots = g->npc->shots;
    }
    rate &= 7;
    if (steps >= 0 && id != SF_TR_PLAYER && rate > 0 && shots % rate == 0) {
        group = (SfTrGroup *)ParticlePoolAllocate(1, (int32_t)(uintptr_t)SfTracerGroup);
        if (group != 0) {
            group->update = 4;
            group->draw = 3;
            line = &SF_TR_POOL[group->head];
            line->vx = SF_TR_DIR.x;
            line->vy = SF_TR_DIR.y << 12;
            SfTracerGroup = (uint8_t *)group;
            line->vz = SF_TR_DIR.z;
            group->fade = 0;
            SF_TR_TIP.x = target[0] - steps * SF_TR_DIR.x;
            SF_TR_TIP.y = target[1] - steps * SF_TR_DIR.y;
            SF_TR_TIP.z = target[2] - steps * SF_TR_DIR.z;
            line->wx = SF_TR_TIP.x - SF_TR_DIR.x;
            line->wy = SF_TR_TIP.y - SF_TR_DIR.y;
            line->wz = SF_TR_TIP.z - SF_TR_DIR.z;
            line->life = steps + 2;
            line->pos = SF_TR_TIP;
            line->color = 0x96C8;
            prim = line->prim;
            if (SF_TR_SNIPER && SF_TR_CURRENT == 12) {
                line->color = 0x9600;
            }
            SF_TR_LINE_G(prim, line->color);
            SF_TR_ADD_POLY(display, prim);
        }
    }
    if (id == SF_TR_PLAYER && SfParticleActiveCount + 24 < 120 && !(SF_TR_SNIPER && SF_TR_CURRENT == 12)) {
        c = g->anim->light[2] + g->anim->light[3] + g->anim->light[4];
        light = c >> 1;
        if (light > 4096) {
            light = 4096;
        }
        {
            struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } mt;

            tip = &SF_TR_TIP;
            tip->x = g->anim->frames[8]->t[0];
            tip->y = g->anim->frames[8]->t[1];
            tip->z = g->anim->frames[8]->t[2];
            tip->y = -tip->y + 8;
            mt.m[0][0] = g->anim->frames[8]->m[0][0];
            mt.m[0][1] = -g->anim->frames[8]->m[0][1];
            mt.m[0][2] = g->anim->frames[8]->m[0][2];
            mt.m[1][0] = -g->anim->frames[8]->m[1][0];
            mt.m[1][1] = g->anim->frames[8]->m[1][1];
            mt.m[1][2] = -g->anim->frames[8]->m[1][2];
            mt.m[2][0] = g->anim->frames[8]->m[2][0];
            mt.m[2][1] = -g->anim->frames[8]->m[2][1];
            mt.m[2][2] = g->anim->frames[8]->m[2][2];
            SF_TR_DIR.x = mt.m[0][1];
            SF_TR_DIR.y = mt.m[1][1];
            SF_TR_DIR.z = mt.m[2][1];
        }
        SF_TR_DIR.x = -SF_TR_DIR.x;
        SF_TR_DIR.y = -SF_TR_DIR.y;
        SF_TR_DIR.z = -SF_TR_DIR.z;
        tmp = SF_TR_DIR.z << 3;
        light9 = light * 9;
        SF_TR_DIR.y = (rand() & 0x1FFF) | 0x8000;
        SF_TR_DIR.z = (rand() & 0x1FFF) - (SF_TR_DIR.x << 3);
        light = light9 >> 8;
        SF_TR_DIR.x = tmp + (rand() & 0x1FFF);
        group = (SfTrGroup *)ParticlePoolAllocate(1, SfWord_801166E0);
        if (group != 0) {
            struct { int32_t x, y, z, pad; } hand;
#ifdef SF_PS1_MATCHING
            /* Placement hint only: retail forms the shell packet pointer in $a0 before the colour. */
            register uint32_t *shell __asm__("$4");
#else
            uint32_t *shell;
#endif

            p = &SF_TR_POOL[group->head];
            hand.x = g->anim->frames[7]->t[0];
            hand.y = g->anim->frames[7]->t[1];
            hand.z = g->anim->frames[7]->t[2];
            hand.y = -hand.y;
            SfWord_801166E0 = (int32_t)(uintptr_t)group;
            floor = SfParticleDefaultFloor;
            if (hand.y + 32 < floor) {
                floor = hand.y + 32;
            }
            group->wind = -0x2000;
            group->update = 6;
            group->floor = floor;
            group->draw = 2;
            p->pos = *tip;
            p->life = 60;
            p->vx = SF_TR_DIR.x >> 12;
            p->vy = SF_TR_DIR.y;
            p->vz = SF_TR_DIR.z >> 12;
            p->seed = rand() & 0x7FF;
            p->scale = 256;
            p->frames = 7;
            shell = p->prim;
            c = light9 >> 10;
            SF_TR_LINE_F(shell, (c << 16) + ((light - c) << 8) + light);
            SF_TR_ADD_POLY(display, p->prim);
        }
    }
#ifdef SF_PS1_MATCHING
    /* Empty barrier (no instructions): retail keeps the step count live to the end. */
    __asm__("" : : "r"(steps));
#endif
#undef g
#undef SF_TR_ADD_POLY
#undef SF_TR_ABS
#undef SF_TR_CURRENT
#undef SF_TR_DIR
#undef SF_TR_GET_DISPLAY
#undef SF_TR_INDEX
#undef SF_TR_LINE_F
#undef SF_TR_LINE_G
#undef SF_TR_MODELS
#undef SF_TR_NORMAL
#undef SF_TR_OBJECTS
#undef SF_TR_PLAYER
#undef SF_TR_POOL
#undef SF_TR_RECORD
#undef SF_TR_SNIPER
#undef SF_TR_TIP
#undef SF_TR_WPN
}

/* 0x8008FD64: ELEVATORObjDispatch (prototype MAP name). Message handler for elevator and lift objects: tick/use updates, collision box add/remove, player use prompts, rider-below reversal, lock text, the save/restore position messages (41/42) and init. Retail adds the type-13 XA cue (SysPlayXA 136). UseObject (0x8008CA44) and SysPlayXA (0x8006C620) are prototype SIPHON.MAP names of the paired call targets; ELEVATORObjInit is the overlay-resident init at 0x8014F444. The switch jump table is the 168-byte rodata slot at 0x80013140 (164-byte table plus retail zero padding). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void ELEVATORObjDispatch(uint8_t *message)
{
    typedef struct SfElMove { uint8_t pad_000[356]; int32_t stop; uint8_t pad_168[4]; int32_t up; } SfElMove;
    typedef struct SfElFrame { uint8_t pad_00[20]; int32_t x, y, z; } SfElFrame;
    typedef struct SfElAnim { uint8_t pad_00[12]; SfElFrame *frame; } SfElAnim;
    typedef struct SfElGobj { uint8_t flags; uint8_t count; int16_t id; uint32_t tick; SfElAnim *anim; SfElMove *move; } SfElGobj;
    typedef struct SfElMsg { uint16_t id; uint8_t pad_02[2]; int32_t from; int32_t to; void *data0; void *data1; } SfElMsg;
    typedef struct SfElRecord { int32_t model; uint8_t pad_04[48]; SfElGobj *runtime; uint8_t pad_38[20]; } SfElRecord;
    typedef struct SfElModel { int16_t type; uint8_t pad_02[18]; } SfElModel;
    typedef struct SfElPos { int32_t x, y, z, pad; } SfElPos;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint32_t gExeTick;
    extern int32_t PathObjectIsAtClosestPoint(uint8_t *path, uint8_t *object, int16_t first, int16_t second, uint8_t fallback);
    extern int32_t PathObjectIsAtPoint(uint8_t *gobj, int32_t point);
    extern int32_t PathGetNumPoints(int16_t *path);
    extern void UseObject(int32_t id);
    extern void SysPlayXA(int32_t track, int32_t a1, int32_t a2);
    extern void ELEVATORObjInit(uint8_t *gobj, int32_t type);
    extern void sub_8008F964(uint8_t *gobj, int32_t type);
    extern void sub_8008F8B0(uint8_t *gobj, int32_t type);
    extern void sub_8008D56C(int32_t id, int32_t type);
#define SF_EL_RECORD(i) (&((SfElRecord *)(void *)gameObjectsInfo)[i])
#define SF_EL_TYPE(i) ((i) != 666 ? ((SfElModel *)(void *)gameObjectsModelInfo)[SF_EL_RECORD(i)->model].type : 666)
#define msg ((SfElMsg *)message)
    SfElPos pos;
    SfElPos rider;
    SfElGobj *lift;
    SfElGobj *other;
    SfElMove *move;
    int32_t type;
    uint8_t recent;

    lift = SF_EL_RECORD(msg->to)->runtime;
    type = SF_EL_TYPE(lift->id);
    switch (msg->id) {
    case 10:
        if (lift->move != 0 && *(int16_t *)(*(uint8_t **)(gObjPlayer + 24) + 8) > 0) {
            sub_8008F964((uint8_t *)lift, type);
        }
        break;
    case 6:
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)lift, 1, 0, 1, 1);
        break;
    case 5:
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)lift);
        break;
    case 18:
        if ((uint8_t)PathObjectIsAtClosestPoint((uint8_t *)lift, gObjPlayer, 0, 1, 1)) {
            PickupAddUseMsg(lift->id, 2);
            SysPostMessage(35, 3, lift->id, gPlayerOffset, 0, 0, 0, 0);
        }
        break;
    case 19:
        SysPostMessage(25, 3, lift->id, gPlayerOffset, 0, 0, 0, 0);
        PickupRemoveUseMsg(lift->id);
        break;
    case 26:
        lift->tick = gExeTick;
        if (type != 13 && (lift->flags & 8)) {
            other = SF_EL_RECORD(msg->from)->runtime;
            if (lift->flags & 1) {
                pos.x = lift->anim->frame->x;
                pos.y = lift->anim->frame->y;
                pos.z = lift->anim->frame->z;
                pos.y = -pos.y;
                rider.x = other->anim->frame->x;
                rider.y = other->anim->frame->y;
                rider.z = other->anim->frame->z;
                rider.y = -rider.y;
                if (rider.y < pos.y) {
                    move = lift->move;
                    lift->tick = 0;
                    lift->flags &= ~1;
                    if (move->up == 0) {
                        move->stop = 0;
                        move->up = 1;
                    } else {
                        move->stop = 1;
                        move->up = 0;
                    }
                }
            }
        }
        break;
    case 27:
        if (lift->flags & 0x10) {
            lift->flags &= ~0x10;
        }
        break;
    case 20:
        if (type != 13) {
            if (!(*(uint32_t *)lift & 0x18)
                && !(uint8_t)PathObjectIsAtClosestPoint((uint8_t *)lift, (uint8_t *)SF_EL_RECORD(msg->from)->runtime, 0, 1, 0)) {
                sub_8008F8B0((uint8_t *)lift, type);
            }
        } else if (!(*(uint32_t *)lift & 0xC)) {
            sub_8008F8B0((uint8_t *)lift, 13);
        }
        break;
    case 35:
    case 39:
        if (!(lift->flags & 0x10)) {
            if (!(lift->flags & 8)) {
                UseObject(lift->id);
                if (type == 64 && SF_EL_TYPE(msg->from) == 65) {
                    lift->flags |= 0x80;
                    lift->move->up = 0;
                    lift->move->stop = (lift->count & 0x7F) - 1;
                }
                recent = lift->tick >= gExeTick;
                if (recent) {
                    if (type == 13) {
                        SysPlayXA(136, 0, 1);
                    }
                    SysPostMessage(37, 5, lift->id, gPlayerOffset, 0, 0, 0, 0);
                    lift->flags |= 2;
                    sub_8008F8B0((uint8_t *)lift, type);
                } else {
                    sub_8008F8B0((uint8_t *)lift, type);
                }
            }
        } else {
            sub_8008D56C(lift->id, type);
        }
        break;
    case 41:
        pos.x = lift->anim->frame->x;
        pos.y = lift->anim->frame->y;
        pos.z = lift->anim->frame->z;
        pos.y = -pos.y;
        *(int32_t *)msg->data0 = pos.y;
        *(int16_t *)msg->data1 = lift->flags | (lift->move->stop << 8);
        break;
    case 42:
        pos.x = lift->anim->frame->x;
        pos.y = lift->anim->frame->y;
        pos.z = lift->anim->frame->z;
        pos.y = -pos.y;
        pos.y = *(int32_t *)msg->data0;
        EGSFrameSetPosition((SfFrame *)lift->anim->frame, 0, (const SfVector3 *)&pos);
        lift->flags = ((uint8_t *)msg->data1)[0];
        lift->move->stop = ((uint8_t *)msg->data1)[1];
        lift->move->up = lift->move->stop != 0;
        if (type == 64 && (uint8_t)PathObjectIsAtPoint((uint8_t *)lift, PathGetNumPoints((int16_t *)lift) - 1)) {
            lift->move->up = 1;
        }
        if (lift->flags & 8) {
            SysPostMessage(10, 4, lift->id, lift->id, 0, 0, 0, 0);
        }
        break;
    case 2:
        ELEVATORObjInit((uint8_t *)lift, type);
        break;
    }
#undef msg
#undef SF_EL_TYPE
#undef SF_EL_RECORD
}

/* 0x8005805C: NPCGobjInit (prototype MAP name). Initialises an NPC game object: path start point and spawn position from pathInfo, armor for player-linked or flagged records, weapon reaction and CAS mode from gWeaponInfo, linked-object voice/flag rules, awareness level from record flags and the level-specific NPC IDs. Retail passes &pathInfo with an absolute lui/addiu (ASPSX 2.77 la), modelled by the adapter --absolute-la flag; gameObjectsInfo is reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void NPCGobjInit(uint8_t *gobj)
{
    typedef struct SfNgNpc {
        int32_t dir[3];
        uint8_t pad_0c[20];
        uint32_t flags;
        int32_t word_24;
        uint8_t pad_28[4];
        int16_t half_2c;
        uint8_t pad_2e[2];
        int16_t half_30;
        int16_t floor_y;
        int16_t half_34;
        int16_t half_36;
        int16_t reaction;
        uint8_t pad_3a[2];
        int32_t cas_action;
        uint8_t pad_40;
        uint8_t byte_41;
        uint8_t byte_42;
        uint8_t cur_point;
        uint8_t byte_44;
        uint8_t byte_45;
        uint8_t byte_46;
        uint8_t kind;
        uint8_t awareness;
        uint8_t byte_49;
        uint8_t byte_4a;
        uint8_t path_flags;
        uint8_t byte_4c;
        uint8_t pad_4d[3];
        uint8_t xa_timer;
        uint8_t pad_51;
        uint8_t voice;
        uint8_t byte_53;
        uint8_t byte_54;
    } SfNgNpc;
    typedef struct SfNgFrame { uint8_t pad_00[20]; int32_t x, y, z, relative; } SfNgFrame;
    typedef struct SfNgAnim { uint8_t pad_00[11]; uint8_t flags; SfNgFrame *frame; } SfNgAnim;
    typedef struct SfNgHealth { uint8_t pad_0[6]; int16_t armor; } SfNgHealth;
    typedef struct SfNgGobj {
        uint8_t pad_00[2];
        int16_t id;
        uint8_t pad_04[4];
        SfNgAnim *anim;
        uint8_t pad_0c[12];
        SfNgHealth *health;
        SfNgNpc *npc;
        uint8_t pad_20[2];
        uint8_t npc_state;
        uint8_t flags;
    } SfNgGobj;
    typedef struct SfNgRecord { int32_t model; uint8_t pad_04[20]; int32_t t[3]; int32_t flags; uint8_t pad_28[8]; int32_t ref; SfNgGobj *runtime; uint8_t pad_38[20]; } SfNgRecord;
    typedef struct SfNgModel { int16_t type; uint8_t pad_02[18]; } SfNgModel;
    typedef struct SfNgPath { int16_t x, y, z; uint8_t flags; } SfNgPath;
    typedef struct SfNgWpn { uint8_t pad_0[9]; uint8_t reaction; uint8_t pad_a[2]; uint32_t flags; uint8_t pad_10[16]; } SfNgWpn;
    extern uint8_t *pathInfo;
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void NPCUninitSlot(uint8_t *slot);
    extern void PlayerCASInit(uint8_t *gobj, int32_t mode);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern void LevelSetLevelSpecificNpcID(int16_t id);
    extern void LevelSetLevelSpecificNpcID2(int16_t id);
    extern int rand(void);
#ifdef SF_PS1_MATCHING
    extern SfNgRecord *sfNgObjects __asm__("gameObjectsInfo");
    extern SfNgModel *sfNgModels[] __asm__("gameObjectsModelInfo");
    extern int32_t sfNgPlayer[] __asm__("gPlayerOffset");
    extern int16_t sfNgLevel[] __asm__("gSysInfo");
    extern SfNgWpn sfNgWpn[] __asm__("gWeaponInfo");
    extern int32_t sfNgPathInfo[] __asm__("pathInfo");
#define SF_NG_PATH_ADDR sfNgPathInfo
#define SF_NG_OBJECTS sfNgObjects
#define SF_NG_MODELS sfNgModels[0]
#define SF_NG_PLAYER sfNgPlayer[0]
#define SF_NG_LEVEL sfNgLevel[0]
#define SF_NG_WPN sfNgWpn
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint16_t gSysInfo[];
    extern uint8_t gWeaponInfo[];
#define SF_NG_OBJECTS ((SfNgRecord *)(void *)gameObjectsInfo)
#define SF_NG_MODELS ((SfNgModel *)(void *)gameObjectsModelInfo)
#define SF_NG_PLAYER gPlayerOffset
#define SF_NG_LEVEL ((int16_t)gSysInfo[0])
#define SF_NG_WPN ((SfNgWpn *)(void *)gWeaponInfo)
#define SF_NG_PATH_ADDR ((int32_t *)(void *)&pathInfo)
#endif
#define SF_NG_PATH ((SfNgPath *)pathInfo)
#define SF_NG_RECORD(i) (&SF_NG_OBJECTS[i])
#define SF_NG_TYPE(i) ((i) != 666 ? SF_NG_MODELS[SF_NG_RECORD(i)->model].type : 666)
#define SF_NG_INDEX(r) (((uint8_t *)(r))[36] != 0 ? ((uint8_t *)(r))[36] \
    : ((*(uint32_t *)((uint8_t *)(r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((uint8_t *)(r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#define g ((SfNgGobj *)gobj)
    struct { int32_t x, y, z, pad; } pos;
    SfNgNpc *npc;
    SfNgGobj *ref;
    int32_t start;
    int32_t refId;
    int32_t type;
    int32_t level;
    int32_t reaction;
    int32_t w;
    uint8_t kind;

    npc = g->npc;
    g->npc_state = 2;
    npc->cur_point = 255;
    npc->byte_49 = 255;
    npc->byte_4c = 20;
    npc->half_2c = 2400;
    npc->flags = 0;
    npc->byte_44 = 0;
    npc->dir[2] = 0;
    npc->dir[1] = 0;
    npc->dir[0] = 0;
    npc->byte_46 = 5;
    LevelGetPathInfo(g->id, &start, SF_NG_PATH_ADDR);
    if (pathInfo == 0) {
        start = 99;
    } else if (start < 0) {
        start = 2;
    } else if (start >= 99) {
        start = 98;
    }
    npc->kind = start;
    npc->awareness = 0;
    npc->half_34 = 100;
    npc->half_36 = 0;
    npc->byte_4a = 0;
    npc->byte_53 = 0;
    npc->byte_54 = 0;
    if (SF_NG_LEVEL < 7) {
        npc->voice = 0;
    } else {
        npc->voice = 1;
    }
    w = SF_NG_INDEX(SF_NG_RECORD(g->id));
    reaction = SF_NG_WPN[w].reaction;
    npc->byte_41 = 0;
    npc->word_24 = 0;
    npc->reaction = reaction;
    if (g->id == SF_NG_PLAYER || (SF_NG_RECORD(g->id)->flags & 0x4000)) {
        if (SF_NG_TYPE(g->id) != 2) {
            g->health->armor = 600;
        } else {
            g->health->armor = 2400;
        }
    }
    npc->byte_45 = 0;
    npc->half_30 = 0;
    npc->byte_42 = 0;
    npc->flags |= 0x800;
    NPCUninitSlot(gobj);
    pos.x = SF_NG_PATH->x;
    pos.y = SF_NG_PATH->y;
    pos.z = SF_NG_PATH->z;
    SF_NG_RECORD(g->id)->t[0] = pos.x;
    SF_NG_RECORD(g->id)->t[1] = -pos.y;
    SF_NG_RECORD(g->id)->t[2] = pos.z;
    if (g->anim->frame->relative == 0) {
        g->anim->frame->x = pos.x;
        g->anim->frame->y = -pos.y;
        g->anim->frame->z = pos.z;
    } else {
        EGSFrameSetPosition((SfFrame *)(void *)g->anim->frame, 0, (const SfVector3 *)(void *)&pos);
    }
    EGSFrameUpdateHierarchy(g->anim->frame);
    npc->floor_y = pos.y;
    npc->path_flags = SF_NG_PATH->flags >> 4;
    g->anim->flags &= ~0x20;
    if ((SF_NG_RECORD(g->id)->flags & 0x8000) && SF_NG_TYPE(g->id) != 92) {
        g->flags |= 2;
    } else {
        g->flags &= ~2;
    }
    npc->xa_timer = rand() | 0xC0;
    if (SF_NG_TYPE(g->id) != 60) {
        PlayerCASInit(gobj, (SF_NG_WPN[SF_NG_INDEX(SF_NG_RECORD(g->id))].flags >> 3) & 7);
    }
    npc->cas_action = 0;
    refId = SF_NG_RECORD(g->id)->ref;
    if (refId >= 0 && (ref = SF_NG_RECORD(refId)->runtime) != 0) {
        type = SF_NG_TYPE(ref->id);
        if (type == 46) {
            npc->kind = 0;
            npc->voice = 12;
            npc->flags |= 8;
        } else if (g->npc->kind != 2 && (type == 55 || type == 44 || type == 61 || type == 33)) {
            npc->flags |= 0x1000000;
        }
    }
    kind = npc->kind;
    if (kind < 2) {
        npc->kind = kind + 98;
        npc->flags |= 1;
        NPCSetAwarenessLevel(gobj, 2, 1, 0);
        if (!(g->npc->kind & 1) && SF_NG_LEVEL == 0 && !(npc->flags & 8)) {
            npc->voice = 2;
        }
    } else {
        if (kind == 3) {
            npc->kind = 90;
            LevelSetLevelSpecificNpcID(g->id);
        }
        if (npc->kind == 4) {
            npc->kind = 91;
            LevelSetLevelSpecificNpcID2(g->id);
        }
        level = (SF_NG_RECORD(g->id)->flags & 0x300) >> 8;
        if (level >= 2) {
            NPCSetAwarenessLevel(gobj, level - 1, 1, 0);
        }
    }
    if ((SF_NG_LEVEL == 11 || SF_NG_LEVEL == 12) && SF_NG_TYPE(g->id) == 92) {
        npc->voice = 10;
    }
    if (SF_NG_TYPE(g->id) == 101) {
        npc->voice = 11;
        if (SF_NG_LEVEL != 13) {
            npc->flags |= 0x8000000;
            npc->flags |= 0x20000000;
        }
    }
#undef g
#undef SF_NG_INDEX
#undef SF_NG_TYPE
#undef SF_NG_RECORD
#undef SF_NG_PATH
#undef SF_NG_WPN
#undef SF_NG_PATH_ADDR
#undef SF_NG_LEVEL
#undef SF_NG_PLAYER
#undef SF_NG_MODELS
#undef SF_NG_OBJECTS
}

/* 0x800BFC68: PlaySoundVolPan (prototype MAP name). Starts a sound-table entry at an explicit volume and pan: keyed voices go through SsVoKeyOn with per-voice ADSR and looping-volume bookkeeping, sequence and SEP entries through SsSeqSetVol and SsSeqPlay/SsSepPlay. Retail adds the seq==99 guard and a StopSound before sequence/SEP playback. The mode switch jump table is the 64-byte rodata slot at 0x800135D4 (60-byte table plus retail zero padding). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int16_t PlaySoundVolPan(void *block, int16_t sound, int16_t vol, int16_t pan)
{
    typedef struct SfPvEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t seq;
        int8_t sep;
        uint8_t prog;
        uint8_t pad_06;
        uint8_t tone;
        uint8_t note;
        uint8_t vol;
        int16_t pan;
        uint8_t def_vol;
        uint8_t pad_0d;
        int16_t def_pan;
        int8_t voice_count;
        uint8_t play_tone;
        uint8_t mode;
        uint8_t pad_13;
        int32_t voices;
    } SfPvEntry;
    typedef struct SfPvBlock { uint8_t pad_00[4]; SfPvEntry *sounds; int32_t vab; uint8_t count; } SfPvBlock;
    extern int16_t gLoopsPaused;
    extern void EnterCriticalSection(void);
    extern void ExitCriticalSection(void);
    extern int32_t SsVoKeyOn(int32_t vab_prog, int32_t pitch, uint16_t left, uint16_t right);
    extern int16_t SsVoiceCheck(int32_t voice, int32_t vab_prog, int16_t note);
    extern void SsUtChangeADSR(int16_t voice, int16_t vab, int16_t prog, int16_t note, uint16_t adsr1, uint16_t adsr2);
    extern void SsUtKeyOffV(int16_t voice);
    extern void SsSeqSetVol(int16_t seq, int16_t left, int16_t right);
    extern void SsSeqPlay(int16_t seq, int8_t mode, int16_t count);
    extern void SsSepPlay(int16_t seq, int16_t sep, int8_t mode, int16_t count);
    SfPvEntry *sounds;
    int16_t left;
    int16_t right;
    int16_t i;
    int16_t ret;

    sounds = ((SfPvBlock *)block)->sounds;
    ret = sound;
    if (sound == -1) {
        return -1;
    }
    if (((SfPvBlock *)block)->count - 1 < sound) {
        return -1;
    }
    if (gVabBlock[((SfPvBlock *)block)->vab] == 0) {
        return -1;
    }
    if (gVabBlock[sounds[sound].vab] == 0) {
        return -1;
    }
    if ((sounds[sound].flags & 0x1F) == 11) {
        for (i = 0; i < sounds[sound].prog; i++) {
            if (sounds[i + sound + 1].voice_count == -1) {
                return PlaySoundVolPan(block, sound + (int16_t)(i + 1), vol, pan);
            }
            if ((sounds[i + sound + 1].flags & 0x1F) == 14
                && SsVoiceCheck((int16_t)GetVoiceFromField(sounds[sound].voices, i),
                                (sounds[sound].vab << 8) | sounds[sound].prog, sounds[sound].tone) != 0) {
                return PlaySoundVolPan(block, sound + (int16_t)(i + 1), vol, pan);
            }
        }
        return -1;
    }
    if (vol != -2) {
        if (vol == -1) {
            sounds[sound].vol = sounds[sound].def_vol;
        } else {
            sounds[sound].vol = vol;
        }
    }
    if (pan != -2) {
        if (pan == -1) {
            sounds[sound].pan = sounds[sound].def_pan;
        } else {
            sounds[sound].pan = pan;
        }
    }
    if (gReverbWaiting != 0) {
        ReverbOn();
    }
    switch (sounds[sound].flags & 0x1F) {
    case 0:
        sub_800C34C0(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
        if (left != 0 || right != 0) {
            EnterCriticalSection();
            SsVoKeyOn((sounds[sound].vab << 8) | sounds[sound].prog, (sounds[sound].tone << 8) | sounds[sound].note, left, right);
            ExitCriticalSection();
        }
        break;
    case 14:
        sub_800C34C0(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
        if (left != 0 || right != 0) {
            if (sounds[sound].voice_count != -1) {
                for (i = 0; i < sounds[sound].voice_count; i++) {
                    if (SsVoiceCheck((int16_t)GetVoiceFromField(sounds[sound].voices, i),
                                     (sounds[sound].vab << 8) | sounds[sound].prog, sounds[sound].tone) == 0) {
                        SsUtChangeADSR((int16_t)GetVoiceFromField(sounds[sound].voices, i), sounds[sound].vab,
                                       sounds[sound].prog, sounds[sound].tone, 0, 0);
                        SsUtKeyOffV((int16_t)GetVoiceFromField(sounds[sound].voices, i));
                    }
                }
            }
            EnterCriticalSection();
            sounds[sound].voices = SsVoKeyOn((sounds[sound].vab << 8) | sounds[sound].prog,
                                             (sounds[sound].tone << 8) | sounds[sound].note, left, right);
            ExitCriticalSection();
            sounds[sound].voice_count = 0;
            for (i = 0; i < 24; i++) {
                if ((sounds[sound].voices >> i) & 1) {
                    sounds[sound].voice_count++;
                }
            }
            if (sounds[sound].voice_count == 0) {
                sounds[sound].voice_count = -1;
            }
        }
        break;
    case 1:
        gLoopsPaused = 0;
        if (sounds[sound].voice_count != -1) {
            return -1;
        }
        sub_800C34C0(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
        EnterCriticalSection();
        sounds[sound].voices = SsVoKeyOn((sounds[sound].vab << 8) | sounds[sound].prog,
                                         (sounds[sound].tone << 8) | sounds[sound].note, 1, 1);
        ExitCriticalSection();
        sounds[sound].voice_count = 0;
        sounds[sound].play_tone = sounds[sound].tone;
        for (i = 0; i < 24; i++) {
            if ((sounds[sound].voices >> i) & 1) {
                sounds[sound].voice_count++;
            }
        }
        if (sounds[sound].voice_count == 0) {
            sounds[sound].voice_count = -1;
        }
        SetLoopingVolume((SfLoopSound *)(void *)&sounds[sound], left, right);
        break;
    case 2:
        if (sounds[sound].seq != 99) {
            sub_800C34C0(sounds[sound].vol, sounds[sound].pan, &left, &right, sounds[sound].mode);
            if (left != 0 || right != 0) {
                StopSound(block, sound);
                if (sounds[sound].sep == -1) {
                    SsSeqSetVol(sounds[sound].seq, left, right);
                    SsSeqPlay(sounds[sound].seq, 1, sounds[sound].prog);
                } else {
                    sub_800F7AFC(sounds[sound].seq, sounds[sound].sep, left, right);
                    SsSepPlay(sounds[sound].seq, sounds[sound].sep, 1, sounds[sound].prog);
                }
                break;
            }
        }
        /* fall through */
    case 7:
    case 8:
    case 9:
    case 10:
        ret = -1;
        break;
    }
    return ret;
}

/* 0x8006CFBC: SoundProcessThreat (prototype MAP name). Scans the active NPC list for the highest threat and the nearest threatening NPCs, then derives the music excite level from mExciteLevelModTable (threat tier base, per-rank distance weights over the divisor byte, chase level and the shooting bonus), clamped to 1..100. Retail masks the threat word with 0xFFFF3FFF, forces 2744 for NPCs with state flag 2, and adds SfSoundExciteChaseLevel. The table is read bytewise through an access alias; getNPCIndex is reached absolutely through an unsized alias, as retail does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SoundProcessThreat(uint8_t *player)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t sfThreatObjs[] __asm__("gameObjectsInfo");
#define SF_THREAT_OBJS (*(uint8_t **)sfThreatObjs)
    extern int8_t sfExciteMod[] __asm__("mExciteLevelModTable");
    extern int16_t sfThreatNpcIndex[] __asm__("getNPCIndex");
#define SF_THREAT_NPC_INDEX (sfThreatNpcIndex[0])
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define SF_THREAT_OBJS ((uint8_t *)gameObjectsInfo)
    extern int8_t mExciteLevelModTable[];
#define sfExciteMod mExciteLevelModTable
    extern int16_t getNPCIndex;
#define SF_THREAT_NPC_INDEX getNPCIndex
#endif
    extern int32_t npcList[];
    extern uint8_t SfSoundExciteShootByte;
    extern int32_t SfSoundExciteChaseLevel;
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern int32_t SysUpdateMusicExciteLevel(int32_t a1);
    int32_t me[3];
    int32_t them[3];
    int32_t dists[4];
    int32_t dist;
    int32_t count;
    int32_t minDist;
    int32_t maxThreat;
    int32_t idx;
    int32_t m;
    int32_t n;
    int32_t i;
    int32_t threat;
    int32_t total;
    int32_t v;
    int32_t level;
    int32_t *t;
    int32_t *f;
    uint8_t *gobj;

    count = 0;
    minDist = 21312;
    maxThreat = 0;
    t = *(int32_t **)(*(uint8_t **)(player + 8) + 12);
    me[0] = t[5];
    SF_THREAT_NPC_INDEX = 0;
    me[1] = t[6];
    me[2] = t[7];
    me[1] = -me[1];
    dist = -1;
    idx = -1;
    for (m = SF_THREAT_NPC_INDEX; m < 6; m++) {
        idx = npcList[m];
        if (idx >= 0) {
            SF_THREAT_NPC_INDEX = m + 1;
            break;
        }
    }
    while (idx >= 0) {
        gobj = *(uint8_t **)(SF_THREAT_OBJS + idx * 76 + 52);
        f = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        them[0] = f[5];
        them[1] = f[6];
        them[2] = f[7];
        them[1] = -them[1];
        threat = *(int32_t *)(*(uint8_t **)(gobj + 20) + 212) & 0xFFFF3FFF;
        if (*(int32_t *)(*(uint8_t **)(gobj + 28) + 32) & 2) {
            threat = 2744;
        }
        if (maxThreat < threat) {
            maxThreat = threat;
        }
        if (threat > 0 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)me, (uint32_t)(uintptr_t)them, (uint32_t)(uintptr_t)&dist);
            if (dist < minDist) {
                minDist = dist;
                dists[count] = dists[0];
                dists[0] = minDist;
            } else {
                dists[count] = dist;
            }
            if (count < 5) {
                count++;
            }
        }
        idx = -1;
        for (n = SF_THREAT_NPC_INDEX; n < 6; n++) {
            idx = npcList[n];
            if (idx >= 0) {
                SF_THREAT_NPC_INDEX = n + 1;
                break;
            }
        }
    }
    threat = 0;
    if (maxThreat == 0) {
        threat = sfExciteMod[5];
    } else if (maxThreat == 1) {
        threat = sfExciteMod[6];
    } else if (maxThreat >= 1351 && maxThreat < 2744) {
        threat = sfExciteMod[7];
    } else if (maxThreat >= 2744 && maxThreat < 4096) {
        threat = sfExciteMod[8];
    } else if (maxThreat == 4096) {
        threat = sfExciteMod[9];
    }
    total = 0;
    for (i = 0; i < count; i++) {
        v = ((3200 - dists[i]) >> 5) / sfExciteMod[4];
        if (v < 0) {
            v = 0;
        }
        total += sfExciteMod[i] * v / sfExciteMod[4];
    }
    level = threat + total + SfSoundExciteChaseLevel;
    if (SfSoundExciteShootByte) {
        level += sfExciteMod[10];
    }
    if (level > 100) {
        level = 100;
    } else if (level < 1) {
        level = 1;
    }
    SysUpdateMusicExciteLevel(level);
#undef SF_THREAT_OBJS
#undef SF_THREAT_NPC_INDEX
#ifndef SF_PS1_MATCHING
#undef sfExciteMod
#endif
}

/* 0x8005F204: NPCCreateGenerator (prototype and demo MAP name). Spawns a generator NPC into a gameObjectsInfo slot: records the path and model, chooses the spawn kind by level (level 14 rolls rand() between 6 and 8), and for side-0/side-1 generator types caps levels 0, 14 and 15 by the live per-side NPC counts before setting the path start, with retail-only level 15 kinds 16 and 10. Type 3 spawns an elite with 500 health. It then links the model animation, applies the per-level health from D_8010C898, initialises the NPC and activates it with the sniper camera when a scope weapon is up. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t NPCCreateGenerator(uint8_t *gen, int32_t id, int32_t path, int32_t variant)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfNcgObjects[] __asm__("gameObjectsInfo");
    extern uint8_t *sfNcgModels[] __asm__("gameObjectsModelInfo");
    extern int16_t sfNcgLevel[] __asm__("gSysInfo");
    extern uint16_t sfNcgHealth[] __asm__("D_8010C898");
    extern int32_t sfNcgWeapon[] __asm__("gCurrentWeapon");
    extern void *sfNcgSniperCam[] __asm__("gSniperCam");
    extern void **sfNcgCamera[] __asm__("gCamera");
    extern void sfNcgActivate(uint8_t *gobj, void *camera, void *sniper) __asm__("GSActivateGameObject");
#define SF_NCG_OBJECTS sfNcgObjects[0]
#define SF_NCG_MODELS sfNcgModels[0]
#define SF_NCG_LEVEL sfNcgLevel[0]
#define SF_NCG_HEALTH sfNcgHealth
#define SF_NCG_WEAPON sfNcgWeapon[0]
#define SF_NCG_SNIPER_CAM sfNcgSniperCam[0]
#define SF_NCG_ACTIVATE(o, s) sfNcgActivate((o), sfNcgCamera[0][0], (s))
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern uint16_t gSysInfo[];
    extern uint16_t D_8010C898[];
    extern int32_t gCurrentWeapon[];
    extern void GSActivateGameObject(const uint8_t *object);
#define SF_NCG_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_NCG_MODELS ((uint8_t *)gameObjectsModelInfo)
#define SF_NCG_LEVEL ((int16_t)gSysInfo[0])
#define SF_NCG_HEALTH D_8010C898
#define SF_NCG_WEAPON gCurrentWeapon[0]
#define SF_NCG_SNIPER_CAM ((void *)gSniperCamHostView)
#define SF_NCG_ACTIVATE(o, s) ((void)(s), GSActivateGameObject(o))
    static const uint8_t gSniperCamHostView[1] = { 0 };
#endif
    typedef struct SfNcgNpc { uint8_t pad_00[32]; uint32_t flags; } SfNcgNpc;
    extern uint32_t gSniperMode;
    extern uint8_t SfNpcLiveCountSide0;
    extern uint8_t SfNpcLiveCountSide1;
    extern int rand(void);
    extern int32_t EGSAnimHMDLinkModel(uint8_t *anim, int32_t tmd);
    extern void NPCGobjInit(uint8_t *gobj);
    uint8_t *info;
    int32_t pathValue;
    uint8_t *obj;
    uint8_t model;
    int32_t elite;
    int32_t kind;
    uint32_t flags;
    uint8_t *health;
    uint16_t hp;
    void *sniper;

    info = (uint8_t *)(id * 76 + (uintptr_t)SF_NCG_OBJECTS);
    pathValue = (*(int32_t **)(gen + 8))[path];
    obj = *(uint8_t **)(info + 52);
    model = (*(uint8_t **)(gen + 12))[variant];
    *(int32_t *)(info + 40) = 99;
    *(int32_t *)(info + 44) = pathValue;
    *(uint32_t *)info = model;
    elite = 0;
    if (SF_NCG_LEVEL == 14) {
        kind = !(rand() & 1) ? 6 : 8;
    } else {
        kind = 9;
    }
    if ((*(uint16_t *)(gen + 2) & 0x1F) == 1) {
        if ((SF_NCG_LEVEL == 14 || SF_NCG_LEVEL == 15) && SfNpcLiveCountSide0 >= 3) {
            return 0;
        }
        if (SF_NCG_LEVEL == 0 && SfNpcLiveCountSide0 >= 2) {
            return 0;
        }
        if (SF_NCG_LEVEL == 15) {
            kind = 16;
        }
        *(int32_t *)(SF_NCG_OBJECTS + id * 76 + 40) = 0;
        flags = (*(uint16_t *)(gen + 2) & 0xFFE0) | kind;
    } else if ((*(uint16_t *)(gen + 2) & 0x1F) == 15) {
        if ((SF_NCG_LEVEL == 14 || SF_NCG_LEVEL == 15) && SfNpcLiveCountSide1 >= 3) {
            return 0;
        }
        if (SF_NCG_LEVEL == 0 && SfNpcLiveCountSide1 >= 3) {
            return 0;
        }
        *(int32_t *)(SF_NCG_OBJECTS + id * 76 + 40) = 1;
        if (SF_NCG_LEVEL == 3) {
            kind = 4;
        } else if (SF_NCG_LEVEL == 0) {
            kind = 2;
        }
        if (SF_NCG_LEVEL == 15) {
            kind = 10;
        }
        flags = (*(uint16_t *)(gen + 2) & 0xFFE0) | kind;
    } else if ((*(uint16_t *)(gen + 2) & 0x1F) == 3) {
        elite = 1;
        flags = *(uint16_t *)(gen + 2) & 0xFFE0;
    } else {
        flags = *(uint16_t *)(gen + 2);
    }
    *(uint32_t *)(SF_NCG_OBJECTS + id * 76 + 36) = flags & 0x7FFF;
    EGSAnimHMDLinkModel(*(uint8_t **)(obj + 8), *(int32_t *)(SF_NCG_MODELS + model * 20 + 8));
    health = *(uint8_t **)(obj + 24);
    hp = SF_NCG_HEALTH[SF_NCG_LEVEL];
    *(uint16_t *)(health + 6) = hp;
    *(uint16_t *)(health + 8) = hp;
    NPCGobjInit(obj);
    if (elite) {
        health = *(uint8_t **)(obj + 24);
        *(uint16_t *)(health + 6) = 500;
        *(uint16_t *)(health + 8) = 500;
        (*(SfNcgNpc **)(obj + 28))->flags |= 2;
    }
    (*(SfNcgNpc **)(obj + 28))->flags |= 0x20;
    sniper = 0;
    if (gSniperMode && (SF_NCG_WEAPON == 12 || SF_NCG_WEAPON == 13 || SF_NCG_WEAPON == 18)) {
        sniper = SF_NCG_SNIPER_CAM;
    }
    obj[35] &= ~2;
    SF_NCG_ACTIVATE(obj, sniper);
    return 1;
}

/* 0x8004F048: ParticleHitFlakJacket (prototype MAP name). Emits a spark burst off a hit object's flak jacket along the impact normal, skipped for the player while scoped. Retail takes the side offset from sub_800D0028 for live objects, biases it by the camera facing for the player, widens the smoke size for objects, and records the object id, type and side before the chain test; a dust burst follows when the object is in CAS state 2. gCamera is reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticleHitFlakJacket(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal)
{
    typedef struct SfFlakVec { int32_t x, y, z, pad; } SfFlakVec;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfFlakObjects[] __asm__("gameObjectsInfo");
    extern uint32_t sfFlakSniper[] __asm__("gSniperMode");
    extern int32_t sfFlakPlayer[] __asm__("gPlayerOffset");
#define SF_FLAK_OBJECTS sfFlakObjects[0]
#define SF_FLAK_SNIPER sfFlakSniper[0]
#define SF_FLAK_PLAYER sfFlakPlayer[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSniperMode;
    extern int32_t gPlayerOffset;
#define SF_FLAK_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_FLAK_SNIPER gSniperMode
#define SF_FLAK_PLAYER gPlayerOffset
#endif
#define SF_FLAK_FRAME (**(uint8_t ***)gCamera)
    extern int32_t gParticleSmokeSize;
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfFlakVec at;
    SfFlakVec n;
    SfFlakVec view;
    uint8_t *gobj;
    int32_t side;
    int32_t behind;
    uint8_t *group;
    uint8_t *dust;

    side = 0;
    behind = 0;
    gobj = 0;
    if (id >= 0) {
        gobj = *(uint8_t **)(SF_FLAK_OBJECTS + id * 76 + 52);
    }
    if (SF_FLAK_SNIPER && id == SF_FLAK_PLAYER) {
        return 0;
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)normal, (uint32_t)(uintptr_t)&n);
    at.x = pos[0] + (n.x >> 10);
    at.y = pos[1] + (n.y >> 10);
    at.z = pos[2] + (n.z >> 10);
    ParticleInitEmitterPoint((const SfOffset4 *)&at);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(8, 0x406080);
    if (gobj != 0) {
        side = (int16_t)sub_800D0028(*(uint8_t **)(gobj + 8));
    }
    if (id == SF_FLAK_PLAYER) {
        view.x = *(int16_t *)(SF_FLAK_FRAME + 4);
        view.y = *(int16_t *)(SF_FLAK_FRAME + 10);
        view.z = *(int16_t *)(SF_FLAK_FRAME + 16);
        view.y = -view.y;
        behind = 8;
        if (n.x * view.x + n.z * view.z > 0) {
            side += 50;
        } else {
            side -= 20;
        }
    }
    gParticleSmokeSize = behind | (gobj != 0 ? 0x10420 : 0x420);
    ParticleInitDirection((const SfVector3 *)&n, 8191, 2);
    group = ParticlePoolAllocate(8, 0);
    if (group != 0) {
        group[35] = 5;
        *(int16_t *)(group + 26) = -64;
        *(int32_t *)(group + 44) = 7;
        *(int16_t *)(group + 28) = 0;
        *(int32_t *)(group + 48) = 3;
        ParticleStart(group, 8);
        *(int16_t *)(group + 20) = (int16_t)id;
        group[36] = 3;
        group[38] = (uint8_t)side;
        if (chain >= 0) {
            if (!(**(uint32_t **)(gobj + 16) & 2)) {
                return group;
            }
            ParticleInitEmitterPoint((const SfOffset4 *)&at);
            ParticleInitAngle(1365, 0, 255);
            ParticleInitLifeColorFade(5, 0x808080);
            gParticleSmokeSize = behind | (gobj != 0 ? 0x20220 : 0x220);
            ParticleInitDirection((const SfVector3 *)&n, 511, 0);
            dust = ParticlePoolAllocate(6, 0);
            if (dust != 0) {
                dust[35] = 6;
                *(int16_t *)(dust + 26) = -16;
                *(int16_t *)(dust + 28) = 0;
                *(int32_t *)(dust + 44) = 9;
                *(int32_t *)(dust + 48) = 0;
                ParticleStart(dust, 6);
                dust[38] = (uint8_t)side;
                *(int16_t *)(dust + 20) = (int16_t)id;
            }
        }
    }
    return group;
#undef SF_FLAK_OBJECTS
#undef SF_FLAK_SNIPER
#undef SF_FLAK_PLAYER
#undef SF_FLAK_FRAME
}

/* 0x8005AE20: doShootingLogic (prototype MAP name). Decides whether an armed NPC (or the armed player object) fires this frame: it bails for dead targets, pending shot timers, kneel mode 1, level state 4, dead shooters and the stand-down timer; mode 2 always fires, a flagged NPC fires on a live player, and otherwise it fires when the target's victim is more than 640 units from the shared NPC view origin. A firing shooter leaves kneel, requests CAS action 43 and arms its shot timer with a burst multiplier (3 for burst weapons, else 1) times 1-4. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void doShootingLogic(uint8_t *obj, int32_t dist)
{
    typedef struct SfDslVec { int32_t vx, vy, vz, pad; } SfDslVec;
    typedef struct SfDslWeapon { uint8_t pad_00[12]; uint32_t flags; uint8_t pad_10[16]; } SfDslWeapon;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfDslObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfDslPlayer[] __asm__("gPlayerOffset");
    extern int32_t sfDslWeapon[] __asm__("gCurrentWeapon");
    extern int16_t sfDslLevel[] __asm__("gSysInfo");
    extern SfDslWeapon sfDslWeapons[] __asm__("gWeaponInfo");
    extern SfDslVec sfDslOrigin[] __asm__("SfNpcViewOrigin");
#define SF_DSL_OBJECTS sfDslObjects[0]
#define SF_DSL_PLAYER sfDslPlayer[0]
#define SF_DSL_WEAPON sfDslWeapon[0]
#define SF_DSL_LEVEL sfDslLevel[0]
#define SF_DSL_WEAPONS sfDslWeapons
#define SF_DSL_ORIGIN sfDslOrigin
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
    extern uint16_t gSysInfo[];
    extern uint8_t gWeaponInfo[];
    extern int32_t *sf_host_npc_view_origin(void);
#define SF_DSL_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_DSL_PLAYER gPlayerOffset
#define SF_DSL_WEAPON gCurrentWeapon[0]
#define SF_DSL_LEVEL ((int16_t)gSysInfo[0])
#define SF_DSL_WEAPONS ((SfDslWeapon *)(void *)gWeaponInfo)
#define SF_DSL_ORIGIN ((SfDslVec *)(void *)sf_host_npc_view_origin())
#endif
#define SF_DSL_REC(i) ((uint8_t *)((uintptr_t)((i) * 76) + (uintptr_t)SF_DSL_OBJECTS))
#define SF_DSL_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#define SF_DSL_RUNTIME(i) (*(uint8_t **)(SF_DSL_REC(i) + 52))
#define SF_DSL_HEALTH(o) (*(int16_t *)(*(uint8_t **)((o) + 24) + 8))
#define SF_DSL_FRAME(o) (*(uint8_t **)(*(uint8_t **)((o) + 8) + 12))
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern int32_t npcRequestKneelRelease(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int rand(void);
    uint8_t *npc;
    int32_t shoot;
    uint8_t *rec;
    uint8_t *target;
    uint8_t *victim;
    uint8_t *cas;
    uint8_t mode;
    SfDslVec pos;
    int32_t d;

    (void)dist;
    npc = *(uint8_t **)(obj + 28);
    shoot = 0;
    if (**(int16_t **)(obj + 20) < 0 || npc[65] != 0) {
        return;
    }
    if (*(int16_t *)(obj + 2) != SF_DSL_PLAYER) {
        rec = SF_DSL_REC(*(int16_t *)(obj + 2));
        if (rec[36] == 0 && (*(uint32_t *)(rec + 36) & 0x3000) != 0x1000
            && (*(uint32_t *)(rec + 36) & 0x3000) != 0x2000) {
            return;
        }
    } else if (SF_DSL_WEAPON == 0) {
        return;
    }
    mode = npc[75];
    if (mode == 1 || SF_DSL_LEVEL == 4 || SF_DSL_HEALTH(obj) <= 0 || npc[76] != 0) {
        return;
    }
    if (mode == 2) {
        shoot = 1;
    }
    if ((*(uint32_t *)(npc + 32) & 0x100) && *(int16_t *)(*(uint8_t **)(obj + 20) + 88) > 0) {
        if (SF_DSL_HEALTH(SF_DSL_RUNTIME(SF_DSL_PLAYER)) > 0) {
            shoot = 1;
        }
    } else {
        target = *(uint8_t **)(obj + 20);
        if (*(int16_t *)target >= 0 && *(int16_t *)(target + 92) >= 0 && (*(uint32_t *)(target + 4) & 8)) {
            victim = SF_DSL_RUNTIME(*(int16_t *)(target + 92));
            if (SF_DSL_HEALTH(victim) > 0 && *(uint8_t **)(victim + 28) == 0) {
                pos.vx = *(int32_t *)(SF_DSL_FRAME(victim) + 20);
                pos.vy = *(int32_t *)(SF_DSL_FRAME(victim) + 24);
                pos.vz = *(int32_t *)(SF_DSL_FRAME(victim) + 28);
                pos.vy = -pos.vy;
                EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)SF_DSL_ORIGIN, (uint32_t)(uintptr_t)&pos,
                                                        (uint32_t)(uintptr_t)&d);
                if (d > 640) {
                    shoot = 1;
                }
            }
        }
    }
    if (!shoot) {
        return;
    }
    shoot = !((SF_DSL_WEAPONS[*(int16_t *)(obj + 2) != SF_DSL_PLAYER
                              ? SF_DSL_INDEX(SF_DSL_REC(*(int16_t *)(obj + 2)))
                              : SF_DSL_WEAPON].flags >> 8) & 7) ? 1 : 3;
    if (!(**(uint32_t **)(obj + 16) & 0x20)) {
        npcRequestKneelRelease(obj);
    }
    cas = *(uint8_t **)(obj + 16);
    if (!(*(uint32_t *)cas & 0x100) && cas != 0) {
        CASRequestAction(*(int16_t *)(obj + 2), 43);
        npc[76] = 10;
    }
    npc[65] = (uint8_t)(shoot * ((rand() & 3) + 1));
#undef SF_DSL_OBJECTS
#undef SF_DSL_PLAYER
#undef SF_DSL_WEAPON
#undef SF_DSL_LEVEL
#undef SF_DSL_WEAPONS
#undef SF_DSL_ORIGIN
#undef SF_DSL_REC
#undef SF_DSL_INDEX
#undef SF_DSL_RUNTIME
#undef SF_DSL_HEALTH
#undef SF_DSL_FRAME
}

/* 0x8004EC5C: ParticleHitGobj (prototype MAP name). Emits the 20-particle spark burst for a bullet hitting an object, along the impact normal, skipped for the player while scoped. Retail takes the side offset from sub_800D0028 for live objects, biases it by the camera facing for the player and widens the smoke size for objects. Non-player objects above the default particle floor that are not badly hurt add a heavier debris burst; the player instead adds a dust burst when in CAS state 2. gCamera and gPlayerOffset are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticleHitGobj(int32_t chain, int32_t id, const int32_t *pos, const int32_t *normal)
{
    typedef struct SfHitVec { int32_t x, y, z, pad; } SfHitVec;
    typedef struct SfHitGroup { uint8_t pad_00[20]; int16_t id; } SfHitGroup;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfHitObjects[] __asm__("gameObjectsInfo");
    extern uint32_t sfHitSniper[] __asm__("gSniperMode");
#define SF_HIT_OBJECTS sfHitObjects[0]
#define SF_HIT_SNIPER sfHitSniper[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSniperMode;
#define SF_HIT_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_HIT_SNIPER gSniperMode
#endif
    extern int32_t gPlayerOffset;
#define SF_HIT_PLAYER gPlayerOffset
#define SF_HIT_FRAME (**(uint8_t ***)gCamera)
    extern int32_t gParticleSmokeSize;
    extern int16_t SfParticleDefaultFloor;
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitLifeColorFade(int32_t life, uint32_t color);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
    SfHitVec n;
    SfHitVec at;
    SfHitVec view;
    uint8_t *gobj;
    int32_t side;
    int32_t behind;
    uint8_t *group;
    uint8_t *dust;
    int32_t life;
    int32_t kind;
    int32_t hp;

    side = -16;
    behind = 0;
    gobj = 0;
    if (id >= 0) {
        gobj = *(uint8_t **)(SF_HIT_OBJECTS + id * 76 + 52);
    }
    if (SF_HIT_SNIPER && id == SF_HIT_PLAYER) {
        return 0;
    }
    if (gobj != 0) {
        side = (int16_t)sub_800D0028(*(uint8_t **)(gobj + 8));
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)normal, (uint32_t)(uintptr_t)&n);
    at.x = pos[0] + (n.x >> 10);
    at.y = pos[1] + (n.y >> 10);
    at.z = pos[2] + (n.z >> 10);
    ParticleInitEmitterPoint((const SfOffset4 *)&at);
    ParticleInitAngle(1365, 0, 255);
    ParticleInitLifeColorFade(15, 200);
    if (id == SF_HIT_PLAYER) {
        view.x = *(int16_t *)(SF_HIT_FRAME + 4);
        view.y = *(int16_t *)(SF_HIT_FRAME + 10);
        view.z = *(int16_t *)(SF_HIT_FRAME + 16);
        view.y = -view.y;
        behind = 8;
        if (n.x * view.x + n.z * view.z > 0) {
            side += 50;
        } else {
            side -= 20;
        }
    }
    ParticleInitDirection((const SfVector3 *)&n, 8191, 1);
    gParticleSmokeSize = behind | (gobj != 0 ? 0x10430 : 0x430);
    group = ParticlePoolAllocate(20, 0);
    if (group != 0) {
        group[35] = 8;
        *(int16_t *)(group + 26) = -1024;
        life = 7;
        kind = 3;
        *(int16_t *)(group + 28) = SfParticleDefaultFloor;
        *(int32_t *)(group + 44) = life;
        *(int32_t *)(group + 48) = kind;
        ParticleStart(group, 20);
        if (chain < 0 || gobj == 0) {
            return group;
        }
        ((SfHitGroup *)group)->id = (int16_t)id;
        if (id != SF_HIT_PLAYER) {
            hp = *(int16_t *)(*(uint8_t **)(gobj + 24) + 12);
            group[38] = (uint8_t)side;
            if (hp < 51 && hp < *(int16_t *)(*(uint8_t **)(gobj + 24) + 8)) {
                return group;
            }
            if (SfParticleDefaultFloor < at.y) {
                ParticleInitLifeColor(12, 200);
                gParticleSmokeSize = 0x10490;
                ParticleInitDirection((const SfVector3 *)&n, 32767, 0);
                dust = ParticlePoolAllocate(8, 0);
                if (dust != 0) {
                    dust[35] = 3;
                    *(int16_t *)(dust + 28) = SfParticleDefaultFloor;
                    *(int16_t *)(dust + 26) = -5259;
                    *(int32_t *)(dust + 44) = life;
                    *(int32_t *)(dust + 48) = kind;
                    ParticleStart(dust, 8);
                    dust[38] = (uint8_t)side;
                    *(int16_t *)(dust + 20) = (int16_t)id;
                }
            }
        } else {
            group[38] = (uint8_t)side;
            if (!(**(uint32_t **)(gobj + 16) & 2)) {
                return group;
            }
            ParticleInitEmitterPoint((const SfOffset4 *)&at);
            ParticleInitAngle(1365, 0, 255);
            ParticleInitLifeColorFade(8, 128);
            gParticleSmokeSize = 0x20228;
            ParticleInitDirection((const SfVector3 *)&n, 511, 0);
            dust = ParticlePoolAllocate(6, 0);
            if (dust != 0) {
                dust[35] = 6;
                *(int16_t *)(dust + 26) = -16;
                *(int16_t *)(dust + 28) = 0;
                *(int32_t *)(dust + 44) = 9;
                *(int32_t *)(dust + 48) = 0;
                ParticleStart(dust, 6);
                dust[38] = (uint8_t)side;
                *(int16_t *)(dust + 20) = (int16_t)id;
            }
        }
    }
    return group;
#undef SF_HIT_OBJECTS
#undef SF_HIT_SNIPER
#undef SF_HIT_PLAYER
#undef SF_HIT_FRAME
}

/* 0x8003A3C8: _LOSPoint2Point (prototype MAP name). Point-to-point line-of-sight query: builds the segment context (origin, delta, midpoint, radius = half length + 0xF00) in the current gGabeSector, runs the collision walk (sub_80076C58, ignoring the source object when it is the 666 sentinel) and copies the hit flag, position, normal and info back to the request. Retail adds an optional window pass: WindowLOSLoop on the scratchpad stack, the window-hit flag from losWindowCount and a copy of dummyCobjInfo tagged with the first window object. The 16-byte stack slot below the context is unused in retail. gGabeSector is reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t _LOSPoint2Point(void *request)
{
    typedef struct SfLosVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosVec;
    typedef struct SfLosHitInfo {
        uint32_t obj;
        uint8_t kind;
        uint8_t b05;
        uint8_t b06;
        uint8_t b07;
        uint8_t b08;
        uint8_t pad09[3];
        uint32_t w0c;
        uint32_t w10;
    } SfLosHitInfo;
    typedef struct SfLosRequest {
        SfLosVec *from;
        SfLosVec *to;
        uint32_t from_obj;
        uint32_t to_obj;
        uint8_t opaque10[12];
        uint8_t *no_hit;
        SfLosVec *hit_pos;
        SfLosVec *hit_normal;
        SfLosHitInfo *hit_info;
        uint8_t *window_hit;
        SfLosHitInfo *window_info;
    } SfLosRequest;
    typedef struct SfLosContext {
        int16_t sector;
        uint8_t pad02[2];
        uint32_t w04;
        uint8_t want_none;
        uint8_t opaque09[151];
        uint32_t ignore;
        uint32_t target;
        uint8_t first;
        uint8_t pad_a9[3];
        SfLosVec from;
        SfLosVec delta;
        SfLosVec mid;
        int32_t radius;
        int32_t length;
        int32_t half_length;
        int32_t nearest;
        uint8_t hit;
        uint8_t pad_ed[3];
        SfLosVec hit_pos;
        SfLosVec hit_normal;
        SfLosHitInfo hit_info;
    } SfLosContext;
#define SF_LOS_HALF(v) ((v) >= 0 ? (v) >> 1 : -(-(v) >> 1))
#ifdef SF_PS1_MATCHING
    extern int32_t sfLosWindowCount[] __asm__("losWindowCount");
#define SF_LOS_WINDOW_COUNT sfLosWindowCount[0]
#else
    extern int32_t losWindowCount;
#define SF_LOS_WINDOW_COUNT losWindowCount
#endif
    extern int32_t losWindowArray[];
    extern SfLosHitInfo dummyCobjInfo;
    extern int16_t gGabeSector;
    extern void sub_80076C58();
    extern void WindowLOSLoop(void *ctx);
    SfLosRequest *r = (SfLosRequest *)request;
    SfLosVec from;
    SfLosVec delta;
    SfLosVec half;
    SfLosVec mid;
    SfLosVec unused_view;
    SfLosContext ctx;
    int32_t length;
    int32_t half_length;
    SfLosContext *pctx;

    (void)unused_view;
    from = *r->from;
    delta.x = r->to->x - r->from->x;
    delta.y = r->to->y - r->from->y;
    delta.z = r->to->z - r->from->z;
    EGSMath_VectorModulus(&delta, &length);
    half_length = SF_LOS_HALF(length);
    half.x = SF_LOS_HALF(delta.x);
    half.y = SF_LOS_HALF(delta.y);
    half.z = SF_LOS_HALF(delta.z);
    mid.x = from.x + half.x;
    mid.y = from.y + half.y;
    mid.z = from.z + half.z;
    ctx.w04 = 0;
    ctx.sector = gGabeSector;
    ctx.want_none = r->hit_pos == 0;
    ctx.from = from;
    ctx.delta = delta;
    ctx.mid = mid;
    ctx.ignore = r->from_obj;
    ctx.target = r->to_obj;
    ctx.radius = half_length + 0xF00;
    ctx.length = length;
    ctx.half_length = half_length;
    ctx.first = 1;
    ctx.nearest = 0x7FFFFFFF;
    ctx.hit = 0;
    ctx.hit_pos = *r->to;
    if (r->to_obj != 0) {
        ctx.hit_info.obj = r->to_obj;
        ctx.hit_info.kind = 2;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    } else {
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    }
    sub_80076C58((void *)&ctx, 0, r->from_obj == 666);
    if (r->no_hit != 0) {
        *r->no_hit = ctx.hit != 1;
    }
    if (r->hit_pos != 0) {
        *r->hit_pos = ctx.hit_pos;
        if (r->hit_normal != 0 && ctx.hit == 1) {
            *r->hit_normal = ctx.hit_normal;
        }
        if (r->hit_info != 0) {
            *r->hit_info = ctx.hit_info;
        }
    }
    if (r->window_hit != 0 && r->window_info != 0) {
        ctx.hit = 0;
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
        pctx = &ctx;
        SF_SPAD_CALL1(WindowLOSLoop, pctx);
        *r->window_hit = SF_LOS_WINDOW_COUNT != 0;
        {
            SfLosHitInfo *dummy = &dummyCobjInfo;
            dummy->kind = 2;
            dummy->obj = (uint32_t)losWindowArray[0];
            *r->window_info = *dummy;
        }
    }
    return 0;
#undef SF_LOS_HALF
#undef SF_LOS_WINDOW_COUNT
}

/* 0x80021B68: GameCamDeathViewCASAnimCB (prototype MAP name). Player death-animation callback: letterboxes the screen, takes a randomised side-on view direction from the player facing and, for the retail death animations 15-18, 77, 81 and 96, may place a close death camera (sub_8001D494) looking back at the body. Retail adds animation 20 (forwarded to PlayerLandCASAnimCB, with a view unless the camera is in mode 12), takes the camera flag as a third argument, and either stops a playing XA, plays the forced track in SfWord_80116B4C, or picks a random quip from the D_80103E38, D_80103E7C or D_80103EC0 (prototype mQuipDeaths) tables. gameObjectsInfo, gPlayerOffset and SfWord_80116B4C are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void GameCamDeathViewCASAnimCB(int16_t id, uint32_t anim, int32_t flag)
{
    typedef struct SfDeathVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDeathVec;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern int rand(void);
    extern int32_t GameCameraSetCollision(uint8_t collision);
    extern int32_t SfWord_80116B4C;
    extern uint8_t SfData_80118438[];
    extern uint8_t D_80103E38[];
    extern uint8_t D_80103E7C[];
    extern uint8_t D_80103EC0[];
    extern void sub_8001D494(int32_t mode, int32_t view, uint8_t *gobj, int32_t a3, SfDeathVec *eye, SfDeathVec *look,
                             uint8_t *slot, int32_t flag);
#ifdef SF_PS1_MATCHING
    extern void PlayerLandCASAnimCB(int16_t id, int32_t anim, int32_t flag);
#define SF_DEATH_LAND_CB PlayerLandCASAnimCB
#else
#define SF_DEATH_LAND_CB(i, a, f) ((void)(a), (void)(f), PlayerLandCASAnimCB(i))
#endif
    extern void SysStopXA(void);
    extern void SysSoundPlayRandXA(uint8_t *table);
    extern void SysPlayXA(int32_t track, int32_t a1, int32_t a2);
    uint8_t *gobj;
    SfDeathVec pos;
    SfDeathVec dir;
    SfDeathVec eye;
    SfDeathVec look;
    SfDeathVec side;
    int32_t view;

    gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    if (id != gPlayerOffset) {
        return;
    }
    GameSysSetLetterBoxMode(1);
    pos = **(SfDeathVec **)(gobj + 12);
    dir.x = (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))[2];
    dir.y = (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))[5];
    dir.z = (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))[8];
    dir.y = -dir.y;
    if (anim == 17 && (rand() & 1)) {
        dir.x = -dir.x;
        dir.y = dir.y;
        dir.z = -dir.z;
    }
    side.x = dir.z / 2;
    side.y = 0;
    side.z = -dir.x / 2;
    if (rand() & 1) {
        dir.x = dir.x + side.x;
        dir.y = dir.y + side.y;
        dir.z = dir.z + side.z;
    } else {
        dir.x = dir.x - side.x;
        dir.y = dir.y - side.y;
        dir.z = dir.z - side.z;
    }
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
    switch (anim) {
    case 15:
    case 16:
    case 17:
    case 18:
    case 77:
    case 81:
    case 96:
        if ((rand() & 1) || anim == 96) {
            view = 2;
            flag = 1;
            if (anim == 96) {
                eye.x = EGSMathFIXMul(dir.x, 0);
                eye.y = EGSMathFIXMul(dir.y, 0);
                eye.z = EGSMathFIXMul(dir.z, 0);
            } else {
                eye.x = EGSMathFIXMul(dir.x, 320);
                eye.y = EGSMathFIXMul(dir.y, 320);
                eye.z = EGSMathFIXMul(dir.z, 320);
            }
            eye.x += pos.x;
            eye.y += pos.y;
            eye.z += pos.z;
            if (anim == 96) {
                eye.y += 624;
            }
            look.x = pos.x - eye.x;
            look.y = pos.y - eye.y;
            look.z = pos.z - eye.z;
        } else {
            view = 9;
            flag = 0;
        }
        break;
    case 20:
        SF_DEATH_LAND_CB(id, 20, flag);
        flag = 0;
        view = sf_game_camera_control.mode_58 != 12 ? 9 : 0;
        break;
    case 19:
        view = 9;
        flag = 0;
        break;
    default:
        view = 0;
        flag = 0;
        break;
    }
    if (view != 0) {
        sub_8001D494(1, view, gobj, 0, &eye, &look, SfData_80118438, flag);
    }
    if (anim == 96) {
        GameCameraSetCollision(0);
    }
    if (SysSoundIsXAPlaying() & 0xFF) {
        SysStopXA();
    } else if (SfWord_80116B4C == -1) {
        if (anim == 20) {
            SysSoundPlayRandXA(D_80103E7C);
        } else if (anim == 18) {
            SysSoundPlayRandXA(D_80103EC0);
        } else if (anim != 19) {
            SysSoundPlayRandXA(D_80103E38);
        }
    } else {
        SysPlayXA(SfWord_80116B4C, 0, 1);
    }
#undef SF_DEATH_LAND_CB
}

/* 0x80032C24: TargetAimCAS (prototype MAP name). Aim callback for a character animation: skips the aim entirely for record kind 18 (and kind 21 while the flashlight is off), aims at the current target when it is a valid, live, unhidden object, and otherwise aims 10 units ahead along the joystick camera view (camera modes 0 and 2 only in retail) or the object's flattened facing. gameObjectsInfo, gPlayerFlashlight, SfByte_80116B7C and gCASJoystickGobjID are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetAimCAS(int16_t id)
{
    typedef struct SfAimVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfAimVec;
    typedef struct SfAimMatrix {
        int16_t m[3][3];
        int32_t t[3];
    } SfAimMatrix;
    typedef struct SfAimTarget {
        int16_t id;
        int16_t pad02;
        uint32_t flags;
    } SfAimTarget;
    typedef struct SfAimAnim {
        uint8_t pad00[8];
        uint8_t flags08;
        uint8_t pad09[3];
        int16_t *frame;
        uint8_t *model;
    } SfAimAnim;
    typedef struct SfAimGobj {
        uint16_t pad00;
        int16_t id;
        uint8_t pad04[4];
        SfAimAnim *anim;
        SfAimVec *move;
        uint32_t *cas;
        SfAimTarget *target;
        uint8_t pad18[10];
        uint8_t npc_state;
    } SfAimGobj;
#ifdef SF_PS1_MATCHING
    extern int16_t ***sfAimCamera[] __asm__("gCamera");
#define SF_AIM_CAMERA sfAimCamera[0]
#else
#define SF_AIM_CAMERA ((int16_t ***)(void *)gCamera)
#endif
#define SF_AIM_ROT (**SF_AIM_CAMERA)
#define SF_AIM_RUNTIME(i) (*(SfAimGobj **)((uint8_t *)&gameObjectsInfo[i] + 52))
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern int32_t gCASJoystickGobjID;
    extern void AnimateGobjRequestAim(uint8_t *gobj, void *point, uint8_t mode, uint8_t heavy);
    extern int32_t GameCameraCheckMode(int32_t mode);
    SfAimVec dir;
    SfAimVec aim;
    SfAimVec side;
    SfAimMatrix m;
    SfAimGobj *gobj;
    SfAimGobj *t;
    uint8_t kind;

    gobj = SF_AIM_RUNTIME(id);
    kind = *((uint8_t *)&gameObjectsInfo[gobj->id] + 36);
    t = 0;
    if (kind != 0 && kind == 18) {
        return;
    }
    if (kind != 0 && kind == 21 && gPlayerFlashlight == 0) {
        return;
    }
    if (((gobj->target->id >= 0 && (t = SF_AIM_RUNTIME(gobj->target->id), !(*gobj->cas & 0x200)) && gPlayerFlashlight == 0)
         || (SfByte_80116B7C != 0 && gobj->target->id >= 0 && (gobj->target->flags & 8)))
        && (!(t->npc_state == 1 || t->npc_state == 2)
            || ((*(uint32_t *)(t->anim->model + 40) & 0x400000) && !(t->anim->flags08 & 0x10) && t->move != 0))
        && t->target != 0 && t->move != 0) {
        AnimateGobjRequestAim((uint8_t *)gobj, 0, 0, 0);
        return;
    }
    if ((*gobj->cas & 0x300) == 0x100) {
        if (gobj->id == gCASJoystickGobjID && (int32_t)(uintptr_t)gobj == GameCameraGetPrimaryGobj()
            && ((uint8_t)GameCameraCheckMode(0) || (uint8_t)GameCameraCheckMode(2))) {
            m.m[0][0] = SF_AIM_ROT[0];
            m.m[0][1] = -SF_AIM_ROT[1];
            m.m[0][2] = SF_AIM_ROT[2];
            m.m[1][0] = -SF_AIM_ROT[3];
            m.m[1][1] = SF_AIM_ROT[4];
            m.m[1][2] = -SF_AIM_ROT[5];
            m.m[2][0] = SF_AIM_ROT[6];
            m.m[2][1] = -SF_AIM_ROT[7];
            m.m[2][2] = SF_AIM_ROT[8];
            side.x = m.m[0][0];
            side.y = m.m[1][0];
            side.z = m.m[2][0];
            dir.x = -side.z;
            dir.y = 0;
            dir.z = side.x;
        } else {
            SfAimVec *pd = &dir;
            dir.x = gobj->anim->frame[2];
            dir.y = gobj->anim->frame[5];
            dir.z = gobj->anim->frame[8];
            dir.y = -dir.y;
            if (dir.y != 0) {
                dir.y = 0;
                GTEMath_VectorNormal((uint32_t)(uintptr_t)pd, (uint32_t)(uintptr_t)pd);
            }
        }
        aim.x = EGSMathFIXMul(dir.x, 0xA0000);
        aim.y = EGSMathFIXMul(dir.y, 0xA0000);
        aim.z = EGSMathFIXMul(dir.z, 0xA0000);
        aim.x = gobj->move->x + aim.x;
        aim.y = gobj->move->y + aim.y;
        aim.z = gobj->move->z + aim.z;
        AnimateGobjRequestAim((uint8_t *)gobj, &aim, 1, 0);
    }
#undef SF_AIM_CAMERA
#undef SF_AIM_ROT
#undef SF_AIM_RUNTIME
}

/* 0x80076C58: GTELOSLoop (prototype MAP name; callers in this file still use the configured alias sub_80076C58). Sector line-of-sight walk: normalises the ray direction, nudges the origin back along it when an ignore object is set (not the 666 sentinel) and windows are off, picks the projection, points the LOS frame along the ray, records the end point and its view-space Z, then, when that Z is nonzero, visits the query sector and each sector in its level link list, tests each active terrain model's bounds against both ray ends or its rotated box, and draws the hit sector's LOS polygons before finishing on the scratchpad stack. gLevData, gTerrSectorCount and gTerrSector are reached absolutely (--absolute-externs). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void GTELOSLoop(void *query, uint8_t windows, uint8_t arg2)
{
    typedef struct SfGllVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfGllVec;
    typedef struct SfGllQuery {
        int16_t sector;
        uint8_t pad002[158];
        void *ignore;
        int32_t flag;
        uint8_t pad0a8[4];
        SfGllVec origin;
        SfGllVec dir;
    } SfGllQuery;
    typedef struct SfGllRay {
        int32_t w[8];
    } SfGllRay;
    typedef struct SfGllBounds {
        int32_t min_x;
        int32_t pad04;
        int32_t min_z;
        int32_t pad0c;
        int32_t max_x;
        int32_t pad14;
        int32_t max_z;
        int32_t pad1c;
        int32_t sector;
        uint8_t pad24[12];
        uint8_t box[1];
    } SfGllBounds;
    typedef struct SfGllModel {
        int32_t active;
        uint8_t pad04[12];
        SfGllBounds *bounds;
    } SfGllModel;
    typedef struct SfGllTerrSector {
        SfGllModel *model;
        uint8_t pad04[56];
    } SfGllTerrSector;
    typedef struct SfGllHit {
        uint8_t pad00[72];
        SfGllModel *owner;
        uint8_t pad4c[4];
    } SfGllHit;
    typedef struct SfGllLevData {
        uint8_t pad00[144];
        uint8_t links[1][15];
    } SfGllLevData;
    typedef struct SfGllSectorInfo {
        int32_t info;
        uint8_t b4;
        uint8_t b5;
        uint8_t b6;
        uint8_t b7;
        uint8_t b8;
        uint8_t pad9[3];
        int32_t wc;
        int32_t w10;
    } SfGllSectorInfo;
#ifdef SF_PS1_MATCHING
#define SF_GLL_FINISH(q, w, f) __asm__ volatile(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tmove $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\tjal GTELOSFinish\n\tlui $29, 0x1f80\n\tlw $29, 0($29)" : : "r"(q), "r"(w), "r"(f) : SF_SPAD_CALL_CLOBBERS)
    extern SfGllHit losHitArray[];
#define SF_GLL_HITS losHitArray
#else
#define SF_GLL_FINISH(q, w, f) GTELOSFinish((q), (w), (f))
    extern uint8_t *SfHostLosHitArray(void);
#define SF_GLL_HITS ((SfGllHit *)(void *)SfHostLosHitArray())
#endif
    extern uint32_t losSectorHitCount;
    extern uint8_t SfLosSkipNearStatic;
    extern uint8_t SfData_80130C98[];
    extern uint8_t SfData_8012DB60[];
    extern void *SfData_80116A34;
    extern int32_t SfData_8012C160[3];
    extern int16_t losEndPointZ;
    extern uint32_t losHitCount;
    extern int16_t SfHalf_80116B38;
    extern int32_t losRay[];
    extern void *losBlocker;
    extern uint8_t *gLevData;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern SfGllSectorInfo D_80128040;
    extern int32_t LOSVectorNormal(void *v, void *out);
    extern void sub_800CD35C(void *frame);
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, void *direction, int32_t roll);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result);
    extern void EGSDisplayLOSSectorPolys(int32_t sector, uint8_t steep, uint8_t arg2);
    extern void GTELOSFinish(void *query, uint8_t windows, uint8_t flags);
#define SF_GLL_QUERY ((SfGllQuery *)query)
    SfGllVec normal;
    uint8_t steep = 0;
    void *ignore;
    int32_t flag;
    SfGllVec *origin;
    uint8_t *link;
    int32_t i;
    int32_t sector;
    SfGllModel *model;
    SfGllBounds *b;
    SfGllHit *hit;
    int32_t ox;
    int32_t oz;
    int32_t ex;
    int32_t ez;

    ignore = SF_GLL_QUERY->ignore;
    flag = SF_GLL_QUERY->flag;
    losSectorHitCount = 0;
    SfLosSkipNearStatic = 0;
    origin = &SF_GLL_QUERY->origin;
    LOSVectorNormal(&origin[1], &normal);
    if (ignore != 0 && ignore != (void *)666 && windows == 0) {
        SF_GLL_QUERY->origin.x -= (normal.x >> 6) + (normal.x >> 8);
        SF_GLL_QUERY->origin.y -= (normal.y >> 6) + (normal.y >> 8);
        SfLosSkipNearStatic = 1;
        SF_GLL_QUERY->origin.z -= (normal.z >> 6) + (normal.z >> 8);
        GsSetProjection(500);
    } else {
        GsSetProjection(100);
    }
    EGSFrameSetPosition((SfFrame *)(void *)SfData_80130C98, 0, (const SfVector3 *)(void *)origin);
    EGSFrameSetOrientation(SfData_80130C98, 0, &origin[1], 0);
    sub_800CD35C(SfData_80130C98);
    SfData_80116A34 = SfData_8012DB60;
    SfData_8012C160[0] = origin->x + origin[1].x;
    SfData_8012C160[1] = origin->y + origin[1].y;
    SfData_8012C160[2] = origin->z + origin[1].z;
    losEndPointZ = EGSFastCalculateZ((int16_t)SfData_8012C160[0], (int16_t)SfData_8012C160[1], (int16_t)SfData_8012C160[2]);
    losHitCount = 0;
    SfHalf_80116B38 = 0;
    *(SfGllRay *)losRay = *(SfGllRay *)origin;
    losBlocker = 0;
    if ((normal.y >= 0 ? normal.y : -normal.y) >= 2601 || (flag == 0 && losEndPointZ < 192)) {
        steep = 1;
    }
    ex = SfData_8012C160[0];
    ez = SfData_8012C160[2];
    ox = origin->x;
    oz = origin->z;
    if (losEndPointZ != 0) {
        int16_t x = ox;
        int16_t z = oz;
        int16_t end_x = ex;
        int16_t end_z = ez;
        link = ((SfGllLevData *)gLevData)->links[SF_GLL_QUERY->sector] - 1;
        D_80128040.info = 0;
        D_80128040.b4 = 1;
        D_80128040.b5 = 1;
        D_80128040.b6 = 0;
        D_80128040.b7 = 0;
        D_80128040.wc = 0;
        D_80128040.b8 = 0;
        D_80128040.w10 = 0;
        for (i = -1;; link++, i++) {
            if (i < 0) {
                sector = SF_GLL_QUERY->sector;
            } else {
                sector = *link;
            }
            if (sector > gTerrSectorCount) {
                break;
            }
            model = ((SfGllTerrSector *)gTerrSector)[sector].model;
            if (model->active != 0) {
                b = model->bounds;
                if ((b->min_x < x && x < b->max_x && b->min_z < z && z < b->max_z)
                    || (b->min_x < end_x && end_x < b->max_x && b->min_z < end_z && end_z < b->max_z)
                    || (hit = &SF_GLL_HITS[losHitCount], hit->owner = model,
                        LOSRotBoxV(model->bounds->box, losEndPointZ, hit, origin))) {
                    EGSDisplayLOSSectorPolys(model->bounds->sector, steep, arg2);
                }
            }
        }
        SF_GLL_FINISH(SF_GLL_QUERY, windows, 0);
    }
#ifdef SF_PS1_MATCHING
    __asm__ volatile("nop");
#endif
#undef SF_GLL_QUERY
#undef SF_GLL_FINISH
#undef SF_GLL_HITS
}

/* 0x8008D8F0: iKeyRestore (name from the SCUS-94362 demo SIPHON.MAP, sha256 a53e94af...853c, by order alignment: it sits 0xA0 before AUTOPICKUPObjDispatch and 0x208 after KeyDroppedByNPC/sub_8008D6E8 in both builds). Tick-timer callback for a restored key: when the object referenced by the key's level record has flag 0x10 the key is cleared of the taken bit 0x20, otherwise it is marked taken and the keycard counter SfWord_80116B20 (demo MAP gLevelKeycardsTaken) is incremented. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void iKeyRestore(uint8_t *obj)
{
    typedef struct SfKeyInfo {
        uint8_t pad00[48];
        int32_t ref;
        uint8_t *runtime;
        uint8_t pad38[20];
    } SfKeyInfo;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t SfWord_80116B20;
    uint8_t *key = obj;
    SfKeyInfo *infos = (SfKeyInfo *)gameObjectsInfo;

    if (*infos[infos[*(int16_t *)(key + 2)].ref].runtime & 0x10) {
        *key &= ~0x20;
        return;
    }
    *key |= 0x20;
    SfWord_80116B20++;
}

/* 0x8008D990: AUTOPICKUPObjDispatch (prototype and demo MAP name). Auto-pickup key dispatcher: message 10 collects the key when the player is within fuzzy distance 192 (PickupObjectSet/PickupObjectTake via sub_8008CC68/sub_8008CF8C, keycard count, optional key callback) or re-posts itself; 41 lets a dead carrier NPC drop it (sub_8008D6E8, demo MAP KeyDroppedByNPC) and saves its packed position (0x7FFF when not placed); 42 restores that position or queues iKeyRestore; 6/5 set and clear the active bit; 2 calls the overlay entry at 0x8014EDBC. The 41-entry jump table at 0x80012D58 is bound with its alignment word. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void AUTOPICKUPObjDispatch(uint8_t *message)
{
    typedef struct SfApuVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfApuVec;
    typedef struct SfApuSVec {
        int16_t x;
        int16_t y;
        int16_t z;
    } SfApuSVec;
    typedef struct SfApuFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfApuFrame;
    typedef struct SfApuAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        SfApuFrame *frame;
    } SfApuAnim;
    typedef struct SfApuHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfApuHealth;
    typedef struct SfApuObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfApuAnim *anim;
        uint8_t pad0c[12];
        SfApuHealth *health;
    } SfApuObj;
    typedef struct SfApuInfo {
        uint8_t pad00[48];
        int32_t ref;
        SfApuObj *runtime;
        uint8_t pad38[20];
    } SfApuInfo;
    typedef struct SfApuMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
        void *data0;
        void *data1;
    } SfApuMsg;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint8_t *gObjPlayer;
    extern uint32_t SfWord_80116B20;
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern void sub_8008CC68(int32_t slot, int32_t category, int32_t item, uint32_t amount, int32_t flags);
    extern uint8_t PickupObjectTake(uint8_t manual);
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void sub_8008D6E8(SfApuObj *npc);
    extern void iKeyRestore(uint8_t *key);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, void *direction, int32_t roll);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void SfOvlEntry_8014EDBC(SfApuObj *key);
    SfApuMsg *msg = (SfApuMsg *)message;
    SfApuObj *key = ((SfApuInfo *)gameObjectsInfo)[msg->to].runtime;
    SfApuObj *npc;
    int32_t ref;

    switch (msg->id) {
    case 10: {
        SfApuVec player_pos;
        SfApuVec key_pos;
        int32_t dist;

        if ((*(uint32_t *)key & 0x62) == 0x42) {
            player_pos = **(SfApuVec **)(gObjPlayer + 12);
            key_pos.x = key->anim->frame->x;
            key_pos.y = key->anim->frame->y;
            key_pos.z = key->anim->frame->z;
            key_pos.y = -key_pos.y;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&player_pos, (uint32_t)(uintptr_t)&key_pos,
                                                    (uint32_t)(uintptr_t)&dist);
            if (dist <= 192) {
                key->flags = (key->flags & ~2) | 0x20;
                key->anim->flags |= 8;
                sub_8008CC68(key->id, 2, 0, 0, 0);
                PickupObjectTake(0);
                SfWord_80116B20++;
                if (SfKeyCallback != 0) {
                    ((void (*)(int32_t))SfKeyCallback)(key->id);
                }
            } else {
                SysPostMessage(10, 4, key->id, key->id, 0, 0, 0, 0);
            }
        }
        break;
    }
    case 41: {
        SfApuSVec saved;
        SfApuVec pos;
        SfApuVec up;

        ref = ((SfApuInfo *)gameObjectsInfo)[key->id].ref;
        if (ref != -1) {
            npc = (SfApuObj *)ObjectMatchToRefIDByCatID(ref, 2);
            if (key->id != npc->id && !(*(uint32_t *)key & 0x22) && npc->health->health <= 0) {
                sub_8008D6E8(npc);
            }
        }
        if ((*(uint32_t *)key & 0x22) == 2) {
            pos.x = key->anim->frame->x;
            pos.y = key->anim->frame->y;
            pos.z = key->anim->frame->z;
            pos.y = -pos.y;
            saved.x = pos.x;
            saved.y = pos.y;
            saved.z = pos.z;
        } else {
            saved.x = 0x7FFF;
            saved.y = 0x7FFF;
            saved.z = 0x7FFF;
        }
        *(int32_t *)msg->data0 = (uint16_t)saved.x | ((uint16_t)saved.y << 16);
        *(int16_t *)msg->data1 = saved.z;
        break;
    case 42:
        saved.x = ((int16_t *)msg->data0)[0];
        saved.y = ((int16_t *)msg->data0)[1];
        saved.z = *(int16_t *)msg->data1;
        if (saved.x == 0x7FFF && saved.y == saved.x && saved.z == saved.y) {
            key->flags &= ~2;
            if (((SfApuInfo *)gameObjectsInfo)[key->id].ref != -1) {
                SysExeTickQueueTimer((void *)(uintptr_t)iKeyRestore, 1, (int32_t)(uintptr_t)key);
            }
            key->anim->flags |= 8;
            break;
        }
        up.x = 0;
        up.y = 4096;
        up.z = 0;
        EGSFrameSetOrientation(key->anim->frame, 0, &up, 0);
        pos.x = saved.x;
        pos.y = saved.y;
        pos.z = saved.z;
        EGSFrameSetPosition((SfFrame *)key->anim->frame, 0, (const SfVector3 *)&pos);
        key->flags = (key->flags | 2) & ~0x20;
        key->anim->flags &= ~8;
    }
    /* fall through */
    case 6:
        key->flags |= 0x40;
        if ((*(uint32_t *)key & 0x22) == 2) {
            SysPostMessage(10, 4, key->id, key->id, 0, 0, 0, 0);
        }
        break;
    case 5:
        key->flags &= ~0x40;
        break;
    case 2:
        SfOvlEntry_8014EDBC(key);
        break;
    }
}

/* 0x80068770: DamageGobjCAS2 (prototype MAP name). Applies one hit: works out the shooter's weapon, shows the bullet hole and impact particle, switches the hit to flak-jacket damage (kind 23) when armour absorbs it, subtracts armour or health, and on a kill requests the death CAS action (with a random 101..106 variant for some hit types), pushes the body away from the shooter or the blast origin, and calls the destroy or damaged callback before posting message 13. Retail differs from the prototype in the weapon/flak tests, the alive check and the kill impulse. SfDamageBlastOrigin (0x80135D78) is an AUTHORED name. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void DamageGobjCAS2(int16_t id, int16_t from, int16_t by, int32_t amount, int32_t kind, int32_t aimed, int32_t *pos, int32_t *normal)
{
    typedef struct SfDgc2Vec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDgc2Vec;
    typedef struct SfDgc2Health {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
        uint8_t pad0a[4];
        int16_t type;
    } SfDgc2Health;
    typedef struct SfDgc2Move {
        uint8_t pad00[96];
        SfDgc2Vec velocity;
        SfDgc2Vec impulse;
    } SfDgc2Move;
    typedef struct SfDgc2Ctrl {
        uint8_t pad00[82];
        uint8_t mode;
    } SfDgc2Ctrl;
    typedef struct SfDgc2Obj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[8];
        SfDgc2Move *move;
        uint32_t *cas;
        uint8_t pad14[4];
        SfDgc2Health *health;
        SfDgc2Ctrl *ctrl;
        uint8_t pad20[2];
        uint8_t state;
    } SfDgc2Obj;
    typedef struct SfDgc2Info {
        uint8_t pad00[36];
        uint32_t flags;
        uint8_t pad28[12];
        SfDgc2Obj *runtime;
        uint8_t pad38[20];
    } SfDgc2Info;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSniperMode;
    extern int32_t gCurrentWeapon[];
    extern uint8_t gPlayerOnFireFlag;
    extern SfDgc2Vec SfDamageBlastOrigin;
    extern void *SfDamageDamagedCallback;
    extern uint32_t sf_lower_damage_destroy_hook_word;
    extern void sub_80066D74(int32_t id);
    extern int32_t sub_8006090C(int32_t id, int32_t from, SfDgc2Vec *dir);
    extern void sub_8007EFD0(SfDgc2Obj *gobj);
    extern void DamageShowObjectBulletHole(int16_t id, int32_t *pos, int32_t *normal);
    extern void iDamageShowParticle(int32_t index, int32_t a1, int32_t effect, int32_t *pos, int32_t *dir);
    extern void DamageShowFlakJacketMsg(int16_t id);
    extern int32_t NPCDebugGetNoDamageFlag(void);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int rand(void);
    extern uint8_t SfByte_801168D1;
    extern uint8_t SfByte_80116B7C;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void SfDamageGobjRelativePoint(int32_t *point, uint8_t *gobj, int32_t *out);
    extern void DamageDeathCAS(int16_t id, int32_t action);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void AnimateGobjRequestHit(SfDgc2Obj *gobj, SfDgc2Vec *dir, uint8_t mode);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    static const SfDgc2Vec zero = { 0, 0, 0, 0 };
    SfDgc2Vec dir;
    SfDgc2Vec push;
    SfDgc2Vec hit_dir;
    SfDgc2Info *info = (SfDgc2Info *)gameObjectsInfo;
    SfDgc2Obj *gobj = info[id].runtime;
    SfDgc2Health *health = gobj->health;
    int32_t type = health->type;
    uint8_t hurt = 1;
    int32_t weapon;
    uint8_t live;
    int32_t armor;
    int32_t killed;
    int32_t action;
    void (*cb)(int32_t, int32_t);

    if (from == gPlayerOffset && gobj->state == 2) {
        sub_80066D74(id);
    }
#define SF_DGC2_REC(i) (((SfDgc2Info *)gameObjectsInfo)[i])
#define SF_DGC2_WEAPON(r) (*(uint8_t *)&(r).flags != 0 ? *(uint8_t *)&(r).flags \
    : (((r).flags & 0x3000) == 0x1000 ? 19 : (((r).flags & 0x3000) == 0x2000 ? 20 : 0)))
    if (from >= 0) {
        if (SF_DGC2_REC(from).runtime->id != gPlayerOffset) {
            weapon = SF_DGC2_WEAPON(SF_DGC2_REC(SF_DGC2_REC(from).runtime->id));
        } else {
            weapon = gCurrentWeapon[0];
        }
    } else {
        weapon = 0;
    }
    if (aimed != 0 && weapon != 16) {
        DamageShowObjectBulletHole(id, pos, normal);
    }
    if ((gobj->health->health == 0x7FFF && gobj->state == 2 && type != 18)
        || (gobj->health->armor != 0
            && (gobj->id == gPlayerOffset || (((SfDgc2Info *)gameObjectsInfo)[gobj->id].flags & 0x4000) || id == gPlayerOffset)
            && (from != gPlayerOffset || gSniperMode == 0 || amount < 0)
            && (from != -1 || type == 77)
            && (uint32_t)(weapon - 16) >= 2 && weapon != 19 && amount != 0x7FFF)) {
        kind = 23;
    } else if (gobj->state == 2
               && (gobj->id == gPlayerOffset || (((SfDgc2Info *)gameObjectsInfo)[gobj->id].flags & 0x4000))
               && type == 17) {
        gobj->health->armor = 0;
    }
    if (type != 77 && type != 18 && type != 82) {
        iDamageShowParticle(from, (int32_t)(uintptr_t)gobj, kind, pos, normal);
    }
    if ((uint16_t)(gobj->health->health + 1) < 2) {
        return;
    }
    live = 0;
    if (gobj->health->health != 0x7FFF || (type == 18 && gobj->ctrl != 0 && gobj->ctrl->mode == 9)) {
        live = 1;
    }
    if (live) {
        if (amount < 0) {
            amount = -amount;
        }
        if (kind == 23) {
            armor = gobj->health->armor;
            if (from == gPlayerOffset) {
                DamageShowFlakJacketMsg(id);
            }
            if (from != gPlayerOffset || SfByte_801168D1 == 0) {
                hurt = 0;
                armor -= amount;
            }
            if (armor <= 0) {
                armor = 0;
                if (gobj->state == 2) {
                    ((SfDgc2Info *)gameObjectsInfo)[gobj->id].flags &= ~0x4000;
                }
            }
            gobj->health->armor = armor;
        }
        if (hurt) {
            if (amount < gobj->health->health && gobj->health->health != 0x7FFF) {
                health->health -= amount;
            } else if (NPCDebugGetNoDamageFlag() && id == gPlayerOffset) {
                gobj->health->health = 150;
            } else {
                health->health = 0;
            }
        }
        if (gobj->health->health == 0) {
            if (gobj->cas != 0) {
                killed = 0;
                if (id != gPlayerOffset) {
                    action = sub_8006090C(id, from, &dir);
                    if (action) {
                        type = action;
                        killed = 1;
                    }
                } else {
                    CASRequestAction(id, 13);
                    SfByte_80116B7C = 0;
                }
                if (id != gPlayerOffset && !killed && (*gobj->cas & 2)
                    && ((uint32_t)(type - 15) < 2 || type == 18) && rand() % 100 > 40) {
                    CASRequestAction(id, rand() % 6 + 101);
                } else {
                    CASRequestAction(id, type);
                }
                if ((killed || type == 17) && (uint32_t)(gobj->state - 1) < 2) {
                    if (killed) {
                        push = dir;
                        gobj->move->velocity.x = 0;
                        gobj->move->velocity.y = 0;
                        gobj->move->velocity.z = 0;
                    } else if (from != -1) {
                        SfDamageGobjRelativePoint(pos, (uint8_t *)((SfDgc2Info *)gameObjectsInfo)[from].runtime, &dir.x);
                        dir.x = -dir.x;
                        dir.y = -dir.y;
                        dir.z = -dir.z;
                        dir.y = 0;
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
                        push.x = EGSMathFIXMul(dir.x, -0x18000);
                        push.y = EGSMathFIXMul(dir.y, -0x18000);
                        push.z = EGSMathFIXMul(dir.z, -0x18000);
                        push.y += 0x1C000;
                    } else {
                        SfDamageGobjRelativePoint(&SfDamageBlastOrigin.x, (uint8_t *)gobj, &dir.x);
                        dir.y = 0;
                        GTEMath_VectorNormal((uint32_t)(uintptr_t)&dir, (uint32_t)(uintptr_t)&dir);
                        push.x = EGSMathFIXMul(dir.x, -0x18000);
                        push.y = EGSMathFIXMul(dir.y, -0x18000);
                        push.z = EGSMathFIXMul(dir.z, -0x18000);
                        push.y += 0x20000;
                    }
                    gobj->move->impulse.x += push.x;
                    gobj->move->impulse.y += push.y;
                    gobj->move->impulse.z += push.z;
                }
            } else {
                DamageDeathCAS(id, type);
            }
            cb = (void (*)(int32_t, int32_t))(uintptr_t)sf_lower_damage_destroy_hook_word;
        } else {
            if ((uint32_t)(gobj->state - 1) < 2) {
                hit_dir = zero;
                if (from != -1) {
                    SfDamageGobjRelativePoint(pos, (uint8_t *)((SfDgc2Info *)gameObjectsInfo)[from].runtime, &hit_dir.x);
                }
                if (gobj->id == gPlayerOffset && !gPlayerOnFireFlag) {
                    SysPlaySong(1, rand() % 5 + 53, (int32_t)(uintptr_t)gobj, 0);
                }
                if (gobj->id == gPlayerOffset) {
                    if (!gPlayerOnFireFlag) {
                        if (hit_dir.x != 0 || hit_dir.y != 0 || hit_dir.z != 0) {
                            AnimateGobjRequestHit(gobj, &hit_dir, 0);
                        } else {
                            sub_8007EFD0(gobj);
                        }
                    }
                } else if (hit_dir.x != 0 || hit_dir.y != 0 || hit_dir.z != 0) {
                    AnimateGobjRequestHit(gobj, &hit_dir, 1);
                }
            }
            cb = (void (*)(int32_t, int32_t))(uintptr_t)SfDamageDamagedCallback;
        }
        if (cb != 0) {
            cb(id, by);
        }
    }
    if (live || gobj->state == 14) {
        SysPostMessage(13, 4, by, id, 0, 0, 0, 0);
    }
}
#undef SF_DGC2_REC
#undef SF_DGC2_WEAPON

/* 0x80069224: DamageGobjCAS (prototype MAP name). Hit-animation callback: picks the hit point (SfDamageHitPoint, AUTHORED name, 0x8011E670) and direction from the attacker's aim target, the sniper target or the object frame, then fires the taser effect, applies the damage now through DamageGobjCAS2 or queues a delayed packet, and clears the pending attacker ids. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void DamageGobjCAS(int16_t id, int32_t action)
{
    typedef struct SfDgcVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDgcVec;
    typedef struct SfDgcFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfDgcFrame;
    typedef struct SfDgcAnim {
        int32_t visible;
        uint8_t pad04[8];
        SfDgcFrame *frame;
        uint8_t pad10[8];
        SfDgcFrame **frames;
    } SfDgcAnim;
    typedef struct SfDgcHealth {
        uint8_t pad00[2];
        int16_t material;
        int16_t from;
        uint8_t pad06[4];
        int16_t by;
        int16_t part;
        int16_t type;
    } SfDgcHealth;
    typedef struct SfDgcTarget {
        int16_t id;
        uint8_t pad02[90];
        int16_t id2;
        uint8_t pad5e[6];
        SfDgcVec pos;
        SfDgcVec aim_pos;
        SfDgcVec dir;
        SfDgcVec aim_dir;
    } SfDgcTarget;
    typedef struct SfDgcObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfDgcAnim *anim;
        uint8_t pad0c[8];
        SfDgcTarget *target;
        SfDgcHealth *health;
        uint8_t pad1c[6];
        uint8_t state;
    } SfDgcObj;
    typedef struct SfDgcInfo {
        uint8_t pad00[52];
        SfDgcObj *runtime;
        uint8_t pad38[20];
    } SfDgcInfo;
    typedef struct SfDgcPacket {
        int32_t x;
        int32_t z;
        int16_t y;
        int16_t nx;
        int16_t ny;
        int16_t nz;
        int16_t target;
        int16_t part;
        int16_t from;
        int16_t by;
        int32_t kind;
        uint8_t delay;
        uint8_t pad1d;
        uint8_t aimed;
    } SfDgcPacket;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfDgcVec SfDamageHitPoint;
    extern int16_t particleTaserState;
    extern uint32_t gSniperMode;
    extern int32_t gCurrentWeapon[];
    extern SfCamera *gCamera;
    extern void *SniperGetTarget(int32_t *out);
    extern void SfDamageGobjRelativePoint(int32_t *point, uint8_t *gobj, int32_t *out);
    extern int rand(void);
    extern void ParticleTaser(int32_t *pos);
    extern int32_t ParticleDamageDelay(int32_t index, int32_t *pos);
    extern uint8_t *iDamagePacketAlloc(void);
    extern void ParticleTracer(uint8_t *gobj, int32_t *target, int32_t unused);
    SfDgcVec dir;
    uint8_t aimed = 0;
    SfDgcPacket *packet = 0;
    SfDgcObj *gobj = ((SfDgcInfo *)gameObjectsInfo)[id].runtime;
    SfDgcHealth *health = gobj->health;
    int32_t from = health->from;
    int32_t by = health->by;
    SfDgcObj *attacker;
    SfDgcTarget *target;
    int32_t delay;

    (void)action;
    if (gobj->anim->visible != 0 || gobj->id == gPlayerOffset) {
        if (health->type == 0x892) {
            SfDamageHitPoint.x = gobj->anim->frame->x;
            SfDamageHitPoint.y = gobj->anim->frame->y;
            SfDamageHitPoint.z = gobj->anim->frame->z;
            SfDamageHitPoint.y = -SfDamageHitPoint.y;
            dir = gobj->target->dir;
        } else if (from != -1) {
            attacker = ((SfDgcInfo *)gameObjectsInfo)[from].runtime;
            target = attacker->target;
            aimed = 1;
            if (from == gPlayerOffset && gSniperMode != 0) {
                SfDamageHitPoint = *(SfDgcVec *)SniperGetTarget(0);
                dir = target->dir;
            } else if (id == target->id) {
                SfDamageHitPoint = target->pos;
                dir = target->dir;
            } else if (id == target->id2) {
                SfDamageHitPoint = target->aim_pos;
                dir = target->aim_dir;
            } else {
                SfDamageHitPoint.x = gobj->anim->frame->x;
                SfDamageHitPoint.y = gobj->anim->frame->y;
                SfDamageHitPoint.z = gobj->anim->frame->z;
                SfDamageHitPoint.y = -SfDamageHitPoint.y;
                SfDamageGobjRelativePoint(&SfDamageHitPoint.x, (uint8_t *)attacker, &dir.x);
                aimed = 0;
            }
        } else {
            if ((uint32_t)(gobj->state - 1) < 2) {
                SfDamageHitPoint.x = gobj->anim->frames[rand() % 15]->x;
                SfDamageHitPoint.y = gobj->anim->frames[rand() % 15]->y;
                SfDamageHitPoint.z = gobj->anim->frames[rand() % 15]->z;
                SfDamageHitPoint.y = -SfDamageHitPoint.y;
            } else {
                SfDamageHitPoint.x = gobj->anim->frame->x;
                SfDamageHitPoint.y = gobj->anim->frame->y;
                SfDamageHitPoint.z = gobj->anim->frame->z;
                SfDamageHitPoint.y = -SfDamageHitPoint.y;
            }
            if (by != -1) {
                SfDamageGobjRelativePoint(&SfDamageHitPoint.x, (uint8_t *)((SfDgcInfo *)gameObjectsInfo)[by].runtime, &dir.x);
            } else {
                dir.x = (**(SfDgcFrame ***)gCamera)->x;
                dir.y = (**(SfDgcFrame ***)gCamera)->y;
                dir.z = (**(SfDgcFrame ***)gCamera)->z;
                dir.y = -dir.y;
                dir.x -= SfDamageHitPoint.x;
                dir.y -= SfDamageHitPoint.y;
                dir.z -= SfDamageHitPoint.z;
            }
        }
        if (from == gPlayerOffset && gCurrentWeapon[0] == 14 && particleTaserState == 0) {
            ParticleTaser(&SfDamageHitPoint.x);
        } else if (from < 0) {
            DamageGobjCAS2(id, from, by, health->part, gobj->health->material, aimed, &SfDamageHitPoint.x, &dir.x);
        } else {
            delay = ParticleDamageDelay(from, &SfDamageHitPoint.x);
            if (delay > 0) {
                packet = (SfDgcPacket *)iDamagePacketAlloc();
            }
            if (packet != 0) {
                packet->delay = delay + 1;
                packet->kind = gobj->health->material;
                packet->target = id;
                packet->from = from;
                packet->by = by;
                packet->part = health->part;
                packet->aimed = aimed;
                packet->x = SfDamageHitPoint.x;
                packet->y = SfDamageHitPoint.y;
                packet->z = SfDamageHitPoint.z;
                packet->nx = dir.x;
                packet->ny = dir.y;
                packet->nz = dir.z;
            } else {
                DamageGobjCAS2(id, from, by, health->part, gobj->health->material, aimed, &SfDamageHitPoint.x, &dir.x);
            }
            ParticleTracer((uint8_t *)((SfDgcInfo *)gameObjectsInfo)[from].runtime, &SfDamageHitPoint.x, 0);
        }
        health->by = -1;
        health->from = -1;
    }
}

/* 0x80078254: iLOSGeometry_IsIntersectPoint2CoplanarAnimFace (prototype MAP name). Tests whether a point lying in an animated face's plane is inside the face: drops the normal's major axis to project the point and the face corners to 2D, then checks the point against each edge, using either the octagonal length estimate (when SfLosQuickLength, AUTHORED name for byte 0x80116061, is set) or EGSMath_VectorModulus for the edge length and the tolerance. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t iLOSGeometry_IsIntersectPoint2CoplanarAnimFace(int32_t *point, void *face_view, int32_t tolerance)
{
    typedef struct SfLosFaceVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosFaceVec;
    typedef struct SfLosFaceVertex {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } SfLosFaceVertex;
    typedef struct SfLosFace {
        int32_t count;
        int32_t pad04;
        SfLosFaceVertex *normal;
        SfLosFaceVertex normal_buffer;
        SfLosFaceVertex *vertex[4];
    } SfLosFace;
#define SF_LOS_OCTAGON_LENGTH(out, ex, ez)          \
    {                                               \
        int32_t sf_ax = (ex) >= 0 ? (ex) : -(ex);   \
        int32_t sf_az = (ez) >= 0 ? (ez) : -(ez);   \
        int32_t sf_sum = sf_ax + sf_az;             \
        int32_t sf_gap = sf_ax - sf_az;             \
        int32_t sf_half = sf_sum >> 1;              \
        int32_t sf_quarter = sf_sum >> 2;           \
        if (sf_gap < 0)                             \
            sf_gap = sf_az - sf_ax;                 \
        if (sf_gap < sf_half)                       \
            sf_sum -= sf_quarter;                   \
        else if (sf_gap <= sf_half + sf_quarter)    \
            sf_sum -= sf_sum >> 3;                  \
        out = sf_sum;                               \
    }
    extern uint8_t SfLosQuickLength;
    SfLosFace *face = (SfLosFace *)face_view;
    SfLosFaceVec flat;
    SfLosFaceVec corner[4];
    SfLosFaceVec edge;
    SfLosFaceVec offset;
    SfLosFaceVec length;
    SfLosFaceVertex *normal;
    SfLosFaceVertex **vertex;
    int32_t count;
    int32_t nx;
    int32_t ny;
    int32_t nz;
    int32_t major;
    int32_t i;
    int32_t next;
    int32_t quick;

    normal = face->normal;
    count = face->count;
    nx = normal->x >= 0 ? normal->x : -normal->x;
    ny = normal->y >= 0 ? normal->y : -normal->y;
    nz = normal->z >= 0 ? normal->z : -normal->z;
    vertex = face->vertex;
    major = nx < (ny < nz ? nz : ny) ? (ny < nz ? nz : ny) : nx;
    if (major == nx) {
        if (normal->x >= 0) {
            flat.x = point[2];
            flat.z = point[1];
            for (i = 0; i < count; i++) {
                corner[i].x = vertex[i]->z;
                corner[i].z = vertex[i]->y;
            }
        } else {
            flat.x = point[1];
            flat.z = point[2];
            for (i = 0; i < count; i++) {
                corner[i].x = vertex[i]->y;
                corner[i].z = vertex[i]->z;
            }
        }
    } else if (major == ny) {
        if (normal->y >= 0) {
            flat.x = point[0];
            flat.z = point[2];
            for (i = 0; i < count; i++) {
                corner[i].x = vertex[i]->x;
                corner[i].z = vertex[i]->z;
            }
        } else {
            flat.x = point[2];
            flat.z = point[0];
            for (i = 0; i < count; i++) {
                corner[i].x = vertex[i]->z;
                corner[i].z = vertex[i]->x;
            }
        }
    } else {
        if (normal->z >= 0) {
            flat.x = point[1];
            flat.z = point[0];
            for (i = 0; i < count; i++) {
                corner[i].x = vertex[i]->y;
                corner[i].z = vertex[i]->x;
            }
        } else {
            flat.x = point[0];
            flat.z = point[1];
            for (i = 0; i < count; i++) {
                corner[i].x = vertex[i]->x;
                corner[i].z = vertex[i]->y;
            }
        }
    }
    i = 0;
    if (count > 0) do {
        next = i + 1;
        if (next == count)
            next = 0;
        edge.x = corner[i].z - corner[next].z;
        edge.y = 0;
        edge.z = corner[next].x - corner[i].x;
        if (SfLosQuickLength != 0) {
            SF_LOS_OCTAGON_LENGTH(quick, edge.x, edge.z);
            if (quick < 2)
                length.x = 1;
            else
                SF_LOS_OCTAGON_LENGTH(length.x, edge.x, edge.z);
        } else {
            EGSMath_VectorModulus(&edge, &length.x);
            length.x = length.x > 0 ? length.x : 1;
        }
        offset.x = flat.x - corner[i].x;
        offset.z = flat.z - corner[i].z;
        length.y = offset.x * edge.x + offset.z * edge.z;
        if (length.y > tolerance * length.x)
            return 0;
    } while (++i < count);
    return 1;
#undef SF_LOS_OCTAGON_LENGTH
}

/* 0x800405F4: InterfaceWeaponSelect (prototype MAP name). Weapon-select strip handler: while the select button is held it saves the joystick mode, builds and shows the selection boxes and lines, hides the current weapon icon, scrolls the seven strip entries and steps the weapon with WeaponSelect; on release it removes the strip and either reselects, or reloads and requests the draw action (37) when the weapon was moved, then restores the joystick mode. The hold counter, saved mode, moved flag, shown weapon and strip/box/line/icon views are AUTHORED names; SfWeaponStripMultis is a second access view of sf_ui_groups. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InterfaceWeaponSelect(uint8_t held, int32_t dir)
{
    extern int32_t SfWeaponSelectHoldCount;
    extern int32_t SfWeaponSelectSavedJoyMode;
    extern uint8_t SfWeaponSelectMoved;
    extern int32_t SfWeaponShownWeapon;
    extern int32_t SfInterfaceMode;
    extern int32_t gInterfaceCurrentMode[1];
    extern void *gInterfaceWindow;
    extern uint8_t *gObjPlayer;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
    extern uint16_t SfWeaponRoundsStringId;
    extern uint32_t SfWeaponSelectBoxes[];
    extern uint32_t SfWeaponSelectLines[];
    extern SfSpriteMulti SfWeaponIconMultis[];
    extern char SfWeaponSelectBlankText[];
    extern SfSpriteMulti SfWeaponStripMultis[];
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t quiet);
    extern void InterfaceWeaponDisplayUpdate(void);
    extern int32_t WeaponReload(int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int32_t TextReplaceString(uint16_t id, char *text);
    extern void sub_80040548(int32_t weapon, int32_t dir);
    extern void sub_800404D0(void);
    int32_t weapon;
    int32_t step;
    int32_t i;
    uint8_t sprite;
    int16_t x;

    if (held) {
        if (SfWeaponSelectHoldCount == -5) {
            SfWeaponSelectSavedJoyMode = GameSysJoystickSetMode(6);
        } else if (GameSysJoystickGetMode() != 6) {
            SfWeaponSelectSavedJoyMode = GameSysJoystickGetMode();
            GameSysJoystickSetMode(6);
        }
    }
    if (SfInterfaceMode != 1 || gInterfaceCurrentMode[0] != 1) {
        if (!held) {
            if (SfWeaponSelectHoldCount >= -4) {
                WeaponSelect(gObjPlayer, 27, 0);
                SfWeaponShownWeapon = gCurrentWeapon[0];
                InterfaceWeaponDisplayUpdate();
                SfWeaponSelectHoldCount = -5;
                if (SfWeaponSelectSavedJoyMode != 6)
                    SfWeaponSelectSavedJoyMode = GameSysJoystickSetMode(SfWeaponSelectSavedJoyMode);
            }
        } else if (SfWeaponSelectHoldCount < 0) {
            SfWeaponSelectHoldCount++;
        }
        return;
    }
    if (dir != 0 && !SfWeaponSelectMoved) {
        if (SfWeaponSelectHoldCount < 0)
            goto done;
        SfWeaponSelectMoved = 1;
    }
    if (SfWeaponSelectHoldCount >= 0) {
        if (held) {
            if (SfWeaponSelectHoldCount == 0) {
                EGSDisplayBuildLineF((uint32_t)(uintptr_t)&SfWeaponSelectLines[0], 0x808080, 0xFFA4FF38, 0xFFA400C8);
                EGSDisplayBuildLineF((uint32_t)(uintptr_t)&SfWeaponSelectLines[6], 0x808080, 0xFFBCFF38, 0xFFBC00C8);
                EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)&SfWeaponSelectBoxes[0], 0x503028, 0xFFA6FF38, 0xFFA600C8, 0xFFBBFF38, 0xFFBB00C8);
                EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)&SfWeaponSelectBoxes[9], 0x503028, 0xFFA3FFCF, 0xFFA30031, 0xFFBEFFCF, 0xFFBE0031);
                ((uint8_t *)SfWeaponSelectBoxes)[15] |= 2;
                ((uint8_t *)SfWeaponSelectBoxes)[51] |= 2;
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[0]);
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[9]);
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[0]);
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[6]);
                weapon = gCurrentWeapon[0];
                SpriteHideMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponIconMultis[sf_ui_weapon_view[weapon << 5]]);
                sub_80040328(weapon);
                SfWeaponRoundsStringId = TextReplaceString(SfWeaponRoundsStringId, SfWeaponSelectBlankText);
            }
            x = SfWeaponStripMultis[3].x;
            if (x != 0) {
                step = x;
                if ((uint32_t)(x + 32) > 64)
                    step >>= 2;
                else
                    step >>= 1;
                if (step == 0) {
                    step = -1;
                    if (SfWeaponStripMultis[3].x > 0)
                        step = 1;
                }
                for (i = 0; i < 7; i++)
                    sf_ui_multi_set_xy(&sf_ui_groups[i], SfWeaponStripMultis[i].x - step, -80);
            }
            if (dir != 0) {
                sub_80040548(gCurrentWeapon[0], dir);
                for (i = dir; i > 0; i--)
                    WeaponSelect(gObjPlayer, 27, 1);
                for (; i < 0; i++)
                    WeaponSelect(gObjPlayer, 28, 1);
            }
        } else if (SfWeaponSelectHoldCount > 0) {
            sprite = sf_ui_weapon_view[gCurrentWeapon[0] << 5];
            sub_800404D0();
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[0]);
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[9]);
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[0]);
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[6]);
            sf_ui_multi_show((uint32_t)(uintptr_t)gInterfaceWindow, (SfUiMulti *)&SfWeaponIconMultis[sprite]);
        }
    }
done:
    if (held) {
        SfWeaponSelectHoldCount++;
        return;
    }
    if (SfWeaponSelectHoldCount >= -4) {
        if (SfWeaponSelectHoldCount < 2 && !SfWeaponSelectMoved) {
            WeaponSelect(gObjPlayer, 27, 0);
        } else if (SfWeaponSelectMoved) {
            WeaponReload(gCurrentWeapon[0]);
            CASRequestAction(gPlayerOffset, 37);
        }
        SfWeaponSelectHoldCount = -5;
        SfWeaponSelectMoved = 0;
        SfWeaponShownWeapon = gCurrentWeapon[0];
        InterfaceWeaponDisplayUpdate();
        if (SfWeaponSelectSavedJoyMode != 6)
            SfWeaponSelectSavedJoyMode = GameSysJoystickSetMode(SfWeaponSelectSavedJoyMode);
    }
}

/* 0x8002FF6C: SniperCheckLOS (prototype and demo MAP name). Casts the sniper line of sight for the frame. Outside the non-scope modes 2-4 it builds the view from the camera parameters (weapons 19 and 20 use the camera frame info and the scope eye, others the difference of the two camera parameter vectors and the camera matrix origin), runs _LOSPointAlongAngleDirectionYXZ and requests the aim; in modes 2-4 it casts along the camera forward axis with _LOSPointAlongDirection. It then runs SniperCheckHits, drops the head-shot marker when its text is gone or the head is no longer hit, records the blocker hit (position, normal, the whole hit and its material bits) and, new in retail, also drops the marker when the blocker object differs from the previous blocker, sets the no-hit flag when nothing blocks, and copies the LOS window list. SfWord_80115EA4 is sWindowCount by SCUS-94362 demo MAP (sha256 a53e94afceadd6550cbad22605889bcebd757f0d6cddb5997599d3535799853c) neighbourhood (gSniperBonesHit + 0x14 in both builds); the data transcription currently labels 0x80115EAC with that name, so the address name is kept here. sWindowArray follows the same demo MAP name. The SfSniper* names are authored aliases inside SfSniperData and the no-hit byte so retail's separate address forms are kept. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SniperCheckLOS(void *gobj)
{
    typedef struct SfSclVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfSclVec;
    typedef struct SfSclMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfSclMatrix;
    typedef struct SfSclRequest {
        SfSclVec *from;
        SfSclVec *to;
        uint8_t *ignore;
        int32_t ignore_target;
        SfSclVec *dir;
        SfSclVec *angles;
        int32_t length;
        uint8_t *no_hit;
        SfSclVec *hit_pos;
        SfSclVec *hit_normal;
        int32_t hit_info;
        int32_t *window_hit;
        void *window_info;
    } SfSclRequest;
    typedef struct SfSclHit {
        int32_t pad_00[2];
        int32_t kind;
        int32_t pad_0c;
        SfSclVec normal;
        SfSclVec pos;
        uint8_t pad_30[24];
        uint8_t *owner;
        int16_t *poly;
    } SfSclHit;
    extern int32_t gCurrentWeapon[];
    extern uint32_t gSniperMode;
    extern void *losBlocker;
    extern int32_t losWindowCount;
    extern int32_t losWindowArray[];
    extern int32_t sWindowArray[];
    extern int32_t SfWord_80115EA4;
    extern int32_t gSniperBonesHit;
    extern int16_t gSniperGobjHit;
    extern uint16_t SfHalf_80115E98;
    extern uint8_t SfSniperData[];
    extern int32_t SfWord_80116658;
    extern uint8_t SfByte_8011665C;
    extern int32_t SfData_80116660[];
#ifdef SF_PS1_MATCHING
    extern uint8_t SfSniperNoHit[];
    extern SfSclVec SfSniperHitNormal;
    extern SfSclHit SfSniperLastHit;
    extern uint8_t SfSniperWindowInfo[];
#define SF_SCL_NO_HIT SfSniperNoHit
#define SF_SCL_HIT_NORMAL (&SfSniperHitNormal)
#define SF_SCL_LAST_HIT (&SfSniperLastHit)
#define SF_SCL_WINDOW_INFO SfSniperWindowInfo
#else
#define SF_SCL_NO_HIT (&SfByte_8011665C)
#define SF_SCL_HIT_NORMAL ((SfSclVec *)(SfSniperData + 16))
#define SF_SCL_LAST_HIT ((SfSclHit *)(SfSniperData + 32))
#define SF_SCL_WINDOW_INFO (SfSniperData + 112)
#endif
    extern uint8_t CameraAccessFrameInfo(uint8_t *camera, int32_t frame, int32_t which, int32_t access);
    extern int32_t _LOSPointAlongDirection(void *los_view);
    extern int32_t _LOSPointAlongAngleDirectionYXZ(void *los_view);
    extern void AnimateGobjRequestAim(uint8_t *gobj, void *point, uint8_t mode, uint8_t heavy);
    extern void SniperCheckHits(int32_t weapon);
    extern int32_t TextIsStringShowing(uint16_t id);
    extern void TextRemoveString(int32_t id);
#define SF_SCL_CAM ((uint8_t *)gCamera)
#define SF_SCL_MATRIX (**(SfSclMatrix ***)SF_SCL_CAM)
#define SF_SCL_PARAM(flag, src, dst)                      \
    if (*(int32_t *)(SF_SCL_CAM + (flag)) == 0) {         \
        (dst).x = ((SfSclVec *)(SF_SCL_CAM + (src)))->x;  \
    } else {                                              \
        (dst) = *(SfSclVec *)(SF_SCL_CAM + (src));        \
    }
#define SF_SCL_HIT_POS ((SfSclVec *)SfSniperData)
#define SF_SCL_HIT_ID(h) ((h) != 0 ? ((h)->kind == 1 ? *(uint16_t *)((h)->owner + 20) & 0x3FF : -1) : -1)
#define SF_SCL_REQUEST(req, fromv, field, dirv)        \
    (req).from = &(fromv);                             \
    (req).ignore = gobj;                              \
    (req).ignore_target = 0;                           \
    (req).field = &(dirv);                             \
    (req).length = 6400;                               \
    (req).no_hit = SF_SCL_NO_HIT;                      \
    (req).hit_pos = SF_SCL_HIT_POS;                    \
    (req).hit_normal = SF_SCL_HIT_NORMAL;              \
    (req).hit_info = 0;                                \
    (req).window_hit = SfData_80116660;                \
    (req).window_info = SF_SCL_WINDOW_INFO;
    int32_t weapon = gCurrentWeapon[0];
    uint32_t i;
    SfSclHit *blocker;
    SfSclVec dir;
    SfSclVec pos;
    SfSclVec spare; /* reserves the original stack frame layout */

    (void)spare;
    if (gSniperMode != 2 && gSniperMode != 3 && gSniperMode != 4) {
        if (weapon == 19 || weapon == 20) {
            SF_SCL_PARAM(2380, 2436, dir)
            CameraAccessFrameInfo(SF_SCL_CAM, 0, 1, 1);
            pos = *(SfSclVec *)(SF_SCL_CAM + 3356);
        } else {
            SfSclVec a;
            SfSclVec b;
            int32_t spare_words[2]; /* reserves the original stack frame layout */

            (void)spare_words;
            SF_SCL_PARAM(2380, 2436, a)
            SF_SCL_PARAM(2704, 2760, b)
            dir.x = a.x - b.x;
            dir.y = a.y - b.y;
            dir.z = a.z - b.z;
            pos.x = SF_SCL_MATRIX->t[0];
            pos.y = SF_SCL_MATRIX->t[1];
            pos.z = SF_SCL_MATRIX->t[2];
            pos.y = -pos.y;
        }
        {
            SfSclRequest req;

            SF_SCL_REQUEST(req, pos, angles, dir)
            _LOSPointAlongAngleDirectionYXZ(&req);
        }
        AnimateGobjRequestAim(gobj, SF_SCL_HIT_POS, 0, 0);
    } else {
        SfSclVec eye;
        SfSclVec fwd;
        SfSclRequest req;

        eye.x = SF_SCL_MATRIX->t[0];
        eye.y = SF_SCL_MATRIX->t[1];
        eye.z = SF_SCL_MATRIX->t[2];
        eye.y = -eye.y;
        fwd.x = SF_SCL_MATRIX->m[0][2];
        fwd.y = SF_SCL_MATRIX->m[1][2];
        fwd.z = SF_SCL_MATRIX->m[2][2];
        fwd.y = -fwd.y;
        SF_SCL_REQUEST(req, eye, dir, fwd)
        _LOSPointAlongDirection(&req);
    }
    SniperCheckHits(weapon);
    if (SfHalf_80115E98 != 0xFFFF) {
        if (TextIsStringShowing(SfHalf_80115E98) == 0) {
            SfHalf_80115E98 = 0xFFFF;
        } else if (gSniperGobjHit == -1 || !(gSniperBonesHit & 1)) {
            TextRemoveString(SfHalf_80115E98);
            SfHalf_80115E98 = 0xFFFF;
        }
    }
    if (losBlocker != 0) {
        blocker = losBlocker;
        *SF_SCL_HIT_POS = blocker->pos;
        *SF_SCL_HIT_NORMAL = blocker->normal;
        if (SfHalf_80115E98 != 0xFFFF && SF_SCL_LAST_HIT->kind == 1
            && SF_SCL_HIT_ID(blocker) != SF_SCL_HIT_ID(SF_SCL_LAST_HIT)) {
            TextRemoveString(SfHalf_80115E98);
            SfHalf_80115E98 = 0xFFFF;
        }
        *SF_SCL_LAST_HIT = *blocker;
        SfWord_80116658 = ((SfSclHit *)losBlocker)->poly[1];
        SfWord_80116658 &= 0x3F;
    } else {
        SfByte_8011665C = 1;
    }
    for (i = 0; i < (uint32_t)losWindowCount; i++) {
        sWindowArray[i] = losWindowArray[i];
    }
    SfWord_80115EA4 = losWindowCount;
#undef SF_SCL_CAM
#undef SF_SCL_MATRIX
#undef SF_SCL_PARAM
#undef SF_SCL_HIT_POS
#undef SF_SCL_HIT_NORMAL
#undef SF_SCL_LAST_HIT
#undef SF_SCL_HIT_ID
#undef SF_SCL_REQUEST
#undef SF_SCL_NO_HIT
#undef SF_SCL_WINDOW_INFO
}

/* 0x8008CF8C: PickupObjectTake (prototype and demo MAP name). Takes every pending pickup slot (automatic ones, or manual ones whose object is usable): adds new weapons or ammunition and their taken/maxed messages, flak jacket armor (+250 capped at 600, or a full 600 when the source object persists) and keycards (posting message 27 to the key owner), records inventory pickups for manual takes and removes consumed slots, then refreshes the slot list. Retail calls sub_8008BFEC with only the slot index. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t PickupObjectTake(uint8_t manual)
{
    struct SfPtSlot {
        int16_t ref_id;
        uint8_t armor;
        uint8_t weapon;
        int16_t amount;
        int16_t auto_msg;
    };
    struct SfPtWeaponInfo {
        uint8_t unknown_00[24];
        int16_t name;
        uint8_t unknown_1a[6];
    };
    struct SfPtRuntime {
        uint8_t flags0;
        uint8_t unknown_01;
        int16_t id;
        uint8_t unknown_04[30];
        uint8_t state;
    };
    struct SfPtObject {
        int32_t definition_00;
        uint8_t unknown_04[44];
        int16_t ref_id;
        int16_t unknown_32;
        struct SfPtRuntime *runtime;
        uint8_t unknown_38[20];
    };
    struct SfPtHealth {
        uint8_t unknown_00[6];
        int16_t armor;
        int16_t health;
    };
    extern int32_t SfWord_80116840;
    extern uint32_t gWeaponsAvailable[];
    extern uint32_t gameObjectsModelInfoWords[];
    extern const char SfPickupSourceFile[];
    extern uint8_t *gObjPlayer;
    extern void WeaponAdd(int32_t weapon, int32_t ammo);
    extern int32_t StringTakeAmmoMsg(char *output, int16_t count, int16_t item, uint8_t named, uint8_t plural);
    extern void StringMaxedAmmoMsg(char *buffer, int16_t item, uint8_t named, uint8_t plural);
    extern void SysPlayXA(int32_t track, int32_t a1, int32_t a2);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
    extern uint8_t sub_800454C4(int32_t weapon);
    extern void sub_8008B82C(char *buffer, int32_t count, int32_t item);
    extern void sub_8008B8B0(char *buffer);
    extern void sub_8008CD00(char *buffer, int32_t item);
    extern void sub_8008CB5C(int32_t id);
    extern void sub_8008CF34(int32_t mode);
#ifdef SF_PS1_MATCHING
    extern struct SfPtSlot sfPtSlots[] __asm__("SfHalf_80121738");
    extern struct SfPtWeaponInfo sfPtWeapons[] __asm__("gWeaponInfo");
    extern struct SfPtObject *sfPtObjects[] __asm__("gameObjectsInfo");
#define SF_PT_OBJECTS sfPtObjects[0]
    extern int16_t sfPtAddAmmo(int32_t weapon, int32_t ammo) __asm__("WeaponAddAmmo");
    extern void sfPtRemove(int32_t index) __asm__("sub_8008BFEC");
#else
    extern uint8_t gWeaponInfo[];
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern void WeaponAddAmmo(int32_t weapon, int32_t ammo);
    extern void sub_8008BFEC(int32_t index, int16_t id);
#define sfPtSlots ((struct SfPtSlot *)sf_draft_guest_ptr(0x80121738u))
#define sfPtWeapons ((struct SfPtWeaponInfo *)(void *)gWeaponInfo)
#define SF_PT_OBJECTS ((struct SfPtObject *)(void *)gameObjectsInfo)
#define sfPtAddAmmo(weapon, ammo) (WeaponAddAmmo((weapon), (ammo)), (int16_t)0)
#define sfPtRemove(index) sub_8008BFEC((index), 0)
#endif
    char flak_msg[64];
    char taken_msg[64];
    uint8_t took;
    uint8_t any = 0;
    uint8_t notify = 0;
    int32_t i;
    struct SfPtSlot *slot;
    int32_t type;
    uint8_t consumed;
    uint8_t armor_taken;
    int32_t weapon;
    int16_t added;
    uint8_t not_grenade;
    uint8_t not_pistol;
    int16_t key;
    int32_t wpn;

    if ((*(struct SfPtHealth **)(gObjPlayer + 24))->health <= 0) {
        return 0;
    }
    i = SfWord_80116840 - 1;
    if (i >= 0) {
        slot = &sfPtSlots[i];
        do {
            if (!manual ? !sfPtSlots[i].auto_msg
                        : (slot->ref_id == -1 || !(SF_PT_OBJECTS[slot->ref_id].runtime->flags0 & 0x20))) {
                armor_taken = 0;
                took = 0;
                type = slot->ref_id != -1
                    ? (slot->ref_id != 666
                           ? *(int16_t *)((uint8_t *)(uintptr_t)gameObjectsModelInfoWords[0] + SF_PT_OBJECTS[slot->ref_id].definition_00 * 20)
                           : 666)
                    : -1;
                consumed = 0;
                if (type == -1 || SF_PT_OBJECTS[slot->ref_id].runtime->state == 2 || type == 99) {
                    consumed = 1;
                }
                wpn = sfPtSlots[i].weapon;
                weapon = 1;
                if (wpn != 2) {
                    weapon = wpn;
                }
                if (weapon != 0) {
                    if (SF_BIT_ARRAY_TEST(gWeaponsAvailable, weapon)) {
                        not_grenade = weapon != 19 && weapon != 20;
                        not_pistol = weapon != 6 && weapon != 7;
                        if (!sub_800454C4(weapon)) {
                            added = sfPtAddAmmo(weapon, sfPtSlots[i].amount);
                            took = 1;
                            StringTakeAmmoMsg(taken_msg, added, sfPtWeapons[wpn].name, not_grenade, not_pistol);
                        } else {
                            StringMaxedAmmoMsg(taken_msg, sfPtWeapons[wpn].name, not_grenade, not_pistol);
                        }
                    } else {
                        took = 1;
                        WeaponAdd(weapon, sfPtSlots[i].amount);
                        sub_8008B82C(taken_msg, sfPtSlots[i].amount, sfPtWeapons[wpn].name);
                        if (weapon == 18) {
                            SysPlayXA(130, 0, 1);
                        }
                    }
                    sub_8008CD00(taken_msg, wpn);
                }
                if (sfPtSlots[i].armor) switch (sfPtSlots[i].armor) {
                case 1:
                    if ((*(struct SfPtHealth **)(gObjPlayer + 24))->armor < 600) {
                        armor_taken = 1;
                        sub_8008B82C(flak_msg, 1, 24);
                        if (consumed) {
                            struct SfPtHealth *health = *(struct SfPtHealth **)(gObjPlayer + 24);
                            int32_t armor = health->armor;

                            armor += 250;

                            if (armor > 600) {
                                armor = 600;
                            }
                            health->armor = armor;
                        } else {
                            (*(struct SfPtHealth **)(gObjPlayer + 24))->armor = 600;
                        }
                    } else {
                        sub_8008B8B0(flak_msg);
                    }
                    sub_8008CD00(flak_msg, 26);
                    break;
                case 2:
                    if (sfPtSlots[i].ref_id == -1) {
                        EGSDebugAssert(1, 0, SfPickupSourceFile, 883);
                    }
                    key = SF_PT_OBJECTS[SF_PT_OBJECTS[sfPtSlots[i].ref_id].runtime->id].ref_id;
                    if (key == -1) {
                        EGSDebugAssert(1, 0, SfPickupSourceFile, 886);
                    }
                    armor_taken = 1;
                    sub_8008B82C(flak_msg, 1, 25);
                    WeaponAdd(23, 0);
                    if (key != -1) {
                        SysPostMessage(27, 5, sfPtSlots[i].ref_id, key, 0, 0, 0, 0);
                    }
                    TextStatusMessage(flak_msg, 0);
                    break;
                }
                if (took || armor_taken) {
                    if (manual && slot->ref_id != -1) {
                        sub_8008CB5C(slot->ref_id);
                    }
                    any = 1;
                    if (consumed) {
                        notify = 1;
                    }
                }
                if (consumed) {
                    sfPtRemove(i);
                }
            }
            slot--;
        } while (--i >= 0);
    }
    if (notify) {
        sub_8008CF34(0);
    }
    return any;
#undef sfPtSlots
#undef sfPtWeapons
#undef SF_PT_OBJECTS
#undef sfPtAddAmmo
#undef sfPtRemove
}

/* 0x80059574: NPCPointIQ (prototype MAP name). Picks the NPC's next path point by
   ranking each linked point, and its own links, against the goal range. Grenade and
   scream alerts override the goal. */
int32_t NPCPointIQ(uint8_t *obj, uint8_t *path)
{
    typedef struct SfNpqVec { int32_t vx, vy, vz, pad; } SfNpqVec;
    typedef struct SfNpqPoint { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad; } SfNpqPoint;
    typedef struct SfNpqNpc {
        uint8_t pad0[16];
        SfNpqVec goal;
        uint32_t flags;
        uint8_t pad24[31];
        uint8_t cur;
        uint8_t next;
        uint8_t pad45[2];
        uint8_t name;
        uint8_t awareness;
        uint8_t pad49;
        uint8_t alert;
    } SfNpqNpc;
    typedef struct SfNpqTarget { int16_t id; int16_t pad; uint32_t flags; } SfNpqTarget;
    typedef struct SfNpqObject { uint8_t pad[52]; uint8_t *runtime; uint8_t pad2[20]; } SfNpqObject;
    extern uint8_t SfByte_8011691C;
    extern uint8_t SfByte_80116961;
    extern uint8_t *SfNpcGrenadeGobjs[];
    extern uint16_t gSysInfo[];
#define SF_NPQ_PATH ((SfNpqPoint *)path)
#ifdef SF_PS1_MATCHING
    extern SfNpqVec sfNpqMid __asm__("SfNpcIqMidGoal");
    extern SfNpqVec sfNpqPc __asm__("pcPos");
    extern SfNpqVec sfNpqOrigin __asm__("SfNpcViewOrigin");
    extern SfNpqVec sfNpqGrenade __asm__("grenadePos");
    extern SfNpqObject *sfNpqObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfNpqPlayer[] __asm__("gPlayerOffset");
#define SF_NPQ_MID sfNpqMid
#define SF_NPQ_PC sfNpqPc
#define SF_NPQ_ORIGIN sfNpqOrigin
#define SF_NPQ_GRENADE sfNpqGrenade
#define SF_NPQ_OBJECTS sfNpqObjects[0]
#define SF_NPQ_PLAYER sfNpqPlayer[0]
#else
    extern int32_t SfNpcIqMidGoal[4];
    extern int32_t pcPos[4];
    extern int32_t grenadePos[4];
    extern int32_t *sf_host_npc_view_origin(void);
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
#define SF_NPQ_MID (*(SfNpqVec *)(void *)SfNpcIqMidGoal)
#define SF_NPQ_PC (*(SfNpqVec *)(void *)pcPos)
#define SF_NPQ_ORIGIN (*(SfNpqVec *)(void *)sf_host_npc_view_origin())
#define SF_NPQ_GRENADE (*(SfNpqVec *)(void *)grenadePos)
#define SF_NPQ_OBJECTS ((SfNpqObject *)(void *)gameObjectsInfo)
#define SF_NPQ_PLAYER gPlayerOffset
#endif
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(uint32_t a1, uint32_t a2, uint32_t a3);
    extern void DamageGOBJ(int32_t attacker, int32_t damage, int32_t id, int32_t kind, int32_t type);
    extern void NPCSetAwarenessLevel(uint8_t *npc, int32_t level, int32_t mode, int32_t force);
    extern int32_t NPCPickRandomPoint(uint8_t *points, int32_t current, int32_t previous);
    SfNpqVec pt;
    int32_t dist;
    int32_t best;
    int32_t d2;
    SfNpqNpc *npc = *(SfNpqNpc **)(obj + 28);
    SfNpqVec *goal = &npc->goal;
    int32_t range = 0;
    int32_t skip = -1;
    int32_t next;
    int32_t cur;
    uint32_t kind;
    int32_t i;
    int32_t j;
    int32_t link;
    int32_t link2;
    uint8_t name;

    if (SfByte_8011691C) {
        if (SfByte_8011691C & 1) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)*(SfNpqVec **)(SfNpcGrenadeGobjs[0] + 12),
                                                    (uint32_t)(uintptr_t)&SF_NPQ_ORIGIN, (uint32_t)(uintptr_t)&dist);
            if (dist < 2560) {
                goal = *(SfNpqVec **)(SfNpcGrenadeGobjs[0] + 12);
                range = 1920;
            }
        } else if (SfByte_8011691C & 2) {
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)*(SfNpqVec **)(SfNpcGrenadeGobjs[1] + 12),
                                                    (uint32_t)(uintptr_t)&SF_NPQ_ORIGIN, (uint32_t)(uintptr_t)&dist);
            if (dist < 1280) {
                goal = *(SfNpqVec **)(SfNpcGrenadeGobjs[1] + 12);
                range = 960;
            }
        }
    } else if (SfByte_80116961) {
        EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&SF_NPQ_GRENADE, (uint32_t)(uintptr_t)&SF_NPQ_ORIGIN,
                                                (uint32_t)(uintptr_t)&dist);
        if (dist < 960) {
            range = 32000;
            goal = &SF_NPQ_GRENADE;
        }
    }
    if (range == 0) {
        name = npc->name;
        if (name < 10) {
            range = 32000;
        } else if (npc->flags & 1) {
            if ((int16_t)gSysInfo[0] == 13) {
                return SF_NPQ_PATH[npc->cur].links[0];
            }
            if ((*(SfNpqTarget **)(obj + 20))->id >= 0) {
                goal = *(SfNpqVec **)(SF_NPQ_OBJECTS[(*(SfNpqTarget **)(obj + 20))->id].runtime + 12);
                range = 32;
            } else {
                range = 32000;
            }
        } else {
            range = 32;
            if (npc->awareness != 1
                && *(int16_t *)(*(uint8_t **)(SF_NPQ_OBJECTS[SF_NPQ_PLAYER].runtime + 24) + 8) > 0) {
                range = (100 - name) << 5;
            }
        }
    } else {
        SF_NPQ_MID.vx = (goal->vx + SF_NPQ_PC.vx) >> 1;
        SF_NPQ_MID.vy = goal->vy;
        SF_NPQ_MID.vz = (goal->vz + SF_NPQ_PC.vz) >> 1;
        goal = &SF_NPQ_MID;
    }
    next = npc->cur;
    pt.vx = SF_NPQ_PATH[next].x;
    pt.vy = SF_NPQ_PATH[next].y;
    pt.vz = SF_NPQ_PATH[next].z;
    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pt, (uint32_t)(uintptr_t)goal, (uint32_t)(uintptr_t)&best);
    best = abs(best - range);
    cur = next;
    if (((SF_NPQ_PATH[next].flags & 0xF00) >> 8) == 7) {
        skip = 7;
    }
    for (i = 0; i < 3; i++) {
        link = *(SF_NPQ_PATH[cur].links + i);
        kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
        if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
            pt.vx = SF_NPQ_PATH[link].x;
            pt.vy = SF_NPQ_PATH[link].y;
            pt.vz = SF_NPQ_PATH[link].z;
            EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pt, (uint32_t)(uintptr_t)goal, (uint32_t)(uintptr_t)&dist);
            dist = abs(dist - range);
            for (j = 0; j < 3; j++) {
                link2 = *(SF_NPQ_PATH[link].links + j);
                if (link2 >= 0 && link2 != cur && link2 != link && link2 != 1 && link2 != skip) {
                    pt.vx = SF_NPQ_PATH[link2].x;
                    pt.vy = SF_NPQ_PATH[link2].y;
                    pt.vz = SF_NPQ_PATH[link2].z;
                    EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)&pt, (uint32_t)(uintptr_t)goal, (uint32_t)(uintptr_t)&d2);
                    d2 = abs(d2 - range);
                    if (d2 < dist) {
                        dist = d2;
                    }
                }
            }
            if (dist < best) {
                next = link;
                best = dist;
                npc->flags &= ~0x4000;
            }
        }
    }
    if (next == cur || next == npc->next) {
        if (npc->flags & 2) {
            DamageGOBJ(-1, -1, *(int16_t *)(obj + 2), 0x7FFF, 77);
            return next;
        }
        if (npc->awareness == 1
            || ((npc->flags & 1) && (*(SfNpqTarget **)(obj + 20))->id >= 0 && !((*(SfNpqTarget **)(obj + 20))->flags & 2)
                && npc->alert >= 41 && ((int16_t)gSysInfo[0] == 0 || (int16_t)gSysInfo[0] == 3))) {
            next = NPCPickRandomPoint(path, cur, -1);
            if (npc->awareness != 1) {
                npc->alert = 0;
            }
            NPCSetAwarenessLevel(obj, 2, 1, 0);
            npc->flags |= 0x4000;
        } else if (npc->awareness == 2 && range <= 960 && !((*(SfNpqTarget **)(obj + 20))->flags & 2)) {
            SfNpqVec away;
            SfNpqVec to;

            away.vx = goal->vx - SF_NPQ_ORIGIN.vx;
            away.vy = goal->vy - SF_NPQ_ORIGIN.vy;
            away.vz = goal->vz - SF_NPQ_ORIGIN.vz;
            for (i = 0; i < 3; i++) {
                link = *(SF_NPQ_PATH[cur].links + i);
                kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
                if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
                    pt.vx = SF_NPQ_PATH[link].x;
                    pt.vy = SF_NPQ_PATH[link].y;
                    pt.vz = SF_NPQ_PATH[link].z;
                    to.vx = goal->vx - pt.vx;
                    to.vy = goal->vy - pt.vy;
                    to.vz = goal->vz - pt.vz;
                    if (to.vx * away.vx + to.vz * away.vz < 0) {
                        next = link;
                        npc->flags |= 0x4000;
                        break;
                    }
                }
            }
        }
    }
    return next;
#undef SF_NPQ_PATH
#undef SF_NPQ_MID
#undef SF_NPQ_PC
#undef SF_NPQ_ORIGIN
#undef SF_NPQ_GRENADE
#undef SF_NPQ_OBJECTS
#undef SF_NPQ_PLAYER
}

/* 0x8002134C: CAMERAObjDispatch (prototype MAP name). Scripted-camera object messages:
   18 starts the cut (letterbox, optional XA quip, rail camera on the object), 10 runs
   the path until the camera settles and the quip ends, 19 ends it, 2 sets it up. */
void CAMERAObjDispatch(uint8_t *message)
{
    typedef struct SfCamVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfCamVec;
    typedef struct SfCamParam {
        int32_t mode;
        int32_t pad04;
        SfCamVec value;
        uint8_t pad18[32];
        SfCamVec target;
    } SfCamParam;
    typedef struct SfCamCtl {
        uint8_t pad000[1084];
        SfCamParam watch;
        uint8_t pad478[252];
        SfCamParam eye;
    } SfCamCtl;
    typedef struct SfCamPath {
        uint8_t done;
        uint8_t reachedEnd;
    } SfCamPath;
    typedef struct SfCamHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfCamHealth;
    typedef struct SfCamAnim {
        uint8_t pad00[12];
        uint8_t *frame;
        int32_t model;
    } SfCamAnim;
    typedef struct SfCamObj {
        uint8_t scripted;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfCamAnim *anim;
        uint8_t *move;
        uint8_t pad10[8];
        SfCamHealth *health;
        uint8_t pad1c[6];
        uint8_t npcState;
        uint8_t flags23;
    } SfCamObj;
    typedef struct SfCamInfo {
        int32_t type;
        uint8_t matrix[32];
        int32_t flags24;
        int32_t pathStart;
        uint8_t pad2c[4];
        int32_t ref;
        SfCamObj *runtime;
        uint8_t pad38[20];
    } SfCamInfo;
    typedef struct SfCamModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfCamModel;
    typedef struct SfCamMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
    } SfCamMsg;
    extern int32_t gCASJoystickGobjID;
    extern uint8_t SfByte_80116AF0;
    extern void (*SfWord_80116B34)(void);
    extern uint8_t SfByte_801168D0;
    extern const char *SfWord_8011634C;
    extern void sub_8008C5E0(void);
    extern void sub_8008C6A4(void);
    extern void sub_80020BC0(SfCamObj *gobj);
    extern void sub_80020F48(SfCamObj *gobj, SfCamObj *target);
    extern void SfOvlEntry_8015389C(SfCamObj *gobj, int32_t mode);
    extern void GameSysSetLetterBoxMode(int32_t mode);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
#ifdef SF_PS1_MATCHING
    extern SfCamInfo *sfCamInfos __asm__("gameObjectsInfo");
    extern SfCamModel *sfCamModels __asm__("gameObjectsModelInfo");
    extern SfCamCtl *sfCamCtl __asm__("gCamera");
    extern int32_t sfCamBusy __asm__("SfScriptCamBusy");
    extern uint32_t sfCamSniper __asm__("gSniperMode");
    extern int32_t sfCamPlayer __asm__("gPlayerOffset");
    extern int16_t sfCamSysInfo[] __asm__("gSysInfo");
    extern void sfCamSetMode(int32_t enabled, SfCamObj *object, SfCamObj *watch, int32_t option) __asm__("GameCameraSetModeRail");
    extern void sfCamAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfCamQueueXA(int32_t level, int32_t xa) __asm__("SysSoundQueueXA");
    extern uint8_t sfCamPathOneWay(SfCamObj *gobj, int32_t speed, int32_t mode, uint8_t *done, uint8_t *reached) __asm__("PathHandleOneWay");
    extern uint8_t sfCamXAPlaying(void) __asm__("SysSoundIsXAPlaying");
    extern SfCamAnim *sfCamMalloc(int32_t size) __asm__("EGSMemMalloc");
    extern void sfCamFrameCreate(uint8_t **frame) __asm__("EGSFrameCreate");
    extern void sfCamFrameSetMatrix(uint8_t *frame, int32_t reference, uint8_t *matrix) __asm__("EGSFrameSetMatrix");
#define SF_CAM_INFOS sfCamInfos
#define SF_CAM_MODELS sfCamModels
#define SF_CAM_CTL sfCamCtl
#define SF_CAM_BUSY sfCamBusy
#define SF_CAM_SNIPER sfCamSniper
#define SF_CAM_PLAYER sfCamPlayer
#define SF_CAM_LEVEL sfCamSysInfo[0]
#define SF_CAM_SET_MODE(e, o, w, b) sfCamSetMode((e), (o), (w), (b))
#define SF_CAM_ACTION(id, a) sfCamAction((id), (a))
#define SF_CAM_QUEUE_XA(l, x) sfCamQueueXA((l), (x))
#define SF_CAM_PATH(g, d, r) sfCamPathOneWay((g), 0, 1, (d), (r))
#define SF_CAM_XA_PLAYING() sfCamXAPlaying()
#define SF_CAM_MALLOC(n) sfCamMalloc(n)
#define SF_CAM_FRAME_CREATE(f) sfCamFrameCreate(f)
#define SF_CAM_FRAME_SET_MATRIX(f, m) sfCamFrameSetMatrix((f), 0, (m))
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t SfScriptCamBusy;
    extern uint32_t gSniperMode;
    extern uint16_t gSysInfo[];
    extern void GameCameraSetModeRail(uint8_t enabled, SfAddress object, SfAddress watch, int8_t option);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void SysSoundQueueXA(int32_t level, int32_t quip);
    extern uint8_t PathHandleOneWay(void *gobj, int32_t speed, int32_t mode, uint8_t *done, uint8_t *reached);
    extern int32_t SysSoundIsXAPlaying(void);
#define SF_CAM_INFOS ((SfCamInfo *)(void *)gameObjectsInfo)
#define SF_CAM_MODELS ((SfCamModel *)(void *)gameObjectsModelInfo)
#define SF_CAM_CTL ((SfCamCtl *)(void *)gCamera)
#define SF_CAM_BUSY SfScriptCamBusy
#define SF_CAM_SNIPER gSniperMode
#define SF_CAM_PLAYER gPlayerOffset
#define SF_CAM_LEVEL ((int16_t)gSysInfo[0])
#define SF_CAM_SET_MODE(e, o, w, b)                                                                                  \
    GameCameraSetModeRail((uint8_t)(e), (SfAddress)(uintptr_t)(o), (SfAddress)(uintptr_t)(w), (int8_t)(b))
#define SF_CAM_ACTION(id, a) CASRequestAction((id), (a))
#define SF_CAM_QUEUE_XA(l, x) SysSoundQueueXA((l), (x))
#define SF_CAM_PATH(g, d, r) PathHandleOneWay((g), 0, 1, (d), (r))
#define SF_CAM_XA_PLAYING() ((uint8_t)SysSoundIsXAPlaying())
#define SF_CAM_MALLOC(n) ((SfCamAnim *)EGSMemMalloc(n))
#define SF_CAM_FRAME_CREATE(f) EGSFrameCreate((void **)(void *)(f), 0)
#define SF_CAM_FRAME_SET_MATRIX(f, m) EGSFrameSetMatrix((SfFrame *)(void *)(f), 0, (SfMatrix32 *)(void *)(m))
#endif
#define SF_CAM_MSG ((SfCamMsg *)(void *)message)
#define SF_CAM_KIND(id) (SF_CAM_MODELS[SF_CAM_INFOS[id].type].kind)
#define SF_CAM_NEAR(a, b) ((a) - (b) >= -3 && (a) - (b) <= 3)
    SfCamPath path;
    SfCamObj *gobj = SF_CAM_INFOS[SF_CAM_MSG->to].runtime;
    SfCamObj *target;
    SfCamObj *player;
    int32_t ref;
    int32_t xa;
    int32_t kind;
    uint8_t behind;

    if (gobj == 0) {
        return;
    }
    switch (SF_CAM_MSG->id) {
    case 18:
        if (gobj->id == 666 || SF_CAM_KIND(gobj->id) != 8 || gobj->health->health <= 0 || SfByte_80116AF0 != 0) {
            break;
        }
        SF_CAM_BUSY = 1;
        sub_8008C5E0();
        GameSysSetLetterBoxMode(2);
        if (SF_CAM_SNIPER != 0) {
            SF_CAM_ACTION(SF_CAM_PLAYER, 13);
        }
        ref = SF_CAM_INFOS[gobj->id].ref;
        if (ref == -1) {
            target = gobj;
        } else {
            xa = -1;
            target = SF_CAM_INFOS[ref].runtime;
            if (gobj->id != 666 && SF_CAM_KIND(gobj->id) == 93) {
                xa = SF_CAM_INFOS[ref].pathStart;
                target = gobj;
            } else {
                int32_t r2 = SF_CAM_INFOS[target->id].ref;

                if (r2 != -1 && r2 != 666 && SF_CAM_KIND(r2) == 93) {
                    xa = SF_CAM_INFOS[r2].pathStart;
                }
            }
            if (xa != -1) {
                SF_CAM_QUEUE_XA(SF_CAM_LEVEL, xa);
                if (SF_CAM_LEVEL == 0 || SF_CAM_LEVEL == 7) {
                    SF_CAM_ACTION(SF_CAM_PLAYER, 92);
                } else {
                    SF_CAM_ACTION(SF_CAM_PLAYER, 98);
                }
            } else if (SF_CAM_LEVEL == 19) {
                gobj->scripted = 1;
            }
        }
        SF_CAM_SET_MODE(1, gobj, target, 1);
        /* fall through */
    case 10: {
        SfCamVec eye;
        SfCamVec eyeTarget;
        SfCamVec watch;
        SfCamVec watchTarget;

        path.done = 1;
        path.reachedEnd = 0;
        if (gobj->scripted == 0) {
            FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
            SF_SPAD_CALL1(sub_80020BC0, gobj);
            FriendlyRevertPlayerAndCameraFaceListsAfterUse();
        }
        if (gobj->health->health <= 0) {
            behind = 1;
        } else {
            if (gobj != 0 && gobj->move != 0) {
                SF_CAM_PATH(gobj, &path.done, &path.reachedEnd);
            }
            ref = SF_CAM_INFOS[gobj->id].ref;
            if (ref != -1) {
                target = SF_CAM_INFOS[ref].runtime;
                if (target != 0 && target->move != 0) {
                    sub_80020F48(gobj, target);
                }
            }
            behind = 0;
        }
        if (SF_CAM_CTL->eye.mode == 0) {
            eye.x = SF_CAM_CTL->eye.value.x;
        } else {
            eye = SF_CAM_CTL->eye.value;
        }
        if (SF_CAM_CTL->eye.mode == 0) {
            eyeTarget.x = SF_CAM_CTL->eye.target.x;
        } else {
            eyeTarget = SF_CAM_CTL->eye.target;
        }
        if (SF_CAM_CTL->watch.mode == 0) {
            watch.x = SF_CAM_CTL->watch.value.x;
        } else {
            watch = SF_CAM_CTL->watch.value;
        }
        if (SF_CAM_CTL->watch.mode == 0) {
            watchTarget.x = SF_CAM_CTL->watch.target.x;
        } else {
            watchTarget = SF_CAM_CTL->watch.target;
        }
        if (path.done && !SF_CAM_XA_PLAYING() && SF_CAM_NEAR(eye.x, eyeTarget.x) && SF_CAM_NEAR(eye.y, eyeTarget.y) &&
            SF_CAM_NEAR(eye.z, eyeTarget.z) && SF_CAM_NEAR(watch.x, watchTarget.x) &&
            SF_CAM_NEAR(watch.y, watchTarget.y) && SF_CAM_NEAR(watch.z, watchTarget.z)) {
            gobj->health->health = 0;
        }
        if (gobj->health->health > 0) {
            SysPostMessage(10, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        } else {
            player = SF_CAM_INFOS[gCASJoystickGobjID].runtime;
            if (gobj->scripted) {
                behind = 1;
            }
            SF_CAM_SET_MODE(0, player, player, behind);
            GameCameraRequestGetBehind();
            GameSysSetLetterBoxMode(0);
            SF_CAM_BUSY = 0;
            sub_8008C6A4();
            if (SfWord_80116B34 != 0) {
                SfWord_80116B34();
            }
            if (SfByte_801168D0) {
                TextStatusMessage(SfWord_8011634C, 80);
            }
        }
        break;
    }
    case 19:
        gobj->health->health = 0;
        break;
    case 2:
        if (gobj->id == 666) {
            break;
        }
        kind = SF_CAM_KIND(gobj->id);
        if (kind == 8) {
            goto setup;
        }
        if (kind != 9) {
            break;
        }
    setup:
        gobj->npcState = 0;
        gobj->health->health = 10;
        gobj->scripted = 0;
        gobj->flags23 |= 2;
        gobj->anim = SF_CAM_MALLOC(28);
        gobj->anim->model = 0;
        SF_CAM_FRAME_CREATE(&gobj->anim->frame);
        SF_CAM_INFOS[gobj->id].flags24 = 0;
        SF_CAM_FRAME_SET_MATRIX(gobj->anim->frame, SF_CAM_INFOS[gobj->id].matrix);
        SfOvlEntry_8015389C(gobj, 1);
        break;
    }
#undef SF_CAM_INFOS
#undef SF_CAM_MODELS
#undef SF_CAM_CTL
#undef SF_CAM_BUSY
#undef SF_CAM_SNIPER
#undef SF_CAM_PLAYER
#undef SF_CAM_LEVEL
#undef SF_CAM_SET_MODE
#undef SF_CAM_ACTION
#undef SF_CAM_QUEUE_XA
#undef SF_CAM_PATH
#undef SF_CAM_XA_PLAYING
#undef SF_CAM_MALLOC
#undef SF_CAM_FRAME_CREATE
#undef SF_CAM_FRAME_SET_MATRIX
#undef SF_CAM_MSG
#undef SF_CAM_KIND
#undef SF_CAM_NEAR
}

/* 0x800912A4: SWITCHObjDispatch (prototype MAP name). Switch/console object messages:
   collision setup and teardown, use-prompt enter/leave (18/19), activation by press or
   shot (13/20/39) with the optional computer callback and timed reactivation, save
   (41) and restore (42) of the switch state, and overlay setup (2). */
void SWITCHObjDispatch(uint8_t *message)
{
    typedef struct SfSwVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfSwVec;
    typedef struct SfSwFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfSwFrame;
    typedef struct SfSwAnim {
        uint8_t pad00[10];
        uint8_t flags;
        uint8_t pad0b;
        SfSwFrame *frame;
    } SfSwAnim;
    typedef struct SfSwHealth {
        uint8_t pad00[2];
        int16_t kind;
        uint8_t pad04[2];
        int16_t maxHealth;
        int16_t health;
    } SfSwHealth;
    typedef struct SfSwObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfSwAnim *anim;
        uint8_t pad0c[12];
        SfSwHealth *health;
        uint8_t pad1c[6];
        uint8_t npcState;
        uint8_t flags23;
    } SfSwObj;
    typedef struct SfSwInfo {
        int32_t type;
        uint8_t pad04[44];
        int32_t ref;
        SfSwObj *runtime;
        uint8_t pad38[20];
    } SfSwInfo;
    typedef struct SfSwModel {
        uint16_t kind;
        uint8_t pad02[18];
    } SfSwModel;
    typedef struct SfSwMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
        int32_t *data0;
        uint16_t *data1;
    } SfSwMsg;
    extern uint32_t gWeaponsAvailable[];
    extern int rand(void);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void UseObject(int32_t id);
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t data);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern uint8_t *ObjectMatchToRefID(int16_t refID, int16_t type);
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void WeaponRemove(int32_t weapon);
    extern void ObjectRefMultiSYSPOSTMSG0(int16_t id, uint8_t type, uint8_t message);
    extern void sub_8002AD54(uint8_t *message);
    extern void sub_8002DE00(SfSwObj *sw, int32_t from);
    extern void sub_8008D56C(int32_t id, int32_t type);
    extern void SfOvlEntry_8015037C(SfSwObj *sw, int16_t type);
#ifdef SF_PS1_MATCHING
    extern SfSwInfo *sfSwInfos __asm__("gameObjectsInfo");
    extern SfSwModel *sfSwModels __asm__("gameObjectsModelInfo");
    extern int32_t sfSwPlayer __asm__("gPlayerOffset");
#define SF_SW_INFOS sfSwInfos
#define SF_SW_MODELS sfSwModels
#define SF_SW_PLAYER sfSwPlayer
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
#define SF_SW_INFOS ((SfSwInfo *)(void *)gameObjectsInfo)
#define SF_SW_MODELS ((SfSwModel *)(void *)gameObjectsModelInfo)
#define SF_SW_PLAYER gPlayerOffset
#endif
#define SF_SW_MSG ((SfSwMsg *)(void *)message)
    SfSwVec pos;
    SfSwObj *sw = SF_SW_INFOS[SF_SW_MSG->to].runtime;
    int16_t type = sw->id == 666 ? 666 : SF_SW_MODELS[SF_SW_INFOS[sw->id].type].kind;
    SfSwObj *other;
    int32_t ref;
    int32_t result;
    uint8_t more;
    uint8_t linked;

    switch (SF_SW_MSG->id) {
    case 6:
        CobjAddBulletCollisionBoxGobj(sw, 1, 0, 1);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)sw, 1, 0, 1, 0);
        if (type == 65) {
            sub_8002AD54(message);
        }
        break;
    case 5:
        CobjRemoveBulletCollisionBoxGobj(sw);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)sw);
        /* fall through */
    case 10:
        if (type == 65) {
            sub_8002AD54(message);
        }
        break;
    case 18:
        if (type == 65) {
            break;
        }
        sw->flags |= 0x40;
        if (!(sw->flags & 0x20)) {
            SysPostMessage(20, 3, sw->id, SF_SW_PLAYER, 0, 0, 0, 0);
            PickupAddUseMsg(sw->id, 4);
        }
        break;
    case 19:
        if (type == 65) {
            break;
        }
        sw->flags &= ~0x40;
        if (!(sw->flags & 0x20)) {
            SysPostMessage(25, 3, sw->id, SF_SW_PLAYER, 0, 0, 0, 0);
            PickupRemoveUseMsg(sw->id);
        }
        break;
    case 21:
    case 27:
        if (sw->flags & 0x10) {
            sw->flags &= ~0x10;
        }
        break;
    case 13:
        if (type == 28 || type == 122 || type == 36 || type == 123 || type == 121 || type == 124 || type == 106) {
            break;
        }
        if (type == 58) {
            if (SF_SW_MSG->from != SF_SW_PLAYER) {
                break;
            }
            more = 1;
            ref = sw->id;
            do {
                ref = SF_SW_INFOS[ref].ref;
                if (ref != -1) {
                    other = SF_SW_INFOS[ref].runtime;
                    if (other != 0) {
                        if (other->npcState == 4) {
                            more = 0;
                        } else if (other->npcState == 9 && (other->anim->flags & 8)) {
                            EGSAnimShowDetailDef((SfAnimDetail *)(void *)other->anim);
                        }
                    }
                    SysPostMessage(20, 3, sw->id, ref, 0, 0, 0, 0);
                } else {
                    more = 0;
                }
            } while (more);
            if (!(sw->anim->flags & 8)) {
                sw->flags23 |= 2;
            } else {
                EGSAnimShowDetailDef((SfAnimDetail *)(void *)sw->anim);
            }
            break;
        }
        /* fall through */
    case 20:
    case 39:
        if (!(sw->flags & 0x10)) {
            if (sw->flags & 0x20) {
                break;
            }
            sw->flags |= 0x20;
            switch (type) {
            case 58:
                break;
            case 106:
                if (SF_SW_MSG->from == SF_SW_PLAYER) {
                    sw->flags &= ~0x20;
                    break;
                }
                /* fall through */
            case 27:
            case 28:
            case 29:
            case 36:
            case 65:
            case 121:
            case 122:
            case 123:
            case 124:
                if (*(int16_t *)(ObjectMatchToRefID(sw->id, 99) + 2) != sw->id) {
                    if (SF_BIT_ARRAY_TEST(gWeaponsAvailable, 23)) {
                        WeaponRemove(23);
                    }
                }
                pos.x = sw->anim->frame->x;
                pos.y = sw->anim->frame->y;
                pos.z = sw->anim->frame->z;
                pos.y = -pos.y;
                if (sw->health->kind != 4) {
                    SysPlaySong(0, 20, (int32_t)(uintptr_t)sw, 0);
                } else if (SF_SW_MSG->id != 13) {
                    SysPlaySong(2, (rand() & 1) ? 33 : 34, (int32_t)(uintptr_t)sw, 0);
                } else {
                    sub_8002DE00(sw, SF_SW_MSG->from);
                }
                result = 1;
                if (type != 29 && type != 106) {
                    result = 3;
                }
                if (SfComputerCallback != 0) {
                    result = ((int32_t (*)(int32_t))SfComputerCallback)(sw->id);
                }
                if (sw->flags & 0x40) {
                    UseObject(sw->id);
                }
                if (result & 1) {
                    ObjectRefMultiSYSPOSTMSG0(sw->id, 20, 3);
                }
                if (result & 2) {
                    if ((sw->flags & 0x40) && type != 65) {
                        SysExeTickQueueTimer((void *)iSwitchReactivate, 20, (int32_t)(uintptr_t)sw);
                    }
                    if (SF_SW_MSG->id == 13) {
                        sw->health->health = sw->health->maxHealth;
                    }
                    sw->flags &= ~0x20;
                }
                if (sw->anim->flags & 8) {
                    sw->anim->flags ^= 4;
                }
                break;
            }
        } else {
            sub_8008D56C(sw->id, type);
        }
        break;
    case 41:
        *SF_SW_MSG->data0 = (sw->flags23 >> 1) & 1;
        *SF_SW_MSG->data1 = sw->flags;
        break;
    case 42:
        sw->flags = *SF_SW_MSG->data1;
        if ((sw->flags & 0x20) && (sw->anim->flags & 8)) {
            EGSAnimShowDetailDef((SfAnimDetail *)(void *)sw->anim);
        }
        if (*SF_SW_MSG->data0 != 0) {
            sw->flags23 |= 2;
            if (type == 58) {
                ref = sw->id;
                linked = 1;
                while (linked) {
                    ref = SF_SW_INFOS[ref].ref;
                    if (ref != -1) {
                        other = SF_SW_INFOS[ref].runtime;
                        if (other != 0) {
                            if (other->npcState == 4) {
                                linked = 0;
                            } else if (other->npcState == 9 && (other->anim->flags & 8)) {
                                EGSAnimShowDetailDef((SfAnimDetail *)(void *)other->anim);
                            }
                        }
                    } else {
                        linked = 0;
                    }
                }
            }
        }
        break;
    case 2:
        SfOvlEntry_8015037C(sw, type);
        break;
    }
#undef SF_SW_MSG
#undef SF_SW_INFOS
#undef SF_SW_MODELS
#undef SF_SW_PLAYER
}

/* 0x80090624: INTERACTObjDispatch (prototype MAP name). Interactive object messages:
   path stepping for moving objects (10), collision setup and teardown, use-prompt enter
   and leave (18/19) with the locked-text callback, use (20/36/39), state save (41) and
   restore (42) of flags and height, and overlay setup (2). */
void INTERACTObjDispatch(uint8_t *message)
{
    typedef struct SfIaVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfIaVec;
    typedef struct SfIaFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfIaFrame;
    typedef struct SfIaAnim {
        uint8_t pad00[8];
        uint8_t detail;
        uint8_t pad09;
        uint8_t flags;
        uint8_t pad0b;
        SfIaFrame *frame;
    } SfIaAnim;
    typedef struct SfIaMove {
        uint8_t pad000[268];
        SfIaVec pos;
        uint8_t pad11c[72];
        int32_t pathPoint;
        uint8_t pad168[4];
        int32_t pathStep;
    } SfIaMove;
    typedef struct SfIaObj {
        uint8_t flags;
        uint8_t pad01;
        int16_t id;
        int32_t level;
        SfIaAnim *anim;
        SfIaMove *move;
        uint8_t pad10[19];
        uint8_t flags23;
    } SfIaObj;
    typedef struct SfIaInfo {
        int32_t type;
        uint8_t pad04[48];
        SfIaObj *runtime;
        uint8_t pad38[20];
    } SfIaInfo;
    typedef struct SfIaModel {
        int16_t kind;
        uint8_t pad02[18];
    } SfIaModel;
    typedef struct SfIaMsg {
        uint16_t id;
        uint16_t priority;
        int32_t from;
        int32_t to;
        int32_t *data0;
        uint16_t *data1;
    } SfIaMsg;
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void UseObject(int32_t id);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern uint32_t TextStatusMessage(const char *text, int32_t duration);
    extern int32_t CobjAddBulletCollisionBoxGobj(void *gobj, uint8_t kind, int32_t box, uint8_t enabled);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(void *gobj);
    extern void SfOvlEntry_80148BD4(SfIaObj *obj);
    extern void SfOvlEntry_80148588(SfIaObj *obj);
    extern void SfOvlEntry_80148B58(SfIaObj *obj);
    extern void SfOvlEntry_8014FA84(SfIaObj *obj, int32_t type);
    extern int32_t PathGetNumPoints(int16_t *path);
#ifdef SF_PS1_MATCHING
    extern SfIaInfo *sfIaInfos __asm__("gameObjectsInfo");
    extern SfIaModel *sfIaModels __asm__("gameObjectsModelInfo");
    extern int32_t sfIaPlayer __asm__("gPlayerOffset");
    extern SfIaObj *sfIaPlayerObj __asm__("gObjPlayer");
#define SF_IA_INFOS sfIaInfos
#define SF_IA_MODELS sfIaModels
#define SF_IA_PLAYER sfIaPlayer
#define SF_IA_PLAYER_OBJ sfIaPlayerObj
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
    extern uint8_t *gObjPlayer;
#define SF_IA_INFOS ((SfIaInfo *)(void *)gameObjectsInfo)
#define SF_IA_MODELS ((SfIaModel *)(void *)gameObjectsModelInfo)
#define SF_IA_PLAYER gPlayerOffset
#define SF_IA_PLAYER_OBJ ((SfIaObj *)(void *)gObjPlayer)
#endif
#define SF_IA_MSG ((SfIaMsg *)(void *)message)
    SfIaVec pos;
    SfIaVec other;
    SfIaObj *obj = SF_IA_INFOS[SF_IA_MSG->to].runtime;
    int32_t type = obj->id == 666 ? 666 : SF_IA_MODELS[SF_IA_INFOS[obj->id].type].kind;
    const char *text;
    uint16_t flags;

#ifndef SF_PS1_MATCHING
    /* Retail message 42 compares against a stale stack word; give host builds a defined value. */
    other.y = 0;
#endif
    switch (SF_IA_MSG->id) {
    case 10:
        if (obj->move != 0) {
            if (type == 100) {
                SfOvlEntry_80148BD4(obj);
            } else {
                SfOvlEntry_80148588(obj);
            }
        }
        break;
    case 6:
        if (type != 88 || (obj->flags & 0x20)) {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, type == 88 || type == 100);
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, 0);
        }
        break;
    case 5:
        if (type != 88 || (obj->flags & 0x20)) {
            CobjRemoveBulletCollisionBoxGobj(obj);
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj);
        }
        break;
    case 18:
        obj->flags |= 0x40;
        if (!(obj->flags & 0x20)) {
            if (!(obj->flags & 0x10) || (type != 100 && type != 108)) {
                PickupAddUseMsg(obj->id, 3);
            }
            if (!(obj->flags & 0x10)) {
                pos.x = obj->anim->frame->x;
                pos.y = obj->anim->frame->y;
                pos.z = obj->anim->frame->z;
                pos.y = -pos.y;
                other = SF_IA_PLAYER_OBJ->move->pos;
                SysPostMessage((pos.y < other.y + 105 && type != 108) ? 36 : 20, 4, obj->id, SF_IA_PLAYER, 0, 0, 0, 0);
            } else if (SfLockedStringCallback != 0 && type == 88) {
                text = ((const char *(*)(int32_t, int32_t))SfLockedStringCallback)(obj->id, 88);
                if (text != 0) {
                    TextStatusMessage(text, 0);
                }
            }
        }
        break;
    case 19:
        obj->flags &= ~0x40;
        if (!(obj->flags & 0x20)) {
            if (!(obj->flags & 0x10) || (type != 100 && type != 108)) {
                PickupRemoveUseMsg(obj->id);
            }
            if (!(obj->flags & 0x10)) {
                SysPostMessage(25, 3, obj->id, SF_IA_PLAYER, 0, 0, 0, 0);
            }
        }
        break;
    case 20:
    case 36:
    case 39:
        if (!(*(uint32_t *)(void *)obj & 0x30)) {
            obj->flags |= 0x20;
            ((void (*)(int32_t))gObjectInteractionCallback)(obj->id);
            pos.x = obj->anim->frame->x;
            pos.y = obj->anim->frame->y;
            pos.z = obj->anim->frame->z;
            pos.y = -pos.y;
            SysPlaySong(1, 20, 0, (int32_t)(uintptr_t)&pos);
            if (type != 88) {
                if (obj->anim->flags & 8) {
                    EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
                }
                EGSDisplayRemoveDamage(obj);
            } else {
                obj->anim->detail &= ~8;
                CobjAddBulletCollisionBoxGobj(obj, 1, 0, 1);
                CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)(void *)obj, 1, 0, 1, 0);
            }
            UseObject(obj->id);
        }
        break;
    case 41:
        if (obj->move != 0 && (type == 100 || type == 108)) {
            other.x = obj->anim->frame->x;
            other.y = obj->anim->frame->y;
            other.z = obj->anim->frame->z;
            other.y = -other.y;
            *SF_IA_MSG->data0 = other.y;
        } else {
            *SF_IA_MSG->data0 = 0;
        }
        *SF_IA_MSG->data1 = obj->flags;
        break;
    case 42:
        flags = *SF_IA_MSG->data1;
        obj->flags = flags;
        if (obj->move != 0) {
            if (type == 100) {
                if (flags & 8) {
                    obj->move->pathPoint = PathGetNumPoints((int16_t *)(void *)obj) - 1;
                    obj->move->pathStep = 0;
                    SfOvlEntry_80148B58(obj);
                }
            } else if (type == 108) {
                if (obj->level <= other.y) {
                    obj->flags23 = (obj->flags23 & ~4) | 2;
                }
            } else {
                break;
            }
            other.x = obj->anim->frame->x;
            other.y = obj->anim->frame->y;
            other.z = obj->anim->frame->z;
            other.y = -other.y;
            other.y = *SF_IA_MSG->data0;
            EGSFrameSetPosition((SfFrame *)(void *)obj->anim->frame, 0, (const SfVector3 *)(void *)&other);
        }
        if (type != 88 && (obj->anim->flags & 8) && (*(uint32_t *)(void *)obj & 0x28) == 0x20) {
            EGSAnimShowDetailDef((SfAnimDetail *)(void *)obj->anim);
        }
        break;
    case 2:
        SfOvlEntry_8014FA84(obj, type);
        break;
    }
#undef SF_IA_MSG
#undef SF_IA_INFOS
#undef SF_IA_MODELS
#undef SF_IA_PLAYER
#undef SF_IA_PLAYER_OBJ
}

/* 0x80052480: ParticleGlassPaneWall (prototype MAP name; counterpart 0x80052DC8). Shatters a glass pane: optionally binds the model texture (tpage, clut and texture window halfs at gp+2792..2828), builds the emitter plane from the pane extents, pushes away from the shooter unless the pane is a fixed class-49 object, spawns the shard group and two dust puffs, then seeds the pane edge shards through sub_800520B0 with a random fall speed and spin. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir)
{
    typedef struct SfPaneVec
    {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfPaneVec;

    typedef struct SfPaneTexture
    {
        int16_t x;
        int16_t y;
        int16_t w;
        int16_t h;
        uint16_t clut_x;
        uint16_t clut_y;
        uint8_t pad_0c[4];
    } SfPaneTexture;

    typedef struct SfPaneParticle
    {
        uint8_t pad_00[20];
        int32_t vel_y;
        uint8_t pad_18[14];
        int16_t next;
        uint8_t pad_28[60];
        int16_t spin;
        uint8_t pad_66[2];
    } SfPaneParticle;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern SfLevelModelRecord20 *gameObjectsModelInfo;
    extern int32_t gPlayerOffset;
#ifdef SF_PS1_MATCHING
    extern SfPaneParticle sfPanePool[] __asm__("SfParticlePool");
#define SF_PANE_POOL sfPanePool
#else
    extern uint8_t *SfHostParticlePool(void);
#define SF_PANE_POOL ((SfPaneParticle *)(void *)SfHostParticlePool())
#endif
    extern int16_t SfParticleActiveCount;
    extern int16_t SfParticleDefaultFloor;
    extern int32_t gParticleSmokeSize;
    extern int16_t SfHalf_80116750;
    extern int16_t SfHalf_80116754;
    extern int16_t SfHalf_80116758;
    extern int16_t SfHalf_8011675C;
    extern int16_t SfHalf_80116760;
    extern int16_t SfHalf_80116764;
    extern int16_t SfHalf_80116768;
    extern int16_t SfHalf_8011676C;
    extern int16_t SfHalf_80116770;
    extern int16_t SfHalf_80116774;
    extern int rand(void);
    extern int32_t iegsDisplay_800CF5AC(int32_t texture, void *out);
    extern int32_t ParticleFindFloor(int32_t y);
    extern int32_t sub_80052448(int32_t extent);
    extern void sub_800520B0(void *particle, void *pos, void *edge, void *center, int32_t plane, int32_t textured);
    extern void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, int32_t *size);
    extern void ParticleInitEmitterMask(const int32_t *origin, const int32_t *mask);
    extern void ParticleInitAngle(int32_t x, int32_t y, int32_t z);
    extern void ParticleInitLifeColor(uint32_t life, uint32_t color);
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags);
    extern void ParticleStart(uint8_t *group, int32_t count);
#define SF_PANE_FIXED(id) ((id) != 666 && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 49)
    SfPaneVec center;
    SfPaneVec size;
    SfPaneVec push = { 0, 0, 0, 0 };
    SfPaneVec delta;
    SfPaneTexture tex;
    SfPaneVec pos;
    SfPaneVec edge;
    int32_t plane;
    int32_t rows;
    int32_t cols;
    int32_t textured = 0;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t spin;
    int32_t dx, dy, dz;
    int32_t floor;
    uint8_t *g;
    uint8_t *dust;
    SfPaneParticle *p;
    int32_t i;
    int32_t n;
    int32_t r;
    int32_t s;
    int32_t s2;
    uint8_t *frame;
    int32_t id;
    int32_t flag;
    int32_t count;
    uint8_t *model;

    id = *(int16_t *)(obj + 2);
    flag = 0;
    if (obj != 0) {
        model = *(uint8_t **)(*(uint8_t **)(obj + 8) + 16);
        if ((*(uint32_t *)(model + 40) & 0x4000000) && iegsDisplay_800CF5AC(*(int32_t *)(model + 32), &tex) == 0) {
            SfHalf_80116758 = tex.x;
            SfHalf_8011675C = tex.y;
            SfHalf_80116760 = tex.w - 1;
            SfHalf_80116764 = tex.h - 1;
            SfHalf_80116750 = GetTPage(1, 1, tex.x, tex.y);
            textured = 0x8000;
            SfHalf_80116754 = (tex.clut_y << 6) | ((tex.clut_x >> 4) & 0x3F);
        }
    }
    dx = abs(max[0] - min[0]);
    dy = max[1] - min[1];
    if (SF_PANE_FIXED(id)) {
        floor = dy > 0 ? min[1] : max[1];
    } else {
        floor = dy > 0 ? min[1] : max[1];
        if (shooter == gPlayerOffset && SfParticleDefaultFloor < floor - 32)
            flag = 16;
        floor = ParticleFindFloor(floor);
    }
    dz = abs(max[2] - min[2]);
    size.x = sub_80052448(dx);
    size.y = sub_80052448(dy);
    size.z = sub_80052448(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    if (shooter >= 0) {
        frame = *(uint8_t **)((uint8_t *)&gameObjectsInfo[shooter] + 52);
        pos.x = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(frame + 8) + 12) + 20);
        pos.y = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(frame + 8) + 12) + 24);
        pos.z = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(frame + 8) + 12) + 28);
        pos.y = -pos.y;
        delta.x = pos.x - center.x;
        delta.y = pos.y - center.y;
        delta.z = pos.z - center.z;
    } else {
        delta = *(SfPaneVec *)dir;
    }
    if (dz < dx) {
        plane = 3;
        if (!SF_PANE_FIXED(id))
            push.z = delta.z > 0 ? -0x4000 : 0x4000;
        if (textured) {
            SfHalf_80116768 = min[0];
            SfHalf_8011676C = min[1];
            SfHalf_80116770 = dx;
            SfHalf_80116774 = dy;
        }
    } else {
        plane = 6;
        if (!SF_PANE_FIXED(id))
            push.x = delta.x > 0 ? -0x4000 : 0x4000;
        if (textured) {
            SfHalf_80116768 = min[2];
            SfHalf_8011676C = min[1];
            SfHalf_80116770 = dz;
            SfHalf_80116774 = dy;
        }
    }
    rows = (rand() & 1) + 2;
    cols = rows - (rand() & 1);
    if (cols < 2)
        cols = 1;
    ParticleInitEmitterXZPlane(min, max, &size.x);
    ParticleInitAngle(1365, 0, 0);
    if (textured == 0)
        ParticleInitLifeColor(1, 0xEF9F9F);
    else
        ParticleInitLifeColor(1, 0x3F3F3F);
    gParticleSmokeSize = textured | 0x202;
    ParticleInitDirection((const SfVector3 *)&push, 511, 0);
    count = (rows + cols) * 2;
    g = ParticlePoolAllocate(count, 0);
    if (g != 0) {
        g[35] = 16;
        *(int16_t *)(g + 26) = -10518;
        *(int32_t *)(g + 44) = 3;
        *(int16_t *)(g + 28) = floor;
        *(int32_t *)(g + 48) = 1;
        ParticleStart(g, count);
        g[38] = flag;
    }
    if (SfParticleActiveCount + 12 < 120) {
        ParticleInitEmitterMask(&center.x, &size.x);
        ParticleInitAngle(512, 3, 31);
        gParticleSmokeSize = 642;
        ParticleInitDirection((const SfVector3 *)&push, 0, 0);
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust[35] = size.y >> 3;
            *(int16_t *)(dust + 26) = -10646;
            *(int16_t *)(dust + 28) = floor;
            *(int32_t *)(dust + 44) = 9;
            *(int32_t *)(dust + 48) = 0;
            ParticleStart(dust, 6);
            dust[38] = flag;
        }
        dust = ParticlePoolAllocate(6, 0);
        if (dust != 0) {
            dust[35] = size.y >> 3;
            *(int16_t *)(dust + 26) = -10262;
            *(int16_t *)(dust + 28) = floor;
            *(int32_t *)(dust + 44) = 9;
            *(int32_t *)(dust + 48) = 0;
            ParticleStart(dust, 6);
            dust[38] = flag;
        }
    }
    if (g != 0 && (i = *(int16_t *)(g + 30)) >= 0) {
        g[37] = plane;
        spin = (rand() & 0x3F) - 31;
        stepY = (max[1] - min[1]) / rows;
        pos.y = min[1];
        for (n = 0; n < rows; n++) {
            p = &SF_PANE_POOL[i];
            r = (rand() & 7) + 7;
            pos.x = min[0];
            pos.z = min[2];
            edge.x = 0;
            edge.z = 0;
            edge.y = r * stepY >> 4;
            sub_800520B0(p, &pos, &edge, &center, plane, textured);
            p->vel_y = ((rand() & 0xF) + 1) << 11;
            s = spin >> (r & 1);
            p->spin = s;
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
            p = &SF_PANE_POOL[i];
            pos.x = max[0];
            pos.z = max[2];
            sub_800520B0(p, &pos, &edge, &center, plane, textured);
            pos.y += stepY;
            p->spin = s;
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
        }
        stepX = (max[0] - min[0]) / cols;
        stepZ = (max[2] - min[2]) / cols;
        pos.x = min[0];
        pos.z = min[2];
        for (n = 0; n < cols; n++) {
            p = &SF_PANE_POOL[i];
            pos.y = min[1];
            r = (rand() & 7) + 7;
            edge.y = 0;
            edge.x = r * stepX >> 4;
            edge.z = r * stepZ >> 4;
            sub_800520B0(p, &pos, &edge, &center, plane, textured);
            p->vel_y = ((rand() & 0xF) + 1) << 11;
            s2 = spin >> (r & 1);
            p->spin = s2;
            pos.y = max[1];
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
            p = &SF_PANE_POOL[i];
            sub_800520B0(p, &pos, &edge, &center, plane, textured);
            pos.x += stepX;
            pos.z += stepZ;
            p->spin = s2;
            i = SF_PANE_POOL[i].next;
            if (i < 0)
                return g;
        }
    }
    return g;
#undef SF_PANE_FIXED
#undef SF_PANE_POOL
}

/* 0x800C1CE0: SetSoundPan (prototype MAP name). Sets or ramps the pan of a sound-table entry: immediately for keyed voices through SsUtSetDetVVol, or as a timed sound event (GetPanChange/NewSoundEvent). Takes int16 sound/pan/duration/mode as retail does (shared header updated). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SetSoundPan(int32_t block_arg, int16_t snd_arg, int16_t pan_arg, int16_t dir_arg, int16_t time_arg)
{
#ifdef SF_PS1_MATCHING
#define SF_SSP_ABS(x) __builtin_abs(x)
#else
#define SF_SSP_ABS(x) abs(x)
#endif
    typedef struct SfPanEntry {
        uint16_t flags;
        uint8_t vab;
        uint8_t kind;
        uint8_t pad_04;
        uint8_t prog;
        uint8_t pad_06[3];
        uint8_t vol;
        int16_t pan;
        uint8_t pad_0c[2];
        uint16_t def_pan;
        int8_t voices;
        uint8_t pad_11;
        uint8_t mode;
        uint8_t pad_13;
        int32_t voice_field;
    } SfPanEntry;
    typedef struct SfPanEvent {
        uint8_t pad_00[8];
        int16_t count;
        int16_t step;
        int16_t reload;
        int16_t counted;
        int16_t value;
        int16_t delta;
    } SfPanEvent;
    typedef struct SfPanBlock { uint8_t pad_00[4]; SfPanEntry *sounds; uint8_t pad_08[4]; uint8_t count; } SfPanBlock;
    extern int16_t GetPanChange(int16_t dir, int16_t from, int16_t to);
    SfPanEntry *sounds;
    SfPanEvent *ev;
    int16_t left, right;
    int16_t vl, vr;
    int16_t i;
    int16_t change;
    int16_t voice;
    int16_t snd = (int16_t)snd_arg;
    int32_t type;
    if (snd != -1 && ((SfPanBlock *)(uintptr_t)block_arg)->count - 1 >= snd) {
        sounds = ((SfPanBlock *)(uintptr_t)block_arg)->sounds;
        if ((int16_t)pan_arg == -1)
            pan_arg = sounds[snd].def_pan;
        type = sounds[snd].flags & 0x1F;
        if (type == 11) {
            for (i = 0; i < sounds[snd].prog; i++) {
                if (sounds[i + snd + 1].voices == -1)
                    SetSoundPan(block_arg, snd_arg + (int16_t)(i + 1), (int16_t)pan_arg, 1, 0);
            }
        } else {
            switch (type) {
            case 0:
            case 14:
                sounds[(int16_t)snd_arg].pan = pan_arg;
                break;
            case 1:
                if (sounds[snd].voices == -1) {
                    sounds[snd].pan = pan_arg;
                    return;
                }
                if ((int16_t)time_arg == 0) {
                    sounds[snd].pan = pan_arg;
                    sub_800C34C0(sounds[snd].vol, (int16_t)pan_arg, &left, &right, sounds[snd].mode);
                    for (i = 0; i < sounds[snd].voices; i++) {
                        voice = (int16_t)GetVoiceFromField(sounds[snd].voice_field, i);
                        GetVoiceVolume(gVabBlock[sounds[snd].vab], sounds[snd].prog, i, left, right, &vl, &vr);
                        SsUtSetDetVVol(voice, vl, vr);
                    }
                } else {
                    change = GetPanChange((int16_t)dir_arg, sounds[snd].pan, (int16_t)pan_arg);
                    if (change != 0) {
                        ev = (SfPanEvent *)(void *)NewSoundEvent(3, block_arg, snd);
                        if (SF_SSP_ABS(change) < (int16_t)time_arg) {
                            ev->step = dir_arg;
                            ev->count = SF_SSP_ABS((int16_t)time_arg / change);
                            ev->counted = 1;
                            ev->reload = ev->count;
                        } else {
                            ev->step = change / (int16_t)time_arg;
                            ev->counted = 0;
                        }
                        ev->value = pan_arg;
                        ev->delta = -change;
                    }
                }
                break;
            case 2:
                if (sounds[snd].kind != 99 && (int16_t)pan_arg != sounds[snd].pan) {
                    change = GetPanChange((int16_t)dir_arg, sounds[snd].pan, (int16_t)pan_arg);
                    ev = (SfPanEvent *)(void *)NewSoundEvent(2, block_arg, snd);
                    if ((int16_t)time_arg > SF_SSP_ABS(change)) {
                        ev->step = dir_arg;
                        ev->count = SF_SSP_ABS((int16_t)time_arg / change);
                        ev->counted = 1;
                        ev->reload = ev->count;
                    } else if ((int16_t)time_arg != 0) {
                        ev->step = change / (int16_t)time_arg;
                        ev->counted = 0;
                    }
                    ev->value = pan_arg;
                    ev->delta = -change;
                }
                break;
            }
        }
    }
#undef SF_SSP_ABS
}

/* 0x80079228: iCobjHandleCollisionBox_RegisterBox (prototype MAP name). Builds collision box `box` for a game object: flips the model bounds into world Y, projects the min/max extents onto the frame matrix axes with EGSMathFIXMul, writes the eight corner vertices and the six face normals (negated for the near face), stamps each face pad with the owner id (bits 4..13) and sets or clears bit 14 from the retail-only `solid` argument, then clears each face flag and adds the face to the owner with AddFaceToFaceList. The table names mCollisionBoxVertices, mCollisionBoxFaceFlags and mCollisionBoxFaces come from the SCUS-94362 demo MAP (sha256 a53e94afceadd6550cbad22605889bcebd757f0d6cddb5997599d3535799853c), aligned by role; their retail addresses differ. The owner and bit helpers (SfCobjBoxSetOwner, SfCobjBitSet, SfCobjBitClear in main_b.h) are inlined as retail does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t iCobjHandleCollisionBox_RegisterBox(uint8_t *gobj_view, uint8_t *owner, int32_t box, uint8_t solid)
{
    typedef struct SfRbVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfRbVec;
    typedef struct SfRbSVec {
        int16_t x;
        int16_t y;
        int16_t z;
        uint16_t pad;
    } SfRbSVec;
    typedef struct SfRbMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfRbMatrix;
    typedef struct SfRbBounds {
        SfRbVec min;
        SfRbVec max;
    } SfRbBounds;
    typedef struct SfRbAnim {
        uint8_t pad00[12];
        SfRbMatrix *frame;
        SfRbBounds *model;
    } SfRbAnim;
    typedef struct SfRbGobj {
        int16_t pad00;
        int16_t id;
        int32_t pad04;
        SfRbAnim *anim;
    } SfRbGobj;
    typedef struct SfRbFace {
        uint8_t head[20];
        SfRbSVec normal;
        uint8_t tail[16];
    } SfRbFace;
#define SF_RB_PUT3(v, ax, ay, az) (v)->x = (ax), (v)->y = (ay), (v)->z = (az)
#define SF_RB_ADD3(v, d) (v)->x += (d)->x, (v)->y += (d)->y, (v)->z += (d)->z
    extern SfRbSVec mCollisionBoxVertices[][2][2][2];
    extern uint8_t mCollisionBoxFaceFlags[][3][2];
    extern SfRbFace mCollisionBoxFaces[][3][2];
    extern int32_t AddFaceToFaceList(uint32_t object, uint32_t node);
    SfRbGobj *gobj = (SfRbGobj *)gobj_view;
    SfRbBounds bounds;
    SfRbMatrix m;
    SfRbVec axis[3];
    SfRbVec min_proj[3];
    SfRbVec max_proj[3];
    SfRbVec corner;
    SfRbVec delta[3];
    SfRbVec *axis_ptr[3];
    int32_t t;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t a;
    int32_t s;

    bounds = *gobj->anim->model;
    t = bounds.min.y;
    bounds.min.y = bounds.max.y;
    bounds.max.y = t;
    bounds.min.y = -bounds.min.y;
    bounds.max.y = -bounds.max.y;
    m.m[0][0] = gobj->anim->frame->m[0][0];
    m.m[0][1] = -gobj->anim->frame->m[0][1];
    m.m[0][2] = gobj->anim->frame->m[0][2];
    m.m[1][0] = -gobj->anim->frame->m[1][0];
    m.m[1][1] = gobj->anim->frame->m[1][1];
    m.m[1][2] = -gobj->anim->frame->m[1][2];
    m.m[2][0] = gobj->anim->frame->m[2][0];
    m.m[2][1] = -gobj->anim->frame->m[2][1];
    m.m[2][2] = gobj->anim->frame->m[2][2];
    m.t[0] = gobj->anim->frame->t[0];
    m.t[1] = -gobj->anim->frame->t[1];
    m.t[2] = gobj->anim->frame->t[2];
    axis[0].x = m.m[0][0];
    axis[0].y = m.m[1][0];
    axis[0].z = m.m[2][0];
    axis[1].x = m.m[0][1];
    axis[1].y = m.m[1][1];
    axis[1].z = m.m[2][1];
    axis[2].x = m.m[0][2];
    axis[2].y = m.m[1][2];
    axis[2].z = m.m[2][2];
    min_proj[0].x = EGSMathFIXMul(axis[0].x, bounds.min.x);
    min_proj[0].y = EGSMathFIXMul(axis[0].y, bounds.min.x);
    min_proj[0].z = EGSMathFIXMul(axis[0].z, bounds.min.x);
    min_proj[1].x = EGSMathFIXMul(axis[1].x, bounds.min.y);
    min_proj[1].y = EGSMathFIXMul(axis[1].y, bounds.min.y);
    min_proj[1].z = EGSMathFIXMul(axis[1].z, bounds.min.y);
    min_proj[2].x = EGSMathFIXMul(axis[2].x, bounds.min.z);
    min_proj[2].y = EGSMathFIXMul(axis[2].y, bounds.min.z);
    min_proj[2].z = EGSMathFIXMul(axis[2].z, bounds.min.z);
    max_proj[0].x = EGSMathFIXMul(axis[0].x, bounds.max.x);
    max_proj[0].y = EGSMathFIXMul(axis[0].y, bounds.max.x);
    max_proj[0].z = EGSMathFIXMul(axis[0].z, bounds.max.x);
    max_proj[1].x = EGSMathFIXMul(axis[1].x, bounds.max.y);
    max_proj[1].y = EGSMathFIXMul(axis[1].y, bounds.max.y);
    max_proj[1].z = EGSMathFIXMul(axis[1].z, bounds.max.y);
    max_proj[2].x = EGSMathFIXMul(axis[2].x, bounds.max.z);
    max_proj[2].y = EGSMathFIXMul(axis[2].y, bounds.max.z);
    max_proj[2].z = EGSMathFIXMul(axis[2].z, bounds.max.z);
    corner.x = m.t[0];
    corner.y = m.t[1];
    corner.z = m.t[2];
    corner.x += min_proj[0].x;
    corner.y += min_proj[0].y;
    corner.z += min_proj[0].z;
    corner.x += min_proj[1].x;
    corner.y += min_proj[1].y;
    corner.z += min_proj[1].z;
    corner.x += min_proj[2].x;
    corner.y += min_proj[2].y;
    corner.z += min_proj[2].z;
    delta[0].x = max_proj[0].x - min_proj[0].x;
    delta[0].y = max_proj[0].y - min_proj[0].y;
    delta[0].z = max_proj[0].z - min_proj[0].z;
    delta[1].x = max_proj[1].x - min_proj[1].x;
    delta[1].y = max_proj[1].y - min_proj[1].y;
    delta[1].z = max_proj[1].z - min_proj[1].z;
    delta[2].x = max_proj[2].x - min_proj[2].x;
    delta[2].y = max_proj[2].y - min_proj[2].y;
    delta[2].z = max_proj[2].z - min_proj[2].z;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                SF_RB_PUT3(&mCollisionBoxVertices[box][i][j][k], corner.x, corner.y, corner.z);
                if (i == 1) {
                    SF_RB_ADD3(&mCollisionBoxVertices[box][i][j][k], &delta[0]);
                }
                if (j == 1) {
                    SF_RB_ADD3(&mCollisionBoxVertices[box][i][j][k], &delta[1]);
                }
                if (k == 1) {
                    SF_RB_ADD3(&mCollisionBoxVertices[box][i][j][k], &delta[2]);
                }
            }
        }
    }
    axis_ptr[0] = &axis[0];
    axis_ptr[1] = &axis[1];
    axis_ptr[2] = &axis[2];
    for (a = 0; a < 3; a++) {
        for (s = 0; s < 2; s++) {
            if (s == 0) {
                SF_RB_PUT3(&mCollisionBoxFaces[box][a][0].normal, -axis_ptr[a]->x, -axis_ptr[a]->y, -axis_ptr[a]->z);
            } else {
                SF_RB_PUT3(&mCollisionBoxFaces[box][a][s].normal, axis_ptr[a]->x, axis_ptr[a]->y, axis_ptr[a]->z);
            }
            mCollisionBoxFaces[box][a][s].normal.pad = 0;
            SfCobjBoxSetOwner(&mCollisionBoxFaces[box][a][s].normal.pad, gobj->id + 1);
            if (solid) {
                SfCobjBitSet(&mCollisionBoxFaces[box][a][s].normal.pad, 14);
            } else {
                SfCobjBitClear(&mCollisionBoxFaces[box][a][s].normal.pad, 14);
            }
        }
    }
    for (a = 0; a < 3; a++) {
        for (s = 0; s < 2; s++) {
            mCollisionBoxFaceFlags[box][a][s] = 0;
            AddFaceToFaceList((uint32_t)(uintptr_t)owner, (uint32_t)(uintptr_t)&mCollisionBoxFaces[box][a][s]);
        }
    }
    return 1;
#undef SF_RB_PUT3
#undef SF_RB_ADD3
}

/* 0x800D3050: SortDamage (prototype MAP name). Walks the 60 damage polys and sorts each active one into the current ordering table through EGSDisplaySortDamage, passing bit 4 of the current level's flags. Uses the existing SfData_8013D560 (GsOT header view of gOtbl) and SfFlags_8012D69E (244-byte level rows) bindings. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SortDamage(int32_t buffer)
{
    typedef struct { uint16_t flags; uint8_t rest[242]; } SfSdLevel;
    typedef struct { uint32_t length; uint32_t org; uint8_t rest[12]; } SfSdOt;
    extern void EGSDisplaySortDamage(SfDamagePoly *poly, int32_t flag, uint32_t ot, uint8_t *verts);
    extern uint16_t SfHalf_8011644E;
#ifdef SF_PS1_MATCHING
    extern SfSdLevel sfSdLevels[] __asm__("SfFlags_8012D69E");
    extern SfSdOt sfSdOtbl[] __asm__("SfData_8013D560");
#define SF_SD_LEVELS sfSdLevels
#define SF_SD_OTBL sfSdOtbl
#else
#define SF_SD_LEVELS ((SfSdLevel *)(void *)SfFlags_8012D69E)
#define SF_SD_OTBL ((SfSdOt *)(void *)gOtbl)
#endif
    int32_t i;

    for (i = 0; i < 60; i++)
    {
        SfDamagePoly *poly = &gDamagePolys[i];
        if (poly->active_20 != 0)
            EGSDisplaySortDamage(poly, SF_SD_LEVELS[SfHalf_8011644E].flags & 0x10,
                                 SF_SD_OTBL[buffer].org, poly->unknown_28);
    }
#undef SF_SD_LEVELS
#undef SF_SD_OTBL
}
