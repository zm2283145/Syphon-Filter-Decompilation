/* SF1 unit: main_a_retail part 75 of 278 */
/* MovementGobjSetOrientation: retail 0x80047EC8, 172 bytes; prototype 0x80048A04 (SIPHON.MAP). */
int32_t MovementGobjSetOrientation(uint8_t * gobj, SfOffset4 * direction, int32_t roll)
{
    extern void EGSFrameSetOrientation(void *frame, int32_t mode, void *direction, int32_t roll);
    uint8_t *movement;
    if (gobj == 0)
        return 0;
    movement = *(uint8_t **)(gobj + 12);
    if (movement == 0) {
        EGSFrameSetOrientation(*(void **)(*(uint8_t **)(gobj + 8) + 12), 0, direction, roll);
    } else {
        EGSGeometryFIX_VectorGetAngleFromXZPlane(direction, (uint32_t *)(movement + 192));
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2((int32_t)direction->word[0], (int32_t)direction->word[2]);
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = roll;
    }
    return 1;
}


/* SF1 unit: main_a_retail part 61 of 278 */
/* MovementGobjLookAtGobj: retail 0x80047F74, 68 bytes; prototype 0x80048AB0 (SIPHON.MAP). */
int32_t MovementGobjLookAtGobj(void * gobj, uint8_t * target, int32_t speed)
{
    extern int32_t MovementGobjLookAtFrame(uint8_t *gobj, int32_t *frame, int32_t speed);
    if (gobj == 0 || target == 0)
        return 0;
    MovementGobjLookAtFrame((uint8_t *)gobj, *(int32_t **)(*(uint8_t **)(target + 8) + 12), speed);
    return 1;
}

/* MovementGobjLookAtAnim: retail 0x80047FB8, 60 bytes; prototype 0x80048AF4 (SIPHON.MAP). */
int32_t MovementGobjLookAtAnim(void * gobj, uint8_t * anim, int32_t speed)
{
    extern int32_t MovementGobjLookAtFrame(uint8_t *gobj, int32_t *frame, int32_t speed);
    if (gobj == 0 || anim == 0)
        return 0;
    MovementGobjLookAtFrame((uint8_t *)gobj, *(int32_t **)(anim + 12), speed);
    return 1;
}


/* SF1 unit: main_a_retail part 90 of 278 */
/* MovementGobjLookAtFrame: retail 0x80047FF4, 276 bytes; prototype 0x80048B30 (SIPHON.MAP). */
int32_t MovementGobjLookAtFrame(uint8_t * gobj, int32_t * frame, int32_t speed)
{
    SfOffset4 position;
    SfOffset4 target;
    SfOffset4 delta;
    uint8_t *movement;
    if (gobj == 0 || frame == 0)
        return 0;
    movement = *(uint8_t **)(gobj + 12);
    if (movement == 0) {
        EGSFrameLookAt(*(void **)(*(uint8_t **)(gobj + 8) + 12), frame, (void *)(uintptr_t)speed);
    } else {
    position = *(SfOffset4 *)movement;
    target.word[0] = frame[5];
    target.word[1] = frame[6];
    target.word[2] = frame[7];
    target.word[1] = (uint32_t)-(int32_t)target.word[1];
    delta.word[0] = target.word[0] - position.word[0];
    delta.word[1] = target.word[1] - position.word[1];
    delta.word[2] = target.word[2] - position.word[2];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&delta, (uint32_t *)(*(uint8_t **)(gobj + 12) + 192));
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2(delta.word[0], delta.word[2]);
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = speed;
    }
    return 1;
}


/* SF1 unit: main_a_retail part 88 of 278 */
/* MovementGobjLookAtPoint: retail 0x80048108, 264 bytes; prototype 0x80048C44 (SIPHON.MAP). */
int32_t MovementGobjLookAtPoint(uint8_t * gobj, int32_t * point, int32_t speed)
{
    SfOffset4 position;
    SfOffset4 delta;
    uint8_t *movement;
    if (gobj == 0)
        return 0;
    movement = *(uint8_t **)(gobj + 12);
    if (movement == 0) {
        EGSFrameLookAtPoint(*(void **)(*(uint8_t **)(gobj + 8) + 12), (void *)0, point, (void *)(uintptr_t)speed);
    } else {
    position = *(SfOffset4 *)movement;
    delta.word[0] = point[0] - position.word[0];
    delta.word[1] = point[1] - position.word[1];
    delta.word[2] = point[2] - position.word[2];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&delta, (uint32_t *)(*(uint8_t **)(gobj + 12) + 192));
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2(delta.word[0], delta.word[2]);
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = speed;
    }
    return 1;
}


/* SF1 unit: main_a_retail part 30 of 278 */
/* MovementGobjGetPosition: retail 0x80048210, 168 bytes; prototype 0x80048D4C (SIPHON.MAP). */
int32_t MovementGobjGetPosition(const void * gobj_view, int32_t * out)
{
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    typedef struct Frame { uint8_t opaque_00[12]; Matrix *matrix; } Frame;
    typedef struct Gobj { uint8_t opaque_00[8]; Frame *frame; SfOffset4 *position; } Gobj;
    const Gobj *gobj = (const Gobj *)gobj_view;
    if (gobj == 0)
        return 0;
    if (gobj->position == 0) {
        out[0] = gobj->frame->matrix->x;
        out[1] = gobj->frame->matrix->y;
        out[2] = gobj->frame->matrix->z;
        out[1] = -out[1];
    } else {
        *(SfOffset4 *)out = *gobj->position;
    }
    return 1;
}


/* SF1 unit: upstream_named_reuse part 8 of 30 */
sint32 MovementBasicInfoReset(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800482B8u, "SCUS_942.40");
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    _DWORD *a2_view = SF_DRAFT_PTR(_DWORD, a2);
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int result;

    if (a2_view)
    {
        v4 = a2_view[1];
        v5 = a2_view[2];
        v6 = a2_view[3];
        *a1_view = *a2_view;
        a1_view[1] = v4;
        a1_view[2] = v5;
        a1_view[3] = v6;
        v7 = a2_view[1];
        v8 = a2_view[2];
        v9 = a2_view[3];
        a1_view[16] = *a2_view;
        a1_view[17] = v7;
        a1_view[18] = v8;
        a1_view[19] = v9;
    }
    result = 1;
    a1_view[4] = 0;
    a1_view[5] = 0;
    a1_view[6] = 0;
    a1_view[8] = 0;
    a1_view[9] = 0;
    a1_view[10] = 0;
    a1_view[12] = 0;
    a1_view[13] = 0;
    a1_view[14] = 0;
    a1_view[20] = 0;
    a1_view[21] = 0;
    a1_view[22] = 0;
    a1_view[24] = 0;
    a1_view[25] = 0;
    a1_view[26] = 0;
    a1_view[28] = 0;
    a1_view[29] = 0;
    a1_view[30] = 0;
    return result;
}


/* SF1 unit: main_a_retail part 28 of 278 */
/* MovementBasicInfoUpdate: retail 0x80048354, 204 bytes; prototype 0x80048E90 (SIPHON.MAP). */
uint32_t MovementBasicInfoUpdate(uint32_t * movement, const SfOffset4 * position)
{
    *(SfOffset4 *)(movement + 16) = *position;
    movement[20] = movement[16] - movement[0];
    movement[21] = movement[17] - movement[1];
    movement[22] = movement[18] - movement[2];
    movement[20] <<= 12;
    movement[21] <<= 12;
    movement[22] <<= 12;
    *(SfOffset4 *)(movement + 24) = *(const SfOffset4 *)(movement + 20);
    movement[28] = movement[24] - movement[8];
    movement[29] = movement[25] - movement[9];
    movement[30] = movement[26] - movement[10];
    return 1;
}


/* SF1 unit: upstream_named_reuse part 26 of 30 */
sint32 MovementGobjUpdateMovement(sint32 a1, uint32 a2, uint32 a3)
{
    FUNCTION_MARKER(0x80049690u, "SCUS_942.40");
    uint32 *v3;
    uint32 v5;
    uint32 v6;
    uint32 v7;
    uint32 v8;
    uint32 v9;
    uint32 v10;
    uint32 v11;
    uint32 v12;
    uint32 v13;
    uint32 v14;
    uint32 v15;
    uint32 v16;
    uint32 v17;
    uint32 v18;
    uint32 v19;
    uint32 v20;
    uint32 v21;
    uint32 v22;
    v3 = SF_DRAFT_PTR(uint32, SF_UPSTREAM_R32((uint32)a1 + 12u));
    if ((uint8)a2)
    {
        v3[20] += v3[24];
        v5 = v3[21];
        v6 = v3[25];
        v7 = v3[22];
        v8 = v3[26];
        v3[21] = v5 + v6;
        v9 = v3[20];
        v10 = v3[28];
        v3[22] = v7 + v8;
        v11 = v3[21];
        v12 = v3[29];
        v3[20] = v9 + v10;
        v13 = v3[22] + v3[30];
        v3[21] = v11 + v12;
        v3[22] = v13;
    }
    if ((uint8)a3)
    {
        v3[52] += v3[56];
        v14 = v3[53];
        v15 = v3[57];
        v16 = v3[54];
        v17 = v3[58];
        v3[53] = v14 + v15;
        v18 = v3[52];
        v19 = v3[60];
        v3[54] = v16 + v17;
        v20 = v3[53];
        v21 = v3[61];
        v3[52] = v18 + v19;
        v22 = v3[54] + v3[62];
        v3[53] = v20 + v21;
        v3[54] = v22;
    }
    return 1;
}

sint32 MovementBasicInfoUpdateCurrent(uint32 a1)
{
    FUNCTION_MARKER(0x80048420u, "SCUS_942.40");
    typedef struct { uint32 words[4]; } FourWords;
    FourWords *record = SF_DRAFT_PTR(FourWords, a1);
    record[0] = record[4];
    record[1] = record[5];
    record[2] = record[6];
    record[3] = record[7];
    return 1;
}


/* SF1 unit: main_a_retail part 38 of 278 */
/* MovementGobjTranslationInfoReset: retail 0x800484A8, 64 bytes; prototype 0x80048FE4 (SIPHON.MAP). */
int32_t MovementGobjTranslationInfoReset(const void * gobj_view, uint32_t passthrough)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoReset(movement, passthrough);
    return 1;
}

/* MovementGobjRotationInfoReset: retail 0x800484E8, 64 bytes; prototype 0x80049024 (SIPHON.MAP). */
int32_t MovementGobjRotationInfoReset(const void * gobj_view, uint32_t passthrough)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoReset(movement + 128, passthrough);
    return 1;
}

/* MovementGobjTranslationInfoUpdateCurrent: retail 0x80048528, 64 bytes; prototype 0x80049064 (SIPHON.MAP). */
int32_t MovementGobjTranslationInfoUpdateCurrent(const void * gobj_view)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdateCurrent(movement);
    return 1;
}


/* SF1 unit: main_a_retail part 40 of 278 */
/* MovementGobjRotationInfoUpdateCurrent: retail 0x80048568, 64 bytes; prototype 0x800490A4 (SIPHON.MAP). */
int32_t MovementGobjRotationInfoUpdateCurrent(const void * gobj_view)
{
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdateCurrent(movement + 128);
    return 1;
}

/* MovementGobjTranslationInfoUpdate: retail 0x800485A8, 64 bytes; prototype 0x800490E4 (SIPHON.MAP). */
int32_t MovementGobjTranslationInfoUpdate(const void * gobj_view, const SfOffset4 * position)
{
    extern uint32_t MovementBasicInfoUpdate(uint32_t *movement, const SfOffset4 *position);
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdate((uint32_t *)(uintptr_t)(movement + 0), position);
    return 1;
}

/* MovementGobjRotationInfoUpdate: retail 0x800485E8, 64 bytes; prototype 0x80049124 (SIPHON.MAP). */
int32_t MovementGobjRotationInfoUpdate(const void * gobj_view, const SfOffset4 * position)
{
    extern uint32_t MovementBasicInfoUpdate(uint32_t *movement, const SfOffset4 *position);
    uint32_t movement;
    if (gobj_view == 0 || (movement = ((const uint32_t *)gobj_view)[3]) == 0)
        return 0;
    MovementBasicInfoUpdate((uint32_t *)(uintptr_t)(movement + 128), position);
    return 1;
}


/* SF1 unit: main_a_retail part 243 of 278 */
/* MovementGobjReset: retail 0x80048628, 604 bytes; prototype 0x80049164 (SIPHON.MAP). */
void MovementGobjReset(uint8_t *gobj, void *reset_view)
{
    typedef struct { uint32_t type; void *a; void *b; void *c; } SfMoveReset;
    extern void EGSFrameSetOrientation(void *frame, int32_t mode, void *direction, int32_t roll);

    extern void iMovementGobjUpdateExtendedBodyInfo(uint8_t *gobj);
    SfMoveReset *reset = (SfMoveReset *)reset_view;
    uint8_t *move;
    uint8_t *frame;
    int32_t pos[4];
    int32_t ang[4];
    int16_t mat[16];

    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0)
        return;
    move = *(uint8_t **)(gobj + 12);
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    switch (reset->type) {
    case 0:
        if (reset->a != 0)
            EGSFrameSetMatrix((SfFrame *)frame, 0, reset->a);
        break;
    case 1:
        if (reset->a != 0)
            EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)reset->a);
        if (reset->b != 0)
            EGSFrameSetRotationMatrix((SfFrame *)frame, 0, reset->b);
        break;
    case 2:
        if (reset->a != 0)
            EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)reset->a);
        if (reset->b != 0)
            EGSFrameSetRotationYXZ(frame, 0, reset->b);
        break;
    case 3:
        if (reset->a != 0)
            EGSFrameSetPosition((SfFrame *)frame, 0, (const SfVector3 *)reset->a);
        if (reset->b != 0)
            EGSFrameSetOrientation(frame, 0, reset->b, (int32_t)(uintptr_t)reset->c);
        break;
    }
    if (*(uint8_t **)(frame + 32) != 0)
        EGSFrameUpdateHierarchy(frame);
    pos[0] = *(int32_t *)(frame + 20);
    pos[1] = *(int32_t *)(frame + 24);
    pos[2] = *(int32_t *)(frame + 28);
    pos[1] = -pos[1];
    MovementBasicInfoReset((uint32_t)(uintptr_t)move, (uint32_t)(uintptr_t)pos);
    mat[0] = ((int16_t *)frame)[0];
    mat[1] = (int16_t)-((int16_t *)frame)[1];
    mat[2] = ((int16_t *)frame)[2];
    mat[3] = (int16_t)-((int16_t *)frame)[3];
    mat[4] = ((int16_t *)frame)[4];
    mat[5] = (int16_t)-((int16_t *)frame)[5];
    mat[6] = ((int16_t *)frame)[6];
    mat[7] = (int16_t)-((int16_t *)frame)[7];
    mat[8] = ((int16_t *)frame)[8];
    EGSGeometry_RotationMatrixToAngleYXZ(mat, ang);
    MovementBasicInfoReset((uint32_t)(uintptr_t)(move + 128), (uint32_t)(uintptr_t)ang);
    move[256] = 0;
    iMovementGobjUpdateExtendedBodyInfo(gobj);
    move[264] = 0;
    *(int32_t *)(move + 404) = 0;
    *(int32_t *)(move + 320) = 0;
    *(int32_t *)(move + 324) = 0;
    *(int32_t *)(move + 328) = 0;
    *(int32_t *)(move + 336) = 0;
    *(int32_t *)(move + 340) = 4096;
    *(int32_t *)(move + 344) = 0;
    *(uint32_t *)(move + 300) = 0x80000001;
}


/* SF1 unit: main_a_retail part 227 of 278 */
/* MovementGobjInit: retail 0x80048884, 360 bytes; prototype 0x800493C0 (SIPHON.MAP). */
int32_t MovementGobjInit(uint8_t * gobj, void * matrix, void * rotation, void * position, uint8_t add)
{
    typedef struct { int32_t type; void *a; void *b; } SfMovementReset;
    extern void MovementAddGobj(uint8_t *gobj);
    extern void MovementGobjReset(uint8_t *gobj, void *reset);
    uint8_t **slot;
    SfMovementReset reset;
    if (gobj == 0)
        return 0;
    slot = (uint8_t **)(gobj + 12);
    if (*slot == 0) {
        uint8_t *info = (uint8_t *)EGSMemMalloc(424);
        *slot = info;
        if (info == 0)
            return 0;
    }
    PhysicsGobjBasicInit((const SfPhysicsGobj *)gobj, 0xffffffffu, 0);
    (*slot)[265] = 0;
    (*slot)[352] = 0;
    (*slot)[353] = 0;
    {
        int32_t *path = (int32_t *)(*slot + 356);
        path[0] = 0;
        path[1] = 0;
        path[2] = 0;
        path[3] = 0;
        path[4] = 0;
        path[5] = 0;
        path[7] = 0;
        path[8] = 0;
        path[9] = 0;
        path[10] = 0;
    }
    *(int32_t *)(*slot + 408) = 0;
    *(int32_t *)(*slot + 412) = 0;
    *(int32_t *)(*slot + 416) = 0;
    *(int32_t *)(*slot + 420) = 0;
    if (add == 1)
        MovementAddGobj(gobj);
    if (matrix != 0) {
        reset.type = 0;
        reset.a = matrix;
        MovementGobjReset(gobj, &reset);
    } else {
        reset.type = 2;
        reset.a = rotation;
        reset.b = position;
        MovementGobjReset(gobj, &reset);
    }
    return 1;
}


/* SF1 unit: main_a_retail part 4 of 278 */
/* SYSMovementInit: retail 0x800489EC, 12 bytes; prototype 0x8004954C (SIPHON.MAP). */
void SYSMovementInit(void)
{
    extern uint8_t *SfMovementInitWord;
    SfMovementInitWord = 0;
}


/* SF1 unit: demo_map_matches part 186 of 270 */
/* 0x800489F8: MovementAddGobj (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Adds a game object to the movement list headed by SfMovementInitWord: rejects a null object or one without a movement block (+12), starts the list when it is empty, otherwise returns 0 if the object is already linked (walking the next pointers at movement block +420) and pushes it on the head. Returns 1 when added. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementAddGobj(uint8_t *gobj)
{
    extern uint8_t *SfMovementInitWord;
    uint8_t *walk;
    uint8_t *old;
    uint8_t *move;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0)
        return 0;
    if (SfMovementInitWord == 0) {
        SfMovementInitWord = gobj;
    } else {
        for (walk = SfMovementInitWord; walk != 0; walk = *(uint8_t **)(*(uint8_t **)(walk + 12) + 420)) {
            if (walk == gobj)
                return 0;
        }
        move = *(uint8_t **)(gobj + 12);
        old = SfMovementInitWord;
        SfMovementInitWord = gobj;
        *(uint8_t **)(move + 420) = old;
    }
    return 1;
}
#endif


/* SF1 unit: main_a_retail part 204 of 278 */
/* MovementRemoveGobj: retail 0x80048A70, 156 bytes; prototype 0x800495D0 (SIPHON.MAP). */
int32_t MovementRemoveGobj(uint8_t *gobj)
{
    extern uint8_t *SfMovementInitWord;
    uint8_t *walk;
    uint8_t *prev;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0)
        return 0;
    walk = SfMovementInitWord;
    prev = 0;
    while (walk != gobj) {
        if (walk == 0)
            break;
        prev = walk;
        walk = *(uint8_t **)(*(uint8_t **)(walk + 12) + 420);
    }
    if (walk == 0)
        return 0;
    if (prev == 0)
        SfMovementInitWord = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 420);
    else
        *(uint8_t **)(*(uint8_t **)(prev + 12) + 420) = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 420);
    return 1;
}


/* SF1 unit: demo_map_matches part 212 of 270 */
/* Retail 0x80048B0C, 588 bytes. Computes character lower and upper heights
 * from fifteen bone frames when the animation and movement state permit it.
 * Retail excludes bones 10 and 4 in addition to the prototype's upper-height
 * exclusions. The fallback copies the complete four-word movement position.
 * The counterpart is the unnamed helper at prototype 0x8004966C in movement.c.
 * Local record fields are authored minimum access views with unknown full
 * allocation extents. Reconstructed from US retail with MrSapps/UnfilteredSyphon
 * (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementUpdateBodyHeights(void *argument)
{
    typedef struct SfHeightFrame { uint8_t pad00[20]; int32_t x, y, z; } SfHeightFrame;
    typedef struct SfHeightModel { uint8_t pad00[40]; uint32_t flags; } SfHeightModel;
    typedef struct SfHeightAnimation { uint8_t pad00[8]; uint8_t flags; uint8_t pad09[7]; SfHeightModel *model; uint8_t pad14[4]; SfHeightFrame **frames; } SfHeightAnimation;
    typedef struct SfHeightMove { SfTransformVector4 position; uint8_t pad10[252]; SfTransformVector4 lower, upper; } SfHeightMove;
    typedef struct SfHeightObject { uint8_t pad00[8]; SfHeightAnimation *animation; SfHeightMove *move; uint8_t pad10[18]; uint8_t state; } SfHeightObject;
    SfHeightObject *object = (SfHeightObject *)argument;
    SfTransformVector4 point;
    SfHeightFrame *frame;
    int32_t minimum;
    int32_t maximum;
    int32_t i;

    if ((object->state == 1 || object->state == 2) &&
        (object->animation->model->flags & 0x400000) &&
        !(object->animation->flags & 16) && object->move != 0) {
        frame = object->animation->frames[0];
        point.x = frame->x;
        point.y = frame->y;
        point.z = frame->z;
        point.y = -point.y;
        minimum = maximum = point.y;
        for (i = 1; i < 15; i++) {
            frame = object->animation->frames[i];
            point.x = frame->x;
            point.y = frame->y;
            point.z = frame->z;
            point.y = -point.y;
            if (point.y < minimum) {
                minimum = point.y;
            } else if (maximum < point.y && i != 8 && i != 2 && i != 9 && i != 3 &&
                       i != 7 && i != 1 && i != 10 && i != 4) {
                maximum = point.y;
            }
        }
        object->move->lower.x = object->move->position.x;
        object->move->lower.y = minimum;
        object->move->lower.z = object->move->position.z;
        object->move->upper.x = object->move->position.x;
        object->move->upper.y = maximum;
        object->move->upper.z = object->move->position.z;
    } else {
        point = object->move->position;
        object->move->lower = point;
        object->move->upper = point;
    }
    return 1;
}
#endif


/* SF1 unit: counterpart_matches part 87 of 128 */
#undef SF_PAL_BLOCK

/* 0x80048D58: iMovementGobjUpdateExtendedBodyInfo (AUTHORED name from the SF2 SYPHON.MAP; unnamed func_800498A4 in the prototype MAP, which iMovementUpdate1_2 inlines). Delegates object kinds 1-2 to MovementUpdateBodyHeights; for movement mode 3 it builds the Y-mirrored animation matrix, takes the Y-flipped animation box, expands it to eight box points and stores the lowest point at movement+268. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void iMovementGobjUpdateExtendedBodyInfo(uint8_t *gobj)
{
    extern void MovementUpdateBodyHeights(uint8_t *gobj);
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
        MovementUpdateBodyHeights(gobj);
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


/* SF1 unit: demo_map_matches part 156 of 270 */
/* 0x80048F3C: MovementGobjUpdatePosition (prototype SIPHON.MAP name (movement.c), at the aligned position). Movement position commit: for translation and/or rotation, copies the pending delta into the current delta, adds the delta (12-bit fixed point, rounded toward zero) to the pending position (rotation components wrapped to -2048..2048), pushes a changed position or rotation to the object's root frame with EGSFrameSetPosition or EGSFrameSetRotationYXZ, then clears the pending delta from the zero template. Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementGobjUpdatePosition(uint8_t *gobj, uint8_t translation, uint8_t rotation)
{
    typedef struct SfMvAxis {
        SfGteVector pos;
        SfGteVector delta;
        uint8_t pad20[32];
        SfGteVector nextPos;
        SfGteVector nextDelta;
        uint8_t pad60[32];
    } SfMvAxis;
    typedef struct SfMvState { SfMvAxis move; SfMvAxis turn; } SfMvState;
    extern const SfGteVector sfMvZero __asm__("SfVelocityResetTemplate");
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles);
#define SF_MV (*(SfMvState **)(gobj + 12))
#define SF_FRAME (*(void **)(*(uint8_t **)(gobj + 8) + 12))
    SfMvState *mv = SF_MV;
    SfGteVector delta;
    SfGteVector pos;
    SfGteVector zero = sfMvZero;

    if (translation) {
        pos = mv->move.nextPos;
        delta = mv->move.nextDelta;
        mv->move.delta = delta;
        if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
            delta.vx = delta.vx < 0 ? -(-delta.vx >> 12) : delta.vx >> 12;
            delta.vy = delta.vy >= 0 ? delta.vy >> 12 : -(-delta.vy >> 12);
            delta.vz = delta.vz >= 0 ? delta.vz >> 12 : -(-delta.vz >> 12);
            pos.vx += delta.vx;
            pos.vy += delta.vy;
            pos.vz += delta.vz;
            mv->move.nextPos = pos;
        }
        if (pos.vx != mv->move.pos.vx || pos.vy != mv->move.pos.vy || pos.vz != mv->move.pos.vz) {
            EGSFrameSetPosition(SF_FRAME, 0, (const SfVector3 *)&pos);
            mv->move.pos = pos;
        }
        mv->move.nextDelta = zero;
    }
    if (rotation) {
        pos = mv->turn.nextPos;
        delta = mv->turn.nextDelta;
        mv->turn.delta = delta;
        if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
            delta.vx = delta.vx < 0 ? -(-delta.vx >> 12) : delta.vx >> 12;
            delta.vy = delta.vy >= 0 ? delta.vy >> 12 : -(-delta.vy >> 12);
            delta.vz = delta.vz >= 0 ? delta.vz >> 12 : -(-delta.vz >> 12);
            pos.vx += delta.vx;
            if (pos.vx > 2048) {
                pos.vx -= 4096;
            } else if (pos.vx < -2048) {
                pos.vx += 4096;
            }
            pos.vy += delta.vy;
            if (pos.vy > 2048) {
                pos.vy -= 4096;
            } else if (pos.vy < -2048) {
                pos.vy += 4096;
            }
            pos.vz += delta.vz;
            if (pos.vz > 2048) {
                pos.vz -= 4096;
            } else if (pos.vz < -2048) {
                pos.vz += 4096;
            }
            mv->turn.nextPos = pos;
        }
        pos = mv->turn.nextPos;
        if (pos.vx != mv->turn.pos.vx || pos.vy != mv->turn.pos.vy || pos.vz != mv->turn.pos.vz) {
            EGSFrameSetRotationYXZ(SF_FRAME, 0, &pos);
            mv->turn.pos = pos;
        }
        mv->turn.nextDelta = zero;
    }
    return 1;
#undef SF_MV
#undef SF_FRAME
}
#endif


/* SF1 unit: main_a_retail part 9 of 278 */
/* MovementGobjUpdateVelocity: retail 0x800493F0, 672 bytes; prototype 0x80049F3C (SIPHON.MAP). */
int32_t MovementGobjUpdateVelocity(const void * gobj, uint32_t first, uint32_t second)
{
    return SfVelocityStateUpdate(((const SfVelocityGobj *)gobj)->state, first, second);
}


/* SF1 unit: main_a_retail part 161 of 278 */
/* iMovementUpdate4: retail 0x80049D20, 172 bytes; prototype 0x8004A840 (SIPHON.MAP). */
void iMovementUpdate4(void)
{
    extern uint8_t *SfMovementInitWord;
    extern void EGSFrameUpdateHierarchy(void *frame);
    extern void MovementUpdateBodyHeights(uint8_t *gobj);
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)(cm + 416) != 0) {
            SF_SPAD_STACK_ENTER();
            EGSFrameUpdateHierarchy(*(void **)(*(uint8_t **)(gobj + 8) + 12));
            SF_SPAD_STACK_LEAVE();
            SF_SPAD_STACK_ENTER();
            MovementUpdateBodyHeights(gobj);
            SF_SPAD_STACK_LEAVE();
            FriendlyGobjQueryAndSnapToFloor(gobj);
        }
    }
}

/* iMovementUpdate1: retail 0x80049774, 224 bytes; prototype 0x8004A2C0 (SIPHON.MAP). */
void iMovementUpdate1(void)
{
    extern uint8_t *SfMovementInitWord;
    extern int32_t MovementGobjUpdatePosition(uint8_t *gobj, int32_t first, int32_t second);
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        uint8_t *hierarchy = *(uint8_t **)(gobj + 8);
        cm = *(uint8_t **)(gobj + 12);
        if (!SfMovementGobjFrozen(hierarchy, cm)) {
            MovementGobjUpdatePosition(gobj, 0, 1);
            MovementGobjUpdateVelocity(gobj, 0, 1);
            MovementGobjUpdateMovement((int32_t)(uintptr_t)gobj, 0, 1);
        } else {
            MovementBasicInfoReset((uint32_t)(uintptr_t)(cm + 128), 0);
        }
    }
}


/* SF1 unit: main_a_retail part 155 of 278 */
/* iMovementUpdate1_1: retail 0x80049854, 96 bytes; prototype 0x8004A3A0 (SIPHON.MAP). */
void iMovementUpdate1_1(void)
{
    extern void EGSFrameUpdateHierarchy(void *frame);
    extern uint8_t *SfMovementInitWord;
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        void *frame = *(void **)(*(uint8_t **)(gobj + 8) + 12);
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)((uint8_t *)frame + 32) != 0)
            EGSFrameUpdateHierarchy(frame);
    }
}

/* iMovementUpdate2: retail 0x80049ACC, 88 bytes; prototype 0x8004A618 (SIPHON.MAP). */
void iMovementUpdate2(void)
{
    extern uint8_t *SfMovementInitWord;
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)(cm + 416) != 0)
            FriendlyGobjCollectEdgesOnScratchpad(gobj);
    }
}

/* MovementGobjRegisterCharacterMovement: retail 0x8004A18C, 180 bytes; prototype 0x8004ACAC (SIPHON.MAP). */
int32_t MovementGobjRegisterCharacterMovement(uint8_t *gobj, int32_t *movement, int32_t speed)
{
    typedef struct { int32_t w[4]; } SfMovementVector16;
    uint8_t *cm;
    if (gobj == 0 || (gobj = *(uint8_t **)(gobj + 12)) == 0 || (gobj = *(uint8_t **)(gobj + 408)) == 0)
        return 0;
    cm = gobj;
    if (movement == 0) {
        *(int32_t *)(cm + 24) = 0;
        *(int32_t *)(cm + 28) = 0;
        *(int32_t *)(cm + 32) = 0;
    } else {
        *(SfMovementVector16 *)(cm + 24) = *(SfMovementVector16 *)movement;
    }
    if (*(int32_t *)(cm + 24) == 0 && *(int32_t *)(cm + 28) == 0 && *(int32_t *)(cm + 32) == 0)
        speed = 5;
    *(int32_t *)(cm + 64) = *(int32_t *)(cm + 60);
    *(int32_t *)(cm + 60) = speed;
    return 1;
}


/* SF1 unit: counterpart_matches part 23 of 128 */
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
   refreshes humans via MovementUpdateBodyHeights; for collision mode 3, finds the lowest of
   the eight Y-mirrored bounding-box corners and caches it in the movement block. */
void iMovementUpdate1_2(void)
{
    extern uint8_t *SfMovementInitWord;
    extern void MovementUpdateBodyHeights(uint8_t *gobj);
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
                MovementUpdateBodyHeights(gobj);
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


/* SF1 unit: counterpart_matches part 46 of 128 */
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
    extern void CollisionGobjPhysicsStep(uint8_t *gobj);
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
                    CollisionGobjPhysicsStep(gobj);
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


/* SF1 unit: main_a_retail part 229 of 278 */
/* iMovementUpdate5: retail 0x80049DCC, 80 bytes; prototype 0x8004A8EC (SIPHON.MAP). */
void iMovementUpdate5(void)
{
    extern uint8_t *SfMovementInitWord;
#ifdef SF_PS1_MATCHING
    extern int32_t MovementUpdateActions(uint8_t *gobj, uint8_t *cm);
#else
    extern void MovementUpdateActions(uint8_t *gobj, uint8_t *cm);
#endif
    uint8_t *gobj;
    uint8_t *cm;
    for (gobj = SfMovementInitWord; gobj != 0; gobj = *(uint8_t **)(cm + 420)) {
        cm = *(uint8_t **)(gobj + 12);
        if (*(int32_t *)(gobj + 16) != 0)
            MovementUpdateActions(gobj, cm);
    }
}


/* SF1 unit: main_a_retail part 131 of 278 */
/* MovementUpdateBeforeDisplay: retail 0x8004A0B4, 60 bytes; prototype 0x8004ABD4 (SIPHON.MAP). */
int32_t MovementUpdateBeforeDisplay(void)
{
    extern void sub_80049E1C(void);
    SF_SPAD_STACK_ENTER();
    sub_80049E1C();
    SF_SPAD_STACK_LEAVE_WAIT();
    return 1;
}

/* MovementUpdateAfterDisplay: retail 0x80049FDC, 216 bytes; prototype 0x8004AAFC (SIPHON.MAP). */
int32_t MovementUpdateAfterDisplay(void)
{
    extern int32_t sub_800498B4(void);
    extern void iMovementUpdate3(void);
    extern int32_t sub_80049DCC(void);
    extern int32_t sub_8007E314(uint8_t mode);
    SF_SPAD_CALL0(iMovementUpdate1);
    sub_8007E314(1);
    SF_SPAD_CALL0(iMovementUpdate1_1);
    SF_SPAD_CALL0(sub_800498B4);
    iMovementUpdate2();
    SF_SPAD_CALL0(iMovementUpdate3);
    iMovementUpdate4();
    SF_SPAD_CALL0(sub_80049DCC);
    sub_8007E314(0);
    return 1;
}


/* SF1 unit: main_a_retail part 137 of 278 */
/* MovementGobjGetCASInfo: retail 0x8004A0F0, 36 bytes; prototype 0x8004AC10 (SIPHON.MAP). */
int32_t MovementGobjGetCASInfo(uint8_t *gobj, int32_t *info)
{
    if (gobj == 0)
        return 0;
    *info = *(int32_t *)(*(uint8_t **)(gobj + 12) + 408);
    return 1;
}

/* MovementGobjGetCharacterMovement: retail 0x8004A114, 120 bytes; prototype 0x8004AC34 (SIPHON.MAP). */
int32_t MovementGobjGetCharacterMovement(uint8_t *gobj, void *movement, int32_t *speed)
{
    typedef struct { int32_t w[4]; } SfMovementVector16;
    uint8_t *cm;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0 || (cm = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 408)) == 0)
        return 0;
    *(SfMovementVector16 *)movement = *(SfMovementVector16 *)(cm + 24);
    *speed = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) + 60);
    return 1;
}


/* SF1 unit: demo_map_matches part 221 of 270 */
/* Retail 0x8004A240, 796 bytes. MovementGobjInitCAS (prototype SIPHON.MAP
 * at 0x8004AD60, movement.c). Reuses or allocates the character movement state
 * with the observed 344-byte allocation request, writes the two incoming
 * initial words, clears the selected motion fields and sets the two types to
 * 5. The word at byte offset 304 is set to 0x80000001 and byte 308 is cleared.
 * Unwritten vector padding and holes remain untouched, including retail's
 * additional fields. The typed prefix follows the prototype-oriented input,
 * velocity and type accesses; unknown fields retain explicit byte offsets.
 * View/type/member names and the initial-word meanings are authored. No new
 * Data credit is added. The PS1 body returns success/failure; the existing
 * void native forwarding ABI is preserved in tools/host_compat/main_b_calls.c.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementGobjInitCAS(void *actor, int32_t arg1, int32_t arg2, int32_t arg3, int32_t initial00, int32_t initial04, int32_t arg6)
{
    typedef struct SfCasState {
        int32_t initial00, initial04;
        SfTransformVector4 input, velocity;
        int32_t word28;
        SfTransformVector4 vector2C;
        int32_t type, previousType;
        uint8_t byte44;
    } SfCasState;
    typedef struct SfCasMove { uint8_t opaque00[408]; SfCasState *state; } SfCasMove;
    typedef struct SfCasActor { uint8_t opaque00[12]; SfCasMove *move; } SfCasActor;
    extern void *sfCasMalloc(int32_t size) __asm__("EGSMemMalloc");
    SfCasMove *move;
    SfCasState **state;
    if (actor == 0) return 0;
    move = ((SfCasActor *)actor)->move;
    if (move == 0) return 0;
    state = &move->state;
    if (move->state == 0) {
        *state = sfCasMalloc(344);
        if (*state == 0) return 0;
    }
    (*state)->initial00 = initial00;
    (*state)->initial04 = initial04;
    (*state)->input.x = 0;
    (*state)->input.y = 0;
    (*state)->input.z = 0;
    (*state)->velocity.x = 0;
    (*state)->velocity.y = 0;
    (*state)->velocity.z = 0;
    (*state)->word28 = 0;
    (*state)->vector2C.x = 0;
    (*state)->vector2C.y = 0;
    (*state)->vector2C.z = 0;
    (*state)->type = 5;
    (*state)->previousType = 5;
    (*state)->byte44 = 1;
    *(uint32_t *)((uint8_t *)*state + 72) = 0;
    *(uint32_t *)((uint8_t *)*state + 76) = 0;
    *(uint32_t *)((uint8_t *)*state + 80) = 0;
    *(uint32_t *)((uint8_t *)*state + 88) = 0;
    *(uint32_t *)((uint8_t *)*state + 92) = 0;
    *(uint32_t *)((uint8_t *)*state + 96) = 0;
    *(uint32_t *)((uint8_t *)*state + 104) = 0;
    *(uint32_t *)((uint8_t *)*state + 108) = 0;
    *(uint32_t *)((uint8_t *)*state + 112) = 0;
    *(uint32_t *)((uint8_t *)*state + 116) = 0;
    *(uint32_t *)((uint8_t *)*state + 124) = 0;
    *(uint32_t *)((uint8_t *)*state + 128) = 0;
    *(uint32_t *)((uint8_t *)*state + 132) = 0;
    *(uint32_t *)((uint8_t *)*state + 140) = 0;
    *(uint32_t *)((uint8_t *)*state + 144) = 0;
    *(uint32_t *)((uint8_t *)*state + 148) = 0;
    *(uint32_t *)((uint8_t *)*state + 156) = 0;
    *(uint32_t *)((uint8_t *)*state + 160) = 0;
    *(uint32_t *)((uint8_t *)*state + 164) = 0;
    *(uint32_t *)((uint8_t *)*state + 172) = 0;
    *(uint32_t *)((uint8_t *)*state + 176) = 0;
    *(uint32_t *)((uint8_t *)*state + 180) = 0;
    *(uint32_t *)((uint8_t *)*state + 184) = 0;
    *(uint32_t *)((uint8_t *)*state + 188) = 0;
    *(uint32_t *)((uint8_t *)*state + 196) = 0;
    *(uint32_t *)((uint8_t *)*state + 200) = 0;
    *(uint32_t *)((uint8_t *)*state + 204) = 0;
    *(uint32_t *)((uint8_t *)*state + 240) = 0;
    *(uint32_t *)((uint8_t *)*state + 244) = 0;
    *(uint32_t *)((uint8_t *)*state + 248) = 0;
    *(uint32_t *)((uint8_t *)*state + 256) = 0;
    *(uint32_t *)((uint8_t *)*state + 260) = 0;
    *(uint32_t *)((uint8_t *)*state + 264) = 0;
    *(uint32_t *)((uint8_t *)*state + 272) = 0;
    *(uint32_t *)((uint8_t *)*state + 276) = 0;
    *(uint32_t *)((uint8_t *)*state + 280) = 0;
    *(uint32_t *)((uint8_t *)*state + 288) = 0;
    *(uint32_t *)((uint8_t *)*state + 292) = 0;
    *(uint32_t *)((uint8_t *)*state + 296) = 0;
    *(uint32_t *)((uint8_t *)*state + 304) = 0x80000001;
    ((uint8_t *)*state)[308] = 0;
    return 1;
}
#endif


/* SF1 unit: claude_main_r18_forced part 8 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x8004A55C: movement actions, turn and shadow update for iMovementUpdate5.
 * Based on Claude's retail v62r and MrSapps/UnfilteredSyphon 8950f27 movement.c.
 * FORCED: shaping_local mask and block_barrier in sfFeHolding schedule the
 * model flag check. sfFeTurnTowards keeps the mode assignment in both arms. */
int32_t MovementUpdateActions(uint8_t *obj, uint8_t *ctl)
{
    extern int32_t gPlayerOffset;
    extern int32_t gCASJoystickGobjID;
    extern void sfFeRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern int32_t sfFeJoyMode(void) __asm__("GameSysJoystickGetMode");
    extern uint8_t sfFeFoundEdge(void *gobj, int32_t edge, uint8_t take) __asm__("FriendlyGobjGetFoundEdge");
    extern void sfFeBank(uint8_t *gobj) __asm__("MovementIntegrateVelocity");
    extern uint32_t sfFeShadow(uint32_t shadow) __asm__("ShadowRequestDraw");
    SfFeGobj *gobj = (SfFeGobj *)obj;
    uint32_t flags = gobj->move->edgeFlags;
    SfFeCm *cm = gobj->move->charMove;

    if (flags & 0x400) {
        sfFeRequest(gobj->id, 20);
        gobj->move->edgeFlags &= ~0x400;
    } else if (flags & 0x200) {
        sfFeRequest(gobj->id, 19);
    } else if (((flags & 0x100) || (gobj->cas->flags & 0x800000)
                || ((gobj->cas->flags & 0x1000) || gobj->cas->active == 4))
               && (!(gobj->cas->flags & 0x10000) || gobj->move->velY <= -0x11F9A)
               && gobj->cas->active != 8 && sfFeJoyMode() != 6
               && !(gobj->move->edgeFlags & 0x40000)
               && sfFeFoundEdge(gobj, 6, 0)
               && (gobj->move->edgeFlags & 0xC000) == 0xC000
               && sfFeFoundEdge(gobj, 6, 1)) {
        sfFeRequest(gobj->id, 28);
    } else {
        if (gobj->move->velY <= 0
            && ((gobj->move->edgeFlags & 0x100) || (gobj->cas->flags & 0x800000)
                || (gobj->move->edgeFlags & 0x80000))
            && !(gobj->cas->flags & 0x1000) && gobj->cas->active != 8) {
            SfFeMove *move = gobj->move;
            int32_t reach = (int32_t)((uint32_t)move->floor - 192u);

            if (gobj->id == gPlayerOffset && move->top >= reach) {
                uint8_t frozen = sfFeHolding(gobj, move, ctl);

                if (frozen || (gobj->move->edgeFlags & 0x80000)) {
                    sfFeRequest(gobj->id, 51);
                } else {
                    sfFeRequest(gobj->id, 107);
                }
            } else {
                sfFeRequest(gobj->id, 51);
            }
        }
        if ((gobj->cas->flags & 0x8000) && gobj->cas->active != 12) {
            if (gobj->move->edgeFlags & 0x800) {
                sfFeRequest(gobj->id, 33);
            } else if (gobj->move->edgeFlags & 0x100000) {
                sfFeRequest(gobj->id, 63);
            }
        }
    }
    if (gobj->id == gCASJoystickGobjID && gobj->cas->active == 2 && (gobj->cas->flags & 0xC)
        && sfFeJoyMode() != 6 && sfFeFoundEdge(gobj, 3, 1)) {
        sfFeRequest(gobj->id, 94);
    }
    sfFeBank((uint8_t *)gobj);
    if (gobj->id == gCASJoystickGobjID
        && ((gobj->cas->flags & 0x1000) || gobj->cas->active == 4
            || (gobj != NULL && gobj->move != NULL && gobj->move->friendly != NULL && *gobj->move->friendly == 1))
        && gobj != NULL && gobj->move != NULL && gobj->move->charMove != NULL) {
        if ((gobj->cas->flags & 0x1000) || gobj->cas->active == 4) {
            cm->turn.x = 0u - (uint32_t)cm->lookX;
            cm->turn.y = 0u - (uint32_t)cm->lookY;
            cm->turn.z = 0u - (uint32_t)cm->lookZ;
        }
        sfFeTurnTowards(gobj, &cm->turn, 0);
    }
    if (cm->shadow) {
        sfFeShadow((uint32_t)(uintptr_t)gobj);
    }
    return 1;
}
#endif


/* SF1 unit: main_a_retail part 264 of 278 */
/* MovementGobjTeleport: retail 0x8004AB0C, 168 bytes; prototype 0x8004B578 (SIPHON.MAP). */
void MovementGobjTeleport(uint8_t *gobj, void *position, void *direction, int32_t roll)
{
    struct { uint32_t type; void *position; void *direction; void *roll; } reset;
    extern void MovementGobjInitCAS(uint8_t *gobj, int32_t a, int32_t b, int32_t c,
                                    int32_t d, int32_t e, int32_t f);
    if (gobj && *(uint8_t **)(gobj + 12) && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 408)) {
        reset.type = 3;
        reset.position = position;
        reset.direction = direction;
        reset.roll = (void *)(uintptr_t)(uint32_t)roll;
        MovementGobjReset(gobj, &reset);
        MovementGobjInitCAS(gobj, 0, 0, 0, 0, 0, 0);
        CollisionGobjBasicInit(gobj, 0x80000001, -1, -1, -1, -1);
    }
}

/* MovementGobjTeleport_ByXZLookAtPoint: retail 0x8004ABB4, 176 bytes; prototype 0x8004B620 (SIPHON.MAP). */
void MovementGobjTeleport_ByXZLookAtPoint(uint8_t *gobj, SfTransformVector4 *position, SfTransformVector4 *lookAt, int32_t roll)
{
    extern void MovementGobjTeleport(uint8_t *gobj, void *position, void *direction, int32_t roll);
    SfTransformVector4 current;
    SfTransformVector4 direction;
    if (lookAt != 0) {
        if (position == 0) {
            current = **(SfTransformVector4 **)(gobj + 12);
            position = &current;
        }
        direction.x = lookAt->x - position->x;
        direction.y = lookAt->y - position->y;
        direction.z = lookAt->z - position->z;
        direction.y = 0;
        MovementGobjTeleport(gobj, position, &direction, roll);
        return;
    }
    MovementGobjTeleport(gobj, position, 0, roll);
}


/* SF1 unit: demo_map_matches part 204 of 270 */
/* 0x8004AC64: MovementCharacterRelative (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Character-relative movement input: maps the directional request onto the object's facing and edge state (retail queries the edge bits through FriendlyGobjGetFoundEdge) and requests the matching walk, turn or step action through CASRequestAction. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementCharacterRelative(int16_t id, int32_t arg1)
{
    typedef struct SfMcChar { uint8_t pad00[8]; SfTransformVector4 input; uint8_t pad18[36]; int32_t type; } SfMcChar;
    typedef struct SfMcMove { uint8_t pad00[408]; SfMcChar *charMove; } SfMcMove;
    typedef struct SfMcCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfMcCas;
    typedef struct SfMcObj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfMcMove *move; SfMcCas *cas; } SfMcObj;
    typedef struct SfMcInfo { uint8_t pad00[52]; SfMcObj *runtime; uint8_t pad38[20]; } SfMcInfo;
    extern SfMcInfo *sfMcInfo __asm__("gameObjectsInfo");
    extern uint8_t FriendlyGobjGetFoundEdge(void *gobj, int32_t edge, uint8_t take);
    SfMcObj *gobj = sfMcInfo[id].runtime;
    SfMcChar *cm;
    SfTransformVector4 input;

    if (gobj == 0 || gobj->move == 0 || gobj->move->charMove == 0) {
        return 0;
    }
    cm = gobj->move->charMove;
    input = cm->input;
    if (input.x == 0 && input.y == 0 && input.z == 0) {
        if (gobj->cas->active == 8) {
            CASRequestAction(gobj->id, 31);
        }
    } else if (cm->type == 5 || cm->type == 8 || cm->type == 9) {
        if (input.z > 0) {
            if (!(gobj->cas->flags & 0x200000)) {
                CASRequestAction(gobj->id, 26);
            }
        } else if (input.z < 0) {
            if (!(gobj->cas->flags & 0x400000)) {
                CASRequestAction(gobj->id, 69);
            }
        }
    } else if (input.x < 0) {
        if (gobj->cas->active == 8) {
            if (FriendlyGobjGetFoundEdge(gobj, 15, 1)) {
                CASRequestAction(gobj->id, 29);
            } else {
                CASRequestAction(gobj->id, 31);
            }
        }
    } else if (input.x > 0) {
        if (gobj->cas->active == 8) {
            if (FriendlyGobjGetFoundEdge(gobj, 14, 1)) {
                CASRequestAction(gobj->id, 30);
            } else {
                CASRequestAction(gobj->id, 31);
            }
        }
    }
    return 1;
}
#endif


/* SF1 unit: demo_map_matches part 141 of 270 */
/* 0x8004B20C: MovementTurnTowardVelocity (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8004BC70 (movement.c) is unnamed in the prototype SIPHON.MAP). Joystick-driven character turn and move: converts the stick through JoystickGobjTurn, takes the heading with ratan2, interpolates the object's facing toward it and scales the forward velocity by the stick magnitude. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void MovementTurnTowardVelocity(uint8_t *gobj, int32_t *out)
{
    typedef struct SfMvCharMove {
        int32_t turnSnap;
        int32_t turnRate;
        uint8_t opaque08[16];
        SfGteVector vel;
        uint8_t opaque28[20];
        int32_t type;
        int32_t prevType;
    } SfMvCharMove;
    typedef struct SfMvInfo {
        uint8_t opaque000[192];
        int32_t pos[4];
        int32_t delta[4];
        int32_t vel[4];
        uint8_t opaque0f0[164];
        uint32_t edgeFlags;
        SfMvCharMove *charMove;
    } SfMvInfo;
    typedef struct SfMvCas {
        uint32_t flags;
        uint8_t opaque04[4];
        uint8_t active;
    } SfMvCas;
    typedef struct SfMvGobj {
        uint8_t opaque00[12];
        SfMvInfo *move;
        SfMvCas *cas;
    } SfMvGobj;
    typedef struct SfMvObjectInfo {
        uint8_t opaque00[52];
        void *runtime;
        uint8_t opaque38[20];
    } SfMvObjectInfo;
    extern SfMvObjectInfo *sfMvObjects __asm__("gameObjectsInfo");
    extern int32_t sfMvJoystickId __asm__("gCASJoystickGobjID");
    extern void sfMvJoystickTurn(int32_t *out) __asm__("JoystickGobjTurn");
    auto inline void sfMvArctan(int32_t x, int32_t z, int32_t *result);
    auto inline void sfMvArctan(int32_t x, int32_t z, int32_t *result)
    {
        *result = ratan2(x, z);
    }
    SfMvGobj *g = (SfMvGobj *)gobj;
    SfMvInfo *move = g->move;
    SfMvCharMove *cm = move->charMove;
    SfGteVector angle;
    SfGteVector d;
    int32_t target;
    int32_t step;
    int32_t remain;
    int32_t yaw;
    int32_t speed;

    if ((move->edgeFlags & 0x104) != 4) {
        return;
    }
    if ((void *)gobj == sfMvObjects[sfMvJoystickId].runtime) {
        sfMvJoystickTurn(out);
        return;
    }
    *(SfGteVector *)out = cm->vel;
    if (out[0] == 0 && out[1] == 0 && out[2] == 0) {
        return;
    }
    d.vx = g->move->delta[0] >= 0 ? g->move->delta[0] >> 12 : -(-g->move->delta[0] >> 12);
    d.vy = g->move->delta[1] >= 0 ? g->move->delta[1] >> 12 : -(-g->move->delta[1] >> 12);
    d.vz = g->move->delta[2] >= 0 ? g->move->delta[2] >> 12 : -(-g->move->delta[2] >> 12);
    angle.vx = g->move->pos[0] + d.vx;
    if (angle.vx > 2048) {
        angle.vx -= 4096;
    } else if (angle.vx < -2048) {
        angle.vx += 4096;
    }
    angle.vy = g->move->pos[1] + d.vy;
    if (angle.vy > 2048) {
        angle.vy -= 4096;
    } else if (angle.vy < -2048) {
        angle.vy += 4096;
    }
    angle.vz = g->move->pos[2] + d.vz;
    if (angle.vz > 2048) {
        angle.vz -= 4096;
    } else if (angle.vz < -2048) {
        angle.vz += 4096;
    }
    yaw = angle.vy;
    sfMvArctan(out[0], out[2], &target);
    if ((g->cas->flags & 0x4000000)
        || ((cm->type == 5 || (uint32_t)(cm->type - 8) < 2)
            && !(cm->prevType == 5 || (uint32_t)(cm->prevType - 8) < 2))
        || g->cas->active == 9) {
        speed = 0;
    } else if ((cm->type == 5 || (uint32_t)(cm->type - 8) < 2)
               && (cm->prevType == 5 || (uint32_t)(cm->prevType - 8) < 2)) {
        speed = cm->turnSnap;
    } else {
        speed = cm->turnRate;
    }
    EGSGeometry_AngleInterpolate(yaw, target, speed, 1, &step, &remain);
    step <<= 12;
    if (speed == 0x1000) {
        g->move->delta[1] += step;
    } else {
        g->move->vel[1] += step;
    }
}
#endif

/* 0x8004AE84: MovementIntegrateVelocity (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8004B8E8 (movement.c) is unnamed in the prototype SIPHON.MAP). Movement integration step: adds the translation and rotation velocities to the object's position and rotation, clamping each delta component to the configured limits and recording edge flags. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void MovementIntegrateVelocity(uint8_t *gobj)
{
    typedef struct SfMvInfo {
        uint8_t opaque000[32];
        SfGteVector transVel;
        uint8_t opaque030[112];
        SfGteVector rotVel;
        uint8_t opaque0b0[16];
        SfGteVector pos;
        SfGteVector delta;
        uint8_t opaque0e0[180];
        uint32_t edgeFlags;
    } SfMvInfo;
    typedef struct SfMvCas {
        uint32_t flags;
        uint8_t opaque04[4];
        uint8_t active;
    } SfMvCas;
    typedef struct SfMvGobj {
        uint8_t opaque00[12];
        SfMvInfo *move;
        SfMvCas *cas;
    } SfMvGobj;
    extern void sfMvModulus(SfGteVector *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    auto inline void sfMvClampAbs(int32_t *v, int32_t limit);
    auto inline void sfMvClampAbs(int32_t *v, int32_t limit)
    {
        int32_t x = *v;

        if (x > limit) {
            *v = limit;
        } else if (x < -limit) {
            *v = -limit;
        } else {
            *v = x;
        }
    }
    SfMvGobj *g = (SfMvGobj *)gobj;
    SfGteVector angle;
    SfGteVector add = { 0, 0, 0, 0 };
    SfGteVector d;
    int32_t speed;

    d.vx = g->move->delta.vx >= 0 ? g->move->delta.vx >> 12 : -(-g->move->delta.vx >> 12);
    d.vy = g->move->delta.vy >= 0 ? g->move->delta.vy >> 12 : -(-g->move->delta.vy >> 12);
    d.vz = g->move->delta.vz >= 0 ? g->move->delta.vz >> 12 : -(-g->move->delta.vz >> 12);
    angle.vx = g->move->pos.vx + d.vx;
    if (angle.vx > 2048) {
        angle.vx -= 4096;
    } else if (angle.vx < -2048) {
        angle.vx += 4096;
    }
    angle.vy = g->move->pos.vy + d.vy;
    if (angle.vy > 2048) {
        angle.vy -= 4096;
    } else if (angle.vy < -2048) {
        angle.vy += 4096;
    }
    angle.vz = g->move->pos.vz + d.vz;
    if (angle.vz > 2048) {
        angle.vz -= 4096;
    } else if (angle.vz < -2048) {
        angle.vz += 4096;
    }
    angle.vz <<= 12;
    if ((g->cas->flags & 8) && g->cas->active == 1 && !(g->move->edgeFlags & 0x100)) {
        d = g->move->transVel;
        d.vy = 0;
        sfMvModulus(&d, &speed);
        if (angle.vz > 0x4FA4F ? speed >= 0x3321 : speed > 0xB320) {
            SfGteVector rv;
            int32_t bank;

            rv = g->move->rotVel;
            bank = -rv.vy * 4;
            sfMvClampAbs(&bank, 0xC16C1);
            add.vz = bank - angle.vz;
            add.vz = add.vz >= 0 ? add.vz >> 3 : -(-add.vz >> 3);
        } else {
            add.vz = angle.vz >= 0 ? -(angle.vz >> 1) : -angle.vz >> 1;
        }
    } else {
        add.vz = angle.vz >= 0 ? -(angle.vz >> 1) : -angle.vz >> 1;
    }
    g->move->delta.vx += add.vx;
    g->move->delta.vy += add.vy;
    g->move->delta.vz += add.vz;
}
#endif


/* SF1 unit: demo_map_matches part 208 of 270 */
/* Retail 0x8004B57C. Prototype SIPHON.MAP names MovementWorldRelative at 0x8004BFE0. Updates facing through MovementTurnTowardVelocity, handles transitions between moving and stationary character states, and requests the resulting CAS actions. The retail secondary CAS flags and player forward-input check are recovered from retail instructions. Local record types describe reviewed offsets with authored field names. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t MovementWorldRelative(int16_t id, int32_t argument)
{
    typedef struct SfMwChar { uint8_t pad00[8]; SfTransformVector4 input; uint8_t pad18[36]; int32_t type, previous_type; } SfMwChar;
    typedef struct SfMwMove { uint8_t pad00[408]; SfMwChar *character; } SfMwMove;
    typedef struct SfMwCas { uint32_t flags, secondary_flags; } SfMwCas;
    typedef struct SfMwObject { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfMwMove *move; SfMwCas *cas; } SfMwObject;
    typedef struct SfMwInfo { uint8_t pad00[52]; SfMwObject *runtime; uint8_t pad38[20]; } SfMwInfo;
    extern SfMwInfo *sfMwInfo __asm__("gameObjectsInfo");
    extern int32_t sfMwPlayer __asm__("gPlayerOffset");
    extern int32_t sfMwJoystick __asm__("gCASJoystickGobjID");
    extern void sfMwTurn(SfMwObject *object, SfTransformVector4 *direction) __asm__("MovementTurnTowardVelocity");
    SfMwObject *object = sfMwInfo[id].runtime;
    SfMwChar *character;
    SfTransformVector4 direction;

    if (object == 0)
        return 0;
    if (object->move == 0 || object->move->character == 0)
        return 0;
    character = object->move->character;
    sfMwTurn(object, &direction);
    if ((character->previous_type == 6 || character->previous_type == 7) &&
        (character->type == 5 || character->type == 8 || character->type == 9)) {
        if (object->cas->flags & 0x100000)
            CASRequestAction(object->id, 57);
        if (object->cas->secondary_flags & 0x30) {
            CASRequestAction(object->id, character->type);
            CASRequestAction(object->id, 5);
            CASRequestAction(object->id, 100);
        }
    } else if ((character->previous_type == 5 || character->previous_type == 8 || character->previous_type == 9) &&
               (character->type == 6 || character->type == 7)) {
        if ((object->cas->flags & 0x100000) &&
            (object->id != sfMwPlayer || character->input.z >= 0))
            CASRequestAction(object->id, 58);
        if (object->cas->secondary_flags & 0x30) {
            CASRequestAction(object->id, character->type);
            CASRequestAction(object->id, 7);
            CASRequestAction(object->id, 100);
        }
    } else if ((character->type == 5 || character->type == 8 || character->type == 9) &&
               object->id != sfMwJoystick) {
        CASRequestAction(object->id, 5);
    } else {
        CASRequestAction(object->id, character->type);
    }
    return 1;
}
#endif


/* SF1 unit: main_a_retail part 179 of 278 */
/* MovementGobjMoveCAS: retail 0x8004B7C4, 184 bytes; prototype 0x8004C19C (SIPHON.MAP). */
void MovementGobjMoveCAS(int16_t id, void *arg)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void MovementCharacterRelative(int16_t id, void *arg);
    extern void MovementWorldRelative(int16_t id, void *arg);
    uint8_t *bits = *(uint8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52) + 16);
    if (bits[8] == 8) {
        SF_SPAD_STACK_ENTER();
        MovementCharacterRelative(id, arg);
        SF_SPAD_STACK_LEAVE();
    } else if (!(*(uint32_t *)bits & 0x80000)) {
        SF_SPAD_STACK_ENTER();
        MovementWorldRelative(id, arg);
        SF_SPAD_STACK_LEAVE();
    }
    SF_LOAD_DELAY();
}


/* SF1 unit: demo_map_matches part 48 of 270 */
/* 0x8004B87C: MovementGobjJumpCAS (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Picks the jump action for a moving object: probes the three ledge edges, maps the movement flags to a climb, hop or vault action, snaps the climb target height for the vault case and requests the action through CAS before clearing the jump-request bit. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void MovementGobjJumpCAS(int32_t id)
{
    typedef struct SfMjcVec { int32_t x; int32_t y; int32_t z; int32_t w; } SfMjcVec;
    extern uint8_t *sfMjcInfos __asm__("gameObjectsInfo");
    extern uint8_t sfMjcFoundEdge(void *gobj, int32_t edge, uint8_t take) __asm__("FriendlyGobjGetFoundEdge");
    extern void sfMjcRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    uint8_t *gobj = *(uint8_t **)(sfMjcInfos + (int16_t)id * 76 + 52);
    uint32_t action = 0;
    uint8_t *move;
    uint32_t flags;
    SfMjcVec v;
    int32_t top;
    int32_t floor;

    if (gobj != NULL && *(uint8_t **)(gobj + 12) != NULL && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) != NULL) {
    if (!(*(uint32_t *)(*(uint8_t **)(gobj + 12) + 404) & 0x40000)) {
        sfMjcFoundEdge(gobj, 5, 0);
        sfMjcFoundEdge(gobj, 6, 0);
        sfMjcFoundEdge(gobj, 7, 0);
        flags = *(uint32_t *)(*(uint8_t **)(gobj + 12) + 404);
        if ((flags & 0x3000) == 0x3000) {
            action = 25;
        } else if ((flags & 0xC000) == 0xC000) {
            action = 26;
        } else if ((flags & 0x30000) == 0x30000) {
            action = 24;
        } else if (flags & 0x20) {
            action = 25;
        } else if (flags & 0x40) {
            action = 26;
        } else if (flags & 0x80) {
            action = 24;
        }
        switch (action) {
        case 25:
            sfMjcFoundEdge(gobj, 5, 1);
            break;
        case 26:
            sfMjcFoundEdge(gobj, 6, 1);
            break;
        case 24:
            sfMjcFoundEdge(gobj, 7, 1);
            move = *(uint8_t **)(gobj + 12);
            top = *(int32_t *)(move + 300);
            floor = *(int32_t *)(move + 272) - 9;
            v = *(SfMjcVec *)move;
            if (floor - 32 < top) {
                v.y = top;
            } else {
                v.y = floor;
            }
            *(SfMjcVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) + 180) = v;
            break;
        }
        if (action != 0) {
            sfMjcRequest(*(int16_t *)(gobj + 2), action);
        }
    }
    *(uint32_t *)(*(uint8_t **)(gobj + 12) + 404) &= ~0x40000;
    }
}
#endif


/* SF1 unit: main_a_retail part 259 of 278 */
/* MovementGobjCrouchCAS: retail 0x8004BAA8, 256 bytes; prototype 0x8004C3A8 (SIPHON.MAP). */
void MovementGobjCrouchCAS(int16_t id, int32_t action)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t FriendlyGobjGetFoundEdge(void *gobj, int32_t edge, uint8_t take);
#else
    extern uint8_t FriendlyGobjGetFoundEdge(uint8_t *gobj, int32_t a, int32_t b);
#endif
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    int32_t state;

    if (action == 78) {
        if ((*(uint32_t **)(gobj + 16))[0] & 0x2) {
            if (GameSysJoystickGetMode() != 6 && FriendlyGobjGetFoundEdge(gobj, 3, 1))
                CASRequestAction(id, 27);
        } else if (!((*(uint32_t **)(gobj + 16))[0] & 0x100000)) {
            CASRequestAction(id, 11);
        }
    } else {
        state = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 408) + 60);
        if (state == 5 || (uint32_t)(state - 8) < 2)
            CASRequestAction(id, 78);
    }
}


