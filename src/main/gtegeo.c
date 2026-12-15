/* SF1 unit: main_a_retail part 46 of 278 */
/* WindowLOSLoop: retail 0x80077FA0, 56 bytes; prototype 0x8007792C (SIPHON.MAP). */
void WindowLOSLoop(void * gobj)
{
    extern void GobjLOSLoop(void *gobj, int32_t mode, int32_t flags);
    extern void LOSVerifyHits(void *gobj);
    GobjLOSLoop(gobj, 2, 0);
    LOSVerifyHits(gobj);
}


/* SF1 unit: demo_map_matches part 52 of 270 */
/* 0x80077FD8: GobjLOSLoop (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Line-of-sight loop over one sector object list: tags each object's bounding box as forced or normal by type, skips the ignored objects, culls by screen and tests the ray against the rotated box, appending hits up to the 20-entry hit array. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void GobjLOSLoop(void *query, int32_t type, int32_t flags)
{
    typedef struct SfGllAnim { uint8_t pad00[12]; void *frame; uint8_t *model; } SfGllAnim;
    typedef struct SfGllGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfGllAnim *anim; uint8_t pad0c[22]; uint8_t state; } SfGllGobj;
    typedef struct SfGllNode { SfGllGobj *gobj; uint8_t pad04[12]; struct SfGllNode *next; } SfGllNode;
    typedef struct SfGllSector { uint8_t pad00[40]; SfGllNode *lists[6]; } SfGllSector;
    typedef struct SfGllFace { int32_t count; uint8_t pad04[4]; void *normal; uint8_t buf[20]; } SfGllFace;
    typedef struct SfGllHit { uint8_t pad00[8]; int32_t type; void *box; uint8_t pad10[56]; void *owner; void *window; } SfGllHit;
    extern uint8_t *sfGllInfos __asm__("gameObjectsInfo");
    extern uint8_t *sfGllModels __asm__("gameObjectsModelInfo");
    extern SfGllSector sfGllSector __asm__("gCobjDummySector_Gobj");
    extern SfGllFace sfGllFace __asm__("losAnimFace");
    extern uint32_t sfGllHitCount __asm__("losHitCount");
    extern SfGllHit sfGllHits[] __asm__("losHitArray");
    extern int16_t sfGllCount __asm__("SfHalf_80116B38");
    extern int16_t sfGllEndZ __asm__("losEndPointZ");
    extern uint8_t sfGllRay[] __asm__("losRay");
    extern void sfGllInitBox(void *model) __asm__("InitBxv");
    extern void sfGllSetup(void *m) __asm__("LOSSetupGTE");
    extern int32_t sfGllOnScreen(int32_t z, int32_t r) __asm__("LOSOnScreen");
    extern int32_t sfGllRotBox(void *box, int32_t z, SfGllHit *hit, void *ray) __asm__("LOSRotBoxV");
    SfGllNode *node;
    SfGllGobj *gobj;
    uint8_t *model;
    SfGllGobj *ignore0;
    SfGllGobj *ignore1;
    SfGllHit *hit;
    void *box;
    int32_t objType;
    uint32_t state;
    int32_t f;
    uint8_t forced;

    node = sfGllSector.lists[type];
    ignore0 = *(SfGllGobj **)((uint8_t *)query + 160);
    ignore1 = *(SfGllGobj **)((uint8_t *)query + 164);
    sfGllFace.count = 3;
    sfGllFace.normal = sfGllFace.buf;
    hit = &sfGllHits[sfGllHitCount];
    while (node != NULL) {
        gobj = node->gobj;
        model = gobj->anim->model;
        objType = gobj->id == 666 ? 666 : *(int16_t *)(sfGllModels + *(int32_t *)(sfGllInfos + gobj->id * 76) * 20);
        state = gobj->state;
        f = 0;
        if (objType == 44 || objType == 98 || objType == 56 || objType == 30 || objType == 108 || objType == 32 || state == 9) {
            f = 1;
        }
        forced = f;
        if (*(int32_t *)(model + 116) == -1) {
            sfGllInitBox(model);
        }
        box = model + 48;
        if (!forced) {
            *(int32_t *)(model + 48) = -1;
        } else {
            *(int32_t *)(model + 48) = 0;
        }
        if (gobj == ignore1 || gobj == ignore0) {
            node = node->next;
            continue;
        }
        sfGllSetup(gobj->anim->frame);
        if (sfGllOnScreen(6000, 150) || forced) {
            sfGllCount++;
            hit->owner = gobj->anim;
            if (sfGllRotBox(box, sfGllEndZ, hit, sfGllRay)) {
                hit->window = node;
                hit->type = type;
                hit->box = box;
                if (sfGllHitCount < 19) {
                    sfGllHitCount++;
                }
                hit = &sfGllHits[sfGllHitCount];
            }
        }
        node = node->next;
    }
}
#endif


/* SF1 unit: counterpart_matches part 117 of 127 */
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


/* SF1 unit: claude_main_r7_forced part 10 of 10 */
/* 0x80078724: LOSGeometry_GetIntersectLine2AnimFacePlane (prototype MAP name; UnfilteredSyphon gtegeo.c). Intersects a ray with the plane of an animated face: flips the face's vertex y, builds and normalises the face normal (stored back as halfwords), intersects (origin returned and a miss reported when the ray is parallel), then tests the point against the face with iLOSGeometry_IsIntersectPoint2CoplanarAnimFace, using a tolerance of 4 or, when SfByte_80116062 is set, 4 plus 27/4096 of one minus the cosine between the ray and the normal (retail-only), and flips the y back. FORCED (shaping_local, asm_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(uint8_t *rayPtr, uint8_t *facePtr, int32_t *outPtr, int32_t *normalPtr)
{
    typedef struct SfLfVec {
        int32_t vx, vy, vz, pad;
    } SfLfVec;
    typedef struct SfLfFix {
        int32_t vx, vy;
    } SfLfFix;
    typedef struct SfLfSVec {
        int16_t vx, vy, vz, pad;
    } SfLfSVec;
    typedef struct SfLfRay {
        SfLfVec origin;
        SfLfVec dir;
    } SfLfRay;
    typedef struct SfLfFace {
        int32_t count;
        uint8_t pad04[4];
        SfLfSVec *faceNormal;
        uint8_t pad0C[8];
        SfLfSVec *v[4];
    } SfLfFace;
    extern uint8_t SfByte_80116062;
    extern void OuterProduct0(SfLfVec *a, SfLfVec *b, SfLfVec *out);
    extern void LOSVectorNormal(SfLfVec *in, SfLfVec *out);
    extern uint8_t iLOSGeometry_IsIntersectPoint2CoplanarAnimFace(SfLfVec *p, SfLfFace *face, int32_t tolerance);
#define ray ((SfLfRay *)rayPtr)
#define face ((SfLfFace *)facePtr)
#define out ((SfLfVec *)outPtr)
#define normal ((SfLfVec *)normalPtr)
#define SF_LF_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define SF_LF_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SF_LF_MAX(a, b) ((a) > (b) ? (a) : (b))
    SfLfVec edge1;
    SfLfVec edge0;
    SfLfFix denom;
    SfLfVec base;
    SfLfVec diff;
    SfLfVec step;
    SfLfFix num;
    int32_t i;
    int32_t miss;
    int32_t tolerance;
    int32_t t;
    int32_t a;
    int32_t b;

    miss = 0;
    for (i = 0; i < face->count; i++) {
        face->v[i]->vy = -face->v[i]->vy;
    }
    edge1.vx = face->v[2]->vx - face->v[1]->vx;
    edge1.vy = face->v[2]->vy - face->v[1]->vy;
    edge1.vz = face->v[2]->vz - face->v[1]->vz;
    edge0.vx = face->v[0]->vx - face->v[1]->vx;
    edge0.vy = face->v[0]->vy - face->v[1]->vy;
    edge0.vz = face->v[0]->vz - face->v[1]->vz;
    OuterProduct0(&edge1, &edge0, normal);
    LOSVectorNormal(normal, normal);
    face->faceNormal->vx = normal->vx;
    face->faceNormal->vy = normal->vy;
    face->faceNormal->vz = normal->vz;
    denom.vx = ray->dir.vx * normal->vx + ray->dir.vy * normal->vy + ray->dir.vz * normal->vz;
    denom.vx = SF_LF_FIX(denom.vx);
    if (denom.vx != 0) {
        base.vx = face->v[1]->vx;
        base.vy = face->v[1]->vy;
        base.vz = face->v[1]->vz;
        diff.vx = base.vx - ray->origin.vx;
        diff.vy = base.vy - ray->origin.vy;
        diff.vz = base.vz - ray->origin.vz;
        num.vx = diff.vx * normal->vx + diff.vy * normal->vy + diff.vz * normal->vz;
        /* FORCED: t, a and b only reorder the statements: each result is stored after the next call's arguments are
           loaded (so the stores land in the call delay slots as retail schedules them), as in the prototype; and the empty
           asm in the positive arm of the tolerance rounding keeps the shift out of the jump's delay slot, which then takes
           the +4 from the join as in retail. Best natural result 254/299 words (size 1,192). */
        t = SF_LF_FIX(num.vx);
        a = ray->dir.vx;
        b = denom.vx;
        num.vx = t;
        t = EGSMathFIXDiv(a, b);
        a = ray->dir.vy;
        b = denom.vx;
        step.vx = t;
        step.vy = EGSMathFIXDiv(a, b);
        a = ray->dir.vz;
        b = denom.vx;
        t = EGSMathFIXDiv(a, b);
        a = step.vx;
        b = num.vx;
        step.vz = t;
        t = EGSMathFIXMul(a, b);
        a = step.vy;
        b = num.vx;
        step.vx = t;
        t = EGSMathFIXMul(a, b);
        a = step.vz;
        b = num.vx;
        step.vy = t;
        step.vz = EGSMathFIXMul(a, b);
        out->vx = ray->origin.vx + step.vx;
        out->vy = ray->origin.vy + step.vy;
        out->vz = ray->origin.vz + step.vz;
    } else {
        *out = ray->origin;
        miss = 1;
    }
    if (!miss) {
        tolerance = 4;
        if (SfByte_80116062) {
            GTEMath_VectorNormal((uint32_t)(uintptr_t)&ray->dir, (uint32_t)(uintptr_t)&base);
            num.vy = EGSMathFIXMul(base.vx, normal->vx) + EGSMathFIXMul(base.vy, normal->vy)
                + EGSMathFIXMul(base.vz, normal->vz);
            num.vy = abs(num.vy);
            num.vy = SF_LF_MAX(SF_LF_MIN(num.vy, 0x1000), 0);
            t = (0x1000 - num.vy) * 27;
            if (t >= 0) {
                t >>= 12;
                __asm__("");
            } else {
                t = -(-t >> 12);
            }
            tolerance = t + 4;
        }
        miss = iLOSGeometry_IsIntersectPoint2CoplanarAnimFace(out, face, tolerance) != 1;
    }
    for (i = 0; i < face->count; i++) {
        face->v[i]->vy = -face->v[i]->vy;
    }
    face->faceNormal->vy = -face->faceNormal->vy;
    return miss;
#undef ray
#undef face
#undef out
#undef normal
#undef SF_LF_FIX
#undef SF_LF_MIN
#undef SF_LF_MAX
}
#endif

/* SF1 unit: main_a_retail part 200 of 278 */
/* LosTransformFaceToWorld: retail 0x80078BD0, 548 bytes; prototype 0x80078454 (SIPHON.MAP). */
void LosTransformFaceToWorld(uint8_t *face, SfMatrix32 *matrix)
{
    typedef struct { int32_t x, y, z; } SfLosVector;
#define LOS_VERTEX(k) (*(int16_t **)(face + 20 + (k) * 4))
#define LOS_TRANSLATION(i) (((int32_t *)matrix)[5 + (i)])
#define LOS_TRANSFORM_VERTEX(k) \
    v.x = LOS_VERTEX(k)[0]; \
    v.y = LOS_VERTEX(k)[1]; \
    v.z = LOS_VERTEX(k)[2]; \
    ApplyMatrixLV(matrix, (const SfVector3 *)&v, (SfVector3 *)&v); \
    v.x += LOS_TRANSLATION(0); \
    v.y += LOS_TRANSLATION(1); \
    v.z += LOS_TRANSLATION(2); \
    LOS_VERTEX(k)[0] = (int16_t)v.x; \
    LOS_VERTEX(k)[1] = (int16_t)v.y; \
    LOS_VERTEX(k)[2] = (int16_t)v.z
    SfLosVector v;
    LOS_TRANSFORM_VERTEX(0);
    LOS_TRANSFORM_VERTEX(1);
    LOS_TRANSFORM_VERTEX(2);
#undef LOS_TRANSFORM_VERTEX
#undef LOS_TRANSLATION
#undef LOS_VERTEX
}


/* SF1 unit: counterpart_matches part 46 of 127 */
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

/* SF1 unit: main_a_retail part 226 of 278 */
/* LOSVerifyHits: retail 0x8007903C, 428 bytes; prototype 0x80078894 (SIPHON.MAP). */
void LOSVerifyHits(void * los_view)
{
    typedef struct { int32_t w[4]; } SfLosVec4;
    typedef struct { int32_t w[5]; } SfLosVec5;
    typedef struct {
        uint32_t flags;
        uint32_t distance;
        int32_t type;
        uint8_t pad_0c[4];
        SfLosVec4 normal;
        SfLosVec4 point;
        uint8_t pad_30[0x1C];
        SfLosVec5 *gobj;
    } SfLosHit;
    extern int32_t losWindowCount;
#ifdef SF_PS1_MATCHING
    /* scalar view of the 4-byte count (the shared header declares it as an array) */
    extern uint32_t sfLosSortedCount __asm__("losSortedCount");
#define SF_LOS_SORTED_COUNT sfLosSortedCount
#else
    extern uint32_t losSortedCount[];
#define SF_LOS_SORTED_COUNT losSortedCount[0]
#endif
    extern uint8_t *losHitsSorted[];
    extern int16_t losEndPointZ;
    extern void *losBlocker;
    extern int32_t losWindowArray[];
    extern void LOSSortHits(void);
    uint8_t *los = (uint8_t *)los_view;
    uint32_t i;

    losWindowCount = 0;
    LOSSortHits();
    if (SF_LOS_SORTED_COUNT != 0 && ((SfLosHit *)losHitsSorted[0])->distance < (uint32_t)losEndPointZ) {
        SfLosHit *hit = (SfLosHit *)losHitsSorted[0];
        los[236] = 1;
        *(uint32_t *)(los + 232) = hit->distance;
        *(SfLosVec5 *)(los + 272) = *hit->gobj;
        *(SfLosVec4 *)(los + 240) = hit->point;
        *(SfLosVec4 *)(los + 256) = hit->normal;
    }
    for (i = 0; i < SF_LOS_SORTED_COUNT; i++) {
        SfLosHit *hit = (SfLosHit *)losHitsSorted[i];
        if (hit->distance > (uint32_t)losEndPointZ || hit->type != 2) {
            losBlocker = hit;
            return;
        }
        if (hit->distance < (uint32_t)(losEndPointZ + 20))
            losWindowArray[losWindowCount++] = hit->gobj->w[0];
    }
#undef SF_LOS_SORTED_COUNT
}


/* SF1 unit: upstream_named_reuse part 4 of 30 */
sint32 AddFaceToFaceList(uint32 object, uint32 node)
{
    uint32 head;
    FUNCTION_MARKER(0x800791E8u, "SCUS_942.40");
    SF_UPSTREAM_W32(node, 0u);
    head = SF_UPSTREAM_R32(SF_UPSTREAM_R32(object + 8u) + 40u);
    SF_UPSTREAM_W32(node + 4u, head);
    SF_UPSTREAM_W32(SF_UPSTREAM_R32(object + 8u) + 40u, node);
    head = SF_UPSTREAM_R32(node + 4u);
    if (head)
        SF_UPSTREAM_W32(head, node);
    return 1;
}


/* SF1 unit: counterpart_matches part 126 of 127 */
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


/* SF1 unit: main_a_retail part 182 of 278 */
/* FindBadCacheEntries: retail 0x8008005C, 208 bytes; prototype 0x8007F7DC (SIPHON.MAP). */
void FindBadCacheEntries(void)
{
    typedef struct { uint8_t opaque_00[12]; int32_t sector; int32_t pending; } SfTerrainCacheBlock;
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
#ifdef SF_PS1_MATCHING
    extern int16_t sfGabeSectorFar[] __asm__("gGabeSector");
    extern uint8_t *sfLevDataFar[] __asm__("gLevData");
#define SF_GABE_SECTOR sfGabeSectorFar[0]
#define SF_LEV_DATA sfLevDataFar[0]
#else
#define SF_GABE_SECTOR gGabeSector
#define SF_LEV_DATA gLevData
#endif
    int32_t i;
    int32_t sector;
    uint8_t *map = SF_LEV_DATA + (SF_GABE_SECTOR * 15 + 144);
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        SfTerrainCacheBlock *block = &((SfTerrainCacheBlock *)gTerrainCache)[i];
        sector = block->sector;
        if (block->pending <= 0 && sector != SF_GABE_SECTOR && !(uint8_t)FindSectorInNewMap((int16_t)sector, map, 1))
            DeactivateSector(sector);
    }
#undef SF_GABE_SECTOR
#undef SF_LEV_DATA
}

/* GetFuzzyDistancePoint2Point: retail 0x80079A70, 140 bytes; prototype 0x80079220 (SIPHON.MAP). */
int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

/* GameSysFuzzyDistPt2Pt: retail 0x8007FFD0, 140 bytes; prototype 0x8007F750 (SIPHON.MAP). */
int32_t GameSysFuzzyDistPt2Pt(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}


/* SF1 unit: collision_object_loop */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US 0x80079AFC, GobjCollideLoop. Team game_batch4.c and the permitted
 * MrSapps/UnfilteredSyphon 8950f27 gtegeo.c GobjCollideLoop.
 * FORCED: empty barriers and a volatile origin store preserve ray setup;
 * the bounds alias, hit slots and explicit record offsets preserve US layout. */
void GobjCollideLoop(void *gobj)
{
    typedef union { uint32_t v[4]; int32_t xyz[4]; } Vec;
    typedef struct { Vec lo, hi; } Bounds;
    typedef struct { uint32_t words[18]; uint32_t owner, tail; } Hit;
    extern uint32_t SfWord_8012D724;
    extern SfMatrix32 SfData_80130C98, SfData_8012DB60, GsWSMATRIX, SfLosReverseMatrix;
    extern uint32_t SfData_80116A34;
    extern int32_t losAnimFace[8];
    extern uint8_t losRay[32], gWeaponInfo[];
    extern int16_t gSysInfo;
    extern int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right);
    extern const char D_800122E4[];
    extern const Vec D_800122F0, D_80012300;
    extern const Vec D_80012310[2];
    extern void EGSDisplaySetAlternateViewpoint(uint8_t *matrix);
    extern void InitBxv(SfAddress model);
    extern void InitBxv2(void *box, void *model, int32_t pad, uint8_t raise);
    extern int32_t iCobjHandleCollisionBox_RegisterBox(uint8_t *target, uint8_t *owner, int32_t box, uint8_t solid);
    extern void LOSSetupGTEBoth(SfMatrix32 *matrix, SfMatrix32 *out);
    extern void LOSSetupGTE(uint8_t *frame);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *hit, void *ray);
    extern int32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z);
    extern void sub_80015364(uint8_t id, uint8_t priority, int32_t from, int32_t to,
                             int32_t d0, int32_t d1, int32_t d2, int32_t d3);
#define CO_WORD(addr) (*(uint32_t *)(uintptr_t)(addr))
#define CO_BYTE(addr) (*(uint8_t *)(uintptr_t)(addr))
#define CO_SHORT(addr) (*(int16_t *)(uintptr_t)(addr))
#define CO_FRAME ((uintptr_t)&SfData_80130C98)
#define CO_RAY ((uintptr_t)losRay)
#define CO_RUNTIME(anim) CO_WORD((uintptr_t)&gameObjectsInfo[(*(uint16_t *)((anim) + 20u)) & 0x3FFu] + 52u)
    uint32_t entity = (uintptr_t)gobj;
    uint32_t reverse;
    uint32_t node = SfWord_8012D724;
    uint32_t self = CO_WORD(entity + 8u);
    Hit front, back;
    Hit *hit;
    Vec pos, otherPos;
    uint32_t geometry[18];
    Bounds backup;
    uint32_t state, transform, anim, bounds, other, count = 0;
    uint32_t npcState;
    int32_t identity, offset, distance;
    uint8_t actor, expanded;
    uint32_t flags;

    GsSetProjection(50);
    pos.v[0] = CO_WORD(CO_WORD(CO_WORD(entity + 8u) + 12u) + 20u);
    pos.v[1] = CO_WORD(CO_WORD(CO_WORD(entity + 8u) + 12u) + 24u);
    pos.v[2] = CO_WORD(CO_WORD(CO_WORD(entity + 8u) + 12u) + 28u);
    pos.v[1] = 0u - pos.v[1];
    pos = *(Vec *)(CO_WORD(entity + 12u) + 268u);
    SfData_80130C98 = *(SfMatrix32 *)CO_WORD(self + 12u);
    CO_WORD(CO_FRAME + 24u) = 0u - 17u - pos.v[1];
    EGSDisplaySetAlternateViewpoint((uint8_t *)CO_FRAME);
    reverse = (uintptr_t)&SfLosReverseMatrix;
    __asm__("");
    losAnimFace[0] = 3;
    losAnimFace[2] = (uintptr_t)&losAnimFace[3];
    {
        uint32_t eyeX, eyeY, eyeZ, dirX, dirY, dirZ;
        eyeX = CO_WORD(CO_FRAME + 20u);
        eyeY = CO_WORD(CO_FRAME + 24u);
        eyeZ = CO_WORD(CO_FRAME + 28u);
        __asm__("");
        CO_WORD(CO_RAY) = eyeX;
        __asm__("");
        CO_WORD(CO_RAY + 8u) = eyeZ;
        dirX = CO_SHORT(CO_FRAME + 4u);
        dirY = CO_SHORT(CO_FRAME + 10u);
        dirZ = CO_SHORT(CO_FRAME + 16u);
        SfData_80116A34 = reverse;
        *(volatile uint32_t *)(CO_RAY + 4u) = eyeY;
        __asm__("");
        CO_WORD(CO_RAY + 4u) = 0u - eyeY;
        CO_WORD(CO_RAY + 16u) = dirX;
        CO_WORD(CO_RAY + 20u) = dirY;
        CO_WORD(CO_RAY + 24u) = dirZ;
        CO_WORD(CO_RAY + 20u) = 0u - CO_WORD(CO_RAY + 20u);
    }
    hit = &front;
    while (node) {
        anim = CO_WORD(node);
        bounds = CO_WORD(anim + 16u);
        flags = CO_BYTE(anim + 11u);
        if (anim == self || !(flags & 6u)) {
            node = CO_WORD(node + 8u);
            continue;
        }
        if (CO_WORD(bounds + 116u) == 0xFFFFFFFFu)
            InitBxv(bounds);
        otherPos.v[0] = CO_WORD(CO_WORD(anim + 12u) + 20u);
        otherPos.v[1] = CO_WORD(CO_WORD(anim + 12u) + 24u);
        otherPos.v[2] = CO_WORD(CO_WORD(anim + 12u) + 28u);
        otherPos.v[1] = 0u - otherPos.v[1];
        distance = GetFuzzyDistancePoint2Point(pos.xyz, otherPos.xyz);
        if (CO_SHORT(bounds + 58u) < distance) {
            node = CO_WORD(node + 8u);
            continue;
        }
        if (flags & 2u) {
            uint32_t boundView = bounds;
            other = CO_RUNTIME(anim);
            npcState = CO_BYTE(other + 34u);
            actor = npcState - 1u < 2u;
            expanded = npcState == 14u;
            if ((int32_t)count >= 10)
                EGSDebugAssert(1, 0, D_800122E4, 683);
            if (expanded) {
                CO_WORD(bounds + 16u) += 16u;
                CO_WORD(bounds + 24u) += 16u;
                CO_WORD(bounds) -= 16u;
                CO_WORD(bounds + 8u) -= 16u;
            } else if (actor) {
                int16_t index = CO_SHORT(other + 2u);
                uint32_t weaponId = gameObjectsInfo[index].opaque24[0];
                transform = CO_WORD((uintptr_t)gWeaponInfo + 4u + 32u * weaponId);
                {
                    Bounds templateBox;
                    templateBox.lo = D_800122F0;
                    templateBox.hi = D_80012300;
                    backup = *(Bounds *)boundView;
                    *(Bounds *)boundView = templateBox;
                }
                if (transform && ((CO_WORD(CO_WORD(other + 16u)) & 0x100u) || gSysInfo == 4)) {
                    if (!(CO_WORD(transform + 40u) & 0x04000000u))
                        EGSDebugAssert(1, 0, D_800122E4, 711);
                    CO_WORD(boundView + 24u) = (uint32_t)CO_SHORT(CO_WORD(transform + 32u) + 18u) + 16u;
                }
            }
            iCobjHandleCollisionBox_RegisterBox((uint8_t *)other, (uint8_t *)entity, count, flags & 4u);
            count++;
            if (expanded) {
                CO_WORD(boundView + 16u) -= 16u;
                CO_WORD(boundView + 24u) -= 16u;
                CO_WORD(boundView) += 16u;
                CO_WORD(boundView + 8u) += 16u;
            } else if (actor) {
                *(Bounds *)boundView = backup;
            }
            if (expanded)
                *(uint16_t *)(anim + 22u) = 1;
        }
        if (flags & 4u) {
            uint32_t target = CO_RUNTIME(anim);
            int32_t type;
            int16_t id = CO_SHORT(target + 2u);
            if (id != 666) {
                uint32_t index = gameObjectsInfo[id].definition_00;
                type = gameObjectsModelInfo[index].class_00;
            } else {
                type = 666;
            }
            if (type != 32) {
                if (type == 48 || type == 37 || type == 39 || type == 90)
                    offset = 1;
                else
                    offset = -50;
            } else {
                offset = -120;
            }
            LOSSetupGTEBoth((SfMatrix32 *)CO_WORD(anim + 12u), &SfLosReverseMatrix);
            hit->owner = anim;
            InitBxv2(geometry, (void *)bounds, offset, (CO_BYTE(anim + 11u) & 8u) != 0);
            if (!LOSRotBoxV(geometry, -666, hit, losRay))
                goto next_node;
            LOSSetupGTE((uint8_t *)&gEGSIdentityMatrix);
            if (!LOSCalculateZ(hit->words[8], hit->words[9], hit->words[10]))
                goto next_node;
            __builtin_memcpy(&backup, &SfData_8012DB60, sizeof(backup));
            SfData_8012DB60 = GsWSMATRIX;
            __builtin_memcpy(&GsWSMATRIX, &backup, sizeof(backup));
            LOSSetupGTEBoth((SfMatrix32 *)CO_WORD(anim + 12u), &SfLosReverseMatrix);
            /* US writes the back owner but passes the first hit again. */
            back.owner = anim;
            if (!LOSRotBoxV(geometry, -666, hit, losRay))
                goto next_node;
            LOSSetupGTE((uint8_t *)&gEGSIdentityMatrix);
            if (!LOSCalculateZ(hit->words[8], hit->words[9], hit->words[10]))
                goto next_node;
            {
                Vec push = D_80012310[0];
                if (target) {
                    state = CO_WORD(target + 12u);
                    if (state)
                        push = *(Vec *)(state + 388u);
                }
                if ((flags & 2u) && (push.v[0] || push.v[1] || push.v[2])) {
                    uint32_t move = CO_WORD(entity + 12u);
                    CO_WORD(move + 388u) += push.v[0];
                    CO_WORD(move + 392u) += push.v[1];
                    CO_WORD(move + 396u) += push.v[2];
                }
                identity = CO_SHORT(target + 2u);
                sub_80015364(26, 1, CO_SHORT(entity + 2u), identity, 0, 0, 0, 0);
            }
        }
    next_node:
        node = CO_WORD(node + 8u);
    }
#undef CO_RUNTIME
#undef CO_RAY
#undef CO_FRAME
#undef CO_SHORT
#undef CO_BYTE
#undef CO_WORD
}
#endif

/* SF1 unit: claude_main_r17_forced */
/* match-main round 17: FORCED rows (one routine per commit). Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x8007A49C: AnimateAimLimbsAtPoint (retail successor of the reconstruction's animate.c func_80079950, simple-mode aim tracking). Turns the spine, head and arms of a character towards slot->aimPoint, smoothing the angles kept in gobj->runtime->aim (per-limb ticks, previous root/spine angles in extra[]), with recoil and hit reactions (hit dots negated in action 8), one-handed upper arm/forearm/hand and two-handed hand/wrist chains. FORCED (27 constructs): asm_barrier x1 (after crouched = 0), block_barrier x5 (four empty/temp-only nesting levels and a (void)0 statement end), shaping_local x20 (15 AnimUse address-takes, 1 AnimSetS32 pointer store, 4 unused padding vectors), spelled_arithmetic x1 (the zero recoil kick pair); all reproduce gcc 2.7.2 temp-slot layout or scheduling (natural best 2570/3790 aligned words, local/proto/cand/r17n01.c). Types and helpers in include/sf/main_a_inline.h. PS1-only. */
#ifdef SF_PS1_MATCHING
void AnimateAimLimbsAtPoint(AnimSlot *slot) {
    AnimVec targetAng;
    AnimVec step;
    AnimVec rest;
    AnimMatrix rootM;
    AnimMatrix baseM;
    AnimMatrix boneM;
    AnimMatrix armM;
    AnimVec bonePos;
    AnimVec toTarget;
    AnimVec rootAng;
    AnimVec spineAng;
    AnimVec armAng;
    AnimVec spineOfs;
    AnimVec local;
    AnimMatrix rotM;
    AnimMatrix m;
    AnimMatrix restM;
    AnimVec spineAim;
    int32_t aimType;
    uint8_t twoHanded;
    uint8_t aiming;
    uint8_t recoil;
    uint8_t hit;
    AnimFrame *headBone;
    AnimFrame *foreArm;
    AnimFrame *hand;
    uint8_t turnBody;
    uint8_t crouched;
    AnimGobj *gobj;
    AnimVec *target;
    AnimAimState *aim;
    AnimMatrix *root;
    AnimFrame *base;
    AnimFrame *spine;
    AnimFrame *upperArm;
    AnimCharState *state;

    crouched = 0;
    __asm__("");  /* FORCED: asm_barrier - keeps the crouched = 0 store ahead of the first load */
    aiming = slot->aimRequest != 0;
    gobj = slot->gobj;
    aimType = slot->aimType;
    twoHanded = slot->aimTwoHanded;
    state = gobj->state;
    target = &slot->aimPoint;
    recoil = slot->recoil;
    hit = slot->hit;
    if (state->action == 1) {
        crouched = (state->flags >> 3) & 1;
    }
    spineAim = SfAnimZeroVec;
    if (gobj == NULL || gobj->runtime == NULL || gobj->runtime->aim == NULL) {
        return;
    }
    aim = gobj->runtime->aim;

    sfAn_EGSFrameUpdateHierarchy(gobj->anim->frame);
    root = gobj->anim->frame;
    base = gobj->anim->bones[14];
    spine = gobj->anim->bones[13];
    headBone = gobj->anim->bones[0];
    upperArm = gobj->anim->bones[11];
    foreArm = gobj->anim->bones[9];
    hand = gobj->anim->bones[8];
    GET_MATRIX_YUP(root, &rootM);
    AnimMatrixFacing(&rootM, &rootAng);
    rest.vx = -gobj->anim->restRot[13][0];
    rest.vy = gobj->anim->restRot[13][1];
    rest.vz = -gobj->anim->restRot[13][2];
    AnimRotMatrix(&rest, &restM);

    /* restart the smoothing of anything not updated last frame */
    if (sfAn_gSystemTick != aim->tick[0] + 1) {
        aim->ang[AIM_SPINE] = rootAng;
    }
    if (sfAn_gSystemTick != aim->tick[1] + 1) {
        aim->ang[AIM_HEAD] = rootAng;
    }
    if (sfAn_gSystemTick != aim->tick[2] + 1) {
        aim->ang[AIM_UPPER_ARM] = rootAng;
        aim->ang[AIM_FOREARM] = rootAng;
    }

    /* always 0 as written; the original tests it in several places */
    turnBody = 0;
    if (twoHanded && aimType != 2) {
        turnBody = aimType == 2;
    }

    GET_MATRIX_YUP(&base->local, &baseM);
    sfAn_MulMatrix0(&baseM, &restM, &boneM);
    AnimMatrixFlipXZ(&baseM);
    AnimMatrixFlipXZ(&boneM);

    /* spine */
    {
        AnimVec cur;
        AnimVec want;
        AnimVec ang;

        AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
        aim->tick[0] = sfAn_gSystemTick;
        AnimMatrixAngles(&boneM, &spineAng);
        AIM_ANGLES(upperArm, bonePos, toTarget, targetAng, target);
        targetAng.vx = 0;
        ANGLE_SUB(cur, aim->ang[AIM_SPINE], rootAng);
        ANGLE_SUB(want, targetAng, rootAng);
        if (twoHanded && aiming) {
            if (crouched) {
                int32_t yaw;

                if (want.vy >= 0) {
                    yaw = want.vy - 0x2E3;
                    if (yaw < 0) {
                        yaw = 0;
                    }
                } else {
                    yaw = want.vy + 0x2E3;
                    if (yaw > 0) {
                        yaw = 0;
                    }
                }
                want.vy = yaw;
            } else if (aimType == 1) {
                if (want.vy > 0) {
                    want.vy = want.vy / 3;
                } else if (want.vy < 0) {
                    want.vy = want.vy * 120 / 180;
                }
            }
        }
        spineAim = want;
        ANGLE_SUB(spineOfs, spineAng, rootAng);
        cur.vx += spineOfs.vx;
        cur.vy += spineOfs.vy;
        cur.vz += spineOfs.vz;
        want.vx += spineOfs.vx;
        want.vy += spineOfs.vy;
        want.vz += spineOfs.vz;
        if (recoil) {
            if (aimType == 2) {
                cur.vx -= 0x40;
                cur.vy += 0x63;
            } else {
                cur.vx -= 0x38;
                cur.vy += 0x63;
            }
        }
        if (!twoHanded || !aiming) {
            want = spineOfs;
        }
        if (hit) {
            AnimVec fwd;
            AnimVec side;
            AnimVec dir;
            {  /* FORCED: block_barrier - inner block only for temp-slot levels */
                AnimMatrix hitM;
                AnimSVec r;
                int32_t dot[2];
            ang.vx = aim->ang[AIM_SPINE].vx + spineOfs.vx;
            ang.vy = aim->ang[AIM_SPINE].vy + spineOfs.vy;
            ang.vz = aim->ang[AIM_SPINE].vz + spineOfs.vz;
            r.vx = -ang.vx;
            r.vy = ang.vy;
            r.vz = -ang.vz;
            sfAn_RotMatrixYXZ(&r, &hitM);
            side.vy = 0;
            hitM.m[0][1] = -hitM.m[0][1];
            hitM.m[1][2] = -hitM.m[1][2];
            hitM.m[1][0] = -hitM.m[1][0];
            hitM.m[2][1] = -hitM.m[2][1];
            fwd.vx = hitM.m[0][2];
            fwd.vy = hitM.m[1][2];
            fwd.vz = hitM.m[2][2];
            side.vx = hitM.m[2][2];
            side.vz = -hitM.m[0][2];
            dir = slot->hitDir;
            dot[0] = dir.vx * fwd.vx + dir.vy * fwd.vy + dir.vz * fwd.vz;
            dot[0] = SHIFT_DOWN(dot[0], 12);
            dot[1] = dir.vx * side.vx + dir.vy * side.vy + dir.vz * side.vz;
            AnimSetS32(&dot[1], SHIFT_DOWN(dot[1], 12));  /* FORCED: shaping_local - scalar store lets sched sink it under the state load */
            if (gobj->state->action == 8) {
                dot[1] = -dot[1];
                dot[0] = -dot[0];
            }
            if (dot[0] <= 0) {
                cur.vx -= 0x38;
                if (dot[1] > 0) {
                    cur.vy -= 0x71;
                } else {
                    cur.vy += 0x71;
                }
            } else {
                cur.vx += 0x71;
                if (dot[1] <= 0) {
                    cur.vy -= 0x71;
                } else {
                    cur.vy += 0x71;
                }
            }
            }
            (void)0;  /* FORCED: block_barrier - extra statement end (temp-slot level promotion) */
        }
        CLAMP(cur.vx, -0x2AA, 0x2AA);
        CLAMP(cur.vy, -0x271, 0x271);
        CLAMP(want.vx, -0x2AA, 0x2AA);
        CLAMP(want.vy, -0x271, 0x271);
        step.vx = want.vx - cur.vx;
        step.vy = want.vy - cur.vy;
        step.vz = want.vz - cur.vz;
        step.vx = SHIFT_DOWN(step.vx, 2);
        step.vy = SHIFT_DOWN(step.vy, 2);
        cur.vx += step.vx;
        cur.vy += step.vy;
        cur.vz += step.vz;
        aim->ang[AIM_SPINE].vx = cur.vx - spineOfs.vx;
        aim->ang[AIM_SPINE].vy = cur.vy - spineOfs.vy;
        aim->ang[AIM_SPINE].vz = cur.vz - spineOfs.vz;
        ANGLE_ADD(aim->ang[AIM_SPINE], aim->ang[AIM_SPINE], rootAng);
        aim->ang[AIM_SPINE].vz = 0;
        {
        AnimMatrix headRest;

        local.vz = 0;
        local.vx = cur.vx - spineOfs.vx;
        local.vy = cur.vy - spineOfs.vy;
        if (!turnBody) {
            AnimRotMatrix(&local, &rotM);
            sfAn_MulMatrix0(&rootM, &rotM, &m);
        } else {
            local.vy += rootAng.vy;
            AnimRotMatrix(&local, &m);
        }
        {
            rest.vx = -gobj->anim->restRot[14][0];
            rest.vy = gobj->anim->restRot[14][1];
            rest.vz = -gobj->anim->restRot[14][2];
            AnimRotMatrix(&rest, &headRest);
            sfAn_MulMatrix0(&m, &headRest, &m);
        }
        sfAn_MulMatrix0(&m, &restM, &m);
        AnimMatrixFlipXZ(&m);
        AnimMatrixFlipXZ(&m);
        sfAn_EGSFrameSetRotationMatrix(spine, 0, &m);
        AnimMatrixFlipXZ(&m);
        }
    }

    sfAn_EGSFrameUpdateNode(spine);
    GET_MATRIX_YUP(&spine->local, &boneM);
    AnimMatrixFlipXZ(&boneM);
    AnimMatrixFacing(&boneM, &spineAng);

    /* head */
    if (aiming) {
        AnimVec cur;
        AnimVec want;
        AnimVec drift;
        AnimVec ofs;

        AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&drift);  /* FORCED: shaping_local - address taken only for the frame layout */
        AnimUse(&ofs);  /* FORCED: shaping_local - address taken only for the frame layout */
        aim->tick[1] = sfAn_gSystemTick;
        sfAn_EGSFrameUpdateNode(headBone);
        AIM_ANGLES(headBone, bonePos, toTarget, targetAng, target);
        ANGLE_SUB(drift, spineAng, aim->extra[1]);
        ANGLE_SUB(cur, aim->ang[AIM_HEAD], aim->extra[1]);
        cur.vx -= drift.vx;
        cur.vy -= drift.vy;
        cur.vz -= drift.vz;
        ANGLE_SUB(ofs, spineAng, aim->ang[AIM_SPINE]);
        ANGLE_SUB(want, targetAng, aim->ang[AIM_SPINE]);
        want.vx -= ofs.vx;
        want.vy -= ofs.vy;
        want.vz -= ofs.vz;
        if (turnBody && spineAng.vx > 0) {
            AnimVec pos;
            int32_t distTarget;
            int32_t distHead;

            GET_POS_YUP(root, pos);
            sfAn_EGSGeometryINT_GetXZDistancePoint2Point(&pos, target, &distTarget);
            sfAn_EGSGeometryINT_GetXZDistancePoint2Point(&pos, &bonePos, &distHead);
            if (distTarget < distHead + 0x20) {
                want.vx = 0;
                want.vy = 0;
                want.vz = 0;
                want.vy = rootAng.vy - spineAng.vy;
                WRAP_ANGLE(want.vy);
            }
        }
        if (!slot->aimArg && slot->aimType) {
            cur.vx += 0x38;
        }
        if (recoil) {
            if (aimType != 2) {
                cur.vx += 0x1C;
                cur.vy += 0x31;
            } else {
                cur.vx += 0x40;
                cur.vy += 0x31;
            }
        }
        CLAMP(cur.vx, -0x2AA, 0x2AA);
        CLAMP(cur.vy, -0x31C, 0x31C);
        CLAMP(want.vx, -0x2AA, 0x2AA);
        CLAMP(want.vy, -0x31C, 0x31C);
        step.vx = want.vx - cur.vx;
        step.vy = want.vy - cur.vy;
        step.vz = want.vz - cur.vz;
        step.vx = SHIFT_DOWN(step.vx, 2);
        step.vy = SHIFT_DOWN(step.vy, 2);
        cur.vx += step.vx;
        cur.vy += step.vy;
        cur.vz += step.vz;
        ANGLE_ADD(aim->ang[AIM_HEAD], cur, spineAng);
        aim->ang[AIM_HEAD].vz = 0;
        AnimRotMatrix(&aim->ang[AIM_HEAD], &m);
        {
            AnimVec x, y, z;

            GET_COLUMNS(&m, x, y, z);
            NEGATE_VEC(x);
            NEGATE_VEC(z);
            SET_COLUMNS(&m, x, y, z);
        }
        sfAn_EGSFrameSetRotationMatrix(headBone, 0, &m);
        {
            AnimVec x, y, z;

            GET_COLUMNS(&m, x, y, z);
            NEGATE_VEC(x);
            NEGATE_VEC(z);
            SET_COLUMNS(&m, x, y, z);
        }
    }

    /* arms */
    if (aiming) {
        if (aimType == 1) {
            AnimVec unused;
            AnimVec prevArm;
            AnimVec cur;
            AnimVec want;
            AnimVec drift;
            AnimVec ofs;
            AnimVec elbow;
            int32_t bend;
            int32_t dist;

            /* one-handed: upper arm, forearm and hand */
            prevArm = aim->ang[AIM_UPPER_ARM];
            AnimUse(&unused);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&drift);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&ofs);  /* FORCED: shaping_local - address taken only for the frame layout */
            AnimUse(&elbow);  /* FORCED: shaping_local - address taken only for the frame layout */
            GET_POS_YUP(root, bonePos);
            toTarget.vx = target->vx - bonePos.vx;
            toTarget.vy = target->vy - bonePos.vy;
            toTarget.vz = target->vz - bonePos.vz;
            toTarget.vy -= 0xC0;
            VECTOR_ANGLES(toTarget, targetAng);
            /* FORCED: shaping_local (publisher r11) - this angle is never read: the computation and its frame store exist
               only because 'unused' is address-taken (AnimUse above); retail computes it. */
            ANGLE_SUB(unused, targetAng, rootAng);
            aim->tick[2] = sfAn_gSystemTick;
            sfAn_EGSFrameUpdateNode(upperArm);
            AIM_ANGLES(upperArm, bonePos, toTarget, targetAng, target);
            ANGLE_SUB(drift, spineAng, aim->extra[1]);
            ANGLE_SUB(cur, aim->ang[AIM_UPPER_ARM], aim->extra[1]);
            cur.vx -= drift.vx;
            cur.vy -= drift.vy;
            cur.vz -= drift.vz;
            ANGLE_SUB(ofs, spineAng, aim->ang[AIM_SPINE]);
            ANGLE_SUB(want, targetAng, aim->ang[AIM_SPINE]);
            want.vx -= ofs.vx;
            want.vy -= ofs.vy;
            want.vz -= ofs.vz;
            {  /* FORCED: block_barrier - empty nesting level (temp-slot levels) */
            {  /* FORCED: block_barrier - empty nesting level (temp-slot levels) */
            {
            AnimVec elbowDir;

            AIM_DELTA(upperArm, bonePos, elbowDir, target);
            elbowDir.vy -= 0x40;
            {  /* FORCED: block_barrier - empty nesting level (temp-slot levels) */
                {
                    AnimVec elbowAng;
                    AnimVec padE0;  /* FORCED: shaping_local - unused padding vector (frame layout) */
                    AnimVec padE1;  /* FORCED: shaping_local - unused padding vector (frame layout) */

            VECTOR_ANGLES(elbowDir, elbowAng);
            ANGLE_SUB(elbow, elbowAng, aim->ang[AIM_SPINE]);
                }
            }
            {
                int32_t v = DEG_TO_ANGLE(SF_AN_MIN(40, SF_AN_MAX(30 - ANGLE_TO_DEG(elbow.vy / 5), 20)));

                if (slot->aimArg) {
                    bend = v;
                } else if (elbow.vx < 0 && crouched) {
                    bend = 0xE3;
                } else {
                    bend = 0x71;
                }
            }
            if (elbow.vx < 0 && elbow.vy < 0) {
                int32_t t = -elbow.vy * 80 / 90 - 0x31C;
                int32_t lim;

                lim = 0x71;
                if (t < 0x72) {
                    lim = t;
                }
                if (want.vx + bend < lim) {
                    bend = lim - want.vx;
                }
            }
            want.vx += bend;
            want.vy += 0xAA;
            if (recoil) {
                cur.vx += 0xE;
                cur.vy += 0x1A;
            }
            CLAMP(cur.vx, -0x31C, 0x31C);
            CLAMP(cur.vy, -0x238, 0x638);
            CLAMP(want.vx, -0x31C, 0x31C);
            CLAMP(want.vy, -0x238, 0x638);
            step.vx = want.vx - cur.vx;
            step.vy = want.vy - cur.vy;
            step.vz = want.vz - cur.vz;
            step.vx = step.vx * 7 / 16;
            step.vy = step.vy * 7 / 16;
            cur.vx += step.vx;
            cur.vy += step.vy;
            cur.vz += step.vz;
            ANGLE_ADD(aim->ang[AIM_UPPER_ARM], cur, spineAng);
            aim->ang[AIM_UPPER_ARM].vz = -0x155;
            AnimRotMatrix(&aim->ang[AIM_UPPER_ARM], &m);
            AnimMatrixToArm(&m);
            sfAn_EGSFrameSetRotationMatrix(upperArm, 0, &m);
            AnimMatrixFromArm(&m);
            }
            }
            }

            sfAn_EGSFrameUpdateNode(upperArm);
            GET_MATRIX_YUP(&upperArm->local, &armM);
            AnimMatrixFromArm(&armM);
            AnimMatrixFacing(&armM, &armAng);
            sfAn_EGSFrameUpdateNode(foreArm);
            AIM_ANGLES(foreArm, bonePos, toTarget, targetAng, target);
            {
                AnimVec cur;
                AnimVec want;
                AnimVec armOfs;

                AnimUse(&cur);  /* FORCED: shaping_local - address taken only for the frame layout */
                AnimUse(&want);  /* FORCED: shaping_local - address taken only for the frame layout */
                AnimUse(&armOfs);  /* FORCED: shaping_local - address taken only for the frame layout */
                ANGLE_SUB(armOfs, armAng, prevArm);
                ANGLE_SUB(cur, aim->ang[AIM_FOREARM], prevArm);
                cur.vx -= armOfs.vx;
                cur.vy -= armOfs.vy;
                cur.vz -= armOfs.vz;
                ANGLE_SUB(want, targetAng, armAng);
                {
                AnimVec pos;

                GET_POS_YUP(&upperArm->local, pos);
                sfAn_EGSGeometry_GetFuzzyDistancePoint2Point(target, &pos, &dist);
                }
                if (dist < 0x61) {
                    want.vx = -bend;
                    want.vy = -0xAA;
                }
                if (recoil) {
                    cur.vx -= 0x55;
                    cur.vy += 0x1A;
                }
                CLAMP(cur.vx, -0x6AA, 0);
                CLAMP(cur.vy, -0x400, 0);
                CLAMP(want.vx, -0x6AA, 0);
                CLAMP(want.vy, -0x400, 0);
                step.vx = want.vx - cur.vx;
                step.vy = want.vy - cur.vy;
                step.vz = want.vz - cur.vz;
                step.vx = step.vx * 7 / 16;
                step.vy = step.vy * 7 / 16;
                cur.vx += step.vx;
                cur.vy += step.vy;
                cur.vz += step.vz;
                ANGLE_ADD(aim->ang[AIM_FOREARM], cur, armAng);
                aim->ang[AIM_FOREARM].vz = -0x2AA;
                AnimRotMatrix(&aim->ang[AIM_FOREARM], &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(y);
                    NEGATE_VEC(z);
                    SET_COLUMNS(&m, y, z, x);
                }
                sfAn_EGSFrameSetRotationMatrix(foreArm, 0, &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(x);
                    NEGATE_VEC(y);
                    SET_COLUMNS(&m, z, x, y);
                }
            }
            {
                sfAn_EGSFrameUpdateNode(hand);
                {
                    AnimVec handAng;

                    handAng = aim->ang[AIM_FOREARM];
                    handAng.vz = -0x400;
                    AnimRotMatrix(&handAng, &m);
                    {
                        AnimVec x, y, z;
                        GET_COLUMNS(&m, x, y, z);
                        NEGATE_VEC(y);
                        NEGATE_VEC(z);
                        SET_COLUMNS(&m, y, z, x);
                    }
                    sfAn_EGSFrameSetRotationMatrix(hand, 0, &m);
                    {
                        AnimVec x, y, z;
                        GET_COLUMNS(&m, x, y, z);
                        NEGATE_VEC(x);
                        NEGATE_VEC(y);
                        SET_COLUMNS(&m, z, x, y);
                    }
                }
            }
        } else if (aimType == 2) {
            AnimVec cur;
            AnimVec want;
            AnimVec ofs2;
            AnimFrame *wrist;
            int32_t dist;

            /* two-handed weapon: the hand bone leads, the wrist follows */
            aim->tick[2] = sfAn_gSystemTick;
            sfAn_EGSFrameUpdateNode(hand);
            AIM_ANGLES(hand, bonePos, toTarget, targetAng, target);
            ANGLE_SUB(ofs2, rootAng, aim->extra[0]);
            ANGLE_SUB(cur, aim->ang[AIM_UPPER_ARM], aim->extra[0]);
            cur.vx -= ofs2.vx;
            cur.vy -= ofs2.vy;
            cur.vz -= ofs2.vz;
            ANGLE_SUB(want, targetAng, rootAng);
            if (want.vy < 0 && spineAim.vy > 0x71) {
                want.vy += 0x1000;
            } else if (want.vy > 0 && spineAim.vy < -0x71) {
                want.vy -= 0x1000;
            }
            if (recoil) {
                cur.vx += 0;  /* FORCED: spelled_arithmetic - zero recoil kick kept as retail's load/add/store */
                cur.vy += 0;
            }
            CLAMP(cur.vx, -0x31C, 0x31C);
            CLAMP(cur.vy, -0x400, 0x400);
            CLAMP(want.vx, -0x31C, 0x31C);
            CLAMP(want.vy, -0x400, 0x400);
            step.vx = want.vx - cur.vx;
            step.vy = want.vy - cur.vy;
            step.vz = want.vz - cur.vz;
            step.vx = step.vx * 7 / 16;
            step.vy = step.vy * 7 / 16;
            cur.vx += step.vx;
            cur.vy += step.vy;
            cur.vz += step.vz;
            ANGLE_ADD(aim->ang[AIM_UPPER_ARM], cur, rootAng);
            aim->ang[AIM_UPPER_ARM].vz = -0x400;
            AnimRotMatrix(&aim->ang[AIM_UPPER_ARM], &m);
            {
                AnimVec x, y, z;
                GET_COLUMNS(&m, x, y, z);
                NEGATE_VEC(y);
                NEGATE_VEC(z);
                SET_COLUMNS(&m, y, z, x);
            }
            sfAn_EGSFrameSetRotationMatrix(hand, 0, &m);
            {
                AnimVec x, y, z;
                GET_COLUMNS(&m, x, y, z);
                NEGATE_VEC(x);
                NEGATE_VEC(y);
                SET_COLUMNS(&m, z, x, y);
            }

            {
                AnimVec handPos;
                AnimVec wristPos;
                AnimVec dir;
                AnimVec axis;

                wrist = gobj->anim->bones[3];
                sfAn_EGSFrameUpdateNode(wrist);
                GET_POS_YUP(&wrist->local, wristPos);
                GET_POS_YUP(&hand->local, handPos);
                axis.vx = m.m[0][2];
                axis.vy = m.m[1][2];
                axis.vz = m.m[2][2];
                axis.vx = sfAn_EGSMathFIXMul(axis.vx, 0x26);
                axis.vy = sfAn_EGSMathFIXMul(axis.vy, 0x26);
                axis.vz = sfAn_EGSMathFIXMul(axis.vz, 0x26);
                handPos.vx += axis.vx;
                handPos.vy += axis.vy;
                handPos.vz += axis.vz;
                sfAn_EGSGeometry_GetFuzzyDistancePoint2Point(&wristPos, &handPos, &dist);
                if (dist < 3) {
                    handPos.vx -= axis.vx;
                    handPos.vy -= axis.vy;
                    handPos.vz -= axis.vz;
                }
                dir.vx = handPos.vx - wristPos.vx;
                dir.vy = handPos.vy - wristPos.vy;
                dir.vz = handPos.vz - wristPos.vz;
                sfAn_EGSGeometry_VectorToRotationMatrix(&dir, 0, &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(x);
                    NEGATE_VEC(z);
                    SET_COLUMNS(&m, y, z, x);
                }
                sfAn_EGSFrameSetRotationMatrix(wrist, 0, &m);
                {
                    AnimVec x, y, z;
                    GET_COLUMNS(&m, x, y, z);
                    NEGATE_VEC(y);
                    NEGATE_VEC(z);
                    SET_COLUMNS(&m, z, x, y);
                }
            }
        } else {
            rest.vx = -gobj->anim->restRot[11][0];
            rest.vy = gobj->anim->restRot[11][1];
            rest.vz = -gobj->anim->restRot[11][2];
            sfAn_EGSFrameSetRotationParentYXZ(upperArm, &rest);
            rest.vx = -gobj->anim->restRot[9][0];
            rest.vy = gobj->anim->restRot[9][1];
            rest.vz = -gobj->anim->restRot[9][2];
            sfAn_EGSFrameSetRotationParentYXZ(foreArm, &rest);
            rest.vx = -gobj->anim->restRot[8][0];
            rest.vy = gobj->anim->restRot[8][1];
            rest.vz = -gobj->anim->restRot[8][2];
            sfAn_EGSFrameSetRotationParentYXZ(hand, &rest);
        }
    }
    sfAn_EGSFrameUpdateHierarchy(gobj->anim->frame);
    aim->extra[0] = rootAng;
    aim->extra[1] = spineAng;
}
#endif

/* 0x8007F650: AnimateAimArmPose (retail successor of the reconstruction's animate.c func_8007E650, aim-mode pose helper). AnimateProcess sets slot->unk00 to its paused flag and calls this for non-zero slot modes. When paused, it applies recoil and hit kicks to the spine and head bones and stores the clamped aim angle in slot->aimAngle. Otherwise it rotates the aiming arm bone (11 one-handed, 8 two-handed) to that stored angle and updates the frame hierarchy. FORCED (4 constructs): block_barrier x1 (six empty loop levels around the aimAngle store), shaping_local x2 (the two-word facing array and an unused 16-byte vector), spelled_arithmetic x1 (the negate-twice recoil and hit kicks). Each is marked below. Natural best 535/542 words. A later cleanup should replace them. Types and helpers in include/sf/main_a_inline.h. PS1-only. */
#ifdef SF_PS1_MATCHING
void AnimateAimArmPose(AnimSlot *slot) {
    AnimVec spineOfs;
    AnimVec headOfs;
    AnimVec forward;
    int32_t facing[2]; /* FORCED: shaping_local - only facing[0] is used; the array keeps it in a stack slot */
    uint8_t aiming;
    AnimGobj *gobj;
    int32_t aimType;
    int32_t kick;
    uint8_t paused;

    gobj = slot->gobj;
    paused = slot->unk00;
    if (!((gobj->unk22 == 1 || gobj->unk22 == 2) && (gobj->anim->master->flags & 0x400000) &&
          !(gobj->anim->flags & 0x10) && gobj->runtime)) {
        return;
    }
    spineOfs = SfAnimZeroVec;
    headOfs = SfAnimZeroVec;
    aimType = slot->aimType;
    aiming = 0;
    if (slot->aimRequest) {
        aiming = aimType == 1 || aimType == 2;
    }
    /* Facing direction: the root frame's third column, with Y negated */
    forward.vx = gobj->anim->frame->m[0][2];
    forward.vy = gobj->anim->frame->m[1][2];
    forward.vz = gobj->anim->frame->m[2][2];
    forward.vy = -forward.vy;
    if (paused) {
        /* Pass 1: accumulate recoil, hit and aim offsets for the spine and head bones */
        if (slot->recoilTime && aiming) {
            /* FORCED: spelled_arithmetic - the negated constants and the negate keep retail's subtraction */
            kick = -0x4F;
            if (aimType == 1) {
                kick = -0x38;
            }
            kick = -kick;
            kick = (kick * slot->recoilTime) / 10;
            spineOfs.vx += kick;
            if (aimType == 1) {
                kick = 0x4F;
                headOfs.vx += (slot->recoilTime * kick) / 10;
            }
        }
        if (slot->hitTime) {
            /* The spine kick's sign follows the hit direction's dot product with the facing direction */
            kick = -0xAA;
            facing[0] = (uint32_t)slot->hitDir.vx * forward.vx + (uint32_t)slot->hitDir.vz * forward.vz;
            if (facing[0] > 0) {
                kick = 0xAA;
            }
            kick = -kick;
            kick = (kick * slot->hitTime) / 10;
            spineOfs.vx += kick;
        }
        if (aiming) {
            if (slot->unk14 == 2) {
                AnimVec bonePos;
                AnimVec delta;
                AnimVec ang;
                AnimVec cur;
                AnimVec diff;
                AnimFrame *bone;

                /* aiming guarantees aimType is 1 (one-handed) or 2 (two-handed), so bone is set */
                bone = 0;
                cur = SfAnimZeroVec;
                if (aimType == 1) {
                    bone = gobj->anim->bones[11];
                } else if (aimType == 2) {
                    bone = gobj->anim->bones[8];
                }
                bonePos.vx = bone->local.t[0];
                bonePos.vy = bone->local.t[1];
                bonePos.vz = bone->local.t[2];
                bonePos.vy = 0u - (uint32_t)bonePos.vy;
                delta.vx = slot->aimPoint.vx - (uint32_t)bonePos.vx;
                delta.vy = slot->aimPoint.vy - (uint32_t)bonePos.vy;
                delta.vz = slot->aimPoint.vz - (uint32_t)bonePos.vz;
                ang.vy = sfAn_ratan2(delta.vx, delta.vz);
                sfAn_EGSGeometryINT_VectorGetAngleFromXZPlane(&delta, &ang);
                ang.vz = 0;
                cur.vy = sfAn_ratan2(forward.vx, forward.vz);
                diff.vx = ang.vx - cur.vx;
                WRAP_ANGLE(diff.vx);
                diff.vy = ang.vy - cur.vy;
                WRAP_ANGLE(diff.vy);
                diff.vz = ang.vz - cur.vz;
                WRAP_ANGLE(diff.vz);
                /* Turn at most 45 degrees either side of the facing direction */
                if (diff.vy < -0x200) {
                    diff.vy = -0x200;
                } else if (diff.vy > 0x200) {
                    diff.vy = 0x200;
                }
                if (aimType == 2) {
                    spineOfs.vx += -diff.vx / 2;
                }
                ang.vx = cur.vx + diff.vx;
                ang.vy = cur.vy + diff.vy;
                ang.vz = cur.vz + diff.vz;
                if (aimType == 1) {
                    ang.vx += 0x38;
                }
                ang.vz -= 0x400;
                /* FORCED: block_barrier - six empty loop levels raise slot's use weight so gcc 2.7.2
                 * gives slot s0 and aiming s1 as retail does (one to five levels leave them swapped) */
                do {
                do {
                do {
                do {
                do {
                do {
                slot->aimAngle = ang;
                } while (0);
                } while (0);
                } while (0);
                } while (0);
                } while (0);
                } while (0);
            } else {
                aiming = 0;
            }
        }
        if (spineOfs.vx != 0 || spineOfs.vy != 0 || spineOfs.vz != 0) {
            {
            AnimVec rot;

            rot.vx = -gobj->anim->restRot[13][0];
            rot.vy = gobj->anim->restRot[13][1];
            rot.vz = -gobj->anim->restRot[13][2];
            rot.vx += spineOfs.vx;
            rot.vy += spineOfs.vy;
            rot.vz += spineOfs.vz;
            sfAn_EGSFrameSetRotationParentYXZ(gobj->anim->bones[13], &rot);
            }
        }
        if (headOfs.vx != 0 || headOfs.vy != 0 || headOfs.vz != 0 || (aiming && aimType == 1)) {
            AnimVec rot;

            rot.vx = 0x71;
            rot.vy = 0;
            rot.vz = 0;
            rot.vx += headOfs.vx;
            rot.vy += headOfs.vy;
            rot.vz += headOfs.vz;
            sfAn_EGSFrameSetRotationParentYXZ(gobj->anim->bones[9], &rot);
        }
    } else {
        /* Pass 2: point the aiming arm along the stored aim angle, then refresh the hierarchy */
        if (aiming) {
            AnimVec unused; /* FORCED: shaping_local - 16 bytes that put m and ang at retail's stack offsets */
            AnimMatrix m;
            AnimVec ang;
            AnimFrame *bone;

            bone = 0;
            ang = slot->aimAngle;
            if (aimType == 1) {
                bone = gobj->anim->bones[11];
            } else if (aimType == 2) {
                bone = gobj->anim->bones[8];
            }
            /* Only m.m is written here. m.t stays indeterminate; see the 8007F650 note in docs/BYTEMATCH.md */
            AnimRotMatrix(&ang, &m);
            if (aimType == 1) {
                goto toArm;
            }
            if (aimType == 2) {
                AnimVec x, y, z;

            toArm:
                GET_COLUMNS(&m, x, y, z);
                NEGATE_VEC(y);
                NEGATE_VEC(z);
                SET_COLUMNS(&m, y, z, x);
            }
            if (bone->world == 0) {
                bone->local.m[0][0] = m.m[0][0];
                bone->local.m[0][1] = -m.m[0][1];
                bone->local.m[0][2] = m.m[0][2];
                bone->local.m[1][0] = -m.m[1][0];
                bone->local.m[1][1] = m.m[1][1];
                bone->local.m[1][2] = -m.m[1][2];
                bone->local.m[2][0] = m.m[2][0];
                bone->local.m[2][1] = -m.m[2][1];
                bone->local.m[2][2] = m.m[2][2];
            } else {
                sfAn_EGSFrameSetRotationMatrix(bone, 0, &m);
            }
        }
        sfAn_EGSFrameUpdateHierarchy(gobj->anim->frame);
    }
}
#endif

/* SF1 unit: demo_map_matches part 223 of 270 */
/* Retail 0x8007DFD4, 832 bytes. Animation aiming-mode selector. The
 * prototype-oriented animate.c counterpart is unnamed func_8007D120, so the
 * authored retail address name is retained. Rejects actions 7/9 and flagged
 * states, then chooses aim type/two-handedness from the action, weapon class
 * and pose. The weapon lookup preserves its byte class and flags24 fallback.
 * Retail action 8 additionally excludes weapon kinds 19 and 20 when enabling
 * aiming; fallback kind 0 remains allowed in that action. The final flag can
 * clear aim type 1. Plain nested branches preserve the original code without
 * a goto. Local record/type/member names are authored views and receive no
 * independent Data credit. Native drafts and shared headers are unchanged.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t AnimateSelectAimMode(void *record)
{
    typedef struct SfAimClass { uint8_t opaque00[36]; uint32_t flags24; uint8_t opaque28[36]; } SfAimClass;
    typedef struct SfAimCharState { uint32_t flags; uint8_t opaque04[4]; uint8_t action,weaponPose; } SfAimCharState;
    typedef struct SfAimCharacter { uint8_t opaque00[2]; int16_t id; uint8_t opaque04[12]; SfAimCharState *state; } SfAimCharacter;
    typedef struct SfAimSlot { uint8_t opaque00[4]; SfAimCharacter *gobj; uint8_t opaque08[32]; int32_t aimType; uint8_t twoHanded; } SfAimSlot;
    extern SfAimClass *sfAimInfo __asm__("gameObjectsInfo");
#define SF_AIM_CLASS(id) (*(uint8_t *)&sfAimInfo[id].flags24)
#define SF_AIM_KIND(id) (sfAimInfo[id].flags24 & 0x3000)
#define SF_AIM_WEAPON(id) (SF_AIM_CLASS(id) != 0 ? SF_AIM_CLASS(id) : SF_AIM_KIND(id) != 0x1000 ? (SF_AIM_KIND(id) == 0x2000 ? 20 : 0) : 19)
    SfAimSlot *slot = record;
    SfAimCharState *state = slot->gobj->state;
    SfAimCharState *pose;
    if (state->action==7) return 0;
    if (state->flags&0x2000) return 0;
    if (state->action==9 || (state->flags&0x400)) return 0;
    if (state->action==8) {
        if ((state->flags&0x200000) && SF_AIM_WEAPON(slot->gobj->id)!=19 && SF_AIM_WEAPON(slot->gobj->id)!=20) {
            slot->aimType = 1; slot->twoHanded = 0;
        } else {slot->aimType = 0; slot->twoHanded = 0;}
    } else {
        if (SF_AIM_WEAPON(slot->gobj->id)==0 || SF_AIM_WEAPON(slot->gobj->id)==19 || SF_AIM_WEAPON(slot->gobj->id)==20) {
            if (slot->gobj->state->action==2 && !(slot->gobj->state->flags&2)) {slot->aimType = 0; slot->twoHanded = 0;}
            else {slot->aimType = 0; slot->twoHanded = 1;}
        } else {
            pose = slot->gobj->state;
            if (pose->weaponPose==2 || (pose->weaponPose==6 && (pose->flags&2))) {slot->aimType = 1; slot->twoHanded = 1;}
            else if (pose->weaponPose==6) {slot->aimType = 1; slot->twoHanded = 0;}
            else if (pose->weaponPose==3 || (pose->weaponPose==7 && (pose->flags&2))) {slot->aimType = 2; slot->twoHanded = 1;}
            else if (pose->weaponPose==7) {slot->aimType = 2; slot->twoHanded = 0;}
            else {slot->aimType = 0; slot->twoHanded = 0;}
        }
    }
    if ((slot->gobj->state->flags&0x1000000) && slot->aimType == 1) slot->aimType = 0;
    return 1;
#undef SF_AIM_WEAPON
#undef SF_AIM_KIND
#undef SF_AIM_CLASS
}
#endif


/* SF1 unit: claude_main_r18_forced part 14 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x8007E314: AnimateProcess, team g14 and UnfilteredSyphon animate.c.
 * FORCED: scratch_call_asm for both pose calls, shaping_local pause and
 * comparison snapshots, duplicate_alias and offset_arithmetic for the
 * LOS output. The aim request begins at slot +12 and the point at +24. */
void AnimateProcess(uint8_t paused)
{
    extern AnimSlot SfAnimateSlots[];
    extern uint8_t SfAnimateAimRequests[];
    extern uint8_t AnimateSelectAimMode(void *slot);
    extern void AnimateAimLimbsAtPoint(AnimSlot *slot);
    extern void AnimateAimArmPose(AnimSlot *slot);
    extern void PlayerEdgeGrabWithLeftHand(uint8_t *gobj);
    int32_t i;
    AnimGobj *gobj;
    uint8_t action;
    int32_t p = paused;

    i = 0;
    do {
        AnimSlot *slot = &SfAnimateSlots[i];
        gobj = SfAnimateSlots[i].gobj;
        if (!SfAnimateSlots[i].active)
            continue;
        if (SfAnimateSlots[i].aimRequest) {
            if ((gobj->unk22 == 1 || gobj->unk22 == 2) && (gobj->anim->master->flags & 0x400000) &&
                !(gobj->anim->flags & 0x10) && gobj->runtime) {
                int32_t one = 1;
                if (SfAnimateSlots[i].unk14 == one) {
                    sfAn_LOSGetGobjLOSTestPoint((void *)SfAnimateSlots[i].aimPoint.vx,
                        (AnimVec *)((uintptr_t)SfAnimateAimRequests + 12 + i * sizeof(AnimSlot)));
                }
                if (AnimateSelectAimMode(slot) == one) {
                    if (SfAnimateSlots[i].mode == 0) {
                        if (p && !(SfAnimateSlots[i].gobj->state->flags & 0x20000)) {
                            AnimateAimLimbsAtPoint(slot);
                            if (gobj->state->action == 8)
                                PlayerEdgeGrabWithLeftHand((uint8_t *)SfAnimateSlots[i].gobj);
                        }
                    } else {
                        SfAnimateSlots[i].unk00 = paused;
                        SF_SPAD_CALL1(AnimateAimArmPose, slot);
                    }
                }
            }
        } else {
            action = gobj->state->action;
            if (action == 5 || action == 6 || action == 9)
                goto timers;
            if (SfAnimateSlots[i].mode == 0) {
                if (p)
                    AnimateAimLimbsAtPoint(slot);
            } else {
                SfAnimateSlots[i].unk00 = paused;
                SF_SPAD_CALL1(AnimateAimArmPose, slot);
            }
        }
timers:
        if (p)
            continue;
        if (SfAnimateSlots[i].aimRequest > 0)
            SfAnimateSlots[i].aimRequest--;
        if (SfAnimateSlots[i].recoilTime > 0)
            SfAnimateSlots[i].recoilTime--;
        if (SfAnimateSlots[i].hitTime > 0)
            SfAnimateSlots[i].hitTime--;
        SfAnimateSlots[i].recoil = 0;
        SfAnimateSlots[i].hit = 0;
        if (SfAnimateSlots[i].aimRequest == 0 &&
            (SfAnimateSlots[i].mode == 0 || (SfAnimateSlots[i].recoilTime == 0 && SfAnimateSlots[i].hitTime == 0))) {
            SfAnimateSlots[i].active = 0;
        }
    } while (++i < ANIM_SLOT_MAX);
}
#endif

/* SF1 unit: demo_map_matches part 256 of 270 */
#ifdef SF_PS1_MATCHING
void AnimateDeactivateAllSlots(void)
{
    extern uint8_t SfAnimateSlots[7 * 96];
    int32_t offset;

    for (offset = 6 * 96; offset >= 0; offset -= 96)
        SfAnimateSlots[offset + 1] = 0;
}
#endif


/* SF1 unit: demo_map_matches part 116 of 270 */
/* 0x8007E6CC: SfAnimateGobjRecoilSlot (authored name already used by existing callers; counterpart is an unnamed static in the prototype (UnfilteredSyphon animate.c func_8007D6CC; the counterpart target list mislabels it AnimateInit)). Starts a recoil animation slot for a game object: finds the object's slot (or a free one) among the seven 96-byte SfAnimateSlots entries and initialises its aim and recoil state, as the prototype's unnamed animate.c helper does. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *mode)
{
    typedef struct SfAnimSlot {
        uint8_t opaque00;
        uint8_t active;
        uint8_t opaque02[2];
        void *gobj;
        uint8_t mode;
        uint8_t opaque09[3];
        int32_t aimRequest;
        uint8_t aimArg;
        uint8_t opaque11[47];
        uint8_t recoil;
        uint8_t opaque41[3];
        int32_t recoilTime;
        uint8_t hit;
        uint8_t opaque49[3];
        int32_t hitTime;
        uint8_t opaque50[16];
    } SfAnimSlot;
    extern SfAnimSlot SfAnimateSlots[7];
    int32_t i;
    uint8_t m;

    if (gobj == 0) {
        return -1;
    }
    for (i = 0; i < 7; i++) {
        if (gobj == SfAnimateSlots[i].gobj && SfAnimateSlots[i].active) {
            if (SfAnimateSlots[i].mode == 1) {
                if (*mode == 0) {
                    SfAnimateSlots[i].mode = *mode;
                    SfAnimateSlots[i].recoilTime = 0;
                    SfAnimateSlots[i].hitTime = 0;
                }
                return i;
            }
            *mode = SfAnimateSlots[i].mode;
            return i;
        }
    }
    for (i = 0; i < 7; i++) {
        if (!SfAnimateSlots[i].active) {
            break;
        }
    }
    if (i >= 7) {
        return -1;
    }
    SfAnimateSlots[i].active = 1;
    SfAnimateSlots[i].gobj = gobj;
    m = *mode;
    SfAnimateSlots[i].aimRequest = 0;
    SfAnimateSlots[i].aimArg = 1;
    SfAnimateSlots[i].recoil = 0;
    SfAnimateSlots[i].recoilTime = 0;
    SfAnimateSlots[i].hit = 0;
    SfAnimateSlots[i].hitTime = 0;
    SfAnimateSlots[i].mode = m;
    return i;
}
#endif


/* SF1 unit: counterpart_matches part 28 of 127 */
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


/* SF1 unit: main_a_retail part 52 of 278 */
/* AnimateGobjRequestShotRecoil: retail 0x8007EAA8, 144 bytes; prototype 0x8007DAA8 (SIPHON.MAP). */
void AnimateGobjRequestShotRecoil(void * gobj, uint8_t heavy)
{
    extern int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *heavy);
    extern SfAnimateRecoilEntry SfAnimateRecoilTable[];
    int32_t slot = SfAnimateGobjRecoilSlot(gobj, &heavy);
    if (slot >= 0) {
        if (heavy)
            SfAnimateRecoilTable[slot].recoil_ticks_04 = 10;
        else
            SfAnimateRecoilTable[slot].recoil_ticks_04 = 0;
        SfAnimateRecoilTable[slot].recoil_active_00 = 1;
    }
}


/* SF1 unit: main_a_retail part 168 of 278 */
/* AnimateGobjRequestHit: retail 0x8007EB38, 208 bytes; prototype 0x8007DB38 (SIPHON.MAP). */
void AnimateGobjRequestHit(void * gobj, SfAnimateHitDirection *direction, uint8_t hit)
{
    extern int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *heavy);
    extern SfAnimateRecoilEntry SfAnimateRecoilTable[];
    int32_t slot = SfAnimateGobjRecoilSlot(gobj, &hit);
    if (slot >= 0) {
        if (hit)
            SfAnimateRecoilTable[slot].hit_ticks_0c = 10;
        else
            SfAnimateRecoilTable[slot].hit_ticks_0c = 0;
        SfAnimateRecoilTable[slot].hit_active_08 = 1;
        SfAnimateRecoilTable[slot].hit_direction_10 = *direction;
        GTEMath_VectorNormal((uint32_t)(uintptr_t)&SfAnimateRecoilTable[slot].hit_direction_10,
                             (uint32_t)(uintptr_t)&SfAnimateRecoilTable[slot].hit_direction_10);
    }
}


/* SF1 unit: main_a_retail part 207 of 278 */
/* AnimateGobj: retail 0x8007EC08, 80 bytes; prototype 0x8007DC08 (SIPHON.MAP). */
void AnimateGobj(void *gobj, uint8_t animation, uint8_t heavy)
{
    extern int32_t SfAnimateGobjRecoilSlot(void *gobj, uint8_t *heavy);
    extern SfAnimateRecoilEntry SfAnimateRecoilTable[];
    int32_t slot = SfAnimateGobjRecoilSlot(gobj, &heavy);
    /* Byte 33 of the preceding 96-byte table entry (exact field of the original layout unknown). */
    if (slot >= 0)
        ((uint8_t *)SfAnimateRecoilTable)[slot * 96 - 63] = animation;
}


/* SF1 unit: main_a_retail part 268 of 278 */
/* iAnimateFrameSaveOffLocalMatrix: retail 0x8007EC58, 192 bytes. Name from SF2 disc 8.1 SYPHON.MAP
 * at 0x8009EE08. The same 192 bytes occur once in the SF1 prototype, at 0x8007DC58. */
uint32_t iAnimateFrameSaveOffLocalMatrix(const uint8_t *frame, uint8_t *output)
{
    typedef struct MatrixChunk { uint32_t words[4]; } MatrixChunk;
#ifdef SF_HOST_TEST
    extern void *sf_draft_guest_ptr(uint32_t address);
    const uint8_t *source = (const uint8_t *)sf_draft_guest_ptr(*(const uint32_t *)(frame + 0x20));
#else
    const uint8_t *source = (const uint8_t *)(uintptr_t)*(const uint32_t *)(frame + 0x20);
#endif
    uint16_t *rotation = (uint16_t *)output;
#ifdef SF_PS1_MATCHING
    register uint32_t current __asm__("$2");
    register uint32_t even __asm__("$3");
    register uint32_t translation_x __asm__("$4");
#else
    uint32_t current, even, translation_x;
#endif
    *(MatrixChunk *)output = *(const MatrixChunk *)source;
    *(MatrixChunk *)(output + 0x10) = *(const MatrixChunk *)(source + 0x10);
    current = rotation[0];
    even = rotation[2];
    translation_x = *(const uint32_t *)(output + 0x14);
    *(volatile uint16_t *)(output + 0) = (uint16_t)current;
    current = rotation[1];
    *(volatile uint16_t *)(output + 4) = (uint16_t)even;
    even = rotation[4];
    current = 0u - current;
    *(volatile uint16_t *)(output + 2) = (uint16_t)current;
    current = rotation[3];
    *(volatile uint16_t *)(output + 8) = (uint16_t)even;
    even = rotation[6];
    current = 0u - current;
    *(volatile uint16_t *)(output + 6) = (uint16_t)current;
    current = rotation[5];
    *(volatile uint16_t *)(output + 0x0c) = (uint16_t)even;
    even = rotation[8];
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0a) = (uint16_t)current;
    current = rotation[7];
    *(volatile uint16_t *)(output + 0x10) = (uint16_t)even;
    even = *(const uint32_t *)(output + 0x1c);
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0e) = (uint16_t)current;
    current = *(const uint32_t *)(output + 0x18);
    *(volatile uint32_t *)(output + 0x14) = translation_x;
    *(volatile uint32_t *)(output + 0x1c) = even;
    current = 0u - current;
    *(uint32_t *)(output + 0x18) = current;
    return current;
}


/* SF1 unit: main_a_retail part 275 of 278 */
/* iAnimateFrameRestoreLocalMatrix: retail 0x8007ED18, 696 bytes. The SF1 prototype body
 * at 0x8007DD18 differs only in two calls and two jumps. The name comes from the
 * SF2 disc 8.1 SYPHON.MAP at 0x8009EEC8. */
uint32_t iAnimateFrameRestoreLocalMatrix(uint8_t *frame, SfTransformMatrix *saved, SfTransformMatrix *current)
{
    SfTransformMatrix m;
    SfTransformVector4 pos;
    SfTransformVector4 savedPos;
    SfTransformVector4 currentPos;

#ifdef SF_HOST_TEST
    extern void *sf_draft_guest_ptr(uint32_t address);
    m = *(SfTransformMatrix *)sf_draft_guest_ptr(*(uint32_t *)(frame + 0x20));
#else
    m = **(SfTransformMatrix **)(frame + 0x20);
#endif
    /* Mirror Y, retaining the original stores to unchanged components. */
    m.m[0][0] = m.m[0][0];
    m.m[0][1] = (int16_t)-m.m[0][1];
    m.m[0][2] = m.m[0][2];
    m.m[1][0] = (int16_t)-m.m[1][0];
    m.m[1][1] = m.m[1][1];
    m.m[1][2] = (int16_t)-m.m[1][2];
    m.m[2][0] = m.m[2][0];
    m.m[2][1] = (int16_t)-m.m[2][1];
    m.m[2][2] = m.m[2][2];
    m.t[0] = m.t[0];
    m.t[1] = 0u - m.t[1];
    m.t[2] = m.t[2];
#ifdef SF_PS1_MATCHING
    /* The PS1 code compares the first eight rotation components in pairs. */
    if (*(int32_t *)&m.m[0][0] == *(int32_t *)&saved->m[0][0] &&
        *(int32_t *)&m.m[0][2] == *(int32_t *)&saved->m[0][2] &&
        *(int32_t *)&m.m[1][1] == *(int32_t *)&saved->m[1][1] &&
        *(int32_t *)&m.m[2][0] == *(int32_t *)&saved->m[2][0] &&
        m.m[2][2] == saved->m[2][2])
#else
    if (m.m[0][0] == saved->m[0][0] && m.m[0][1] == saved->m[0][1] &&
        m.m[0][2] == saved->m[0][2] && m.m[1][0] == saved->m[1][0] &&
        m.m[1][1] == saved->m[1][1] && m.m[1][2] == saved->m[1][2] &&
        m.m[2][0] == saved->m[2][0] && m.m[2][1] == saved->m[2][1] &&
        m.m[2][2] == saved->m[2][2])
#endif
    {
        EGSFrameSetRotationMatrixParent((SfFrame *)frame, current);
    } else {
        current->m[0][0] = m.m[0][0];
        current->m[0][1] = m.m[0][1];
        current->m[0][2] = m.m[0][2];
        current->m[1][0] = m.m[1][0];
        current->m[1][1] = m.m[1][1];
        current->m[1][2] = m.m[1][2];
        current->m[2][0] = m.m[2][0];
        current->m[2][1] = m.m[2][1];
        current->m[2][2] = m.m[2][2];
    }
    pos.x = m.t[0];
    pos.y = m.t[1];
    pos.z = m.t[2];
    savedPos.x = saved->t[0];
    savedPos.y = saved->t[1];
    savedPos.z = saved->t[2];
    currentPos.x = current->t[0];
    currentPos.y = current->t[1];
    currentPos.z = current->t[2];
    if (pos.x == savedPos.x || pos.y == savedPos.y || pos.z == savedPos.z) {
        if (pos.x == savedPos.x) pos.x = currentPos.x;
        if (pos.y == savedPos.y) pos.y = currentPos.y;
        if (pos.z == savedPos.z) pos.z = currentPos.z;
        EGSFrameSetPositionParent((SfFrame *)frame, (const SfVector3 *)&pos);
    }
    current->t[0] = pos.x;
    current->t[1] = pos.y;
    current->t[2] = pos.z;
    return current->t[2];
}


/* SF1 unit: demo_map_matches part 153 of 270 */
/* 0x8007EFD0: AnimateGobjElectrocute (placeholder name kept because existing drafts bind it by this name; the prototype SIPHON.MAP names the counterpart AnimateGobjElectrocute (animate.c)). Electrocution animation: on first use saves the local matrices of three body frames, then each tick restores them, applies small random X/Y/Z rotation jitter to each frame (scaled by the effect intensity), rebuilds the frame matrices and updates the hierarchy; when the effect ends it restores the saved matrices and clears the active state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void AnimateGobjElectrocute(void *gobjArg)
{
    typedef struct SfAeMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfAeMat;
    typedef struct SfAeVec { int32_t vx, vy, vz, pad; } SfAeVec;
    typedef struct SfAeMaster { uint8_t pad00[40]; int32_t flags; } SfAeMaster;
    typedef struct SfAeAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        void *frame;
        SfAeMaster *master;
        uint8_t pad14[4];
        SfAeMat **bones;
        uint8_t pad1c[8];
        int16_t (*restRot)[4];
    } SfAeAnim;
    typedef struct SfAeGobj {
        uint8_t pad00[8];
        SfAeAnim *anim;
        void *runtime;
        uint8_t pad10[18];
        uint8_t state;
    } SfAeGobj;
    extern SfAeMat SfAnimateElecSaved0;
    extern SfAeMat SfAnimateElecSaved1;
    extern SfAeMat SfAnimateElecSaved2;
    extern SfAeMat SfAnimateElecCurrent0;
    extern SfAeMat SfAnimateElecCurrent1;
    extern SfAeMat SfAnimateElecCurrent2;
    SfAeGobj *gobj = gobjArg;
    SfAeVec rot;
    SfAeVec jitter;
    SfAeMat m1;
    SfAeMat m2;
    int32_t i;
    SfAeMat *bone;

    if ((gobj->state == 1 || gobj->state == 2) && (gobj->anim->master->flags & 0x400000) &&
        !(gobj->anim->flags & 0x10) && gobj->runtime) {
        i = 0;
        iAnimateFrameRestoreLocalMatrix((void *)gobj->anim->bones[14], (void *)&SfAnimateElecSaved0, (void *)&SfAnimateElecCurrent0);
        iAnimateFrameRestoreLocalMatrix((void *)gobj->anim->bones[6], (void *)&SfAnimateElecSaved1, (void *)&SfAnimateElecCurrent1);
        iAnimateFrameRestoreLocalMatrix((void *)gobj->anim->bones[12], (void *)&SfAnimateElecSaved2, (void *)&SfAnimateElecCurrent2);
        EGSFrameUpdateHierarchy(gobj->anim->frame);
        m1.m[0][0] = gobj->anim->bones[6]->m[0][0];
        m1.m[0][1] = -gobj->anim->bones[6]->m[0][1];
        m1.m[0][2] = gobj->anim->bones[6]->m[0][2];
        m1.m[1][0] = -gobj->anim->bones[6]->m[1][0];
        m1.m[1][1] = gobj->anim->bones[6]->m[1][1];
        m1.m[1][2] = -gobj->anim->bones[6]->m[1][2];
        m1.m[2][0] = gobj->anim->bones[6]->m[2][0];
        m1.m[2][1] = -gobj->anim->bones[6]->m[2][1];
        m1.m[2][2] = gobj->anim->bones[6]->m[2][2];
        m1.t[0] = gobj->anim->bones[6]->t[0];
        m1.t[1] = -gobj->anim->bones[6]->t[1];
        m1.t[2] = gobj->anim->bones[6]->t[2];
        m2.m[0][0] = gobj->anim->bones[12]->m[0][0];
        m2.m[0][1] = -gobj->anim->bones[12]->m[0][1];
        m2.m[0][2] = gobj->anim->bones[12]->m[0][2];
        m2.m[1][0] = -gobj->anim->bones[12]->m[1][0];
        m2.m[1][1] = gobj->anim->bones[12]->m[1][1];
        m2.m[1][2] = -gobj->anim->bones[12]->m[1][2];
        m2.m[2][0] = gobj->anim->bones[12]->m[2][0];
        m2.m[2][1] = -gobj->anim->bones[12]->m[2][1];
        m2.m[2][2] = gobj->anim->bones[12]->m[2][2];
        m2.t[0] = gobj->anim->bones[12]->t[0];
        m2.t[1] = -gobj->anim->bones[12]->t[1];
        m2.t[2] = gobj->anim->bones[12]->t[2];
        for (; i < 15; i++) {
            bone = gobj->anim->bones[i];
            jitter.vx = (rand() & 0xFF) - 0x80;
            jitter.vy = (rand() & 0xFF) - 0x80;
            jitter.vz = (rand() & 0xFF) - 0x80;
            if (i == 1 || i == 7 || i == 4 || i == 10 || i == 6 || i == 12) {
                continue;
            }
            rot.vx = -gobj->anim->restRot[i][0];
            rot.vy = gobj->anim->restRot[i][1];
            rot.vz = -gobj->anim->restRot[i][2];
            rot.vx += jitter.vx;
            rot.vy += jitter.vy;
            rot.vz += jitter.vz;
            EGSFrameSetRotationParentYXZ((void *)bone, &rot);
        }
        EGSFrameUpdateHierarchy(gobj->anim->frame);
        EGSFrameSetMatrix((void *)gobj->anim->bones[6], 0, (void *)&m1);
        EGSFrameSetMatrix((void *)gobj->anim->bones[12], 0, (void *)&m2);
        EGSFrameUpdateHierarchy(gobj->anim->frame);
        iAnimateFrameSaveOffLocalMatrix((void *)gobj->anim->bones[14], (void *)&SfAnimateElecSaved0);
        iAnimateFrameSaveOffLocalMatrix((void *)gobj->anim->bones[6], (void *)&SfAnimateElecSaved1);
        iAnimateFrameSaveOffLocalMatrix((void *)gobj->anim->bones[12], (void *)&SfAnimateElecSaved2);
    }
}
#endif


/* SF1 unit: main_a_retail part 233 of 278 */
/* VramSwap: retail 0x8007FEC8, 264 bytes; prototype 0x8007EEC0 (SIPHON.MAP). */
void VramSwap(void * request)
{
    extern SfClearRect mVramSwapRect;
    extern uint8_t gTexturePageMap[16][32];
    extern uint32_t gTextureCache;
    uint8_t *texture = (uint8_t *)request;
    SfClearRect rect = mVramSwapRect;
    int32_t page = *(int32_t *)(texture + 24);
    int32_t x = page & 0x1F;
    int32_t y = page >> 5;
    int32_t other;

    if ((x & 0xF) < 6)
        other = x + 6;
    else
        other = x - 6;
    gTexturePageMap[y][x] = 1;
    gTexturePageMap[y == 0][x] = 0;
    gTexturePageMap[0][other] = 0;
    gTexturePageMap[1][other] = 0;
    if ((x & 0xF) < 6)
        x += 6;
    if (x >= 28)
        rect.h -= 32;
    rect.x = (x & 0xF) << 6;
    if (x >= 16)
        rect.y = 256;
    else
        rect.y = 0;
    LoadImage(&rect, (uint32_t *)(uintptr_t)gTextureCache);
}


/* SF1 unit: main_a_retail part 247 of 278 */
/* AllocateFromTerrainCache: retail 0x8008012C, 736 bytes; prototype 0x8007F8AC (SIPHON.MAP). */
int32_t AllocateFromTerrainCache(uint8_t *owner_view, uint8_t *sector, SfAddress **blocks)
{
#ifdef SF_PS1_MATCHING
#define TERRAIN_CACHE_ASSERT_BREAK() __asm__ volatile("break 255")
#else
#define TERRAIN_CACHE_ASSERT_BREAK() ((void)0)
#endif
    typedef struct SfTerrainCacheBlock {
        int32_t opaque_00;
        int32_t owner_04;
        uint8_t *sector_08;
        int32_t vram_0c;
        int32_t time_10;
    } SfTerrainCacheBlock;
    extern int32_t gSectorsPerBlock;
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern int32_t gTerrainCacheInactiveBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    extern const char SfTerrainSourceFile[];
    extern void EGSDebugAssert(uint8_t halt, const char *message, const char *file, int32_t line);
    extern void FindBadCacheEntries(void);
    SfTerrainCacheBlock **out = (SfTerrainCacheBlock **)blocks;
    SfTerrainCacheBlock *b;
    int32_t i;
    int32_t count;
    int32_t needed;
    int32_t left;
    int32_t oldest;
    uint8_t found;

    found = 0;
    needed = sector[8] / gSectorsPerBlock;
    count = 0;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (((SfTerrainCacheBlock *)gTerrainCache)[i].owner_04 == (int32_t)(uintptr_t)owner_view) {
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 <= 0) return 0;
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 >= 2) {
                found = 1;
                ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 = 0;
                gTerrainCacheInactiveBlocks--;
            }
        }
    }
    if (found) return -1;
    if (gTerrainCacheInactiveBlocks < needed) {
        FindBadCacheEntries();
        if (gTerrainCacheInactiveBlocks < needed) TERRAIN_CACHE_ASSERT_BREAK();
    }
    while (gTerrainCacheFreeBlocks < needed) {
        oldest = 0x7FFFFFFF;
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 >= 2 && ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 < oldest) oldest = ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10;
        }
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            b = &((SfTerrainCacheBlock *)gTerrainCache)[i];
            if (b->time_10 == oldest) {
                if (b->time_10 == -1)
                    EGSDebugAssert(1, 0, SfTerrainSourceFile, 274);
                b->time_10 = 1;
                b->owner_04 = 0;
                b->vram_0c = -1;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    left = needed;
    for (i = 0; left > 0; i++) {
        if (i >= gNumTerrainDataBlocks) return count;
        if (((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 == 1) {
            left--;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].owner_04 = (int32_t)(uintptr_t)owner_view;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].sector_08 = sector;
            ((SfTerrainCacheBlock *)gTerrainCache)[i].vram_0c = sector[9];
            ((SfTerrainCacheBlock *)gTerrainCache)[i].time_10 = -1;
            out[count++] = &((SfTerrainCacheBlock *)gTerrainCache)[i];
            gTerrainCacheFreeBlocks--;
            gTerrainCacheInactiveBlocks--;
        }
    }
    return count;
#undef TERRAIN_CACHE_ASSERT_BREAK
}


