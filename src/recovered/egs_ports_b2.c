#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte/short writes */
#pragma warning(disable: 4210) /* block-scope callee declarations mirror the original units */
#endif

/* Retail MAIN routines above 0x80088000 shared with Syphon Filter 2 (main-b batch 11).
 * Found by compiling every matched SF2/SF3 source with the SF1 toolchain and searching
 * SF1 retail with relocation-masked bytes; each body is the SF2 reconstruction, re-verified
 * byte-exact against SF1. Names from the prototype SIPHON.MAP (SF2 snd_CDPosToLong /
 * snd_CDLongToPos are CDPosToLong / CDLongToPos there). SF_REG/SF_ASM are empty register
 * barriers (no instructions) from the SF2 matches; host builds compile them away. */

/* CDPosToLong (from SF2 core_round34.c snd_CDPosToLong) */
int32_t CDPosToLong(const uint8_t *position)
{
    return (((position[0] >> 4) * 10 + (position[0] & 15)) * 60
            + ((position[1] >> 4) * 10 + (position[1] & 15))) * 75
        + ((position[2] >> 4) * 10 + (position[2] & 15)) - 150;
}

/* CDLongToPos (from SF2 core_round34.c snd_CDLongToPos) */
uint8_t *CDLongToPos(uint32_t sector, uint8_t *position)
{
    uint32_t total = sector + 150u;
    uint32_t seconds = total / 75u;
    uint32_t minutes = seconds / 60u;
    uint32_t frames = total % 75u;
    seconds %= 60u;
    position[2] = (frames / 10u) * 16u + frames % 10u;
    position[1] = (seconds / 10u) * 16u + seconds % 10u;
    position[0] = (minutes / 10u) * 16u + minutes % 10u;
    return position;
}

/* EGSGeometry_VectorProjectOnPlane (from SF2 core_round37.c) */
uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                         const uint32_t *normal,
                                         uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first SF_REG("$16");
    register int32_t axis SF_REG("$4");
    register uint32_t coefficient SF_REG("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    SF_ASM("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    SF_ASM("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first;
    SF_ASM_VOLATILE("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = coefficient;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    SF_ASM_VOLATILE("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)dot);
    SF_ASM_VOLATILE("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)dot);
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

/* EGSGeometry_VectorReflectAboutUnitNormal (from SF2 core_round37.c) */
uint32_t EGSGeometry_VectorReflectAboutUnitNormal(const uint32_t *vector,
                                                 const uint32_t *normal,
                                                 uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first SF_REG("$16");
    register int32_t axis SF_REG("$4");
    register uint32_t coefficient SF_REG("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    SF_ASM("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    SF_ASM("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first << 1;
    SF_ASM_VOLATILE("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = first;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    SF_ASM_VOLATILE("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)(dot << 1));
    SF_ASM_VOLATILE("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)(dot << 1));
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}

/* IsWideDoor (from SF2 core_round7.c) */
uint32_t IsWideDoor(const uint8_t *gobj)
{
    const uint8_t *owner = (const uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 8);
    const uint8_t *door = (const uint8_t *)(uintptr_t)*(const uint32_t *)(owner + 16);
    uint32_t wide = 0;
    if (*(const int32_t *)(door + 16) - *(const int32_t *)(door + 0) >= 225 ||
        *(const int32_t *)(door + 24) - *(const int32_t *)(door + 8) >= 225)
        wide = 1;
    return wide;
}

/* a_prim (from SF2 primitive_links.c) */
void a_prim(uint32_t *primitive, uint32_t *head)
{
    register uint32_t low_mask SF_REG("$6") = 0x00ffffffu;
    register uint32_t high_mask SF_REG("$7") = 0xff000000u;
    uint32_t previous = *head;
    uint32_t tag = *primitive;
    uint32_t next = previous & high_mask;
    register uint32_t masked_head SF_REG("$5");
    register uint32_t second SF_REG("$2");
    next |= tag & low_mask;
    *head = next;
    masked_head = (uintptr_t)head & low_mask;
    second = *primitive & high_mask;
    second |= masked_head;
    *primitive = second;
    SF_ASM_VOLATILE("" ::: "memory");
}

/* EGSDisplayRegisterFootprint (from SF2 sf2_egsdisplay_register_footprint.c) */
void EGSDisplayRegisterFootprint(uint8_t *footprint, int texture, int sector)
{
    typedef struct SfFootVector { int x, y, z; } SfFootVector;
    extern void EGSDisplayRegisterDamage(SfFootVector *position, int sector, SfFootVector *normal, int texture, int type);
    SfFootVector normal;
    SfFootVector position;
    position.x = *(int *)(footprint + 20);
    position.y = *(int *)(footprint + 24);
    position.z = *(int *)(footprint + 28);
    position.y = -position.y;
    normal.x = *(short *)(footprint + 4);
    normal.y = *(short *)(footprint + 10);
    normal.z = *(short *)(footprint + 16);
    normal.y = -normal.y;
    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
    EGSDisplayRegisterDamage(&position, sector, &normal, texture, 666);
}

/* EGSGeometryINT_VectorGetAngleFromXZPlane (SIPHON.MAP; same body as the SF2 match):
 * the horizontal length goes through a 2-word local addressed via a pointer. */
int32_t EGSGeometryINT_VectorGetAngleFromXZPlane(const int32_t *vector, int32_t *angle)
{
    int32_t length[2];
    int32_t *p = length;

    p[0] = SquareRoot0(vector[0] * vector[0] + vector[2] * vector[2]);
    *angle = -ratan2(vector[1], length[0]);
    return 0;
}

/* collideTransformBox (SF2/SF3 SYPHON.MAP name; prototype static, no SIPHON.MAP entry): SF2 collide_transform_box.c. */
int32_t collideTransformBox(uint8_t *box_, uint8_t *matrix_, uint8_t *out_)
{
    typedef struct SfBoxVector {
        int32_t vx, vy, vz, pad;
    } SfBoxVector;
    typedef struct SfCollideBox {
        SfBoxVector min;
        SfBoxVector max;
    } SfCollideBox;
    typedef struct SfCollideMatrix16 {
        int16_t m[3][3];
    } SfCollideMatrix16;
    typedef struct SfCollideBoxAxes {
        SfBoxVector origin;
        int32_t axis[3][4];
    } SfCollideBoxAxes;
#define box ((SfCollideBox *)box_)
#define matrix ((SfCollideMatrix16 *)matrix_)
#define out ((SfCollideBoxAxes *)out_)
    int32_t axis[3][4];

    axis[0][0] = matrix->m[0][0];
    axis[0][1] = matrix->m[1][0];
    axis[0][2] = matrix->m[2][0];
    axis[1][0] = matrix->m[0][1];
    axis[1][1] = matrix->m[1][1];
    axis[1][2] = matrix->m[2][1];
    axis[2][0] = matrix->m[0][2];
    axis[2][1] = matrix->m[1][2];
    axis[2][2] = matrix->m[2][2];
    out->axis[0][0] = EGSMathFIXMul(axis[0][0], box->max.vx - box->min.vx);
    out->axis[0][1] = EGSMathFIXMul(axis[0][1], box->max.vx - box->min.vx);
    out->axis[0][2] = EGSMathFIXMul(axis[0][2], box->max.vx - box->min.vx);
    out->axis[1][0] = EGSMathFIXMul(axis[1][0], box->max.vy - box->min.vy);
    out->axis[1][1] = EGSMathFIXMul(axis[1][1], box->max.vy - box->min.vy);
    out->axis[1][2] = EGSMathFIXMul(axis[1][2], box->max.vy - box->min.vy);
    out->axis[2][0] = EGSMathFIXMul(axis[2][0], box->max.vz - box->min.vz);
    out->axis[2][1] = EGSMathFIXMul(axis[2][1], box->max.vz - box->min.vz);
    out->axis[2][2] = EGSMathFIXMul(axis[2][2], box->max.vz - box->min.vz);
    EGSGeometry_TransformPoint((const SfVector3 *)box_, (SfMatrix32 *)matrix_, (SfVector3 *)out_);
    return 0;
#undef box
#undef matrix
#undef out
}

/* SaveGetHighestLevel (SIPHON.MAP): SF1 keeps the highest level in a 5-bit field of mLevelData (SF2/SF3 SYPHON.MAP name). */
uint32_t SaveGetHighestLevel(void)
{
    extern int16_t gSysInfo;

    if ((int32_t)mLevelData->highest_level < gSysInfo)
        mLevelData->highest_level = gSysInfo;
    return mLevelData->highest_level;
}

/* EGSGeometry_VectorRotateYXZ / EGSGeometry_VectorReverseRotateYXZ (SIPHON.MAP): SF1 negates X/Z angles and four
 * off-diagonal matrix terms instead of SF2's plain rotation. */
int32_t EGSGeometry_VectorRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output)
{
    SfMatrix32 m;
    SfRotAngles rot;
    SfMatrix32 *mp;

    if (vector[0] != 0 || vector[1] != 0 || vector[2] != 0) {
        rot.vx = -angles[0];
        rot.vy = angles[1];
        rot.vz = -angles[2];
        mp = &m;
        RotMatrixYXZ(&rot, mp);
        mp->rotation[1] = -mp->rotation[1];
        mp->rotation[3] = -mp->rotation[3];
        mp->rotation[5] = -mp->rotation[5];
        mp->rotation[7] = -mp->rotation[7];
        ApplyMatrixLV(mp, (const SfVector3 *)vector, (SfVector3 *)output);
        return 0;
    }
    *(SfRotVec *)output = *(SfRotVec *)vector;
    return 0;
}

int32_t EGSGeometry_VectorReverseRotateYXZ(int32_t *vector, int32_t *angles, int32_t *output)
{
    SfMatrix32 m;
    SfRotAngles rot;
    SfMatrix32 *mp;

    if (vector[0] != 0 || vector[1] != 0 || vector[2] != 0) {
        rot.vx = -angles[0];
        rot.vy = angles[1];
        rot.vz = -angles[2];
        mp = &m;
        RotMatrixYXZ(&rot, mp);
        mp->rotation[1] = -mp->rotation[1];
        mp->rotation[3] = -mp->rotation[3];
        mp->rotation[5] = -mp->rotation[5];
        mp->rotation[7] = -mp->rotation[7];
        ApplyTransposeMatrixLV((uint32_t *)mp, (SfOffset4 *)vector, (SfOffset4 *)output);
        return 0;
    }
    *(SfRotVec *)output = *(SfRotVec *)vector;
    return 0;
}
int32_t EGSGeometry_AngleToVectorYX(int32_t *angles, int32_t *output)
{
    SfMatrix32 m;
    SfRotAngles rot;

    rot.vx = -angles[0];
    rot.vy = angles[1];
    rot.vz = -angles[2];
    RotMatrixYXZ(&rot, &m);
    m.rotation[1] = -m.rotation[1];
    m.rotation[3] = -m.rotation[3];
    m.rotation[5] = -m.rotation[5];
    m.rotation[7] = -m.rotation[7];
    output[0] = (int16_t)m.rotation[2];
    output[1] = (int16_t)m.rotation[5];
    output[2] = (int16_t)m.rotation[8];
    return 0;
}

/* EGSAnimHMDLinkModel (SIPHON.MAP; SF2 match): find tmd in the zero-terminated masterAnimTMDs list (at most
 * maxMasterAnims entries) and link the matching masterAnims entry into the anim (+16); 0, or 15 when not found. */
int32_t EGSAnimHMDLinkModel(uint8_t *anim, int32_t tmd)
{
    struct anim_hmd { int32_t pad[4]; int32_t model; };
    int32_t i;
    int16_t count = maxMasterAnims;

    for (i = 0; i < count; i++) {
        if (masterAnimTMDs[i] == 0)
            break;
        if (masterAnimTMDs[i] == tmd) {
            ((struct anim_hmd *)anim)->model = masterAnims[i];
            return 0;
        }
    }
    return 15;
}

/* EGSFrameRemoveNode (SIPHON.MAP; SF2 match): unlink a frame from its parent's child list (frame node at +32:
 * parent +32, next sibling +36, first child +40, dirty flag +44). 0 on success or when there is nothing to
 * unlink, 43 on a broken link. */
int32_t EGSFrameRemoveNode(uint8_t *frame)
{
    struct node { int32_t m[8]; uint8_t *parent; uint8_t *next; uint8_t *child; unsigned char dirty; };
#define NODE(f) (*(struct node **)((uint8_t *)(f) + 32))
    struct node *pnode;
    struct node *n;
    uint8_t *parent;
    uint8_t *child;
    uint8_t *prev;

    if (!frame)
        return 0;
    if (!NODE(frame))
        return 43;
    parent = NODE(frame)->parent;
    if (!parent)
        return 0;
    pnode = NODE(parent);
    if (!pnode)
        return 43;
    child = pnode->child;
    if (!child)
        return 43;
    if (frame == child) {
        pnode->child = NODE(frame)->next;
    } else {
        goto body;
    test:
        if (child == frame)
            goto done;
    body:
        prev = child;
        n = NODE(prev);
        if (!n)
            return 43;
        child = n->next;
        if (child)
            goto test;
    done:
        n = NODE(prev);
        if (!n)
            return 43;
        if (!n->next)
            return 43;
        n->next = NODE(frame)->next;
    }
    NODE(frame)->parent = 0;
    NODE(frame)->dirty = 1;
    return 0;
#undef NODE
}
